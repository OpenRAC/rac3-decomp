#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L04_003BFB80 */
typedef int Q_3BFB80 __attribute__((mode(TI)));
typedef union { u8 b[0x200]; u16 h[0x100]; s32 i[0x80]; f32 f[0x80]; void *p[0x80]; Q_3BFB80 q[0x20]; } MobyWordsView;
typedef union { f32 f[4]; Q_3BFB80 q; } VectorQuadUnion;
extern s32 D_00142C28[];
extern u8 story_flags[];
extern u8 cheat_big_clank[8];
__asm__(".extern D_001D5470, 16");
extern u8 popup_queue[];
extern s32 game_mode_current;
__asm__(".extern D_L04_001D6694, 4");
extern s32 D_L04_001DFB30[2];
__asm__(".extern D_L04_001DFB30, 16");
extern u8 *D_L04_001DFD98[2];
__asm__(".extern D_L04_001DFD98, 16");
extern u8 hero_position[];
extern Q_3BFB80 hero_pickup_point[];
extern u8 camera_transform_marcadia[];
extern void moby_remove(void *);
extern s32 moby_hero_interact_ready(void *, s32, f32);
extern void pause_menu_open_weapons(void *);
extern s32 popup_queue_push(void *, s32);
extern s32 popup_queue_show_next(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 game_mode_in_cutscene(void);
extern void progress_flag_set(void *);
extern void help_show(s32, s32);
extern void message_show_from_table(s32, s32);
extern void hero_item_grant(s32);
extern void objectives_refresh_all(void);
extern void moby_set_triggered(void *, s32);
extern void *class_vtable_get_kind0(s32, s32);
extern void checkpoint_save(void *, void *);
extern s32 timer_tick(s32 *);
extern f32 rand_range(f32, f32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 vec_length(void *);
extern f32 angle_add(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 vec_length_xy(void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

/* Update of a character who watches the hero. Walking up to him queues a popup; after the
   cutscene he sets a progress flag, shows a help message, hands over item 0x1F (probably) and
   saves. Meanwhile he fidgets, and his upper body and head turn towards the hero when he is near
   and in front, or towards random points. */
void marcadia_gift_character_update(MobyWordsView *moby) {
    VectorQuadUnion look_target, eyes, to_target;
    MobyWordsView *pvars = moby->p[0x68/4];
    s32 look;
    f32 gain;
    f32 damping;
    f32 yaw, pitch, look_yaw;
    switch (moby->b[0x20]) {
    case 0:
        if (D_00142C28[0] & 0x200) {
            moby_remove(moby);
            return;
        }
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_hero_interact_ready(moby, 10, 2.5f)) {
            pause_menu_open_weapons(moby);
            if (popup_queue_push(popup_queue, 0x89)) {
                story_flags[17] = 1;
                story_flags[10] = 1;
                popup_queue_show_next(popup_queue);
                moby_set_state(moby, 2, -1);
            }
        }
        break;
    case 2:
        if (game_mode_current == 2) {
            moby->b[0x31] = 0;
            moby->h[0x34/2] |= 1;
        }
        D_L04_001DFB30[2] = 1;
        if (!game_mode_in_cutscene()) {
            progress_flag_set(pvars->p[0x124/4]);
            help_show(0xC9B, 0x5E);
            message_show_from_table(0x1F, 0);
            hero_item_grant(0x1F);
            objectives_refresh_all();
            moby_set_triggered(D_L04_001DFD98[1] + (pvars->i[0x128/4] << 8), 1);
            ((s32 (*)(s32))((MobyWordsView *)class_vtable_get_kind0(0x19E1, 0x6C))->p[0x68/4])(10);
            checkpoint_save(hero_position, hero_position + 0x10);
            D_L04_001DFB30[2] = 0;
            moby->b[0x31] = 1;
            moby->h[0x34/2] &= 0xFFFE;
            moby_set_state(moby, 3, -1);
        }
        break;
    }
    if (moby->b[0x20] != 0) {
        if (moby->b[0x43] == 5 && timer_tick(&pvars->i[0x11C/4])) {
            pvars->i[0x11C/4] = (rand_range(1200.0f, 2400.0f) * 5.0f + 2.0f) / 6.0f;
            if (moby->b[0x43] != 5) moby_anim_blend(moby, 5, 0, 8);
        } else if ((moby->b[0x60] & 2) && moby->b[0x43] != 5) {
            moby_anim_blend(moby, 5, 0, 8);
        }
    }
    gain = 0.02f;
    damping = 0.3f;
    look = 0;
    if (moby->b[0x43] == 0) {
        look = 1;
        if (vec_distance_xy(&moby->q[1], hero_position) < 8.0f &&
            angle_between(moby->f[0xF8/4], fast_atan2(((MobyWordsView *)(hero_position - 0x80))->f[0xE0/4] - moby->f[0x10/4], ((MobyWordsView *)(hero_position - 0x80))->f[0xE4/4] - moby->f[0x14/4])) < 1.5707964f) {
            if (vec_length(hero_position + 0x90) > 0.01f) pvars->i[0x114/4] = 100;
            else timer_tick(&pvars->i[0x114/4]);
        } else if (pvars->i[0x114/4]) {
            pvars->i[0x114/4] = 0;
            pvars->q[0x100/16] = hero_pickup_point[0];
        }
        if (timer_tick(&pvars->i[0x118/4])) {
            pvars->i[0x118/4] = (rand_range(180.0f, 300.0f) * 5.0f + 2.0f) / 6.0f;
            yaw = angle_add(moby->f[0xF8/4], rand_range(-90.0f, 90.0f) * 0.017453292f);
            pitch = rand_range(0.0f, 30.0f);
            dir_from_angles(&pvars->q[0x100/16], 6.0f, yaw, pitch * 0.017453292f);
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                    : "=m"(pvars->q[0x100/16]) : "m"(pvars->q[0x100/16]), "m"(moby->q[1]) : "vf1", "vf2");
        }
        if (pvars->i[0x114/4]) {
            gain = 0.04f;
            damping = 0.3f;
            look_target.q = hero_pickup_point[0];
        } else look_target.q = pvars->q[0x100/16];
    }
    if (look) {
        eyes.q = moby->q[1];
        eyes.f[2] += 2.0f;
        __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                : "=m"(to_target) : "m"(look_target), "m"(eyes) : "vf1", "vf2");
        look_yaw = angle_sub(fast_atan2(to_target.f[0], to_target.f[1]), moby->f[0xF8/4]);
        pitch = -fast_atan2(vec_length_xy(&to_target), to_target.f[2]);
        if (look_yaw > 1.5707964f) look_yaw = 1.5707964f;
        else if (look_yaw < -1.5707964f) look_yaw = -1.5707964f;
        if (pitch > 0.5235988f) pitch = 0.5235988f;
        else if (pitch < -0.5235988f) pitch = -0.5235988f;
        pvars->f[0x64/4] = pitch;
        pvars->f[0x68/4] = look_yaw * 0.6f;
        pvars->f[0xE8/4] = look_yaw * 0.4f;
    }
    if (moby->b[0x31] && vec_distance_squared(camera_transform_marcadia, &moby->q[1]) < 576.0f) {
        moby_ground_probe(moby);
        moby->b[0x6F] = 22;
    }
    if (cheat_big_clank[1]) pvars->f[0x70/4] = 2.75f;
    joint_layer_drive(moby, pvars, 0, gain * 1.44f, damping * 1.44f);
    joint_layer_drive(moby, (u8 *)pvars + 0x80, 1, gain * 1.44f, damping * 1.44f);
}
/* localdecomp:end func_L04_003BFB80 */
