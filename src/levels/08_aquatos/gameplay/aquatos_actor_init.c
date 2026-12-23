#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_08.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L08_0039A9D8 */
void moby_set_state(s32, s32, s32);
void moby_remove(s32);
void controller_release_actor(void *);
void joint_layer_reset(void *, s32);

/* Shuts the character down: sets state 1, detaches its joint layer, removes the helper moby it
   spawned and releases it from its controller. */
void aquatos_actor_release(void *moby) {
    s32 helper_moby;
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    moby_set_state((s32) moby, 1, -1);
    joint_layer_reset(moby, pvars + 0x4D0);
    helper_moby = *(s32 *)((u8 *)pvars + 0x5D0);
    if (helper_moby != 0) {
        moby_remove(helper_moby);
    }
    controller_release_actor(moby);
}
/* localdecomp:end func_L08_0039A9D8 */

/* localdecomp:start func_L08_0039AA38 */
typedef int q_0039AA38 __attribute__((mode(TI)));
extern void fill_words(void *, s32, s32);
extern u8 *moby_spawn(s32, s32);
extern void moby_follow_parent(u8 *, u8 *);
extern void moby_update_bounds(void *);

/* Initializes the character: restores flags and collision from the class, fills pvars with its
   movement and joint settings, spawns the helper moby (class 0x1ADF) and sets state 2. Returns 0
   when the moby is null or already past state 1. */
s32 aquatos_actor_init(u8 *moby) {
    u8 *pvars;
    u8 *moby_class;

    if (moby[0x20] >= 2) {
        return 0;
    }
    if (moby == 0) {
        return 0;
    }
    moby_class = *(u8 **)(moby + 0x24);
    pvars = *(u8 **)(moby + 0x68);
    *(u16 *)(moby + 0x34) &= 0xFFBC;
    *(u16 *)(moby + 0x34) |= *(u16 *)(moby_class + 0x44) & 0x1000;
    *(s32 *)(moby + 0x98) = *(s32 *)(moby_class + 0x10);
    *(s16 *)(pvars + 0x108) = 0;
    pvars[0xE0] = 0xFF;
    pvars[0x118] = 0xFF;
    pvars[0xE1] = 0xFF;
    pvars[0xE2] = 0xFF;
    *(f32 *)(pvars + 0x100) = 0.5f;
    pvars[0x147] = 1;
    pvars[0x38] = 1;
    pvars[0xE6] = 0xFF;
    *(f32 *)(pvars + 0x104) = 0.5f;
    *(f32 *)(pvars + 0x10C) = 0.15f;
    *(f32 *)(pvars + 0x190) = 0.4f;
    *(f32 *)(pvars + 0x194) = 0.3f;
    *(f32 *)(pvars + 0x198) = 2.2f;
    *(f32 *)(pvars + 0x19C) = 2.0f;
    *(f32 *)(pvars + 0x1A0) = 1.3089969f;
    *(f32 *)(pvars + 0x1C0) = 3.1415927f;
    *(f32 *)(pvars + 0x1BC) = 0.00392f;
    *(f32 *)(pvars + 0x1C4) = 1.0f;
    *(s32 *)(pvars + 0x1C8) |= 2;
    *(f32 *)(pvars + 0x40) = 1.5f;
    pvars[0x39] = 1;
    pvars[0x3F] = 0;
    if (*(s16 *)(pvars + 0x34) == 0 || *(f32 *)(pvars + 0x30) <= 0.0f) {
        *(s16 *)(pvars + 0x34) = 100;
        *(f32 *)(pvars + 0x30) = 100.0f;
    }
    pvars[0x58] = 20;
    pvars[0x5A] = 14;
    *(s32 *)(pvars + 0x3AC) = 0;
    *(q_0039AA38 *)(pvars + 0x4B0) = *(q_0039AA38 *)(moby + 0x10);
    *(q_0039AA38 *)(pvars + 0x4C0) = *(q_0039AA38 *)(moby + 0xF0);
    fill_words(pvars + 0x4D0, 0, 0x80);
    if (*(u8 **)(pvars + 0x5D0) == 0) {
        *(u8 **)(pvars + 0x5D0) = moby_spawn(0x1ADF, 0x80);
        moby_follow_parent(*(u8 **)(pvars + 0x5D0), moby);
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

/* Per-frame preparation once initialized: clears the pending-hit slot, turns the head joints
   towards the look block at pvars +0x280 (probably) and drives the joint layer at +0x4D0. */
void aquatos_actor_joints_update(u8 *moby) {
    u8 *pvars;

    if (moby[0x20] != 0) {
        pvars = *(u8 **)(moby + 0x68);
        *(u8 *)(moby + 0xA8) = 0xFF;
        if (cutscene_joint_scale_enabled != 0) {
            *(f32 *)(pvars + 0x5C0) = 2.75f;
        }
        aquatos_actor_look_at_update(moby, pvars + 0x280, 2, 3);
        joint_layer_drive(moby, pvars + 0x4D0, 4, 0.0432f, 0.43200004f);
    }
}
/* localdecomp:end func_L08_0039AC38 */

/* localdecomp:start func_L08_0039ACD0 */
void moby_change_state(void *, s32, s32);

/* Script command: puts the character in state 3, storing the animation blend time and whether to
   report completion to the controller. Returns 1 if the state changed. */
s32 aquatos_actor_command_stand(u8 *moby, u8 report_done, s32 blend_ticks) {
    u8 old_state = moby[0x20];
    u8 *pvars = *(u8 **)(moby + 0x68);

    pvars[0x490] = report_done;
    *(s32 *)(pvars + 0x47C) = blend_ticks;
    moby_change_state((void *)moby, 3, -1);
    return (moby[0x20] ^ old_state) != 0;
}
/* localdecomp:end func_L08_0039ACD0 */

/* localdecomp:start func_L08_0039AD20 */
void moby_change_state(void *, s32, s32);

/* Script command: puts the character in state 4, storing the animation blend time and whether to
   report completion to the controller. Returns 1 if the state changed. */
s32 aquatos_actor_command_play_anim_1(void *moby, s32 report_done, s32 blend_ticks) {
    void *pvars;
    u8 old_state;

    old_state = *(u8 *)((u8 *)moby + 0x20);
    pvars = *(void **)((u8 *)moby + 0x68);
    *(u8 *)((u8 *)pvars + 0x490) = report_done;
    *(s32 *)((u8 *)pvars + 0x47C) = blend_ticks;
    moby_change_state(moby, 4, -1);
    return (old_state ^ *(u8 *)((u8 *)moby + 0x20)) != 0;
}
/* localdecomp:end func_L08_0039AD20 */

/* localdecomp:start func_L08_0039AD70 */
void moby_change_state(void *, s32, s32);

/* Script command: puts the character in state 5, storing the animation blend time and whether to
   report completion to the controller. Returns 1 if the state changed. */
s32 aquatos_actor_command_play_anim_2(void *moby, s32 report_done, s32 blend_ticks) {
    u8 old_state;
    void *pvars;
    u8 new_state;

    old_state = *(u8 *)((u8 *)moby + 0x20);
    pvars = *(void **)((u8 *)moby + 0x68);
    *(u8 *)((u8 *)pvars + 0x490) = report_done;
    *(s32 *)((u8 *)pvars + 0x47C) = blend_ticks;
    moby_change_state(moby, 5, -1);
    new_state = *(u8 *)((u8 *)moby + 0x20);
    return (new_state ^ old_state) != 0;
}
/* localdecomp:end func_L08_0039AD70 */

/* localdecomp:start func_L08_0039ADC0 */
void moby_change_state(void *, s32, s32);

/* Script command: puts the character in state 6 (hold, looking at the point at pvars +0x4A0),
   storing the animation blend time and whether to report completion to the controller. Returns 1
   if the state changed. */
s32 aquatos_actor_command_look_at_point(void *moby, s32 report_done, s32 blend_ticks) {
    u8 old_state = *(u8 *)((u8 *)moby + 0x20);
    void *pvars = *(void **)((u8 *)moby + 0x68);

    *(u8 *)((u8 *)pvars + 0x490) = report_done;
    *(s32 *)((u8 *)pvars + 0x47C) = blend_ticks;
    moby_change_state(moby, 6, -1);
    return (*(u8 *)((u8 *)moby + 0x20) ^ old_state) != 0;
}
/* localdecomp:end func_L08_0039ADC0 */

/* localdecomp:start func_L08_0039AE10 */

/* Script command: puts the character in state 7 (move, with animation speed following pvars
   +0x240), storing the animation blend time and whether to report completion to the controller.
   Returns 1 if the state changed. */
s32 aquatos_actor_command_walk(void *moby, s32 report_done, s32 blend_ticks) {
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);
    u8 old_state = *(u8 *)((u8 *)moby + 0x20);
    *(u8 *)(pvars + 0x490) = report_done;
    *(u32 *)(pvars + 0x47C) = blend_ticks;
    moby_change_state((void *)moby, 7, -1);
    return *(u8 *)((u8 *)moby + 0x20) != old_state;
}
/* localdecomp:end func_L08_0039AE10 */

/* localdecomp:start func_L08_0039AE60 */

/* Script command: puts the character in state 8 (move, with animation speed following pvars
   +0x240), storing the animation blend time and whether to report completion to the controller.
   Returns 1 if the state changed. */
s32 aquatos_actor_command_run(void *moby, s32 report_done, s32 blend_ticks) {
    u8 old_state;
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    old_state = *(u8 *)((u8 *)moby + 0x20);
    *(u8 *)((u8 *)pvars + 0x490) = report_done;
    *(s32 *)((u8 *)pvars + 0x47C) = blend_ticks;
    moby_change_state(moby, 8, -1);
    return (*(u8 *)((u8 *)moby + 0x20) ^ old_state) != 0;
}
/* localdecomp:end func_L08_0039AE60 */

/* localdecomp:start func_L08_0039AEB0 */
void moby_change_state(void *, s32, s32);

/* Script command: puts the character in state 9 (turn towards the point at pvars +0x4A0),
   storing the animation blend time and whether to report completion to the controller. Returns 1
   if the state changed. */
s32 aquatos_actor_command_turn_to_point(u8 *moby, u8 report_done, s32 blend_ticks) {
    u8 old_state = *(moby + 0x20);
    u8 *pvars = *(u8 **)(moby + 0x68);
    *(u8 *)(pvars + 0x490) = report_done;
    *(s32 *)(pvars + 0x47C) = blend_ticks;
    moby_change_state(moby, 9, -1);
    return (*(moby + 0x20) ^ old_state) != 0;
}
/* localdecomp:end func_L08_0039AEB0 */

/* localdecomp:start func_L08_0039AF00 */
void moby_change_state(void *, s32, s32);

/* Script command: puts the character in state 10 (jump), storing the animation blend time and
   whether to report completion to the controller. Returns 1 if the state changed. */
s32 aquatos_actor_command_jump(u8 *moby, s32 report_done, s32 blend_ticks) {
    u8 *pvars;
    s32 old_state;
    s32 new_state;

    old_state = moby[0x20];
    pvars = *(u8 **)(moby + 0x68);
    *(u8 *)(pvars + 0x490) = report_done;
    *(s32 *)(pvars + 0x47C) = blend_ticks;
    moby_change_state(moby, 10, -1);
    new_state = moby[0x20];
    return (new_state ^ old_state) != 0;
}
/* localdecomp:end func_L08_0039AF00 */

/* localdecomp:start func_L08_0039AF50 */
void moby_change_state(void *, s32, s32);

/* Script command: puts the character in state 11 (fight), storing the animation blend time and
   whether to report completion to the controller. Returns 1 if the state changed. */
s32 aquatos_actor_command_fight(u8 *moby, u8 report_done, s32 blend_ticks) {
    u8 old_state = moby[0x20];
    u8 *pvars = *(u8 **)(moby + 0x68);

    pvars[0x490] = report_done;
    *(s32 *)(pvars + 0x47C) = blend_ticks;
    moby_change_state((void *)moby, 11, -1);
    return (moby[0x20] ^ old_state) != 0;
}
/* localdecomp:end func_L08_0039AF50 */

/* localdecomp:start func_L08_0039AFA0 */
typedef int u128_t __attribute__((mode(TI)));

extern u8 *moby_array;
__asm__(".extern D_L08_001DF21C, 4");
void moby_set_state(s32, s32, s32);
void moby_change_state(void *, s32, s32);

/* Script command to move onto the moby named by the linked moby's pvars +0x60: copies that
   moby's position to pvars +0x4A0 and sets state 15 to face it, or goes straight to state 16.
   Returns 1 if the state changed. */
s32 aquatos_actor_command_move_to_moby(void *moby, s32 report_done, s32 blend_ticks) {
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);
    u8 *linked_moby = *(u8 **)(*(u8 **)((u8 *)moby + 0xB8) + 0xB8);
    u8 *linked_pvars = *(u8 **)(linked_moby + 0x68);
    u8 old_state = *(u8 *)((u8 *)moby + 0x20);
    s32 target_index;

    *(u8 *)(pvars + 0x490) = report_done;
    *(s32 *)(pvars + 0x47C) = blend_ticks;
    target_index = *(s32 *)(linked_pvars + 0x60);
    if (target_index != -1 && *(u8 *)((u8 *)moby + 0x20) < 0xF) {
        *(u128_t *)(pvars + 0x4A0) = *(u128_t *)(moby_array + (target_index << 8) + 0x10);
        moby_set_state((s32) moby, 0xF, -1);
    } else {
        moby_change_state(moby, 0x10, -1);
    }
    return (*(u8 *)((u8 *)moby + 0x20) ^ old_state) != 0;
}
/* localdecomp:end func_L08_0039AFA0 */
