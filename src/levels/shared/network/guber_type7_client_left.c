#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/globals_network.h"
#include "structs/mp_hero.h"

/* localdecomp:start func_L39_0066D3A8 */
typedef struct {
    u8 pad0[4];
    s32 unk_04;
    u8 pad8[0x2C - 8];
    u8 elect;
    u8 pad2D[3];
    s32 unk_30;
    s32 held_by;
    u8 pad38[0x44 - 0x38];
    s32 decider;
    s32 controller;
    s32 previous_controller;
    u8 unk_50;
    u8 sequence;
    u8 pad52[2];
} Type7GuberRecord;

extern struct MpNetworkState mp_network_state;
extern s32 guber_type7_client_left_time;
extern struct MpHero *mp_player_objects[] __attribute__((section(".sdata")));
extern Type7GuberRecord guber_pool_type7[];
extern void guber_owned_remove(void *);
extern void guber_type7_send_grant(s32 *, s32, u8, u8);

/* Repairs type-7 control after client id leaves: its deciding role passes to another player's
   client, and on the deciding console a grant to or from the leaver is redone or cleared. */
void guber_type7_client_left(s32 player_index, s32 client)
{
    s32 heir;
    s32 i;
    Type7GuberRecord *guber;

    guber_type7_client_left_time = mp_network_state.time;
    heir = -1;
    for (i = player_index + 1; i < 8; i++) {
        if (mp_player_objects[i] != 0) {
            s32 other = *(s32 *)mp_player_objects[i]->net_data;
            if (other != client) {
                heir = other;
            }
        }
    }
    if (heir == -1) {
        for (i = 0; i < player_index; i++) {
            if (mp_player_objects[i] != 0) {
                s32 other = *(s32 *)mp_player_objects[i]->net_data;
                if (other != client) {
                    heir = other;
                }
            }
        }
    }
    for (i = 0; i < 512; i++) {
        guber = &guber_pool_type7[i];
        if (guber->elect == 0) {
            continue;
        }
        if (guber->decider == client) {
            if (guber->held_by == mp_network_state.client) {
                guber_owned_remove(guber);
            }
            guber->unk_04 = -1;
            guber->held_by = -1;
            guber->controller = -1;
            guber->previous_controller = -1;
            guber->unk_50 = 0;
            guber->sequence = 1;
            guber->decider = heir;
        } else if (guber->decider == mp_network_state.client) {
            if (guber->previous_controller == client) {
                guber_type7_send_grant((s32 *)guber, guber->controller, guber->sequence, *(u8 *)&mp_network_state.client);
                guber->previous_controller = -1;
                guber->sequence++;
            } else if (guber->controller == client) {
                guber->unk_04 = -1;
                guber->held_by = -1;
                guber->controller = -1;
                guber->previous_controller = -1;
            }
        }
    }
}
/* localdecomp:end func_L39_0066D3A8 */

/* localdecomp:start func_L39_0066D580 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ void **vt;
    /* 0x18 */ u8 unk_18[0x2C];
    /* 0x44 */ s32 unk_44;
} SpawnedType7Guber;
typedef struct {
    /* 0x00 */ u8 unk_00[3];
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ s32 unk_08;
} ControlEventTarget;
extern void guber_event_read(void *, void *, s32);
extern SpawnedType7Guber *guber_type7_spawn(s32, s32, s32, s32);
extern SpawnedType7Guber *guber_find(s32);
extern void guber_type7_gain_control(ControlEventTarget *, s32, s32);
extern void guber_type7_lose_control(ControlEventTarget *, s32, s32);
extern void guber_type7_hand_over(ControlEventTarget *, s32, s32, s32);

/* Reads the next 4 bytes of a guber event's data into dst. */
static __inline__ void read32_0066D580(u32 *event, s32 *dst) {
    guber_event_read(event, dst, 4);
}

/* Reads the next byte of a guber event's data into dst. */
static __inline__ void read8_0066D580(u32 *event, u8 *dst) {
    guber_event_read(event, dst, 1);
}

/* Handles a type-7 control event by type: 0 spawns a guber, 1 grants control, 2 releases it, 3
   hands it over, and 4 replaces a departed client with another in every record. */
void guber_type7_handle_control_event(s32 unused, u32 *event) {
    u8 b0, b1, b2, b3, b4, b5, b6, b7, b8;
    s32 w0, w1, w2, w3, w4, w5;
    u32 type;
    SpawnedType7Guber *guber;
    SpawnedType7Guber *parent;
    ControlEventTarget *target;
    Type7GuberRecord *e;
    s32 i;

    type = event[0] & 0xF;
    switch (type) {
    case 0:
        read32_0066D580(event, &w0);
        read32_0066D580(event, &w1);
        read32_0066D580(event, &w2);
        guber = guber_type7_spawn(w1, w0, 0, 1);
        guber->unk_44 = (event[0] >> 10) & 7;
        ((void (*)(SpawnedType7Guber *, u32 *))((void **)guber->vt)[5])(guber, event);
        parent = guber_find(w2);
        if (parent != 0) {
            ((void (*)(SpawnedType7Guber *, SpawnedType7Guber *))((void **)parent->vt)[6])(parent, guber);
        }
        break;
    case 1:
        read32_0066D580(event, &w3);
        read8_0066D580(event, &b0);
        read8_0066D580(event, &b1);
        target = (ControlEventTarget *)guber_find(w3);
        if (target != 0 && (target->unk_03 & 0xF) == 7 && target->unk_08 != 2) {
            guber_type7_gain_control(target, b0, b1);
        }
        break;
    case 2:
        read32_0066D580(event, &w4);
        read8_0066D580(event, &b2);
        read8_0066D580(event, &b3);
        target = (ControlEventTarget *)guber_find(w4);
        if (target != 0 && (target->unk_03 & 0xF) == 7 && target->unk_08 != 2) {
            guber_type7_lose_control(target, b2, b3);
        }
        break;
    case 3:
        read32_0066D580(event, &w5);
        read8_0066D580(event, &b4);
        read8_0066D580(event, &b5);
        read8_0066D580(event, &b6);
        target = (ControlEventTarget *)guber_find(w5);
        if (target != 0 && (target->unk_03 & 0xF) == 7 && target->unk_08 != 2) {
            guber_type7_hand_over(target, b4, b5, b6);
        }
        break;
    case 4:
        read8_0066D580(event, &b7);
        read8_0066D580(event, &b8);
        for (i = 0; i < 512; i++) {
            e = &guber_pool_type7[i];
            if (e->elect != 0) {
                if (e->decider == b7) {
                    e->unk_04 = -1;
                    e->held_by = -1;
                    e->controller = -1;
                    e->unk_50 = 0;
                    e->sequence = 1;
                    e->decider = b8;
                } else if (e->controller == b7) {
                    e->unk_04 = -1;
                    e->held_by = -1;
                    e->controller = -1;
                }
            }
        }
        break;
    }
}
/* localdecomp:end func_L39_0066D580 */
