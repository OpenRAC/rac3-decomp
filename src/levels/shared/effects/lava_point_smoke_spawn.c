#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef int s128 __attribute__((mode(TI)));

/* localdecomp:start func_L01_00305880 */
#include "vu0.h"
typedef struct { u8 b[0xF0]; } RecF0_00305880;
typedef struct { s32 v[2]; } SmokeBlendPair;
extern u8 item_weapon_rows[];
extern RecF0_00305880 weapon_table_l01[];
extern SmokeBlendPair lava_smoke_blend_modes __attribute__((section(".data")));
extern s32 lava_point_smoke_count;
__asm__(".extern D_L01_001DC5D8, 4");
extern void *particle_spawn_darkening_smoke(void *, void *, f32, s32);

/* Spawns a darkening smoke particle at pos, sized by the stream's strength; below level 4 (V5)
   the two blend modes alternate. */
void lava_point_smoke_spawn(void *gun, void *position) {
    u8 *pvars = *(u8 **)((u8 *)gun + 0x68);
    Vec4 velocity;
    SmokeBlendPair blends;
    qzero(&velocity);
    blends = lava_smoke_blend_modes;
    if ((weapon_table_l01 + item_weapon_rows[0x11])->b[1] >= 4) {
        particle_spawn_darkening_smoke(position, &velocity, *(f32 *)(pvars + 0x50) * 0.25f * 0.1f, 0x48);
    } else {
        particle_spawn_darkening_smoke(position, &velocity, *(f32 *)(pvars + 0x50) * 0.25f * 0.1f, blends.v[lava_point_smoke_count % 2]);
    }
    lava_point_smoke_count++;
}
/* localdecomp:end func_L01_00305880 */

/* localdecomp:start func_L01_00305970 */
extern s32 lava_stream_smoke_count;
__asm__(".extern D_L01_001DC5DC, 4");
extern void vec_set_length(void *, void *, f32);
extern f32 rand_range(f32, f32);

/* Spawns a stream smoke particle at pos drifting slowly along dir, with a random size scaled by
   the stream's strength. */
void func_L01_00305970(void *gun, void *position, void *direction) {
    u8 *pvars = *(u8 **)((u8 *)gun + 0x68);
    Vec4 velocity;
    SmokeBlendPair blends;
    velocity.q = *(u128_t *)direction;
    vec_set_length(&velocity, &velocity, 0.05f);
    blends = lava_smoke_blend_modes;
    if ((weapon_table_l01 + item_weapon_rows[0x11])->b[1] >= 4) {
        particle_spawn_darkening_smoke(position, &velocity, rand_range(0.05f, 0.1f) * *(f32 *)(pvars + 0x50) * 0.1f, 0x48);
    } else {
        particle_spawn_darkening_smoke(position, &velocity, rand_range(0.05f, 0.1f) * *(f32 *)(pvars + 0x50) * 0.1f, blends.v[lava_stream_smoke_count % 2]);
    }
    lava_stream_smoke_count++;
}
/* localdecomp:end func_L01_00305970 */

/* localdecomp:start func_L01_00305AB8 */
extern void packet_set_gs_register(s32, unsigned long);
extern void func_L01_00305F00(void *, s32, s32, f32);
extern void lava_nozzle_glow_draw(f32, void *, f32 *, s32);
extern void lava_pools_draw(void *);

/* Draw callback of the Lava Gun: draws the stream ribbon, two glows at the nozzle while the
   stream is on (colors differ from level 4, V5) and the burning pools. */
void lava_stream_draw(void *gun) {
    u8 *pvars = *(u8 **)((u8 *)gun + 0x68);
    f32 *nozzle;

    packet_set_gs_register(0x47, 0x53001);
    if ((weapon_table_l01 + item_weapon_rows[0x11])->b[1] >= 4) {
        func_L01_00305F00(gun, 0x7F7F7F7F, 0x4B, 0.1f);
    } else {
        func_L01_00305F00(gun, 0x7F7F7F7F, 0x4B, 0.05f);
    }
    if (*(f32 *)(pvars + 0x50) != 0.0f) {
        nozzle = (f32 *)(pvars + 0x10);
        if ((weapon_table_l01 + item_weapon_rows[0x11])->b[1] >= 4) {
            lava_nozzle_glow_draw(0.25f, gun, nozzle, 0x7F7F3010);
            lava_nozzle_glow_draw(0.5f, gun, nozzle, 0x3F3F1808);
        } else {
            lava_nozzle_glow_draw(0.25f, gun, nozzle, 0x7F10307F);
            lava_nozzle_glow_draw(0.5f, gun, nozzle, 0x3F08183F);
        }
    }
    lava_pools_draw(gun);
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L01_00305AB8 */
