#include "common.h"

/* localdecomp:start func_L39_005F3B18 */
#include "vu0.h"

typedef struct {
    u8 f0;
    s8 voices[3];
    char _p4[4];
    f32 radius;
    char _pC[4];
    s32 sound_index;
    char *moby;
    s32 class_id;
    char _p1C[0x40 - 0x1C];
    vu0_q start;
    vu0_q end;
} S_005F3B18;

extern u8 D_001FE020[];
extern u8 D_L39_0024DE80[];
s32 func_L39_005F3488(s32, s32, char *, s32);
s32 func_L39_005F33E0(s32, s32, char *);
void func_L39_005F3088(s32);
s32 func_L39_005F3760(u32, s32);
f32 func_L01_004464C8(void *, void *, void *, void *);
f32 func_L01_0040E548(void *, void *);

/* Updates a sound emitter shaped like a line segment: keeps three voices playing (at the closest
   point to the listener and at both ends), with volume falling off to zero at its radius, and
   stops them beyond it. */
void func_L39_005F3B18(S_005F3B18 *emitter) {
    vu0_q nearest;
    f32 distance_sq;
    f32 distance_ratio;
    f32 loudness;
    s32 i;
    s32 volume;
    s8 *voice;
    s8 *voices;

    voices = &emitter->voices[0];
    for (i = 0, voice = voices; i < 3; i++, voice++) {
        if (*voice != -1) {
            u8 *g = D_001FE020 + (*voice << 7);
            if (*(char **)(g + 0xDC) == emitter->moby && g[0xD0] != 0) {
                continue;
            }
        }
        if (emitter->class_id != -1) {
            *voice = func_L39_005F3488(emitter->sound_index, 0x1C, emitter->moby, emitter->class_id);
        } else {
            *voice = func_L39_005F33E0(emitter->sound_index, 0x1C, emitter->moby);
        }
    }
    func_L01_004464C8(&nearest, &emitter->start, &emitter->end, D_L39_0024DE80);
    distance_sq = func_L01_0040E548(&nearest, D_L39_0024DE80);
    if (emitter->radius * emitter->radius < distance_sq) {
        s8 none = -1;
        for (i = 0, voice = voices; i < 3; i++, voice++) {
            if (*voice != none) {
                u8 *g = D_001FE020 + (*voice << 7);
                if (*(char **)(g + 0xDC) == emitter->moby && g[0xD0] != 0) {
                    func_L39_005F3088(*voice);
                }
            }
            *voice = -1;
        }
        return;
    }
    distance_ratio = sqrt_asm(distance_sq) * (1.0f / emitter->radius);
    loudness = 0.0f;
    if (distance_ratio < 1.0f) {
        loudness = 1.0f - distance_ratio;
    }
    volume = (s32)(loudness * 1024.0f);
    if (emitter->voices[0] != -1) {
        u8 *g = D_001FE020 + (emitter->voices[0] << 7);
        if (*(char **)(g + 0xDC) == emitter->moby && g[0xD0] != 0) {
            func_L39_005F3760(emitter->voices[0], volume);
            *(vu0_q *)(D_001FE020 + (emitter->voices[0] << 7) + 0xE0) = nearest;
        }
    }
    if (emitter->voices[1] != -1) {
        u8 *g = D_001FE020 + (emitter->voices[1] << 7);
        if (*(char **)(g + 0xDC) == emitter->moby && g[0xD0] != 0) {
            func_L39_005F3760(emitter->voices[1], volume);
            *(vu0_q *)(D_001FE020 + (emitter->voices[1] << 7) + 0xE0) = emitter->start;
        }
    }
    if (emitter->voices[2] != -1) {
        u8 *g = D_001FE020 + (emitter->voices[2] << 7);
        if (*(char **)(g + 0xDC) == emitter->moby && g[0xD0] != 0) {
            func_L39_005F3760(emitter->voices[2], volume);
            *(vu0_q *)(D_001FE020 + (emitter->voices[2] << 7) + 0xE0) = emitter->end;
        }
    }
}
/* localdecomp:end func_L39_005F3B18 */
