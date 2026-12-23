#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00563370 (src/levels/shared/L39_00563370.c): f14 = 30 against PAL's 25 (60 Hz) */
/* localdecomp:start func_L39_00562850 */
#include "vu0.h"

extern u8 *func_003BCFB0(s32, s32);
extern void func_00388BD0(void *, void *);
extern void func_00388830(void *, void *, f32);
extern void func_00388758(void *, void *, void *);
extern void shield_charger_points(s32);
extern f32 shield_charger_points_get(void);
extern void moby_play_sound_mp(s32, s32, void *);
extern f32 shield_trail_radius_mp_us;
__asm__(".extern D_L39_0024B628, 4");
extern f32 shield_arc_alpha_scale_mp_us;
extern u8 shield_trail_offsets_mp_us[];
extern vu0_v4 D_L39_0024D740_00562850 __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024D740_00562850, 16");
extern vu0_v4 shield_trail_axis_1_mp_us __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024D750, 16");
extern vu0_v4 D_L39_0024D760_00562850 __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024D760_00562850, 16");
extern u8 D_L39_0024D770_00562850[] __attribute__((section(".sdata")));
extern s32 shield_trail_point_counts_mp_us[] __attribute__((section(".sdata")));
extern s32 shield_sparkle_particles_mp_us[] __attribute__((section(".sdata")));
extern s16 shield_arc_frames_left_mp_us[] __attribute__((section(".sdata")));

typedef struct {
    f32 f0;
    s32 pad4[2];
    s32 fC;
    s32 f10;
    s32 f14;
    s16 a18[4];
    s32 a20[4];
    s32 pad30[4];
    u8 *f40;
} ShieldSpawnVarsMp;

u8 *shield_spawn_mp(u8 *arg0)
{
    u8 *m;
    ShieldSpawnVarsMp *v;
    u8 *b;
    vu0_v4 *r2;

    m = func_003BCFB0(0x1B37, 0x80);
    if (m != 0) {
        v = *(ShieldSpawnVarsMp **)(m + 0x68);
        v->f40 = arg0;
        m[0x30] = 0xFF;
        m[0x20] = 1;
        *(u16 *)(m + 0x34) |= 0x41;
        func_00388BD0(m + 0xC0, m + 0xF0);
        {
            s32 j;

            for (j = 3; j >= 0; j--) {
                shield_trail_point_counts_mp_us[j] = 0;
            }
        }
        b = shield_trail_offsets_mp_us;
        func_00388830(b, m + 0xC0, shield_trail_radius_mp_us);
        r2 = (vu0_v4 *)(m + 0xE0);
        D_L39_0024D740_00562850 = *r2;
        func_00388830(b + 0x140, m + 0xD0, shield_trail_radius_mp_us);
        shield_trail_axis_1_mp_us = *(vu0_v4 *)(m + 0xC0);
        func_00388830(b + 0x280, r2, shield_trail_radius_mp_us);
        D_L39_0024D760_00562850 = *(vu0_v4 *)(m + 0xD0);
        vec_add_ba(b + 0x3C0, m + 0xC0, r2);
        func_00388830(b + 0x3C0, b + 0x3C0, shield_trail_radius_mp_us);
        func_00388758(D_L39_0024D770_00562850, b + 0x3C0, m + 0xD0);
        {
            s32 j;

            for (j = 7; j >= 0; j--) {
                shield_sparkle_particles_mp_us[j] = 0;
            }
        }
        {
            s32 j;

            for (j = 4; j >= 0; j--) {
                shield_arc_frames_left_mp_us[j] = 0;
            }
        }
        shield_arc_alpha_scale_mp_us = 1.0f;
        shield_charger_points(0);
        v->f0 = shield_charger_points_get();
        *(vu0_v4 *)(m + 0x10) = *(vu0_v4 *)(v->f40 + 0xA0);
        v->fC = -1;
        v->f10 = 0;
        v->f14 = 0x1E;
        {
            s32 j;

            for (j = 3; j >= 0; j--) {
                v->a18[j] = 0;
            }
        }
        {
            s32 j;

            for (j = 3; j >= 0; j--) {
                v->a20[j] = 0;
            }
        }
        moby_play_sound_mp(1, 0, m);
    }
    return m;
}
/* localdecomp:end func_L39_00562850 */
