#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/thran_asteroid_belt_records.h"
#include "structs/hero_types.h"

extern s32 D_L19_001D66D4_003A7C20;

/* localdecomp:start func_L19_003A7C20 */
#include "vu0.h"
extern struct Hero hero_us;
extern u8 cheat_big_clank_us;
extern u32 D_00142C54[];
__asm__(".extern D_L19_001DF434_003A7C20, 16");
extern ThranWeaponCharacterUpdateView D_L19_001DF434_003A7C20;
extern u8 *D_L19_001DF800_003A7C20;
extern u8 D_L19_001E8C00_003A7C20[];
extern void thran_weapon_character_big_head(struct Moby *);
extern void moby_remove_us(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(struct Moby *, s32, s32, s32);
extern s32 moby_hero_interact_ready(struct Moby *, s32, f32);
extern void pause_menu_open_weapons(void *);
extern s32 popup_queue_push_us(void *, s32);
extern s32 popup_queue_show_next_us(void *);
extern s32 game_mode_in_cutscene(void);
extern void hero_teleport(void *, void *, s32, s32);
extern void checkpoint_save(void *, void *);
extern s32 timer_tick_us(void *);
extern f32 rand_range_us(f32, f32);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern f32 vec_length_us(void *);
extern f32 angle_add_us(f32, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern f32 angle_sub_us(f32, f32);
extern f32 vec_length_xy_us(void *);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ vu0_q unk_30;
    /* 0x40 */ u8 pad_40[0x30];
    /* 0x70 */ vu0_q unk_70;
} ThranWeaponCharacterUpdateDataEntry;


/* hb is the hero base, passed in so that it stays one short-lived temp (retail rebuilds it as the position pointer
   minus 0x80) instead of folding into the position pointer's offsets. */
static __inline__ f32 aim_3A9788(struct Moby *obj, struct Aim3A9788Record *hb) {
    return angle_between_us(obj->rotation.z, fast_atan2_us(hb->unk_E0 - obj->position.x,
                                                              hb->unk_E4 - obj->position.y));
}

/* Update for a character the hero can talk to: interacting opens the weapon screen, a cutscene
   wait ends with the hero and the character moved to set points, and while idle it turns its head
   to the hero or to random points. */
void thran_weapon_character_update_us(struct Moby *obj) {
    struct ThranWeaponCharacterVars *p = obj->pvar;
    s32 one = 1;
    s32 aim;
    f32 fa, fb;
    f32 yaw, pt;
    f32 ry;
    f32 rp;
    vu0_v4 tgt;
    vu0_v4 o;
    vu0_v4 d;

    thran_weapon_character_big_head(obj);
    switch (obj->state) {
    case 0:
        if (D_00142C54[0] & 0x400000) {
            moby_remove_us(obj);
            return;
        }
        if (D_00142C54[0] & 0x200000) {
            moby_set_state(obj, 3, -1);
            if (obj->cur_seq != 0)
                moby_anim_blend_us(obj, 0, 0, 0);
            *(vu0_q *)&obj->position = ((ThranWeaponCharacterUpdateDataEntry *)D_L19_001DF800_003A7C20)[p->cuboid_index].unk_30;
            *(vu0_q *)&obj->rotation = ((ThranWeaponCharacterUpdateDataEntry *)D_L19_001DF800_003A7C20)[p->cuboid_index].unk_70;
        } else {
            moby_set_state(obj, 1, -1);
            if (obj->cur_seq != 2)
                moby_anim_blend_us(obj, 2, 0, 0);
        }
        break;
    case 1:
        if (moby_hero_interact_ready(obj, 0xA, 2.5f) != 0) {
            pause_menu_open_weapons(obj);
            if (!(D_00142C54[0] & 0x200000) && popup_queue_push_us(D_L19_001E8C00_003A7C20, 0xB5) != 0) {
                popup_queue_show_next_us(D_L19_001E8C00_003A7C20);
                moby_set_state(obj, 2, -1);
            }
        }
        break;
    case 2:
        if (D_L19_001D66D4_003A7C20 == 2) {
            obj->in_view = 0;
            obj->mode_flags |= 1;
        }
        D_L19_001DF434_003A7C20.unk_04 = one;
        if (game_mode_in_cutscene() == 0) {
            if (p->cuboid_index2 >= 0)
                hero_teleport(D_L19_001DF800_003A7C20 + p->cuboid_index2 * 0x80 + 0x30,
                                  D_L19_001DF800_003A7C20 + p->cuboid_index2 * 0x80 + 0x70, 0, 1);
            checkpoint_save(&hero_us.pos, &hero_us.rot);
            if (obj->cur_seq != 0)
                moby_anim_blend_us(obj, 0, 0, 0);
            *(vu0_q *)&obj->position = ((ThranWeaponCharacterUpdateDataEntry *)D_L19_001DF800_003A7C20)[p->cuboid_index].unk_30;
            *(vu0_q *)&obj->rotation = ((ThranWeaponCharacterUpdateDataEntry *)D_L19_001DF800_003A7C20)[p->cuboid_index].unk_70;
            D_L19_001DF434_003A7C20.unk_04 = 0;
            obj->in_view = one;
            obj->mode_flags &= 0xFFFE;
            moby_set_state(obj, 3, -1);
        }
        break;
    }
    if (obj->state == 3) {
        if (obj->cur_seq == 0 && timer_tick_us(&p->timer_11C) != 0) {
            p->timer_11C = (s32)rand_range_us(1200.0f, 2400.0f);
            if (obj->cur_seq != 1)
                moby_anim_blend_us(obj, 1, 0, 10);
        } else if ((obj->anim_flags & 2) && obj->cur_seq != 0) {
            moby_anim_blend_us(obj, 0, 0, 10);
        }
    }
    fa = 0.02f;
    fb = 0.3f;
    aim = 0;
    if (obj->cur_seq == 0) {
        u8 *hp = &hero_us.pos;
        aim = 1;
        if (vec_distance_xy_us(&obj->position, hp) < 8.0f &&
            aim_3A9788(obj, hp - 0x80) < DEG_TO_RAD(90.0f) &&
            (D_00142C54[0] & 0x200000)) {
            if (0.01f < vec_length_us(&hero_us.vel))
                p->timer_114 = 0x78;
            else
                timer_tick_us(&p->timer_114);
        } else if (p->timer_114 != 0) {
            p->timer_114 = 0;
            *(vu0_q *)&p->look_target = *(vu0_q *)&hero_us.pickup_point;
        }
        if (timer_tick_us(&p->timer_118) != 0) {
            p->timer_118 = (s32)rand_range_us(180.0f, 300.0f);
            ry = angle_add_us(obj->rotation.z, rand_range_us(-90.0f, 90.0f) * DEG_TO_RAD(1.0f));
            rp = rand_range_us(0.0f, 30.0f) * DEG_TO_RAD(1.0f);
            dir_from_angles_us(&p->look_target, 6.0f, ry, rp);
            {
                vu0_q qa, qb, qr;
                __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(p->look_target));
                __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(obj->position));
                __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
                __asm__("sqc2 %1, %0" : "=m"(p->look_target) : "j"(qr));
            }
        }
        if (p->timer_114 != 0) {
            fa = 0.04f;
            fb = 0.3f;
            tgt = *(vu0_v4 *)&hero_us.pickup_point;
        } else {
            tgt = *(vu0_v4 *)&p->look_target;
        }
    }
    if (aim) {
        o = *(vu0_v4 *)&obj->position;
        o.z = o.z + 2.0f;
        vec_sub_ab(&d, &tgt, &o);
        yaw = angle_sub_us(fast_atan2_us(d.x, d.y), obj->rotation.z);
        pt = -fast_atan2_us(vec_length_xy_us(&d), d.z);
        if (DEG_TO_RAD(90.0f) < yaw)
            yaw = DEG_TO_RAD(90.0f);
        else if (yaw < -DEG_TO_RAD(90.0f))
            yaw = -DEG_TO_RAD(90.0f);
        if (DEG_TO_RAD(30.0f) < pt)
            pt = DEG_TO_RAD(30.0f);
        else if (pt < -DEG_TO_RAD(30.0f))
            pt = -DEG_TO_RAD(30.0f);
        p->layer_80.target.y = pt;
        p->layer_80.target.z = yaw * 0.6f;
        p->layer_0.target.z = yaw * 0.4f;
    }
    if ((&cheat_big_clank_us)[1] != 0)
        p->layer_0.factor = 2.75f;
    if (obj->state != 3)
        p->layer_80.target.y = 0.2f;
    joint_layer_drive(obj, p, 1, fa, fb);
    joint_layer_drive(obj, &p->layer_80, 0, fa, fb);
}
/* localdecomp:end func_L19_003A7C20 */
