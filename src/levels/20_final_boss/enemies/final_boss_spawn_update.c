#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L20_003E3ED0 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_003E3ED0;

typedef struct {
    u8 pad_0[0x10];
    V_003E3ED0 pos;         /* 0x10 */
    u8 state;               /* 0x20 */
    u8 pad_21[2];
    u8 opacity;             /* 0x23 */
    struct M_003E3ED0_c *pclass; /* 0x24 */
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
    u8 triggered;           /* 0xBC */
    u8 pad_BD[3];
    V_003E3ED0 matrix[3];   /* 0xC0 */
    V_003E3ED0 rot;         /* 0xF0 */
} FinalBossThrownMoby;

struct M_003E3ED0_c {
    u8 pad_0[0x24];
    f32 scale;
};

struct FinalBossThrownPvars {
    u8 pad_0[0x1C];
    void *p1C;              /* 0x1C */
    u8 pad_20[0x10];
    s32 v30;                /* 0x30 */
    f32 f34;                /* 0x34 */
    f32 f38;                /* 0x38 */
    f32 f3C;                /* 0x3C */
    f32 f40;                /* 0x40 */
    u8 pad_44[0x5C - 0x44];
    f32 f5C;                /* 0x5C */
    f32 f60;                /* 0x60 */
    u8 pad_64[4];
    s32 flags;              /* 0x68 */
    s32 v6C;                /* 0x6C */
    u8 pad_70[0x120 - 0x70];
    FinalBossThrownMoby *child;      /* 0x120 */
    f32 angle;              /* 0x124 */
    s32 sound;              /* 0x128 */
};

typedef struct {
    u8 pad_0[0x80];
    f32 x;                  /* 0x80 */
    f32 y;                  /* 0x84 */
    u8 pad_88[0x2808 - 0x88];
    void *thrown_moby;             /* 0x2808 */
} ThrownMobyHeroView;

extern ThrownMobyHeroView hero;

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
extern u8 *moby_damage_record(void *);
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
void final_boss_spawn_update(FinalBossThrownMoby *moby) {
    struct FinalBossThrownPvars *pvars = moby->pvar;
    V_003E3ED0 target;
    V_003E3ED0 pos;
    V_003E3ED0 forward;
    f32 anim_frame;
    f32 damage;
    u32 color;

    if (moby->state == 0) {
        moby_set_state(moby, 1, -1);
        moby->mode |= 0x20;
        pvars->v30 = 0;
        pvars->v6C = -1;
        pvars->f34 = 0.5f;
        pvars->f38 = 0.5f;
        pvars->f3C = 1.0f;
        pvars->f40 = 0.7853982f;
        pvars->f60 = 0.34906584f;
        pvars->f5C = 0.010000001f;
        pvars->p1C = &pvars->v30;
        pvars->flags |= 3;
        walker_set_params(moby, 0.4f, 2.0000002f, 0.0050265486f, 0.12566371f);
        pvars->child = (FinalBossThrownMoby *)moby_spawn(0x1CAF, 0x130);
        moby_follow_parent((u8 *)pvars->child, (u8 *)moby);
        pvars->child->mode |= 2;
    }

    color = moby_get_colour_packed(moby);
    moby_set_colour_packed(moby, (color >> 24 << 24) | 0xDF0000);
    moby->opacity = (s32)rand_range_signed(20.0f, 30.0f) + 0x46;
    moby->mode |= 0x2000;

    if (moby->prev_seq == 0 && (moby->anim_flags & 2) && moby->cur_seq != 1) {
        moby_anim_blend(moby, 1, 0, 1);
    }
    if ((moby->triggered != 0 || moby->timer >= 7) && moby->cur_seq != 2) {
        moby_anim_blend(moby, 2, 1, 4);
    }
    if (moby->cur_seq == 1) {
        moby->timer++;
    }

    anim_frame = moby_anim_frame_number(moby);
    if (112.0f < anim_frame && anim_frame < 118.0f) {
        if (moby->prev_seq == 2 || moby->prev_seq == 3) {
            moby->anim_speed = 0.8f;
            vec_set_length(&target, moby->matrix, 40.0f);
            damage = 15.0f;
            vec_add_ab(&target, &target, &moby->pos);
            walker_step_facing_point(moby, &target);
            if (moby->parent != 0) {
                u8 *p = moby_damage_record(moby->parent);
                if (p != 0) {
                    damage = p[0x14];
                }
            }
            pos = moby->pos;
            pos.z += 1.0f;
            vec_set_length(&forward, moby->matrix, 1.0f);
            vec_add_ab(&pos, &forward, &pos);
            ball_damage_pushed(moby, &pos, 1.0f, 1, damage, 2.0f, 0, 1, 0);
            pos.z += 2.0f;
            ball_damage_pushed(moby, &pos, 1.0f, 1, damage, 2.0f, 0, 1, 0);
        }
    }

    if (moby->prev_seq == 0 && anim_frame < 127.0f) {
        walker_turn_towards(moby, fast_atan2(hero.x - moby->pos.x, hero.y - moby->pos.y));
    }

    if (pvars->child != 0) {
        pvars->angle = angle_add(pvars->angle, 0.017453292f);
        pvars->child->pos = moby->pos;
        pvars->child->rot = moby->rot;
        pvars->child->scale = pvars->child->pclass->scale * 1.03f;
        if (moby->prev_seq == moby->cur_seq) {
            moby_anim_cut(pvars->child, moby->prev_seq, moby->prev_key);
        }
        color = moby_get_colour_packed(moby);
        moby_set_colour_packed(pvars->child, (color >> 24 << 24) | ((((s32)color >> 16 & 0xFF) + 0x7F) << 16) | 0x7F7F);
        pvars->child->opacity = rand_int(-9, 9) + 0x28;
        pvars->child->mode |= 0x200;
        pvars->child->mode |= 0x800;
        moby_update_bounds(pvars->child);
    }

    if (hero.thrown_moby == moby && pvars->sound == 0) {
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
