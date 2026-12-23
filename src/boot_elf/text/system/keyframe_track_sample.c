#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/keyframe_track_sample.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003AAD90 */
extern char gui_keyframe_track_vtable[];
extern void gui_behavior_destroy();
/* Destructor of a behavior class (vtable `gui_keyframe_track_vtable`): sets its vtable and runs the base
   destructor. */
void gui_keyframe_behavior_destroy(u8 *behavior) {
    *(void **)(behavior + 4) = gui_keyframe_track_vtable;
    gui_behavior_destroy(behavior);
}
/* localdecomp:end func_003AAD90 */

typedef struct K_3A54A0 { struct K_3A54A0 *next; u8 p4[4]; f32 t; f32 v[4]; } K_3A54A0;
typedef struct { u8 p0[0xC]; K_3A54A0 *k; u32 n; s32 mode; } H_3A54A0;
typedef struct { u8 p0[8]; H_3A54A0 *h; } O_3A54A0;
/* localdecomp:start func_003AADB8 */
typedef struct InterpolatorKey {
    struct InterpolatorKey *next;
    int unknown;
    float time;
    float value[4];
} InterpolatorKey;
typedef struct { char pad[12]; InterpolatorKey *first; unsigned int count; int mode; } InterpolatorKeyTrack;
typedef struct { char pad[8]; InterpolatorKeyTrack *track; } InterpolatorKeyOwner;

/* Samples a keyframe track at `time` into the four floats of `out`, interpolating linearly
   between the neighboring keys (track modes 0 and 1; mode 2 writes nothing). */
void keyframe_track_sample(InterpolatorKeyOwner *owner, float *out, float time) {
    InterpolatorKey *key, *prev;
    unsigned int i;
    float t;
    if (owner->track->count == 0) return;
    if (owner->track->count == 1) {
        out[0] = owner->track->first->value[0];
        out[1] = owner->track->first->value[1];
        out[2] = owner->track->first->value[2];
        out[3] = owner->track->first->value[3];
        return;
    }
    key = owner->track->first;
    prev = key;
    for (i = 0; i < owner->track->count; i++) {
        if (key->next != 0 && key->time <= time) {
            prev = key;
            key = key->next;
        } else {
            break;
        }
    }
    t = (time - prev->time) / (key->time - prev->time);
    switch (owner->track->mode) {
    case 0: case 1:
        out[0] = (1.0f-t)*prev->value[0] + t*key->value[0];
        out[1] = (1.0f-t)*prev->value[1] + t*key->value[1];
        out[2] = (1.0f-t)*prev->value[2] + t*key->value[2];
        out[3] = (1.0f-t)*prev->value[3] + t*key->value[3];
        break;
    case 2:
        break;
    }
}
/* localdecomp:end func_003AADB8 */

/* localdecomp:start func_003AAF20 */
extern u8 gui_interpolator_vtable[];

/* Constructor of the interpolator base class: stores its vtable pointer in the object. */
void gui_interpolator_init(void *interpolator) {
    register void *dest __asm__("$2");    // $v0 ($2)
    register s32 val __asm__("$3");       // $v1 ($3)

    // Force the exact 64-bit move instruction (daddu) at offset 0.
    // This generates the exact machine code bytes for 0x0080102d.
    __asm__ volatile("daddu %0, %1, $0" : "=r"(dest) : "r"(interpolator));

    val = (s32)&gui_interpolator_vtable;

    __asm__ volatile("" : : "r"(dest), "r"(val));

    *(s32 *)dest = val;
}
/* localdecomp:end func_003AAF20 */

/* localdecomp:start func_003AAF38 */
extern u8 gui_interpolator_vtable[];
extern s32 operator_delete();
/* Base destructor of an interpolator: restores the base vtable and frees the object when bit 0
   of `flags` is set. */
void gui_interpolator_destroy(void **interpolator, s32 flags) { *interpolator = gui_interpolator_vtable; if (flags & 1) operator_delete(interpolator); }
/* localdecomp:end func_003AAF38 */

/* localdecomp:start func_003AAF68 */
/* Linearly interpolates four floats from `a` to `b` by `t` into `out`. */
void lerp_float4_method(s32 unused, f32 *out, f32 *a, f32 *b, f32 t) {
    f32 inv_t = 1.0f - t;
    out[0] = inv_t * a[0] + t * b[0];
    out[1] = inv_t * a[1] + t * b[1];
    out[2] = inv_t * a[2] + t * b[2];
    out[3] = inv_t * a[3] + t * b[3];
}
/* localdecomp:end func_003AAF68 */

/* localdecomp:start func_003AAFD8 */
extern s32 colour_lerp(f32, s32, s32);
/* Interpolates four packed colors from `a` to `b` by `t` into `out`, one `colour_lerp` blend per
   color. */
void lerp_color4_method(f32 t, s32 x, s32 *out, s32 *a, s32 *b) {
    out[0] = colour_lerp(t, a[0], b[0]);
    out[1] = colour_lerp(t, a[1], b[1]);
    out[2] = colour_lerp(t, a[2], b[2]);
    out[3] = colour_lerp(t, a[3], b[3]);
}
/* localdecomp:end func_003AAFD8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003AB068);

/* localdecomp:start func_003AB078 */
extern f32 hermite_interpolate(f32, f32, f32, f32, f32);
/* Evaluates a Hermite easing curve from 0 to 1 at `t`, using the two tangents stored in the
   object, and writes the result to `out`. */
void ease_hermite_evaluate(u8 *curve, f32 *out, f32 t) {
    *out = hermite_interpolate(t, 0.0f, *(f32 *)(curve + 8), *(f32 *)(curve + 0xC), 1.0f);
}
/* localdecomp:end func_003AB078 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003AB0B8);

/* localdecomp:start func_003AB0C8 */
extern u8 gui_lerp_float4_pairs_vtable[];
extern void pool_free();
extern void gui_behavior_destroy();
/* Destructor of a pooled behavior (vtable `gui_lerp_float4_pairs_vtable`): returns its block at +0x28 to the pool at
   +0x2C, then runs the base behavior destructor. */
void gui_pooled_behavior_destroy(u8 *behavior, s32 flags) {
    *(void **)(behavior + 4) = gui_lerp_float4_pairs_vtable;
    pool_free(*(void **)(behavior + 0x2C), *(s32 *)(behavior + 0x28));
    gui_behavior_destroy(behavior, flags);
}
/* localdecomp:end func_003AB0C8 */

/* localdecomp:start func_003AB118 */
/* Interpolates four channels by `t` into `out`, each between a pair of values stored in the
   object from offset 8 on. */
void lerp_float4_pairs_method(f32 *object, f32 *out, f32 t) {
    f32 inv_t = 1.0f - t;
    out[0] = inv_t * object[2] + t * object[3];
    out[1] = inv_t * object[4] + t * object[5];
    out[2] = inv_t * object[6] + t * object[7];
    out[3] = inv_t * object[8] + t * object[9];
}
/* localdecomp:end func_003AB118 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003AB188);

/* localdecomp:start func_003AB198 */
extern void gui_behavior_destroy();
/* Destructor of a derived behavior: only runs the base behavior destructor. */
void func_003AB198(void) {
    gui_behavior_destroy();
}
/* localdecomp:end func_003AB198 */

/* localdecomp:start func_003AB1B8 */
extern void gui_behavior_destroy();
/* Destructor of a derived behavior: only runs the base behavior destructor. */
void ease_hermite_destroy(void) {
    gui_behavior_destroy();
}
/* localdecomp:end func_003AB1B8 */

extern s32 gui_lerp_float4_vtable[];
extern void gui_interpolator_destroy();

/* localdecomp:start func_003AB1D8 */
extern s32 gui_lerp_float4_vtable[2];
extern void gui_interpolator_destroy();
/* Destructor of the interpolator with vtable `gui_lerp_float4_vtable` (probably the float one): sets that
   vtable, then runs the base destructor. */
void lerp_float4_destroy(void **interpolator, s32 flags) {
    *interpolator = gui_lerp_float4_vtable;
    gui_interpolator_destroy(interpolator, flags);
}
/* localdecomp:end func_003AB1D8 */

extern s32 gui_lerp_color4_vtable[];
extern void gui_interpolator_destroy();

/* localdecomp:start func_003AB1F8 */
extern s32 gui_lerp_color4_vtable[2];
extern void gui_interpolator_destroy();
/* Destructor of the interpolator with vtable `gui_lerp_color4_vtable` (probably the color one): sets that
   vtable, then runs the base destructor. */
void lerp_color4_destroy(void **interpolator, s32 flags) {
    *interpolator = gui_lerp_color4_vtable;
    gui_interpolator_destroy(interpolator, flags);
}
/* localdecomp:end func_003AB1F8 */
