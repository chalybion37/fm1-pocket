// SPDX-License-Identifier: MPL-2.0
export const RATE = 22050;
export const BLOCK_FRAMES = 256;
export const BLOCK_BYTES = 132;
export const HEADER_BYTES = 40;
export const BANK_BYTES = 120 * 1024 - 32;
export const TRACKS = ['Kick', 'Clap', 'Hat', 'Snare', 'Perc 1', 'Perc 2', 'Aux 1', 'Aux 2'];

const steps = [
  7,8,9,10,11,12,13,14,16,17,19,21,23,25,28,31,34,37,41,45,50,55,60,66,
  73,80,88,97,107,118,130,143,157,173,190,209,230,253,279,307,337,371,408,
  449,494,544,598,658,724,796,876,963,1060,1166,1282,1411,1552,1707,1878,
  2066,2272,2499,2749,3024,3327,3660,4026,4428,4871,5358,5894,6484,7132,
  7845,8630,9493,10442,11487,12635,13899,15289,16818,18500,20350,22385,
  24623,27086,29794,32767
];
const indices = [-1,-1,-1,-1,2,4,6,8];
const limit = (value, min, max) => Math.min(max, Math.max(min, value));
export const encodedSize = (frames) => Math.ceil(frames / BLOCK_FRAMES) * BLOCK_BYTES;

function writeSample(pcm, buffer, offset) {
  let index = 0;
  const initialChange = Math.abs((pcm[1] ?? pcm[0]) - pcm[0]);
  while (index < 88 && steps[index] < initialChange / 2) ++index;
  for (let start = 0; start < pcm.length; start += BLOCK_FRAMES, offset += BLOCK_BYTES) {
    let predictor = pcm[start];
    buffer[offset] = predictor & 0xff;
    buffer[offset + 1] = (predictor >> 8) & 0xff;
    buffer[offset + 2] = index;
    for (let i = 1; i < BLOCK_FRAMES && start + i < pcm.length; ++i) {
      const step = steps[index];
      let error = pcm[start + i] - predictor;
      let code = error < 0 ? 8 : 0;
      error = Math.abs(error);
      let delta = step >> 3;
      if (error >= step) { code |= 4; error -= step; delta += step; }
      if (error >= (step >> 1)) { code |= 2; error -= step >> 1; delta += step >> 1; }
      if (error >= (step >> 2)) { code |= 1; delta += step >> 2; }
      predictor = limit(predictor + ((code & 8) ? -delta : delta), -32768, 32767);
      index = limit(index + indices[code & 7], 0, 88);
      const nibble = i - 1;
      buffer[offset + 4 + (nibble >> 1)] |= code << ((nibble & 1) * 4);
    }
  }
}

export function packKit(lanes) {
  if (lanes.length !== TRACKS.length || !lanes.some((lane) => lane?.length))
    throw new Error('Choose at least one WAV.');
  const lengths = lanes.map((lane) => lane?.length ?? 0);
  const size = HEADER_BYTES + lengths.reduce((sum, count) => sum + encodedSize(count), 0);
  if (size > BANK_BYTES) throw new Error('The kit is too large. Use shorter WAVs or fewer sounds.');
  const bytes = new Uint8Array(size);
  const header = new DataView(bytes.buffer);
  header.setUint32(0, 0x314b5244, true);
  header.setUint32(4, RATE, true);
  let offset = HEADER_BYTES;
  lanes.forEach((lane, i) => {
    header.setUint32(8 + i * 4, lengths[i], true);
    if (lane?.length) writeSample(lane, bytes, offset);
    offset += encodedSize(lengths[i]);
  });
  return bytes;
}

export function validateKit(bytes) {
  if (bytes.length <= HEADER_BYTES || bytes.length > BANK_BYTES) throw new Error('Invalid kit size.');
  const d = new DataView(bytes.buffer, bytes.byteOffset, bytes.byteLength);
  if (d.getUint32(0, true) !== 0x314b5244 || d.getUint32(4, true) !== RATE)
    throw new Error('This file is not a compatible Drum Rack kit.');
  let size = HEADER_BYTES;
  for (let i = 0; i < TRACKS.length; ++i) size += encodedSize(d.getUint32(8 + 4 * i, true));
  if (size !== bytes.length) throw new Error('The kit directory does not match the file size.');
  return bytes;
}

export async function decodeWav(file) {
  if (!/\.wav$/i.test(file.name)) throw new Error('Choose a WAV file.');
  if (file.size > 16 * 1024 * 1024) throw new Error('Trim this WAV before importing.');
  // Web Audio resamples decodeAudioData to the context rate, including offline contexts.
  const context = new OfflineAudioContext(1, 1, RATE);
  const source = await context.decodeAudioData(await file.arrayBuffer());
  if (encodedSize(source.length) + HEADER_BYTES > BANK_BYTES) throw new Error('This WAV is too long for one kit.');

  const mono = new Float32Array(source.length);
  for (let channel = 0; channel < source.numberOfChannels; ++channel) {
    const samples = source.getChannelData(channel);
    for (let i = 0; i < mono.length; ++i) mono[i] += samples[i] / source.numberOfChannels;
  }
  return Int16Array.from(mono, (sample) => Math.round(limit(sample * 32768, -32768, 32767)));
}
