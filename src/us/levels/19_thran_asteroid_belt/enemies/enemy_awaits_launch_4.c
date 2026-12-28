#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/moby.h"

#include "vu0.h"
#include "structs/sound.h"
extern void moby_point_position_us(struct Moby *a0, s32 a1, u8 *a2);
extern void vec_scale_us(void *, void *, f32);
s32 timer_tick_us(s32);
extern void moby_set_state(void *, int, int);
extern void moby_remove_us(void *);
void moby_killed_us(s32, s32, s32);
extern void moby_set_state(void *a0, s32 a1, s32 a2);
extern void moby_set_state(void *, s32, s32);

/* localdecomp:start func_L19_003C0E40 */

__asm__(".extern D_L19_001DE8C0, 4");
__asm__(".extern D_L19_001DE8C4, 4");
__asm__(".extern D_L19_001DE8C8, 4");
__asm__(".extern D_L19_001DE8CC, 4");
__asm__(".extern D_L19_001DE8D0, 4");
__asm__(".extern D_L19_001DE8D4, 4");
__asm__(".extern D_L19_001DE8D8, 4");
__asm__(".extern D_L19_001DE8DC, 4");
__asm__(".extern D_L19_001DE8E0, 4");
__asm__(".extern D_L19_001DE8E4, 4");
__asm__(".extern D_L19_001DF240_003C0E40, 4");
extern s32 launcher_show_aim_debug_us;
extern s32 launcher_hit_cooldown_frames_us;
extern f32 launcher_fire_speed_us;
extern s32 launcher_smoke_count_us;
extern f32 launcher_smoke_size_min_us;
extern f32 launcher_smoke_size_max_us;
extern f32 launcher_smoke_growth_us;
extern f32 launcher_smoke_spread_us;
extern f32 launcher_smoke_speed_min_us;
extern f32 launcher_smoke_speed_max_us;
extern s32 D_L19_001DF240_003C0E40;
extern s32 D_L19_001DF240_003C0E40_b;
extern u8 hero_position_us[];
extern u8 sound_slots_base_us[];

extern s32 level_chunk_is_current_at(void *);
extern f32 vec_distance_xy_us(void *, void *);
extern void draw_callback2_add(void (*)(u8 *), struct Moby *);
extern void launcher_aim_debug_draw(u8 *);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void func_003BF4F8(void *, void *);
extern void moby_colour_pulse_update_us(void *, void *);
extern void launcher_init(struct Moby *);
extern s32 point_in_cuboid_us(void *, s32, s32);
extern s32 moby_group_count(s32, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 launcher_count_waiting(struct Moby *);
extern void launcher_next_aim(void *);
extern void sound_stop_us(s32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern void quat_from_axis_rotation_us(void *, s32, f32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 anim_frame_reached_us(void *, f32);
extern f32 angle_add_us(f32, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern u8 *launcher_find_waiting(struct Moby *);
extern void enemy_launch(u8 *, vu0_q *, f32 *);
extern f32 rand_range_us(f32, f32);
extern f32 rand_angle_us(void);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern s32 particle_spawn_three_phase_us(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern void get_moby_color_us(void *, s32 *, s32 *, s32 *);
extern void int_approach(void *, s32, s32);
extern void moby_set_colour(void *, s32, s32, s32);
extern s32 func_L01_0032FE90_003C0E40(u8 *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void crate_debris_spawn_us(void *, s32, void *, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);

/* Update of the launcher that fires enemies: waits to be activated, turns to its next aim point,
   fires a waiting group member with smoke, and when its health is gone smokes, changes color and
   explodes. */
void launcher_update_us(struct Moby *obj) {
    struct LauncherVars *p;
    struct MobyHit *e;
    u8 *s;
    s32 z, y, x;
    vu0_v4 v90;
    vu0_v4 va0;
    vu0_v4 vb0;
    vu0_v4 vc0;
    s32 i;
    s32 col;
    f32 r;
    f32 w;
    f32 q;
    f32 q2;

    if (level_chunk_is_current_at(&obj->position) != 0) {
        if (obj->state == 0 && vec_distance_xy_us(&obj->position, hero_position_us) < 9.0f) {
            moby_remove_us(obj);
            return;
        }
        p = obj->pvar;
        if (launcher_show_aim_debug_us != 0)
            draw_callback2_add(launcher_aim_debug_draw, obj);
        e = damage_queue_get(obj, 0x1170000, 0);
        if (e != 0) {
            if (D_L19_001DF240_003C0E40 >= p->unk_A4) {
                moby_play_sound_us(2, 0, obj);
                p->damage.health = p->damage.health - e->damage;
                if (p->damage.health <= 0.0f)
                    moby_set_state(obj, 5, -1);
                p->pulse.to[0] = 0xFF;
                func_003BF4F8(obj, &p->pulse);
                p->unk_A4 = D_L19_001DF240_003C0E40_b + launcher_hit_cooldown_frames_us;
            }
            obj->hit = 0xFF;
        }
        if (obj->state != 5)
            moby_colour_pulse_update_us(obj, &p->pulse);
        if (obj->state == 0)
            launcher_init(obj);
        switch (obj->state) {
        case 1:
            if ((D_L19_001DF240_003C0E40_b & 0x1F) == (((s32)obj >> 8) & 0x1F)) {
                if ((p->cuboid_index == -1 || point_in_cuboid_us(hero_position_us, p->cuboid_index, 0)) &&
                    (p->group == -1 || moby_group_count(p->group, -1, 0) == 0))
                    moby_set_state(obj, 2, -1);
            }
            break;
        case 2:
            if (moby_state_entered(obj) != 0) {
                if (p->unk_90 < 10)
                    p->unk_94 = (s32)((f32)p->unk_90 * 60.0f);
                else
                    p->unk_94 = p->unk_90;
            }
            timer_tick_us((s32)(&p->unk_94));
            if (p->unk_98 != 0 && p->unk_94 <= 0 &&
                (D_L19_001DF240_003C0E40_b & 0xF) == (((s32)obj >> 8) & 0xF) && launcher_count_waiting(obj) > 0)
                moby_set_state(obj, 3, -1);
            break;
        case 3:
            if (moby_state_entered(obj) != 0) {
                if (p->slot == -1 ||
                    ((struct SoundSlot *)(sound_slots_base_us + (p->slot << 7)))->owner != obj ||
                    ((struct SoundSlot *)(sound_slots_base_us + (p->slot << 7)))->state == 0)
                    p->slot = moby_play_sound_us(1, 4, obj);
                launcher_next_aim(obj);
            }
            angle_approach(&p->unk_B0, p->rate_AC, &p->goal_A8, DEG_TO_RAD(1.5f) * NTSC_FRAME_TIME, DEG_TO_RAD(1.5f) * NTSC_FRAME_TIME, DEG_TO_RAD(90.0f) * NTSC_FRAME_TIME, 0);
            quat_from_axis_rotation_us(p->unk_D0, 2, p->unk_B0);
            angle_approach(&p->angle_x, p->rate_B8, &p->goal_B4, DEG_TO_RAD(1.5f) * NTSC_FRAME_TIME, DEG_TO_RAD(1.5f) * NTSC_FRAME_TIME, DEG_TO_RAD(90.0f) * NTSC_FRAME_TIME, 0);
            quat_from_axis_rotation_us(p->unk_110, 1, 1.5707964f - p->angle_x);
            if (obj->state_time >= 0x3D && __builtin_fabsf(p->goal_B4) < (DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME) &&
                __builtin_fabsf(p->goal_A8) < (DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME)) {
                if (p->slot != -1 &&
                    ((struct SoundSlot *)(sound_slots_base_us + (p->slot << 7)))->owner == obj &&
                    ((struct SoundSlot *)(sound_slots_base_us + (p->slot << 7)))->state != 0)
                    sound_stop_us(p->slot);
                p->slot = -1;
                moby_set_state(obj, 4, -1);
            }
            break;
        case 4:
            if (moby_state_entered(obj) != 0) {
                if (obj->cur_seq != 1)
                    moby_anim_blend_us(obj, 1, 0, 0);
                p->unk_98 = p->unk_98 - 1;
            }
            if (anim_frame_reached_us(obj, 8.0f) != 0) {
                dir_from_angles_us(&v90, launcher_fire_speed_us, angle_add_us(obj->rotation.z, p->unk_B0), p->angle_x);
                moby_point_position_us(obj, 2, (u8 *)&va0);
                s = launcher_find_waiting(obj);
                if (s != 0) {
                    enemy_launch(s, (vu0_q *)&va0, (f32 *)&v90);
                    moby_play_sound_us(0, 0, obj);
                    for (i = 0; i < launcher_smoke_count_us; i++) {
                        vec_scale_us(&vb0, &v90, rand_range_us(launcher_smoke_speed_min_us, launcher_smoke_speed_max_us));
                        r = rand_angle_us();
                        dir_from_angles_us(&vc0, launcher_smoke_spread_us, r, rand_angle_us());
                        vec_add_ab(&vb0, &vb0, &vc0);
                        w = rand_range_us(launcher_smoke_size_min_us, launcher_smoke_size_max_us);
                        qzero(&vc0);
                        vb0.w = w;
                        vc0.w = w + launcher_smoke_growth_us;
                        col = colour_lerp_us(0x60202020, 0x60707070, rand_range_us(0.0f, 1.0f));
                        particle_spawn_three_phase_us(&va0, &vb0, &vc0, col, 0x30707070, 5, rand_below_us(0x1E) + 0x1E, 5, -1);
                    }
                }
            }
            if ((obj->anim_flags & 2) && obj->prev_seq == obj->cur_seq) {
                if (obj->prev_seq != 0)
                    moby_anim_blend_us(obj, 0, 0, 0);
                moby_set_state(obj, 2, -1);
            }
            break;
        case 5:
            if (p->slot != -1 &&
                ((struct SoundSlot *)(sound_slots_base_us + (p->slot << 7)))->owner == obj &&
                ((struct SoundSlot *)(sound_slots_base_us + (p->slot << 7)))->state != 0)
                sound_stop_us(p->slot);
            p->slot = -1;
            if (-(DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME) < p->angle_x) {
                angle_approach(&p->angle_x, -DEG_TO_RAD(90.0f), &p->goal_B4, DEG_TO_RAD(1.5f) * NTSC_FRAME_TIME, DEG_TO_RAD(1.5f) * NTSC_FRAME_TIME, DEG_TO_RAD(90.0f) * NTSC_FRAME_TIME, 0);
                quat_from_axis_rotation_us(p->unk_110, 1, 1.5707964f - p->angle_x);
            }
            if (obj->state_time < 0x3C0) {
                vu0_v4 *pv = &v90;
                qzero(&v90);
                v90.z = rand_range_us(NTSC_FRAME_TIME, 0.025000002f);
                qzero(&va0);
                v90.w = 0.1f;
                va0.w = 0.2f;
                q = rand_angle_us();
                q2 = rand_range_us(-0.15f, 0.15f);
                vb0.x = fast_cos_us(q) * q2;
                vb0.y = fast_sin_us(q) * q2;
                vb0.z = 0.5f;
                vec_add_ba(&vb0, &vb0, &obj->position);
                particle_spawn_three_phase_us(&vb0, pv, &va0, 0x75000000, 0x60404040,
                                  rand_int_us(5, 10), rand_int_us(0x3C, 0x64),
                                  rand_int_us(0x14, 0x28), -1);
            }
            get_moby_color_us(obj, &x, &y, &z);
            int_approach(&x, 0, 2);
            int_approach(&z, 0, 2);
            int_approach(&y, 0, 2);
            moby_set_colour(obj, x, y, z);
            if (p->damage.health < -1.0f)
                moby_set_state(obj, 6, -1);
            break;
        case 6:
            qzero(&v90);
            if (p->slot != -1 &&
                ((struct SoundSlot *)(sound_slots_base_us + (p->slot << 7)))->owner == obj &&
                ((struct SoundSlot *)(sound_slots_base_us + (p->slot << 7)))->state != 0)
                sound_stop_us(p->slot);
            p->slot = -1;
            moby_play_sound_us(3, 0, obj);
            func_L01_0032FE90_003C0E40(&obj->position, 1.0f, 0, 8, 8, 8, 8, 10, 2, 0.0f, 0.0f, 2.0f,
                              0, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                              0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            crate_debris_spawn_us(obj, 0xFFFD, &v90, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, 0xB4, 0, 0, 0x23, 0, 3,
                              -1.0f, -1.0f, 1.0f, 1.0f);
            moby_killed_us((s32)obj, 0, 3);
            moby_remove_us(obj);
            return;
        }
        if (obj->state_time < 0xFFFF)
            obj->state_time = obj->state_time + 1;
    }
}
/* localdecomp:end func_L19_003C0E40 */
