#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"
#include "structs/mp_hero.h"

/* localdecomp:start func_L39_0066AAA0 */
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
    s32 client;
    s32 previous_controller;
    u8 unk_50;
    u8 sequence;
    u8 pad52[2];
} Type7GuberRecord;

extern struct MpNetworkState mp_network_state_us;
extern s32 guber_type7_client_left_time_us;
extern struct MpHero *mp_player_objects_us[] __attribute__((section(".sdata")));
extern Type7GuberRecord guber_pool_type7_us[];
extern void guber_owned_remove(void *);
extern void guber_type7_send_grant(s32 *, s32, u8, u8);

/* Handles player id leaving slot n: picks a replacement id from the other player slots, then walks
 * the 512 entries and resets or reassigns each entry that referenced the leaving id. */
void guber_type7_client_left_us(s32 n, s32 id)
{
    s32 best;
    s32 i;
    Type7GuberRecord *e;

    guber_type7_client_left_time_us = mp_network_state_us.time;
    best = -1;
    for (i = n + 1; i < 8; i++) {
        if (mp_player_objects_us[i] != 0) {
            s32 v = *(s32 *)mp_player_objects_us[i]->net_data;
            if (v != id) {
                best = v;
            }
        }
    }
    if (best == -1) {
        for (i = 0; i < n; i++) {
            if (mp_player_objects_us[i] != 0) {
                s32 v = *(s32 *)mp_player_objects_us[i]->net_data;
                if (v != id) {
                    best = v;
                }
            }
        }
    }
    for (i = 0; i < 512; i++) {
        e = &guber_pool_type7_us[i];
        if (e->elect == 0) {
            continue;
        }
        if (e->decider == id) {
            if (e->held_by == mp_network_state_us.client) {
                guber_owned_remove(e);
            }
            e->unk_04 = -1;
            e->held_by = -1;
            e->client = -1;
            e->previous_controller = -1;
            e->unk_50 = 0;
            e->sequence = 1;
            e->decider = best;
        } else if (e->decider == mp_network_state_us.client) {
            if (e->previous_controller == id) {
                guber_type7_send_grant((s32 *)e, e->client, e->sequence, *(u8 *)&mp_network_state_us.client);
                e->previous_controller = -1;
                e->sequence++;
            } else if (e->client == id) {
                e->unk_04 = -1;
                e->held_by = -1;
                e->client = -1;
                e->previous_controller = -1;
            }
        }
    }
}
/* localdecomp:end func_L39_0066AAA0 */
