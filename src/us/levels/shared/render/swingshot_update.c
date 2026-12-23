#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0052AA00 (src/levels/shared/L39_0052A2B8.c) */
/* localdecomp:start func_L39_0052A498 */
#include "vu0.h"

typedef struct SwingshotHeroVtable {
    u8 pad0[0x34];
    void (*fn34)(void *, s32, s32, s32, s32);
} SwingshotHeroVtable;

typedef struct SwingshotClawFlight {
    u8 pad0[4];
    f32 f4;
} SwingshotClawFlight;

typedef struct SwingshotRotation {
    vu0_v4 v[3];
} SwingshotRotation;

typedef struct SwingshotClawInstance {
    u8 pad0[0x10];
    vu0_v4 v10;
    u8 pad20[0x34 - 0x20];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    SwingshotClawFlight *p68;
    u8 pad6C[0xC0 - 0x6C];
    SwingshotRotation m;
} SwingshotClawInstance;

typedef struct SwingshotHero {
    u8 pad0[0x14];
    SwingshotHeroVtable *vt;
    u8 pad18[0x180 - 0x18];
    u8 b180[0x2F0 - 0x180];
    s32 s2F0;
    u8 pad2F4[0x470 - 0x2F4];
    s32 s470;
    u8 pad474[0x610 - 0x474];
    f32 f610;
    u8 pad614[0x15E0 - 0x614];
    u8 *p15E0;
    u8 *p15E4;
    u8 pad15E8[0x15EC - 0x15E8];
    s16 h15EC;
    u8 pad15EE[0x19E4 - 0x15EE];
    u8 b19E4;
    u8 pad19E5[0x1A14 - 0x19E5];
    u8 b1A14;
    u8 pad1A15[0x1A40 - 0x1A15];
    u8 b1A40;
    u8 pad1A41[0x2488 - 0x1A41];
    s16 h2488;
    u8 pad248A[0x24C9 - 0x248A];
    u8 b24C9;
} SwingshotHero;

typedef struct SwingshotVars {
    u8 pad0[0x14];
    SwingshotClawInstance *p14;
    f32 f18;
    f32 f1C;
    f32 f20;
    SwingshotHero *p24;
} SwingshotVars;

typedef struct SwingshotMoby {
    u8 pad0[0x20];
    u8 b20;
    u8 pad21[0x34 - 0x21];
    u8 b34;
    u8 pad35[0x60 - 0x35];
    u8 b60;
    u8 pad61[0x68 - 0x61];
    SwingshotVars *p68;
    u8 pad6C[0xC0 - 0x6C];
    SwingshotRotation m;
} SwingshotMoby;

typedef union Buf_0052AA00 {
    u8 b[8];
    u32 w[2];
} Buf_0052AA00;

typedef union Tmp_0052AA00 {
    vu0_v4 v;
    Buf_0052AA00 buf;
} Tmp_0052AA00;

extern u8 hero_value_decode_table_us[];
extern vu0_v4 swingshot_joint_0_position_us __attribute__((section(".sdata")));
extern f32 swingshot_joint_1_position_us[] __attribute__((section(".sdata")));
extern s32 D_L39_0024AB94;
__asm__(".extern D_L39_0024AB94, 4");

extern void mp_player_find_by_moby(SwingshotMoby *, void *);
extern SwingshotClawInstance *swingshot_claw_spawn(SwingshotMoby *, f32);
extern void reticle_marker_add(s32, SwingshotMoby *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void func_003BDA38(SwingshotMoby *, s32, void *);
extern f32 func_003887C8(void *, void *);
extern f32 func_00388770(void *);
extern void func_00388830(void *, void *, f32);
extern void draw_callback2_add(void (*)(SwingshotMoby *), SwingshotMoby *);
extern void draw_callback_add(void (*)(SwingshotMoby *), SwingshotMoby *);
extern void electric_arc_update(SwingshotMoby *);
extern void hook_gadget_glow_draw_us(SwingshotMoby *);
extern s32 moby_play_sound_mp(s32, s32, SwingshotMoby *);
extern s32 gadget_event_take(void *, s32, s32, s32);
extern s32 func_00388398(void *);
extern void swingshot_cable_draw(SwingshotMoby *);

static __inline__ u32 Dec_0052AA00(u8 *q) {
    Buf_0052AA00 buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

static __inline__ u32 DecQ_0052AA00(u8 *q, Buf_0052AA00 *buf) {
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf->b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf->w[0] ^ (u32)q;
    b = buf->w[1] ^ a;
    buf->w[0] = a;
    buf->w[1] = b;
    return b;
}

void swingshot_update(SwingshotMoby *self) {
    SwingshotVars *obj;
    SwingshotHero *g;
    SwingshotClawFlight *q;
    f32 d;
    s32 n;

    obj = self->p68;
    if (self->b20 == 0) {
        mp_player_find_by_moby(self, (u8 *)obj + 0x24);
    }
    g = obj->p24;
    if ((Dec_0052AA00(&g->b19E4) ^ 1) == 0) {
        g->vt->fn34(g, 0x1D, 1, 0, 1);
    }
    if (obj != 0) {
        q = 0;
        if (obj->p14 == 0) {
            obj->p14 = swingshot_claw_spawn(self, 0.8000000715255737f);
        }
        if (obj->p14 != 0) {
            q = obj->p14->p68;
        }
        if ((Dec_0052AA00(&g->b19E4) ^ 1) == 0 || (Dec_0052AA00(&g->b19E4) ^ 0x1D) == 0) {
            if (g->s2F0 >= 2) {
                if (g->b1A14 != 0) {
                    reticle_marker_add(g->b24C9, self, 0xFF0000FF, 0, 0x24, -1, 4, 1.0f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
                }
                if (g->p15E0 != 0) {
                    u8 *pos = g->p15E0 + 0x10;
                    if (g->b1A14 != 0) {
                        reticle_marker_add(g->b24C9, self, 0xFFFF0000, pos, 0x24, -1, 4, 1.4f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
                    }
                }
            }
        }
        func_003BDA38(self, 0, &swingshot_joint_0_position_us);
        func_003BDA38(self, 1, &swingshot_joint_1_position_us);
        {
        vu0_v4 sv = swingshot_joint_0_position_us;
        Tmp_0052AA00 b;
        vu0_v4 a;
        swingshot_joint_1_position_us[2] -= 0.02f;
        if ((u32)(self->b20 - 2) >= 0x13) {
            if (obj->p14 != 0) {
                func_003BDA38(self, 0, (u8 *)obj->p14 + 0x10);
                obj->p14->m = self->m;
                obj->p14->h34 |= 0x41;
            }
        }
        switch (self->b20) {
        case 0:
        case 1:
            if (self->b60 & 2) {
                self->b20 = 1;
            }
            gadget_event_take(&g->b1A40, 0, 1, 0);
            if ((DecQ_0052AA00(&g->b19E4, &b.buf) ^ 0x2B) == 0 && q != 0 && g->p15E4 != 0) {
                d = func_003887C8(g->p15E4 + 0x10, (u8 *)obj->p14 + 0x10);
                n = g->s470 <= 0x1D ? 5 : 7;
                q->f4 = d / (f32)n;
                obj->f20 = 0.28f;
                obj->f1C = 1.0f;
                obj->f18 = 0;
                moby_play_sound_mp(0, 0, self);
                self->b20 = 9;
            }
            break;
        case 6:
            draw_callback2_add(swingshot_cable_draw, self);
            q->f4 = 1.3333333730697632f;
            self->b20 = 7;
            break;
        case 7: {
            func_003BDA38(self, 0, &a);
            vec_sub_ab(&b.v, &a, (u8 *)obj->p14 + 0x10);
            d = q->f4;
            d += func_00388770(g->b180);
            if (d < func_003887C8((u8 *)obj->p14 + 0x10, &a)) {
                func_00388830(&b.v, &b.v, d);
                vec_add_ba((u8 *)obj->p14 + 0x10, (u8 *)obj->p14 + 0x10, &b.v);
                draw_callback2_add(swingshot_cable_draw, self);
            } else {
                obj->p14->v10 = a;
                self->b20 = 1;
            }
            break;
        }
        case 9: {
            draw_callback2_add(swingshot_cable_draw, self);
            vec_sub_ab(&b.v, g->p15E4 + 0x10, (u8 *)obj->p14 + 0x10);
            if (q->f4 < func_00388770(&b.v)) {
                func_00388830(&b.v, &b.v, q->f4);
                vec_add_ba((u8 *)obj->p14 + 0x10, (u8 *)obj->p14 + 0x10, &b.v);
            } else {
                obj->p14->v10 = *(vu0_v4 *)(g->p15E4 + 0x10);
                self->b20 = 0xB;
                moby_play_sound_mp(1, 0, self);
            }
            break;
        }
        case 10:
            draw_callback2_add(swingshot_cable_draw, self);
            self->b20 = 0xB;
            break;
        case 11:
            draw_callback2_add(swingshot_cable_draw, self);
            obj->f20 *= 0.4000000059604645f;
            obj->f18 += 0.69813168f;
            if (obj->f20 < 0.16800001f) {
                g->h15EC = 1;
                self->b20 = 0xC;
            }
            break;
        case 12:
            if (g->p15E4 != 0) {
                obj->p14->v10 = *(vu0_v4 *)(g->p15E4 + 0x10);
            }
            obj->f20 *= 0.4000000059604645f;
            obj->f18 += 0.69813168f;
            draw_callback2_add(swingshot_cable_draw, self);
            if ((DecQ_0052AA00(&g->b19E4, &b.buf) ^ 0x2B) != 0) {
                self->b20 = 0xD;
            }
            break;
        case 13:
            draw_callback2_add(swingshot_cable_draw, self);
            q->f4 = 1.3333333730697632f;
            self->b20 = 0xE;
            break;
        case 14: {
            func_003BDA38(self, 0, &a);
            vec_sub_ab(&b.v, &a, (u8 *)obj->p14 + 0x10);
            if (q->f4 < func_003887C8((u8 *)obj->p14 + 0x10, &a)) {
                func_00388830(&b.v, &b.v, q->f4);
                vec_add_ba((u8 *)obj->p14 + 0x10, (u8 *)obj->p14 + 0x10, &b.v);
                draw_callback2_add(swingshot_cable_draw, self);
            } else {
                obj->p14->v10 = a;
                self->b20 = 1;
            }
            if ((Dec_0052AA00(&g->b19E4) ^ 0x2B) == 0 && q != 0 && g->p15E4 != 0) {
                q->f4 = func_003887C8(g->p15E4 + 0x10, (u8 *)obj->p14 + 0x10) / 10.0f;
                obj->f18 = 0;
                obj->f20 = 0;
                obj->f1C = 1.0f;
                self->b20 = 9;
            }
            break;
        }
        case 25:
            break;
        case 22:
            if (func_00388398(&D_L39_0024AB94) != 0) {
                g->f610 = 1.0f;
                D_L39_0024AB94 = 7;
                self->b20 = 0x17;
            }
            break;
        }
        }
        electric_arc_update(self);
        if ((self->b34 ^ 1) & 1) {
            if (g != 0) {
                if (g->h2488 == 0) {
                    draw_callback_add(hook_gadget_glow_draw_us, self);
                }
            }
        }
    }
}
/* localdecomp:end func_L39_0052A498 */
