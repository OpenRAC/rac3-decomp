#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
#include "names/variants/levels/23_holostar_studios_clank/hero/hero_collision_size_update.h"

typedef struct HeroCollisionSizeHolostar {
    /* 0x000 */ u8 pad0[0x80];
    /* 0x080 */ u8 pos80[0x138];
    /* 0x1B8 */ s32 f1B8;
    /* 0x1BC */ u8 pad1BC[0x260 - 0x1BC];
    /* 0x260 */ u8 v260[0x10];
    /* 0x270 */ f32 top;
    /* 0x274 */ f32 bottom;
    /* 0x278 */ f32 top_target;
    /* 0x27C */ f32 bottom_target;
    /* 0x280 */ f32 radius_target;
    /* 0x284 */ f32 radius;
    /* 0x288 */ f32 radius_velocity;
    /* 0x28C */ u8 pad28C[0x2A7 - 0x28C];
    /* 0x2A7 */ u8 b2A7;
    /* 0x2A8 */ u8 pad2A8[0x360 - 0x2A8];
    /* 0x360 */ s32 f360;
    /* 0x364 */ u8 pad364[0x46E - 0x364];
    /* 0x46E */ u8 b46E;
    /* 0x46F */ u8 pad46F[0x47C - 0x46F];
    /* 0x47C */ s16 h47C;
    /* 0x47E */ u8 pad47E[0x488 - 0x47E];
    /* 0x488 */ f32 f488;
    /* 0x48C */ u8 pad48C[0x1474 - 0x48C];
    /* 0x1474 */ u8 b1474;
    /* 0x1475 */ u8 pad1475;
    /* 0x1476 */ u8 b1476;
    /* 0x1477 */ u8 pad1477[0x25C4 - 0x1477];
    /* 0x25C4 */ s32 move_state;
    /* 0x25C8 */ s32 f25C8;
    /* 0x25CC */ s32 control_mode;
    /* 0x25D0 */ s32 f25D0;
    /* 0x25D4 */ s32 prev_mode;
    /* 0x25D8 */ s32 f25D8;
    /* 0x25DC */ s32 f25DC;
    /* 0x25E0 */ s32 f25E0;
    /* 0x25E4 */ u8 vehicle_mode;
} HeroCollisionSizeHolostar;

/* localdecomp:start func_L23_004D0308 */
extern HeroCollisionSizeHolostar hero;
extern f32 vec_distance_xy(void *, void *);
extern void approach_float(f32 *, f32, f32);
extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);

/* Sets the target sizes of the hero's collision shape for the body and state, then eases the
   current values toward them. A nonzero `snap` snaps to the targets at once. */
void hero_collision_size_update(s32 snap)
{
    switch (hero.vehicle_mode) {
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
    case 2:
        hero.top_target = 3.75f;
        hero.bottom_target = 2.775f;
        hero.radius_target = 2.25f;
        break;
    case 3:
        hero.top_target = 0.8f;
        hero.bottom_target = 0.6f;
        hero.radius_target = 0.45f;
        break;
    }
    if (hero.control_mode == 4) {
        if (hero.h47C < hero.f1B8 && !hero.b46E)
            hero.bottom_target = hero.f488;
    } else if (hero.move_state == 6) {
        hero.bottom_target = 0.5f;
    } else if (hero.move_state == 4) {
        hero.top_target = 0.3500000238418579f;
    } else if ((u32)(hero.control_mode - 17) < 2) {
        hero.top_target = 0.0f;
        hero.bottom_target = 0.0f;
    } else if (hero.b1474 && hero.f360) {
        hero.top_target = 0.8f;
        hero.bottom_target = 0.9f;
    } else if (hero.move_state == 129) {
        hero.radius_target = 0.8f;
    } else if (hero.move_state == 80) {
        hero.radius_target = 0.5f;
    }
    if (snap) {
        hero.top = hero.top_target;
        hero.bottom = hero.bottom_target;
        hero.radius = hero.radius_target;
    }
    if (!hero.b2A7 || hero.prev_mode == 18 ||
        hero.f25E0 == 18 ||
        (hero.vehicle_mode == 0 && hero.bottom < 0.53f) ||
        hero.control_mode == 17 || hero.b1476 ||
        vec_distance_xy(&hero.v260, &hero.pos80) >
            hero.radius * 0.5f) {
        approach_float(&hero.top, hero.top_target, 0.024f);
        approach_float(&hero.bottom, hero.bottom_target, 0.024f);
        game_spring(&hero.radius, &hero.radius_velocity,
                          hero.radius_target, 0.028800002f, 0.43200004f,
                          0.080000006f);
    }
}
/* localdecomp:end func_L23_004D0308 */
