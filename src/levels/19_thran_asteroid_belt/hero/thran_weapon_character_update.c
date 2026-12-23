#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l19_001df800.h"

typedef struct {
    u8 pad0[68];
    s16 count;
    u8 pad46[346];
    u8 *entries[1];
} CutsceneActorList;

/* localdecomp:start func_L19_003A96A8 */
extern s32 game_mode_thran;
extern u8 cutscene_joint_scale_enabled;
extern CutsceneActorList cutscene_scene;
extern u8 big_head_joint_layer;
extern u8 D_L19_001E0BA1;
extern f32 big_head_joint_scale_x_thran;
extern f32 big_head_joint_scale_y_thran;
extern f32 big_head_joint_scale_z_thran;
extern void joint_layer_hook(u8 *m, s32 arg, u8 *e);

/* In phase 2 with the cheat byte `cutscene_joint_scale_enabled` set (probably big heads), attaches a joint layer
   scaled 2.75 on joint 1 to a listed moby of the same class as this one, using one static layer
   record. */
void thran_weapon_character_big_head(u8 *moby) {
    u8 *other;
    s32 i;

    if (game_mode_thran == 2) {
        if (cutscene_joint_scale_enabled != 0) {
            for (i = 0; i < cutscene_scene.count; i++) {
                other = cutscene_scene.entries[i];
                if (*(s16 *)(other + 0xAA) == *(s16 *)(moby + 0xAA)) {
                    if (D_L19_001E0BA1 == 0) {
                        joint_layer_hook(other, 1, &big_head_joint_layer);
                        big_head_joint_scale_x_thran = 2.75f;
                        big_head_joint_scale_y_thran = 2.75f;
                        big_head_joint_scale_z_thran = 2.75f;
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L19_003A96A8 */

/* localdecomp:start func_L19_003A9788 */
#include "vu0.h"
typedef int u128_t_3A9788 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3A9788;
extern u8 hero[];
extern u8 cheat_big_clank;
extern u32 D_00142C54[];
typedef struct { s32 x0; s32 x4; } S_3A9788;
__asm__(".extern D_L19_001DF434, 16");
extern S_3A9788 D_L19_001DF434;
extern u8 *cuboids;
extern u8 popup_queue[];
extern void thran_weapon_character_big_head(u8 *);
extern void moby_remove(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(u8 *, s32, s32, s32);
extern s32 moby_hero_interact_ready(u8 *, s32, f32);
extern void pause_menu_open_weapons(void *);
extern s32 popup_queue_push(void *, s32);
extern s32 popup_queue_show_next(void *);
extern s32 game_mode_in_cutscene(void);
extern void hero_teleport(void *, void *, s32, s32);
extern void checkpoint_save(void *, void *);
extern s32 timer_tick(void *);
extern f32 rand_range(f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 vec_length(void *);
extern f32 angle_add(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 vec_length_xy(void *);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

/* hb is the hero base, passed in so that it stays one short-lived temp (retail rebuilds it as the position pointer
   minus 0x80) instead of folding into the position pointer's offsets. */
static __inline__ f32 aim_3A9788(u8 *obj, u8 *hb) {
    return angle_between(*(f32 *)(obj + 0xF8), fast_atan2(*(f32 *)(hb + 0xE0) - *(f32 *)(obj + 0x10),
                                                              *(f32 *)(hb + 0xE4) - *(f32 *)(obj + 0x14)));
}

/* Update for a character the hero can talk to: interacting opens the weapon screen, a cutscene
   wait ends with the hero and the character moved to set points, and while idle it turns its
   head to the hero or to random points. */
void thran_weapon_character_update(u8 *obj) {
    u8 *pvars = *(u8 **)(obj + 0x68);
    s32 one = 1;
    s32 tracking;
    f32 spring_gain, spring_damping, spring_scale;
    f32 head_yaw, head_pitch;
    f32 random_yaw;
    f32 random_pitch;
    V4_3A9788 look_target;
    V4_3A9788 eye;
    V4_3A9788 to_target;

    thran_weapon_character_big_head(obj);
    switch (obj[0x20]) {
    case 0:
        if (D_00142C54[0] & 0x400000) {
            moby_remove(obj);
            return;
        }
        if (D_00142C54[0] & 0x200000) {
            moby_set_state(obj, 3, -1);
            if (obj[0x43] != 0)
                moby_anim_blend(obj, 0, 0, 0);
            *(u128_t_3A9788 *)(obj + 0x10) = *(u128_t_3A9788 *)(cuboids + *(s32 *)(pvars + 0x128) * 0x80 + 0x30);
            *(u128_t_3A9788 *)(obj + 0xF0) = *(u128_t_3A9788 *)(cuboids + *(s32 *)(pvars + 0x128) * 0x80 + 0x70);
        } else {
            moby_set_state(obj, 1, -1);
            if (obj[0x43] != 2)
                moby_anim_blend(obj, 2, 0, 0);
        }
        break;
    case 1:
        if (moby_hero_interact_ready(obj, 0xA, 2.5f) != 0) {
            pause_menu_open_weapons(obj);
            if (!(D_00142C54[0] & 0x200000) && popup_queue_push(popup_queue, 0xB5) != 0) {
                popup_queue_show_next(popup_queue);
                moby_set_state(obj, 2, -1);
            }
        }
        break;
    case 2:
        if (game_mode_thran == 2) {
            obj[0x31] = 0;
            *(u16 *)(obj + 0x34) |= 1;
        }
        D_L19_001DF434.x4 = one;
        if (game_mode_in_cutscene() == 0) {
            if (*(s32 *)(pvars + 0x124) >= 0)
                hero_teleport(cuboids + *(s32 *)(pvars + 0x124) * 0x80 + 0x30,
                                  cuboids + *(s32 *)(pvars + 0x124) * 0x80 + 0x70, 0, 1);
            checkpoint_save(hero + 0x80, hero + 0x90);
            if (obj[0x43] != 0)
                moby_anim_blend(obj, 0, 0, 0);
            *(u128_t_3A9788 *)(obj + 0x10) = *(u128_t_3A9788 *)(cuboids + *(s32 *)(pvars + 0x128) * 0x80 + 0x30);
            *(u128_t_3A9788 *)(obj + 0xF0) = *(u128_t_3A9788 *)(cuboids + *(s32 *)(pvars + 0x128) * 0x80 + 0x70);
            D_L19_001DF434.x4 = 0;
            obj[0x31] = one;
            *(u16 *)(obj + 0x34) &= 0xFFFE;
            moby_set_state(obj, 3, -1);
        }
        break;
    }
    if (obj[0x20] == 3) {
        if (obj[0x43] == 0 && timer_tick(pvars + 0x11C) != 0) {
            *(s32 *)(pvars + 0x11C) = (s32)((rand_range(1200.0f, 2400.0f) * 5.0f + 2.0f) / 6.0f);
            if (obj[0x43] != 1)
                moby_anim_blend(obj, 1, 0, 8);
        } else if ((obj[0x60] & 2) && obj[0x43] != 0) {
            moby_anim_blend(obj, 0, 0, 8);
        }
    }
    spring_gain = 0.02f;
    spring_damping = 0.3f;
    tracking = 0;
    if (obj[0x43] == 0) {
        u8 *hero_pos = hero + 0x80;
        tracking = 1;
        if (vec_distance_xy(obj + 0x10, hero_pos) < 8.0f &&
            aim_3A9788(obj, hero_pos - 0x80) < 1.5707964f &&
            (D_00142C54[0] & 0x200000)) {
            if (0.01f < vec_length(hero + 0x110))
                *(s32 *)(pvars + 0x114) = 0x64;
            else
                timer_tick(pvars + 0x114);
        } else if (*(s32 *)(pvars + 0x114) != 0) {
            *(s32 *)(pvars + 0x114) = 0;
            *(u128_t_3A9788 *)(pvars + 0x100) = *(u128_t_3A9788 *)(hero + 0xE0);
        }
        if (timer_tick(pvars + 0x118) != 0) {
            *(s32 *)(pvars + 0x118) = (s32)((rand_range(180.0f, 300.0f) * 5.0f + 2.0f) / 6.0f);
            random_yaw = angle_add(*(f32 *)(obj + 0xF8), rand_range(-90.0f, 90.0f) * 0.017453292f);
            random_pitch = rand_range(0.0f, 30.0f) * 0.017453292f;
            dir_from_angles(pvars + 0x100, 6.0f, random_yaw, random_pitch);
            {
                vu0_q qa, qb, qr;
                __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(pvars + 0x100)));
                __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(obj + 0x10)));
                __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
                __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)(pvars + 0x100)) : "j"(qr));
            }
        }
        if (*(s32 *)(pvars + 0x114) != 0) {
            spring_gain = 0.04f;
            spring_damping = 0.3f;
            look_target = *(V4_3A9788 *)(hero + 0xE0);
        } else {
            look_target = *(V4_3A9788 *)(pvars + 0x100);
        }
    }
    if (tracking) {
        eye = *(V4_3A9788 *)(obj + 0x10);
        eye.z = eye.z + 2.0f;
        vec_sub_ab(&to_target, &look_target, &eye);
        head_yaw = angle_sub(fast_atan2(to_target.x, to_target.y), *(f32 *)(obj + 0xF8));
        head_pitch = -fast_atan2(vec_length_xy(&to_target), to_target.z);
        if (1.5707964f < head_yaw)
            head_yaw = 1.5707964f;
        else if (head_yaw < -1.5707964f)
            head_yaw = -1.5707964f;
        if (0.5235988f < head_pitch)
            head_pitch = 0.5235988f;
        else if (head_pitch < -0.5235988f)
            head_pitch = -0.5235988f;
        *(f32 *)(pvars + 0xE4) = head_pitch;
        *(f32 *)(pvars + 0xE8) = head_yaw * 0.6f;
        *(f32 *)(pvars + 0x68) = head_yaw * 0.4f;
    }
    if ((&cheat_big_clank)[1] != 0)
        *(f32 *)(pvars + 0x70) = 2.75f;
    if (obj[0x20] != 3)
        *(f32 *)(pvars + 0xE4) = 0.2f;
    spring_scale = 1.44f;
    joint_layer_drive(obj, pvars, 1, spring_gain * spring_scale, spring_damping * spring_scale);
    joint_layer_drive(obj, pvars + 0x80, 0, spring_gain * spring_scale, spring_damping * spring_scale);
}
/* localdecomp:end func_L19_003A9788 */
