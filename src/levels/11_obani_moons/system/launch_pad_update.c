#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_11.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_11.h"
#include "names/levels/shared.h"
#include "pvars/obani_moons.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/sound.h"
#include "structs/globals_gameplay.h"
#include "structs/system_types.h"
#include "structs/cuboid.h"

/* localdecomp:start func_L11_00348538 */
#include "vu0.h"
extern struct Hero hero;
extern u8 sound_slots_base[];
extern u8 hero_position[];
extern s32 game_mode_obani;
extern s32 level_current;
extern f32 hero_state86_jump_height;
extern f32 hero_state86_jump_gravity;
__asm__(".extern D_L11_001DD1A8, 4");
extern f32 launch_pad_gravity_override;
__asm__(".extern D_L11_001DD1AC, 4");
extern f32 D_L11_001DD1AC;
__asm__(".extern D_L11_001DD1B0, 4");
extern f32 D_L11_001DD1B0;
__asm__(".extern D_L11_001DD1B4, 4");
extern f32 launch_pad_camera_angle_degrees;
__asm__(".extern D_L11_001DD1C0, 4");
extern vu0_v4 D_L11_001DD1C0 __attribute__((section(".sdata")));
__asm__(".extern D_L11_001DE940, 4");
extern s32 frame_counter;
extern struct Moby *moby_array;
__asm__(".extern D_L11_001DEF00, 4");
extern Cuboid *cuboids;
extern vu0_v4 coll_hit_point_obani;
extern void gravity_direction(void *, void *, s32);
extern void matrix_align_to_down(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void moby_remove(void *);
extern f32 fast_atan2(f32, f32);
extern void moby_set_state(void *, s32, s32);
extern void launch_pad_target_position(void *, void *);
extern s32 moby_play_sound(s32, s32, void *);
extern f32 vec_distance_xy(void *, void *);
extern void set_vector_length_xy(void *, void *, f32);
extern f32 vec_length_xy(void *);
extern f32 vec3_dot(void *, void *);
extern u8 *camera_volume_add(s32, s32);
extern void camera_volume_remove(s32, void *);
extern void moby_triangle_glare_spawn(void *);
extern void dist2_xy(void *, void *);
extern void sound_stop(s32);


/* Update of a launch pad. It first settles on the ground and turns towards its destination. When
   the hero is on it in state 0x86 and moving upwards, it computes a launch speed and
   deceleration that carry him to the destination, then steers him until he leaves that state. It
   also fades in and out with its linked moby and keeps its looping sound playing. */
void launch_pad_update(struct Moby *moby)
{
    struct LaunchPadVars *pvars = moby->pvar;
    vu0_v4 t[8];
    vu0_q x, y, r;
    f32 f20, f21, f22, distance, zz;
    s32 cuboid_index;
    char buf[0x20];

    if (game_mode_obani == 2) {
        return;
    }
    switch (moby->state) {
    case 0:
        moby->mode_flags |= 0x100;
        gravity_direction(&moby->position, &t[0], 0);
        matrix_align_to_down(&moby->matrix[0], &t[0], &t[1]);
        vec_set_length(&t[4], &moby->matrix[2], 0.5f);
        vec_set_length(&t[5], &moby->matrix[2], -4.0f);
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(moby->position));
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(t[4]));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(t[4]) : "j"(x));
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(t[5]));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(t[5]) : "j"(x));
        if (coll_line(&t[4], &t[5], 2, moby, 0) != 0) {
            moby->position = coll_hit_point_obani;
            vec_set_length(&t[5], &moby->matrix[2], -0.1f);
            __asm__("lqc2 %0, %1" : "=j"(y) : "m"(moby->position));
            __asm__("lqc2 %0, %1" : "=j"(x) : "m"(t[5]));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(x), "j"(y));
            __asm__("sqc2 %1, %0" : "=m"(moby->position) : "j"(r));
            gravity_direction(&moby->position, &t[6], 0);
            matrix_align_to_down(&moby->matrix[0], &t[6], &t[7]);
        }
        if (level_current == 0x10) {
            hero_state86_jump_gravity = launch_pad_gravity_override;
        }
        cuboid_index = pvars->cuboid_index;
        if (cuboid_index != -1) {
            moby->rotation.z = fast_atan2(moby->position.x - cuboids[cuboid_index].position.x,
                                                moby->position.y - cuboids[cuboid_index].position.y);
        } else {
            if (pvars->moby_index == cuboid_index) {
                moby_remove(moby);
                return;
            }
            moby->rotation.z = fast_atan2(moby->position.x - moby_array[pvars->moby_index].position.x,
                                                moby->position.y - moby_array[pvars->moby_index].position.y);
        }
        pvars->sound = -1;
        moby->update_dist = 0xFF;
        moby->mode_flags |= 0x2000;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (hero.ground_moby == moby) {
            launch_pad_target_position(moby, &pvars->unk_20);
            hero_state86_jump_height = (pvars->unk_20.z - hero.pos.z) * 2.5f;
            if (hero_state86_jump_height < 37.0f) {
                hero_state86_jump_height = 37.0f;
            }
        }
        if (hero.state == 0x86) {
            if (hero.ground_moby != moby) {
                break;
            }
            zz = hero.intended_vel.z;
            f21 = 0.0f;
            if (f21 < zz) {
                moby_play_sound(1, 0, moby);
                f22 = 0.5f;
                if (level_current == 0x10) {
                    f22 = 0.3f;
                }
                distance = vec_distance_xy(&hero.pos, &pvars->unk_20);
                __asm__("lqc2 %0, %1" : "=j"(y) : "m"(hero.pos));
                f20 = hero_state86_jump_gravity;
                __asm__("lqc2 %0, %1" : "=j"(x) : "m"(pvars->unk_20));
                __asm__("vsub.xyz %0, %1, %2" : "=j"(r) : "j"(x), "j"(y));
                f20 = f20 * 0.0004000000189989805f;
                __asm__("sqc2 %1, %0" : "=m"(t[0]) : "j"(r));
                t[0].z = f21;
                f20 = f20 * distance;
                f20 = f20 * f22;
                f20 = f20 / hero_state86_jump_height;
                set_vector_length_xy(&pvars->unk_10, &t[0], sqrt_asm((f20 + f20) * distance));
                set_vector_length_xy(&hero.intended_vel, &hero.intended_vel, f21);
                pvars->unk_0C = f20;
                moby_set_state(moby, 2, -1);
            }
        } else if ((frame_counter & 0xF) == (((s32)moby >> 8) & 0xF)) {
            if (pvars->moby_index != -1 && (moby_array[pvars->moby_index].mode_flags & 1) != 0) {
                moby_set_state(moby, 3, -1);
            }
        }
        break;
    case 2:
        if (hero.state == 0x86) {
            f21 = vec_length_xy(&pvars->unk_10);
            if (vec_distance_xy(&hero.pos, &pvars->unk_20) < 0.5f) {
                f21 = 0.0f;
            } else {
                f20 = 0.0f;
                if (f21 != f20) {
                    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(hero.pos));
                    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(pvars->unk_20));
                    __asm__("vsub.xyz %0, %1, %2" : "=j"(r) : "j"(x), "j"(y));
                    __asm__("sqc2 %1, %0" : "=m"(t[0]) : "j"(r));
                    t[0].z = f20;
                    if (vec3_dot(&t[0], &pvars->unk_10) < f20) {
                        f21 = 0.0f;
                    }
                }
            }
            f21 = f21 - pvars->unk_0C;
            set_vector_length_xy(&pvars->unk_10, &pvars->unk_10, f21);
            set_vector_length_xy(&hero.intended_vel, &hero.intended_vel, 0.0f);
            *(vu0_q *)&hero.carry_accum = *(vu0_q *)&pvars->unk_10;
            hero.carry_accum.w = 0.0f;
            if (f21 != 0.0f) {
                hero.move_angle = fast_atan2(pvars->unk_10.x, pvars->unk_10.y);
            }
            hero.invulnerable_frames = 8;
            if (level_current == 0x11) {
                if (pvars->unk_38 == 0) {
                    LaunchPadCameraVolume *p = camera_volume_add(0, 5);
                    pvars->volume = p;
                    if (p != 0) {
                        pvars->unk_38 = 1;
                        *(vu0_q *)&p->unk_20 = *(vu0_q *)&D_L11_001DD1C0;
                        ((LaunchPadCameraVolume *)pvars->volume)->unk_00 = D_L11_001DD1AC;
                        ((LaunchPadCameraVolume *)pvars->volume)->unk_04 = D_L11_001DD1B0;
                        ((LaunchPadCameraVolume *)pvars->volume)->unk_0C = launch_pad_camera_angle_degrees * 0.01745329238474369f;
                        ((LaunchPadCameraVolume *)pvars->volume)->unk_1E = 1;
                        ((LaunchPadCameraVolume *)pvars->volume)->unk_1A = 1;
                    }
                }
            }
        } else {
            if (pvars->unk_38 != 0) {
                ((LaunchPadCameraVolume *)pvars->volume)->unk_1A = 0;
                camera_volume_remove(0, pvars->volume);
                pvars->unk_38 = 0;
            }
            moby_set_state(moby, 1, -1);
        }
        break;
    case 3: {
        u8 *e = (u8 *)moby_array + (pvars->moby_index << 8);
        s32 t23;
        if ((((LaunchPadUpdateData *)e)->unk_34 & 1) != 0 && (u8)(t23 = moby->opacity) != 0) {
            moby->collision = 0;
            if ((u8)t23 >= 4) {
                moby->opacity = t23 - 4;
            } else {
                moby->opacity = 0;
            }
        } else if ((((e[0x34]) ^ 1) & 1) != 0) {
            t23 = moby->opacity;
            if ((u32)t23 < 0x7C) {
                moby->opacity = t23 + 4;
            } else {
                moby->opacity = 0x80;
                moby_set_state(moby, 1, -1);
                moby->collision = moby->pclass->collision;
            }
        }
        break;
    }
    }
    if (moby->in_view != 0) {
        if (moby->state != 3) {
            moby_triangle_glare_spawn(moby);
        }
    }
    if (level_current == 0x10) {
        dist2_xy(hero_position, &moby->position);
    }
    if (((((u8)moby->mode_flags) ^ 1) & 1) != 0 && moby->collision != 0) {
        s32 s = pvars->sound;
        if (s != -1) {
            struct SoundSlot *e = (sound_slots_base + (s << 7));
            if (e->owner == moby && e->state != 0) {
                return;
            }
        }
        pvars->sound = moby_play_sound(0, 4, moby);
        return;
    }
    {
        s32 s = pvars->sound;
        if (s != -1) {
            struct SoundSlot *e = (struct SoundSlot *)(sound_slots_base + (s << 7));
            if (e->owner == moby && e->state != 0) {
                sound_stop(s);
            }
        }
        pvars->sound = -1;
    }
}
/* localdecomp:end func_L11_00348538 */
