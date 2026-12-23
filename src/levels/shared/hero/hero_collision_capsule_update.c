#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

typedef struct HeroCollisionCapsule {
    u8 pad0[0x1B8];
    s32 state_timer;           /* 1B8 */
    u8 pad1[0x270 - 0x1BC];
    f32 capsule_top;           /* 270 */
    f32 capsule_bottom;        /* 274 */
    f32 top_target;            /* 278 */
    f32 bottom_target;         /* 27C */
    f32 radius_target;         /* 280 */
    f32 radius;                /* 284 */
    f32 radius_velocity;       /* 288 */
    u8 pad2[0x2A7 - 0x28C];
    u8 wall_hit;               /* 2A7 */
    u8 pad3[0x360 - 0x2A8];
    s32 field360;              /* 360 */
    u8 pad4[0x46E - 0x364];
    u8 past_jump_apex;         /* 46E */
    u8 pad5[0x47C - 0x46F];
    s16 takeoff_frame;         /* 47C */
    u8 pad6[0x488 - 0x47E];
    f32 field488;              /* 488 */
    u8 pad7[0x1474 - 0x48C];
    u8 field1474;              /* 1474 */
    u8 pad8;
    u8 base_condition;         /* 1476 */
    u8 pad9[0x25C4 - 0x1477];
    s32 move_state;            /* 25C4 */
    u8 pad10[0x25CC - 0x25C8];
    s32 control_mode;          /* 25CC */
    u8 pad11[0x25D4 - 0x25D0];
    s32 prev_control_mode;     /* 25D4 */
    u8 pad12[0x25E0 - 0x25D8];
    s32 field25E0;             /* 25E0 */
    u8 vehicle_mode;           /* 25E4 */
} HeroCollisionCapsule;

/* localdecomp:start func_L02_004C3638 */
extern HeroCollisionCapsule hero;
extern f32 vec_distance_xy(void *, void *);
extern f32 approach_float(f32 *, f32, f32);
extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);

/* Sets the hero's target collision capsule (top, bottom, radius) for his state and eases the
   current one toward it; with snap set, or when nothing blocks, the change applies. */
void hero_collision_capsule_update(s32 snap) {
    switch (hero.vehicle_mode) {
    case 0:
        hero.top_target = 0.8f;
        hero.bottom_target = 0.7f;
        hero.radius_target = 0.45f;
        break;
    case 3:
        hero.top_target = 0.8f;
        hero.bottom_target = 0.6f;
        hero.radius_target = 0.45f;
        break;
    }
    if (hero.control_mode == 4) {
        if (hero.takeoff_frame < hero.state_timer && !hero.past_jump_apex)
            hero.bottom_target = hero.field488;
    } else if (hero.move_state == 6) {
        hero.bottom_target = 0.5f;
    } else if (hero.move_state == 4) {
        hero.top_target = 0.3500000238418579f;
    } else if ((u32)(hero.control_mode - 17) < 2) {
        hero.top_target = 0.0f;
        hero.bottom_target = 0.0f;
    } else if (hero.field1474 && hero.field360) {
        hero.top_target = 0.8f;
        hero.bottom_target = 0.9f;
    } else if (hero.move_state == 129) {
        hero.radius_target = 0.8f;
    } else if (hero.move_state == 80) {
        hero.radius_target = 0.5f;
    }
    if (snap) {
        hero.capsule_top = hero.top_target;
        hero.capsule_bottom = hero.bottom_target;
        hero.radius = hero.radius_target;
    }
    if (!hero.wall_hit || hero.prev_control_mode == 18 ||
        hero.field25E0 == 18 ||
        (hero.vehicle_mode == 0 && hero.capsule_bottom < 0.53f) ||
        hero.control_mode == 17 || hero.base_condition ||
        vec_distance_xy((u8 *)&hero + 0x260, (u8 *)&hero + 0x80) >
            hero.radius * 0.5f) {
        approach_float(&hero.capsule_top, hero.top_target, 0.024f);
        approach_float(&hero.capsule_bottom, hero.bottom_target, 0.024f);
        game_spring(&hero.radius, &hero.radius_velocity,
                          hero.radius_target, 0.028800001f, 0.43200004f, 0.080000006f);
    }
}
/* localdecomp:end func_L02_004C3638 */
