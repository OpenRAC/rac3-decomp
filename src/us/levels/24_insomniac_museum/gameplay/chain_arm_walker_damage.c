#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `chain_arm_walker_damage` in
 * src/levels/24_insomniac_museum/gameplay/museum_flame_exhibit_update.c. Constants changed from
 * PAL to NTSC-U: 17 -> 20.
 */
/* localdecomp:start func_L24_0034AAE0 */
extern s32 chain_arm_walker_init_us(void *);
extern void moby_colour_pulse_update_us(void *, void *);
extern s32 damage_queue_get(void *, s32, s32);
extern s32 timer_tick_short_us(void *);
extern f32 moby_hit_damage_us(void *, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void enemy_select_aim_target(struct Moby *, s32, s32, s32, f32, f32);

/* Per-frame update of a damageable moby: returns 1 if its init helper says so, otherwise takes hit
 * damage from its health at vars+0x30, and when that reaches 0 plays animation 3 and sets state
 * 0xE. */
s32 chain_arm_walker_damage_us(struct Moby *obj) {
    struct ChainVars *s = obj->pvar;
    s32 r;
    s32 v;
    f32 f;

    if (obj->state == 0) {
        if (chain_arm_walker_init_us(obj) != 0) {
            return 1;
        }
    }
    moby_colour_pulse_update_us(obj, &s->reaction);
    r = damage_queue_get(obj, 0x10000, 0);
    v = timer_tick_short_us(s->unk_36);
    f = moby_hit_damage_us(obj, v != 0 ? r : 0);
    obj->hit = 0xFF;
    s->unk_30 = s->unk_30 - f;
    if (s->unk_30 <= 0.0f) {
        if (obj->cur_seq != 3) {
            moby_anim_blend_us(obj, 3, 0, 0x14);
        }
        moby_set_state(obj, 0xE, 3);
    }
    enemy_select_aim_target(obj, s->range, 0, 0, 30.0f, 10.0f);
    return 0;
}
/* localdecomp:end func_L24_0034AAE0 */
