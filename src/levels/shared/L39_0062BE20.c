#include "common.h"

/* declared by functions of L39_0062BC30.c, which this file was cut from */
extern u8 D_L39_004997E0[];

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

extern s32 D_L39_002460E8[2];
extern s32 D_L39_00246148[2];
extern u8 D_L39_00272590[];
extern s32 D_L39_00271B40[];
extern S_0062BE20 *func_L39_005AAD08(void *, s32, void *, s32);
extern void func_L39_005AAE60(void *, void *);

/* Creates the hero moby's animation layer i if it does not exist yet, with weight 0, the given
   sequence and keyframe and its two pose buffers; with masked set it also takes the layer's bone
   mask. */
void func_L39_0062BE20(u8 *hero, s32 layer, s32 masked, s32 sequence, s32 keyframe) {
    S_0062BE20 **layers = (S_0062BE20 **)(hero + 0x740);
    S_0062BE20 **slot = layers + layer;
    S_0062BE20 *anim_layer;
    if (*slot == 0) {
        s32 chain = D_L39_002460E8[layer];
        anim_layer = func_L39_005AAD08(*(void **)(hero + 0x2524), chain, hero + (layer * 0x3C0 + 0x2580), 0x3C0);
        *slot = anim_layer;
        anim_layer->w8 = 0;
        anim_layer->b32 = 0;
        anim_layer->b22 = sequence;
        anim_layer->b20 = keyframe;
        anim_layer->b23 = sequence;
        anim_layer->b21 = keyframe;
        anim_layer->p38 = hero + (layer * 0x800 + 0x2D00);
        anim_layer->p3C = hero + (layer * 0x800 + 0x3100);
        anim_layer->b6 = masked;
        anim_layer->b7 = masked;
        anim_layer->w24 = 0;
        anim_layer->w28 = 0;
        anim_layer->w2C = 0;
        if (masked) {
            anim_layer->w18 = D_L39_00271B40[D_L39_00272590[D_L39_00246148[layer]]];
        }
        func_L39_005AAE60(*(void **)(hero + 0x2524), anim_layer);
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
} Obj_0062BF58;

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
    Obj_0062BF58 *objA[2];
    Obj_0062BF58 *objB[2];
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
} G_0062BF58;

extern s32 D_L39_002460F0[4] __attribute__((section(".sdata")));
extern s32 D_L39_00246148[2];
extern u8 D_L39_00272590[];
extern s32 D_L39_00271B40[];
extern void func_L39_0062BE20(u8 *, s32, s32, s32, s32);
extern void func_L39_005AAE60(void *, void *);
extern s32 func_L39_0062BC30(void *, s32, s32);
extern s32 func_L39_00631A08(void *, void *, s32);
extern s32 func_L39_00631A20(void *, s32, f32 *);
extern f32 func_003C4138(f32 *, f32, f32);
extern void func_L01_00439D70(void *, void *);
extern void func_L01_0043A250(u8 *, u8 *, s32, s32, s32, s32);

/* Per-tick update of the hero's two body animation layers: creates them when the current
   sequence needs them, fades their weights in or out, keeps their sequence and keyframe in step
   with the moby and frees them when faded out. */
void func_L39_0062BF58(G_0062BF58 *hero) {
    Obj_0062BF58 *anim_layer;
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
        flags = func_L39_0062BC30(hero, i, hero->pl->b42[1]);
        masked = (flags & 0x40) > 0;
        if (hero->objA[i] != 0 && hero->objA[i]->w34 != 0) {
            if (func_003C4138(hero->objA[i]->v8, 0.0f, 0.12000000476837158f) == 0.0f) {
                func_L01_00439D70(hero->pl, &hero->objA[i]);
            }
        } else if (flags != 0) {
            if (hero->objA[i] == 0) {
                just_created = 1;
                if (flags & 0x20) {
                    ((void (*)(u8 *, s32, s32, s32, s32, s32))func_L39_0062BE20)((u8 *)hero, i, masked, 0, 0, 0xC);
                } else {
                    s32 v = func_L39_00631A08(hero, hero->pl, hero->pl->b42[1]);
                    s32 a;
                    if (hero->w620 < 0) {
                        a = 1.0f / hero->f614;
                    } else {
                        a = D_L39_002460F0[hero->w620];
                    }
                    ((void (*)(u8 *, s32, s32, s32, s32, s32))func_L39_0062BE20)((u8 *)hero, i, masked, v, hero->pl->b41, a);
                }
            }
        } else {
            if (hero->objA[i] == 0) {
                continue;
            }
            if (hero->objA[i]->b32 == 0) {
                hero->objA[i]->w34 = one;
                if (func_003C4138(hero->objA[i]->v8, 0.0f, 0.18f) == 0.0f) {
                    func_L01_00439D70(hero->pl, &hero->objA[i]);
                }
            }
        }
        {
            Obj_0062BF58 *current_layer = hero->objA[i];
            if (current_layer == 0) {
                continue;
            }
            if (masked && current_layer->w18 == 0) {
                mask_table = D_L39_00272590;
                current_layer->w18 = D_L39_00271B40[mask_table[D_L39_00246148[i]]];
            }
        }
        anim_layer = hero->objA[i];
        if (anim_layer == 0) {
            continue;
        }
        changing = (hero->pl->b42[0] ^ hero->pl->b42[1]) != 0;
        if (hero->objB[i] != 0 && hero->w754 == 0) {
            func_003C4138(anim_layer->v8, 0.0f, 0.18f);
        } else if (hero->pl->b42[1] == 0x2B) {
            func_003C4138(anim_layer->v8, 0.0f, 0.18f);
        } else if (anim_layer->w34 == 0) {
            func_003C4138(anim_layer->v8, 1.0f, 0.3f);
        }
        anim_layer->s30 = 0;
        r = func_L39_00631A20(hero, hero->pl->b42[1], &twist);
        if (r != 0 || anim_layer->b32 != 0) {
            if (twist != 0.0f) {
                twist_stiffness = 0.07200000435113907f;
                twist_damping = 0.4320000410079956f;
                hero->fE34 = twist_stiffness;
                hero->fE38 = twist_damping;
                hero->fDF4 = twist;
                hero->fD44 = twist;
                hero->fD84 = twist_stiffness;
                hero->fD88 = twist_damping;
            }
            if (r != 0 && (anim_layer->b32 == 0 || anim_layer->b22[1] != 0)) {
                if (just_created == 0) {
                    func_L01_0043A250((u8 *)hero->pl, (u8 *)anim_layer, 0, 0, 0xC, 0);
                }
                anim_layer->b33 = 0;
                anim_layer->b32 = 1;
            }
            if (r == 0) {
                s32 v = func_L39_00631A08(hero, hero->pl, hero->pl->b42[1]);
                if (anim_layer->b33 == 0) {
                    s32 a;
                    anim_layer->b33 = 1;
                    if (hero->w620 < 0) {
                        a = 1.0f / hero->f614;
                    } else {
                        a = D_L39_002460F0[hero->w620];
                    }
                    func_L01_0043A250((u8 *)hero->pl, (u8 *)anim_layer, v, hero->pl->b41, a, 0);
                    if (flags != 0) {
                        anim_layer->b32 = 0;
                    }
                } else if (anim_layer->b22[1] != v && changing) {
                    s32 a;
                    if (hero->w620 < 0) {
                        a = 1.0f / hero->f614;
                    } else {
                        a = D_L39_002460F0[hero->w620];
                    }
                    func_L01_0043A250((u8 *)hero->pl, (u8 *)anim_layer, v, hero->pl->b41, a, 0);
                } else if (!changing) {
                    anim_layer->b32 = 0;
                    anim_layer->w34 = one;
                }
            }
            for (j = 0; j < 2; j++) {
                anim_layer->p38[j] = hero->buf[i * 2 + j];
                if (anim_layer->b22[j] < 0x17 && masked) {
                    anim_layer->b6[j] = 1;
                } else if (anim_layer->b22[j] != 0xFF) {
                    anim_layer->b6[j] = 0;
                }
            }
            func_L39_005AAE60(hero->pl, anim_layer);
        } else {
            if (just_created == 0) {
                s32 v = func_L39_00631A08(hero, hero->pl, hero->pl->b42[1]);
                if (!changing && anim_layer->b22[0] != 0xFF) {
                    for (k = 0; k < 2; k++) {
                        anim_layer->b22[k] = func_L39_00631A08(hero, hero->pl, hero->pl->b42[k]);
                    }
                } else if (anim_layer->b22[1] != v && flags != 0) {
                    s32 a;
                    if (hero->w620 < 0) {
                        a = 1.0f / hero->f614;
                    } else {
                        a = D_L39_002460F0[hero->w620];
                    }
                    func_L01_0043A250((u8 *)hero->pl, (u8 *)anim_layer, v, hero->pl->b41, a, 0);
                }
                if (!changing && anim_layer->b22[0] != 0xFF) {
                    anim_layer->b20 = hero->pl->b40;
                    anim_layer->b21 = hero->pl->b41;
                    anim_layer->f24 = hero->pl->f44;
                    anim_layer->w28 = 0;
                } else if (anim_layer->b22[0] != 0xFF && flags != 0) {
                    anim_layer->b21 = hero->pl->b41;
                    anim_layer->f24 = hero->pl->f44;
                    anim_layer->w28 = 0;
                }
            }
            for (j = 0; j < 2; j++) {
                anim_layer->p38[j] = hero->buf[i * 2 + j];
                if (anim_layer->b22[j] != 0xFF) {
                    if (anim_layer->b22[j] < 0x17 && masked) {
                        anim_layer->b6[j] = 1;
                    } else if (anim_layer->b22[j] != 0xFF) {
                        anim_layer->b6[j] = 0;
                    }
                }
            }
            func_L39_005AAE60(hero->pl, anim_layer);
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
} Ent_0062C6A0;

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

extern Ent_0062C6A0 D_L39_0049C890[];
extern u8 D_L39_004997E0[];
extern s32 func_L39_00620CF8(u8 *, s32);
extern void func_L39_00622288(void *);
extern s32 func_L39_00648AE0(u8 *, s32);
extern void func_L01_0043A250(u8 *, u8 *, s32, s32, s32, s32);
extern void func_L39_005AAE60(void *, void *);
extern f32 func_003C4138(f32 *, f32, f32);
extern void func_L01_00439D70(void *, void *);
extern s32 func_L01_004606E8(s32, s32, s32, s32);
extern s32 func_L39_006212E8(void *);
extern f32 func_0038DAB8(f32, f32);
extern void func_0038D000(void *, void *, void *);

/* Per-tick update of the held weapon's animation layers (+0x748): picks the weapon's hold
   sequence, fades the layers in or out; then refreshes the hero's aim frame at +0x380 to +0x3CF
   from the vehicle, the camera or the hero moby. */
void func_L39_0062C6A0(G_0062C6A0 *hero) {
    Buf_0062C6A0 buf;
    s32 layer;
    s32 item;
    f32 body_twist;

    if (hero->b1A07 != 0 && hero->b1A05 != 0 && func_L39_00620CF8((u8 *)hero, -1) == 0) {
        func_L39_00622288(hero);
    }
    for (layer = 0; layer < 2; layer++) {
        if (hero->objs[layer] == 0) {
            continue;
        }
        item = (hero->w474 == 2) ? hero->w478 : -1;
        if (item == hero->w244C) {
            Ent_0062C6A0 *weapon;
            s32 sequence;
            u8 *handle;
            u32 value;

            if (func_L39_00648AE0((u8 *)hero, item) != 0) {
                weapon = &D_L39_0049C890[D_L39_0049C890[item].b21];
            } else {
                weapon = &D_L39_0049C890[item];
            }
            sequence = weapon->hE;
            handle = &hero->b19E6;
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
                    *out++ = D_L39_004997E0[column + ((rotation + j) & 7) * 255];
                }
                key = buf.w[0] ^ (u32)handle;
                word = buf.w[1] ^ key;
                buf.w[0] = key;
                buf.w[1] = word;
                value = word;
            }
            if ((value ^ 0xC) == 0) {
                Ent_0062C6A0 *weapon_crouch;
                if (func_L39_00648AE0((u8 *)hero, item) != 0) {
                    weapon_crouch = &D_L39_0049C890[D_L39_0049C890[item].b21];
                } else {
                    weapon_crouch = &D_L39_0049C890[item];
                }
                sequence = weapon_crouch->h10;
            }
            if (sequence != -1 && hero->objs[layer]->b23 != sequence) {
                hero->w2448 = sequence;
                func_L01_0043A250((u8 *)hero->p2524, (u8 *)hero->objs[layer], sequence, 0, 7, 0);
            }
        }
        func_L39_005AAE60(hero->p2524, hero->objs[layer]);
        if (hero->w754 != 0) {
            if (hero->w754 == 2) {
                func_003C4138(&hero->objs[layer]->f8, 0.0f, 0.3f);
            } else {
                func_003C4138(&hero->objs[layer]->f8, 0.0f, 0.084000006f);
            }
            if (hero->objs[layer]->f8 == 0.0f) {
                func_L01_00439D70(hero->p2524, &hero->objs[layer]);
                return;
            }
        } else {
            func_003C4138(&hero->objs[layer]->f8, 1.0f, 0.24000001f);
            if ((hero->objs[layer]->b5 & 2) != 0 && hero->b1A05 == 0) {
                s32 item_2;
                s32 fast_fade;
                hero->w754 = 1;
                item_2 = (hero->w474 == 2) ? hero->w478 : -1;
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
                    hero->w754 = 2;
                }
                hero->objs[layer]->w28 = 0;
                hero->b1A07 = 0;
                return;
            }
        }
    }
    body_twist = 0.0f;
    if (hero->h3E4 != 0 || (hero->w1310 == 1 && func_L01_004606E8(0x28, 2, 0, hero->w2534) != 0 && func_L39_006212E8(hero) != 10)) {
        u8 *handle = &hero->b19E4;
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
                *out++ = D_L39_004997E0[column + ((rotation + j) & 7) * 255];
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
    body_twist = func_0038DAB8(hero->f908, hero->f858);
skip:
    if (hero->w1310 < 3) {
        if (hero->w1310 > 0) {
            if (hero->b1A14 != 0) {
                Src_0062C6A0 *source = hero->p2530;
                hero->q380 = source->q380;
                hero->q390 = source->q390;
                hero->q3A0 = source->q3A0;
                hero->u3B0.q = source->q380;
                hero->u3C0.q = source->q10;
            } else {
                hero->q380 = hero->q23C0;
                hero->q390 = hero->q23D0;
                hero->q3A0 = hero->q23E0;
                hero->u3B0.q = hero->q23C0;
                hero->u3C0.q = hero->q23B0;
            }
            return;
        }
    }
    {
        Src_0062C6A0 *source = hero->p2524;
        hero->q380 = source->qC0;
        hero->q390 = source->qD0;
        hero->q3A0 = source->qE0;
        qzero(&hero->u3B0);
        hero->u3B0.f[0] = 1.0f;
        func_0038D000(&hero->u3B0, &hero->u3B0, &hero->q380);
        hero->u3C0.q = hero->qB0;
        if (hero->b1A06 == 0) {
            hero->u3C0.f[2] = func_0038DAB8(hero->u3C0.f[2], body_twist);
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

extern u8 D_L39_004997E0[];
extern s32 D_L39_002460E8[2];
extern void func_L01_0043A1E8(void *, void *, s32, s32, s32, s32);

/* Creates the held weapon's animation layers at +0x748 with the weapon's hold sequence, while
   the weapon is out; the second one only when the protected byte at +0x1A17 is 2. */
void func_L39_0062CB60(G_0062CB60 *hero, s32 arg_19e7, s32 state) {
    s32 item;
    s32 i;
    Ent_0062C6A0 *weapon;
    s16 sequence;
    Obj_0062CB60 *anim_layer;

    if (hero->b1A07 == 0) {
        return;
    }
    if (hero->b1A05 == 0) {
        return;
    }
    if (arg_19e7 != 0) {
        return;
    }
    if (state == 0) {
        return;
    }
    item = -1;
    if (hero->w474 == 2) {
        item = hero->w478;
    }
    if (item == -1 || item == 0) {
        return;
    }
    if (func_L39_00648AE0((u8 *)hero, item)) {
        weapon = &D_L39_0049C890[D_L39_0049C890[item].b21];
    } else {
        weapon = &D_L39_0049C890[item];
    }
    sequence = weapon->hE;
    if (sequence == -1) {
        return;
    }
    for (i = 0; i < 2; i++) {
        if (hero->objs[i] == 0) {
            if (i == 1) {
                u8 *handle = &hero->b1A17;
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
                        *out++ = D_L39_004997E0[column + ((rotation + j) & 7) * 255];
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
            anim_layer = (Obj_0062CB60 *)func_L39_005AAD08(hero->p2524, D_L39_002460E8[i], (u8 *)hero + (i * 0x3C0 + 0x2580), 0x3C0);
            hero->objs[i] = anim_layer;
            if (anim_layer != 0) {
                hero->w754 = 0;
                anim_layer->w8 = 0;
                func_L01_0043A1E8(hero->p2524, anim_layer, sequence, 0, 12, 1);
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
} S_0062CD88;

extern u8 D_L39_004997E0[];
extern u8 D_L39_00483A00[];
extern s32 D_L39_002429BC;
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
        *out++ = D_L39_004997E0[column + ((rotation + i) & 7) * 255];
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
        *out++ = D_L39_00483A00[((rotation + i) & 7) * 209 + column];
    }
    key = buf.w[0] ^ (u32)handle;
    word = buf.w[1] ^ key;
    buf.w[0] = key;
    buf.w[1] = (word >> 16) / (((word ^ (word >> 16)) << 16) + 1);
    return buf.h[2];
}

/* Returns the gravity mode the hero should use this tick (0 world up, 1 or 2 a frame of its
   own), from +0x2D8 and a few states and flags that force it. */
s32 func_L39_0062CD88(S_0062CD88 *hero) {
    s32 mode = hero->h2D8;

    if (D_L39_002429BC != 0 && D_001D72B0_sda == 0) {
        mode = 2;
    }
    if (D_001D72B0_sda != 0 || DecEq_0062CD88(&hero->b19E4, 0x3B) ||
        (DecEq_0062CD88(&hero->b19E4, 0x70) && hero->b378 == 0) ||
        DecEq_0062CD88(&hero->b19E4, 0x6F) || hero->h33E != 0 ||
        (hero->b377 != 0 && ((Dec2_0062CD88(&hero->b1A40) >> 14) & 1) &&
         DecEq_0062CD88(&hero->b19E4, 0) && hero->h2DE < 3)) {
        mode = 1;
    }
    if (mode == 1 && hero->b378 != 0) {
        mode = 0;
    }
    return mode;
}
/* localdecomp:end func_L39_0062CD88 */
