#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/hero_types.h"

/*
 * NTSC-U version of `hero_hold_layers_update` in src/levels/shared/hero/hero_find_rail.c: the
 * fades, transitions and spring constants use the 60 Hz values.
 */
/* localdecomp:start func_L01_004E61E8 */
__asm__(".extern D_L01_001DBD88_004E61E8, 8");
__asm__(".extern D_L01_001DBDE0, 8");
extern s32 D_L01_001DBD88_004E61E8[2];
extern s32 D_L01_001DBDE0[2];
extern u8 moby_class_slots_l01_us[];
extern u8 *moby_class_table_us[];
extern u8 D_L01_00254100[];
extern u8 D_L01_00257100[];
extern f32 approach_float_us(f32 *, f32, f32);
extern u8 *moby_anim_layer_new(void *, s32, s32, s32);
extern void moby_anim_layer_free(void *, s32 *);
extern void moby_anim_layer_update(u8 *, u8 *);
extern s32 moby_anim_resolve_sequence(u8 *, s32);
extern s32 hero_arms_rest(s32, f32 *);
extern u32 hero_sequence_passthrough(s32);
extern struct Hero hero_us;
extern HeroClavicleSprings hero_joint_springs_us;

/* Updates the two arm hold layers each frame: the right arm's for hold type 1 or 2 and the left's
   for 2. A layer follows the hero moby's sequence, keyframes and progress, blends between
   sequences, and lifts the clavicle springs for the sequences hero_arms_rest lists. Layers fade
   out and are freed when not wanted. */
void hero_hold_layers_update_us(void)
{
    s32 i, j, enabled, different, active;
    struct {
        s16 v;
    } transition;
    f32 amount;
    HeroHoldLayer *p;
    for (i = 0; i < 2; i++) {
        HeroHoldLayerState *g = &(*(HeroHoldLayerState *)&hero_us);
        HeroHoldLayer *t0 = (*(HeroHoldLayerState *)&hero_us).slots[i];
        if (t0 && t0->destroy) {
            if (approach_float_us(&t0->opacity, 0.0f, 0.1f) == 0.0f)
                moby_anim_layer_free(g->body_moby, (s32 *)&(*(HeroHoldLayerState *)&hero_us).slots[i]);
        } else {
            enabled = 0;
            if (g->hold_type && (i == 0 || g->hold_type == 2))
                enabled = 1;
            {
                HeroHoldLayerState *k = &(*(HeroHoldLayerState *)&hero_us);
                if (k->no_hold) {
                    enabled = 0;
                    if ((*(HeroHoldLayerState *)&hero_us).slots[i])
                        (*(HeroHoldLayerState *)&hero_us).slots[i]->destroy = 1;
                }
            }
            if (enabled) {
                HeroHoldLayerState *h = &(*(HeroHoldLayerState *)&hero_us);
                if (!(*(HeroHoldLayerState *)&hero_us).slots[i]) {
                    (*(HeroHoldLayerState *)&hero_us).slots[i] = (HeroHoldLayer *)moby_anim_layer_new(
                        h->body_moby, D_L01_001DBD88_004E61E8[i], D_L01_001DBDE0[i], 0x3C0);
                    (*(HeroHoldLayerState *)&hero_us).slots[i]->opacity = 0.0f;
                    (*(HeroHoldLayerState *)&hero_us).slots[i]->icon = moby_class_table_us[moby_class_slots_l01_us[i + 1]];
                }
            } else {
                HeroHoldLayerState *h = &(*(HeroHoldLayerState *)&hero_us);
                if (!(*(HeroHoldLayerState *)&hero_us).slots[i])
                    continue;
                if (approach_float_us(&(*(HeroHoldLayerState *)&hero_us).slots[i]->opacity, 0.0f, 0.15f) == 0.0f)
                    moby_anim_layer_free(h->body_moby, (s32 *)&(*(HeroHoldLayerState *)&hero_us).slots[i]);
            }
        }
        {
            HeroHoldLayerState *h = &(*(HeroHoldLayerState *)&hero_us);
            p = (*(HeroHoldLayerState *)&hero_us).slots[i];
            if (!p)
                continue;
            different = h->body_moby->modes[0] != h->body_moby->modes[1];
            if (h->fire_layers && !h->fire_layers_fade)
                approach_float_us(&p->opacity, 0.0f, 0.15f);
            else if (!p->destroy)
                approach_float_us(&p->opacity, 1.0f, 0.25f);
            transition.v = 0;
            if (different && (*(HeroHoldLayerState *)&hero_us).anim_changing &&
                hero_sequence_passthrough(p->modes[1]) != hero_sequence_passthrough((*(HeroHoldLayerState *)&hero_us).body_moby->modes[1]))
                transition.v = p->modes[0] != p->modes[1];
            p->transition = transition.v;
            active = hero_arms_rest(g->body_moby->modes[1], &amount);
            if (active || p->active) {
                if (amount != 0.0f) {
                    hero_joint_springs_us.f6d4 = 0.05f;
                    hero_joint_springs_us.f6d8 = 0.3f;
                    hero_joint_springs_us.unk_694 = amount;
                    hero_joint_springs_us.f5e4 = amount;
                    hero_joint_springs_us.unk_624 = 0.05f;
                    hero_joint_springs_us.unk_628 = 0.3f;
                }
                if (active && (!p->active || p->modes[1])) {
                    if (p->modes[0] == p->modes[1] || p->progress > 0.5f) {
                        p->modes[0] = p->modes[1];
                        p->ids[0] = p->ids[1];
                    }
                    {
                        u8 v = 1;
                        p->active = v;
                        p->speed = 0.06666667f;
                        p->progress = 0.0f;
                        v = 0;
                        p->modes[1] = v;
                        p->ids[1] = 0;
                        p->scale = 1.0f;
                        p->fading = 0;
                    }
                }
                if (!active) {
                    if (!p->fading) {
                        p->modes[1] = moby_anim_resolve_sequence((u8 *)g->body_moby, g->body_moby->modes[1]);
                        p->fading = 1;
                        p->ids[1] = 0;
                        p->progress = 0;
                        p->scale = 0;
                    } else {
                        p->progress += 0.1f;
                        if (p->progress > 1.0f)
                            p->progress = 1.0f;
                        if (p->progress == 1.0f)
                            p->active = 0;
                    }
                } else
                    p->scale = 1.0f;
                {
                    s32 k;
                    for (k = 0; k < 2; k++) {
                        if (p->modes[k] < 23) {
                            p->flags[k] = 1;
                            p->buffers[k] = D_L01_00257100 + (i * 2 + k) * 0x400;
                        } else {
                            p->flags[k] = 0;
                            p->buffers[k] = D_L01_00254100 + (i * 2 + k) * 0x600;
                        }
                    }
                }
                moby_anim_layer_update((u8 *)g->body_moby, (u8 *)p);
            } else {
                if (!p->transition)
                    for (j = 0; j < 2; j++) {
                        if (different && j != 1)
                            continue;
                        p->modes[j] = moby_anim_resolve_sequence((u8 *)(*(HeroHoldLayerState *)&hero_us).body_moby, (*(HeroHoldLayerState *)&hero_us).body_moby->modes[j]);
                    }
                if (p->transition) {
                    p->progress += 0.15f;
                    if (p->progress >= 1.0f) {
                        p->modes[0] = p->modes[1];
                        p->ids[0] = p->ids[1];
                        p->transition = 0;
                    }
                } else {
                    if (!different) {
                        p->ids[0] = g->body_moby->ids[0];
                        p->ids[1] = g->body_moby->ids[1];
                        p->progress = g->body_moby->progress;
                    } else {
                        p->ids[1] = g->body_moby->ids[1];
                        p->progress = g->body_moby->progress;
                    }
                }
                {
                    s32 l;
                    for (l = 0; l < 2; l++) {
                        if (p->modes[l] < 23) {
                            p->flags[l] = 1;
                            p->buffers[l] = D_L01_00257100 + (i * 2 + l) * 0x400;
                        } else {
                            p->flags[l] = 0;
                            p->buffers[l] = D_L01_00254100 + (i * 2 + l) * 0x600;
                        }
                    }
                }
                moby_anim_layer_update((u8 *)g->body_moby, (u8 *)p);
            }
        }
    }
}
/* localdecomp:end func_L01_004E61E8 */
