#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L40_003F1AD0 (src/levels/shared/L40_003F19E0.c). */
#include "common.h"


/* localdecomp:start func_L40_003F1628 */
#include "vu0.h"
typedef struct { f32 f0; s16 h4; u8 pad6[0x1A]; } NetUnitHealth;
typedef struct {
    NetUnitHealth *p0;
    u8 pad4[0x1C];
    u8 *w20;
    u8 pad24[0xC];
    f32 f30;
    u8 pad34[0x12C];
    u8 b160[7];
    u8 b167;
    u8 pad168[0x154];
    s32 w2BC;
    s32 w2C0;
} NetUnitVars;
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 pad21[0x47];
    NetUnitVars *p68;
    u8 pad6C[0x3E];
    s16 hAA;
} NetUnitMoby;
typedef struct {
    u8 pad0[0x10];
    u8 b10;
    u8 pad11[0x33];
    s32 w44;
    u8 b48;
    u8 pad49[0xF];
    f32 f58;
    u8 pad5C[0x14];
    s16 h70;
    u8 pad72[5];
    u8 b77;
    u8 pad78[0x30];
    f32 fA8;
} NetUnitClass;
typedef struct {
    u8 pad0[0x20];
    u8 *w20;
    u8 pad24[8];
    f32 f2C;
} NetUnitHit;
typedef struct { u8 pad0[0x1C]; s32 (*fn1C)(void *, s32); } UnitIfaceVtable;
typedef struct { u8 pad0[0x14]; UnitIfaceVtable *p14; } UnitIface;
typedef struct { u8 pad0[4]; UnitIface *(*fn4)(void *); } UnitIfaceSource;

extern u8 *moby_array_base_us;
extern s32 frame_counter_l40_us;
__asm__(".extern D_L40_002485DC, 4");
__asm__(".extern D_L40_002412AC, 16");
extern void moby_colour_pulse_update_us(void *);
extern void net_msg_send_destroy_us(void *);
extern NetUnitHit *damage_queue_get(void *, s32, s32);
extern s32 func_003883C8(void *);
extern UnitIfaceSource *moby_class_interface(void *);
extern void func_003BF4F8(void *, void *);
extern f32 moby_hit_damage_us(void *, void *);
extern s32 moby_guber_kind(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_bangles_break_by_health_us(void *, void *, void *);

s32 unit_take_damage_common(NetUnitMoby *a, NetUnitClass *b, void *c, s32 unused, s32 d) {
    NetUnitVars *s;
    NetUnitHealth *p;
    u8 *w20;
    NetUnitHit *t;
    u8 *obj;
    f32 dist;
    f32 f2;
    UnitIface *r;

    s = a->p68;
    p = s->p0;
    w20 = s->w20;
    moby_colour_pulse_update_us(a);
    if (s->f30 <= 0.0f) {
        s->w2BC = s->w2BC + 1;
    }
    if (s->w2BC >= 0xC9 && a->b20 != 0x1C) {
        net_msg_send_destroy_us(c);
    }
    if (d != 0) {
        t = damage_queue_get(a, 1, 0);
    } else {
        t = damage_queue_get(a, 0x10000, 0);
    }
    if (func_003883C8((u8 *)p + 6) == 0) {
        t = 0;
    }
    if (t != 0) {
        obj = t->w20;
        if (obj != 0 && *(s16 *)(obj + 0xAA) == 0x1849 && *(u8 **)(obj + 0x68) != 0) {
            if (*(s32 *)(*(u8 **)(obj + 0x68) + 0x2C) == s->w2C0) {
                t = 0;
            }
        }
    }
    if (t != 0) {
        obj = t->w20;
        if (obj != 0) {
            u8 *q = obj;
            while (*(u8 **)(q + 0xB8) != 0) {
                q = *(u8 **)(q + 0xB8);
            }
            r = moby_class_interface(q)->fn4(q);
            if (r != 0) {
                if (r->p14->fn1C(r, s->w2C0) != 0) {
                    t = 0;
                    *(u8 *)((u8 *)a + 0xA8) = 0xFF;
                }
            }
        }
        if (t != 0) {
            s->b167 = 0xC8;
            func_003BF4F8(a, s->b160);
            f2 = t->f2C;
            if (b->fA8 != 0.0f) {
                if (t->w20 == 0 || a->hAA != *(s16 *)(t->w20 + 0xAA)) {
                    goto after;
                }
                t->f2C = f2 * b->fA8;
            }
        }
    }
after:
    dist = moby_hit_damage_us(a, t);
    *(u8 *)((u8 *)a + 0xA8) = 0xFF;
    p->f0 = p->f0 - dist;
    if (s->f30 <= 0.0f) {
        if (moby_guber_kind(a) != 0 && a->b20 != b->b10) {
            moby_set_state(a, b->b10, b->b48);
            goto tail;
        }
    }
    if (t != 0) {
        if (s->f30 * 0.01f < dist && a->b20 != 0x16) {
            moby_set_state(a, 0x16, -1);
        }
    }
tail:
    if (w20 != 0) {
        moby_bangles_break_by_health_us(a, (void *)w20, p);
    }
    if (dist != 0.0f) {
        b->h70 = -1;
        if (t != 0 && t->w20 != 0) {
            b->h70 = (t->w20 - moby_array_base_us) >> 8;
        }
        {
            s32 x;
            if ((f32)p->h4 * b->f58 <= 0.0f) {
                x = 0x5A;
            } else {
                x = 0x12C;
            }
            if (b->b77 || (x) < abs_asm(frame_counter_l40_us - b->w44)) return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L40_003F1628 */
