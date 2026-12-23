#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/moby/moby_wobble_update.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern unsigned long moby_pack_render_fields(u8 *, unsigned long, unsigned long, unsigned long, unsigned long);
extern void moby_sway_update();
extern s32 moby_play_sound();
/* --- end of declarations from other files --- */

typedef int Q_3C1440 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3C1440;
typedef struct { u8 p0[0x10]; V_3C1440 pos; u8 p20[0xA0]; u8 fC0[0x30]; V_3C1440 fF0; } SwayingMoby;
typedef struct {
    V_3C1440 f0; V_3C1440 f10; u8 f20[0x10]; f32 f30[3]; f32 f3C[3]; f32 f48[3]; f32 f54[3];
    f32 f60; f32 f64; f32 f68; f32 f6C; f32 f70; f32 f74; f32 f78[3]; f32 f84[3]; f32 f90[3]; f32 f9C[3]; s32 fA8; s32 fAC;
} MobySway;
typedef struct { u8 p0[0x80]; V_3C1440 f80; u8 p90[0x2CC]; SwayingMoby *f35C; s32 f360; } SwayHeroView;
extern SwayHeroView hero;
extern s32 func_0011A264(void *, s32, s32);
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
#define VSUB_3C1440(d, a, b) { Q_3C1440 p, q; __asm__("lqc2 %0, %1" : "=j"(p) : "m"(a)); __asm__("lqc2 %0, %1" : "=j"(q) : "m"(b)); __asm__("vsub.xyz %0, %1, %2" : "=j"(p) : "j"(p), "j"(q)); __asm__("sqc2 %1, %0" : "=m"(d) : "j"(p)); }
/* localdecomp:start func_003C6D48 */
/* v = a - b (xyz) through VU0: an inlined vector helper; both branches' asm carry its lines, so cross-jumping merges their vsub/sqc2 tails */
static __inline__ void vsub_3C6D48(V_3C1440 *d, V_3C1440 *a, V_3C1440 *b) {
    Q_3C1440 p, q;
    __asm__("lqc2 %0, %1" : "=j"(p) : "m"(*a));
    __asm__("lqc2 %0, %1" : "=j"(q) : "m"(*b));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(p) : "j"(p), "j"(q));
    __asm__("sqc2 %1, %0" : "=m"(*d) : "j"(p));
}
/* Updates a bobbing moby for one tick: a load (load_pos, or the hero standing on it) tilts and
   pushes its spring, idle bobbing is added, and the moby is turned and moved about its pivot.
   Its motion is recorded for anything riding it. */
void moby_sway_update(SwayingMoby *moby, MobySway *wobble, V_3C1440 *load_pos) {
    V_3C1440 old_pos, old_rot;
    f32 torque[4] __attribute__((aligned(16)));
    V_3C1440 offset, tilt, f, tilt_matrix[3], i, k, delta_pos;
    s32 n;
    f32 *bob;
    s32 motion_record;
    s32 m;
    old_pos = moby->pos;
    old_rot = moby->fF0;
    func_0011A264(torque, 0, 0x10);
    if (load_pos != 0 || (hero.f35C == moby && hero.f360 >= 2)) {
        if (load_pos != 0) vsub_3C6D48(&offset, load_pos, &moby->pos);
        else vsub_3C6D48(&offset, &hero.f80, &moby->pos);
        vec_to_moby_space(moby, &offset, &offset, 0);
        vsub_3C6D48(&offset, &offset, &wobble->f10);
        torque[0] = -offset.y * wobble->f6C;
        torque[1] = offset.x * wobble->f70;
        torque[2] = -wobble->f74;
        /* The impact push is applied when a load arrives, not while it stays. */
        if (wobble->fAC == 0) {
            for (m = 0; m < 3; m++) wobble->f3C[m] += torque[m] * wobble->f78[m];
            wobble->fAC = 8;
        }
    } else {
        timer_tick(&wobble->fAC);
    }
    bob = &offset.x;
    for (n = 0; n < 3; n++) {
        wobble->f3C[n] += wobble->f48[n] * (torque[n] - wobble->f30[n]);
        wobble->f3C[n] -= wobble->f54[n] * wobble->f3C[n];
        wobble->f30[n] += wobble->f3C[n];
        wobble->f84[n] = angle_add(wobble->f84[n], wobble->f90[n]);
        bob[n] = wobble->f9C[n] * fast_sin(wobble->f84[n]);
    }
    *(Q_3C1440 *)&f = 0;
    f.x = wobble->f30[0] + offset.x;
    f.y = wobble->f30[1] + offset.y;
    tilt = f;
    if (wobble->f60 < tilt.x) tilt.x = wobble->f60;
    else if (tilt.x < -wobble->f60) tilt.x = -wobble->f60;
    if (tilt.y > wobble->f64) tilt.y = wobble->f64;
    else if (tilt.y < -wobble->f64) tilt.y = -wobble->f64;
    mat3_from_euler_vu0(tilt_matrix, &tilt);
    mat3_from_euler_vu0(moby->fC0, wobble->f20);
    matrix_multiply(moby->fC0, moby->fC0, tilt_matrix);
    f = wobble->f10;
    f.z = f.z + offset.z;
    vec_rotate_by_matrix(&i, &f, moby->fC0);
    {
        Q_3C1440 t1, t2, t3, t4, w, t5, t6, t7, t8;
        __asm__("lqc2 %0, %1" : "=j"(t1) : "m"(i));
        __asm__("lqc2 %0, %1" : "=j"(t2) : "m"(moby->pos));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(t3) : "j"(t1), "j"(t2));
        __asm__("lqc2 %0, %1" : "=j"(t4) : "m"(wobble->f0));
        __asm__("sqc2 %1, %0" : "=m"(i) : "j"(t3));
        __asm__("lqc2 %0, %1" : "=j"(w) : "m"(moby->pos));
        __asm__("lqc2 %0, %1" : "=j"(t5) : "m"(i));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(t6) : "j"(t4), "j"(t5));
        __asm__("sqc2 %1, %0" : "=m"(k) : "j"(t6));
        __asm__("lqc2 %0, %1" : "=j"(t7) : "m"(k));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(t8) : "j"(w), "j"(t7));
        __asm__("sqc2 %1, %0" : "=m"(moby->pos) : "j"(t8));
    }
    {
        f32 v = -wobble->f30[2];
        if (wobble->f68 < v) v = wobble->f68;
        else if (v < -wobble->f68) v = -wobble->f68;
        moby_offset_down_gravity(moby, &moby->pos, &moby->pos, v);
    }
    motion_record = moby_moving_collision(moby);
    if (motion_record != 0) {
        Q_3C1440 x, y;
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(old_pos));
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(moby->pos));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(delta_pos) : "j"(x));
        moby_record_motion(motion_record, &delta_pos, &old_rot, &moby->fF0);
    }
}
/* localdecomp:end func_003C6D48 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C7200);

/* localdecomp:start func_003C7258 */
typedef struct { u16 id; u16 t; } AnimSoundTrigger;
typedef struct { u8 p0[0x10]; u8 k; u8 p11; u8 n; u8 p13[9]; AnimSoundTrigger e[1]; } AnimSoundSequence;
typedef struct { u8 p0[0xC]; u8 cnt; u8 pD[0x3B]; AnimSoundSequence *y[1]; } AnimSoundClass;
typedef struct { u8 p0[0x24]; AnimSoundClass *x; } AnimSoundMoby;
/* Plays the sounds attached to sequence idx of the moby's class whose time is no later than
   keyframe t. */
void moby_play_triggers_until(AnimSoundMoby *moby, s32 seq, u16 key) {
    AnimSoundClass *class_data = moby->x;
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
/* Packs a into the upper word and b, c, d into the low three bytes of the 64-bit value at +0x38,
   stores it and returns it. */
unsigned long moby_pack_render_fields(u8 *moby, unsigned long upper, unsigned long byte0, unsigned long byte1, unsigned long byte2) {
    register unsigned long shifted __asm__("$5") = upper << 32;
    __asm__ volatile("" : "+r"(shifted));
    byte1 <<= 8;
    byte2 <<= 16;
    __asm__ volatile("" : "+r"(byte2));
    return *(unsigned long *)(moby + 0x38) = shifted | byte0 | byte1 | byte2;
}
/* localdecomp:end func_003C7348 */
