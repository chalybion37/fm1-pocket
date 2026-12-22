/* SPDX-License-Identifier: MPL-2.0 */
enum { KIT_HEADER = 40, KIT_BLOCK = 132, KIT_FRAMES = 256, KIT_COPY = 120 * 1024 };
typedef struct {
    const uint8_t *bytes;
    uint32_t frames;
} Sample;
typedef struct {
    const uint8_t *data;
    uint32_t frames, position;
    int32_t last, current, index;
    uint8_t halfway;
} SampleVoice;

enum {KIT_COUNT=6};
static Sample samples[KIT_COUNT][TRACKS];
static volatile uint8_t kit31;
static const char *const kits31[]={"UNDERSTORY","PUNCH","ORIGINAL","DUSTY BREAKS","GRIT","DEEP 808"};
static SampleVoice sample_voices[TRACKS];
static uint8_t kit_ready;
static uint32_t sample_u32(const uint8_t *p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static int kit_directory(const uint8_t *p, uint32_t size, Sample *entries)
{
    if (!p || size < KIT_HEADER || size > KIT_COPY - PLAT_FILE_HEAD ||
        sample_u32(p) != 0x314B5244u || sample_u32(p + 4) != 22050u)
        return 0;
    uint32_t offset = KIT_HEADER;
    for (unsigned i = 0; i < TRACKS; ++i) {
        uint32_t frames = sample_u32(p + 8u + 4u * i);
        if (frames > ((size - offset) / KIT_BLOCK) * KIT_FRAMES)
            return 0;
        if (entries)
            entries[i] = (Sample){p + offset, frames};
        offset += ((frames + KIT_FRAMES - 1u) / KIT_FRAMES) * KIT_BLOCK;
    }
    return offset == size && size > KIT_HEADER;
}

#include "stock.h"
#include "punch.h"
#include "kit0.h"
#include "kit1.h"
#include "kit3.h"
#include "kit4.h"

static int kit_user;
static void kit_reload(void)
{
    kit31=0;kit_ready=kit_directory(stock_kit,sizeof stock_kit,samples[0]) && kit_directory(punch_kit,sizeof punch_kit,samples[1]) &&
        kit_directory(kit0,sizeof kit0,samples[2]) &&
        kit_directory(kit1,sizeof kit1,samples[3]) &&
        kit_directory(kit3,sizeof kit3,samples[4]) &&
        kit_directory(kit4,sizeof kit4,samples[5]);
    memset(sample_voices, 0, sizeof sample_voices);
}

static void sample_start(unsigned i)
{
    sample_voices[i] = (SampleVoice){.data = samples[kit31][i].bytes, .frames = samples[kit31][i].frames};
}

static const uint16_t ima_steps[] = {
    7,8,9,10,11,12,13,14,16,17,19,21,23,25,28,31,34,37,41,45,50,55,60,66,
    73,80,88,97,107,118,130,143,157,173,190,209,230,253,279,307,337,371,408,
    449,494,544,598,658,724,796,876,963,1060,1166,1282,1411,1552,1707,1878,
    2066,2272,2499,2749,3024,3327,3660,4026,4428,4871,5358,5894,6484,7132,
    7845,8630,9493,10442,11487,12635,13899,15289,16818,18500,20350,22385,
    24623,27086,29794,32767
};
static const int8_t ima_index[] = {-1,-1,-1,-1,2,4,6,8};

static int32_t sample_render(SampleVoice *v)
{
    if (v->position == v->frames) {
        if (v->halfway) {
            v->halfway = 0;
            return v->current;
        }
        return 0;
    }
    if (v->halfway) {
        v->halfway = 0;
        return v->current;
    }
    const unsigned frame = v->position++ & (KIT_FRAMES - 1u);
    if (frame == 0) {
        const uint8_t *block = v->data;
        int32_t predictor = block[0] | (block[1] << 8);
        v->current = predictor >= 32768 ? predictor - 65536 : predictor;
        v->index = clamp(block[2], 0, 88);
        v->data += KIT_BLOCK;
    } else {
        const unsigned nibble = frame - 1u;
        const uint8_t byte = (v->data - KIT_BLOCK)[4u + (nibble >> 1)];
        const unsigned code = (byte >> ((nibble & 1u) * 4u)) & 15u;
        const int32_t step = ima_steps[v->index];
        int32_t diff = (step >> 3) + ((code & 1u) ? step >> 2 : 0)
                                   + ((code & 2u) ? step >> 1 : 0)
                                   + ((code & 4u) ? step : 0);
        v->current = clamp(v->current + ((code & 8u) ? -diff : diff), -32768, 32767);
        v->index = clamp(v->index + ima_index[code & 7u], 0, 88);
    }
    int32_t out = v->position == 1 ? v->current : (v->last + v->current) >> 1;
    v->last = v->current;
    v->halfway = 1;
    return out;
}

