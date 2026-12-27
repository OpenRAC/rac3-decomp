#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
#include "structs/mp_hero.h"

/* NTSC-U version of `shield_spawn_mp`: f14 = 30 against PAL's 25 (60 Hz). */
/* localdecomp:start func_L39_00562850 */
#include "vu0.h"

extern struct Moby *moby_spawn_us(s32, s32);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec3_cross_us(void *, void *, void *);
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


/* Spawns the shield moby (class 0x1B37) for a player, clears the trail and lightning arc state,
   takes its axes from the moby's orientation and returns it. */
struct Moby *shield_spawn_mp_us(u8 *player)
{
    struct Moby *m;
    ShieldSpawnVarsMp *v;
    u8 *b;
    vu0_v4 *r2;

    m = moby_spawn_us(0x1B37, 0x80);
    if (m != 0) {
        v = m->pvar;
        v->player = player;
        m->update_dist = 0xFF;
        m->state = 1;
        m->mode_flags |= 0x41;
        mat3_from_euler_vu0_us(m->matrix, &m->rotation);
        {
            s32 j;

            for (j = 3; j >= 0; j--) {
                shield_trail_point_counts_mp_us[j] = 0;
            }
        }
        b = shield_trail_offsets_mp_us;
        vec_set_length_us(b, m->matrix, shield_trail_radius_mp_us);
        r2 = &m->matrix[2];
        D_L39_0024D740_00562850 = *r2;
        vec_set_length_us(b + 0x140, &m->matrix[1], shield_trail_radius_mp_us);
        shield_trail_axis_1_mp_us = m->matrix[0];
        vec_set_length_us(b + 0x280, r2, shield_trail_radius_mp_us);
        D_L39_0024D760_00562850 = m->matrix[1];
        vec_add_ba(b + 0x3C0, m->matrix, r2);
        vec_set_length_us(b + 0x3C0, b + 0x3C0, shield_trail_radius_mp_us);
        vec3_cross_us(D_L39_0024D770_00562850, b + 0x3C0, &m->matrix[1]);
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
        v->unk_00 = shield_charger_points_get();
        m->position = ((struct MpHero *)v->player)->position;
        v->unk_0C = -1;
        v->unk_10 = 0;
        v->unk_14 = 0x1E;
        {
            s32 j;

            for (j = 3; j >= 0; j--) {
                v->unk_18[j] = 0;
            }
        }
        {
            s32 j;

            for (j = 3; j >= 0; j--) {
                v->unk_20[j] = 0;
            }
        }
        moby_play_sound_mp(1, 0, m);
    }
    return m;
}
/* localdecomp:end func_L39_00562850 */
