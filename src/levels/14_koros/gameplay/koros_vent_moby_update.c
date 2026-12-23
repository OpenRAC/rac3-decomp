#include "common.h"
#include "names/levels/data_14.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_14.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L14_0035DBA8 */
#include "vu0.h"
typedef struct {
    f32 v[5];
} S_35DBA8_f;
typedef struct {
    u8 b[4];
} S_35DBA8_b;
typedef struct {
    u8 pad[0x44];
    s32 vent_frames;
    s32 vent_side;
} KorosVentChoiceVars;
extern S_35DBA8_f koros_vent_quadrant_angle_bounds;
extern S_35DBA8_b koros_vent_bangle_order_quadrant0[];
extern S_35DBA8_b koros_vent_bangle_order_quadrant1[];
extern S_35DBA8_b koros_vent_bangle_order_quadrant2[];
extern S_35DBA8_b koros_vent_bangle_order_quadrant3[];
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
    u8 *moby = moby_ptr;
    S_35DBA8_f quadrant_bounds = koros_vent_quadrant_angle_bounds;
    S_35DBA8_b order0 = koros_vent_bangle_order_quadrant0[0];
    S_35DBA8_b order1 = koros_vent_bangle_order_quadrant1[0];
    S_35DBA8_b order2 = koros_vent_bangle_order_quadrant2[0];
    S_35DBA8_b order3 = koros_vent_bangle_order_quadrant3[0];
    u8 *orders[4] = { order0.b, order1.b, order2.b, order3.b };
    vu0_v4 to_hit;
    u8 *pvars;
    u8 *order;
    f32 angle;
    s32 i;
    s32 j;
    s32 quarters_lost;
    s32 bangle;
    u16 bangles_left;
    pvars = *(u8 **)(moby + 0x68);
    vec_sub_ba(&to_hit, hit_point, moby + 0x10);
    to_hit.z = 0.0f;
    vec_set_length(&to_hit, &to_hit, 1.0f);
    angle = fabs_asm(fast_asin(vec3_dot(&to_hit, moby + 0xD0)) - 1.5707964f);
    if (0.0f < vec3_dot(&to_hit, moby + 0xC0)) {
        angle = 6.2831855f - angle;
    }
    quarters_lost = 4 - (s32)(*(f32 *)pvars / (f32)*(s16 *)(pvars + 4) * 4.0f);
    angle += 0.7853982f;
    order = order1.b;
    i = 0;
    do {
        bangles_left = *(u16 *)(moby + 0x7C);
loop:
        if (i < 4) {
            j = i++;
            if (!(quadrant_bounds.v[j] < angle)) goto loop;
            if (!(angle <= quadrant_bounds.v[i])) goto loop;
            order = orders[j];
        }
    } while (0);
    for (j = 0; j < 4; j++) {
        bangle = order[j];
        if ((bangles_left >> bangle) & 1) {
            if (quarters_lost + *(s16 *)(pvars + 0x36) >= 5) {
                bangle_break_off(moby, bangle);
                moby_set_state(moby, 2, -1);
                ((KorosVentChoiceVars *)pvars)->vent_side = bangle;
                ((KorosVentChoiceVars *)pvars)->vent_frames = (koros_vent_duration_frames * 5 + 2) / 6;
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
void koros_vent_moby_damage(void *moby, void *hit) {
    f32 *health;
    f32 health_left;

    health = *(f32 **)((u8 *)moby + 0x68);
    health_left = *health - (*(f32 *)((u8 *)hit + 0x2C));
    *health = health_left;
    if ((health_left > 0.0f) && ((*(u16 *)((u8 *)moby + 0x7C)) != 0)) {
        koros_vent_break_side_bangle(moby, hit);
        return;
    }
    *(u16 *)((u8 *)moby + 0x7C) = 0U;
    moby_set_state(moby, 3, -1);
}
/* localdecomp:end func_L14_0035DE68 */

/* localdecomp:start func_L14_0035DED8 */
void koros_vent_jet_emit(u8 *a0, s32 a1);
void koros_vent_moby_damage(void *a0, void *a1);
void moby_class_bangles(u8 *a0, u16 *a1, s32 *a2);
void moby_set_state(void *a0, s32 a1, s32 a2);
extern s32 damage_queue_get(void *, s32, s32);
extern s32 timer_tick(void *);
/* Update of a moby that loses bangles as it is damaged: state 0 reads the bangles and health,
   state 1 waits for hits, state 2 vents from the broken side until a timer ends. */
void koros_vent_moby_update(u8 *moby) {
    u16 bangle_mask;
    s32 bangle_count;
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 hit;
    switch (moby[0x20]) {
    case 0:
        moby_class_bangles(moby, &bangle_mask, &bangle_count);
        *(u16 *)(moby + 0x7C) = bangle_mask;
        *(f32 *)pvars = *(s32 *)(pvars + 0x40);
        *(u16 *)(pvars + 4) = *(u16 *)(pvars + 0x40);
        *(u16 *)(pvars + 0x36) = bangle_count;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        hit = damage_queue_get(moby, 1, 1);
        if (hit != 0) {
            koros_vent_moby_damage(moby, (void *)hit);
        }
        break;
    case 2:
        koros_vent_jet_emit(moby, *(s32 *)(pvars + 0x48));
        if (timer_tick(pvars + 0x44) != 0) {
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    moby[0xA8] = 0xFF;
}
/* localdecomp:end func_L14_0035DED8 */

/* localdecomp:start func_L14_0035DFE0 */
extern u8 zero_vector;
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void glint_pieces_spawn(void *, void *, s32, s32, u8 *, u32, s32, s32, f32, f32, f32, f32);
extern void func_L01_00451E78(void *, s32, f32);
extern void moby_remove(void *);
/* Update of a breakable object: once hit it plays its class sound, throws debris and glinting
   pieces, drops bolts and removes itself. */
void koros_breakable_update(u8 *moby) {
    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_play_sound(0, 0, moby);
        func_L01_00451FE0(moby, 0xF, &zero_vector, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
        glint_pieces_spawn(moby, moby + 0x10, 5, 0, &zero_vector, 0x463C5028, 0, 0xD0, 4.0f, 8.0f, 1.5f, 2.5f);
        func_L01_00451E78(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L14_0035DFE0 */
