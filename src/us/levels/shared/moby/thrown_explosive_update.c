#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_moby.h"
#include "structs/moby_types.h"
#include "structs/moby.h"
#include "structs/particle.h"

/* localdecomp:start func_L08_003A7CE8 */
#include "vu0.h"


extern void thrown_explosive_move_us(struct Moby *);
extern void thrown_explosive_tint_us(struct Moby *);
extern f32 angle_add_us(f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 rand_angle_us(void);
extern struct Particle *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern u8 D_L08_001D66B0_003A7CE8[8];
extern u8 *D_L08_0021ECBC_003A7CE8[];
extern s32 rand_below_us(s32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern void particle_spawn_cold_splash(void *, void *, f32, s32, s32, s16, s32);
extern void ball_damage_pushed(void *, void *, s32, s32, s32, s32, f32, f32, f32);
extern void vec_jitter_us(void *, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern struct Particle *particle_spawn_three_phase_us(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern void moby_remove_us(void *);

extern f32 D_L08_001DE2EC_003A7CE8;
__asm__(".extern D_L08_001DE2EC_003A7CE8, 4");
extern s32 D_L08_001DE2F4_003A7CE8;
__asm__(".extern D_L08_001DE2F4_003A7CE8, 4");
extern s32 D_L08_001DE2F8_003A7CE8;
__asm__(".extern D_L08_001DE2F8_003A7CE8, 4");
extern f32 D_L08_001DE2FC_003A7CE8;
__asm__(".extern D_L08_001DE2FC_003A7CE8, 4");
extern f32 D_L08_001DE300_003A7CE8;
__asm__(".extern D_L08_001DE300_003A7CE8, 4");
extern f32 D_L08_001DE304_003A7CE8;
__asm__(".extern D_L08_001DE304_003A7CE8, 4");
extern f32 thrown_explosive_burst_speed_min_us;
__asm__(".extern D_L08_001DE308, 4");
extern f32 thrown_explosive_burst_speed_max_us;
__asm__(".extern D_L08_001DE30C, 4");
extern f32 thrown_explosive_burst_rise_min_us;
__asm__(".extern D_L08_001DE310, 4");
extern f32 thrown_explosive_burst_rise_max_us;
__asm__(".extern D_L08_001DE314, 4");
extern f32 thrown_explosive_burst_gravity_us;
__asm__(".extern D_L08_001DE318, 4");
extern f32 thrown_explosive_particle_start_size_us;
__asm__(".extern D_L08_001DE31C, 4");
extern f32 thrown_explosive_particle_end_size_us;
__asm__(".extern D_L08_001DE320, 4");
extern s32 thrown_explosive_start_color_from_us;
__asm__(".extern D_L08_001DE324, 4");
extern s32 thrown_explosive_end_color_from_us;
__asm__(".extern D_L08_001DE328, 4");
extern s32 thrown_explosive_start_color_to_us;
__asm__(".extern D_L08_001DE32C, 4");
extern s32 thrown_explosive_end_color_to_us;
__asm__(".extern D_L08_001DE330, 4");
extern s32 thrown_explosive_particle_fade_in_ticks_us;
__asm__(".extern D_L08_001DE334, 4");
extern s32 thrown_explosive_particle_blend_ticks_us;
__asm__(".extern D_L08_001DE338, 4");
extern s32 thrown_explosive_particle_fade_out_min_us;
__asm__(".extern D_L08_001DE33C, 4");
extern s32 thrown_explosive_particle_fade_out_max_us;
__asm__(".extern D_L08_001DE340, 4");
extern f32 D_L08_001DE344;
__asm__(".extern D_L08_001DE344, 4");

/* Update of a thrown explosive: in state 0 it flies, tumbles, changes color and trails embers; in
   state 1 it damages everything nearby, bursts into particles and removes itself. */
void thrown_explosive_update_us(struct Moby *m) {
    vu0_v4 pos;
    vu0_v4 vel;
    vu0_v4 end;
    struct ThrownExplosiveVars *vars = *(f32 **)&m->pvar;
    s32 i, j, c1, c2;

    switch (m->state) {
    case 0: {
        struct Particle *p;
        f32 speed;

        thrown_explosive_move_us(m);
        m->rotation.x = angle_add_us(m->rotation.x, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        m->rotation.y = angle_add_us(m->rotation.y, DEG_TO_RAD(850.0f) * NTSC_FRAME_TIME);
        thrown_explosive_tint_us(m);
        vec_scale_us(&pos, vars, -0.75f);
        p = particle_spawn_ember_us(&*(vu0_q *)&m->position, D_L08_001D66B0_003A7CE8, 6, 0x2F, 0xFF90, (s32)rand_angle_us(), 157500.0f, -1000.0f, 0.95f, 0.0f, 0.0f);
        if (p != 0) {
            p->texture = D_L08_0021ECBC_003A7CE8[0][0];
        }
        p = particle_spawn_ember_us(&*(vu0_q *)&m->position, D_L08_001D66B0_003A7CE8, 6, 0x2F, 0x10A182, (s32)rand_angle_us(), 126000.0078125f, -1000.0f, 0.95f, 0.0f, 0.0f);
        if (p != 0) {
            p->texture = D_L08_0021ECBC_003A7CE8[0][0];
        }
        if (rand_below_us(3) == 0) {
            vu0_q q;
            __asm__("vmr32.xyzw %0, $vf0" : "=j"(q));
            __asm__("sqc2 %1, %0" : "=m"(vel) : "j"(q));
            vec_set_length_us(&vel, &vel, -rand_range_us(0.1f, 0.2f));
            speed = rand_range_us(0.75f, 0.8f) * 210000.0f;
            particle_spawn_cold_splash(&*(vu0_q *)&m->position, &vel, speed, 0x6412A182, 0x12A178, rand_int_us(120, 240), 0);
        }
        break;
    }
    case 1: {
        struct Particle *p;
        f32 angle, speed, z, r, len;
#ifdef VERSION_KR
        f32 way_x, way_y;
#endif

        if (vars->damage > 0.0f) {
            ball_damage_pushed(m, &*(vu0_q *)&m->position, 1, 0, 1, 0, D_L08_001DE2EC_003A7CE8, vars->damage, 1.0f);
        }
        for (i = 0; i < D_L08_001DE2F4_003A7CE8; i++) {
            *(vu0_q *)&pos = *(vu0_q *)&m->position;
            vec_jitter_us(&pos, D_L08_001DE2FC_003A7CE8);
            angle = rand_angle_us();
            speed = rand_range_us(thrown_explosive_burst_speed_min_us, thrown_explosive_burst_speed_max_us);
            z = rand_range_us(thrown_explosive_burst_rise_min_us, thrown_explosive_burst_rise_max_us);
#ifdef VERSION_KR
            len = rand_range_us(0.0f, D_L08_001DE344) * NTSC_FRAME_TIME;
#else
            speed *= NTSC_FRAME_TIME;
            len = rand_range_us(0.0f, D_L08_001DE344) * NTSC_FRAME_TIME;
#endif
            vec_scale_us(&vel, D_L08_001D66B0_003A7CE8, len);
#ifdef VERSION_KR
            way_x = fast_cos_us(angle) * NTSC_FRAME_TIME;
            vel.x += way_x * speed;
            way_y = fast_sin_us(angle) * NTSC_FRAME_TIME;
            vel.y += way_y * speed;
#else
            vel.x += fast_cos_us(angle) * speed;
            vel.y += fast_sin_us(angle) * speed;
#endif
            vel.z += z * NTSC_FRAME_TIME;
            end = vel;
            end.z -= thrown_explosive_burst_gravity_us * 0.00027777778f * (f32)thrown_explosive_particle_blend_ticks_us;
            for (j = 0; j < D_L08_001DE2F8_003A7CE8; j++) {
                r = rand_range_us(0.5f, 1.5f);
                vel.w = r * thrown_explosive_particle_start_size_us;
                end.w = r * thrown_explosive_particle_end_size_us;
                vec_jitter_us(&pos, D_L08_001DE300_003A7CE8);
                vec_jitter_us(&end, D_L08_001DE304_003A7CE8 * NTSC_FRAME_TIME);
                c1 = colour_lerp_us(thrown_explosive_start_color_from_us, thrown_explosive_start_color_to_us, rand_range_us(0.0f, 1.0f));
                c2 = colour_lerp_us(thrown_explosive_end_color_from_us, thrown_explosive_end_color_to_us, rand_range_us(0.0f, 1.0f));
                p = particle_spawn_three_phase_us(&pos, &vel, &end, c1, c2, thrown_explosive_particle_fade_in_ticks_us, thrown_explosive_particle_blend_ticks_us,
                                      (s32)rand_range_us((f32)thrown_explosive_particle_fade_out_min_us, (f32)thrown_explosive_particle_fade_out_max_us), -1);
                if (p != 0 && rand_below_us(2) != 0) {
                    p->blend = 0x48;
                }
            }
        }
        moby_remove_us(m);
        break;
    }
    }
}
/* localdecomp:end func_L08_003A7CE8 */
