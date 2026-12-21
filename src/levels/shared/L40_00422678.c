#include "common.h"

/* declared by functions of L40_00420998.c, which this file was cut from */
extern s32 func_L40_00422540(u8 *a0);

/* localdecomp:start func_L40_00422678 */
extern void func_L01_004450F0(u8 *, s32, s32);
extern void func_L40_00422570(u8 *);
extern s32 func_L40_00422550(u8 *);
extern void func_L40_00423CB0(u8 *);

/* moby_revive_to_idle: puts a structure moby back to its idle, visible state: state 1, class flags and hit mask restored, attached child removed, health at pVar +0x30 set to 1.0; a class 0x1AF2 moby also runs func_L40_00423CB0. Ignores mobys in state 0xFE or 0xFD.
 * @param moby the moby */
void func_L40_00422678(u8 *moby) {
    u8 *vars;

    if (moby == 0) {
        return;
    }
    if (moby[32] == 254) {
        return;
    }
    if (moby[32] == 253) {
        return;
    }
    vars = *(u8 **)(moby + 104);
    func_L01_004450F0(moby, 1, -1);
    *(u16 *)(moby + 52) &= 0xFFBE;
    *(u16 *)(moby + 52) |= *(u16 *)(*(u8 **)(moby + 36) + 68) & 0x1000;
    *(s32 *)(moby + 152) = *(s32 *)(*(u8 **)(moby + 36) + 16);
    moby[168] = 255;
    func_L40_00422570(moby);
    *(f32 *)(vars + 48) = 1.0f;
    *(u16 *)(moby + 52) |= 0x1000;
    if (func_L40_00422550(moby) != 0) {
        func_L40_00423CB0(moby);
    }
}
/* localdecomp:end func_L40_00422678 */

/* localdecomp:start func_L40_00422730 */
extern void func_L40_00422678(u8 *);
extern s32 func_L40_00422608(u8 *);

/* moby_try_revive: when func_L40_00422608 allows it, marks pVar +0x84 and sets the revive delay (+0x70, 30000 for a moby already running, else 30); a running moby is also revived at once (moby_revive_to_idle). Ignores mobys in state 0xFE or 0xFD.
 * @param moby the moby */
void func_L40_00422730(u8 *moby, s32 arg1, s32 arg2) {
    u8 *vars;

    if (moby == 0) {
        return;
    }
    if (moby[32] == 254) {
        return;
    }
    if (moby[32] == 253) {
        return;
    }
    vars = *(u8 **)(moby + 104);
    if (moby[32] == 254) {
        return;
    }
    if (moby[32] == 253) {
        return;
    }
    if (func_L40_00422608(moby) == 0) {
        return;
    }
    *(s32 *)(vars + 0x84) = 1;
    if (func_L40_00422550(moby) != 0) {
        func_L40_00423CB0(moby);
    }
    if (moby[32] != 0) {
        *(s32 *)(vars + 0x70) = 30000;
        ((void (*)(u8 *, s32, s32))func_L40_00422678)(moby, arg1, arg2);
    } else {
        *(s32 *)(vars + 0x70) = 30;
    }
}
/* localdecomp:end func_L40_00422730 */

/* localdecomp:start func_L40_004227F8 */
extern s32 D_L40_00247718[2] __attribute__((section(".sdata")));
extern s32 D_L40_00247720[2] __attribute__((section(".sdata")));
/* moby_net_var_lookup: a net-sync table callback: for var id 0x4027571 returns the table D_L40_00247718, for 0x4027572 D_L40_00247720 (size 4 in *out_size); else 0.
 * @return the table pointer, or 0 */
s32 *func_L40_004227F8(u8 *moby, s32 var_id, s32 *out_size) {
    s32 *r = 0;
    switch (var_id) {
    case 0x4027571:
        r = D_L40_00247718;
        *out_size = 4;
        break;
    case 0x4027572:
        r = D_L40_00247720;
        *out_size = 4;
        break;
    }
    return r;
}
/* localdecomp:end func_L40_004227F8 */

/* localdecomp:start func_L40_00422848 */
extern s32 func_L39_0066DD30(s32, s32, s32);
/* moby_event_pending_kind0_copy: same as moby_event_pending_kind0 (func_L40_0041E458), a second copy of the test.
 * @return 1 or 0 */
s32 func_L40_00422848(s32 moby) {
    return func_L39_0066DD30(moby, 0, 0) != 0;
}
/* localdecomp:end func_L40_00422848 */

/* localdecomp:start func_L40_00422870 */
extern f32 func_L01_0040E548(void *, void *);
extern s32 func_L39_0066DCC8(s32 a0, s32 a1, s32 a2, s32 a3);
extern s32 func_L40_00422540(u8 *a0);
extern s32 func_L40_00545BF0(void);
extern s32 func_L39_00672208(s32);
extern s32 func_0019D510(void);
extern s32 func_L39_00672118(u32);
extern s32 func_L39_00672190(s32);
extern void func_L39_00662AA0(s32 a0, void *a1, s32 a2);
extern u8 *D_L40_00249330[8] __attribute__((section(".sdata")));
extern u8 *D_L40_00241640;

/* moby_send_use_event: queues a kind-0 event on the moby with a delay of 250 when the player is not within 2 of it, or another player is within about 4.5 of that player, else 0. For a class 0x1F1E moby it also writes one extra byte: a random other player slot picked from the match setting byte D_L40_00241640 +0x199.
 * @param moby the moby
 * @param player the user */
void func_L40_00422870(u8 *moby, u8 *player) {
    s32 delay = 0;
    s32 i;
    s32 j;
    u8 *other_player;
    s32 event;
    u8 allowed_bits;
    s32 k;
    s32 n;
    s32 me;
    u8 buf[1];

    if (player == 0 || !(func_L01_0040E548(player + 0xA0, moby + 0x10) < 4.0f)) {
        delay = 250;
    } else {
        for (i = 0; i < 8; i++) {
            other_player = D_L40_00249330[i];
            if (other_player != 0 && other_player != player && func_L01_0040E548(player + 0xA0, other_player + 0xA0) < 20.0f) {
                delay = 250;
                break;
            }
        }
    }
    event = func_L39_0066DCC8((s32)moby, 0, 0, delay);
    if (func_L40_00422540(moby) != 0) {
        allowed_bits = D_L40_00241640[0x199];
        k = 0;
        n = func_L40_00545BF0();
        if (func_L39_00672208(1) != 0) {
            n--;
        }
        if (n >= 2) {
            k = func_0019D510() % n;
        }
        me = func_L39_00672118(1);
        for (j = 0; j < 8; j++) {
            if (j != me && ((allowed_bits >> j) & 1)) {
                if (k == 0) {
                    break;
                }
                k--;
            }
        }
        buf[0] = func_L39_00672190(j);
        func_L39_00662AA0(event, buf, 1);
    }
}
/* localdecomp:end func_L40_00422870 */
