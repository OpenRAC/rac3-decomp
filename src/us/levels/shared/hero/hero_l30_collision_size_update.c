#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L30_004BC210 (src/levels/shared/L30_004BC210.c) */
/* localdecomp:start func_L30_004B8528 */
typedef struct {
    u8 pad0[0x80];
    f32 pos[4];                 /* 0x80 */
    u8 pad90[0x1B8 - 0x90];
    s32 state_timer;            /* 0x1B8 */
    u8 pad1BC[0x260 - 0x1BC];
    f32 v260[4];                /* 0x260 */
    f32 cur_x;                  /* 0x270 */
    f32 cur_y;                  /* 0x274 */
    f32 tgt_x;                  /* 0x278 */
    f32 tgt_y;                  /* 0x27C */
    f32 tgt_z;                  /* 0x280 */
    f32 cur_z;                  /* 0x284 */
    f32 vel_z;                  /* 0x288 */
    u8 pad28C[0x2A7 - 0x28C];
    u8 b2A7;                    /* 0x2A7 */
    u8 pad2A8[0x360 - 0x2A8];
    s32 ground_frames;          /* 0x360 */
    u8 pad364[0x46E - 0x364];
    u8 jump_past_apex;          /* 0x46E */
    u8 pad46F[0x47C - 0x46F];
    s16 jump_push_frames;       /* 0x47C */
    u8 pad47E[0x488 - 0x47E];
    f32 f488;                   /* 0x488 */
    u8 pad48C[0x1474 - 0x48C];
    u8 b1474;                   /* 0x1474 */
    u8 pad1475;
    u8 in_puddle;               /* 0x1476 */
    u8 pad1477[0x25C4 - 0x1477];
    s32 state;                  /* 0x25C4 */
    u8 pad25C8[0x25CC - 0x25C8];
    s32 state_type;             /* 0x25CC */
    u8 pad25D0[0x25D4 - 0x25D0];
    s32 prev_state;             /* 0x25D4 */
    u8 pad25D8[0x25E0 - 0x25D8];
    s32 s25E0;                  /* 0x25E0 */
    u8 body_kind;               /* 0x25E4 */
} HeroCollisionSizeVidcomic;

extern HeroCollisionSizeVidcomic hero_us;
extern f32 func_003BEBF8(f32 *, f32, f32);
extern f32 func_00388800(void *, void *);
extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);

/* Picks target values for the hero's body-size/shape parameters (tgt_x, tgt_y, tgt_z) from its body
 * kind and current state, then eases the current values toward them with approach and game_spring. */
void hero_l30_collision_size_update(s32 snap) {
    switch (hero_us.body_kind) {
    case 0:
        hero_us.tgt_x = 0.8f;
        hero_us.tgt_y = 0.7f;
        hero_us.tgt_z = 0.45f;
        break;
    case 1:
        hero_us.tgt_x = 0.55f;
        hero_us.tgt_y = 0.45f;
        hero_us.tgt_z = 0.25f;
        break;
    case 5:
        hero_us.tgt_x = 1.71999991f;
        hero_us.tgt_y = 1.2f;
        hero_us.tgt_z = 0.85f;
        break;
    case 3:
        hero_us.tgt_x = 0.8f;
        hero_us.tgt_y = 0.6f;
        hero_us.tgt_z = 0.45f;
        break;
    }

    if (hero_us.state_type == 4) {
        if (hero_us.jump_push_frames < hero_us.state_timer && hero_us.jump_past_apex == 0) {
            hero_us.tgt_y = hero_us.f488;
        }
    } else if (hero_us.state == 6) {
        hero_us.tgt_y = 0.5f;
    } else if (hero_us.state == 4) {
        hero_us.tgt_x = 0.350000024f;
    } else if (hero_us.state_type == 0x11 || hero_us.state_type == 0x12) {
        hero_us.tgt_x = 0.0f;
        hero_us.tgt_y = 0.0f;
    } else if (hero_us.b1474 != 0 && hero_us.ground_frames != 0) {
        hero_us.tgt_x = 0.8f;
        hero_us.tgt_y = 0.9f;
    } else if (hero_us.state == 0x81) {
        hero_us.tgt_z = 0.8f;
    } else if (hero_us.state == 0x50) {
        hero_us.tgt_z = 0.5f;
    } else if (hero_us.state == 0xA3) {
        hero_us.tgt_x = 1.4f - hero_us.cur_z;
        hero_us.tgt_z = 0.57f;
    } else if (hero_us.state == 0xA6) {
        hero_us.tgt_x = 1.3f - hero_us.cur_z;
        hero_us.tgt_z = 0.9f;
    }

    if (hero_us.body_kind == 5) {
        func_003BEBF8(&hero_us.cur_x, hero_us.tgt_x, 0.2f);
        func_003BEBF8(&hero_us.cur_y, hero_us.tgt_y, 0.2f);
        func_003BEBF8(&hero_us.cur_z, hero_us.tgt_z, 0.116666675f);
        return;
    }
    if (snap) {
        hero_us.cur_x = hero_us.tgt_x;
        hero_us.cur_y = hero_us.tgt_y;
        hero_us.cur_z = hero_us.tgt_z;
    }
    if (hero_us.b2A7 == 0 || hero_us.prev_state == 0x12 || hero_us.s25E0 == 0x12
        || (hero_us.body_kind == 0 && hero_us.cur_y < 0.53f) || hero_us.state_type == 0x11 || hero_us.in_puddle != 0
        || func_00388800(hero_us.v260, hero_us.pos) > hero_us.cur_z * 0.5f) {
        func_003BEBF8(&hero_us.cur_x, hero_us.tgt_x, 0.02f);
        func_003BEBF8(&hero_us.cur_y, hero_us.tgt_y, 0.02f);
        game_spring(&hero_us.cur_z, &hero_us.vel_z, hero_us.tgt_z, 0.02f, 0.3f, 0.06666667f);
    }
}
/* localdecomp:end func_L30_004B8528 */
