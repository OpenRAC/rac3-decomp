#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_11.h"
#include "names/us/levels/shared.h"
#include "pvars/obani_moons.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/sound.h"
#include "structs/system_types.h"
#include "structs/cuboid.h"

/* localdecomp:start func_L11_00347638 */
#include "vu0.h"
extern struct Hero hero_us;
extern u8 sound_slots_base_us[];
extern u8 hero_position_us[];
extern s32 D_L11_001D6694_00347638;
extern s32 level_current_us;
extern f32 hero_state86_jump_height_obani_us;
extern f32 hero_state86_jump_gravity_obani_us;
__asm__(".extern D_L11_001DD1D8, 4");
extern f32 launch_pad_gravity_override_us;
__asm__(".extern D_L11_001DD1DC, 4");
extern f32 triangle_glare_life_max;
__asm__(".extern D_L11_001DD1E0, 4");
extern f32 triangle_glare_gravity_min;
__asm__(".extern D_L11_001DD1E4, 4");
extern f32 launch_pad_camera_angle_degrees_us;
__asm__(".extern D_L11_001DD1F0, 4");
extern vu0_v4 triangle_glare_corners __attribute__((section(".sdata")));
__asm__(".extern D_L11_001DE940_00347638, 4");
extern s32 D_L11_001DE940_00347638;
extern struct Moby *D_L11_001DEE1C_00347638;
__asm__(".extern D_L11_001DEF00_00347638, 4");
extern Cuboid *D_L11_001DEF00_00347638;
extern vu0_v4 D_L11_001E84E0_00347638;
extern void gravity_direction_us(void *, void *, s32);
extern void matrix_align_to_down(void *, void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void moby_remove_us(void *);
extern f32 fast_atan2_us(f32, f32);
extern void moby_set_state(void *, s32, s32);
extern void launch_pad_target_position(void *, void *);
extern s32 moby_play_sound_us(s32, s32, void *);
extern f32 vec_distance_xy_us(void *, void *);
extern void set_vector_length_xy_us(void *, void *, f32);
extern f32 vec_length_xy_us(void *);
extern f32 vec3_dot_us(void *, void *);
extern u8 *camera_volume_add_us(s32, s32);
extern void camera_volume_remove(s32, void *);
extern void moby_triangle_glare_spawn_us(void *);
extern void dist2_xy(void *, void *);
extern void sound_stop_us(s32);


/* Update of a launch pad. It first settles on the ground and turns towards its destination. When
   the hero is on it in state 0x86 and moving upwards, it computes a launch speed and deceleration
   that carry him to the destination, then steers him until he leaves that state. It also fades in
   and out with its linked moby and keeps its looping sound playing. */
void launch_pad_update_us(struct Moby *a0)
{
    struct LaunchPadVars *v = a0->pvar;
    vu0_v4 t[8];
    vu0_q x, y, r;
    f32 f20, f21, f22, d, zz;
#ifdef VERSION_KR
    f32 reach;
#endif
    s32 n;
    char buf[0x20];

    if (D_L11_001D6694_00347638 == 2) {
        return;
    }
    switch (a0->state) {
    case 0:
        a0->mode_flags |= 0x100;
        gravity_direction_us(&a0->position, &t[0], 0);
        matrix_align_to_down(&a0->matrix[0], &t[0], &t[1]);
        vec_set_length_us(&t[4], &a0->matrix[2], 0.5f);
        vec_set_length_us(&t[5], &a0->matrix[2], -4.0f);
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(a0->position));
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(t[4]));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(t[4]) : "j"(x));
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(t[5]));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(t[5]) : "j"(x));
        if (coll_line_us(&t[4], &t[5], 2, a0, 0) != 0) {
            a0->position = D_L11_001E84E0_00347638;
            vec_set_length_us(&t[5], &a0->matrix[2], -0.1f);
            __asm__("lqc2 %0, %1" : "=j"(y) : "m"(a0->position));
            __asm__("lqc2 %0, %1" : "=j"(x) : "m"(t[5]));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(x), "j"(y));
            __asm__("sqc2 %1, %0" : "=m"(a0->position) : "j"(r));
            gravity_direction_us(&a0->position, &t[6], 0);
            matrix_align_to_down(&a0->matrix[0], &t[6], &t[7]);
        }
        if (level_current_us == 0x10) {
            hero_state86_jump_gravity_obani_us = launch_pad_gravity_override_us;
        }
        n = v->cuboid_index;
        if (n != -1) {
            a0->rotation.z = fast_atan2_us(a0->position.x - D_L11_001DEF00_00347638[n].position.x,
                                                a0->position.y - D_L11_001DEF00_00347638[n].position.y);
        } else {
            if (v->moby_index == n) {
                moby_remove_us(a0);
                return;
            }
            a0->rotation.z = fast_atan2_us(a0->position.x - D_L11_001DEE1C_00347638[v->moby_index].position.x,
                                                a0->position.y - D_L11_001DEE1C_00347638[v->moby_index].position.y);
        }
        v->sound = -1;
        a0->update_dist = 0xFF;
        a0->mode_flags |= 0x2000;
        moby_set_state(a0, 1, -1);
        break;
    case 1:
        if (hero_us.ground_moby == a0) {
            launch_pad_target_position(a0, &v->unk_20);
            hero_state86_jump_height_obani_us = (v->unk_20.z - hero_us.pos.z) * 2.5f;
            if (hero_state86_jump_height_obani_us < 37.0f) {
                hero_state86_jump_height_obani_us = 37.0f;
            }
        }
        if (hero_us.state == 0x86) {
            if (hero_us.ground_moby != a0) {
                break;
            }
            zz = hero_us.intended_vel.z;
            f21 = 0.0f;
            if (f21 < zz) {
                moby_play_sound_us(1, 0, a0);
                f22 = 0.5f;
                if (level_current_us == 0x10) {
                    f22 = 0.3f;
                }
                d = vec_distance_xy_us(&hero_us.pos, &v->unk_20);
                __asm__("lqc2 %0, %1" : "=j"(y) : "m"(hero_us.pos));
                f20 = hero_state86_jump_gravity_obani_us;
                __asm__("lqc2 %0, %1" : "=j"(x) : "m"(v->unk_20));
                __asm__("vsub.xyz %0, %1, %2" : "=j"(r) : "j"(x), "j"(y));
#ifdef VERSION_KR
                reach = d * 0.00027777778450399637f;
#else
                f20 = f20 * 0.00027777778450399637f;
#endif
                __asm__("sqc2 %1, %0" : "=m"(t[0]) : "j"(r));
                t[0].z = f21;
#ifdef VERSION_KR
                f20 = f20 * reach;
#else
                f20 = f20 * d;
#endif
                f20 = f20 * f22;
                f20 = f20 / hero_state86_jump_height_obani_us;
                set_vector_length_xy_us(&v->unk_10, &t[0], sqrt_asm((f20 + f20) * d));
                set_vector_length_xy_us(&hero_us.intended_vel, &hero_us.intended_vel, f21);
                v->unk_0C = f20;
                moby_set_state(a0, 2, -1);
            }
        } else if ((D_L11_001DE940_00347638 & 0xF) == (((s32)a0 >> 8) & 0xF)) {
            if (v->moby_index != -1 && (D_L11_001DEE1C_00347638[v->moby_index].mode_flags & 1) != 0) {
                moby_set_state(a0, 3, -1);
            }
        }
        break;
    case 2:
        if (hero_us.state == 0x86) {
            f21 = vec_length_xy_us(&v->unk_10);
            if (vec_distance_xy_us(&hero_us.pos, &v->unk_20) < 0.5f) {
                f21 = 0.0f;
            } else {
                f20 = 0.0f;
                if (f21 != f20) {
                    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(hero_us.pos));
                    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(v->unk_20));
                    __asm__("vsub.xyz %0, %1, %2" : "=j"(r) : "j"(x), "j"(y));
                    __asm__("sqc2 %1, %0" : "=m"(t[0]) : "j"(r));
                    t[0].z = f20;
                    if (vec3_dot_us(&t[0], &v->unk_10) < f20) {
                        f21 = 0.0f;
                    }
                }
            }
            f21 = f21 - v->unk_0C;
            set_vector_length_xy_us(&v->unk_10, &v->unk_10, f21);
            set_vector_length_xy_us(&hero_us.intended_vel, &hero_us.intended_vel, 0.0f);
            *(vu0_q *)&hero_us.carry_accum = *(vu0_q *)&v->unk_10;
            hero_us.carry_accum.w = 0.0f;
            if (f21 != 0.0f) {
                hero_us.move_angle = fast_atan2_us(v->unk_10.x, v->unk_10.y);
            }
            hero_us.invulnerable_frames = 10;
            if (level_current_us == 0x11) {
                if (v->unk_38 == 0) {
                    LaunchPadCameraVolume *p = camera_volume_add_us(0, 5);
                    v->volume = p;
                    if (p != 0) {
                        v->unk_38 = 1;
                        *(vu0_q *)&p->unk_20 = *(vu0_q *)&triangle_glare_corners;
                        ((LaunchPadCameraVolume *)v->volume)->unk_00 = triangle_glare_life_max;
                        ((LaunchPadCameraVolume *)v->volume)->unk_04 = triangle_glare_gravity_min;
                        ((LaunchPadCameraVolume *)v->volume)->unk_0C = launch_pad_camera_angle_degrees_us * DEG_TO_RAD(1.0f);
                        ((LaunchPadCameraVolume *)v->volume)->unk_1E = 1;
                        ((LaunchPadCameraVolume *)v->volume)->unk_1A = 1;
                    }
                }
            }
        } else {
            if (v->unk_38 != 0) {
                ((LaunchPadCameraVolume *)v->volume)->unk_1A = 0;
                camera_volume_remove(0, v->volume);
                v->unk_38 = 0;
            }
            moby_set_state(a0, 1, -1);
        }
        break;
    case 3: {
        u8 *e = (u8 *)D_L11_001DEE1C_00347638 + (v->moby_index << 8);
        s32 t23;
        if ((((LaunchPadUpdateData *)e)->unk_34 & 1) != 0 && (u8)(t23 = a0->opacity) != 0) {
            a0->collision = 0;
            if ((u8)t23 >= 4) {
                a0->opacity = t23 - 4;
            } else {
                a0->opacity = 0;
            }
        } else if ((((e[0x34]) ^ 1) & 1) != 0) {
            t23 = a0->opacity;
            if ((u32)t23 < 0x7C) {
                a0->opacity = t23 + 4;
            } else {
                a0->opacity = 0x80;
                moby_set_state(a0, 1, -1);
                a0->collision = a0->pclass->collision;
            }
        }
        break;
    }
    }
    if (a0->in_view != 0) {
        if (a0->state != 3) {
            moby_triangle_glare_spawn_us(a0);
        }
    }
    if (level_current_us == 0x10) {
        dist2_xy(hero_position_us, &a0->position);
    }
    if (((((u8)a0->mode_flags) ^ 1) & 1) != 0 && a0->collision != 0) {
        s32 s = v->sound;
        if (s != -1) {
            struct SoundSlot *e = (struct SoundSlot *)(sound_slots_base_us + (s << 7));
            if (e->owner == a0 && e->state != 0) {
                return;
            }
        }
        v->sound = moby_play_sound_us(0, 4, a0);
        return;
    }
    {
        s32 s = v->sound;
        if (s != -1) {
            struct SoundSlot *e = (struct SoundSlot *)(sound_slots_base_us + (s << 7));
            if (e->owner == a0 && e->state != 0) {
                sound_stop_us(s);
            }
        }
        v->sound = -1;
    }
}
/* localdecomp:end func_L11_00347638 */
