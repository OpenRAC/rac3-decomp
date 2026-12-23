#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_004BC210 */
typedef struct {
    u8 pad0[0x80];
    f32 pos[4];                 /* 0x80 */
    u8 pad90[0x1B8 - 0x90];
    s32 state_timer;            /* 0x1B8 */
    u8 pad1BC[0x260 - 0x1BC];
    f32 v260[4];                /* 0x260 */
    f32 height;                 /* 0x270 */
    f32 centre_height;          /* 0x274 */
    f32 target_height;          /* 0x278 */
    f32 target_centre_height;   /* 0x27C */
    f32 target_radius;          /* 0x280 */
    f32 radius;                 /* 0x284 */
    f32 radius_rate;            /* 0x288 */
    u8 pad28C[0x2A7 - 0x28C];
    u8 b2A7;                    /* 0x2A7 */
    u8 pad2A8[0x360 - 0x2A8];
    s32 ground_frames;          /* 0x360 */
    u8 pad364[0x46E - 0x364];
    u8 past_apex;          /* 0x46E */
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

extern HeroCollisionSizeVidcomic hero;
extern f32 approach_float(f32 *, f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);

/* Sets the target height, center height and radius of the hero's collision body for his body
   kind and state, then eases the current values towards them; snap jumps straight there first
   (not for body kind 5). */
void hero_l30_collision_size_update(s32 snap) {
    switch (hero.body_kind) {
    case 0:
        hero.target_height = 0.8f;
        hero.target_centre_height = 0.7f;
        hero.target_radius = 0.45f;
        break;
    case 1:
        hero.target_height = 0.55f;
        hero.target_centre_height = 0.45f;
        hero.target_radius = 0.25f;
        break;
    case 5:
        hero.target_height = 1.71999991f;
        hero.target_centre_height = 1.2f;
        hero.target_radius = 0.85f;
        break;
    case 3:
        hero.target_height = 0.8f;
        hero.target_centre_height = 0.6f;
        hero.target_radius = 0.45f;
        break;
    }

    if (hero.state_type == 4) {
        if (hero.jump_push_frames < hero.state_timer && hero.past_apex == 0) {
            hero.target_centre_height = hero.f488;
        }
    } else if (hero.state == 6) {
        hero.target_centre_height = 0.5f;
    } else if (hero.state == 4) {
        hero.target_height = 0.350000024f;
    } else if (hero.state_type == 0x11 || hero.state_type == 0x12) {
        hero.target_height = 0.0f;
        hero.target_centre_height = 0.0f;
    } else if (hero.b1474 != 0 && hero.ground_frames != 0) {
        hero.target_height = 0.8f;
        hero.target_centre_height = 0.9f;
    } else if (hero.state == 0x81) {
        hero.target_radius = 0.8f;
    } else if (hero.state == 0x50) {
        hero.target_radius = 0.5f;
    } else if (hero.state == 0xA3) {
        hero.target_height = 1.4f - hero.radius;
        hero.target_radius = 0.57f;
    } else if (hero.state == 0xA6) {
        hero.target_height = 1.3f - hero.radius;
        hero.target_radius = 0.9f;
    }

    if (hero.body_kind == 5) {
        approach_float(&hero.height, hero.target_height, 0.24000001f);
        approach_float(&hero.centre_height, hero.target_centre_height, 0.24000001f);
        approach_float(&hero.radius, hero.target_radius, 0.140000015f);
        return;
    }
    if (snap) {
        hero.height = hero.target_height;
        hero.centre_height = hero.target_centre_height;
        hero.radius = hero.target_radius;
    }
    if (hero.b2A7 == 0 || hero.prev_state == 0x12 || hero.s25E0 == 0x12
        || (hero.body_kind == 0 && hero.centre_height < 0.53f) || hero.state_type == 0x11 || hero.in_puddle != 0
        || vec_distance_xy(hero.v260, hero.pos) > hero.radius * 0.5f) {
        approach_float(&hero.height, hero.target_height, 0.024f);
        approach_float(&hero.centre_height, hero.target_centre_height, 0.024f);
        game_spring(&hero.radius, &hero.radius_rate, hero.target_radius, 0.0288000014f, 0.432000041f, 0.0800000057f);
    }
}
/* localdecomp:end func_L30_004BC210 */
