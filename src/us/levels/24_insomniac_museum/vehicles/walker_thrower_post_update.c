#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "structs/insomniac_museum_records.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `walker_thrower_post_update`. Constants changed from PAL to NTSC-U: 26 -> 31.
 */
/* localdecomp:start func_L24_003542C0 */
extern s32 text_fit_scale_forward_us(void *);
extern s32 timer_tick_short_us(void *);
extern void damage_queue_add_unpushed(u8 *, struct WalkerThrowerRecord *, s32, u8 *, f32);
extern void joint_layer_target_scale_by_flag_us(struct WalkerThrowerRecord *, void *, s32, s32, f32);
extern void moby_ground_probe(void *);
extern f32 vec_distance_squared(void *, void *);
extern u8 D_L24_001E2200_003542C0[];

/* Per-frame update for a moby: ticks its counters and age, hits an attached object of class 0x1F4
 * when its timer passes 30, calls `joint_layer_target_scale_by_flag_us`, and removes itself when within 24 units of the
 * hero global. */
void walker_thrower_post_update_us(struct WalkerThrowerRecord *obj) {
    struct WalkerThrowerPostRecord *s = obj->pvar;
    struct Moby *p;

    text_fit_scale_forward_us(s->unk_2D0);
    timer_tick_short_us(s->unk_2D4);
    if (obj->state_time <= 0xFFFE) {
        obj->state_time = obj->state_time + 1;
    }
    if (s->walker.blocked_frames >= 0x1F) {
        p = s->walker.contact_moby;
        if (p != 0) {
            if (p->oclass == 0x1F4) {
                damage_queue_add_unpushed(p, obj, 0x10000, &p->position, 10.0f);
            }
        }
    }
    joint_layer_target_scale_by_flag_us(obj, s->unk_240, 2, 1, 2.5f);
    if (obj->in_view != 0) {
        if (vec_distance_squared(D_L24_001E2200_003542C0, &obj->position) < 576.0f) {
            moby_ground_probe(obj);
            obj->shadow_range = 0x16;
        }
    }
}
/* localdecomp:end func_L24_003542C0 */
