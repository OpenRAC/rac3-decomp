#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L40_00413978 */

typedef union { u8 b[8]; u32 w[2]; } Buf_00413978;
typedef struct {
    s32 target;
    s32 path;
    u8 p8[4];
    s32 sound;
    vu0_v4 push[8];
    vu0_v4 spot[8];
    s32 a110[8];
    s32 step[8];
    s32 camera_volume_active[8];
    s32 camera_volume[8];
    u8 *owner[8];
    f32 len[8];
} V_00413978;
typedef struct { u8 p0[0xD0]; u8 in_use; u8 pD1[0xB]; u8 *owner; } Slot_00413978;

extern s32 D_L40_00241128;
extern u8 *D_L40_00248500;
__asm__(".extern D_L40_00248500, 4");
extern u8 *D_L40_0024845C;
__asm__(".extern D_L40_0024845C, 4");
extern u8 D_001FE020[];
extern u8 *D_L40_00249330[] __attribute__((section(".sdata")));
extern u8 D_L40_003BFE20[];
extern f32 D_L40_00247480[] __attribute__((section(".sdata")));
extern f32 D_L40_00247490[] __attribute__((section(".sdata")));

/* Unscrambles the byte-keyed value stored at q: gathers 8 bytes from a table picked by the key
   byte and the address, XORs them with the address and returns the second word; 0 when the key
   byte is 0. */
static __inline__ u32 decode_00413978(u8 *field) {
    Buf_00413978 buf;
    s32 key, phase, base, i;
    u8 *out;
    u32 a, b;

    if (*field == 0) return 0;
    key = *field;
    phase = ((u32)field - key) & 7;
    base = key + 1;
    out = buf.b;
    for (i = 0; i < 40; i += 5) {
        *out++ = D_L40_003BFE20[base + ((phase + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)field;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

/* swingshot_anchor_update: Moby update of a swing anchor that players grab (probably the Swingshot point; the name is a guess from the tutorial hint 0x13 it shows).
 * State 0 points it at its target moby or path point, state 1 plays its sound and, for each of the 8 players: when the player has this moby as its lock (+0x2CC) it fixes the grab point (func_L40_00414200), shows the hint and
 * (on button state 0x83 and team 0) moves the grab spot round a ring of 12 steps; for a player already attached it pulls the player towards the spot (velocity set to a push vector of length len - 0.5).
 * The static helper decodes a scrambled byte of the player struct (+0x19E4).
 * @param m the anchor moby.
 */
void func_L40_00413978(u8 *moby) {
    extern void func_003C2880(void *);
    extern f32 func_0038D160(f32, f32);
    extern f32 func_0038CED8(void *);
    extern f32 func_0038CF38(void *, void *);
    extern f32 func_0038CE68(void *, void *);
    extern void func_0038CFB8(void *, void *, f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern void func_L01_004450F0(void *, s32, s32);
    extern s32 func_L39_005F33E0(s32, s32, void *);
    extern void func_L01_003F2AF8(s32, s32);
    extern void func_L40_00414200(void *, void *);
    extern s32 func_L39_00648840(void *, s32);
    extern void func_L39_00648960(void *, s32);
    extern void func_L11_00348CA0(void *);
    V_00413978 *anchor = *(V_00413978 **)(moby + 0x68);
    s32 i;
    s32 j;
    u8 *target_record;
    f32 half;

    if (D_L40_00241128 == 2) {
        return;
    }
    switch (moby[0x20]) {
    case 0:
        if (anchor->target != -1) {
            target_record = (u8 *)(anchor->target * 128 + (s32)D_L40_00248500);
            *(f32 *)(moby + 0xF8) = func_0038D160(*(f32 *)(moby + 0x10) - *(f32 *)(target_record + 0x30),
                                               *(f32 *)(moby + 0x14) - *(f32 *)(target_record + 0x34));
        } else if (anchor->path == anchor->target) {
            func_003C2880(moby);
            return;
        } else {
            target_record = (u8 *)((anchor->path << 8) + (s32)D_L40_0024845C);
            *(f32 *)(moby + 0xF8) = func_0038D160(*(f32 *)(moby + 0x10) - *(f32 *)(target_record + 0x10),
                                               *(f32 *)(moby + 0x14) - *(f32 *)(target_record + 0x14));
        }
        *(u16 *)(moby + 0x34) |= 0x2000;
        for (j = 0; j < 8; j++) {
            anchor->step[j] = (*(s16 *)(moby + 0xB2) + j) % 8;
            anchor->a110[j] = -1;
            anchor->camera_volume[j] = 0;
            anchor->owner[j] = 0;
        }
        moby[0x30] = 0xFF;
        *(s16 *)(moby + 0x32) = 0x80;
        moby[0x62] = 0x40;
        anchor->sound = -1;
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (anchor->sound == -1 || ((Slot_00413978 *)(D_001FE020 + (anchor->sound << 7)))->owner != moby
            || ((Slot_00413978 *)(D_001FE020 + (anchor->sound << 7)))->in_use == 0) {
            anchor->sound = func_L39_005F33E0(0, 4, moby);
        }
        half = 0.5f;
        for (i = 0; i < 8; i++) {
            u8 *player = D_L40_00249330[i];
            f32 pull_length, distance;

            if (player == 0) {
                continue;
            }
            if (anchor->owner[i] == player) {
                if ((decode_00413978(player + 0x19E4) ^ 0x83) == 0) {
                    vu0_v4 offset;

                    pull_length = func_0038CED8(&anchor->push[i]);
                    if (func_0038CF38(player + 0xA0, &anchor->spot[i]) < half) {
                        pull_length = 0.0f;
                    } else {
                        distance = 0.0f;
                        if (pull_length != distance) {
                            vec_sub_ba(&offset, &anchor->spot[i], player + 0xA0);
                            offset.z = distance;
                            if (func_0038CE68(&offset, &anchor->push[i]) < distance) {
                                pull_length = 0.0f;
                            }
                        }
                    }
                    func_0038CFB8(&anchor->push[i], &anchor->push[i], pull_length - anchor->len[i]);
                    func_0038CFB8(player + 0x120, player + 0x120, 0.0f);
                    *(vu0_v4 *)(player + 0x130) = *(vu0_v4 *)((u8 *)anchor->push + i * 16);
                    *(f32 *)(player + 0x13C) = 0.0f;
                } else {
                    if (anchor->camera_volume_active[i] != 0) {
                        *(s16 *)(anchor->camera_volume[i] + 0x1A) = 0;
                        if (player[0x1A14] != 0) {
                            func_L01_003F2AF8(player[0x24C9], anchor->camera_volume[i]);
                        }
                        anchor->camera_volume_active[i] = 0;
                    }
                    anchor->owner[i] = 0;
                }
                continue;
            }
            if (*(u8 **)(player + 0x2CC) == moby) {
                func_L40_00414200(moby, &anchor->spot[i]);
                *(f32 *)(player + 0x2498) = (anchor->spot[i].z - *(f32 *)(player + 0xA8)) + 6.0f;
                if (func_L39_00648840(player, 0x13) == 0) {
                    func_L39_00648960(player, 0x13);
                }
            }
            if ((decode_00413978(player + 0x19E4) ^ 0x83) == 0 && *(u8 **)(player + 0x2CC) == moby && *(s32 *)(player + 0x2F0) == 0) {
                vu0_v4 offset;
                vu0_v4 to_spot;

                func_L39_005F33E0(1, 0, moby);
                if (++anchor->step[i] >= 12) {
                    anchor->step[i] = 0;
                }
                distance = D_L40_00247480[anchor->step[i] % 4];
                offset.x = func_0038D098(D_L40_00247490[anchor->step[i]]) * distance;
                offset.y = func_0038D0B0(D_L40_00247490[anchor->step[i]]) * distance;
                offset.z = 0.0f;
                vec_add_ba(&anchor->spot[i], &anchor->spot[i], &offset);
                distance = func_0038CF38(player + 0xA0, &anchor->spot[i]);
                pull_length = *(f32 *)(player + 0x249C);
                pull_length = pull_length * 0.000400000019f;
                pull_length = pull_length * distance;
                pull_length = pull_length * half;
                pull_length = pull_length / *(f32 *)(player + 0x2498);
                vec_sub_ab(&to_spot, &anchor->spot[i], player + 0xA0);
                to_spot.z = 0.0f;
                func_0038CFB8(&anchor->push[i], &to_spot, sqrt_asm((pull_length + pull_length) * distance));
                func_0038CFB8(player + 0x120, player + 0x120, 0.0f);
                anchor->len[i] = pull_length;
                anchor->owner[i] = player;
            }
        }
        break;
    }
    if (moby[0x31] != 0) {
        func_L11_00348CA0(moby);
    }
}
/* localdecomp:end func_L40_00413978 */
