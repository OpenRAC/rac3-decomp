#include "common.h"

/* localdecomp:start func_L01_004AB3E8 */
#include "vu0.h"

typedef struct {
    u8 f0;
    s8 s[3];
    char _p4[4];
    f32 radius;
    char _pC[4];
    s32 sound_index;
    char *owner;
    s32 class_id;
    char _p1C[0x40 - 0x1C];
    vu0_q start;
    vu0_q end;
} S_005F3B18;

extern u8 D_001A30B0[];
extern u8 D_L01_001E2A40[];
s32 func_L01_004AAC98(s32, s32, char *, s32);
s32 func_003A52A0(s32, s32, char *);
void func_003A4F28(s32);
s32 func_003A53E8(u32, s32);
void func_L01_004464C8(void *, void *, void *, void *);
f32 func_L01_0040E548(void *, void *);

/* Updates a sound that runs along a line segment: keeps three looping voices alive, puts one at
   the point of the segment nearest the camera and one at each end, and fades them with distance.
   Beyond the radius all three are stopped. */
void func_L01_004AB3E8(S_005F3B18 *emitter) {
    vu0_q nearest;
    f32 distance_sq;
    f32 distance_ratio;
    f32 fade;
    s32 i;
    s32 volume;
    s8 *p;
    s8 *q;

    q = &emitter->s[0];
    for (i = 0, p = q; i < 3; i++, p++) {
        if (*p != -1) {
            u8 *g = D_001A30B0 + (*p << 7);
            if (*(char **)(g + 0xDC) == emitter->owner && g[0xD0] != 0) {
                continue;
            }
        }
        if (emitter->class_id != -1) {
            *p = func_L01_004AAC98(emitter->sound_index, 0x1C, emitter->owner, emitter->class_id);
        } else {
            *p = func_003A52A0(emitter->sound_index, 0x1C, emitter->owner);
        }
    }
    func_L01_004464C8(&nearest, &emitter->start, &emitter->end, D_L01_001E2A40);
    distance_sq = func_L01_0040E548(&nearest, D_L01_001E2A40);
    if (emitter->radius * emitter->radius < distance_sq) {
        s8 none = -1;
        for (i = 0, p = q; i < 3; i++, p++) {
            if (*p != none) {
                u8 *g = D_001A30B0 + (*p << 7);
                if (*(char **)(g + 0xDC) == emitter->owner && g[0xD0] != 0) {
                    func_003A4F28(*p);
                }
            }
            *p = -1;
        }
        return;
    }
    distance_ratio = sqrt_asm(distance_sq) * (1.0f / emitter->radius);
    fade = 0.0f;
    if (distance_ratio < 1.0f) {
        fade = 1.0f - distance_ratio;
    }
    volume = (s32)(fade * 1024.0f);
    if (emitter->s[0] != -1) {
        u8 *g = D_001A30B0 + (emitter->s[0] << 7);
        if (*(char **)(g + 0xDC) == emitter->owner && g[0xD0] != 0) {
            func_003A53E8(emitter->s[0], volume);
            *(vu0_q *)(D_001A30B0 + (emitter->s[0] << 7) + 0xE0) = nearest;
        }
    }
    if (emitter->s[1] != -1) {
        u8 *g = D_001A30B0 + (emitter->s[1] << 7);
        if (*(char **)(g + 0xDC) == emitter->owner && g[0xD0] != 0) {
            func_003A53E8(emitter->s[1], volume);
            *(vu0_q *)(D_001A30B0 + (emitter->s[1] << 7) + 0xE0) = emitter->start;
        }
    }
    if (emitter->s[2] != -1) {
        u8 *g = D_001A30B0 + (emitter->s[2] << 7);
        if (*(char **)(g + 0xDC) == emitter->owner && g[0xD0] != 0) {
            func_003A53E8(emitter->s[2], volume);
            *(vu0_q *)(D_001A30B0 + (emitter->s[2] << 7) + 0xE0) = emitter->end;
        }
    }
}
/* localdecomp:end func_L01_004AB3E8 */
