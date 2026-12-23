#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00677740 (src/levels/shared/L39_006774F0.c) */
extern s32 func_L39_006775E8_00674D58(s32, s32, s32, u8 *);
extern s32 net_msg_player_state_mp_us(s32, s32, void *, u8 *);
extern u8 hero_value_decode_table_us[];
extern void func_0038CC88_00674D58(void *, void *, s32);
extern void func_0038CC88_00674D58(void *, void *, s32);

/* localdecomp:start func_L39_00674D58 */
/* same check-byte scramble as func_L39_006775E8_00674D58 */
extern u8 hero_value_decode_table_us[];
extern void func_0038CC88_00674D58(void *, void *, s32);
extern u8 *mp_player_find_by_client(void *, s32);
extern s32 pad_history_unpack(s32, void *);
extern void func_0019B0D0(void *, void *);

/* Decodes an obfuscated check byte on a menu object found via `mp_player_find_by_client` and, when it
 * allows, computes a result code (0x18 plus an offset from `pad_history_unpack`) and passes the data
 * to func_0019B0D0; returns the code. */
s32 net_msg_player_state_mp_us(s32 a0, s32 a1, void *a2, u8 *a3) {
    u8 buf[0x98];
    u8 *globals;
    u8 *p;
    s32 x;
    s16 flag;
    s32 i;
    long t;
    s32 ret = 0x18;

    if ((u32)a3 & 3) {
        func_0038CC88_00674D58(buf, a3, 0x98);
        a3 = buf;
    }
    globals = mp_player_find_by_client(a2, (*(u32 *)(a3 + 0x14) >> 25) & 1);
    flag = 0;
    if (globals != 0) {
        u32 sb[2];
        u8 *b;
        p = globals + 0x19E4;
        x = 0;
        t = *p;
        if (t != 0) {
            s32 m;
            s32 k;
            s32 n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)sb;
            for (i = 0; i < 40; i += 5) {
                *b++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
            }
            sb[0] ^= (u32)p;
            sb[1] ^= sb[0];
            x = sb[1];
        }
        if ((x ^ 0x92) != 0) {
            s32 *q = *(s32 **)(globals + 0x2558);
            if (q != 0) {
                if (q[1] != 0) {
                    flag++;
                }
            }
        }
    }
    if ((u8)flag) {
        void *q = *(void **)(globals + 0x2558);
        s32 r = pad_history_unpack(*(u32 *)(a3 + 0x14) >> 28, a3 + 0x18);
        ret = r + 0x18;
        if (*(u32 *)(a3 + 0x14) & 0x1000000) {
            ret = r + 0x29;
        }
        func_0019B0D0(q, a3);
    }
    return ret;
}
/* localdecomp:end func_L39_00674D58 */
