#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* declared by functions of L39_0062BC30.c, which this file was cut from */
extern u8 hero_value_decode_table[];

/* localdecomp:start func_L39_0062BE20 */
typedef struct {
    u8 pad0[6];
    u8 b6;
    u8 b7;
    s32 w8;
    u8 padC[0x18 - 0xC];
    s32 w18;
    u8 pad1C[0x20 - 0x1C];
    u8 b20;
    u8 b21;
    u8 b22;
    u8 b23;
    s32 w24;
    s32 w28;
    s32 w2C;
    u8 pad30[2];
    u8 b32;
    u8 pad33[5];
    u8 *p38;
    u8 *p3C;
} S_0062BE20;

extern s32 hero_anim_layer_points[2];
extern s32 hero_anim_layer_mask_classes[2];
extern u8 mp_moby_class_slot_by_id[];
extern s32 mp_moby_class_headers[];
extern S_0062BE20 *moby_anim_layer_add_mp(void *, s32, void *, s32);
extern void moby_anim_layer_update_mp(void *, void *);

/* Creates the hero moby's animation layer i if it does not exist yet, with weight 0, the given
   sequence and keyframe and its two pose buffers; with masked set it also takes the layer's bone
   mask. */
void hero_anim_layer_create_mp(u8 *ratchet, s32 layer, s32 masked, s32 sequence, s32 keyframe) {
    S_0062BE20 **layers = (S_0062BE20 **)(ratchet + 0x740);
    S_0062BE20 **slot = layers + layer;
    S_0062BE20 *anim_layer;
    if (*slot == 0) {
        s32 chain = hero_anim_layer_points[layer];
        anim_layer = moby_anim_layer_add_mp(*(void **)(ratchet + 0x2524), chain, ratchet + (layer * 0x3C0 + 0x2580), 0x3C0);
        *slot = anim_layer;
        anim_layer->w8 = 0;
        anim_layer->b32 = 0;
        anim_layer->b22 = sequence;
        anim_layer->b20 = keyframe;
        anim_layer->b23 = sequence;
        anim_layer->b21 = keyframe;
        anim_layer->p38 = ratchet + (layer * 0x800 + 0x2D00);
        anim_layer->p3C = ratchet + (layer * 0x800 + 0x3100);
        anim_layer->b6 = masked;
        anim_layer->b7 = masked;
        anim_layer->w24 = 0;
        anim_layer->w28 = 0;
        anim_layer->w2C = 0;
        if (masked) {
            anim_layer->w18 = mp_moby_class_headers[mp_moby_class_slot_by_id[hero_anim_layer_mask_classes[layer]]];
        }
        moby_anim_layer_update_mp(*(void **)(ratchet + 0x2524), anim_layer);
    }
}
/* localdecomp:end func_L39_0062BE20 */

/* localdecomp:start func_L39_0062BF58 */
typedef struct {
    u8 pad0[6];
    u8 b6[2];
    f32 v8[4];
    s32 w18;
    u8 pad1C[4];
    u8 b20;
    u8 b21;
    u8 b22[2];
    f32 f24;
    s32 w28;
    u8 pad2C[4];
    s16 s30;
    u8 b32;
    u8 b33;
    s32 w34;
    u8 *p38[2];
} HeroAnimLayer;

typedef struct {
    u8 pad0[0x40];
    u8 b40;
    u8 b41;
    u8 b42[2];
    f32 f44;
} Pl_0062BF58;

typedef struct {
    u8 pad0[0x614];
    f32 f614;
    u8 pad618[8];
    s32 w620;
    u8 pad624[0x740 - 0x624];
    HeroAnimLayer *objA[2];
    HeroAnimLayer *objB[2];
    u8 pad750[4];
    s32 w754;
    u8 pad758[0xD44 - 0x758];
    f32 fD44;
    u8 padD48[0xD84 - 0xD48];
    f32 fD84;
    f32 fD88;
    u8 padD8C[0xDF4 - 0xD8C];
    f32 fDF4;
    u8 padDF8[0xE34 - 0xDF8];
    f32 fE34;
    f32 fE38;
    u8 padE3C[0x2524 - 0xE3C];
    Pl_0062BF58 *pl;
    u8 pad2528[0x2D00 - 0x2528];
    u8 buf[4][0x400];
} HeroBodyLayersState;

extern s32 hero_anim_layer_blend_ticks[4] __attribute__((section(".sdata")));
extern s32 hero_anim_layer_mask_classes[2];
extern u8 mp_moby_class_slot_by_id[];
extern s32 mp_moby_class_headers[];
extern void hero_anim_layer_create_mp(u8 *, s32, s32, s32, s32);
extern void moby_anim_layer_update_mp(void *, void *);
extern s32 hero_anim_layer_needed_mp(void *, s32, s32);
extern s32 hero_layer_sequence_or_default_mp(void *, void *, s32);
extern s32 hero_sequence_forced_pitch_mp(void *, s32, f32 *);
extern f32 approach_float(f32 *, f32, f32);
extern void moby_anim_layer_free(void *, void *);
extern void moby_anim_layer_blend_from_pose(u8 *, u8 *, s32, s32, s32, s32);

/* Per-tick update of the hero's two body animation layers: creates them when the current
   sequence needs them, fades their weights in or out, keeps their sequence and keyframe in step
   with the moby and frees them when faded out. */
void hero_body_layers_update_mp(HeroBodyLayersState *ratchet) {
    HeroAnimLayer *anim_layer;
    s32 i;
    s32 j;
    s32 k;
    s32 just_created;
    s32 flags;
    u8 masked;
    s32 changing;
    s32 r;
    u8 *mask_table;
    f32 twist;
    f32 twist_damping;
    f32 twist_stiffness;
    s32 one = 1;

    for (i = 0; i < 2; i++) {
        just_created = 0;
        flags = hero_anim_layer_needed_mp(ratchet, i, ratchet->pl->b42[1]);
        masked = (flags & 0x40) > 0;
        if (ratchet->objA[i] != 0 && ratchet->objA[i]->w34 != 0) {
            if (approach_float(ratchet->objA[i]->v8, 0.0f, 0.12000000476837158f) == 0.0f) {
                moby_anim_layer_free(ratchet->pl, &ratchet->objA[i]);
            }
        } else if (flags != 0) {
            if (ratchet->objA[i] == 0) {
                just_created = 1;
                if (flags & 0x20) {
                    ((void (*)(u8 *, s32, s32, s32, s32, s32))hero_anim_layer_create_mp)((u8 *)ratchet, i, masked, 0, 0, 0xC);
                } else {
                    s32 v = hero_layer_sequence_or_default_mp(ratchet, ratchet->pl, ratchet->pl->b42[1]);
                    s32 a;
                    if (ratchet->w620 < 0) {
                        a = 1.0f / ratchet->f614;
                    } else {
                        a = hero_anim_layer_blend_ticks[ratchet->w620];
                    }
                    ((void (*)(u8 *, s32, s32, s32, s32, s32))hero_anim_layer_create_mp)((u8 *)ratchet, i, masked, v, ratchet->pl->b41, a);
                }
            }
        } else {
            if (ratchet->objA[i] == 0) {
                continue;
            }
            if (ratchet->objA[i]->b32 == 0) {
                ratchet->objA[i]->w34 = one;
                if (approach_float(ratchet->objA[i]->v8, 0.0f, 0.18f) == 0.0f) {
                    moby_anim_layer_free(ratchet->pl, &ratchet->objA[i]);
                }
            }
        }
        {
            HeroAnimLayer *current_layer = ratchet->objA[i];
            if (current_layer == 0) {
                continue;
            }
            if (masked && current_layer->w18 == 0) {
                mask_table = mp_moby_class_slot_by_id;
                current_layer->w18 = mp_moby_class_headers[mask_table[hero_anim_layer_mask_classes[i]]];
            }
        }
        anim_layer = ratchet->objA[i];
        if (anim_layer == 0) {
            continue;
        }
        changing = (ratchet->pl->b42[0] ^ ratchet->pl->b42[1]) != 0;
        if (ratchet->objB[i] != 0 && ratchet->w754 == 0) {
            approach_float(anim_layer->v8, 0.0f, 0.18f);
        } else if (ratchet->pl->b42[1] == 0x2B) {
            approach_float(anim_layer->v8, 0.0f, 0.18f);
        } else if (anim_layer->w34 == 0) {
            approach_float(anim_layer->v8, 1.0f, 0.3f);
        }
        anim_layer->s30 = 0;
        r = hero_sequence_forced_pitch_mp(ratchet, ratchet->pl->b42[1], &twist);
        if (r != 0 || anim_layer->b32 != 0) {
            if (twist != 0.0f) {
                twist_stiffness = 0.07200000435113907f;
                twist_damping = 0.4320000410079956f;
                ratchet->fE34 = twist_stiffness;
                ratchet->fE38 = twist_damping;
                ratchet->fDF4 = twist;
                ratchet->fD44 = twist;
                ratchet->fD84 = twist_stiffness;
                ratchet->fD88 = twist_damping;
            }
            if (r != 0 && (anim_layer->b32 == 0 || anim_layer->b22[1] != 0)) {
                if (just_created == 0) {
                    moby_anim_layer_blend_from_pose((u8 *)ratchet->pl, (u8 *)anim_layer, 0, 0, 0xC, 0);
                }
                anim_layer->b33 = 0;
                anim_layer->b32 = 1;
            }
            if (r == 0) {
                s32 v = hero_layer_sequence_or_default_mp(ratchet, ratchet->pl, ratchet->pl->b42[1]);
                if (anim_layer->b33 == 0) {
                    s32 a;
                    anim_layer->b33 = 1;
                    if (ratchet->w620 < 0) {
                        a = 1.0f / ratchet->f614;
                    } else {
                        a = hero_anim_layer_blend_ticks[ratchet->w620];
                    }
                    moby_anim_layer_blend_from_pose((u8 *)ratchet->pl, (u8 *)anim_layer, v, ratchet->pl->b41, a, 0);
                    if (flags != 0) {
                        anim_layer->b32 = 0;
                    }
                } else if (anim_layer->b22[1] != v && changing) {
                    s32 a;
                    if (ratchet->w620 < 0) {
                        a = 1.0f / ratchet->f614;
                    } else {
                        a = hero_anim_layer_blend_ticks[ratchet->w620];
                    }
                    moby_anim_layer_blend_from_pose((u8 *)ratchet->pl, (u8 *)anim_layer, v, ratchet->pl->b41, a, 0);
                } else if (!changing) {
                    anim_layer->b32 = 0;
                    anim_layer->w34 = one;
                }
            }
            for (j = 0; j < 2; j++) {
                anim_layer->p38[j] = ratchet->buf[i * 2 + j];
                if (anim_layer->b22[j] < 0x17 && masked) {
                    anim_layer->b6[j] = 1;
                } else if (anim_layer->b22[j] != 0xFF) {
                    anim_layer->b6[j] = 0;
                }
            }
            moby_anim_layer_update_mp(ratchet->pl, anim_layer);
        } else {
            if (just_created == 0) {
                s32 v = hero_layer_sequence_or_default_mp(ratchet, ratchet->pl, ratchet->pl->b42[1]);
                if (!changing && anim_layer->b22[0] != 0xFF) {
                    for (k = 0; k < 2; k++) {
                        anim_layer->b22[k] = hero_layer_sequence_or_default_mp(ratchet, ratchet->pl, ratchet->pl->b42[k]);
                    }
                } else if (anim_layer->b22[1] != v && flags != 0) {
                    s32 a;
                    if (ratchet->w620 < 0) {
                        a = 1.0f / ratchet->f614;
                    } else {
                        a = hero_anim_layer_blend_ticks[ratchet->w620];
                    }
                    moby_anim_layer_blend_from_pose((u8 *)ratchet->pl, (u8 *)anim_layer, v, ratchet->pl->b41, a, 0);
                }
                if (!changing && anim_layer->b22[0] != 0xFF) {
                    anim_layer->b20 = ratchet->pl->b40;
                    anim_layer->b21 = ratchet->pl->b41;
                    anim_layer->f24 = ratchet->pl->f44;
                    anim_layer->w28 = 0;
                } else if (anim_layer->b22[0] != 0xFF && flags != 0) {
                    anim_layer->b21 = ratchet->pl->b41;
                    anim_layer->f24 = ratchet->pl->f44;
                    anim_layer->w28 = 0;
                }
            }
            for (j = 0; j < 2; j++) {
                anim_layer->p38[j] = ratchet->buf[i * 2 + j];
                if (anim_layer->b22[j] != 0xFF) {
                    if (anim_layer->b22[j] < 0x17 && masked) {
                        anim_layer->b6[j] = 1;
                    } else if (anim_layer->b22[j] != 0xFF) {
                        anim_layer->b6[j] = 0;
                    }
                }
            }
            moby_anim_layer_update_mp(ratchet->pl, anim_layer);
        }
    }
}
/* localdecomp:end func_L39_0062BF58 */

/* localdecomp:start func_L39_0062C6A0 */
#include "vu0.h"

typedef int q_0062C6A0 __attribute__((mode(TI)));

typedef union {
    u8 b[8];
    u32 w[2];
} Buf_0062C6A0;

typedef struct {
    u8 pad0[0x5];
    u8 b5;
    u8 pad6[0x8 - 0x6];
    f32 f8;
    u8 padC[0x23 - 0xC];
    u8 b23;
    u8 pad24[0x28 - 0x24];
    s32 w28;
} Obj_0062C6A0;

typedef struct {
    u8 pad0[0xE];
    s16 hE;
    s16 h10;
    u8 pad12[0x21 - 0x12];
    s8 b21;
    u8 pad22[0x80 - 0x22];
} WeaponAnimRow;

typedef struct {
    u8 pad0[0x10];
    q_0062C6A0 q10;
    u8 pad20[0xC0 - 0x20];
    q_0062C6A0 qC0;
    q_0062C6A0 qD0;
    q_0062C6A0 qE0;
    u8 padF0[0x380 - 0xF0];
    q_0062C6A0 q380;
    q_0062C6A0 q390;
    q_0062C6A0 q3A0;
} Src_0062C6A0;

typedef struct {
    u8 pad0[0xB0];
    q_0062C6A0 qB0;
    u8 padC0[0x380 - 0xC0];
    q_0062C6A0 q380;
    q_0062C6A0 q390;
    q_0062C6A0 q3A0;
    union {
        q_0062C6A0 q;
        f32 f[4];
    } u3B0;
    union {
        q_0062C6A0 q;
        f32 f[4];
    } u3C0;
    u8 pad3D0[0x3E4 - 0x3D0];
    s16 h3E4;
    u8 pad3E6[0x474 - 0x3E6];
    s32 w474;
    s32 w478;
    u8 pad47C[0x748 - 0x47C];
    Obj_0062C6A0 *objs[2];
    u8 pad750[0x754 - 0x750];
    s32 w754;
    u8 pad758[0x858 - 0x758];
    f32 f858;
    u8 pad85C[0x908 - 0x85C];
    f32 f908;
    u8 pad90C[0x1310 - 0x90C];
    s32 w1310;
    u8 pad1314[0x19E4 - 0x1314];
    u8 b19E4;
    u8 pad19E5;
    u8 b19E6;
    u8 pad19E7[0x1A05 - 0x19E7];
    u8 b1A05;
    u8 b1A06;
    u8 b1A07;
    u8 pad1A08[0x1A14 - 0x1A08];
    u8 b1A14;
    u8 pad1A15[0x23B0 - 0x1A15];
    q_0062C6A0 q23B0;
    q_0062C6A0 q23C0;
    q_0062C6A0 q23D0;
    q_0062C6A0 q23E0;
    u8 pad23F0[0x2448 - 0x23F0];
    s32 w2448;
    s32 w244C;
    u8 pad2450[0x2524 - 0x2450];
    Src_0062C6A0 *p2524;
    u8 pad2528[0x2530 - 0x2528];
    Src_0062C6A0 *p2530;
    s32 w2534;
} G_0062C6A0;

extern WeaponAnimRow mp_weapon_table[];
extern u8 hero_value_decode_table[];
extern s32 hero_ammo_mp(u8 *, s32);
extern void hero_fire_anim_stop_mp(void *);
extern s32 hero_weapon_upgraded_mp(u8 *, s32);
extern void moby_anim_layer_blend_from_pose(u8 *, u8 *, s32, s32, s32, s32);
extern void moby_anim_layer_update_mp(void *, void *);
extern f32 approach_float(f32 *, f32, f32);
extern void moby_anim_layer_free(void *, void *);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 hero_held_item_mp(void *);
extern f32 angle_add(f32, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);

/* Per-tick update of the held weapon's animation layers (+0x748): picks the weapon's hold
   sequence, fades the layers in or out; then refreshes the hero's aim frame at +0x380 to +0x3CF
   from the vehicle, the camera or the hero moby. */
void hero_weapon_layers_update_mp(G_0062C6A0 *ratchet) {
    Buf_0062C6A0 buf;
    s32 layer;
    s32 item;
    f32 body_twist;

    if (ratchet->b1A07 != 0 && ratchet->b1A05 != 0 && hero_ammo_mp((u8 *)ratchet, -1) == 0) {
        hero_fire_anim_stop_mp(ratchet);
    }
    for (layer = 0; layer < 2; layer++) {
        if (ratchet->objs[layer] == 0) {
            continue;
        }
        item = (ratchet->w474 == 2) ? ratchet->w478 : -1;
        if (item == ratchet->w244C) {
            WeaponAnimRow *weapon;
            s32 sequence;
            u8 *handle;
            u32 value;

            if (hero_weapon_upgraded_mp((u8 *)ratchet, item) != 0) {
                weapon = &mp_weapon_table[mp_weapon_table[item].b21];
            } else {
                weapon = &mp_weapon_table[item];
            }
            sequence = weapon->hE;
            handle = &ratchet->b19E6;
            if (*handle == 0) {
                value = 0;
            } else {
                u32 key;
                u32 word;
                s32 slot;
                s32 rotation;
                s32 column;
                s32 j;
                u8 *out;

                slot = *handle;
                rotation = ((u32)handle - slot) & 7;
                column = slot + 1;
                out = buf.b;
                for (j = 0; j < 40; j += 5) {
                    *out++ = hero_value_decode_table[column + ((rotation + j) & 7) * 255];
                }
                key = buf.w[0] ^ (u32)handle;
                word = buf.w[1] ^ key;
                buf.w[0] = key;
                buf.w[1] = word;
                value = word;
            }
            if ((value ^ 0xC) == 0) {
                WeaponAnimRow *weapon_crouch;
                if (hero_weapon_upgraded_mp((u8 *)ratchet, item) != 0) {
                    weapon_crouch = &mp_weapon_table[mp_weapon_table[item].b21];
                } else {
                    weapon_crouch = &mp_weapon_table[item];
                }
                sequence = weapon_crouch->h10;
            }
            if (sequence != -1 && ratchet->objs[layer]->b23 != sequence) {
                ratchet->w2448 = sequence;
                moby_anim_layer_blend_from_pose((u8 *)ratchet->p2524, (u8 *)ratchet->objs[layer], sequence, 0, 7, 0);
            }
        }
        moby_anim_layer_update_mp(ratchet->p2524, ratchet->objs[layer]);
        if (ratchet->w754 != 0) {
            if (ratchet->w754 == 2) {
                approach_float(&ratchet->objs[layer]->f8, 0.0f, 0.3f);
            } else {
                approach_float(&ratchet->objs[layer]->f8, 0.0f, 0.084000006f);
            }
            if (ratchet->objs[layer]->f8 == 0.0f) {
                moby_anim_layer_free(ratchet->p2524, &ratchet->objs[layer]);
                return;
            }
        } else {
            approach_float(&ratchet->objs[layer]->f8, 1.0f, 0.24000001f);
            if ((ratchet->objs[layer]->b5 & 2) != 0 && ratchet->b1A05 == 0) {
                s32 item_2;
                s32 fast_fade;
                ratchet->w754 = 1;
                item_2 = (ratchet->w474 == 2) ? ratchet->w478 : -1;
                switch (item_2) {
                case 6:
                case 12:
                    fast_fade = 1;
                    break;
                default:
                    fast_fade = 0;
                    break;
                }
                if (fast_fade) {
                    ratchet->w754 = 2;
                }
                ratchet->objs[layer]->w28 = 0;
                ratchet->b1A07 = 0;
                return;
            }
        }
    }
    body_twist = 0.0f;
    if (ratchet->h3E4 != 0 || (ratchet->w1310 == 1 && pad_pressed_within(0x28, 2, 0, ratchet->w2534) != 0 && hero_held_item_mp(ratchet) != 10)) {
        u8 *handle = &ratchet->b19E4;
        u32 value;

        if (*handle == 0) {
            value = 0;
        } else {
            u32 key;
            u32 word;
            s32 slot;
            s32 rotation;
            s32 column;
            s32 j;
            u8 *out;

            slot = *handle;
            rotation = ((u32)handle - slot) & 7;
            column = slot + 1;
            out = buf.b;
            for (j = 0; j < 40; j += 5) {
                *out++ = hero_value_decode_table[column + ((rotation + j) & 7) * 255];
            }
            key = buf.w[0] ^ (u32)handle;
            word = buf.w[1] ^ key;
            buf.w[0] = key;
            buf.w[1] = word;
            value = word;
        }
        if ((value ^ 0x10) != 0) {
            goto skip;
        }
    }
    body_twist = angle_add(ratchet->f908, ratchet->f858);
skip:
    if (ratchet->w1310 < 3) {
        if (ratchet->w1310 > 0) {
            if (ratchet->b1A14 != 0) {
                Src_0062C6A0 *source = ratchet->p2530;
                ratchet->q380 = source->q380;
                ratchet->q390 = source->q390;
                ratchet->q3A0 = source->q3A0;
                ratchet->u3B0.q = source->q380;
                ratchet->u3C0.q = source->q10;
            } else {
                ratchet->q380 = ratchet->q23C0;
                ratchet->q390 = ratchet->q23D0;
                ratchet->q3A0 = ratchet->q23E0;
                ratchet->u3B0.q = ratchet->q23C0;
                ratchet->u3C0.q = ratchet->q23B0;
            }
            return;
        }
    }
    {
        Src_0062C6A0 *source = ratchet->p2524;
        ratchet->q380 = source->qC0;
        ratchet->q390 = source->qD0;
        ratchet->q3A0 = source->qE0;
        qzero(&ratchet->u3B0);
        ratchet->u3B0.f[0] = 1.0f;
        vec_rotate_by_matrix(&ratchet->u3B0, &ratchet->u3B0, &ratchet->q380);
        ratchet->u3C0.q = ratchet->qB0;
        if (ratchet->b1A06 == 0) {
            ratchet->u3C0.f[2] = angle_add(ratchet->u3C0.f[2], body_twist);
        }
    }
}
/* localdecomp:end func_L39_0062C6A0 */

/* localdecomp:start func_L39_0062CB60 */
typedef union {
    u8 b[8];
    u32 w[2];
} Buf_0062CB60;

typedef struct {
    u8 pad0[8];
    s32 w8;
    u8 pad0C[0x28 - 0xC];
    f32 f28;
} Obj_0062CB60;

typedef struct {
    u8 pad0[0x474];
    s32 w474;
    s32 w478;
    u8 pad47C[0x748 - 0x47C];
    Obj_0062CB60 *objs[2];
    u8 pad750[4];
    s32 w754;
    u8 pad758[0x1A05 - 0x758];
    u8 b1A05;
    u8 pad1A06;
    u8 b1A07;
    u8 pad1A08[0x1A17 - 0x1A08];
    u8 b1A17;
    u8 pad1A18[0x2524 - 0x1A18];
    void *p2524;
} G_0062CB60;

extern u8 hero_value_decode_table[];
extern s32 hero_anim_layer_points[2];
extern void moby_anim_layer_set(void *, void *, s32, s32, s32, s32);

/* Creates the held weapon's animation layers at +0x748 with the weapon's hold sequence, while
   the weapon is out; the second one only when the protected byte at +0x1A17 is 2. */
void hero_weapon_layers_create_mp(G_0062CB60 *ratchet, s32 arg_19e7, s32 state) {
    s32 item;
    s32 i;
    WeaponAnimRow *weapon;
    s16 sequence;
    Obj_0062CB60 *anim_layer;

    if (ratchet->b1A07 == 0) {
        return;
    }
    if (ratchet->b1A05 == 0) {
        return;
    }
    if (arg_19e7 != 0) {
        return;
    }
    if (state == 0) {
        return;
    }
    item = -1;
    if (ratchet->w474 == 2) {
        item = ratchet->w478;
    }
    if (item == -1 || item == 0) {
        return;
    }
    if (hero_weapon_upgraded_mp((u8 *)ratchet, item)) {
        weapon = &mp_weapon_table[mp_weapon_table[item].b21];
    } else {
        weapon = &mp_weapon_table[item];
    }
    sequence = weapon->hE;
    if (sequence == -1) {
        return;
    }
    for (i = 0; i < 2; i++) {
        if (ratchet->objs[i] == 0) {
            if (i == 1) {
                u8 *handle = &ratchet->b1A17;
                u8 mode;

                if (*handle == 0) {
                    mode = 0;
                } else {
                    Buf_0062CB60 buf;
                    u32 key;
                    u32 word;
                    s32 slot;
                    s32 rotation;
                    s32 column;
                    s32 j;
                    u8 *out;

                    slot = *handle;
                    rotation = ((u32)handle - slot) & 7;
                    column = slot + 1;
                    out = buf.b;
                    for (j = 0; j < 24; j += 3) {
                        *out++ = hero_value_decode_table[column + ((rotation + j) & 7) * 255];
                    }
                    key = buf.w[0] ^ (u32)handle;
                    word = buf.w[1] ^ key;
                    buf.w[0] = key;
                    buf.w[1] = (word >> 16) / (((word ^ (word >> 16)) << 16) + 1);
                    mode = buf.b[4];
                }
                if ((mode ^ 2) != 0) {
                    return;
                }
            }
            anim_layer = (Obj_0062CB60 *)moby_anim_layer_add_mp(ratchet->p2524, hero_anim_layer_points[i], (u8 *)ratchet + (i * 0x3C0 + 0x2580), 0x3C0);
            ratchet->objs[i] = anim_layer;
            if (anim_layer != 0) {
                ratchet->w754 = 0;
                anim_layer->w8 = 0;
                moby_anim_layer_set(ratchet->p2524, anim_layer, sequence, 0, 12, 1);
                anim_layer->f28 = 1.0f;
            }
        }
    }
}
/* localdecomp:end func_L39_0062CB60 */

/* localdecomp:start func_L39_0062CD88 */
typedef union {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} Buf_0062CD88;

typedef struct {
    u8 pad0[0x2D8];
    s16 h2D8;
    u8 pad2DA[4];
    s16 h2DE;
    u8 pad2E0[0x33E - 0x2E0];
    s16 h33E;
    u8 pad340[0x377 - 0x340];
    u8 b377;
    u8 b378;
    u8 pad379[0x19E4 - 0x379];
    u8 b19E4;
    u8 pad19E5[0x1A40 - 0x19E5];
    u8 b1A40;
} HeroGravityModeState;

extern u8 hero_value_decode_table[];
extern u8 hero_weapon_bits_decode_table[];
extern s32 non_flat_gravity_mp;
extern s32 D_001D72B0_sda;

/* Reads a protected 32-bit value: gathers its bytes from the pool column the handle selects and
   unmasks them with the handle's address. An unused handle reads as 0. */
static __inline__ u32 Dec_0062CD88(u8 *handle) {
    Buf_0062CD88 buf;
    u32 key;
    u32 word;
    s32 slot;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *out;

    if (*handle == 0) {
        return 0;
    }
    slot = *handle;
    rotation = ((u32)handle - slot) & 7;
    column = slot + 1;
    out = buf.b;
    for (i = 0; i < 40; i += 5) {
        *out++ = hero_value_decode_table[column + ((rotation + i) & 7) * 255];
    }
    key = buf.w[0] ^ (u32)handle;
    word = buf.w[1] ^ key;
    buf.w[0] = key;
    buf.w[1] = word;
    return word;
}

/* Tests whether a protected 32-bit value equals v. */
static __inline__ s32 DecEq_0062CD88(u8 *handle, s32 value) {
    return Dec_0062CD88(handle) == value;
}

/* Reads a protected 16-bit value from the pool; the value is stored twice and copies that
   disagree are divided away. An unused handle reads as 0. */
static __inline__ u16 Dec2_0062CD88(u8 *handle) {
    Buf_0062CD88 buf;
    u32 key;
    u32 word;
    s32 slot;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *out;

    if (*handle == 0) {
        return 0;
    }
    slot = *handle;
    rotation = ((u32)handle - slot) & 7;
    column = slot + 1;
    out = buf.b;
    for (i = 0; i < 24; i += 3) {
        *out++ = hero_weapon_bits_decode_table[((rotation + i) & 7) * 209 + column];
    }
    key = buf.w[0] ^ (u32)handle;
    word = buf.w[1] ^ key;
    buf.w[0] = key;
    buf.w[1] = (word >> 16) / (((word ^ (word >> 16)) << 16) + 1);
    return buf.h[2];
}

/* Returns the gravity mode the hero should use this tick (0 world up, 1 or 2 a frame of its
   own), from +0x2D8 and a few states and flags that force it. */
s32 hero_gravity_mode_mp(HeroGravityModeState *ratchet) {
    s32 mode = ratchet->h2D8;

    if (non_flat_gravity_mp != 0 && D_001D72B0_sda == 0) {
        mode = 2;
    }
    if (D_001D72B0_sda != 0 || DecEq_0062CD88(&ratchet->b19E4, 0x3B) ||
        (DecEq_0062CD88(&ratchet->b19E4, 0x70) && ratchet->b378 == 0) ||
        DecEq_0062CD88(&ratchet->b19E4, 0x6F) || ratchet->h33E != 0 ||
        (ratchet->b377 != 0 && ((Dec2_0062CD88(&ratchet->b1A40) >> 14) & 1) &&
         DecEq_0062CD88(&ratchet->b19E4, 0) && ratchet->h2DE < 3)) {
        mode = 1;
    }
    if (mode == 1 && ratchet->b378 != 0) {
        mode = 0;
    }
    return mode;
}
/* localdecomp:end func_L39_0062CD88 */
