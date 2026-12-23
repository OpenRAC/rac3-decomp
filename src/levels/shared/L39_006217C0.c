#include "common.h"

/* declared by functions of L39_00621600.c, which this file was cut from */
extern u8 D_L39_004997E0[];

/* localdecomp:start func_L39_006217C0 */
/* log: v1 (shared locals across the three decode blocks) 127 diff, of which ~1 nop before div.s
   (needs config/levels/divs_nops.txt row, not mine to add). v2: per-block locals. */
typedef union Buf_006217C0 {
    u8 b[8];
    u32 w[2];
} Buf_006217C0;

typedef int u128_6217C0 __attribute__((mode(TI)));
extern u8 D_L39_004997E0[];
extern s32 D_L39_0025F758 __attribute__((section(".data")));
extern u128_6217C0 D_L39_0025F760[];
extern s32 func_L39_00631A20(u8 *, s32, f32 *);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038CF00(void *, void *);
extern s32 func_L39_00634E58(u8 *, s32, f32, f32);
extern s32 func_L39_005B8928(s32);
extern s32 func_L39_006212E8(void *);

/* Sets the pitch at which the hero holds his weapon (+0xDF4, with a sideways value at +0xDF0)
   when the current item aims: from the ground slope, a wall or object ahead, or the hero's own
   pitch, clamped. One item kind copies the result on to +0xD40 to +0xD88. */
void func_L39_006217C0(u8 *hero) {
    f32 pitch;
    f32 forced_pitch;
    f32 side;
    f32 probe_length;
    f32 probe_height;
    s32 held_item;
    s32 aim_type;
    s32 item;

    hero[0x1A08] = 0;
    {
        Buf_006217C0 buf;
        u8 *p = hero + 0x1A17;
        if (*p == 0) {
            aim_type = 0;
        } else {
            s32 n = *p;
            s32 m = n + 1;
            s32 k = ((s32)p - n) & 7;
            u8 *d = buf.b;
            s32 i;
            u32 b;
            for (i = 0; i < 24; i += 3) {
                *d++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
            }
            buf.w[0] ^= (u32)p;
            b = buf.w[1] ^ buf.w[0];
            buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
            aim_type = buf.b[4];
        }
    }
    if (aim_type == 0) return;
    if (*(s16 *)(hero + 0x348) != 0) return;
    if (hero[0x1A0B] != 0) return;
    pitch = 0.0f;
    forced_pitch = pitch;
    func_L39_00631A20(hero, (*(u8 **)(hero + 0x2524))[0x43], &forced_pitch);
    if (forced_pitch != pitch) return;
    probe_length = hero[0x1A08] ? 1.5999999f : 1.3f;
    probe_height = hero[0x1A07] ? 0.7f : 0.57f;
    if (*(s32 *)(hero + 0x1310) == 2) {
        pitch = func_0038DAB8(*(f32 *)(hero + 0x1200), 0.17453292f);
        if (pitch > 0.34906584f) pitch = 0.34906584f;
        if (pitch < -1.3962634f) pitch = -1.3962634f;
        if (hero[0x1A05] != 0) pitch = func_0038DAB8(pitch, -0.15707964f);
    } else {
        if (func_L39_00634E58(hero, 0, probe_height, probe_length)) {
            if (!(hero[0x1A07] && D_L39_0025F758 && func_L39_005B8928(D_L39_0025F758))) {
                pitch = func_0038CF00(hero + 0xA0, D_L39_0025F760);
                pitch = (1.3f - (pitch - *(f32 *)(hero + 0x1F4))) / 1.3f * 1.25f * -1.2217305f;
                if (pitch > -0.5235988f) pitch = -0.5235988f;
                if (pitch < -1.2217305f) pitch = -1.2217305f;
            }
            hero[0x1A08] = 1;
        }
        if (*(s32 *)(hero + 0x1310) == 1) {
            f32 min_pitch = -1.3962634f;
            f32 max_pitch = 0.34906584f;
            if (hero[0x1A08] == 0 || *(f32 *)(hero + 0x1200) < pitch) {
                pitch = *(f32 *)(hero + 0x1200);
                if (pitch > max_pitch) {
                    pitch = max_pitch;
                } else if (pitch < min_pitch) {
                    pitch = min_pitch;
                }
                hero[0x1A08] = 0;
                item = func_L39_006212E8(hero);
                if (hero[0x1A05] != 0) {
                    pitch = func_0038DAB8(pitch, -0.1134464f);
                } else {
                    s32 state2;
                    u8 *p = hero + 0x19E6;
                    if (*p == 0) {
                        state2 = 0;
                    } else {
                        Buf_006217C0 buf;
                        s32 n = *p;
                        s32 m = n + 1;
                        s32 k = ((s32)p - n) & 7;
                        u8 *d = buf.b;
                        s32 i;
                        for (i = 0; i < 40; i += 5) {
                            *d++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
                        }
                        buf.w[0] ^= (u32)p;
                        buf.w[1] ^= buf.w[0];
                        state2 = buf.w[1];
                    }
                    if (state2 == 0) {
                        if ((u32)(item - 3) < 2 || item == 0x13 || item == 0x12) {
                            pitch = func_0038DAB8(pitch, 0.14835298f);
                        }
                    }
                }
            }
        }
    }
    if (pitch == 0.0f) return;
    side = 0.0f;
    held_item = -1;
    if (*(s32 *)(hero + 0x474) == 2) held_item = *(s32 *)(hero + 0x478);
    if (held_item == 4) {
        side = pitch * -0.00997331f;
        if (side > 0.6981317f) side = 0.6981317f;
    }
    if (*(s32 *)(hero + 0x1310) == 2) {
        *(f32 *)(hero + 0xE34) = 0.43200004f;
        *(f32 *)(hero + 0xE38) = 1.296f;
    } else {
        *(f32 *)(hero + 0xE34) = 0.072000004f;
        *(f32 *)(hero + 0xE38) = 0.43200004f;
    }
    *(f32 *)(hero + 0xDF4) = pitch;
    *(f32 *)(hero + 0xDF0) = side;
    {
        s32 aim_type_again;
        Buf_006217C0 buf;
        u8 *p = hero + 0x1A17;
        if (*p == 0) {
            aim_type_again = 0;
        } else {
            s32 n = *p;
            s32 m = n + 1;
            s32 k = ((s32)p - n) & 7;
            u8 *d = buf.b;
            s32 i;
            u32 b;
            for (i = 0; i < 24; i += 3) {
                *d++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
            }
            buf.w[0] ^= (u32)p;
            b = buf.w[1] ^ buf.w[0];
            buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
            aim_type_again = buf.b[4];
        }
        if ((aim_type_again ^ 2) == 0) {
            *(f32 *)(hero + 0xD84) = *(f32 *)(hero + 0xE34);
            *(f32 *)(hero + 0xD88) = *(f32 *)(hero + 0xE38);
            *(f32 *)(hero + 0xD44) = *(f32 *)(hero + 0xDF4);
            *(f32 *)(hero + 0xD40) = *(f32 *)(hero + 0xDF0);
        }
    }
}
/* localdecomp:end func_L39_006217C0 */
