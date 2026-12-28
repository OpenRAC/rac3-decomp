#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/enemies_types.h"
#include "structs/enemy.h"
#include "structs/moby.h"

/* localdecomp:start func_L20_003E21B8 */
#include "vu0.h"


typedef struct {
    u8 pad_0[0x10];
    vu0_v4 pos;         /* 0x10 */
    u8 state;               /* 0x20 */
    u8 pad_21[2];
    u8 opacity;             /* 0x23 */
    struct FinalBossSpawnUpdateView *pclass; /* 0x24 */
    u8 pad_28[4];
    f32 scale;              /* 0x2C */
    u8 pad_30[4];
    u16 mode;               /* 0x34 */
    u8 pad_36[0x40 - 0x36];
    u8 prev_key;            /* 0x40 */
    u8 pad_41;
    u8 prev_seq;            /* 0x42 */
    u8 cur_seq;             /* 0x43 */
    u8 pad_44[4];
    f32 anim_speed;         /* 0x48 */
    u8 pad_4C[0x60 - 0x4C];
    u8 anim_flags;          /* 0x60 */
    u8 pad_61[7];
    struct FinalBossThrownPvars *pvar; /* 0x68 */
    u8 pad_6C[0x96 - 0x6C];
    u16 timer;              /* 0x96 */
    u8 pad_98[0xB8 - 0x98];
    void *parent;           /* 0xB8 */
    u8 bc;                  /* 0xBC */
    u8 pad_BD[3];
    vu0_v4 matrix[3];   /* 0xC0 */
    vu0_v4 rot;         /* 0xF0 */
} FinalBossThrownMoby;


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
    FinalBossThrownMoby *child;      /* 0x120 */
    f32 angle;              /* 0x124 */
    s32 sound;              /* 0x128 */
};


extern struct Hero hero_us;

extern void moby_set_state(void *, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern u8 *moby_spawn_us(s32, s32);
extern void moby_follow_parent(u8 *, u8 *);
extern s32 moby_get_colour_packed(void *);
extern void moby_set_colour_packed(void *, s32);
extern f32 rand_range_signed_us(f32, f32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern f32 moby_anim_frame_number(void *);
extern void vec_set_length_us(void *, void *, f32);
extern void walker_step_facing_point(void *, void *);
extern struct DamageRecord *moby_damage_record_us(void *);
extern void ball_damage_pushed(void *, void *, f32, s32, f32, f32, s32, s32, s32);
extern f32 fast_atan2_us(f32, f32);
extern s32 walker_turn_towards(void *, f32);
extern f32 angle_add_us(f32, f32);
extern void moby_anim_cut_us(void *, s32, s32);
extern s32 rand_int_us(s32, s32);
extern void moby_update_bounds_us(void *);
extern s32 class_sound_play(s32, s32, s32, s32);
extern s32 anim_frame_reached_us(void *, f32);
extern void moby_remove_us(void *);

/* Update for the class 0x1CAF moby the boss throws out. */
void final_boss_spawn_update_us(struct Moby *moby) {
    struct FinalBossThrownPvars *pv = moby->pvar;
    vu0_v4 a;
    vu0_v4 pos;
    vu0_v4 b;
    f32 dist;
    f32 size;
    u32 c;

    if (moby->state == 0) {
        moby_set_state(moby, 1, -1);
        moby->mode_flags |= 0x20;
        pv->unk_30 = 0;
        pv->unk_6C = -1;
        pv->unk_34 = 0.5f;
        pv->unk_38 = 0.5f;
        pv->unk_3C = 1.0f;
        pv->unk_40 = DEG_TO_RAD(45.0f);
        pv->unk_60 = DEG_TO_RAD(20.0f);
        pv->unk_5C = 0.0069444445f;
        pv->unk_1C = &pv->unk_30;
        pv->flags |= 3;
        walker_set_params(moby, 0.277777791f, 1.66666675f, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
        pv->child = (FinalBossThrownMoby *)moby_spawn_us(0x1CAF, 0x130);
        moby_follow_parent((u8 *)pv->child, (u8 *)moby);
        pv->child->mode |= 2;
    }

    c = moby_get_colour_packed(moby);
    moby_set_colour_packed(moby, (c >> 24 << 24) | 0xDF0000);
    moby->opacity = (s32)rand_range_signed_us(20.0f, 30.0f) + 0x46;
    moby->mode_flags |= 0x2000;

    if (moby->prev_seq == 0 && (moby->anim_flags & 2) && moby->cur_seq != 1) {
        moby_anim_blend_us(moby, 1, 0, 1);
    }
    if ((moby->class_byte != 0 || moby->state_time >= 8) && moby->cur_seq != 2) {
        moby_anim_blend_us(moby, 2, 1, 5);
    }
    if (moby->cur_seq == 1) {
        moby->state_time++;
    }

    dist = moby_anim_frame_number(moby);
    if (112.0f < dist && dist < 118.0f) {
        if (moby->prev_seq == 2 || moby->prev_seq == 3) {
            moby->anim_speed = 0.8f;
            vec_set_length_us(&a, moby->matrix, 40.0f);
            size = 15.0f;
            vec_add_ab(&a, &a, &moby->position);
            walker_step_facing_point(moby, &a);
            if (moby->parent != 0) {
                struct DamageRecord *p = moby_damage_record_us(moby->parent);
                if (p != 0) {
                    size = p->damage;
                }
            }
            pos = moby->position;
            pos.z += 1.0f;
            vec_set_length_us(&b, moby->matrix, 1.0f);
            vec_add_ab(&pos, &b, &pos);
            ball_damage_pushed(moby, &pos, 1.0f, 1, size, 2.0f, 0, 1, 0);
            pos.z += 2.0f;
            ball_damage_pushed(moby, &pos, 1.0f, 1, size, 2.0f, 0, 1, 0);
        }
    }

    if (moby->prev_seq == 0 && dist < 127.0f) {
        walker_turn_towards(moby, fast_atan2_us(hero_us.pos.x - moby->position.x, hero_us.pos.y - moby->position.y));
    }

    if (pv->child != 0) {
        pv->angle = angle_add_us(pv->angle, DEG_TO_RAD(1.0f));
        pv->child->pos = moby->position;
        pv->child->rot = moby->rotation;
        pv->child->scale = pv->child->pclass->scale * 1.03f;
        if (moby->prev_seq == moby->cur_seq) {
            moby_anim_cut_us(pv->child, moby->prev_seq, moby->prev_key);
        }
        c = moby_get_colour_packed(moby);
        moby_set_colour_packed(pv->child, (c >> 24 << 24) | ((((s32)c >> 16 & 0xFF) + 0x7F) << 16) | 0x7F7F);
        pv->child->opacity = rand_int_us(-9, 9) + 0x28;
        pv->child->mode |= 0x200;
        pv->child->mode |= 0x800;
        moby_update_bounds_us(pv->child);
    }

    if (hero_us.attacker == moby && pv->sound == 0) {
        class_sound_play(0xF, 0, (s32)moby, 0x1AFD);
        pv->sound = 1;
    }

    if ((moby->prev_seq == 2 || moby->prev_seq == 3) && anim_frame_reached_us(moby, 127.0f)) {
        if (pv->child != 0) {
            moby_remove_us(pv->child);
            pv->child = 0;
        }
        moby_remove_us(moby);
    } else if (moby->prev_seq == 2 && (moby->anim_flags & 2)) {
        if (pv->child != 0) {
            moby_remove_us(pv->child);
            pv->child = 0;
        }
        moby_remove_us(moby);
    }
}
/* localdecomp:end func_L20_003E21B8 */
