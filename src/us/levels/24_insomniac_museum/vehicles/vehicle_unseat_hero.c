#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"

/*
 * NTSC-U version of `vehicle_unseat_hero` in
 * src/levels/24_insomniac_museum/vehicles/vehicle_seat_hero.c. Constants changed from PAL to
 * NTSC-U: 0.2 -> 0.166667.
 */
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
typedef struct {
    u8 unk_00[0x80];
    vu0_q unk_80;
    vu0_q unk_90;
    u8 unk_A0[0x30];
    vu0_q unk_D0;
    u8 unk_E0[0x108 - 0xE0];
    f32 unk_108;
    u8 unk_10C[0x19E0 - 0x10C];
    s32 unk_19E0;
    s16 unk_19E4;
    u8 unk_19E6[0x25C0 - 0x19E6];
    u8 *unk_25C0;
    u8 unk_25C4[0x25E5 - 0x25C4];
    u8 unk_25E5;
} VehicleRiderHero;
extern struct Hero hero_us;

/* localdecomp:start func_L24_0034E1A0 */
#include "vu0.h"
extern struct HeroPosition hero_position_us;
extern vu0_q D_L24_001E21A0_0034E1A0;
extern vu0_q D_L24_001E8F60_0034E1A0;
extern s32 hud_draw_callback_set(s32, s32, s32);
extern s32 hero_change_state_us(s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, void *);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);

/* Resets the hero for a spawn at the moby: clears hero fields, builds a point 2.5 units along a
 * fixed direction from the moby, pushes it out of collision and stores it as the hero position. */
void vehicle_unseat_hero_us(struct Moby *obj) {
    VehicleRiderHero *g;
    f32 v[4];
    vu0_q a, c, r;

    hud_draw_callback_set(0, 0, 1);
    g = &hero_us;
    g->unk_25E5 = 0;
    hero_change_state_us(0, 1);
    *(vu0_q *)v = D_L24_001E21A0_0034E1A0;
    g->unk_19E4 = -1;
    g->unk_108 = 0.166666672f;
    g->unk_19E0 = 0;
    v[2] = 0.0f;
    vec_set_length_us(v, v, 2.5f);
    __asm__("lqc2 %0, %1" : "=j"(a) : "m"(obj->position));
    obj->collision = 0;
    v[2] = 0.7f;
    __asm__("lqc2 %0, %1" : "=j"(c) : "m"(*(vu0_v4 *)v));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(a), "j"(c));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)v) : "j"(r));
    if (coll_line_us(&g->unk_80, v, 2, g->unk_25C0, 0) != 0) {
        *(vu0_q *)v = D_L24_001E8F60_0034E1A0;
        if (coll_sphere_push(v, 2, g->unk_25C0, 0.4f) != 0) {
            *(vu0_q *)v = D_L24_001E8F60_0034E1A0;
        }
    }
    hero_position_us.pos = *(vu0_q *)v;
    obj->collision = obj->pclass->collision;
    hero_position_us.moby->ray_coll = 0;
}
/* localdecomp:end func_L24_0034E1A0 */
