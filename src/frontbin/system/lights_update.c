#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003D0B20(void);
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/remnants", func_003D0B10);

typedef int u128_3CB5B0 __attribute__((mode(TI)));
typedef struct { u8 p0[0x350]; f32 f350, f354, f358; s32 x35C; } L_3CB5B0;
typedef struct { u8 p0[0x10]; u128_3CB5B0 q10; } B_3CB5B0;
typedef struct { u8 p0[0x10]; s32 state; u8 p1[0xC]; u128_3CB5B0 q20; } E_3CB5B0;
extern s32 D_001D9310[2];
extern f32 D_00222418[];
extern u8 D_002FF200[];
extern B_3CB5B0 D_002FF600[];
extern E_3CB5B0 D_002FF700[];
extern void func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038CF00(void *, void *);
/* localdecomp:start func_003D0B20 */
__asm__(".extern D_001D9310, 8");
extern void func_003D0CB8(void *);
extern void func_003D0DD0(void *);
/* Updates the lights each frame: turns a directional light with the camera, then for each of the
   8 point lights that moved or changed radius by more than 1, gathers again the world pieces it
   reaches. */
void func_003D0B20(void) {
    L_3CB5B0 *lights;
    f32 angle;
    s32 i;
    *(u128_3CB5B0 *)(D_002FF200 + 0x340) = *(u128_3CB5B0 *)D_001D9310;
    angle = ((f32 (*)(f32, f32))func_0038DAB8)(D_00222418[0], -0.8f);
    lights = (L_3CB5B0 *)D_002FF200;
    lights->f350 = func_0038D098(angle) * 0.866f;
    lights->f354 = func_0038D0B0(angle) * 0.866f;
    lights->f358 = -0.5f;
    lights->x35C = 0;
    for (i = 0; i < 8; i++) {
        B_3CB5B0 *light = &D_002FF600[i];
        E_3CB5B0 *cache = &D_002FF700[i];
        if (cache->state != 0) {
            if (1.0f < func_0038CF00(&light->q10, &cache->q20) ||
                1.0f < fabsf(*(f32 *)((u8 *)light + 0x1C) - *(f32 *)((u8 *)cache + 0x2C))) {
                cache->q20 = light->q10;
                if (cache->state == 1) {
                    func_003D0CB8((void *)i);
                    cache->state = 2;
                } else if (cache->state == 2) {
                    func_003D0DD0((void *)i);
                }
            }
        }
    }
}
/* localdecomp:end func_003D0B20 */

/* localdecomp:start func_003D0CB8 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3CB748;
typedef struct { s16 h0, h2, h4, h6, h8, hA; u32 w; u8 pad[0x20]; } S_3CB748;
extern u32 func_003DE880(u32, u32, s32, void *);
extern u32 func_003E10C0(u32, u32, s32, void *);
extern u32 func_003D0880(u32, u32, s32, void *);
/* Lists the world pieces that point light light_index reaches, for three kinds of piece, into
   the light's 0x400-byte buffer, recording each list's start and length in halfwords. */
void func_003D0CB8(void *light_arg) {
    s32 light_index = (s32)light_arg;
    S_3CB748 *lists = (S_3CB748 *)&D_002FF700[light_index];
    u8 *light = (u8 *)&D_002FF600[light_index];
    u8 *sphere = light + 0x10;
    u32 cur = lists->w;
    u32 end = cur + 0x400;
    s32 offset;
    V_3CB748 v = *(V_3CB748 *)(light + 0x10);
    if (cur < end) {
        lists->h0 = 0;
        cur = func_003DE880(cur, end, light_index, sphere);
        offset = (s32)(cur - lists->w) >> 1;
        lists->h2 = offset;
        if (cur < end) {
            lists->h4 = offset;
            cur = func_003E10C0(cur, end, light_index, sphere);
            offset = (s32)(cur - lists->w) >> 1;
            lists->h6 = offset - (u16)lists->h4;
            if (cur < end) {
                lists->h8 = offset;
                lists->hA = ((s32)(func_003D0880(cur, end, light_index, sphere) - lists->w) >> 1) - (u16)lists->h8;
            }
        }
    }
}
/* localdecomp:end func_003D0CB8 */

/* localdecomp:start func_003D0DD0 */
extern void func_003D0E00();
extern void func_003D0CB8(void *);
/* Releases a point light's old piece lists and gathers them again. */
void func_003D0DD0(void *light_index) {
    func_003D0E00(light_index);
    func_003D0CB8(light_index);
}
/* localdecomp:end func_003D0DD0 */
