#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_11.h"
#include "names/us/levels/shared.h"
#include "pvars/obani_moons.h"
#include "structs/moby.h"
#include "structs/enemy.h"

/*
 * NTSC-U version of `obani_trooper_shot_update` in
 * src/levels/11_obani_moons/render/obani_force_field_draw.c. Constants changed from PAL to NTSC-U:
 * 4 -> 5; 0.04 -> 0.0333333.
 */
#include "vu0.h"
#include "structs/obani_moons_records.h"
#include "structs/sound.h"
extern u8 sound_slots_base_us[];
extern void sound_stop_us(s32);
extern void moby_remove_us(void *);
extern s32 D_L11_001E1020_003AD020[12] __attribute__((section(".sdata")));
extern void moby_gravity_up(void *, void *, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void obani_trooper_shot_build_arc_us(struct Moby *);

/* localdecomp:start func_L11_003AD020 */
extern void projectile_curve_update(s32, void *, s32);
extern s32 timer_tick_us(void *);
extern void projectile_curve_release(s32);
extern s32 class_sound_play(s32, s32, void *, s32);
extern s32 vec3_cross_us(void *, void *, void *);
extern struct DamageRecord *moby_damage_record_us(s32);
extern s32 coll_line_damage(void *, void *, void *, s32, s32, s32, s32, f32, f32);
extern void obani_trooper_shot_animate_arc(struct Moby *);
extern void obani_trooper_shot_draw_arc(u8 *);
extern void obani_trooper_shot_draw_glows_us(u8 *);
extern void draw_callback2_add(void *, void *);

/* Steps a moving beam moby: advances it by its velocity, counts down a timer then removes it
 * (stopping its sound), keeps a looping sound, and draws a segment between two points along its
 * direction that grows to length 1.5. */
void obani_trooper_shot_update_us(struct Moby *m)
{
    struct ObaniTrooperShotVars *v = m->pvar;
    vu0_v4 mtx;
    vu0_v4 dir;
    vu0_v4 a;
    vu0_v4 b;
    s32 idx;
    struct SoundSlot *e;
    struct DamageRecord *p;
    f32 s;
    f32 t;

    projectile_curve_update(v->curve_record, v, 0);
    vec_add_ab(&m->position, &m->position, v);
    if (timer_tick_us(v->unk_14) != 0) {
        projectile_curve_release(v->curve_record);
        D_L11_001E1020_003AD020[v->arc_slot] = 0;
        idx = v->sound_slot;
        if (idx != -1) {
            e = sound_slots_base_us + (idx << 7);
            if (e->owner == m && e->state != 0) {
                sound_stop_us(idx);
            }
        }
        v->sound_slot = -1;
        moby_remove_us(m);
        return;
    }
    if (v->sound_slot == -1) {
        goto spawn;
    }
    e = sound_slots_base_us + (v->sound_slot << 7);
    if (e->owner != m || e->state == 0) {
spawn:
        v->sound_slot = class_sound_play(7, 4, m, 0x1BF6);
    }
    s = 1.0f;
    moby_gravity_up(m, &mtx, 1);
    vec3_cross_us(&dir, &mtx, v);
    vec_set_length_us(&a, &dir, v->half_width);
    vec_add_ba(&a, &a, &m->position);
    vec_set_length_us(&b, &dir, -v->half_width);
    vec_add_ab(&b, &b, &m->position);
    p = moby_damage_record_us((s32)m->parent);
    if (p != 0) {
        s = (f32)p->damage;
    }
    coll_line_damage(m, &a, &b, 1, 0, 1, 0, s, 0.0f);
    if (v->arc_frames_left == 0) {
        v->unk_2C = 5;
        obani_trooper_shot_build_arc_us(m);
    }
    obani_trooper_shot_animate_arc(m);
    draw_callback2_add(obani_trooper_shot_draw_arc, m);
    draw_callback2_add(obani_trooper_shot_draw_glows_us, m);
    t = v->half_width + 0.0333333351f;
    v->half_width = t;
    if (1.5f < t) {
        v->half_width = 1.5f;
    }
}
/* localdecomp:end func_L11_003AD020 */
