#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/enemies_types.h"
#include "structs/enemy.h"

/* localdecomp:start func_L20_003E3ED0 */
#include "vu0.h"


struct FinalBossThrownPvars {
    u8 pad_0[0x1C];
    void *unk_1C;              /* 0x1C */
    u8 pad_20[0x10];
    s32 unk_30;                /* 0x30 */
    f32 unk_34;                /* 0x34 */
    f32 unk_38;                /* 0x38 */
    f32 unk_3C;                /* 0x3C */
    f32 unk_40;                /* 0x40 */
    u8 pad_44[0x5C - 0x44];
    f32 unk_5C;                /* 0x5C */
    f32 unk_60;                /* 0x60 */
    u8 pad_64[4];
    s32 flags;              /* 0x68 */
    s32 unk_6C;                /* 0x6C */
    u8 pad_70[0x120 - 0x70];
    struct Moby *child;      /* 0x120 */
    f32 angle;              /* 0x124 */
    s32 sound;              /* 0x128 */
};


extern struct Hero hero;

extern void moby_set_state(void *, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern u8 *moby_spawn(s32, s32);
extern void moby_follow_parent(u8 *, u8 *);
extern s32 moby_get_colour_packed(void *);
extern void moby_set_colour_packed(void *, s32);
extern f32 rand_range_signed(f32, f32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern f32 moby_anim_frame_number(void *);
extern void vec_set_length(void *, void *, f32);
extern void walker_step_facing_point(void *, void *);
extern struct DamageRecord *moby_damage_record(void *);
extern void ball_damage_pushed(void *, void *, f32, s32, f32, f32, s32, s32, s32);
extern f32 fast_atan2(f32, f32);
extern s32 walker_turn_towards(void *, f32);
extern f32 angle_add(f32, f32);
extern void moby_anim_cut(void *, s32, s32);
extern s32 rand_int(s32, s32);
extern void moby_update_bounds(void *);
extern s32 class_sound_play(s32, s32, s32, s32);
extern s32 anim_frame_reached(void *, f32);
extern void moby_remove(void *);

/* Update for the class 0x1CAF moby the boss throws out. It waits until triggered or 7 frames
   old, turns toward the hero, damages things around it between animation frames 112 and 118,
   keeps a glowing copy of itself in step, and removes both when the animation ends. */
void final_boss_spawn_update(struct Moby *moby) {
    struct FinalBossThrownPvars *pvars = moby->pvar;
    vu0_v4 target;
    vu0_v4 pos;
    vu0_v4 forward;
    f32 anim_frame;
    f32 damage;
    u32 color;

    if (moby->state == 0) {
        moby_set_state(moby, 1, -1);
        moby->mode_flags |= 0x20;
        pvars->unk_30 = 0;
        pvars->unk_6C = -1;
        pvars->unk_34 = 0.5f;
        pvars->unk_38 = 0.5f;
        pvars->unk_3C = 1.0f;
        pvars->unk_40 = 0.7853982f;
        pvars->unk_60 = 0.34906584f;
        pvars->unk_5C = 0.010000001f;
        pvars->unk_1C = &pvars->unk_30;
        pvars->flags |= 3;
        walker_set_params(moby, 0.4f, 2.0000002f, 0.0050265486f, 0.12566371f);
        pvars->child = (struct Moby *)moby_spawn(0x1CAF, 0x130);
        moby_follow_parent((u8 *)pvars->child, (u8 *)moby);
        pvars->child->mode_flags |= 2;
    }

    color = moby_get_colour_packed(moby);
    moby_set_colour_packed(moby, (color >> 24 << 24) | 0xDF0000);
    moby->opacity = (s32)rand_range_signed(20.0f, 30.0f) + 0x46;
    moby->mode_flags |= 0x2000;

    if (moby->prev_seq == 0 && (moby->anim_flags & 2) && moby->cur_seq != 1) {
        moby_anim_blend(moby, 1, 0, 1);
    }
    if ((moby->class_byte != 0 || moby->state_time >= 7) && moby->cur_seq != 2) {
        moby_anim_blend(moby, 2, 1, 4);
    }
    if (moby->cur_seq == 1) {
        moby->state_time++;
    }

    anim_frame = moby_anim_frame_number(moby);
    if (112.0f < anim_frame && anim_frame < 118.0f) {
        if (moby->prev_seq == 2 || moby->prev_seq == 3) {
            moby->anim_speed = 0.8f;
            vec_set_length(&target, moby->matrix, 40.0f);
            damage = 15.0f;
            vec_add_ab(&target, &target, &moby->position);
            walker_step_facing_point(moby, &target);
            if (moby->parent != 0) {
                struct DamageRecord *p = moby_damage_record(moby->parent);
                if (p != 0) {
                    damage = p->damage;
                }
            }
            pos = moby->position;
            pos.z += 1.0f;
            vec_set_length(&forward, moby->matrix, 1.0f);
            vec_add_ab(&pos, &forward, &pos);
            ball_damage_pushed(moby, &pos, 1.0f, 1, damage, 2.0f, 0, 1, 0);
            pos.z += 2.0f;
            ball_damage_pushed(moby, &pos, 1.0f, 1, damage, 2.0f, 0, 1, 0);
        }
    }

    if (moby->prev_seq == 0 && anim_frame < 127.0f) {
        walker_turn_towards(moby, fast_atan2(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y));
    }

    if (pvars->child != 0) {
        pvars->angle = angle_add(pvars->angle, 0.017453292f);
        pvars->child->position = moby->position;
        pvars->child->rotation = moby->rotation;
        pvars->child->scale = ((struct FinalBossSpawnUpdateView *)pvars->child->pclass)->scale * 1.03f;
        if (moby->prev_seq == moby->cur_seq) {
            moby_anim_cut(pvars->child, moby->prev_seq, moby->prev_key);
        }
        color = moby_get_colour_packed(moby);
        moby_set_colour_packed(pvars->child, (color >> 24 << 24) | ((((s32)color >> 16 & 0xFF) + 0x7F) << 16) | 0x7F7F);
        pvars->child->opacity = rand_int(-9, 9) + 0x28;
        pvars->child->mode_flags |= 0x200;
        pvars->child->mode_flags |= 0x800;
        moby_update_bounds(pvars->child);
    }

    if (hero.attacker == moby && pvars->sound == 0) {
        class_sound_play(0xF, 0, (s32)moby, 0x1AFD);
        pvars->sound = 1;
    }

    if ((moby->prev_seq == 2 || moby->prev_seq == 3) && anim_frame_reached(moby, 127.0f)) {
        if (pvars->child != 0) {
            moby_remove(pvars->child);
            pvars->child = 0;
        }
        moby_remove(moby);
    } else if (moby->prev_seq == 2 && (moby->anim_flags & 2)) {
        if (pvars->child != 0) {
            moby_remove(pvars->child);
            pvars->child = 0;
        }
        moby_remove(moby);
    }
}
/* localdecomp:end func_L20_003E3ED0 */
