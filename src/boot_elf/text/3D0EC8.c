#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003D0ED8(void);
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/boot_elf/remnants", func_003D0EC8);

typedef int u128_3CB5B0 __attribute__((mode(TI)));
typedef struct { u8 p0[0x350]; f32 f350, f354, f358; s32 x35C; } L_3CB5B0;
typedef struct { u8 p0[0x10]; u128_3CB5B0 q10; } B_3CB5B0;
typedef struct { u8 p0[0x10]; s32 state; u8 p1[0xC]; u128_3CB5B0 q20; } E_3CB5B0;
extern s32 D_001D9310[2];
extern f32 D_00222418[];
extern u8 D_002FF200[];
extern B_3CB5B0 D_002FF600[];
extern E_3CB5B0 D_002FF700[];
extern void func_0038DE98(f32, f32);
extern f32 func_0038D478(f32);
extern f32 func_0038D490(f32);
extern f32 func_0038D2E0(void *, void *);
/* localdecomp:start func_003D0ED8 */
__asm__(".extern D_001D9310, 8");
extern void func_003D1070(void *);
extern void func_003D1188(void *);
/* Per-frame update of the point lights: copies the quadword at D_001D9310 and a direction turned
   0.8 radians from the camera's yaw into D_002FF200 (probably a camera-following light), then
   regathers the pieces of each of the 8 lights that moved or changed radius by more than 1. */
void func_003D0ED8(void) {
    L_3CB5B0 *light_block;
    f32 yaw;
    s32 i;
    *(u128_3CB5B0 *)(D_002FF200 + 0x340) = *(u128_3CB5B0 *)D_001D9310;
    yaw = ((f32 (*)(f32, f32))func_0038DE98)(D_00222418[0], -0.8f);
    light_block = (L_3CB5B0 *)D_002FF200;
    light_block->f350 = func_0038D478(yaw) * 0.866f;
    light_block->f354 = func_0038D490(yaw) * 0.866f;
    light_block->f358 = -0.5f;
    light_block->x35C = 0;
    for (i = 0; i < 8; i++) {
        B_3CB5B0 *light = &D_002FF600[i];
        E_3CB5B0 *cache = &D_002FF700[i];
        if (cache->state != 0) {
            if (1.0f < func_0038D2E0(&light->q10, &cache->q20) ||
                1.0f < fabsf(*(f32 *)((u8 *)light + 0x1C) - *(f32 *)((u8 *)cache + 0x2C))) {
                cache->q20 = light->q10;
                if (cache->state == 1) {
                    func_003D1070((void *)i);
                    cache->state = 2;
                } else if (cache->state == 2) {
                    func_003D1188((void *)i);
                }
            }
        }
    }
}
/* localdecomp:end func_003D0ED8 */

/* localdecomp:start func_003D1070 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3CB748;
typedef struct { s16 h0, h2, h4, h6, h8, hA; u32 w; u8 pad[0x20]; } S_3CB748;
extern u32 func_003DEC38(u32, u32, s32, void *);
extern u32 func_003E1478(u32, u32, s32, void *);
extern u32 func_003D0C38(u32, u32, s32, void *);
/* Lists the pieces of the world within reach of one point light into the light's buffer, in
   three consecutive runs, and records the start and length (in 16-bit entries) of each run.
   Stops when the 0x400-byte buffer is full. */
void func_003D1070(void *light_index_arg) {
    s32 light_index = (s32)light_index_arg;
    S_3CB748 *cache = (S_3CB748 *)&D_002FF700[light_index];
    u8 *light = (u8 *)&D_002FF600[light_index];
    u8 *light_sphere = light + 0x10;
    u32 cursor = cache->w;
    u32 buffer_end = cursor + 0x400;
    s32 offset;
    V_3CB748 unused_copy = *(V_3CB748 *)(light + 0x10);
    if (cursor < buffer_end) {
        cache->h0 = 0;
        cursor = func_003DEC38(cursor, buffer_end, light_index, light_sphere);
        offset = (s32)(cursor - cache->w) >> 1;
        cache->h2 = offset;
        if (cursor < buffer_end) {
            cache->h4 = offset;
            cursor = func_003E1478(cursor, buffer_end, light_index, light_sphere);
            offset = (s32)(cursor - cache->w) >> 1;
            cache->h6 = offset - (u16)cache->h4;
            if (cursor < buffer_end) {
                cache->h8 = offset;
                cache->hA = ((s32)(func_003D0C38(cursor, buffer_end, light_index, light_sphere) - cache->w) >> 1) - (u16)cache->h8;
            }
        }
    }
}
/* localdecomp:end func_003D1070 */

/* localdecomp:start func_003D1188 */
extern void func_003D11B8();
extern void func_003D1070(void *);
/* Refreshes one point light: releases the pieces it had listed, then gathers them again. */
void func_003D1188(void *light_index) {
    func_003D11B8(light_index);
    func_003D1070(light_index);
}
/* localdecomp:end func_003D1188 */
