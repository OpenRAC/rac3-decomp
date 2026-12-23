#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0066D3A8 (src/levels/shared/L39_0066D3A8.c) */
/* localdecomp:start func_L39_0066AAA0 */
typedef struct {
    u8 pad0[0x2558];
    s32 *f2558;
} ClientLeftPlayer;
typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 pad8[0x2C - 8];
    u8 b2C;
    u8 pad2D[3];
    s32 w30;
    s32 w34;
    u8 pad38[0x44 - 0x38];
    s32 w44;
    s32 w48;
    s32 w4C;
    u8 b50;
    u8 b51;
    u8 pad52[2];
} Type7GuberRecord;
typedef struct {
    u8 pad0[8];
    s32 w8;
    u8 pad0C[0x128 - 0xC];
    s32 w128;
} ClientLeftNetState;

extern ClientLeftNetState mp_network_state_us;
extern s32 guber_type7_client_left_time_us;
extern ClientLeftPlayer *mp_player_objects_us[] __attribute__((section(".sdata")));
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

    guber_type7_client_left_time_us = mp_network_state_us.w128;
    best = -1;
    for (i = n + 1; i < 8; i++) {
        if (mp_player_objects_us[i] != 0) {
            s32 v = *mp_player_objects_us[i]->f2558;
            if (v != id) {
                best = v;
            }
        }
    }
    if (best == -1) {
        for (i = 0; i < n; i++) {
            if (mp_player_objects_us[i] != 0) {
                s32 v = *mp_player_objects_us[i]->f2558;
                if (v != id) {
                    best = v;
                }
            }
        }
    }
    for (i = 0; i < 512; i++) {
        e = &guber_pool_type7_us[i];
        if (e->b2C == 0) {
            continue;
        }
        if (e->w44 == id) {
            if (e->w34 == mp_network_state_us.w8) {
                guber_owned_remove(e);
            }
            e->w4 = -1;
            e->w34 = -1;
            e->w48 = -1;
            e->w4C = -1;
            e->b50 = 0;
            e->b51 = 1;
            e->w44 = best;
        } else if (e->w44 == mp_network_state_us.w8) {
            if (e->w4C == id) {
                guber_type7_send_grant((s32 *)e, e->w48, e->b51, *(u8 *)&mp_network_state_us.w8);
                e->w4C = -1;
                e->b51++;
            } else if (e->w48 == id) {
                e->w4 = -1;
                e->w34 = -1;
                e->w48 = -1;
                e->w4C = -1;
            }
        }
    }
}
/* localdecomp:end func_L39_0066AAA0 */
