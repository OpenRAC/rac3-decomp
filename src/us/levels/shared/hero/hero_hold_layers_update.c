#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_004E9FB0 (src/levels/shared/L01_004E8EE0.c).
 * The fades, transitions and spring constants use the 60 Hz values. */
/* localdecomp:start func_L01_004E61E8 */
__asm__(".extern D_L01_001DBD88_004E61E8, 8");
__asm__(".extern D_L01_001DBDE0, 8");
extern s32 D_L01_001DBD88_004E61E8[2];
extern s32 D_L01_001DBDE0[2];
extern u8 moby_class_slots_l01_us[];
extern u8 *moby_class_table_us[];
extern u8 D_L01_00254100[];
extern u8 D_L01_00257100[];
extern f32 fe_func_003C4138(f32 *, f32, f32);
extern u8 *moby_anim_layer_new(void *, s32, s32, s32);
extern void moby_anim_layer_free(void *, s32 *);
extern void moby_anim_layer_update(u8 *, u8 *);
extern s32 moby_anim_resolve_sequence(u8 *, s32);
extern s32 hero_arms_rest(s32, f32 *);
extern u32 hero_sequence_passthrough(s32);
typedef struct {
    u8 pad0[6];
    u8 flags[2];
    f32 opacity;
    u8 padC[12];
    u8 *icon;
    u8 pad1C[4];
    u8 ids[2];
    u8 modes[2];
    f32 progress, scale, speed;
    s16 transition;
    u8 active, fading;
    s32 destroy;
    u8 *buffers[2];
} HeroHoldLayer;
typedef struct {
    u8 pad0[0x40];
    u8 ids[2], modes[2];
    f32 progress;
} HeroLayerSourceMoby;
typedef struct {
    u8 pad0[0xC0C];
    s32 fC0C;
    u8 padC10[0xE70 - 0xC10];
    HeroHoldLayer *slots[2];
    s32 fE78;
    u8 padE7C[8];
    s32 fE84;
    u8 padE88[0x25C0 - 0xE88];
    HeroLayerSourceMoby *f25C0;
    u8 pad25C4[0x25EC - 0x25C4];
    u8 f25EC;
    u8 pad25ED[3];
    u8 f25F0;
} HeroHoldLayerState;
extern HeroHoldLayerState hero_us;
typedef struct {
    u8 pad0[0x5E4];
    f32 f5e4;
    u8 pad5e8[0x624 - 0x5E8];
    f32 f624, f628;
    u8 pad62c[0x694 - 0x62C];
    f32 f694;
    u8 pad698[0x6D4 - 0x698];
    f32 f6d4, f6d8;
} HeroClavicleSprings;
extern HeroClavicleSprings hero_joint_springs_us;

void hero_hold_layers_update_us(void)
{
    s32 i, j, enabled, different, active;
    struct {
        s16 v;
    } transition;
    f32 amount;
    HeroHoldLayer *p;
    for (i = 0; i < 2; i++) {
        HeroHoldLayerState *g = &hero_us;
        HeroHoldLayer *t0 = hero_us.slots[i];
        if (t0 && t0->destroy) {
            if (fe_func_003C4138(&t0->opacity, 0.0f, 0.1f) == 0.0f)
                moby_anim_layer_free(g->f25C0, (s32 *)&hero_us.slots[i]);
        } else {
            enabled = 0;
            if (g->f25EC && (i == 0 || g->f25EC == 2))
                enabled = 1;
            {
                HeroHoldLayerState *k = &hero_us;
                if (k->f25F0) {
                    enabled = 0;
                    if (hero_us.slots[i])
                        hero_us.slots[i]->destroy = 1;
                }
            }
            if (enabled) {
                HeroHoldLayerState *h = &hero_us;
                if (!hero_us.slots[i]) {
                    hero_us.slots[i] = (HeroHoldLayer *)moby_anim_layer_new(
                        h->f25C0, D_L01_001DBD88_004E61E8[i], D_L01_001DBDE0[i], 0x3C0);
                    hero_us.slots[i]->opacity = 0.0f;
                    hero_us.slots[i]->icon = moby_class_table_us[moby_class_slots_l01_us[i + 1]];
                }
            } else {
                HeroHoldLayerState *h = &hero_us;
                if (!hero_us.slots[i])
                    continue;
                if (fe_func_003C4138(&hero_us.slots[i]->opacity, 0.0f, 0.15f) == 0.0f)
                    moby_anim_layer_free(h->f25C0, (s32 *)&hero_us.slots[i]);
            }
        }
        {
            HeroHoldLayerState *h = &hero_us;
            p = hero_us.slots[i];
            if (!p)
                continue;
            different = h->f25C0->modes[0] != h->f25C0->modes[1];
            if (h->fE78 && !h->fE84)
                fe_func_003C4138(&p->opacity, 0.0f, 0.15f);
            else if (!p->destroy)
                fe_func_003C4138(&p->opacity, 1.0f, 0.25f);
            transition.v = 0;
            if (different && hero_us.fC0C &&
                hero_sequence_passthrough(p->modes[1]) != hero_sequence_passthrough(hero_us.f25C0->modes[1]))
                transition.v = p->modes[0] != p->modes[1];
            p->transition = transition.v;
            active = hero_arms_rest(g->f25C0->modes[1], &amount);
            if (active || p->active) {
                if (amount != 0.0f) {
                    hero_joint_springs_us.f6d4 = 0.05f;
                    hero_joint_springs_us.f6d8 = 0.3f;
                    hero_joint_springs_us.f694 = amount;
                    hero_joint_springs_us.f5e4 = amount;
                    hero_joint_springs_us.f624 = 0.05f;
                    hero_joint_springs_us.f628 = 0.3f;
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
                        p->modes[1] = moby_anim_resolve_sequence((u8 *)g->f25C0, g->f25C0->modes[1]);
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
                moby_anim_layer_update((u8 *)g->f25C0, (u8 *)p);
            } else {
                if (!p->transition)
                    for (j = 0; j < 2; j++) {
                        if (different && j != 1)
                            continue;
                        p->modes[j] = moby_anim_resolve_sequence((u8 *)hero_us.f25C0, hero_us.f25C0->modes[j]);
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
                        p->ids[0] = g->f25C0->ids[0];
                        p->ids[1] = g->f25C0->ids[1];
                        p->progress = g->f25C0->progress;
                    } else {
                        p->ids[1] = g->f25C0->ids[1];
                        p->progress = g->f25C0->progress;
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
                moby_anim_layer_update((u8 *)g->f25C0, (u8 *)p);
            }
        }
    }
}
/* localdecomp:end func_L01_004E61E8 */
