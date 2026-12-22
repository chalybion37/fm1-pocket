/* SPDX-License-Identifier: MPL-2.0 */
#pragma once
#include "plat.h"

#define APP_NAME "POCKET 040"
#define APP_SPLASH_RGB RGB(255,255,255)
#define APP_SPLASH
void app_splash(void);
#define APP_BLOCK 128u
#define APP_CANVAS_PX (240u * 40u)

enum { OBJ_PANEL, OBJ_SONG1, OBJ_SONG2, OBJ_SONG3, OBJ_SONG4, OBJ_NOBJ };
#define APP_STORE_MAP {0xDC000u,0x97000u,0x99000u,0x9B000u,0x9D000u}
void app_init(void);
void app_render(int32_t *lr, uint32_t frames, uint32_t master_q12);
void app_panic(void);
void app_ui_init(void);
void app_frame(void);
void app_input_only(void);
void app_say(const char *heading, const char *detail);

void app_overload(void);
#define APP_OVERLOAD

#ifdef PLAT_HOST
#define APP_HOST_EXPECT
int app_expect(const char *name, int *value);
#endif
