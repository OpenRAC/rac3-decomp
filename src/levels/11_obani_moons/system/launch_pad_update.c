#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_11.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_11.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L11_00348538 */
#include "vu0.h"
typedef struct { u8 pad0[0x80]; vu0_v4 f80; u8 pad90[0x60]; vu0_v4 fF0; vu0_v4 f100; u8 pad110[0x90]; f32 f1A0; u8 pad1A4[0x38]; u16 f1DC; u8 pad1DE[0x35C - 0x1DE]; u8 *f35C; u8 pad360[0x25C4 - 0x360]; s32 mode; } LaunchPadHeroView;
typedef struct { f32 f0; f32 f4; f32 f8; f32 fC; u8 pad10[0xA]; u16 f1A; u8 pad1C[2]; u8 f1E; u8 pad1F; vu0_v4 f20; } LaunchPadCameraVolume;
typedef struct { s32 f0; s32 f4; u8 pad8[4]; f32 fC; vu0_v4 f10; vu0_v4 f20; s32 f30; s32 f34; s32 f38; s32 f3C; LaunchPadCameraVolume *f40; } LaunchPadVars;
typedef struct { u8 pad0[0x30]; f32 f30; f32 f34; u8 pad38[0x48]; } LaunchPadCuboidView;
typedef struct { u8 pad0[0x10]; f32 f10; f32 f14; u8 pad18[0x1C]; u16 f34; u8 pad36[0xCA]; } LaunchPadLinkedMoby;
typedef struct { u8 pad0[0xD0]; u8 fD0; u8 padD1[0xB]; u8 *fDC; } LaunchPadSoundSlotView;
extern LaunchPadHeroView hero;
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
extern u8 *moby_array;
__asm__(".extern D_L11_001DEF00, 4");
extern LaunchPadCuboidView *cuboids;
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
void launch_pad_update(u8 *moby)
{
    LaunchPadVars *pvars = *(LaunchPadVars **)(moby + 0x68);
    vu0_v4 t[8];
    vu0_q x, y, r;
    f32 f20, f21, f22, distance, zz;
    s32 cuboid_index;
    char buf[0x20];

    if (game_mode_obani == 2) {
        return;
    }
    switch (moby[0x20]) {
    case 0:
        *(u16 *)(moby + 0x34) |= 0x100;
        gravity_direction(moby + 0x10, &t[0], 0);
        matrix_align_to_down(moby + 0xC0, &t[0], &t[1]);
        vec_set_length(&t[4], moby + 0xE0, 0.5f);
        vec_set_length(&t[5], moby + 0xE0, -4.0f);
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(vu0_v4 *)(moby + 0x10)));
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(t[4]));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(t[4]) : "j"(x));
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(t[5]));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(t[5]) : "j"(x));
        if (coll_line(&t[4], &t[5], 2, moby, 0) != 0) {
            *(vu0_q *)(moby + 0x10) = *(vu0_q *)&coll_hit_point_obani;
            vec_set_length(&t[5], moby + 0xE0, -0.1f);
            __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(vu0_v4 *)(moby + 0x10)));
            __asm__("lqc2 %0, %1" : "=j"(x) : "m"(t[5]));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(x), "j"(y));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)(moby + 0x10)) : "j"(r));
            gravity_direction(moby + 0x10, &t[6], 0);
            matrix_align_to_down(moby + 0xC0, &t[6], &t[7]);
        }
        if (level_current == 0x10) {
            hero_state86_jump_gravity = launch_pad_gravity_override;
        }
        cuboid_index = pvars->f0;
        if (cuboid_index != -1) {
            *(f32 *)(moby + 0xF8) = fast_atan2(*(f32 *)(moby + 0x10) - cuboids[cuboid_index].f30,
                                                *(f32 *)(moby + 0x14) - cuboids[cuboid_index].f34);
        } else {
            if (pvars->f4 == cuboid_index) {
                moby_remove(moby);
                return;
            }
            *(f32 *)(moby + 0xF8) = fast_atan2(*(f32 *)(moby + 0x10) - ((LaunchPadLinkedMoby *)moby_array)[pvars->f4].f10,
                                                *(f32 *)(moby + 0x14) - ((LaunchPadLinkedMoby *)moby_array)[pvars->f4].f14);
        }
        pvars->f30 = -1;
        moby[0x30] = 0xFF;
        *(u16 *)(moby + 0x34) |= 0x2000;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (hero.f35C == moby) {
            launch_pad_target_position(moby, &pvars->f20);
            hero_state86_jump_height = (pvars->f20.z - hero.f80.z) * 2.5f;
            if (hero_state86_jump_height < 37.0f) {
                hero_state86_jump_height = 37.0f;
            }
        }
        if (hero.mode == 0x86) {
            if (hero.f35C != moby) {
                break;
            }
            zz = hero.fF0.z;
            f21 = 0.0f;
            if (f21 < zz) {
                moby_play_sound(1, 0, moby);
                f22 = 0.5f;
                if (level_current == 0x10) {
                    f22 = 0.3f;
                }
                distance = vec_distance_xy(&hero.f80, &pvars->f20);
                __asm__("lqc2 %0, %1" : "=j"(y) : "m"(hero.f80));
                f20 = hero_state86_jump_gravity;
                __asm__("lqc2 %0, %1" : "=j"(x) : "m"(pvars->f20));
                __asm__("vsub.xyz %0, %1, %2" : "=j"(r) : "j"(x), "j"(y));
                f20 = f20 * 0.0004000000189989805f;
                __asm__("sqc2 %1, %0" : "=m"(t[0]) : "j"(r));
                t[0].z = f21;
                f20 = f20 * distance;
                f20 = f20 * f22;
                f20 = f20 / hero_state86_jump_height;
                set_vector_length_xy(&pvars->f10, &t[0], sqrt_asm((f20 + f20) * distance));
                set_vector_length_xy(&hero.fF0, &hero.fF0, f21);
                pvars->fC = f20;
                moby_set_state(moby, 2, -1);
            }
        } else if ((frame_counter & 0xF) == (((s32)moby >> 8) & 0xF)) {
            if (pvars->f4 != -1 && (((LaunchPadLinkedMoby *)moby_array)[pvars->f4].f34 & 1) != 0) {
                moby_set_state(moby, 3, -1);
            }
        }
        break;
    case 2:
        if (hero.mode == 0x86) {
            f21 = vec_length_xy(&pvars->f10);
            if (vec_distance_xy(&hero.f80, &pvars->f20) < 0.5f) {
                f21 = 0.0f;
            } else {
                f20 = 0.0f;
                if (f21 != f20) {
                    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(hero.f80));
                    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(pvars->f20));
                    __asm__("vsub.xyz %0, %1, %2" : "=j"(r) : "j"(x), "j"(y));
                    __asm__("sqc2 %1, %0" : "=m"(t[0]) : "j"(r));
                    t[0].z = f20;
                    if (vec3_dot(&t[0], &pvars->f10) < f20) {
                        f21 = 0.0f;
                    }
                }
            }
            f21 = f21 - pvars->fC;
            set_vector_length_xy(&pvars->f10, &pvars->f10, f21);
            set_vector_length_xy(&hero.fF0, &hero.fF0, 0.0f);
            *(vu0_q *)&hero.f100 = *(vu0_q *)&pvars->f10;
            hero.f100.w = 0.0f;
            if (f21 != 0.0f) {
                hero.f1A0 = fast_atan2(pvars->f10.x, pvars->f10.y);
            }
            hero.f1DC = 8;
            if (level_current == 0x11) {
                if (pvars->f38 == 0) {
                    LaunchPadCameraVolume *p = (LaunchPadCameraVolume *)camera_volume_add(0, 5);
                    pvars->f40 = p;
                    if (p != 0) {
                        pvars->f38 = 1;
                        *(vu0_q *)&p->f20 = *(vu0_q *)&D_L11_001DD1C0;
                        pvars->f40->f0 = D_L11_001DD1AC;
                        pvars->f40->f4 = D_L11_001DD1B0;
                        pvars->f40->fC = launch_pad_camera_angle_degrees * 0.01745329238474369f;
                        pvars->f40->f1E = 1;
                        pvars->f40->f1A = 1;
                    }
                }
            }
        } else {
            if (pvars->f38 != 0) {
                pvars->f40->f1A = 0;
                camera_volume_remove(0, pvars->f40);
                pvars->f38 = 0;
            }
            moby_set_state(moby, 1, -1);
        }
        break;
    case 3: {
        u8 *e = moby_array + (pvars->f4 << 8);
        s32 t23;
        if ((*(u16 *)(e + 0x34) & 1) != 0 && (u8)(t23 = moby[0x23]) != 0) {
            *(s32 *)(moby + 0x98) = 0;
            if ((u8)t23 >= 4) {
                moby[0x23] = t23 - 4;
            } else {
                moby[0x23] = 0;
            }
        } else if ((((e[0x34]) ^ 1) & 1) != 0) {
            t23 = moby[0x23];
            if ((u32)t23 < 0x7C) {
                moby[0x23] = t23 + 4;
            } else {
                moby[0x23] = 0x80;
                moby_set_state(moby, 1, -1);
                *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
            }
        }
        break;
    }
    }
    if (moby[0x31] != 0) {
        if (moby[0x20] != 3) {
            moby_triangle_glare_spawn(moby);
        }
    }
    if (level_current == 0x10) {
        dist2_xy(hero_position, moby + 0x10);
    }
    if ((((moby[0x34]) ^ 1) & 1) != 0 && *(s32 *)(moby + 0x98) != 0) {
        s32 s = pvars->f30;
        if (s != -1) {
            LaunchPadSoundSlotView *e = (LaunchPadSoundSlotView *)(sound_slots_base + (s << 7));
            if (e->fDC == moby && e->fD0 != 0) {
                return;
            }
        }
        pvars->f30 = moby_play_sound(0, 4, moby);
        return;
    }
    {
        s32 s = pvars->f30;
        if (s != -1) {
            LaunchPadSoundSlotView *e = (LaunchPadSoundSlotView *)(sound_slots_base + (s << 7));
            if (e->fDC == moby && e->fD0 != 0) {
                sound_stop(s);
            }
        }
        pvars->f30 = -1;
    }
}
/* localdecomp:end func_L11_00348538 */
