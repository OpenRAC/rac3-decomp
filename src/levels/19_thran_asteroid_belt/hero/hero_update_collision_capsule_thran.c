#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "names/variants/levels/19_thran_asteroid_belt/hero/hero_update_collision_capsule_thran.h"

typedef struct {
    u8 pad0[0x1B8];
    s32 state_timer;        /* 1B8 */
    u8 pad1[0x270 - 0x1BC];
    f32 capsule_top;        /* 270 */
    f32 capsule_bottom;     /* 274 */
    f32 top_target;         /* 278 */
    f32 bottom_target;      /* 27C */
    f32 radius_target;      /* 280 */
    f32 radius;             /* 284 */
    f32 radius_velocity;    /* 288 */
    u8 pad2[0x2A7 - 0x28C];
    u8 wall_hit;            /* 2A7 */
    u8 pad3[0x360 - 0x2A8];
    s32 ground_frames;           /* 360 */
    u8 pad4[0x46E - 0x364];
    u8 past_jump_apex;      /* 46E */
    u8 pad5[0x47C - 0x46F];
    s16 takeoff_frame;      /* 47C */
    u8 pad6[0x488 - 0x47E];
    f32 field488;           /* 488 */
    u8 pad7[0x1474 - 0x48C];
    u8 on_material_7;           /* 1474 */
    u8 pad8;
    u8 in_water;           /* 1476 */
    u8 pad9[0x25C4 - 0x1477];
    s32 move_state;         /* 25C4 */
    u8 pad10[4];
    s32 state_type;       /* 25CC */
    u8 pad11[4];
    s32 prev_state_type;  /* 25D4 */
    u8 pad12[0x25E0 - 0x25D8];
    s32 field25E0;          /* 25E0 */
    u8 body_kind;           /* 25E4 */
} HeroCapsuleStateUs;

/* localdecomp:start func_L19_004E24F8 */
extern HeroCapsuleStateUs hero;
extern f32 vec_distance_xy(void *, void *);
extern void approach_float(f32 *, f32, f32);
extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);

/* Picks the target size of the hero's collision capsule from his body kind and state, then eases
   the capsule's top, bottom and radius towards it. A nonzero snap sets them at once. */
void hero_update_collision_capsule_thran(s32 snap)
{
    switch (hero.body_kind) {
    case 0:
        hero.top_target = 0.8f;
        hero.bottom_target = 0.7f;
        hero.radius_target = 0.45f;
        break;
    case 1:
        hero.top_target = 0.55f;
        hero.bottom_target = 0.45f;
        hero.radius_target = 0.25f;
        break;
    case 3:
        hero.top_target = 0.8f;
        hero.bottom_target = 0.6f;
        hero.radius_target = 0.45f;
        break;
    }
    if (hero.state_type == 4) {
        if (hero.takeoff_frame < hero.state_timer && !hero.past_jump_apex)
            hero.bottom_target = hero.field488;
    } else if (hero.move_state == 6) {
        hero.bottom_target = 0.5f;
    } else if (hero.move_state == 4) {
        hero.top_target = 0.3500000238418579f;
    } else if (hero.on_material_7 && hero.ground_frames) {
        hero.top_target = 0.8f;
        hero.bottom_target = 0.9f;
    } else if (hero.move_state == 0x81) {
        hero.radius_target = 0.8f;
    } else if (hero.move_state == 0x50) {
        hero.radius_target = 0.5f;
    }
    if (snap) {
        hero.capsule_top = hero.top_target;
        hero.capsule_bottom = hero.bottom_target;
        hero.radius = hero.radius_target;
    }
    if (!hero.wall_hit || hero.prev_state_type == 0x12 ||
        hero.field25E0 == 0x12 ||
        (hero.body_kind == 0 && hero.capsule_bottom < 0.53f) ||
        hero.state_type == 0x11 || hero.in_water ||
        vec_distance_xy((u8 *)&hero + 0x260, (u8 *)&hero + 0x80) >
            hero.radius * 0.5f) {
        approach_float(&hero.capsule_top, hero.top_target, 0.024f);
        approach_float(&hero.capsule_bottom, hero.bottom_target, 0.024f);
        game_spring(&hero.radius, &hero.radius_velocity,
                          hero.radius_target, 0.028800002f, 0.43200003f, 0.0800000057f);
    }
}
/* localdecomp:end func_L19_004E24F8 */
