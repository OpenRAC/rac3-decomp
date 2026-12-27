#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/tween_construct.h"
#include "structs/frontbin_records.h"
#include "structs/boot_elf_records.h"
#include "structs/system_types.h"
#include "structs/weapons_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern u8 *widget3d_construct_front(void *);

LINKER_REMNANT("asm/remnants", func_003AD328);

/* localdecomp:start func_003AD3F0 */
/* Tween constructor: zeroes the four quadwords of key values and returns the object. */
void *tween_construct(u8 *tween) {
    s32 i;
    s32 *key_values = (s32 *)(tween + 0x30);
    for (i = 3; i != -1; i--) {
        key_values[0] = 0;
        key_values[1] = 0;
        key_values[2] = 0;
        key_values[3] = 0;
        key_values += 4;
    }
    return tween;
}
/* localdecomp:end func_003AD3F0 */

extern u8 tween_set_key_003AD428[];
extern u8 tween_set_tangents_003AD428[];
/* localdecomp:start func_003AD428 */
typedef void (*Set5_3AD428)(void *, s32, f32, f32, f32, f32, f32);
typedef void (*Set2_3AD428)(void *, s32, f32, f32);

/* Resets a tween to its default: stopped, no target or interpolator, speed 0.005 per frame, and
   two keys running from all zeros at time 0 to all ones at time 1. */
void tween_init(TweenConstructGuiTween *tween)
{
    f32 zero;
    tween->time = 0;
    tween->running = 0;
    zero = tween->time;
    tween->target = 0;
    tween->interpolator = 0;
    tween->speed = 0.005f;
    ((Set5_3AD428)tween_set_key_003AD428)(tween, 0, zero, zero, zero, zero, zero);
    ((Set5_3AD428)tween_set_key_003AD428)(tween, 1, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
    tween->key_count = 2;
    ((Set2_3AD428)tween_set_tangents_003AD428)(tween, 0, zero, zero);
    tween->mode = 0;
    tween->direction = 1;
}
/* localdecomp:end func_003AD428 */

LINKER_REMNANT("asm/remnants", func_003AD4E0);

/* localdecomp:start func_003AD4E8 */
/* Sets the block a tween writes its result to. */
void tween_set_target(struct TweenSetInterpolatorTween *tween, s32 target) {
    tween->target = target;
}
/* localdecomp:end func_003AD4E8 */

LINKER_REMNANT("asm/remnants", func_003AD4F0);

/* localdecomp:start func_003AD500 */

/* Puts a tween at time 1.0 and marks it running. */
void tween_jump_to_end(InitContext* tween) {
    // 0: lui $at, 0x3f80
    // 4: mtc1 $at, $f1
    register f32 constant_one __asm__("$f1") = 1.0f;

    // FENCE 1: Blocks 'li $v0, 1' from climbing to offset 0:
    __asm__ __volatile__ ("");

    // 8: li $v0, 1
    tween->byte_flag = 1;

    // c: lwc1 $f0, 0x18($a0)
    (void)((volatile InitContext*)tween)->float_field;

    // MEMORY CLOBBER FENCE:
    // This tells ee-gcc that all previous memory actions (the lwc1 load) must be 
    // completely processed and finalized before any subsequent memory instructions 
    // are evaluated. This forces 'sb' perfectly down to offset 10:!
    __asm__ __volatile__ ("" : : : "memory");

    // 18: swc1 $f1, 0x18($a0)
    tween->float_field = constant_one;
}
/* localdecomp:end func_003AD500 */

/* localdecomp:start func_003AD520 */
/* Sets the interpolator a tween uses to blend between keys. */
void tween_set_interpolator(struct TweenSetInterpolatorTween *tween, s32 interpolator) {
    tween->interpolator = interpolator;
}
/* localdecomp:end func_003AD520 */

/* localdecomp:start func_003AD528 */
/* Sets the tween's running flag and returns the previous one. */
u8 tween_set_running(void *tween, u8 running) {
    u8 was_running = *((u8 *)tween + 0x28);
    *((u8 *)tween + 0x28) = running;
    return was_running;
}
/* localdecomp:end func_003AD528 */

/* localdecomp:start func_003AD538 */
/* Sets key `key` of a tween: its time `time` and its four values. */
void tween_set_key(TweenConstructGuiTweenKeys *tween, s32 key, f32 time, f32 v0, f32 v1, f32 v2, f32 v3) {
    tween->values[key][0] = v0;
    tween->values[key][1] = v1;
    tween->values[key][2] = v2;
    tween->values[key][3] = v3;
    tween->times[key] = time;
}
/* localdecomp:end func_003AD538 */

/* localdecomp:start func_003AD570 */
/* Sets the two curve tangents of key `key`. */
void tween_set_tangents(GuiTweenTangents *tween, s32 key, f32 tangent_a, f32 tangent_b) {
    tween->a[key] = tangent_a; tween->b[key] = tangent_b;
}
/* localdecomp:end func_003AD570 */

/* localdecomp:start func_003AD588 */
/* Sets how many keys a tween has. */
void tween_set_key_count(struct TweenSetInterpolatorTween *tween, s32 count) {
    tween->count = count;
}
/* localdecomp:end func_003AD588 */

/* localdecomp:start func_003AD590 */
/* Sets the tween's play direction (1 forwards, -1 backwards). If it is not running it starts
   from the matching end. */
void tween_play(struct WeaponPanelResetTween2 *tween, s32 direction) {
    tween->direction = direction;
    if (tween->unk_28 == 0) {
        if (direction == 1) tween->unk_18 = 0.0f;
        else tween->unk_18 = 1.0f;
        tween->unk_28 = 1;
    }
}
/* localdecomp:end func_003AD590 */

/* localdecomp:start func_003AD5D0 */
/* Sets the tween's mode word (the callers here pass 0). */
void tween_set_mode(struct TweenSetInterpolatorTween *tween, s32 mode) {
    tween->mode = mode;
}
/* localdecomp:end func_003AD5D0 */

/* localdecomp:start func_003AD5D8 */
/* Sets how far a tween's time advances per step. */
void tween_set_speed(struct TweenSetInterpolatorTween *tween, f32 speed) {
    tween->speed = speed;
}
/* localdecomp:end func_003AD5D8 */

LINKER_REMNANT("asm/remnants", func_003AD5E0);

/* From the NTSC decomp's func_003A8060. */

/* Retail reaches these two globals with lui/addiu, not through $gp: an unsized array is
   never small data, so it always gets lui (docs/wiki/Matching-Patterns.md, "Globals: gp vs lui"). */
extern s32 gui_lerp_float4_vtable[];
extern s32 gui_lerp_color4_vtable[];

/* localdecomp:start func_003AD608 */
/* Constructor of a weapon HUD panel (ammo, bolts and quick select): constructs all of its
   widgets, tweens and the two interpolators. */
struct Widget2 *weapon_panel_construct(struct Widget2 *panel) {
    u8 *q;
    u8 *a, *b, *c;
    s32 i;
    widget3d_construct_front(panel);
    widget3d_construct_front(panel->unk_3C);
    widget3d_construct_front(panel->unk_78);
    text_widget_construct(panel->unk_D0);
    sprite_widget_construct(panel->unk_110);
    widget3d_construct_front(panel->unk_140);
    widget3d_construct_front(panel->unk_17C);
    text_widget_construct(panel->unk_1D0);
    sprite_widget_construct(panel->unk_210);
    widget3d_construct_front(panel->unk_244);
    widget3d_construct_front(panel->unk_280);
    q = &panel->unk_280[60];
    for (i = 7; i != -1; i--) { widget3d_construct_front(q); q += 0x3C; }
    widget3d_construct_front(panel->unk_49C);
    widget3d_construct_front(panel->unk_4D8);
    widget3d_construct_front(panel->unk_514);
    widget3d_construct_front(panel->unk_550);
    widget3d_construct_front(panel->unk_58C);
    sprite_widget_construct(panel->unk_5C8);
    sprite_widget_construct(panel->unk_5F8);
    widget3d_construct_front(panel->unk_628);
    q = &panel->unk_628[60];
    for (i = 7; i != -1; i--) { sprite_widget_construct(q); q += 0x30; }
    tween_construct(panel->unk_7E8);
    tween_construct(panel->unk_870);
    tween_construct(panel->unk_8F8);
    tween_construct(panel->unk_980);
    tween_construct(panel->unk_A08);
    tween_construct(panel->unk_A90);
    gui_interpolator_init(&panel->unk_B18);
    panel->unk_B18 = gui_lerp_float4_vtable;
    gui_interpolator_init(&panel->unk_B1C);
    panel->unk_B1C = gui_lerp_color4_vtable;
    return panel;
}
/* localdecomp:end func_003AD608 */

LINKER_REMNANT("asm/remnants", func_003AD7D0);
