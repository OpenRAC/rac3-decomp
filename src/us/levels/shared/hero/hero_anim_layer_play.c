#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_hero_records.h"
#include "structs/hero_types.h"

/* NTSC-U version of `hero_anim_layer_play`. Constants changed from PAL to NTSC-U: 3 -> 4. */
/* localdecomp:start func_L30_004B3EE8 */


extern struct Hero hero_us;
extern s32 D_001DBF18_sda[2];
extern s32 D_001DBF28_sda[2];
extern s32 D_001DBC80_sda[2];
extern struct HeroAnimLayerRecord *moby_anim_layer_new(void *, s32, s32, s32);
extern void moby_anim_layer_set(void *, struct HeroAnimLayerRecord *, s32, s32, s32, s32);
extern void moby_anim_layer_update(u8 *, struct HeroAnimLayerRecord *);

/* Starts or reuses one of two hero animation-layer slots (index i): creates the layer with
 * moby_anim_layer_new if needed, records its owner and scale, and sets its sequence (seq) and
 * frames, or switches it with moby_anim_layer_set when reused. */
void hero_anim_layer_play_us(s32 i, s32 seq, s32 a2, s32 owner) {
    HeroAnimLayerOwner *g = &(*(HeroAnimLayerOwner *)&hero_us);
    struct HeroAnimLayerRecord *p = g->slots[i].anim;
    s32 reused = 0;

    if (p == 0) {
        p = moby_anim_layer_new(g->body_moby, D_001DBF18_sda[i], D_001DBC80_sda[i], D_001DBF28_sda[i]);
        g->slots[i].anim = p;
    } else {
        reused = 1;
    }
    if (p != 0) {
        (*(HeroAnimLayerOwner *)&hero_us).slots[i].anim = p;
        (*(HeroAnimLayerOwner *)&hero_us).slots[i].scale = 1.0f;
        (*(HeroAnimLayerOwner *)&hero_us).slots[i].owner = owner;
        if (!reused) {
            p->unk_08 = 0;
        }
        p->unk_34 = 0;
        if (reused) {
            moby_anim_layer_set(hero_us.body_moby, p, seq, 0, 4, 1);
            return;
        }
        p->sequence_22 = seq;
        p->sequence_23 = seq;
        p->keyframe = a2;
        p->unk_21 = a2 + 1;
        p->unk_28 = 1.0f;
        p->unk_2C = 0.5f;
        p->unk_24 = 0;
        moby_anim_layer_update(hero_us.body_moby, p);
    }
}
/* localdecomp:end func_L30_004B3EE8 */
