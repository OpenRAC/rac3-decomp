#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/hero_types.h"

extern s32 hero_anim_layer_mask_classes_us[2];
extern u8 mp_moby_class_slot_by_id_us[];
extern s32 mp_moby_class_headers_us[];
extern void moby_anim_layer_update_mp(void *, void *);

/* localdecomp:start func_L39_00629780 */


extern s32 hero_anim_layer_blend_ticks_us[4] __attribute__((section(".sdata")));
extern void hero_anim_layer_create_mp(u8 *, s32, s32, s32, s32);
extern s32 hero_anim_layer_needed_mp(void *, s32, s32);
extern s32 hero_layer_sequence_or_default_mp(void *, void *, s32);
extern s32 hero_sequence_forced_pitch_mp(void *, s32, f32 *);
extern f32 approach_float_us(f32 *, f32, f32);
extern void moby_anim_layer_free(void *, void *);
extern void moby_anim_layer_blend_from_pose(u8 *, u8 *, s32, s32, s32, s32);

/* Per-tick update of the hero's two body animation layers: creates them when the current sequence
   needs them, fades their weights in or out, keeps their sequence and keyframe in step with the
   moby and frees them when faded out. */
void hero_body_layers_update_mp_us(HeroBodyLayersState *g) {
    HeroAnimLayer *o;
    s32 i;
    s32 j;
    s32 k;
    s32 x;
    s32 fg;
    u8 flag8;
    s32 diff;
    s32 r;
    u8 *tbl;
    f32 f;
    f32 c2;
    f32 c1;
    s32 fading = 1;

    for (i = 0; i < 2; i++) {
        x = 0;
        fg = hero_anim_layer_needed_mp(g, i, g->pl->unk_42[1]);
        flag8 = (fg & 0x40) > 0;
        if (g->objA[i] != 0 && g->objA[i]->fading != 0) {
            if (approach_float_us(g->objA[i]->unk_08, 0.0f, 0.1f) == 0.0f) {
                moby_anim_layer_free(g->pl, &g->objA[i]);
            }
        } else if (fg != 0) {
            if (g->objA[i] == 0) {
                x = 1;
                if (fg & 0x20) {
                    ((void (*)(u8 *, s32, s32, s32, s32, s32))hero_anim_layer_create_mp)((u8 *)g, i, flag8, 0, 0, 0xF);
                } else {
                    s32 v = hero_layer_sequence_or_default_mp(g, g->pl, g->pl->unk_42[1]);
                    s32 a;
                    if (g->anim_blend_curve < 0) {
                        a = 1.0f / g->anim_key_rate;
                    } else {
                        a = hero_anim_layer_blend_ticks_us[g->anim_blend_curve];
                    }
                    ((void (*)(u8 *, s32, s32, s32, s32, s32))hero_anim_layer_create_mp)((u8 *)g, i, flag8, v, g->pl->keyframe, a);
                }
            }
        } else {
            if (g->objA[i] == 0) {
                continue;
            }
            if (g->objA[i]->unk_32 == 0) {
                g->objA[i]->fading = fading;
                if (approach_float_us(g->objA[i]->unk_08, 0.0f, 0.15f) == 0.0f) {
                    moby_anim_layer_free(g->pl, &g->objA[i]);
                }
            }
        }
        {
            HeroAnimLayer *p = g->objA[i];
            if (p == 0) {
                continue;
            }
            if (flag8 && p->unk_18 == 0) {
                tbl = mp_moby_class_slot_by_id_us;
                p->unk_18 = mp_moby_class_headers_us[tbl[hero_anim_layer_mask_classes_us[i]]];
            }
        }
        o = g->objA[i];
        if (o == 0) {
            continue;
        }
        diff = (g->pl->unk_42[0] ^ g->pl->unk_42[1]) != 0;
        if (g->objB[i] != 0 && g->unk_754 == 0) {
            approach_float_us(o->unk_08, 0.0f, 0.15f);
        } else if (g->pl->unk_42[1] == 0x2B) {
            approach_float_us(o->unk_08, 0.0f, 0.15f);
        } else if (o->fading == 0) {
            approach_float_us(o->unk_08, 1.0f, 0.25f);
        }
        o->unk_30 = 0;
        r = hero_sequence_forced_pitch_mp(g, g->pl->unk_42[1], &f);
        if (r != 0 || o->unk_32 != 0) {
            if (f != 0.0f) {
                c1 = 0.05f;
                c2 = 0.3f;
                g->unk_E34 = c1;
                g->unk_E38 = c2;
                g->unk_DF4 = f;
                g->unk_D44 = f;
                g->unk_D84 = c1;
                g->unk_D88 = c2;
            }
            if (r != 0 && (o->unk_32 == 0 || o->unk_22[1] != 0)) {
                if (x == 0) {
                    moby_anim_layer_blend_from_pose((u8 *)g->pl, (u8 *)o, 0, 0, 0xF, 0);
                }
                o->unk_33 = 0;
                o->unk_32 = 1;
            }
            if (r == 0) {
                s32 v = hero_layer_sequence_or_default_mp(g, g->pl, g->pl->unk_42[1]);
                if (o->unk_33 == 0) {
                    s32 a;
                    o->unk_33 = 1;
                    if (g->anim_blend_curve < 0) {
                        a = 1.0f / g->anim_key_rate;
                    } else {
                        a = hero_anim_layer_blend_ticks_us[g->anim_blend_curve];
                    }
                    moby_anim_layer_blend_from_pose((u8 *)g->pl, (u8 *)o, v, g->pl->keyframe, a, 0);
                    if (fg != 0) {
                        o->unk_32 = 0;
                    }
                } else if (o->unk_22[1] != v && diff) {
                    s32 a;
                    if (g->anim_blend_curve < 0) {
                        a = 1.0f / g->anim_key_rate;
                    } else {
                        a = hero_anim_layer_blend_ticks_us[g->anim_blend_curve];
                    }
                    moby_anim_layer_blend_from_pose((u8 *)g->pl, (u8 *)o, v, g->pl->keyframe, a, 0);
                } else if (!diff) {
                    o->unk_32 = 0;
                    o->fading = fading;
                }
            }
            for (j = 0; j < 2; j++) {
                o->unk_38[j] = g->buf[i * 2 + j];
                if (o->unk_22[j] < 0x17 && flag8) {
                    o->unk_06[j] = 1;
                } else if (o->unk_22[j] != 0xFF) {
                    o->unk_06[j] = 0;
                }
            }
            moby_anim_layer_update_mp(g->pl, o);
        } else {
            if (x == 0) {
                s32 v = hero_layer_sequence_or_default_mp(g, g->pl, g->pl->unk_42[1]);
                if (!diff && o->unk_22[0] != 0xFF) {
                    for (k = 0; k < 2; k++) {
                        o->unk_22[k] = hero_layer_sequence_or_default_mp(g, g->pl, g->pl->unk_42[k]);
                    }
                } else if (o->unk_22[1] != v && fg != 0) {
                    s32 a;
                    if (g->anim_blend_curve < 0) {
                        a = 1.0f / g->anim_key_rate;
                    } else {
                        a = hero_anim_layer_blend_ticks_us[g->anim_blend_curve];
                    }
                    moby_anim_layer_blend_from_pose((u8 *)g->pl, (u8 *)o, v, g->pl->keyframe, a, 0);
                }
                if (!diff && o->unk_22[0] != 0xFF) {
                    o->unk_20 = g->pl->unk_40;
                    o->keyframe = g->pl->keyframe;
                    o->unk_24 = g->pl->unk_44;
                    o->unk_28 = 0;
                } else if (o->unk_22[0] != 0xFF && fg != 0) {
                    o->keyframe = g->pl->keyframe;
                    o->unk_24 = g->pl->unk_44;
                    o->unk_28 = 0;
                }
            }
            for (j = 0; j < 2; j++) {
                o->unk_38[j] = g->buf[i * 2 + j];
                if (o->unk_22[j] != 0xFF) {
                    if (o->unk_22[j] < 0x17 && flag8) {
                        o->unk_06[j] = 1;
                    } else if (o->unk_22[j] != 0xFF) {
                        o->unk_06[j] = 0;
                    }
                }
            }
            moby_anim_layer_update_mp(g->pl, o);
        }
    }
}
/* localdecomp:end func_L39_00629780 */
