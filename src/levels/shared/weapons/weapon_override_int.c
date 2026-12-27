#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/weapon_override_int.h"
#include "structs/mp_hero.h"
#include "structs/shared_weapons_records.h"
#include "structs/mp_core_records.h"
#include "structs/shared_collision_records.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_weapons.h"
#include "structs/globals_network.h"
#include "structs/weapons_types.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L39_00672828 */
#include "vu0.h"

extern struct MpWeaponTable mp_weapon_table_00672828[];

/* Applies an override to a weapon's integer stat: subtracts the weapon's class ID from v and
   stores the result if it is positive and either lower than the current value or within half of
   it. */
void weapon_override_int(s32 weapon_id, s16 *stat, s16 encoded) {
    struct MpWeaponTable *weapon = &mp_weapon_table_00672828[weapon_id];
    s32 current;
    s32 half;
    s32 difference;
    s32 class_id;
    class_id = weapon->primary;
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
#include "vu0.h"

extern struct MpWeaponTable mp_weapon_table_00672898[];

/* Applies an override to a weapon's float stat: subtracts the weapon's class ID from x and
   stores the result if it is positive and either lower than *p or within the larger of 5 and
   half of it. */
void weapon_override_float(s32 weapon_id, f32 value, f32 *stat) {
    f32 current = *stat;
    f32 half = current * 0.5f;
    f32 difference, slack;
    struct MpWeaponTable *weapon = &mp_weapon_table_00672898[weapon_id];
    value = value - (f32)weapon->primary;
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


extern struct MpWeaponTuning mp_weapon_tuning;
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

    if (mp_tuning_checksum() == mp_weapon_tuning.unk_1D8) {
        for (i = 0; i < 25; i++) {
            if (mp_weapon_tuning.ints[i] > 0) {
                weapon_override_int(i, &mp_weapon_table_006729B0[i].stat, mp_weapon_tuning.ints[i]);
            }
            if (mp_weapon_tuning.floats_b[i] > 0.0f) {
                weapon_override_float(i, mp_weapon_tuning.floats_b[i], &mp_weapon_table_006729B0[i].unk_24);
            }
            if (D_001A6E28[i] > 0.0f) {
                weapon_override_float(i, D_001A6E28[i], &mp_weapon_table_006729B0[i].unk_28);
            }
            if (D_001A6E8C[i] > 0.0f) {
                weapon_override_float(i, D_001A6E8C[i], &mp_weapon_table_006729B0[i].unk_30[0]);
            }
            if (mp_weapon_tuning.floats_e[i] > 0.0f) {
                weapon_override_float(i, mp_weapon_tuning.floats_e[i], &mp_weapon_table_006729B0[i].unk_30[1]);
            }
        }
        if (mp_weapon_tuning.unk_1C4 > 0.0f) {
            tuning_override_float(&vehicle_type0_bolt_damage, 0x107C, mp_weapon_tuning.unk_1C4);
        }
        if (mp_weapon_tuning.unk_1C8 > 0.0f) {
            tuning_override_float(&vehicle_type0_turret_bolt_damage, 0x107C, mp_weapon_tuning.unk_1C8);
        }
        if (mp_weapon_tuning.unk_1CC > 0.0f) {
            tuning_override_float(&hover_vehicle_missile_damage, 0x107E, mp_weapon_tuning.unk_1CC);
        }
        if (mp_weapon_tuning.unk_1D0 > 0.0f) {
            tuning_override_float(&hover_vehicle_bomb_damage, 0x107E, mp_weapon_tuning.unk_1D0);
        }
        if (mp_weapon_tuning.unk_1D4 > 0.0f) {
            tuning_override_float(&vehicle_type2_bolt_damage, 0x10C2, mp_weapon_tuning.unk_1D4);
        }
    }
}
/* localdecomp:end func_L39_006729B0 */

/* localdecomp:start func_L39_00672C00 */
/*
 * Resets a hero's gadget event queue: stores the hero, marks all ten records free and clears the
 * flag.
 */
void gadget_events_init(struct GadgetEventsQueue *queue, s32 ratchet) {
    s32 i;
    s32 free_mark = 255;
    queue->ratchet = ratchet;
    for (i = 9; i >= 0; i--) ((u8 *)queue)[66 + i * 80] = free_mark;
    queue->unk_36C = 0;
}
/* localdecomp:end func_L39_00672C00 */

/* localdecomp:start func_L39_00672C30 */


typedef struct Pl_00672C30 {
    u8 pad0[0x2544];
    s32 unk_2544;
} Pl_00672C30;

typedef struct Me_00672C30 {
    u8 pad0[0x360];
    u8 timer;
    u8 pad361[3];
    WeaponOverrideIntView *event;
    Pl_00672C30 *unk_368;
    s16 unk_36C;
    s16 counter;
    s16 pending[2];
} Me_00672C30;

extern struct MpNetworkState mp_network_state_00672C30;
extern s32 mp_app_channel_1;
extern void dme_send_app(s32, s32, s32, s32, s32, void *);

/*
 * Per-frame update of a gadget event queue: sends messages for the pending IDs, times out the flag
 * and drops the first event once it has been handled or is 6000 clock units old.
 */
void gadget_events_update(Me_00672C30 *queue) {
    GadgetEventsUpdateView msg;
    s32 i;
    s32 done;
    s16 *pending = queue->pending;
    WeaponOverrideIntView *event;

    for (i = 1; i >= 0; i--, pending++) {
        if (*pending != -1) {
            msg.unk_1C = 13;
            msg.unk_18 = (queue->unk_368->unk_2544 << 16) | *pending;
            msg.unk_10 = 16;
            msg.time = mp_network_state_00672C30.time;
            msg.unk_14 = 0;
            if (mp_network_state_00672C30.offline == 0) {
                dme_send_app(mp_network_state_00672C30.reliable | 0x40, mp_network_state_00672C30.connection, -1, mp_app_channel_1, 0x20, &msg);
            }
            *pending = -1;
        }
    }
    if (queue->unk_368->pad0[1112] == 0) {
        queue->counter++;
    } else {
        queue->counter = 0;
    }
    if (queue->unk_36C != 0) {
        if (queue->counter >= 0x3D) {
            queue->unk_36C = 0;
        }
    }
    event = queue->event;
    if (event != 0) {
        if (mp_network_state_00672C30.time < event->unk_04) return;
        switch (event->state) {
        case 1:
            queue->unk_36C = 1;
            queue->counter = 0;
            done = 1;
            break;
        case 2:
            queue->unk_36C = 0;
            queue->counter = 0;
            done = 1;
            break;
        default:
            done = mp_network_state_00672C30.time > queue->event->unk_04 + 0x1770;
            break;
        }
        if (done) {
            queue->event->unk_02 = 0xFF;
            queue->event = queue->event->event;
            queue->timer--;
        }
    }
}
/* localdecomp:end func_L39_00672C30 */

/* localdecomp:start func_L39_00672DD8 */
__asm__(".extern D_L39_002405E0, 16");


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
    GadgetEvent *event;
    GadgetEventHero *ratchet;
} GadgetEventQueue;


extern struct MpNetworkState mp_network_state;
extern MpWeaponRow mp_weapon_table_00672DD8[];
extern s32 mp_app_channel_14;
extern s32 hero_weapon_upgraded_mp(u8 *, s32);

/* Adds a gadget event to the hero's queue in time order. A local hero's event is completed by
   the weapon's handler and sent to the other consoles; otherwise the given data is copied. */
void gadget_event_add(GadgetEventQueue *queue, u8 type, s32 time, s16 gadget_id, u8 slot, GadgetEventData *data) {
    GadgetEventData msg;
    GadgetEvent *event;
    GadgetEvent *prev;
    s16 h;
    s32 i;
    s32 none;

    if (queue->counter < 10) {
        for (i = 0, none = -1; i < 10; i++) {
            if (queue->evt[i].slot != 0xFF) {
                continue;
            }
            event = &queue->evt[i];
            event->time = (time == none) ? mp_network_state.time + (s32)((f32)queue->ratchet->unk_2534->unk_568 * 20.0f) : time;
            if (gadget_id == none) {
                event->gadget_id = queue->ratchet->slots[slot].gadget_id;
            } else {
                event->gadget_id = gadget_id;
            }
            event->slot = slot;
            event->type = type;
            event->next = 0;
            if (queue->ratchet->unk_1A14 != 0) {
                msg.gadget_id = event->gadget_id;
                msg.time = event->time;
                msg.type = type;
                msg.unk_02 = queue->ratchet->unk_2544;
                msg.unk_08 = 0xFFFFFFFF;
                h = event->gadget_id;
                if ((hero_weapon_upgraded_mp((u8 *)queue->ratchet, h) ? &mp_weapon_table_00672DD8[mp_weapon_table_00672DD8[h].unk_21] : &mp_weapon_table_00672DD8[h])->unk_70 != 0) {
                    h = event->gadget_id;
                    if ((hero_weapon_upgraded_mp((u8 *)queue->ratchet, h) ? &mp_weapon_table_00672DD8[mp_weapon_table_00672DD8[h].unk_21] : &mp_weapon_table_00672DD8[h])->unk_04 == queue->ratchet->slots[slot].o->unk_AA) {
                        h = event->gadget_id;
                        (hero_weapon_upgraded_mp((u8 *)queue->ratchet, h) ? &mp_weapon_table_00672DD8[mp_weapon_table_00672DD8[h].unk_21] : &mp_weapon_table_00672DD8[h])->unk_70(queue->ratchet->slots[slot].o, &msg);
                        event->time = msg.time;
                    }
                }
                event->sub = msg;
                if (event->time != none) {
                    if (mp_network_state.offline == 0) {
                        dme_send_app(mp_network_state.reliable | 0x80, mp_network_state.connection, -1, mp_app_channel_14, 0x24, &msg);
                    }
                } else {
                    event->time = mp_network_state.time;
                    event->sub.time = mp_network_state.time;
                }
            } else if (data != 0) {
                event->sub = *data;
            }
            prev = queue->event;
            while (prev != 0 && prev->next != 0 && prev->next->time < event->time) {
                prev = prev->next;
            }
            if (prev == 0) {
                queue->event = event;
            } else {
                prev->next = event;
            }
            queue->counter++;
            break;
        }
    }
}
/* localdecomp:end func_L39_00672DD8 */

/* localdecomp:start func_L39_00673160 */


typedef struct G_00673160 {
    u8 pad0[0x1A14];
    u8 unk_1A14;
    u8 pad1A15[0x2558 - 0x1A15];
    GadgetEventPeekView *unk_2558;
} G_00673160;

typedef struct Ctx_00673160 {
    u8 pad0[0x364];
    GadgetEventTakeView *event;
    G_00673160 *unk_368;
} Ctx_00673160;

extern s32 net_time[];
extern void copy_memory_aligned(void *, void *, s32);

/* Looks up the first queued event for a slot (only types with bits 0xC when a2 is set) without
   removing it. If it is due and still matches the slot's gadget, copies it to a3 and returns its
   type, else 0. */
s32 gadget_event_peek(void *queue_ptr, s32 slot, s32 urgent_only, s32 out) {
    Ctx_00673160 *queue = queue_ptr;
    u8 slot_id = slot;
    GadgetEventTakeView *event;
    s32 gadget_id;

    if (queue->event == 0) return 0;
    event = queue->event;
    while (event->unk_02 != slot_id || (urgent_only != 0 && (event->unk_03 & 0xC) == 0)) {
        event = event->event;
        if (event == 0) return 0;
    }
    if (event == 0 || net_time[0] < event->unk_04) return 0;
    if (queue->unk_368->unk_1A14 == 0) {
        gadget_id = event->gadget_id;
        if (gadget_id == 6 || gadget_id == 12) {
            s32 seq = event->unk_2D;
            s32 subframe = event->subframe;
            if ((queue->unk_368->unk_2558->unk_C34 < seq && seq - queue->unk_368->unk_2558->unk_C34 < 100) ||
                (seq < queue->unk_368->unk_2558->unk_C34 && seq + 256 - queue->unk_368->unk_2558->unk_C34 < 100)) {
                return 0;
            }
            if (queue->unk_368->unk_2558->unk_C34 == seq && subframe < queue->unk_368->unk_2558->unk_C31) return 0;
        }
    }
    if (*(s32 *)((u8 *)queue->unk_368 + 0x478 + slot_id * 0x50) != event->gadget_id) return 0;
    if (out != 0) {
        copy_memory_aligned((void *)out, event, 0x50);
        ((struct LevelLoadGameplayRecord *)out)->slot_id = slot_id;
    }
    return event->unk_03;
}
/* localdecomp:end func_L39_00673160 */

/* localdecomp:start func_L39_006732D0 */


typedef struct Net_006732D0 {
    u8 pad0[0xC31];
    u8 unk_C31;
    u8 padC32[2];
    s32 unk_C34;
} Net_006732D0;


typedef struct G_006732D0 {
    u8 pad0[0x450];
    GadgetEventTakeSlot slots[8];
    u8 pad6D0[0x1A14 - 0x6D0];
    u8 unk_1A14;
    u8 pad1A15[0x2558 - 0x1A15];
    Net_006732D0 *unk_2558;
} G_006732D0;

typedef struct Ctx_006732D0 {
    u8 pad0[0x360];
    u8 timer;
    u8 pad361[3];
    GadgetEventTakeView *event;
    G_006732D0 *ratchet;
} Ctx_006732D0;

extern void hero_ammo_use_mp(void *, s32, s32);

/* Like the peek, but also removes the event from the queue; on another console's hero, a type 8
   event spends one round of the gadget's ammo. */
s32 gadget_event_take(void *queue_ptr, s32 slot, s32 urgent_only, s32 out) {
    Ctx_006732D0 *queue = queue_ptr;
    u8 slot_id = slot;
    GadgetEventTakeView *event;
    GadgetEventTakeView *prev;
    s32 gadget_id;

    if (queue->event == 0) return 0;
    event = queue->event;
    prev = 0;
    while (event->unk_02 != slot_id || (urgent_only != 0 && (event->unk_03 & 0xC) == 0)) {
        prev = event;
        event = event->event;
        if (event == 0) return 0;
    }
    if (event == 0 || net_time[0] < event->unk_04) return 0;
    if (queue->ratchet->unk_1A14 == 0) {
        gadget_id = event->gadget_id;
        if (gadget_id == 6 || gadget_id == 12) {
            s32 seq = event->unk_2D;
            s32 subframe = event->subframe;
            if ((queue->ratchet->unk_2558->unk_C34 < seq && seq - queue->ratchet->unk_2558->unk_C34 < 100) ||
                (seq < queue->ratchet->unk_2558->unk_C34 && seq + 256 - queue->ratchet->unk_2558->unk_C34 < 100)) {
                return 0;
            }
            if (queue->ratchet->unk_2558->unk_C34 == seq && subframe < queue->ratchet->unk_2558->unk_C31) return 0;
        }
    }
    if (prev != 0) {
        prev->event = event->event;
    } else {
        queue->event = event->event;
    }
    queue->timer--;
    event->unk_02 = 0xFF;
    if (queue->ratchet->unk_1A14 == 0) {
        if (event->unk_03 == 8) {
            hero_ammo_use_mp(queue->ratchet, event->gadget_id, 1);
        }
    }
    if (queue->ratchet->slots[slot_id].unk_28 != event->gadget_id) return 0;
    if (out != 0) {
        copy_memory_aligned((void *)out, event, 0x50);
        ((struct LevelLoadGameplayRecord *)out)->slot_id = slot_id;
    }
    return event->unk_03;
}
/* localdecomp:end func_L39_006732D0 */

/* localdecomp:start func_L39_00673498 */
typedef union Buf_00673498 {
    u8 b[8];
    u32 w[2];
} Buf_00673498;

typedef struct Ctx_00673498 {
    u8 pad0[0x368];
    u8 *unk_368;
    s16 unk_36C;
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

/* Returns 1 when the flag is set and the hero's scrambled value is not 0x14. */
s32 gadget_event_firing_active(Ctx_00673498 *queue) {
    s32 result = 0;

    if (queue->unk_36C != 0) {
        SetIfNot_00673498(DecEq_00673498(queue->unk_368 + 0x19E6, 0x14), &result);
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
    u8 cell;
    u8 pad1[0x11];
    u8 unk_12[0x10];
    u8 pad22[0x368 - 0x22];
    void *ratchet;
} Rec_00673540;


extern u8 hero_weapon_bits_decode_table[];
extern u8 hero_weapon_bits_spare_handle[];
extern u32 mp_menu_frame_count;
extern struct MpWeaponTable mp_weapon_table_00673540[];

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
    struct MpWeaponTable *weapon;

    if (weapon_id == 12 && mp_profile_flag_test(box->ratchet, 13) == 0 &&
        mp_profile_flag_test(box->ratchet, 14) == 0) {
        mp_help_show_by_camera(box->ratchet, 13, 14);
    } else if (weapon_id == 15 && mp_profile_flag_test(box->ratchet, 30) == 0 &&
               mp_profile_flag_test(box->ratchet, 31) == 0) {
        mp_help_show_by_camera(box->ratchet, 30, 31);
    } else if (weapon_id == 3 && mp_profile_flag_test(box->ratchet, 38) == 0 &&
               mp_profile_flag_test(box->ratchet, 39) == 0) {
        mp_help_show_by_camera(box->ratchet, 38, 39);
    } else if (silent == 0) {
        if (weapon_id != 12 && weapon_id != 15 && weapon_id != 14 && weapon_id != 11 && weapon_id != 1 &&
            mp_profile_flag_test(box->ratchet, 33) == 0) {
            help_show_mp(box->ratchet, 33);
        }
    }

    ratchet = box->ratchet;
    if ((Dec16_00673540(ratchet + 0x1A40) >> weapon_id) & 1) {
        return;
    }
    bit = 1 << weapon_id;
    weapon = &mp_weapon_table_00673540[weapon_id];
    owned = Dec16_00673540(&box->cell);
    Set16_00673540(&box->cell, bit | owned);
    if (weapon->enabled != 0) {
        if (!Dec16_00673540(&box->unk_12[weapon_id])) {
            Set16_00673540(&box->unk_12[weapon_id], weapon->enabled);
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
    u8 *unk_368;
} Ctx_00673A80;

extern void hero_weapon_request_mp(void *);

/* If the hero's owned weapon mask has bit a1, calls `hero_weapon_request_mp` on the hero, probably to
   equip the weapon, and returns 1. */
s32 mp_weapon_request_if_owned(void *box_ptr, s32 weapon_id) {
    Ctx_00673A80 *box = box_ptr;
    s32 result = 0;
    u8 *q = box->unk_368 + 0x1A40;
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
        hero_weapon_request_mp(box->unk_368);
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


extern u8 hero_weapon_kills_decode_table[];
extern u8 hero_weapon_kills_spare_handle[];
extern struct MpWeaponTable mp_weapon_table[];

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
    u8 unk_00;
    u8 upgraded_mask;
    u8 pad2[0x10];
    u8 unk_12[0x10];
    u8 unk_22[0x10];
} MpWeaponBox;

/*
 * Upgrades weapon b: sets its upgraded bit, resets its scrambled counter and fills its ammo to the
 * upgraded maximum.
 */
void mp_weapon_upgrade(MpWeaponBox *box, s32 weapon_id) {
    s16 max_ammo;
    s16 bit = 1 << weapon_id;
    u8 *upgraded_mask = &box->upgraded_mask;

    Set16C_00673B68(upgraded_mask, bit | Dec16C_00673B68(upgraded_mask));
    Set16D_00673B68(&box->unk_22[weapon_id], 0);
    max_ammo = (mp_weapon_table + mp_weapon_table[weapon_id].mp_weapon_index2)->enabled;
    if (max_ammo != 0) {
        Set16C_00673B68(&box->unk_12[weapon_id], max_ammo);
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
    u8 unk_1A32[8];
} HeroQuickSelectSlots;

typedef struct Own_00673EF0 {
    u8 pad0[0x368];
    HeroQuickSelectSlots *unk_368;
} Own_00673EF0;

/* Puts weapon id in the first empty quick select slot of the hero, unless it is already in one
   or is not selectable. */
void mp_quick_select_add(void *box_ptr, s32 weapon_id) {
    Own_00673EF0 *box = box_ptr;
    u8 weapon_id_byte;
    s32 i;

    if ((mp_weapon_table + weapon_id)->unk_08 == 0) {
        return;
    }
    weapon_id_byte = weapon_id;
    for (i = 0; i < 8; i++) {
        if (DecB_00673EF0(&box->unk_368->unk_1A32[i]) == weapon_id_byte) {
            return;
        }
    }
    for (i = 0; i < 8; i++) {
        if (IsFree_00673EF0(&box->unk_368->unk_1A32[i])) {
            SetB_00673EF0(&box->unk_368->unk_1A32[i], weapon_id_byte);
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
    u8 unk_20;
} Obj_00674190;

typedef struct Chn_00674190 {
    u8 pad0[4];
    struct MpTargetSync *unk_04;
} Chn_00674190;

typedef struct MpTargetSync {
    u8 pad0[0x38];
    s32 unk_38;
    u8 pad3C[0x50 - 0x3C];
    s32 unk_50;
} MpTargetSync;

typedef struct Pl_00674190 {
    u8 pad0[0x19E4];
    u8 unk_19E4;
    u8 pad19E5[0x2558 - 0x19E5];
    Chn_00674190 *unk_2558;
} Pl_00674190;

typedef struct HeroTargetRefs {
    u8 pad0[0x3E0];
    Obj_00674190 *unk_3E0;
    u8 pad3E4[0x1078 - 0x3E4];
    Obj_00674190 *unk_1078;
    u8 pad107C[0x2454 - 0x107C];
    Obj_00674190 *unk_2454;
    u8 pad2458[0x2558 - 0x2458];
    Chn_00674190 *unk_2558;
} HeroTargetRefs;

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
    if (target->unk_2558 != 0 && target->unk_2558->unk_04 != 0) {
        *flag = 1;
    }
}

/* Drops the hero's references to deleted mobys, then stores the object ID of the targeted
   player, scrambled, or a value meaning none. */
void mp_hero_target_store(HeroTargetRefs *ratchet) {
    Pl_00674190 *target;
    s32 flag;

    if (ratchet->unk_1078 == 0 || ratchet->unk_1078->unk_20 == 0xFE || ratchet->unk_1078->unk_20 == 0xFD) {
        ratchet->unk_1078 = 0;
    }
    if (ratchet->unk_2454 == 0 || ratchet->unk_2454->unk_20 == 0xFE || ratchet->unk_2454->unk_20 == 0xFD) {
        ratchet->unk_2454 = 0;
    }
    if (ratchet->unk_3E0 == 0 || ratchet->unk_3E0->unk_20 == 0xFE || ratchet->unk_3E0->unk_20 == 0xFD) {
        ratchet->unk_3E0 = 0;
    }
    target = (Pl_00674190 *)mp_player_from_moby(ratchet->unk_1078);
    flag = 0;
    if (target != 0) {
        if (!DecEq_00674190(&target->unk_19E4, 0x92)) {
            SetIfLinked_00674190(target, &flag);
        }
    }
    if (flag & 0xFF) {
        ratchet->unk_2558->unk_04->unk_50 = target->unk_2558->unk_04->unk_38 ^ mp_target_uid_mask_sda;
    } else {
        ratchet->unk_2558->unk_04->unk_50 = ~mp_target_uid_mask;
    }
}
/* localdecomp:end func_L39_00674190 */

/* localdecomp:start func_L39_00674320 */
extern u8 *guber_find_player(u32);

typedef struct {
    /* 0x0000 */ u8 pad_00[0x2524];
    /* 0x2524 */ s32 unk_2524;
} WeaponOverrideIntTarget;

/* For a hero of another console, unscrambles the targeted player's object ID and points the
   hero's target moby at that player. */
void mp_hero_target_apply(struct MpHero *ratchet) {
    if (ratchet->is_local == 0) {
        u32 target_uid = ((struct SquadBotHandleMessagesRecord *)((struct NetRecord *)ratchet->net_data)->unk_04)->unk_50 ^ mp_target_uid_mask;
        if (target_uid != 0xFFFFFFFF) {
            WeaponOverrideIntTarget *target = guber_find_player(target_uid);
            if (target != 0) {
                ratchet->hand_gun_target = target->unk_2524;
            }
        }
    }
}
/* localdecomp:end func_L39_00674320 */
