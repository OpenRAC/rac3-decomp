#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"
#include "pvars/zeldrin_starport.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "structs/movie_types.h"

extern void cutscene_big_head(void *);

/* localdecomp:start func_L10_00359C48 */
extern s32 D_L10_001D6694_00359C48;
extern struct { u8 pad0; u8 scaleCutsceneJoints; } cheat_big_clank_us;
extern CutsceneBigHeadView D_L10_001DF0B4_00359C48;
extern u8 D_00142C38[];
extern u8 hero_pickup_point_us[];
extern u8 D_L10_001E8740_00359C48[];
extern u8 *D_L10_001DF318_00359C48[2];
extern u8 *D_L10_001DF400_00359C48[] __attribute__((section(".sdata")));
extern void moby_point_position_us(void *, s32, void *);
extern void func_L10_00426D18(struct Moby *);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_hero_interact_ready(void *, s32, f32);
extern void pause_menu_open_weapons(void *);
extern s32 popup_queue_push_us(void *, s32);
extern s32 popup_queue_show_next_us(void *);
extern s32 game_mode_in_cutscene(void);
extern void hero_teleport(void *, void *, s32, s32);
extern void moby_remove_us(void *);
extern s32 timer_tick_us(void *);
extern f32 rand_range_us(f32, f32);
extern void moby_anim_blend_us(struct Moby *, s32, s32, s32);
extern f32 angle_add_us(f32, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern f32 vec_length_xy_us(f32 *);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

/* Update for a character who, when the hero comes within 2.5 units, queues the weapon menu screen
   and popup 0x9A, hides during the cutscene that follows, then teleports the hero to a cuboid and
   is removed. It is removed at once if bit 26 of the word at D_00142C38 is set. While present it
   sometimes plays a second animation and turns two of its joints towards random points. */
void starport_weapon_character_update_us(struct Moby *m) {
    struct StarportWeaponCharacterVars *v = m->pvar;
    vu0_v4 a;
    vu0_v4 tgt;
    vu0_v4 c;
    vu0_v4 d;
    s32 ok;
    s32 turn;
    u8 *e;
    u8 *gp;
    f32 h;
    f32 f;
    f32 g;
    f32 p;

    cutscene_big_head(m);
    moby_point_position_us(m, 2, &a);
    switch (m->state) {
    case 0:
        func_L10_00426D18(m);
        if (*(u32 *)D_00142C38 & 0x4000000) {
            moby_set_state(m, 7, -1);
        } else {
            moby_set_state(m, 1, -1);
        }
        break;
    case 1:
        if (moby_hero_interact_ready(m, 0xA, 2.5f) != 0) {
            pause_menu_open_weapons(m);
            if (popup_queue_push_us(D_L10_001E8740_00359C48, 0x9A) != 0) {
                popup_queue_show_next_us(D_L10_001E8740_00359C48);
                moby_set_state(m, 2, -1);
            }
        }
        break;
    case 2:
        if (D_L10_001D6694_00359C48 == 2) {
            m->in_view = 0;
            m->mode_flags |= 1;
            if (D_L10_001D6694_00359C48 == 2) {
                gp = D_L10_001DF318_00359C48[1];
                ((struct Moby *)(gp + v->moby_index * 256))->mode_flags |= 1;
                (gp + v->moby_index * 256)[0x31] = 0;
            }
        }
        ok = 1;
        D_L10_001DF0B4_00359C48.unk_04 = ok;
        if (game_mode_in_cutscene() == 0) {
            e = D_L10_001DF400_00359C48[0] + (v->unk_248 << 7);
            hero_teleport(e + 0x30, e + 0x70, 0, 1);
            D_L10_001DF0B4_00359C48.unk_04 = 0;
            m->in_view = ok;
            m->mode_flags &= 0xFFFE;
            moby_set_state(m, 7, -1);
        }
        break;
    case 7:
        moby_remove_us(D_L10_001DF318_00359C48[1] + (v->moby_index << 8));
        moby_remove_us(m);
        return;
    }
    if (m->state != 0 && m->state != 6) {
        if (m->cur_seq == 0 && timer_tick_us(&v->timer_23C) != 0) {
            v->timer_23C = rand_range_us(1200.0f, 2400.0f);
            if (m->cur_seq != 1) {
                moby_anim_blend_us(m, 1, 0, 10);
            }
        } else if (m->cur_seq == 1 && (m->anim_flags & 2)) {
            moby_anim_blend_us(m, 0, 0, 10);
        }
    }
    g = 0.019999999f;
    turn = 0;
    if (m->cur_seq == 0 && m->state != 6) {
        turn = 1;
        if (v->unk_234 != 0) {
            v->unk_234 = 0;
            *(vu0_v4 *)&v->look_target = *(vu0_v4 *)hero_pickup_point_us;
        }
        if (timer_tick_us(&v->timer_238) != 0) {
            v->timer_238 = rand_range_us(180.0f, 300.0f);
            f = angle_add_us(m->rotation.z, rand_range_us(-90.0f, 90.0f) * DEG_TO_RAD(1.0f));
            p = rand_range_us(0.0f, 30.0f) * DEG_TO_RAD(1.0f);
            dir_from_angles_us(&v->look_target, 6.0f, f, p);
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                    : "=m"(*(vu0_v4 *)&v->look_target)
                    : "m"(*(vu0_v4 *)&v->look_target), "m"(*(vu0_v4 *)&m->position)
                    : "vf1", "vf2");
        }
        if (v->unk_234 != 0) {
            g = 0.039999999f;
            tgt = *(vu0_v4 *)hero_pickup_point_us;
        } else {
            tgt = *(vu0_v4 *)&v->look_target;
        }
    }
    h = 0.3f;
    if (turn != 0) {
        f32 yaw, pitch;
        c = *(vu0_v4 *)&m->position;
        c.z += 2.0f;
        __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                : "=m"(d) : "m"(tgt), "m"(c) : "vf1", "vf2");
        yaw = angle_sub_us(fast_atan2_us(d.x, d.y), m->rotation.z);
        pitch = -fast_atan2_us(vec_length_xy_us((f32 *)&d), d.z);
        if (DEG_TO_RAD(90.0f) < yaw) {
            yaw = DEG_TO_RAD(90.0f);
        } else if (yaw < -DEG_TO_RAD(90.0f)) {
            yaw = -DEG_TO_RAD(90.0f);
        }
        if (DEG_TO_RAD(30.0f) < pitch) {
            pitch = DEG_TO_RAD(30.0f);
        } else if (pitch < -DEG_TO_RAD(30.0f)) {
            pitch = -DEG_TO_RAD(30.0f);
        }
        v->layer_120.target.y = pitch;
        v->layer_120.target.z = yaw * 0.6f;
        v->layer_1A0.target.z = yaw * 0.4f;
    }
    if (cheat_big_clank_us.scaleCutsceneJoints != 0) {
        v->layer_120.factor = 2.75f;
    }
    joint_layer_drive(m, &v->layer_120, 1, g, h);
    joint_layer_drive(m, &v->layer_1A0, 0, g, h);
}
/* localdecomp:end func_L10_00359C48 */
