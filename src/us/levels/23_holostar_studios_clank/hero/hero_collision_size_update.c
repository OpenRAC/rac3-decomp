#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"

typedef struct HeroCollisionSizeView {
    /* 0x000 */ u8 pad0[0x80];
    /* 0x080 */ u8 pos80[0x138];
    /* 0x1B8 */ s32 state_timer;
    /* 0x1BC */ u8 pad1BC[0x260 - 0x1BC];
    /* 0x260 */ u8 unk_260[0x10];
    /* 0x270 */ f32 top;
    /* 0x274 */ f32 bottom;
    /* 0x278 */ f32 top_target;
    /* 0x27C */ f32 bottom_target;
    /* 0x280 */ f32 radius_target;
    /* 0x284 */ f32 radius;
    /* 0x288 */ f32 radius_velocity;
    /* 0x28C */ u8 pad28C[0x2A7 - 0x28C];
    /* 0x2A7 */ u8 wall_hit;
    /* 0x2A8 */ u8 pad2A8[0x360 - 0x2A8];
    /* 0x360 */ s32 ground_frames;
    /* 0x364 */ u8 pad364[0x46E - 0x364];
    /* 0x46E */ u8 past_jump_apex;
    /* 0x46F */ u8 pad46F[0x47C - 0x46F];
    /* 0x47C */ s16 jump_push_frames;
    /* 0x47E */ u8 pad47E[0x488 - 0x47E];
    /* 0x488 */ f32 jump_capsule_bottom;
    /* 0x48C */ u8 pad48C[0x1474 - 0x48C];
    /* 0x1474 */ u8 strafe_flag_wade;
    /* 0x1475 */ u8 pad1475;
    /* 0x1476 */ u8 in_puddle;
    /* 0x1477 */ u8 pad1477[0x25C4 - 0x1477];
    /* 0x25C4 */ s32 move_state;
    /* 0x25C8 */ s32 substate;
    /* 0x25CC */ s32 control_mode;
    /* 0x25D0 */ s32 prev_state;
    /* 0x25D4 */ s32 prev_mode;
    /* 0x25D8 */ s32 prev_state_timer;
    /* 0x25DC */ s32 unk_25DC;
    /* 0x25E0 */ s32 unk_25E0;
    /* 0x25E4 */ u8 vehicle_mode;
} HeroCollisionSizeView;

/* localdecomp:start func_L23_004CC570 */
extern HeroCollisionSizeView D_1A4BE0;
extern f32 vec_distance_xy_us(void *, void *);
extern void approach_float_us(f32 *, f32, f32);
extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);

/* Sets the hero camera clearance targets (top, bottom, radius) from vehicle mode and move state,
 * snaps them when arg0 is set, and otherwise eases them toward the targets. */
void hero_collision_size_update_us(s32 arg0)
{
    switch (D_1A4BE0.vehicle_mode) {
    case 0:
        D_1A4BE0.top_target = 0.8f;
        D_1A4BE0.bottom_target = 0.7f;
        D_1A4BE0.radius_target = 0.45f;
        break;
    case 1:
        D_1A4BE0.top_target = 0.55f;
        D_1A4BE0.bottom_target = 0.45f;
        D_1A4BE0.radius_target = 0.25f;
        break;
    case 2:
        D_1A4BE0.top_target = 3.75f;
        D_1A4BE0.bottom_target = 2.775f;
        D_1A4BE0.radius_target = 2.25f;
        break;
    case 3:
        D_1A4BE0.top_target = 0.8f;
        D_1A4BE0.bottom_target = 0.6f;
        D_1A4BE0.radius_target = 0.45f;
        break;
    }
    if (D_1A4BE0.control_mode == 4) {
        if (D_1A4BE0.jump_push_frames < D_1A4BE0.state_timer && !D_1A4BE0.past_jump_apex)
            D_1A4BE0.bottom_target = D_1A4BE0.jump_capsule_bottom;
    } else if (D_1A4BE0.move_state == 6) {
        D_1A4BE0.bottom_target = 0.5f;
    } else if (D_1A4BE0.move_state == 4) {
        D_1A4BE0.top_target = 0.3500000238418579f;
    } else if ((u32)(D_1A4BE0.control_mode - 17) < 2) {
        D_1A4BE0.top_target = 0.0f;
        D_1A4BE0.bottom_target = 0.0f;
    } else if (D_1A4BE0.strafe_flag_wade && D_1A4BE0.ground_frames) {
        D_1A4BE0.top_target = 0.8f;
        D_1A4BE0.bottom_target = 0.9f;
    } else if (D_1A4BE0.move_state == 129) {
        D_1A4BE0.radius_target = 0.8f;
    } else if (D_1A4BE0.move_state == 80) {
        D_1A4BE0.radius_target = 0.5f;
    }
    if (arg0) {
        D_1A4BE0.top = D_1A4BE0.top_target;
        D_1A4BE0.bottom = D_1A4BE0.bottom_target;
        D_1A4BE0.radius = D_1A4BE0.radius_target;
    }
    if (!D_1A4BE0.wall_hit || D_1A4BE0.prev_mode == 18 ||
        D_1A4BE0.unk_25E0 == 18 ||
        (D_1A4BE0.vehicle_mode == 0 && D_1A4BE0.bottom < 0.53f) ||
        D_1A4BE0.control_mode == 17 || D_1A4BE0.in_puddle ||
        vec_distance_xy_us(&D_1A4BE0.unk_260, &D_1A4BE0.pos80) >
            D_1A4BE0.radius * 0.5f) {
        approach_float_us(&D_1A4BE0.top, D_1A4BE0.top_target, 0.02f);
        approach_float_us(&D_1A4BE0.bottom, D_1A4BE0.bottom_target, 0.02f);
        game_spring(&D_1A4BE0.radius, &D_1A4BE0.radius_velocity,
                          D_1A4BE0.radius_target, 0.02f, 0.3f,
                          0.0666666701f);
    }
}
/* localdecomp:end func_L23_004CC570 */
