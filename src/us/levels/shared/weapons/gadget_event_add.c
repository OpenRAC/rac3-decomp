#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00672DD8 (src/levels/shared/L39_00672828.c) */
/* localdecomp:start func_L39_00670488 */
__asm__(".extern D_L39_00240760, 16");

typedef struct GadgetEventData {
    s16 h0;
    u8 b2;
    u8 b3;
    s32 w4;
    u32 w8;
    u8 padC[0x24 - 0xC];
} GadgetEventData;

typedef struct GadgetEvent {
    s16 h0;
    u8 b2;
    u8 b3;
    s32 w4;
    u8 pad8[0x20 - 8];
    struct GadgetEvent *next;
    GadgetEventData sub;
    u8 pad48[0x50 - 0x48];
} GadgetEvent;

typedef struct Obj_00672DD8 {
    u8 pad0[0xAA];
    s16 hAA;
} Obj_00672DD8;

typedef struct HeroGadgetSlot {
    Obj_00672DD8 *o;
    u8 pad4[0x28 - 4];
    u16 h28;
    u8 pad2A[0x50 - 0x2A];
} HeroGadgetSlot;

typedef struct Net_00672DD8 {
    u8 pad0[0x568];
    s32 w568;
} Net_00672DD8;

typedef struct GadgetEventHero {
    u8 pad0[0x450];
    HeroGadgetSlot slots[8];
    u8 pad6D0[0x1A14 - 0x6D0];
    u8 b1A14;
    u8 pad1A15[0x2534 - 0x1A15];
    Net_00672DD8 *p2534;
    u8 pad2538[0x2544 - 0x2538];
    u8 b2544;
} GadgetEventHero;

typedef struct GadgetEventQueue {
    u8 pad0[0x40];
    GadgetEvent evt[10];
    u8 b360;
    u8 pad361[3];
    GadgetEvent *p364;
    GadgetEventHero *p368;
} GadgetEventQueue;

typedef struct MpWeaponRow {
    u8 pad0[4];
    s16 h4;
    u8 pad6[0x21 - 6];
    s8 b21;
    u8 pad22[0x70 - 0x22];
    void (*f70)(Obj_00672DD8 *, GadgetEventData *);
    u8 pad74[0x80 - 0x74];
} MpWeaponRow;

typedef struct Mgr_00672DD8 {
    u8 pad0[4];
    s32 w4;
    u8 pad8[0x128 - 8];
    s32 w128;
    u8 pad12C[0x170 - 0x12C];
    s32 w170;
    u8 pad174[0x7D4 - 0x174];
    u8 b7D4;
} Mgr_00672DD8;

extern Mgr_00672DD8 mp_network_state_us;
extern MpWeaponRow D_L39_0049C950_00670488[];
extern s32 mp_app_channel_14_us;
extern s32 hero_weapon_upgraded_mp(u8 *, s32);
extern void func_0014AD08(s32, s32, s32, s32, s32, void *);

/* Queues an event in the owner's table of ten (when fewer than ten are used): fills its time, id,
 * slot and sub-record, lets the object's handler adjust it, sends it, and links it into the
 * time-sorted list. */
void gadget_event_add(GadgetEventQueue *g, u8 a1, s32 a2, s16 a3, u8 a4, GadgetEventData *a5) {
    GadgetEventData s;
    GadgetEvent *e;
    GadgetEvent *p;
    s16 h;
    s32 i;
    s32 none;

    if (g->b360 < 10) {
        for (i = 0, none = -1; i < 10; i++) {
            if (g->evt[i].b2 != 0xFF) {
                continue;
            }
            e = &g->evt[i];
            e->w4 = (a2 == none) ? mp_network_state_us.w128 + (s32)((f32)g->p368->p2534->w568 * 16.6666667f) : a2;
            if (a3 == none) {
                e->h0 = g->p368->slots[a4].h28;
            } else {
                e->h0 = a3;
            }
            e->b2 = a4;
            e->b3 = a1;
            e->next = 0;
            if (g->p368->b1A14 != 0) {
                s.h0 = e->h0;
                s.w4 = e->w4;
                s.b3 = a1;
                s.b2 = g->p368->b2544;
                s.w8 = 0xFFFFFFFF;
                h = e->h0;
                if ((hero_weapon_upgraded_mp((u8 *)g->p368, h) ? &D_L39_0049C950_00670488[D_L39_0049C950_00670488[h].b21] : &D_L39_0049C950_00670488[h])->f70 != 0) {
                    h = e->h0;
                    if ((hero_weapon_upgraded_mp((u8 *)g->p368, h) ? &D_L39_0049C950_00670488[D_L39_0049C950_00670488[h].b21] : &D_L39_0049C950_00670488[h])->h4 == g->p368->slots[a4].o->hAA) {
                        h = e->h0;
                        (hero_weapon_upgraded_mp((u8 *)g->p368, h) ? &D_L39_0049C950_00670488[D_L39_0049C950_00670488[h].b21] : &D_L39_0049C950_00670488[h])->f70(g->p368->slots[a4].o, &s);
                        e->w4 = s.w4;
                    }
                }
                e->sub = s;
                if (e->w4 != none) {
                    if (mp_network_state_us.w170 == 0) {
                        func_0014AD08(mp_network_state_us.b7D4 | 0x80, mp_network_state_us.w4, -1, mp_app_channel_14_us, 0x24, &s);
                    }
                } else {
                    e->w4 = mp_network_state_us.w128;
                    e->sub.w4 = mp_network_state_us.w128;
                }
            } else if (a5 != 0) {
                e->sub = *a5;
            }
            p = g->p364;
            while (p != 0 && p->next != 0 && p->next->w4 < e->w4) {
                p = p->next;
            }
            if (p == 0) {
                g->p364 = e;
            } else {
                p->next = e;
            }
            g->b360++;
            break;
        }
    }
}
/* localdecomp:end func_L39_00670488 */
