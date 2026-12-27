#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_06.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L06_00357930 */
extern s32 timer_tick_us(s32 *a0);
extern void vec_set_length_us(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line_us(void *, void *, s32, void *, void *);
extern s32 coll_sphere_push(void *, f32, s32, u8 *);
extern s32 ball_damage_us(void *, f32, s32, void *, void *);
extern s32 explosion_spawn_us(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_remove_us(void *);
extern void draw_callback_add(void *, void *);
/* The native callback and a carried PAL function share an address-based name. */
extern void func_L06_00357D58_00357930(u8 *);
extern struct CollOutputMegabot coll_output_megabot_us;
__asm__(".extern D_L06_001DD3A0, 4");
extern f32 megabot_shot_grow_rate_us;
__asm__(".extern D_L06_001DD3A4, 4");
extern f32 megabot_shot_hit_radius_us;
__asm__(".extern D_L06_001DD3A8, 4");
extern f32 megabot_shot_damage_radius_us;
__asm__(".extern D_L06_001DD3B0, 4");
extern f32 megabot_shot_shrink_rate_us;
__asm__(".extern D_L06_001DD3B4, 4");
extern f32 megabot_shot_min_scale_us;

/* Update of the Megabot's gun shot: grows it, moves it by its velocity and, on hitting something,
   touching the hero or running out of time, deals damage, explodes in green and removes it. Also
   shrinks its size over time and queues its drawing. */
void megabot_shot_update_us(struct Moby *a0) {
    struct MegabotShotVars *v = a0->pvar;
    vu0_v4 pos;
    MegabotShellDamage d;
    u8 *owner;
    struct Moby *m;
    s32 hit;
    f32 f;
    f32 lo;

    if (v->unk_24 < 1.0f) {
        f = v->unk_24 + megabot_shot_grow_rate_us;
        v->unk_24 = f;
        if (1.0f < f) {
            v->unk_24 = 1.0f;
        }
    }
    vec_add_ba(&pos, &a0->position, v);
    damage_info_fill(&d, v->owner, 0x10001, v->damage, v);
    d.oclass = a0->oclass;
    vec_sub_ab(&d.dir, &a0->position, (u8 *)v->owner + 0x10);
    d.dir.z = 0.0f;
    vec_set_length_us(&d.dir, &d.dir, 1.66666675f);
    d.unk_18 = 1;
    d.dir.w = 5627.925f;
    d.flags |= 1;
    owner = v->owner;
    moby_list_coll_on();
    hit = coll_line_us(&a0->position, &pos, 0, owner, &d);
    if (hit) {
        m = coll_output_megabot_us.moby;
        if (m != 0 && m->oclass == 0x186D && m->state != 2 && m->state != 5) {
            m->state = 4;
        }
    }
    moby_list_coll_off();
    if (hit || coll_sphere_push(&a0->position, megabot_shot_hit_radius_us, 1, v->owner) ||
        timer_tick_us((s32 *)v->unk_1C)) {
        ball_damage_us(&a0->position, megabot_shot_damage_radius_us, 0, v->owner, &d);
        explosion_spawn_us(&a0->position, 0, 8, 5, 8, 8, 0, 0, 0.4f, 0.0f, 0.0f, 1.0f,
                          0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x8EF738, 0x63F700, 0x7FFF40, 0x20FF00, 0x8FFF00,
                          0x64FF30, 0x7FA0FF60, 0x2800FF00, 0x64FF30, 0);
        moby_remove_us(a0);
        return;
    }
    a0->position = pos;
    if (timer_tick_us((s32 *)v->unk_28)) {
        lo = megabot_shot_min_scale_us;
        if (lo < v->min_size) {
            f = v->min_size - megabot_shot_shrink_rate_us;
            v->min_size = f;
            if (f < lo) {
                v->min_size = lo;
            }
        }
    }
    draw_callback_add(func_L06_00357D58_00357930, a0);
}
/* localdecomp:end func_L06_00357930 */
