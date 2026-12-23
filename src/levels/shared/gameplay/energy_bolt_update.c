#include "common.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L04_00355058 */
typedef struct {
    vu0_v4 vel;
    s32 x10;
    s32 x14;
    s32 x18;
    s32 x1C;
    s32 x20;
    s32 x24;
    s32 x28;
    s32 x2C;
    u32 x30;
    s32 x34;
    f32 x38;
    f32 x3C;
} EnergyBoltVars;

extern u8 *coll_hit_moby[];
extern u8 *coll_hit_result[];
extern void energy_bolt_draw(u8 *);
extern void energy_bolt_burst(f32, void *, u32, u32, u32, u32, u32);
extern void ball_damage_pushed(s32, f32, s32, s32, f32, f32, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern s32 ball_damage(s32, s32, f32, s32, s32);
extern void vec_scale(void *, void *, f32);
extern void moby_remove(void *);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void draw_callback_add(void *, void *);

/* Update of an energy bolt: moves it, damages what its path hits, and after 100 frames blows up
   whatever is around it. State 1 spawns the impact burst and removes the moby; while flying it
   queues the trail draw. */
void energy_bolt_update(u8 *moby) {
    EnergyBoltVars *pvars;
    u8 *skip_moby;
    u8 *other;
    u8 *coll_result;
    vu0_v4 next_pos;
    u8 damage[0x30];
    vu0_v4 push;
    u8 hit_damage[0x30];
    s32 blocked;

    pvars = *(EnergyBoltVars **)(moby + 0x68);
    skip_moby = moby;
    if (pvars->x30 != 0xFFFFFFFF) {
        skip_moby = (u8 *)pvars->x10;
    }
    pvars->x24++;
    if (pvars->x24 >= 0x65) {
        ball_damage_pushed((s32)moby, 0.6f, (s32)(moby + 0x10), pvars->x2C, *(f32 *)&pvars->x14, 0.0f, 0, 1, 0);
        moby_set_state(moby, 1, -1);
    }
    switch (moby[0x20]) {
    case 0:
        pvars->x38 = pvars->x38 + pvars->x3C;
        vec_add_ba(&next_pos, moby + 0x10, pvars);
        damage_info_fill(damage, moby, pvars->x2C, *(f32 *)&pvars->x14, pvars);
        *(u16 *)(damage + 0x1A) = *(u16 *)(moby + 0xAA);
        *(s32 *)(damage + 0x10) = pvars->x10;
        *(s32 *)(damage + 0x28) = pvars->x30;
        damage[0x19] = 1;
        damage[0x18] = 0;
        moby_list_coll_on();
        blocked = coll_line(moby + 0x10, &next_pos, 0, skip_moby, damage);
        if (blocked != 0) {
            other = coll_hit_moby[0];
            if (other != 0 && *(s16 *)(other + 0xAA) == 0x186D && other[0x20] != 2 && other[0x20] != 5) {
                other[0x20] = 4;
            }
        }
        moby_list_coll_off();
        if (blocked != 0) {
            coll_result = (u8 *)coll_hit_result;
            if (*(s32 *)(coll_result + 0x18) != 0) {
                if (*(s32 *)(coll_result + 0x18) != pvars->x10) {
                    push = *(vu0_v4 *)pvars;
                    vec_scale(&push, &push, 2.0f);
                    push.w = 5627.925f;
                    damage_info_fill(hit_damage, moby, pvars->x2C, *(f32 *)&pvars->x14, &push);
                    hit_damage[0x19] = 1;
                    *(u16 *)(hit_damage + 0x1A) = *(u16 *)(moby + 0xAA);
                    *(s32 *)(hit_damage + 0x14) = 0x10000;
                    hit_damage[0x18] = 0;
                    *(s32 *)(hit_damage + 0x10) = pvars->x10;
                    *(s32 *)(hit_damage + 0x28) = pvars->x30;
                    ball_damage((s32)(coll_result + 0x20), 0, 0.3f, (s32)moby, (s32)hit_damage);
                    moby_set_state(moby, 1, -1);
                    return;
                }
            } else {
                push = *(vu0_v4 *)pvars;
                vec_scale(&push, &push, 3.0f);
                push.w = 5627.925f;
                damage_info_fill(hit_damage, moby, pvars->x2C, *(f32 *)&pvars->x14, &push);
                hit_damage[0x19] = 1;
                *(u16 *)(hit_damage + 0x1A) = *(u16 *)(moby + 0xAA);
                hit_damage[0x18] = 0;
                *(s32 *)(hit_damage + 0x10) = pvars->x10;
                *(s32 *)(hit_damage + 0x28) = pvars->x30;
                ball_damage((s32)(coll_result + 0x20), 0, 0.6f, (s32)skip_moby, (s32)hit_damage);
                moby_set_state(moby, 1, -1);
                return;
            }
        }
        *(vu0_v4 *)(moby + 0x10) = next_pos;
        vec_scale(&push, pvars, -0.5f);
        qzero(hit_damage);
        break;
    case 1:
        energy_bolt_burst(5.85f, moby + 0x10, 0x803B0612, 0x80DA5615, 0x64FFFFFF, 0x507030FF, 0x320000FF);
        moby_remove(moby);
        return;
    }
    vec_rotate_axis(moby + 0xE0, moby + 0xE0, moby + 0xD0, 0.0f);
    vec_rotate_axis(moby + 0xC0, moby + 0xC0, moby + 0xD0, 0.0f);
    draw_callback_add(energy_bolt_draw, moby);
}
/* localdecomp:end func_L04_00355058 */
