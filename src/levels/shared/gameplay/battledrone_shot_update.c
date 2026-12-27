#include "common.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/aquatos_records.h"

typedef int U64 __attribute__((mode(DI)));

/* localdecomp:start func_L09_00350718 */
#include "vu0.h"

extern void moby_set_state(void *, s32, s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_remove(void *);
extern void draw_callback_add(void *, void *);
extern void enemy_streak_shot_draw_callback(u8 *);
extern u8 *coll_hit_moby __attribute__((section(".data")));

/* Update of an enemy shot: flies along its velocity and damages what it hits other than its
   owner, then explodes; it also explodes after 240 frames. While flying it registers its draw
   callback. */
void battledrone_shot_update(struct Moby *moby) {
    struct BattledroneShotVars *pvars = moby->pvar;
    s32 hit;
    struct Moby *hit_moby;
    u8 *contact;
    vu0_v4 next_position;
    u8 damage_info[0x30] __attribute__((aligned(16)));
    vu0_v4 unused;

    pvars->counter += 1;
    if (pvars->counter > 0xF0) {
        moby_set_state(moby, 1, -1);
    }
    switch (moby->state) {
    case 0:
        vec_add_ba(&next_position, &moby->position, pvars);
        damage_info_fill(damage_info, moby, 0x10001, pvars->damage, pvars);
        ((struct FireballDamage *)damage_info)->oclass = moby->oclass;
        moby_list_coll_on();
        hit = coll_line(&moby->position, &next_position, 0, moby, damage_info);
        if (hit != 0) {
            hit_moby = coll_hit_moby;
            if (hit_moby != 0 && hit_moby->oclass == 0x186D && hit_moby->state != 2 && hit_moby->state != 5) {
                hit_moby->state = 4;
            }
        }
        moby_list_coll_off();
        if (hit != 0) {
            contact = coll_hit_moby;
            if (contact == 0 || contact != pvars->unk_10) {
                moby_set_state(moby, 1, -1);
                return;
            }
        }
        moby->position = next_position;
        vec_scale(&unused, pvars, -0.5f);
        break;
    case 1:
        explosion_spawn(&moby->position, 0, 5, 5, 5, 5, 15, 0, 0.25f, 0.0f, 0.0f, 2.0f,
                          0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                          0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        moby_remove(moby);
        return;
    }
    draw_callback_add(enemy_streak_shot_draw_callback, moby);
}
/* localdecomp:end func_L09_00350718 */
