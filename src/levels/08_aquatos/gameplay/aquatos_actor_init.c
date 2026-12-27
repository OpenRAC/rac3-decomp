#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_08.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "pvars/aquatos.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L08_0039A9D8 */
void moby_set_state(s32, s32, s32);
void moby_remove(s32);
void controller_release_actor(void *);
void joint_layer_reset(void *, s32);

/* Shuts the character down: sets state 1, detaches its joint layer, removes the helper moby it
   spawned and releases it from its controller. */
void aquatos_actor_release(struct Moby *moby) {
    s32 helper_moby;
    struct AquatosActorReleaseVars *pvars;

    pvars = moby->pvar;
    moby_set_state((s32) moby, 1, -1);
    joint_layer_reset(moby, pvars->unk_4D0);
    helper_moby = pvars->helper_moby;
    if (helper_moby != 0) {
        moby_remove(helper_moby);
    }
    controller_release_actor(moby);
}
/* localdecomp:end func_L08_0039A9D8 */

/* localdecomp:start func_L08_0039AA38 */
extern void fill_words(void *, s32, s32);
extern u8 *moby_spawn(s32, s32);
extern void moby_follow_parent(u8 *, struct Moby *);
extern void moby_update_bounds(void *);

/* Initializes the character: restores flags and collision from the class, fills pvars with its
   movement and joint settings, spawns the helper moby (class 0x1ADF) and sets state 2. Returns 0
   when the moby is null or already past state 1. */
s32 aquatos_actor_init(struct Moby *moby) {
    struct AquatosVars *pvars;
    struct MobyClass *moby_class;

    if (moby->state >= 2) {
        return 0;
    }
    if (moby == 0) {
        return 0;
    }
    moby_class = moby->pclass;
    pvars = moby->pvar;
    moby->mode_flags &= 0xFFBC;
    moby->mode_flags |= moby_class->mode_flags & 0x1000;
    moby->collision = moby_class->collision;
    pvars->unk_108 = 0;
    pvars->unk_E0 = 0xFF;
    pvars->unk_118 = 0xFF;
    pvars->unk_E1 = 0xFF;
    pvars->unk_E2 = 0xFF;
    pvars->unk_100 = 0.5f;
    pvars->unk_147 = 1;
    pvars->damage.team = 1;
    pvars->unk_E6 = 0xFF;
    pvars->unk_104 = 0.5f;
    pvars->unk_10C = 0.15f;
    pvars->unk_190 = 0.4f;
    pvars->unk_194 = 0.3f;
    pvars->unk_198 = 2.2f;
    pvars->unk_19C = 2.0f;
    pvars->unk_1A0 = 1.3089969f;
    pvars->unk_1C0 = 3.1415927f;
    pvars->unk_1BC = 0.00392f;
    pvars->unk_1C4 = 1.0f;
    pvars->unk_1C8 |= 2;
    pvars->damage.aim_height = 1.5f;
    pvars->damage.hit_sound = 1;
    pvars->damage.suckable = 0;
    if (pvars->damage.max_health == 0 || pvars->damage.health <= 0.0f) {
        pvars->damage.max_health = 100;
        pvars->damage.health = 100.0f;
    }
    pvars->damage.look_distance = 20;
    pvars->damage.look_height = 14;
    pvars->unk_3AC = 0;
    pvars->start_position = moby->position;
    pvars->rotation = moby->rotation;
    fill_words(pvars->unk_4D0, 0, 0x80);
    if (pvars->child == 0) {
        pvars->child = moby_spawn(0x1ADF, 0x80);
        moby_follow_parent(pvars->child, moby);
    }
    moby_set_state((s32)moby, 2, -1);
    moby_update_bounds(moby);
    return 1;
}
/* localdecomp:end func_L08_0039AA38 */

/* localdecomp:start func_L08_0039AC38 */
extern u8 cutscene_joint_scale_enabled;
__asm__(".extern D_001D5471, 16");
void aquatos_actor_look_at_update(void *, void *, s32, s32);
void joint_layer_drive(void *, void *, s32, f32, f32);

/*
 * Per-frame preparation once initialized: clears the pending-hit slot, turns the head joints
 * towards the look block at pvars +0x280 (probably) and drives the joint layer.
 */
void aquatos_actor_joints_update(struct Moby *moby) {
    struct AquatosScriptedActorVars *pvars;

    if (moby->state != 0) {
        pvars = moby->pvar;
        moby->hit = 0xFF;
        if (cutscene_joint_scale_enabled != 0) {
            pvars->unk_5C0 = 2.75f;
        }
        aquatos_actor_look_at_update(moby, &pvars->look, 2, 3);
        joint_layer_drive(moby, &pvars->layer, 4, 0.0432f, 0.43200004f);
    }
}
/* localdecomp:end func_L08_0039AC38 */

/* localdecomp:start func_L08_0039ACD0 */
void moby_change_state(void *, s32, s32);

/* Script command: puts the character in state 3, storing the animation blend time and whether to
   report completion to the controller. Returns 1 if the state changed. */
s32 aquatos_actor_command_stand(struct Moby *moby, u8 report_done, s32 blend_ticks) {
    u8 old_state = moby->state;
    struct AquatosActorCommandVars *pvars = moby->pvar;

    pvars->report_done = report_done;
    pvars->blend_ticks = blend_ticks;
    moby_change_state(moby, 3, -1);
    return (moby->state ^ old_state) != 0;
}
/* localdecomp:end func_L08_0039ACD0 */

/* localdecomp:start func_L08_0039AD20 */
void moby_change_state(void *, s32, s32);

/* Script command: puts the character in state 4, storing the animation blend time and whether to
   report completion to the controller. Returns 1 if the state changed. */
s32 aquatos_actor_command_play_anim_1(struct Moby *moby, s32 report_done, s32 blend_ticks) {
    struct AquatosActorCommandVars *pvars;
    u8 old_state;

    old_state = moby->state;
    pvars = moby->pvar;
    pvars->report_done = report_done;
    pvars->blend_ticks = blend_ticks;
    moby_change_state(moby, 4, -1);
    return (old_state ^ moby->state) != 0;
}
/* localdecomp:end func_L08_0039AD20 */

/* localdecomp:start func_L08_0039AD70 */
void moby_change_state(void *, s32, s32);

/* Script command: puts the character in state 5, storing the animation blend time and whether to
   report completion to the controller. Returns 1 if the state changed. */
s32 aquatos_actor_command_play_anim_2(struct Moby *moby, s32 report_done, s32 blend_ticks) {
    u8 old_state;
    struct AquatosActorCommandVars *pvars;
    u8 new_state;

    old_state = moby->state;
    pvars = moby->pvar;
    pvars->report_done = report_done;
    pvars->blend_ticks = blend_ticks;
    moby_change_state(moby, 5, -1);
    new_state = moby->state;
    return (new_state ^ old_state) != 0;
}
/* localdecomp:end func_L08_0039AD70 */

/* localdecomp:start func_L08_0039ADC0 */
void moby_change_state(void *, s32, s32);

/* Script command: puts the character in state 6 (hold, looking at the point at pvars +0x4A0),
   storing the animation blend time and whether to report completion to the controller. Returns 1
   if the state changed. */
s32 aquatos_actor_command_look_at_point(struct Moby *moby, s32 report_done, s32 blend_ticks) {
    u8 old_state = moby->state;
    struct AquatosActorCommandVars *pvars = moby->pvar;

    pvars->report_done = report_done;
    pvars->blend_ticks = blend_ticks;
    moby_change_state(moby, 6, -1);
    return (moby->state ^ old_state) != 0;
}
/* localdecomp:end func_L08_0039ADC0 */

/* localdecomp:start func_L08_0039AE10 */

/* Script command: puts the character in state 7 (move, with animation speed following pvars
   +0x240), storing the animation blend time and whether to report completion to the controller.
   Returns 1 if the state changed. */
s32 aquatos_actor_command_walk(struct Moby *moby, s32 report_done, s32 blend_ticks) {
    struct AquatosActorCommandVars *pvars = moby->pvar;
    u8 old_state = moby->state;
    pvars->report_done = report_done;
    pvars->blend_ticks = blend_ticks;
    moby_change_state(moby, 7, -1);
    return moby->state != old_state;
}
/* localdecomp:end func_L08_0039AE10 */

/* localdecomp:start func_L08_0039AE60 */

/* Script command: puts the character in state 8 (move, with animation speed following pvars
   +0x240), storing the animation blend time and whether to report completion to the controller.
   Returns 1 if the state changed. */
s32 aquatos_actor_command_run(struct Moby *moby, s32 report_done, s32 blend_ticks) {
    u8 old_state;
    struct AquatosActorCommandVars *pvars;

    pvars = moby->pvar;
    old_state = moby->state;
    pvars->report_done = report_done;
    pvars->blend_ticks = blend_ticks;
    moby_change_state(moby, 8, -1);
    return (moby->state ^ old_state) != 0;
}
/* localdecomp:end func_L08_0039AE60 */

/* localdecomp:start func_L08_0039AEB0 */
void moby_change_state(void *, s32, s32);

/* Script command: puts the character in state 9 (turn towards the point at pvars +0x4A0),
   storing the animation blend time and whether to report completion to the controller. Returns 1
   if the state changed. */
s32 aquatos_actor_command_turn_to_point(struct Moby *moby, u8 report_done, s32 blend_ticks) {
    u8 old_state = moby->state;
    struct AquatosActorCommandVars *pvars = moby->pvar;
    pvars->report_done = report_done;
    pvars->blend_ticks = blend_ticks;
    moby_change_state(moby, 9, -1);
    return (moby->state ^ old_state) != 0;
}
/* localdecomp:end func_L08_0039AEB0 */

/* localdecomp:start func_L08_0039AF00 */
void moby_change_state(void *, s32, s32);

/* Script command: puts the character in state 10 (jump), storing the animation blend time and
   whether to report completion to the controller. Returns 1 if the state changed. */
s32 aquatos_actor_command_jump(struct Moby *moby, s32 report_done, s32 blend_ticks) {
    struct AquatosActorCommandVars *pvars;
    s32 old_state;
    s32 new_state;

    old_state = moby->state;
    pvars = moby->pvar;
    pvars->report_done = report_done;
    pvars->blend_ticks = blend_ticks;
    moby_change_state(moby, 10, -1);
    new_state = moby->state;
    return (new_state ^ old_state) != 0;
}
/* localdecomp:end func_L08_0039AF00 */

/* localdecomp:start func_L08_0039AF50 */
void moby_change_state(void *, s32, s32);

/* Script command: puts the character in state 11 (fight), storing the animation blend time and
   whether to report completion to the controller. Returns 1 if the state changed. */
s32 aquatos_actor_command_fight(struct Moby *moby, u8 report_done, s32 blend_ticks) {
    u8 old_state = moby->state;
    struct AquatosActorCommandVars *pvars = moby->pvar;

    pvars->report_done = report_done;
    pvars->blend_ticks = blend_ticks;
    moby_change_state(moby, 11, -1);
    return (moby->state ^ old_state) != 0;
}
/* localdecomp:end func_L08_0039AF50 */

/* localdecomp:start func_L08_0039AFA0 */

extern u8 *moby_array;

typedef struct {
    /* 0x00 */ u8 pad_00[0x60];
    /* 0x60 */ s32 target_index;
} AquatosActorInitLinkedPvars;


__asm__(".extern D_L08_001DF21C, 4");
void moby_set_state(s32, s32, s32);
void moby_change_state(void *, s32, s32);

/* Script command to move onto the moby named by the linked moby's pvars +0x60: copies that
   moby's position to pvars +0x4A0 and sets state 15 to face it, or goes straight to state 16.
   Returns 1 if the state changed. */
s32 aquatos_actor_command_move_to_moby(struct Moby *moby, s32 report_done, s32 blend_ticks) {
    struct AquatosActorCommandVars *pvars = moby->pvar;
    struct Moby *linked_moby = moby->parent->parent;
    AquatosActorInitLinkedPvars *linked_pvars = linked_moby->pvar;
    u8 old_state = moby->state;
    s32 target_index;

    pvars->report_done = report_done;
    pvars->blend_ticks = blend_ticks;
    target_index = linked_pvars->target_index;
    if (target_index != -1 && moby->state < 0xF) {
        *(vu0_q *)&pvars->unk_4A0 = *(vu0_q *)&((struct Moby *)(moby_array + (target_index << 8)))->position;
        moby_set_state((s32) moby, 0xF, -1);
    } else {
        moby_change_state(moby, 0x10, -1);
    }
    return (moby->state ^ old_state) != 0;
}
/* localdecomp:end func_L08_0039AFA0 */
