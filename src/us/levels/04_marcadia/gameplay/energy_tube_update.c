#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "pvars/marcadia.h"
#include "structs/hero.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `energy_tube_update` in src/levels/04_marcadia/gameplay/energy_tube_draw.c.
 * Constants changed from PAL to NTSC-U: 0.02 -> 0.0166667; 0.01 -> 0.00833333.
 */
#include "vu0.h"
#include "structs/aquatos_records.h"

/* localdecomp:start func_L04_00355400 */
extern struct Hero hero_us;
__asm__(".extern D_001D545C, 16");
extern s32 level_current_us;

extern u8 *coll_hit_moby_marcadia_us[];
extern u8 D_L04_001D66B0_00355400[8];
__asm__(".extern D_L04_001D66B0_00355400, 16");
__asm__(".extern D_L04_001DD350, 4");
__asm__(".extern D_L04_001DD354, 4");
__asm__(".extern D_L04_001DD358, 4");
extern f32 D_L04_001DD350;
extern f32 D_L04_001DD354;
extern f32 D_L04_001DD358;
extern s32 level_chunk_is_current_at(void *);
extern f32 rand_angle_us(void);
extern void moby_set_state(void *, s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void hero_death_done_us(void);
extern f32 vec_distance_xy_us(void *, void *);
extern void moby_remove_us(void *);
extern void vec4_scale_us(f32 *, void *, f32);
extern f32 angle_add_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern void draw_callback2_add(void *, void *);
extern void energy_tube_draw(void *);
extern f32 approach_float_us(struct EnergyTubeVars *, f32, f32);

/* Per-frame update of a moby with three states: sets up its fields in state 0, damages the hero in
 * state 1 when the hero is in the matching mode, removes itself when the hero is within 8 units,
 * and otherwise animates its angle and scroll values. */
void energy_tube_update_us(struct Moby *a0) {
    struct EnergyTubeVars *q = a0->pvar;
    vu0_v4 a;
    vu0_v4 b;
    u8 c[0x30];
    vu0_v4 e;
    struct Hero *h;
    struct Hero *h2;
    s32 i;
    f32 k;
    f32 *p;

    if (level_chunk_is_current_at(&a0->position) == 0)
        return;
    switch (a0->state) {
    case 0:
        q->unk_00 = 1.0f;
        q->angle = rand_angle_us();
        q->unk_08 = 0.5f;
        q->unk_04 = 0.0f;
        q->unk_00 = 1.0f;
        for (i = 0; i < 4; i++)
            ((f32 *)q)[4 + i] = 1.0f;
        a0->update_dist = 0xFF;
        moby_set_state(a0, 1, -1);
        a0->in_view = 0;
        a0->mode_flags |= 1;
        break;
    case 1:
        if (level_current_us == 0x10) {
            *(vu0_q *)&a = *(vu0_q *)&hero_us.pos;
            h = &hero_us;
            vec_set_length_us(&b, &h->body_moby->matrix[2], 0.75f);
            vec_add_ab(&a, &a, &b);
            if (coll_sphere_push(&a, 0, h->body_moby, 0.5f) != 0 && coll_hit_moby_marcadia_us[0] != 0 && coll_hit_moby_marcadia_us[0] == a0) {
                damage_info_fill(c, a0, 1, 100.0f, D_L04_001D66B0_00355400);
                ((struct FireballDamage *)c)->oclass = a0->oclass;
                hero_death_done_us();
            }
            h2 = &hero_us;
            if (h2->ground_moby != 0 && h2->ground_moby == a0 && h2->ground_frames != 0) {
                e.x = 0.0f;
                e.y = 1.0f;
                e.z = 0.0f;
                e.w = 1.0f;
                vec_set_length_us(&e, &e, 10.0f);
                damage_info_fill(c, a0, 1, 10.0f, &e);
                ((struct FireballDamage *)c)->oclass = a0->oclass;
                hero_death_done_us();
            }
        }
        break;
    case 2:
        break;
    }
    if (vec_distance_xy_us(&a0->position, &hero_us.pos) < 8.0f) {
        moby_remove_us(a0);
        return;
    }
    if (q->unk_00 == 0.0f)
        return;
    vec4_scale_us(&a.x, a0, 0.0009765625f);
    q->angle = angle_add_us(q->angle, D_L04_001DD350 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
    q->unk_0C = q->unk_0C + (D_L04_001DD354 + rand_range_signed_us(0.25f, 0.5f)) * NTSC_FRAME_TIME;
    if (1.0f < q->unk_0C)
        q->unk_0C = q->unk_0C - 1.0f;
    k = D_L04_001DD358 * NTSC_FRAME_TIME;
    p = &q->unk_04;
    for (i = 0; i < 2; i++) {
        *p = *p + k;
        if (1.0f < *p)
            *p = *p - 1.0f;
        p++;
    }
    draw_callback2_add(energy_tube_draw, a0);
    approach_float_us(q, 1.0f, 0.00833333377f);
}
/* localdecomp:end func_L04_00355400 */
