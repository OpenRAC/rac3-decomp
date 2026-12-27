#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/moby/moby_wobble_update.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/moby_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void moby_sway_update();
extern s32 moby_play_sound();
/* --- end of declarations from other files --- */

extern unsigned long moby_pack_render_fields(struct Moby *, unsigned long, unsigned long, unsigned long, unsigned long);

extern struct Hero hero;
extern s32 mem_set(void *, s32, s32);
extern void vec_to_moby_space();
extern s32 timer_tick(void *);
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern void mat3_from_euler_vu0();
extern void matrix_multiply();
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void moby_offset_down_gravity(void *, void *, void *, f32);
extern s32 moby_moving_collision();
extern void moby_record_motion();
#define VSUB_3C1440(d, a, b) { vu0_q p, q; __asm__("lqc2 %0, %1" : "=j"(p) : "m"(a)); __asm__("lqc2 %0, %1" : "=j"(q) : "m"(b)); __asm__("vsub.xyz %0, %1, %2" : "=j"(p) : "j"(p), "j"(q)); __asm__("sqc2 %1, %0" : "=m"(d) : "j"(p)); }
/* localdecomp:start func_003C6D48 */
/* v = a - b (xyz) through VU0: an inlined vector helper; both branches' asm carry its lines, so cross-jumping merges their vsub/sqc2 tails */
static __inline__ void vsub_3C6D48(vu0_v4 *d, vu0_v4 *a, vu0_v4 *b) {
    vu0_q p, q;
    __asm__("lqc2 %0, %1" : "=j"(p) : "m"(*a));
    __asm__("lqc2 %0, %1" : "=j"(q) : "m"(*b));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(p) : "j"(p), "j"(q));
    __asm__("sqc2 %1, %0" : "=m"(*d) : "j"(p));
}
/* Updates a bobbing moby for one tick: a load (load_pos, or the hero standing on it) tilts and
   pushes its spring, idle bobbing is added, and the moby is turned and moved about its pivot.
   Its motion is recorded for anything riding it. */
void moby_sway_update(struct Moby *moby, MobySway *wobble, vu0_v4 *load_pos) {
    vu0_v4 old_pos, old_rot;
    f32 torque[4] __attribute__((aligned(16)));
    vu0_v4 offset, tilt, f, tilt_matrix[3], i, k, delta_pos;
    s32 n;
    f32 *bob;
    s32 motion_record;
    s32 m;
    old_pos = moby->position;
    old_rot = moby->rotation;
    mem_set(torque, 0, 0x10);
    if (load_pos != 0 || (hero.ground_moby == moby && hero.ground_frames >= 2)) {
        if (load_pos != 0) vsub_3C6D48(&offset, load_pos, &moby->position);
        else vsub_3C6D48(&offset, &hero.pos, &moby->position);
        vec_to_moby_space(moby, &offset, &offset, 0);
        vsub_3C6D48(&offset, &offset, &wobble->unk_10);
        torque[0] = -offset.y * wobble->unk_6C;
        torque[1] = offset.x * wobble->unk_70;
        torque[2] = -wobble->unk_74;
        /* The impact push is applied when a load arrives, not while it stays. */
        if (wobble->unk_AC == 0) {
            for (m = 0; m < 3; m++) wobble->unk_3C[m] += torque[m] * wobble->unk_78[m];
            wobble->unk_AC = 8;
        }
    } else {
        timer_tick(&wobble->unk_AC);
    }
    bob = &offset.x;
    for (n = 0; n < 3; n++) {
        wobble->unk_3C[n] += wobble->unk_48[n] * (torque[n] - wobble->unk_30[n]);
        wobble->unk_3C[n] -= wobble->unk_54[n] * wobble->unk_3C[n];
        wobble->unk_30[n] += wobble->unk_3C[n];
        wobble->unk_84[n] = angle_add(wobble->unk_84[n], wobble->unk_90[n]);
        bob[n] = wobble->unk_9C[n] * fast_sin(wobble->unk_84[n]);
    }
    *(vu0_q *)&f = 0;
    f.x = wobble->unk_30[0] + offset.x;
    f.y = wobble->unk_30[1] + offset.y;
    tilt = f;
    if (wobble->unk_60 < tilt.x) tilt.x = wobble->unk_60;
    else if (tilt.x < -wobble->unk_60) tilt.x = -wobble->unk_60;
    if (tilt.y > wobble->unk_64) tilt.y = wobble->unk_64;
    else if (tilt.y < -wobble->unk_64) tilt.y = -wobble->unk_64;
    mat3_from_euler_vu0(tilt_matrix, &tilt);
    mat3_from_euler_vu0(moby->matrix, wobble->unk_20);
    matrix_multiply(moby->matrix, moby->matrix, tilt_matrix);
    f = wobble->unk_10;
    f.z = f.z + offset.z;
    vec_rotate_by_matrix(&i, &f, moby->matrix);
    {
        vu0_q t1, t2, t3, t4, w, t5, t6, t7, t8;
        __asm__("lqc2 %0, %1" : "=j"(t1) : "m"(i));
        __asm__("lqc2 %0, %1" : "=j"(t2) : "m"(moby->position));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(t3) : "j"(t1), "j"(t2));
        __asm__("lqc2 %0, %1" : "=j"(t4) : "m"(wobble->unk_00));
        __asm__("sqc2 %1, %0" : "=m"(i) : "j"(t3));
        __asm__("lqc2 %0, %1" : "=j"(w) : "m"(moby->position));
        __asm__("lqc2 %0, %1" : "=j"(t5) : "m"(i));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(t6) : "j"(t4), "j"(t5));
        __asm__("sqc2 %1, %0" : "=m"(k) : "j"(t6));
        __asm__("lqc2 %0, %1" : "=j"(t7) : "m"(k));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(t8) : "j"(w), "j"(t7));
        __asm__("sqc2 %1, %0" : "=m"(moby->position) : "j"(t8));
    }
    {
        f32 v = -wobble->unk_30[2];
        if (wobble->unk_68 < v) v = wobble->unk_68;
        else if (v < -wobble->unk_68) v = -wobble->unk_68;
        moby_offset_down_gravity(moby, &moby->position, &moby->position, v);
    }
    motion_record = moby_moving_collision(moby);
    if (motion_record != 0) {
        vu0_q x, y;
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(old_pos));
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(moby->position));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(delta_pos) : "j"(x));
        moby_record_motion(motion_record, &delta_pos, &old_rot, &moby->rotation);
    }
}
/* localdecomp:end func_003C6D48 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C7200);

/* localdecomp:start func_003C7258 */
/* Plays the sounds attached to sequence idx of the moby's class whose time is no later than
   keyframe t. */
void moby_play_triggers_until(struct Moby *moby, s32 seq, u16 key) {
    AnimSoundClass *class_data = moby->pclass;
    AnimSoundSequence *sequence;
    AnimSoundTrigger *sounds;
    s32 i;
    if (class_data != 0 && seq < class_data->cnt) {
        sequence = class_data->y[seq];
        if (sequence->n != 0) {
            sounds = (AnimSoundTrigger *)((u8 *)sequence + (sequence->k * 4 + 0x1C));
            for (i = 0; i < sequence->n && (key << 4) >= sounds[i].t; i++) {
                moby_play_sound(sounds[i].id, 0, moby);
            }
        }
    }
}
/* localdecomp:end func_003C7258 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C7330);

/* localdecomp:start func_003C7348 */
/*
 * Packs a into the upper word and b, c, d into the low three bytes of the 64-bit value, stores it
 * and returns it.
 */
unsigned long moby_pack_render_fields(struct Moby *moby, unsigned long upper, unsigned long byte0, unsigned long byte1, unsigned long byte2) {
    register unsigned long shifted __asm__("$5") = upper << 32;
    __asm__ volatile("" : "+r"(shifted));
    byte1 <<= 8;
    byte2 <<= 16;
    __asm__ volatile("" : "+r"(byte2));
    return moby->light = shifted | byte0 | byte1 | byte2;
}
/* localdecomp:end func_003C7348 */
