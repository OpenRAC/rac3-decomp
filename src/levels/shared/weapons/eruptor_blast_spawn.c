#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_0038B9A8 */
#include "structs/moby.h"
typedef int u128_38B9A8 __attribute__((mode(TI)));
extern float eruptor_ring_scale __attribute__((section(".sdata")));
extern float eruptor_dome_scale_y __attribute__((section(".sdata")));
extern float eruptor_dome_scale_x __attribute__((section(".sdata")));
extern s32 D_L01_001DDF34 __attribute__((section(".sdata")));
extern s32 eruptor_grow_radius __attribute__((section(".sdata")));
extern s32 eruptor_warp_duration __attribute__((section(".sdata")));
extern s32 eruptor_warp_timer;
extern float eruptor_band_angle_1;
extern float eruptor_band_angle_2;
extern float eruptor_band_angle_3;
extern float eruptor_band_angle_4;
extern float eruptor_band_angle_5;
extern float eruptor_band_angle_6;
extern float eruptor_band_angle_7;
extern float eruptor_band_angle_8;
extern float eruptor_band_angle_9;
extern float eruptor_band_angle_10;
extern float eruptor_band_angle_11;
extern float eruptor_band_angle_12;
__asm__(".extern D_L01_001DDF30, 4");
__asm__(".extern D_L01_001DDF34, 4");
__asm__(".extern D_L01_001DDF38, 4");
__asm__(".extern D_L01_001DDF44, 4");
__asm__(".extern D_L01_001DDF48, 4");
__asm__(".extern D_L01_001DDF4C, 4");
/* eruptor_blast_spawn: spawns the Eruptor's blast (class 0x1888) at a position, with the ground
   point and the charge's pvars (open-rac-engine symbols.toml; its timer counts from 105). */
struct Moby *eruptor_blast_spawn(u128_38B9A8 *position, u128_38B9A8 *ground, u128_38B9A8 *charge_vars) {
    extern struct Moby *moby_spawn(s32, s32);
    extern float rand_angle(void);
    struct Moby *blast = moby_spawn(0x1888, 0x80);
    if (blast) {
        /* The pvars are written through byte offsets: a struct's fields (MEM_IN_STRUCT_P to cc1)
           don't conflict with the scalar globals, so cc1 moves those stores past them and the order
           is lost. The Nitro blast's at `nitro_blast_spawn` are the same fields 0x10 lower. */
        u8 *vars = blast->pvar;
        *(u128_38B9A8 *)&blast->position = *position;
        ((u8 *)blast)[0x30] = 255;
        blast->draw_dist = 255;
        blast->state = 0;
        *(s32 *)(vars + 0x24) = 0x57;        /* the Nitro blast's 83 */
        *(f32 *)(vars + 0x28) = 2.0f;        /* its push 1.5 */
        *(s32 *)(vars + 0x2C) = 0x19;
        *(s32 *)(vars + 0x20) = 0;
        D_L01_001DDF34 = 0;
        eruptor_grow_radius = 0;
        *(s32 *)(vars + 0x30) = 0x50;
        *(f32 *)(vars + 0x34) = 1.0f;
        eruptor_ring_scale = 1.0f;
        *(u128_38B9A8 *)(vars + 0x10) = *ground;
        *(s32 *)(vars + 0x3C) = 0x11;
        eruptor_dome_scale_y = 1.0f;
        eruptor_dome_scale_x = 1.0f;
        *(u128_38B9A8 *)vars = *charge_vars;
        eruptor_warp_timer = (eruptor_warp_duration * 5 + 2) / 6;
        *(s32 *)(vars + 0x38) = -1;
        eruptor_band_angle_1 = rand_angle();
        eruptor_band_angle_2 = rand_angle();
        eruptor_band_angle_3 = rand_angle();
        eruptor_band_angle_4 = rand_angle();
        eruptor_band_angle_5 = rand_angle();
        eruptor_band_angle_6 = rand_angle();
        eruptor_band_angle_7 = rand_angle();
        eruptor_band_angle_8 = rand_angle();
        eruptor_band_angle_9 = rand_angle();
        eruptor_band_angle_10 = rand_angle();
        eruptor_band_angle_11 = rand_angle();
        eruptor_band_angle_12 = rand_angle();
    }
    return blast;
}
/* localdecomp:end func_L01_0038B9A8 */
