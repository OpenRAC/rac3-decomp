#include "common.h"

/* localdecomp:start func_L40_005164F0 */
/* decode loop as in func_L39_0055AD78 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 p0[0x34];
    s32 (*f34)(u8 *, s32, s32, s32, s32);
} VT_005164F0;
extern u8 D_L40_003BFE20[];

/* player_start_vehicle_board: starts a player boarding a vehicle: stores the spot (+0x13C0) and heading (+0x13CC), clears +0x13D0, and, unless the scrambled state byte at +0x19E4 already says state 100, 0x65 or 0x66,
 * switches the player to state 0x66 through its vtable (+0x34), sets +0x13D4 and records the vehicle moby (+0x13DC) and the kind (+0x13D8, 0x32).
 * @param player the player record
 * @param position where it stood
 * @param vehicle the vehicle moby
 * @param board_kind 0x32 from the pad
 * @param facing heading */
void func_L40_005164F0(u8 *player, u128_t *position, s32 vehicle, s32 board_kind, f32 facing) {
    s32 x;

    *(u128_t *)(player + 0x13C0) = *position;
    *(f32 *)(player + 0x13CC) = facing;
    *(s32 *)(player + 0x13D0) = 0;
    *(s32 *)(player + 0x13D4) = 0;
    {
        u8 *p = player + 0x19E4;
        if (*p == 0) {
            x = 0;
        } else {
            u32 buf[2];
            u8 *b;
            s32 i;
            s32 n = *p;
            s32 m = n + 1;
            s32 k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = D_L40_003BFE20[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x = buf[1];
        }
    }
    if ((x ^ 100) == 0) {
        return;
    }
    {
        u8 *p = player + 0x19E4;
        if (*p == 0) {
            x = 0;
        } else {
            u32 buf[2];
            u8 *b;
            s32 i;
            s32 n = *p;
            s32 m = n + 1;
            s32 k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = D_L40_003BFE20[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x = buf[1];
        }
    }
    if ((x ^ 0x65) == 0) {
        return;
    }
    {
        u8 *p = player + 0x19E4;
        if (*p == 0) {
            x = 0;
        } else {
            u32 buf[2];
            u8 *b;
            s32 i;
            s32 n = *p;
            s32 m = n + 1;
            s32 k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = D_L40_003BFE20[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x = buf[1];
        }
    }
    if ((x ^ 0x66) == 0) {
        return;
    }
    (*(VT_005164F0 **)(player + 0x14))->f34(player, 0x66, 2, 0, 1);
    *(s32 *)(player + 0x13D4) = 1;
    *(s32 *)(player + 0x13DC) = vehicle;
    *(s32 *)(player + 0x13D8) = board_kind;
}
/* localdecomp:end func_L40_005164F0 */
