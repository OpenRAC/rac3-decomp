#include "common.h"
#include "names/levels/data_14.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_14.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L14_0035DBA8 */
#include "vu0.h"
extern struct KorosVentQuadrantAngleBounds koros_vent_quadrant_angle_bounds;
extern KorosVentMobyUpdateView koros_vent_bangle_order_quadrant0[];
extern KorosVentMobyUpdateView koros_vent_bangle_order_quadrant1[];
extern KorosVentMobyUpdateView koros_vent_bangle_order_quadrant2[];
extern KorosVentMobyUpdateView koros_vent_bangle_order_quadrant3[];
__asm__(".extern D_L14_001DD6E4, 4");
extern s32 koros_vent_duration_frames;
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern f32 fast_asin(f32);
extern void bangle_break_off(void *, s32);
extern void moby_set_state(void *, s32, s32);
/* Picks the side of the moby that was hit. If enough health is gone, breaks off the first bangle
   still attached in that quadrant's order, starts venting from it and enters state 2. */
void koros_vent_break_side_bangle(void *moby_ptr, void *hit_point) {
    struct Moby *moby = moby_ptr;
    struct KorosVentQuadrantAngleBounds quadrant_bounds = koros_vent_quadrant_angle_bounds;
    KorosVentMobyUpdateView order0 = koros_vent_bangle_order_quadrant0[0];
    KorosVentMobyUpdateView order1 = koros_vent_bangle_order_quadrant1[0];
    KorosVentMobyUpdateView order2 = koros_vent_bangle_order_quadrant2[0];
    KorosVentMobyUpdateView order3 = koros_vent_bangle_order_quadrant3[0];
    u8 *orders[4] = { order0.b, order1.b, order2.b, order3.b };
    vu0_v4 to_hit;
    struct KorosVentVars *pvars;
    u8 *order;
    f32 angle;
    s32 i;
    s32 j;
    s32 quarters_lost;
    s32 bangle;
    u16 bangles_left;
    pvars = moby->pvar;
    vec_sub_ba(&to_hit, hit_point, &moby->position);
    to_hit.z = 0.0f;
    vec_set_length(&to_hit, &to_hit, 1.0f);
    angle = fabs_asm(fast_asin(vec3_dot(&to_hit, &moby->matrix[1])) - 1.5707964f);
    if (0.0f < vec3_dot(&to_hit, moby->matrix)) {
        angle = 6.2831855f - angle;
    }
    quarters_lost = 4 - (s32)(pvars->health_left / (f32)(s16)pvars->health_left3 * 4.0f);
    angle += 0.7853982f;
    order = order1.b;
    i = 0;
    do {
        bangles_left = moby->bangles;
loop:
        if (i < 4) {
            j = i++;
            if (!(quadrant_bounds.unk_00[j] < angle)) goto loop;
            if (!(angle <= quadrant_bounds.unk_00[i])) goto loop;
            order = orders[j];
        }
    } while (0);
    for (j = 0; j < 4; j++) {
        bangle = order[j];
        if ((bangles_left >> bangle) & 1) {
            if (quarters_lost + (s16)pvars->bangle_count >= 5) {
                bangle_break_off(moby, bangle);
                moby_set_state(moby, 2, -1);
                pvars->vent_side = bangle;
                pvars->vent_frames = (koros_vent_duration_frames * 5 + 2) / 6;
                return;
            }
        }
    }
}
/* localdecomp:end func_L14_0035DBA8 */

/* localdecomp:start func_L14_0035DE68 */
void koros_vent_break_side_bangle(void *, void *);
void moby_set_state(void *, s32, s32);

/* Takes the hit's damage off the health in the first pvar word. While health and bangles remain
   it reacts on the side that was hit; otherwise it clears the bangles and enters state 3. */
void koros_vent_moby_damage(struct Moby *moby, struct Moby *hit) {
    struct KorosVentVars *health;
    f32 health_left;

    health = moby->pvar;
    health_left = health->health_left - (hit->scale);
    health->health_left = health_left;
    if ((health_left > 0.0f) && ((moby->bangles) != 0)) {
        koros_vent_break_side_bangle(moby, hit);
        return;
    }
    moby->bangles = 0U;
    moby_set_state(moby, 3, -1);
}
/* localdecomp:end func_L14_0035DE68 */

/* localdecomp:start func_L14_0035DED8 */
void koros_vent_jet_emit(struct Moby *a0, s32 a1);
void koros_vent_moby_damage(struct Moby *a0, struct Moby *a1);
void moby_class_bangles(struct Moby *a0, u16 *a1, s32 *a2);
void moby_set_state(void *a0, s32 a1, s32 a2);
extern s32 damage_queue_get(void *, s32, s32);
extern s32 timer_tick(void *);
/* Update of a moby that loses bangles as it is damaged: state 0 reads the bangles and health,
   state 1 waits for hits, state 2 vents from the broken side until a timer ends. */
void koros_vent_moby_update(struct Moby *moby) {
    u16 bangle_mask;
    s32 bangle_count;
    struct KorosVentVars *pvars = moby->pvar;
    s32 hit;
    switch (moby->state) {
    case 0:
        moby_class_bangles(moby, &bangle_mask, &bangle_count);
        moby->bangles = bangle_mask;
        pvars->health_left = pvars->health_left2;
        pvars->health_left3 = pvars->health_left2;
        pvars->bangle_count = bangle_count;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        hit = damage_queue_get(moby, 1, 1);
        if (hit != 0) {
            koros_vent_moby_damage(moby, (void *)hit);
        }
        break;
    case 2:
        koros_vent_jet_emit(moby, pvars->vent_side);
        if (timer_tick(&pvars->vent_frames) != 0) {
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    moby->hit = 0xFF;
}
/* localdecomp:end func_L14_0035DED8 */

/* localdecomp:start func_L14_0035DFE0 */
extern u8 zero_vector;
extern void moby_play_sound(s32, s32, void *);
extern void crate_debris_spawn(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void glint_pieces_spawn(void *, void *, s32, s32, u8 *, u32, s32, s32, f32, f32, f32, f32);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove(void *);
/* Update of a breakable object: once hit it plays its class sound, throws debris and glinting
   pieces, drops bolts and removes itself. */
void koros_breakable_update(struct Moby *moby) {
    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_play_sound(0, 0, moby);
        crate_debris_spawn(moby, 0xF, &zero_vector, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
        glint_pieces_spawn(moby, &moby->position, 5, 0, &zero_vector, 0x463C5028, 0, 0xD0, 4.0f, 8.0f, 1.5f, 2.5f);
        bolts_drop_level(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L14_0035DFE0 */
