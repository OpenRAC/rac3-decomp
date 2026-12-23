#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/weapon_override_int.h"

/* localdecomp:start func_L39_00672828 */
#include "vu0.h"

typedef struct Ent_00672828 {
    u8 pad0[4];
    s16 h4;
    u8 pad6[0x80 - 6];
} Ent_00672828;
extern Ent_00672828 mp_weapon_table_00672828[];

/* Applies an override to a weapon's integer stat: subtracts the weapon's class ID from v and
   stores the result if it is positive and either lower than the current value or within half of
   it. */
void weapon_override_int(s32 weapon_id, s16 *stat, s16 encoded) {
    Ent_00672828 *weapon = &mp_weapon_table_00672828[weapon_id];
    s32 current;
    s32 half;
    s32 difference;
    s32 class_id;
    class_id = weapon->h4;
    encoded = encoded - class_id;
    current = *stat;
    difference = abs_asm(current - encoded);
    half = current / 2;
    if (encoded > 0 && (encoded < current || difference < half)) {
        *stat = encoded;
    }
}
/* localdecomp:end func_L39_00672828 */

/* localdecomp:start func_L39_00672898 */
/* LOG
best 2 diff: abs.s lands in the bc1f delay slot; retail has it before bc1tl with the mov.s in the likely slot.
tried: if/ternary max(5,lim), operand order, abs before/after the max, abs inline in the condition, pointer e (fixed the addu regs), ee29check.
retail's abs.s is probably the original's fabs_asm (inline asm), forbidden now.
*/
#include "vu0.h"

typedef struct Ent_00672898 {
    u8 pad0[4];
    s16 h4;
    u8 pad6[0x80 - 6];
} Ent_00672898;
extern Ent_00672898 mp_weapon_table_00672898[];

/* Applies an override to a weapon's float stat: subtracts the weapon's class ID from x and
   stores the result if it is positive and either lower than *p or within the larger of 5 and
   half of it. */
void weapon_override_float(s32 weapon_id, f32 value, f32 *stat) {
    f32 current = *stat;
    f32 half = current * 0.5f;
    f32 difference, slack;
    Ent_00672898 *weapon = &mp_weapon_table_00672898[weapon_id];
    value = value - (f32)weapon->h4;
    difference = fabs_asm(current - value);
    slack = 5.0f < half ? half : 5.0f;
    if (value > 0.0f && (value < current || difference < slack)) *stat = value;
}
/* localdecomp:end func_L39_00672898 */

/* localdecomp:start func_L39_00672930 */
#include "vu0.h"

/* Like the weapon float override for a single global: subtracts n from x and stores it in *p if
   positive and either lower or within the larger of 6 and half the current value. */
void tuning_override_float(f32 *stat, s32 key, f32 value) {
    f32 current, half, slack, difference;
    value -= (f32)key;
    current = *stat;
    half = current * 0.5f;
    difference = fabs_asm(current - value);
    slack = (6.0f < half) ? half : 6.0f;
    if (0.0f < value && (value < current || difference < slack)) *stat = value;
}
/* localdecomp:end func_L39_00672930 */

/* localdecomp:start func_L39_006729B0 */
typedef struct MpWeaponTuning {
    s16 h0[25];
    u8 pad32[2];
    f32 f34[25];
    u8 pad98[0x160 - 0x98];
    f32 f160[25];
    f32 f1C4;
    f32 f1C8;
    f32 f1CC;
    f32 f1D0;
    f32 f1D4;
    s32 w1D8;
} MpWeaponTuning;

typedef struct MpWeaponStatRow {
    u8 pad0[0x1E];
    s16 h1E;
    u8 pad20[4];
    f32 f24;
    f32 f28;
    u8 pad2C[4];
    f32 f30[2];
    u8 pad38[0x80 - 0x38];
} MpWeaponStatRow;

extern MpWeaponTuning mp_weapon_tuning;
extern MpWeaponStatRow mp_weapon_table_006729B0[];
extern f32 D_001A6E28[] __attribute__((section(".sdata")));
extern f32 D_001A6E8C[] __attribute__((section(".sdata")));
extern f32 vehicle_type0_bolt_damage;
extern f32 vehicle_type0_turret_bolt_damage;
extern f32 hover_vehicle_missile_damage;
extern f32 hover_vehicle_bomb_damage;
extern f32 vehicle_type2_bolt_damage;

extern s32 mp_tuning_checksum(void);
extern void weapon_override_int(s32, s16 *, s16);
extern void weapon_override_float(s32, f32, f32 *);
extern void tuning_override_float(f32 *, s32, f32);

/* If the tuning block's checksum is correct, applies its overrides to the 25 weapon table
   entries and five global values. */
void mp_tuning_apply(void) {
    s32 i;

    if (mp_tuning_checksum() == mp_weapon_tuning.w1D8) {
        for (i = 0; i < 25; i++) {
            if (mp_weapon_tuning.h0[i] > 0) {
                weapon_override_int(i, &mp_weapon_table_006729B0[i].h1E, mp_weapon_tuning.h0[i]);
            }
            if (mp_weapon_tuning.f34[i] > 0.0f) {
                weapon_override_float(i, mp_weapon_tuning.f34[i], &mp_weapon_table_006729B0[i].f24);
            }
            if (D_001A6E28[i] > 0.0f) {
                weapon_override_float(i, D_001A6E28[i], &mp_weapon_table_006729B0[i].f28);
            }
            if (D_001A6E8C[i] > 0.0f) {
                weapon_override_float(i, D_001A6E8C[i], &mp_weapon_table_006729B0[i].f30[0]);
            }
            if (mp_weapon_tuning.f160[i] > 0.0f) {
                weapon_override_float(i, mp_weapon_tuning.f160[i], &mp_weapon_table_006729B0[i].f30[1]);
            }
        }
        if (mp_weapon_tuning.f1C4 > 0.0f) {
            tuning_override_float(&vehicle_type0_bolt_damage, 0x107C, mp_weapon_tuning.f1C4);
        }
        if (mp_weapon_tuning.f1C8 > 0.0f) {
            tuning_override_float(&vehicle_type0_turret_bolt_damage, 0x107C, mp_weapon_tuning.f1C8);
        }
        if (mp_weapon_tuning.f1CC > 0.0f) {
            tuning_override_float(&hover_vehicle_missile_damage, 0x107E, mp_weapon_tuning.f1CC);
        }
        if (mp_weapon_tuning.f1D0 > 0.0f) {
            tuning_override_float(&hover_vehicle_bomb_damage, 0x107E, mp_weapon_tuning.f1D0);
        }
        if (mp_weapon_tuning.f1D4 > 0.0f) {
            tuning_override_float(&vehicle_type2_bolt_damage, 0x10C2, mp_weapon_tuning.f1D4);
        }
    }
}
/* localdecomp:end func_L39_006729B0 */

/* localdecomp:start func_L39_00672C00 */
/* Resets a hero's gadget event queue: stores the hero, marks all ten records free and clears the
   flag at +0x36C. */
void gadget_events_init(u8 *queue, s32 ratchet) {
    s32 i;
    s32 free_mark = 255;
    *(s32 *)(queue + 872) = ratchet;
    for (i = 9; i >= 0; i--) queue[66 + i * 80] = free_mark;
    *(s16 *)(queue + 876) = 0;
}
/* localdecomp:end func_L39_00672C00 */

/* localdecomp:start func_L39_00672C30 */
typedef struct G_00672C30 {
    u8 pad0[4];
    s32 w4;
    u8 pad8[0x128 - 8];
    s32 w128;
    u8 pad12C[0x170 - 0x12C];
    s32 w170;
    u8 pad174[0x7D4 - 0x174];
    u8 b7D4;
} G_00672C30;

typedef struct Msg_00672C30 {
    u8 pad0[0xC];
    s32 wC;
    s32 w10;
    s32 w14;
    s32 w18;
    u8 b1C;
} Msg_00672C30;

typedef struct Ent_00672C30 {
    u8 pad0[2];
    u8 b2;
    u8 b3;
    s32 w4;
    u8 pad8[0x20 - 8];
    struct Ent_00672C30 *p20;
} Ent_00672C30;

typedef struct Pl_00672C30 {
    u8 pad0[0x2544];
    s32 w2544;
} Pl_00672C30;

typedef struct Me_00672C30 {
    u8 pad0[0x360];
    u8 b360;
    u8 pad361[3];
    Ent_00672C30 *p364;
    Pl_00672C30 *p368;
    s16 h36C;
    s16 h36E;
    s16 h370[2];
} Me_00672C30;

extern G_00672C30 mp_network_state_00672C30;
extern s32 mp_app_channel_1;
extern void dme_send_app(s32, s32, s32, s32, s32, void *);

/* Per-frame update of a gadget event queue: sends messages for the pending IDs at +0x370, times
   out the flag at +0x36C and drops the first event once it has been handled or is 6000 clock
   units old. */
void gadget_events_update(Me_00672C30 *queue) {
    Msg_00672C30 msg;
    s32 i;
    s32 done;
    s16 *pending = queue->h370;
    Ent_00672C30 *event;

    for (i = 1; i >= 0; i--, pending++) {
        if (*pending != -1) {
            msg.b1C = 13;
            msg.w18 = (queue->p368->w2544 << 16) | *pending;
            msg.w10 = 16;
            msg.wC = mp_network_state_00672C30.w128;
            msg.w14 = 0;
            if (mp_network_state_00672C30.w170 == 0) {
                dme_send_app(mp_network_state_00672C30.b7D4 | 0x40, mp_network_state_00672C30.w4, -1, mp_app_channel_1, 0x20, &msg);
            }
            *pending = -1;
        }
    }
    if (*(u8 *)((u8 *)queue->p368 + 0x458) == 0) {
        queue->h36E++;
    } else {
        queue->h36E = 0;
    }
    if (queue->h36C != 0) {
        if (queue->h36E >= 0x3D) {
            queue->h36C = 0;
        }
    }
    event = queue->p364;
    if (event != 0) {
        if (mp_network_state_00672C30.w128 < event->w4) return;
        switch (event->b3) {
        case 1:
            queue->h36C = 1;
            queue->h36E = 0;
            done = 1;
            break;
        case 2:
            queue->h36C = 0;
            queue->h36E = 0;
            done = 1;
            break;
        default:
            done = mp_network_state_00672C30.w128 > queue->p364->w4 + 0x1770;
            break;
        }
        if (done) {
            queue->p364->b2 = 0xFF;
            queue->p364 = queue->p364->p20;
            queue->b360--;
        }
    }
}
/* localdecomp:end func_L39_00672C30 */

/* localdecomp:start func_L39_00672DD8 */
__asm__(".extern D_L39_002405E0, 16");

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

extern Mgr_00672DD8 mp_network_state;
extern MpWeaponRow mp_weapon_table_00672DD8[];
extern s32 mp_app_channel_14;
extern s32 hero_weapon_upgraded_mp(u8 *, s32);
extern void dme_send_app(s32, s32, s32, s32, s32, void *);

/* Adds a gadget event to the hero's queue in time order. A local hero's event is completed by
   the weapon's handler and sent to the other consoles; otherwise the given data is copied. */
void gadget_event_add(GadgetEventQueue *queue, u8 type, s32 time, s16 gadget_id, u8 slot, GadgetEventData *data) {
    GadgetEventData msg;
    GadgetEvent *event;
    GadgetEvent *prev;
    s16 h;
    s32 i;
    s32 none;

    if (queue->b360 < 10) {
        for (i = 0, none = -1; i < 10; i++) {
            if (queue->evt[i].b2 != 0xFF) {
                continue;
            }
            event = &queue->evt[i];
            event->w4 = (time == none) ? mp_network_state.w128 + (s32)((f32)queue->p368->p2534->w568 * 20.0f) : time;
            if (gadget_id == none) {
                event->h0 = queue->p368->slots[slot].h28;
            } else {
                event->h0 = gadget_id;
            }
            event->b2 = slot;
            event->b3 = type;
            event->next = 0;
            if (queue->p368->b1A14 != 0) {
                msg.h0 = event->h0;
                msg.w4 = event->w4;
                msg.b3 = type;
                msg.b2 = queue->p368->b2544;
                msg.w8 = 0xFFFFFFFF;
                h = event->h0;
                if ((hero_weapon_upgraded_mp((u8 *)queue->p368, h) ? &mp_weapon_table_00672DD8[mp_weapon_table_00672DD8[h].b21] : &mp_weapon_table_00672DD8[h])->f70 != 0) {
                    h = event->h0;
                    if ((hero_weapon_upgraded_mp((u8 *)queue->p368, h) ? &mp_weapon_table_00672DD8[mp_weapon_table_00672DD8[h].b21] : &mp_weapon_table_00672DD8[h])->h4 == queue->p368->slots[slot].o->hAA) {
                        h = event->h0;
                        (hero_weapon_upgraded_mp((u8 *)queue->p368, h) ? &mp_weapon_table_00672DD8[mp_weapon_table_00672DD8[h].b21] : &mp_weapon_table_00672DD8[h])->f70(queue->p368->slots[slot].o, &msg);
                        event->w4 = msg.w4;
                    }
                }
                event->sub = msg;
                if (event->w4 != none) {
                    if (mp_network_state.w170 == 0) {
                        dme_send_app(mp_network_state.b7D4 | 0x80, mp_network_state.w4, -1, mp_app_channel_14, 0x24, &msg);
                    }
                } else {
                    event->w4 = mp_network_state.w128;
                    event->sub.w4 = mp_network_state.w128;
                }
            } else if (data != 0) {
                event->sub = *data;
            }
            prev = queue->p364;
            while (prev != 0 && prev->next != 0 && prev->next->w4 < event->w4) {
                prev = prev->next;
            }
            if (prev == 0) {
                queue->p364 = event;
            } else {
                prev->next = event;
            }
            queue->b360++;
            break;
        }
    }
}
/* localdecomp:end func_L39_00672DD8 */

/* localdecomp:start func_L39_00673160 */
typedef struct Ent_00673160 {
    s16 h0;
    u8 b2;
    u8 b3;
    s32 w4;
    u8 pad8[0x2C - 8];
    u8 b2C;
    u8 b2D;
    u8 pad2E[0x50 - 0x2E];
} Ent_00673160;

typedef struct Lst_00673160 {
    u8 pad0[0x20];
    struct Lst_00673160 *next;
} Lst_00673160;

typedef struct Net_00673160 {
    u8 pad0[0xC31];
    u8 bC31;
    u8 padC32[2];
    s32 wC34;
} Net_00673160;

typedef struct G_00673160 {
    u8 pad0[0x1A14];
    u8 b1A14;
    u8 pad1A15[0x2558 - 0x1A15];
    Net_00673160 *p2558;
} G_00673160;

typedef struct Ctx_00673160 {
    u8 pad0[0x364];
    Ent_00673160 *p364;
    G_00673160 *p368;
} Ctx_00673160;

extern s32 net_time[];
extern void copy_memory_aligned(void *, void *, s32);

/* Looks up the first queued event for a slot (only types with bits 0xC when a2 is set) without
   removing it. If it is due and still matches the slot's gadget, copies it to a3 and returns its
   type, else 0. */
s32 gadget_event_peek(void *queue_ptr, s32 slot, s32 urgent_only, s32 out) {
    Ctx_00673160 *queue = queue_ptr;
    u8 slot_id = slot;
    Ent_00673160 *event;
    s32 gadget_id;

    if (queue->p364 == 0) return 0;
    event = queue->p364;
    while (event->b2 != slot_id || (urgent_only != 0 && (event->b3 & 0xC) == 0)) {
        event = *(Ent_00673160 **)((u8 *)event + 0x20);
        if (event == 0) return 0;
    }
    if (event == 0 || net_time[0] < event->w4) return 0;
    if (queue->p368->b1A14 == 0) {
        gadget_id = event->h0;
        if (gadget_id == 6 || gadget_id == 12) {
            s32 seq = event->b2D;
            s32 subframe = event->b2C;
            if ((queue->p368->p2558->wC34 < seq && seq - queue->p368->p2558->wC34 < 100) ||
                (seq < queue->p368->p2558->wC34 && seq + 256 - queue->p368->p2558->wC34 < 100)) {
                return 0;
            }
            if (queue->p368->p2558->wC34 == seq && subframe < queue->p368->p2558->bC31) return 0;
        }
    }
    if (*(s32 *)((u8 *)queue->p368 + 0x478 + slot_id * 0x50) != event->h0) return 0;
    if (out != 0) {
        copy_memory_aligned((void *)out, event, 0x50);
        *(u8 *)(out + 2) = slot_id;
    }
    return event->b3;
}
/* localdecomp:end func_L39_00673160 */

/* localdecomp:start func_L39_006732D0 */
typedef struct Ent_006732D0 {
    s16 h0;
    u8 b2;
    u8 b3;
    s32 w4;
    u8 pad8[0x2C - 8];
    u8 b2C;
    u8 b2D;
    u8 pad2E[0x50 - 0x2E];
} Ent_006732D0;

typedef struct Lst_006732D0 {
    u8 pad0[0x20];
    struct Lst_006732D0 *next;
} Lst_006732D0;

typedef struct Net_006732D0 {
    u8 pad0[0xC31];
    u8 bC31;
    u8 padC32[2];
    s32 wC34;
} Net_006732D0;

typedef struct Slot_006732D0 {
    u8 pad0[0x28];
    s32 w28;
    u8 pad2C[0x50 - 0x2C];
} Slot_006732D0;

typedef struct G_006732D0 {
    u8 pad0[0x450];
    Slot_006732D0 slots[8];
    u8 pad6D0[0x1A14 - 0x6D0];
    u8 b1A14;
    u8 pad1A15[0x2558 - 0x1A15];
    Net_006732D0 *p2558;
} G_006732D0;

typedef struct Ctx_006732D0 {
    u8 pad0[0x360];
    u8 b360;
    u8 pad361[3];
    Ent_006732D0 *p364;
    G_006732D0 *p368;
} Ctx_006732D0;

extern s32 net_time[];
extern void copy_memory_aligned(void *, void *, s32);
extern void hero_ammo_use_mp(void *, s32, s32);

/* Like the peek, but also removes the event from the queue; on another console's hero, a type 8
   event spends one round of the gadget's ammo. */
s32 gadget_event_take(void *queue_ptr, s32 slot, s32 urgent_only, s32 out) {
    Ctx_006732D0 *queue = queue_ptr;
    u8 slot_id = slot;
    Ent_006732D0 *event;
    Ent_006732D0 *prev;
    s32 gadget_id;

    if (queue->p364 == 0) return 0;
    event = queue->p364;
    prev = 0;
    while (event->b2 != slot_id || (urgent_only != 0 && (event->b3 & 0xC) == 0)) {
        prev = event;
        event = *(Ent_006732D0 **)((u8 *)event + 0x20);
        if (event == 0) return 0;
    }
    if (event == 0 || net_time[0] < event->w4) return 0;
    if (queue->p368->b1A14 == 0) {
        gadget_id = event->h0;
        if (gadget_id == 6 || gadget_id == 12) {
            s32 seq = event->b2D;
            s32 subframe = event->b2C;
            if ((queue->p368->p2558->wC34 < seq && seq - queue->p368->p2558->wC34 < 100) ||
                (seq < queue->p368->p2558->wC34 && seq + 256 - queue->p368->p2558->wC34 < 100)) {
                return 0;
            }
            if (queue->p368->p2558->wC34 == seq && subframe < queue->p368->p2558->bC31) return 0;
        }
    }
    if (prev != 0) {
        *(Ent_006732D0 **)((u8 *)prev + 0x20) = *(Ent_006732D0 **)((u8 *)event + 0x20);
    } else {
        queue->p364 = *(Ent_006732D0 **)((u8 *)event + 0x20);
    }
    queue->b360--;
    event->b2 = 0xFF;
    if (queue->p368->b1A14 == 0) {
        if (event->b3 == 8) {
            hero_ammo_use_mp(queue->p368, event->h0, 1);
        }
    }
    if (queue->p368->slots[slot_id].w28 != event->h0) return 0;
    if (out != 0) {
        copy_memory_aligned((void *)out, event, 0x50);
        *(u8 *)(out + 2) = slot_id;
    }
    return event->b3;
}
/* localdecomp:end func_L39_006732D0 */

/* localdecomp:start func_L39_00673498 */
typedef union Buf_00673498 {
    u8 b[8];
    u32 w[2];
} Buf_00673498;

typedef struct Ctx_00673498 {
    u8 pad0[0x368];
    u8 *p368;
    s16 h36C;
} Ctx_00673498;

extern u8 hero_value_decode_table[];

/* Reads the scrambled 32-bit value whose seed byte is at q; 0 when it was never set. */
static __inline__ u32 Dec32_00673498(u8 *cell) {
    Buf_00673498 plain;
    u32 low;
    u32 high;
    s32 seed;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *dst;

    if (*cell == 0) {
        return 0;
    }
    seed = *cell;
    rotation = ((u32)cell - seed) & 7;
    column = seed + 1;
    dst = plain.b;
    for (i = 0; i < 40; i += 5) {
        *dst++ = hero_value_decode_table[column + ((rotation + i) & 7) * 255];
    }
    low = plain.w[0] ^ (u32)cell;
    high = plain.w[1] ^ low;
    plain.w[0] = low;
    plain.w[1] = high;
    return high;
}

/* Returns whether the scrambled value at q equals v. */
static __inline__ s32 DecEq_00673498(u8 *cell, s32 value) {
    return Dec32_00673498(cell) == value;
}

/* Raises the caller's flag when the test did not hold. */
static __inline__ void SetIfNot_00673498(s32 held, s32 *flag) {
    if (!held) {
        *flag = 1;
    }
}

/* Returns 1 when the flag at +0x36C is set and the hero's scrambled value at +0x19E6 is not
   0x14. */
s32 gadget_event_firing_active(Ctx_00673498 *queue) {
    s32 result = 0;

    if (queue->h36C != 0) {
        SetIfNot_00673498(DecEq_00673498(queue->p368 + 0x19E6, 0x14), &result);
    }
    return result;
}
/* localdecomp:end func_L39_00673498 */

/* localdecomp:start func_L39_00673540 */
typedef union Buf_00673540 {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} Buf_00673540;

typedef struct Rec_00673540 {
    u8 b0;
    u8 pad1[0x11];
    u8 a12[0x10];
    u8 pad22[0x368 - 0x22];
    void *p368;
} Rec_00673540;

typedef struct Ent_00673540 {
    u8 pad0[0x1E];
    s16 h1E;
    u8 pad20[0x80 - 0x20];
} Ent_00673540;

extern u8 hero_weapon_bits_decode_table[];
extern u8 hero_weapon_bits_spare_handle[];
extern u32 mp_menu_frame_count;
extern Ent_00673540 mp_weapon_table_00673540[];

extern s32 mp_profile_flag_test(void *, s32);
extern void help_show_mp(void *, s32);
extern void mp_help_show_by_camera(void *, s32, s32);
extern void mp_quick_select_add(void *, s32);

/* Gives the cell a new seed byte before it is written: takes the next one from the table if
   unused, else swaps it with the spare. */
static inline void Prep_00673540(u8 *cell) {
    s32 old_seed;
    if (*cell == 0) {
        *cell = ++hero_weapon_bits_decode_table[0];
    } else {
        old_seed = *cell;
        *cell = hero_weapon_bits_spare_handle[0];
        hero_weapon_bits_spare_handle[0] = old_seed;
    }
}

/* Reads the scrambled 16-bit value whose seed byte is at p; 0 when it was never set. */
static inline s16 Dec16_00673540(void *cell_ptr) {
    u8 *cell = cell_ptr;
    Buf_00673540 plain;
    u32 low;
    u32 high;
    s32 seed;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *dst;

    if (*cell == 0) {
        return 0;
    }
    seed = *cell;
    rotation = ((u32)cell - seed) & 7;
    column = seed + 1;
    dst = plain.b;
    for (i = 0; i < 24; i += 3) {
        *dst++ = hero_weapon_bits_decode_table[((rotation + i) & 7) * 209 + column];
    }
    low = plain.w[0] ^ (u32)cell;
    high = plain.w[1] ^ low;
    plain.w[0] = low;
    plain.w[1] = (high >> 16) / (((high ^ (high >> 16)) << 16) + 1);
    return plain.h[2];
}

/* Scrambles the 16-bit value v into the cell at q under a new seed. */
static inline void Set16_00673540(u8 *cell, s16 value) {
    u8 *key_cell = cell;
    Buf_00673540 plain;
    u32 key;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *src;

    Prep_00673540(cell);
    key = ((u32 *)hero_weapon_bits_decode_table)[((u32)key_cell * mp_menu_frame_count) % 418];
    rotation = ((u32)cell - *cell) & 7;
    plain.h[2] = value;
    plain.w[0] = (u32)cell ^ key;
    plain.w[1] = ((plain.w[1] & 0xFFFF) | (plain.w[1] << 16)) ^ key;
    column = *cell + 1;
    src = plain.b;
    for (i = 0; i < 24; i += 3) {
        hero_weapon_bits_decode_table[((rotation + i) & 7) * 209 + column] = *src++;
    }
}

/* Gives weapon s to a gadget box if the hero does not have it yet: sets its owned bit, fills its
   ammo and offers it a quick select slot. Also shows the matching help message. */
void mp_weapon_give(void *box_ptr, s32 weapon_id, s32 silent) {
    Rec_00673540 *box = box_ptr;
    u8 *ratchet;
    s16 owned;
    s16 bit;
    Ent_00673540 *weapon;

    if (weapon_id == 12 && mp_profile_flag_test(box->p368, 13) == 0 &&
        mp_profile_flag_test(box->p368, 14) == 0) {
        mp_help_show_by_camera(box->p368, 13, 14);
    } else if (weapon_id == 15 && mp_profile_flag_test(box->p368, 30) == 0 &&
               mp_profile_flag_test(box->p368, 31) == 0) {
        mp_help_show_by_camera(box->p368, 30, 31);
    } else if (weapon_id == 3 && mp_profile_flag_test(box->p368, 38) == 0 &&
               mp_profile_flag_test(box->p368, 39) == 0) {
        mp_help_show_by_camera(box->p368, 38, 39);
    } else if (silent == 0) {
        if (weapon_id != 12 && weapon_id != 15 && weapon_id != 14 && weapon_id != 11 && weapon_id != 1 &&
            mp_profile_flag_test(box->p368, 33) == 0) {
            help_show_mp(box->p368, 33);
        }
    }

    ratchet = box->p368;
    if ((Dec16_00673540(ratchet + 0x1A40) >> weapon_id) & 1) {
        return;
    }
    bit = 1 << weapon_id;
    weapon = &mp_weapon_table_00673540[weapon_id];
    owned = Dec16_00673540(&box->b0);
    Set16_00673540(&box->b0, bit | owned);
    if (weapon->h1E != 0) {
        if (!Dec16_00673540(&box->a12[weapon_id])) {
            Set16_00673540(&box->a12[weapon_id], weapon->h1E);
        }
    }
    mp_quick_select_add(box, weapon_id);
}
/* localdecomp:end func_L39_00673540 */

/* localdecomp:start func_L39_00673A80 */
typedef union Buf_00673A80 {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} Buf_00673A80;

typedef struct Ctx_00673A80 {
    u8 pad0[0x368];
    u8 *p368;
} Ctx_00673A80;

extern u8 hero_weapon_bits_decode_table[];
extern void hero_weapon_request_mp(void *);

/* If the hero's owned weapon mask has bit a1, calls `hero_weapon_request_mp` on the hero, probably to
   equip the weapon, and returns 1. */
s32 mp_weapon_request_if_owned(void *box_ptr, s32 weapon_id) {
    Ctx_00673A80 *box = box_ptr;
    s32 result = 0;
    u8 *q = box->p368 + 0x1A40;
    u16 owned;

    if (*q == 0) {
        owned = 0;
    } else {
        Buf_00673A80 buf;
        u32 a;
        u32 b;
        s32 n;
        s32 k;
        s32 m;
        s32 i;
        u8 *d;

        n = *q;
        k = ((u32)q - n) & 7;
        m = n + 1;
        d = buf.b;
        for (i = 0; i < 24; i += 3) {
            *d++ = hero_weapon_bits_decode_table[((k + i) & 7) * 209 + m];
        }
        a = buf.w[0] ^ (u32)q;
        b = buf.w[1] ^ a;
        buf.w[0] = a;
        buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
        owned = buf.h[2];
    }
    if (((s16)owned >> weapon_id) & 1) {
        hero_weapon_request_mp(box->p368);
        result = 1;
    }
    return result;
}
/* localdecomp:end func_L39_00673A80 */

/* localdecomp:start func_L39_00673B68 */
typedef union WeaponMaskDecodeBuf {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} WeaponMaskDecodeBuf;

typedef struct Ent_00673B68 {
    u8 pad0[8];
    u8 b8;
    u8 pad9[0x1E - 9];
    s16 h1E;
    u8 pad20;
    s8 b21;
    u8 pad22[0x80 - 0x22];
} Ent_00673B68;

extern u8 hero_weapon_bits_decode_table[];
extern u8 hero_weapon_bits_spare_handle[];
extern u8 hero_weapon_kills_decode_table[];
extern u8 hero_weapon_kills_spare_handle[];
extern u32 mp_menu_frame_count;
extern Ent_00673B68 mp_weapon_table[];

/* Gives the cell a new seed byte before it is written. */
static inline void PrepC_00673B68(u8 *cell) {
    s32 old_seed;
    if (*cell == 0) {
        *cell = ++hero_weapon_bits_decode_table[0];
    } else {
        old_seed = *cell;
        *cell = hero_weapon_bits_spare_handle[0];
        hero_weapon_bits_spare_handle[0] = old_seed;
    }
}

/* Reads the scrambled 16-bit value at q; 0 when it was never set. */
static inline u16 Dec16C_00673B68(u8 *cell) {
    WeaponMaskDecodeBuf plain;
    u32 low;
    u32 high;
    s32 seed;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *dst;

    if (*cell == 0) {
        return 0;
    }
    seed = *cell;
    rotation = ((u32)cell - seed) & 7;
    column = seed + 1;
    dst = plain.b;
    for (i = 0; i < 24; i += 3) {
        *dst++ = hero_weapon_bits_decode_table[((rotation + i) & 7) * 209 + column];
    }
    low = plain.w[0] ^ (u32)cell;
    high = plain.w[1] ^ low;
    plain.w[0] = low;
    plain.w[1] = (high >> 16) / (((high ^ (high >> 16)) << 16) + 1);
    return plain.h[2];
}

/* Scrambles the 16-bit value v into the cell at q under a new seed. */
static inline void Set16C_00673B68(u8 *cell, s16 value) {
    u8 *key_cell = cell;
    WeaponMaskDecodeBuf plain;
    u32 key;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *src;

    PrepC_00673B68(cell);
    key = ((u32 *)hero_weapon_bits_decode_table)[((u32)key_cell * mp_menu_frame_count) % 418];
    rotation = ((u32)cell - *cell) & 7;
    plain.h[2] = value;
    plain.w[0] = (u32)cell ^ key;
    plain.w[1] = ((plain.w[1] & 0xFFFF) | (plain.w[1] << 16)) ^ key;
    column = *cell + 1;
    src = plain.b;
    for (i = 0; i < 24; i += 3) {
        hero_weapon_bits_decode_table[((rotation + i) & 7) * 209 + column] = *src++;
    }
}

/* Like the seed update above, for cells of the second scramble table. */
static inline void PrepD_00673B68(u8 *cell) {
    s32 old_seed;
    if (*cell == 0) {
        *cell = ++hero_weapon_kills_decode_table[0];
    } else {
        old_seed = *cell;
        *cell = hero_weapon_kills_spare_handle[0];
        hero_weapon_kills_spare_handle[0] = old_seed;
    }
}

/* Scrambles the 16-bit value v into the cell at q, using the second scramble table. */
static inline void Set16D_00673B68(u8 *cell, s16 value) {
    u8 *key_cell = cell;
    WeaponMaskDecodeBuf plain;
    u32 key;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *src;

    PrepD_00673B68(cell);
    key = ((u32 *)hero_weapon_kills_decode_table)[((u32)key_cell * mp_menu_frame_count) % 258];
    rotation = ((u32)cell - *cell) & 7;
    plain.h[2] = value;
    plain.w[0] = (u32)cell ^ key;
    plain.w[1] = ((plain.w[1] & 0xFFFF) | (plain.w[1] << 16)) ^ key;
    column = *cell + 1;
    src = plain.b;
    for (i = 0; i < 24; i += 3) {
        hero_weapon_kills_decode_table[column + ((rotation + i) & 7) * 129] = *src++;
    }
}

typedef struct MpWeaponBox {
    u8 b0;
    u8 b1;
    u8 pad2[0x10];
    u8 a12[0x10];
    u8 a22[0x10];
} MpWeaponBox;

/* Upgrades weapon b: sets its upgraded bit, resets its scrambled counter at +0x22 and fills its
   ammo to the upgraded maximum. */
void mp_weapon_upgrade(MpWeaponBox *box, s32 weapon_id) {
    s16 max_ammo;
    s16 bit = 1 << weapon_id;
    u8 *upgraded_mask = &box->b1;

    Set16C_00673B68(upgraded_mask, bit | Dec16C_00673B68(upgraded_mask));
    Set16D_00673B68(&box->a22[weapon_id], 0);
    max_ammo = (mp_weapon_table + mp_weapon_table[weapon_id].b21)->h1E;
    if (max_ammo != 0) {
        Set16C_00673B68(&box->a12[weapon_id], max_ammo);
    }
}
/* localdecomp:end func_L39_00673B68 */

/* localdecomp:start func_L39_00673EF0 */
typedef union QuickSelectDecodeBuf {
    u8 b[8];
    u32 w[2];
} QuickSelectDecodeBuf;

/* Decodes the obfuscated byte at q (0 when it was never set). */
static __inline__ u8 DecB_00673EF0(u8 *cell) {
    QuickSelectDecodeBuf plain;
    u32 low;
    u32 high;
    s32 seed;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *dst;

    if (*cell == 0) {
        return 0;
    }
    seed = *cell;
    rotation = ((u32)cell - seed) & 7;
    column = seed + 1;
    dst = plain.b;
    for (i = 0; i < 24; i += 3) {
        s32 o = ((rotation + i) & 7) * 209 + column;
        *dst++ = hero_weapon_bits_decode_table[o];
    }
    low = plain.w[0] ^ (u32)cell;
    high = plain.w[1] ^ low;
    plain.w[0] = low;
    plain.w[1] = (high >> 16) / (((high ^ (high >> 16)) << 16) + 1);
    return plain.b[4];
}

/* Tests whether the slot at p is free (decodes to 0). */
static __inline__ s32 IsFree_00673EF0(void *cell_ptr) {
    u8 *cell = cell_ptr;

    return DecB_00673EF0(cell) == 0;
}

/* Encodes v into the obfuscated byte at q. */
static __inline__ void SetB_00673EF0(u8 *cell, u8 value) {
    u8 *key_cell = cell;
    QuickSelectDecodeBuf plain;
    u32 key;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *src;

    if (*cell == 0) {
        *cell = ++hero_weapon_bits_decode_table[0];
    } else {
        s32 old_seed = *cell;
        *cell = hero_weapon_bits_spare_handle[0];
        hero_weapon_bits_spare_handle[0] = old_seed;
    }
    key = ((u32 *)hero_weapon_bits_decode_table)[((u32)key_cell * mp_menu_frame_count) % 418];
    rotation = ((u32)cell - *cell) & 7;
    plain.b[4] = value;
    plain.w[0] = (u32)cell ^ key;
    plain.w[1] = ((plain.w[1] & 0xFFFF) | (plain.w[1] << 16)) ^ key;
    column = *cell + 1;
    src = plain.b;
    for (i = 0; i < 24; i += 3) {
        hero_weapon_bits_decode_table[((rotation + i) & 7) * 209 + column] = *src++;
    }
}

typedef struct HeroQuickSelectSlots {
    u8 pad0[0x1A32];
    u8 a1A32[8];
} HeroQuickSelectSlots;

typedef struct Own_00673EF0 {
    u8 pad0[0x368];
    HeroQuickSelectSlots *p368;
} Own_00673EF0;

/* Puts weapon id in the first empty quick select slot of the hero, unless it is already in one
   or is not selectable. */
void mp_quick_select_add(void *box_ptr, s32 weapon_id) {
    Own_00673EF0 *box = box_ptr;
    u8 weapon_id_byte;
    s32 i;

    if ((mp_weapon_table + weapon_id)->b8 == 0) {
        return;
    }
    weapon_id_byte = weapon_id;
    for (i = 0; i < 8; i++) {
        if (DecB_00673EF0(&box->p368->a1A32[i]) == weapon_id_byte) {
            return;
        }
    }
    for (i = 0; i < 8; i++) {
        if (IsFree_00673EF0(&box->p368->a1A32[i])) {
            SetB_00673EF0(&box->p368->a1A32[i], weapon_id_byte);
            return;
        }
    }
}
/* localdecomp:end func_L39_00673EF0 */

/* localdecomp:start func_L39_00674190 */
typedef union Buf_00674190 {
    u8 b[8];
    u32 w[2];
} Buf_00674190;

typedef struct Obj_00674190 {
    u8 pad0[0x20];
    u8 b20;
} Obj_00674190;

typedef struct Chn_00674190 {
    u8 pad0[4];
    struct MpTargetSync *p4;
} Chn_00674190;

typedef struct MpTargetSync {
    u8 pad0[0x38];
    s32 w38;
    u8 pad3C[0x50 - 0x3C];
    s32 w50;
} MpTargetSync;

typedef struct Pl_00674190 {
    u8 pad0[0x19E4];
    u8 b19E4;
    u8 pad19E5[0x2558 - 0x19E5];
    Chn_00674190 *p2558;
} Pl_00674190;

typedef struct HeroTargetRefs {
    u8 pad0[0x3E0];
    Obj_00674190 *p3E0;
    u8 pad3E4[0x1078 - 0x3E4];
    Obj_00674190 *p1078;
    u8 pad107C[0x2454 - 0x107C];
    Obj_00674190 *p2454;
    u8 pad2458[0x2558 - 0x2458];
    Chn_00674190 *p2558;
} HeroTargetRefs;

extern u8 hero_value_decode_table[];
extern u32 mp_target_uid_mask_sda;
extern u32 mp_target_uid_mask;
extern s32 mp_player_from_moby(void *);

/* Reads the scrambled 32-bit value whose seed byte is at q; 0 when it was never set. */
static __inline__ u32 Dec32_00674190(u8 *cell) {
    Buf_00674190 plain;
    u32 low;
    u32 high;
    s32 seed;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *dst;

    if (*cell == 0) {
        return 0;
    }
    seed = *cell;
    rotation = ((u32)cell - seed) & 7;
    column = seed + 1;
    dst = plain.b;
    for (i = 0; i < 40; i += 5) {
        *dst++ = hero_value_decode_table[column + ((rotation + i) & 7) * 255];
    }
    low = plain.w[0] ^ (u32)cell;
    high = plain.w[1] ^ low;
    plain.w[0] = low;
    plain.w[1] = high;
    return high;
}

/* Returns whether the scrambled value at q equals v. */
static __inline__ s32 DecEq_00674190(u8 *cell, s32 value) {
    return Dec32_00674190(cell) == value;
}

/* Raises the caller's flag when the player has a linked target. */
static __inline__ void SetIfLinked_00674190(Pl_00674190 *target, s32 *flag) {
    if (target->p2558 != 0 && target->p2558->p4 != 0) {
        *flag = 1;
    }
}

/* Drops the hero's references to deleted mobys, then stores the object ID of the targeted
   player, scrambled, or a value meaning none. */
void mp_hero_target_store(HeroTargetRefs *ratchet) {
    Pl_00674190 *target;
    s32 flag;

    if (ratchet->p1078 == 0 || ratchet->p1078->b20 == 0xFE || ratchet->p1078->b20 == 0xFD) {
        ratchet->p1078 = 0;
    }
    if (ratchet->p2454 == 0 || ratchet->p2454->b20 == 0xFE || ratchet->p2454->b20 == 0xFD) {
        ratchet->p2454 = 0;
    }
    if (ratchet->p3E0 == 0 || ratchet->p3E0->b20 == 0xFE || ratchet->p3E0->b20 == 0xFD) {
        ratchet->p3E0 = 0;
    }
    target = (Pl_00674190 *)mp_player_from_moby(ratchet->p1078);
    flag = 0;
    if (target != 0) {
        if (!DecEq_00674190(&target->b19E4, 0x92)) {
            SetIfLinked_00674190(target, &flag);
        }
    }
    if (flag & 0xFF) {
        ratchet->p2558->p4->w50 = target->p2558->p4->w38 ^ mp_target_uid_mask_sda;
    } else {
        ratchet->p2558->p4->w50 = ~mp_target_uid_mask;
    }
}
/* localdecomp:end func_L39_00674190 */

/* localdecomp:start func_L39_00674320 */
extern u32 mp_target_uid_mask;
extern u8 *guber_find_player(u32);
/* For a hero of another console, unscrambles the targeted player's object ID and points the
   hero's target moby at that player. */
void mp_hero_target_apply(u8 *ratchet) {
    if (ratchet[6676] == 0) {
        u32 target_uid = *(u32 *)(*(u8 **)(*(u8 **)(ratchet + 9560) + 4) + 80) ^ mp_target_uid_mask;
        if (target_uid != 0xFFFFFFFF) {
            u8 *target = guber_find_player(target_uid);
            if (target != 0) {
                *(s32 *)(ratchet + 4216) = *(s32 *)(target + 9508);
            }
        }
    }
}
/* localdecomp:end func_L39_00674320 */
