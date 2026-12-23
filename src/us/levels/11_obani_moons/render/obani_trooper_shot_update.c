#include "common.h"
#include "names/us/levels/level_11.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L11_003AEDE8 (src/levels/11_obani_moons/L11_003AE1B0.c): 4 -> 5; 0.04 -> 0.0333333 */
#include "vu0.h"
extern u8 sound_slots_base_us[];
extern void func_0039FB08(s32);
extern void func_003BD360(void *);
extern s32 D_L11_001E1020_003AD020[12] __attribute__((section(".sdata")));
extern void moby_gravity_up(void *, void *, s32);
extern void func_00388830(void *, void *, f32);
extern void obani_trooper_shot_build_arc_us(u8 *);

/* localdecomp:start func_L11_003AD020 */
typedef struct {
    vu0_v4 f0;
    s32 f10;
    s32 f14;
    f32 f18;
    s32 f1C;
    u8 pad20[0x2C - 0x20];
    s32 f2C;
    u8 pad30[0x40 - 0x30];
    s32 f40;
    s32 f44;
} TrooperShotVars;
extern s32 D_L11_001E1020_003AD020[12] __attribute__((section(".sdata")));
extern u8 sound_slots_base_us[];
extern void projectile_curve_update(s32, void *, s32);
extern s32 func_00388398(void *);
extern void projectile_curve_release(s32);
extern void func_0039FB08(s32);
extern void func_003BD360(void *);
extern s32 class_sound_play(s32, s32, void *, s32);
extern void moby_gravity_up(void *, void *, s32);
extern s32 func_00388758(void *, void *, void *);
extern void func_00388830(void *, void *, f32);
extern u8 *func_0037E0B8(s32);
extern s32 coll_line_damage(void *, void *, void *, s32, s32, s32, s32, f32, f32);
extern void obani_trooper_shot_build_arc_us(u8 *);
extern void obani_trooper_shot_animate_arc(u8 *);
extern void obani_trooper_shot_draw_arc(u8 *);
extern void obani_trooper_shot_draw_glows(u8 *);
extern void draw_callback2_add(void *, void *);

/* Steps a moving beam moby: advances it by its velocity, counts down a timer then removes it
 * (stopping its sound), keeps a looping sound, and draws a segment between two points along its
 * direction that grows to length 1.5. */
void obani_trooper_shot_update_us(u8 *m)
{
    TrooperShotVars *v = *(TrooperShotVars **)(m + 0x68);
    vu0_v4 mtx;
    vu0_v4 dir;
    vu0_v4 a;
    vu0_v4 b;
    s32 idx;
    u8 *e;
    u8 *p;
    f32 s;
    f32 t;

    projectile_curve_update(v->f10, v, 0);
    vec_add_ab(m + 0x10, m + 0x10, v);
    if (func_00388398(&v->f14) != 0) {
        projectile_curve_release(v->f10);
        D_L11_001E1020_003AD020[v->f40] = 0;
        idx = v->f44;
        if (idx != -1) {
            e = sound_slots_base_us + (idx << 7);
            if (*(u8 **)(e + 0xDC) == m && e[0xD0] != 0) {
                func_0039FB08(idx);
            }
        }
        v->f44 = -1;
        func_003BD360(m);
        return;
    }
    if (v->f44 == -1) {
        goto spawn;
    }
    e = sound_slots_base_us + (v->f44 << 7);
    if (*(u8 **)(e + 0xDC) != m || e[0xD0] == 0) {
spawn:
        v->f44 = class_sound_play(7, 4, m, 0x1BF6);
    }
    s = 1.0f;
    moby_gravity_up(m, &mtx, 1);
    func_00388758(&dir, &mtx, v);
    func_00388830(&a, &dir, v->f18);
    vec_add_ba(&a, &a, m + 0x10);
    func_00388830(&b, &dir, -v->f18);
    vec_add_ab(&b, &b, m + 0x10);
    p = func_0037E0B8(*(s32 *)(m + 0xB8));
    if (p != 0) {
        s = (f32)p[0x14];
    }
    coll_line_damage(m, &a, &b, 1, 0, 1, 0, s, 0.0f);
    if (v->f1C == 0) {
        v->f2C = 5;
        obani_trooper_shot_build_arc_us(m);
    }
    obani_trooper_shot_animate_arc(m);
    draw_callback2_add(obani_trooper_shot_draw_arc, m);
    draw_callback2_add(obani_trooper_shot_draw_glows, m);
    t = v->f18 + 0.0333333351f;
    v->f18 = t;
    if (1.5f < t) {
        v->f18 = 1.5f;
    }
}
/* localdecomp:end func_L11_003AD020 */
