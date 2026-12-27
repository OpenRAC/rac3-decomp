#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L39_00670488 */
__asm__(".extern D_L39_00240760, 16");


typedef struct Net_00672DD8 {
    u8 pad0[0x568];
    s32 unk_568;
} Net_00672DD8;

typedef struct GadgetEventHero {
    u8 pad0[0x450];
    HeroGadgetSlot slots[8];
    u8 pad6D0[0x1A14 - 0x6D0];
    u8 unk_1A14;
    u8 pad1A15[0x2534 - 0x1A15];
    Net_00672DD8 *unk_2534;
    u8 pad2538[0x2544 - 0x2538];
    u8 unk_2544;
} GadgetEventHero;

typedef struct GadgetEventQueue {
    u8 pad0[0x40];
    GadgetEvent evt[10];
    u8 counter;
    u8 pad361[3];
    GadgetEvent *unk_364;
    GadgetEventHero *unk_368;
} GadgetEventQueue;


extern struct MpNetworkState mp_network_state_us;
extern MpWeaponRow D_L39_0049C950_00670488[];
extern s32 mp_app_channel_14_us;
extern s32 hero_weapon_upgraded_mp_us(u8 *, s32);
extern void dme_send_app_us(s32, s32, s32, s32, s32, void *);

/* Queues an event in the owner's table of ten (when fewer than ten are used): fills its time, id,
 * slot and sub-record, lets the object's handler adjust it, sends it, and links it into the
 * time-sorted list. */
void gadget_event_add_us(GadgetEventQueue *g, u8 a1, s32 a2, s16 a3, u8 a4, GadgetEventData *a5) {
    GadgetEventData s;
    GadgetEvent *e;
    GadgetEvent *p;
    s16 h;
    s32 i;
    s32 none;

    if (g->counter < 10) {
        for (i = 0, none = -1; i < 10; i++) {
            if (g->evt[i].slot != 0xFF) {
                continue;
            }
            e = &g->evt[i];
            e->time = (a2 == none) ? mp_network_state_us.time + (s32)((f32)g->unk_368->unk_2534->unk_568 * 16.6666667f) : a2;
            if (a3 == none) {
                e->gadget_id = g->unk_368->slots[a4].gadget_id;
            } else {
                e->gadget_id = a3;
            }
            e->slot = a4;
            e->type = a1;
            e->next = 0;
            if (g->unk_368->unk_1A14 != 0) {
                s.gadget_id = e->gadget_id;
                s.time = e->time;
                s.type = a1;
                s.unk_02 = g->unk_368->unk_2544;
                s.unk_08 = 0xFFFFFFFF;
                h = e->gadget_id;
                if ((hero_weapon_upgraded_mp_us((u8 *)g->unk_368, h) ? &D_L39_0049C950_00670488[D_L39_0049C950_00670488[h].unk_21] : &D_L39_0049C950_00670488[h])->unk_70 != 0) {
                    h = e->gadget_id;
                    if ((hero_weapon_upgraded_mp_us((u8 *)g->unk_368, h) ? &D_L39_0049C950_00670488[D_L39_0049C950_00670488[h].unk_21] : &D_L39_0049C950_00670488[h])->unk_04 == g->unk_368->slots[a4].o->unk_AA) {
                        h = e->gadget_id;
                        (hero_weapon_upgraded_mp_us((u8 *)g->unk_368, h) ? &D_L39_0049C950_00670488[D_L39_0049C950_00670488[h].unk_21] : &D_L39_0049C950_00670488[h])->unk_70(g->unk_368->slots[a4].o, &s);
                        e->time = s.time;
                    }
                }
                e->sub = s;
                if (e->time != none) {
                    if (mp_network_state_us.offline == 0) {
                        dme_send_app_us(mp_network_state_us.reliable | 0x80, mp_network_state_us.connection, -1, mp_app_channel_14_us, 0x24, &s);
                    }
                } else {
                    e->time = mp_network_state_us.time;
                    e->sub.time = mp_network_state_us.time;
                }
            } else if (a5 != 0) {
                e->sub = *a5;
            }
            p = g->unk_364;
            while (p != 0 && p->next != 0 && p->next->time < e->time) {
                p = p->next;
            }
            if (p == 0) {
                g->unk_364 = e;
            } else {
                p->next = e;
            }
            g->counter++;
            break;
        }
    }
}
/* localdecomp:end func_L39_00670488 */
