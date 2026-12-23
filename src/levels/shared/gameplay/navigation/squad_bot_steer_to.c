#include "common.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_003EEC40;

typedef struct {
    u8 b[16];
} B_003EEE80;
typedef struct {
    u8 pad0[8];
    s32 id;
    u8 pad0C[0x11C];
    s32 time;
} G_003EEE80;
typedef union {
    u8 b[8];
    u32 w[2];
} Buf_003EEE80;

/* localdecomp:start func_L40_003EEC40 */
#include "vu0.h"


__asm__(".extern D_L40_00246DFC, 4");
__asm__(".extern D_L40_00246D38, 4");
extern f32 D_L40_00246DFC;
extern f32 D_L40_00246D38;
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038CEA8(void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern s32 func_L40_00482190(void *, void *, s32, f32, f32, f32);

/* Moves a squad bot one frame towards its destination at pVar +0x2E0. The velocity at +0x110 is
   pulled towards the destination, damped, and pushed away from the followed player (+0x340) when
   closer than 1.1. When the move is blocked for 0x12 frames in a row (counter at +0x290) the bot
   snaps to the destination. A squad leader (pVar +0x264 = 0x539) just takes the position in
   leader_pos. */
void func_L40_003EEC40(u8 *moby, u8 *leader_pos) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    V_003EEC40 delta;
    f32 len;
    f32 player_distance;
    f32 arrive_scale;
    V_003EEC40 *delta_ptr;

    if (*(s32 *)(pvars + 0x264) == 0x539) {
        *(u128_t *)(moby + 0x10) = *(u128_t *)leader_pos;
        return;
    }
    delta_ptr = &delta;
    player_distance = func_0038CF38(moby + 0x10, pvars + 0x340);
    vec_sub_ab(delta_ptr, pvars + 0x2E0, moby + 0x10);
    len = func_0038CEA8(delta_ptr);
    arrive_scale = 0.020000001f;
    if (len < D_L40_00246DFC * arrive_scale) {
        return;
    }
    func_0038CE20(&delta, &delta, 0.048f);
    vec_sub_ab(&delta, &delta, pvars + 0x110);
    if (D_L40_00246D38 < player_distance) {
        func_0038CE20(&delta, &delta, 0.1872f);
    } else {
        func_0038CE20(&delta, &delta, 0.36f);
    }
    delta.z = delta.z * 0.88f;
    vec_add_ab(pvars + 0x110, pvars + 0x110, &delta);
    if (func_L40_00482190(moby, pvars + 0x110, 0, 0.7f, 0.4f, 0.0f) != 0) {
        if (10.0f < len) {
            *(s32 *)(pvars + 0x290) += 1;
            if (*(s32 *)(pvars + 0x290) >= 0x12) {
                *(u128_t *)(moby + 0x10) = *(u128_t *)(pvars + 0x2E0);
                *(s32 *)(pvars + 0x290) = 0;
            }
        }
    } else {
        *(s32 *)(pvars + 0x290) = 0;
    }
    len = 1.1f;
    if (player_distance < len) {
        f32 delta = len - player_distance;
        f32 away_angle = func_0038D160(*(f32 *)(pvars + 0x340) - *(f32 *)(moby + 0x10),
                              *(f32 *)(pvars + 0x344) - *(f32 *)(moby + 0x14));
        *(f32 *)(pvars + 0x110) -= delta * func_0038D098(away_angle) * 0.14400001f;
        delta *= func_0038D0B0(away_angle);
        delta *= 0.14400001f;
        *(f32 *)(pvars + 0x114) -= delta;
    }
}
/* localdecomp:end func_L40_003EEC40 */

/* localdecomp:start func_L40_003EEE80 */
#include "vu0.h"

#define F32(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define S32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define U16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define U8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define PTR(p, o) (*(u8 **)((u8 *)(p) + (o)))


extern G_003EEE80 D_001A5CD0;
extern s32 D_001A5DF8[];
__asm__(".extern D_L40_00246D90, 4");
extern f32 D_L40_00246D90;
__asm__(".extern D_L40_00246D94, 4");
extern f32 D_L40_00246D94;
__asm__(".extern D_L40_00246E04, 4");
extern s32 D_L40_00246E04;
extern s32 D_L40_0024112C;
extern s32 D_L40_00249750[2];
extern u8 *D_L40_0025B998[];
extern u8 D_L40_003BFE20[];

extern u8 *func_L39_0066C3C8(u8 *, void *);
extern void func_L40_003F0B28(u8 *, s32);
extern u8 *func_L39_0061BFB0(s32);
extern s32 func_L40_0053DAE8(s32, s32);
extern void func_L40_003ED980(u8 *, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L40_003F1660(u8 *, s32, s32, s32);
extern void func_L39_005F2FF8(void *, s32);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern void func_L40_003F0D58(u8 *);
extern f32 func_0038CF00(void *, void *);
extern s32 func_L40_0053F018(u8 *);
extern u8 *func_L39_0066C2B8(void);
extern s32 func_L39_0066C280(s32, s32, s32, s32, u8 *);
extern void func_L40_0053F068(u8 *, s32, s32);
extern void func_L40_0053F038(u8 *, s32);
extern s32 func_L39_0066C1F0(s32);
extern void func_L40_003EDC68(u8 *, s32, s32);
extern void func_L40_003F19E0(void *);
extern void func_L40_003F17E0(u8 *);
extern void func_L40_003F1568(u8 *);
extern void func_L39_0066C470(s32);
extern void func_L40_0053F6E0(u8 *);
extern u8 *func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L40_003F11C8(u8 *, s32);
extern u8 *func_L40_0053E760(s32, void *, s32, s32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);


/* Decodes a value the game keeps scrambled in the player struct: the byte at q selects 8 bytes
   of the table D_L40_003BFE20, which are XORed with the address to give the second word. Returns
   0 when the byte is 0. */
static inline u32 dec_3EEE80(u8 *scrambled) {
    u32 value;
    u32 key;

    if (*scrambled == 0) {
        value = 0;
    } else {
        Buf_003EEE80 buf;
        u8 *out;
        u32 first_word;
        s32 shift;
        s32 table_base;
        s32 j;

        key = *scrambled;
        shift = ((u32)scrambled - key) & 7;
        table_base = key + 1;
        out = buf.b;
        for (j = 0; j < 40; j += 5) {
            *out++ = D_L40_003BFE20[table_base + ((shift + j) & 7) * 255];
        }
        first_word = buf.w[0] ^ (u32)scrambled;
        value = buf.w[1] ^ first_word;
        buf.w[0] = first_word;
        buf.w[1] = value;
    }
    return value;
}

/* Returns 1 when the block at player +0x2530 has its +0x27B flag set and the scrambled byte at
   +0x19E4 decodes to 0x31, else 0. */
static inline s32 hit31_3EEE80(u8 *player) {
    u8 *block = PTR(player, 0x2530);
    u16 hit;

    if (block != 0 && block[0x27B] != 0) {
        hit = 0;
        if ((dec_3EEE80(player + 0x19E4) ^ 0x31) == 0) {
            hit++;
        }
    } else {
        hit = 0;
    }
    return hit;
}

/* Decodes the scrambled float at player +0x2476 and returns whether it is above zero, probably
   whether the player still has health. */
static inline s32 alive_3EEE80(u8 *player) {
    u8 *scrambled = player + 0x2476;
    f32 health;
    f32 zero;

    zero = 0.0f;
    if (*scrambled == 0) {
        health = zero;
    } else {
        Buf_003EEE80 buf;
        u8 *out;
        u32 first_word;
        u32 key;
        s32 shift;
        s32 table_base;
        s32 j;

        key = *scrambled;
        shift = ((u32)scrambled - key) & 7;
        table_base = key + 1;
        out = buf.b;
        for (j = 0; j < 40; j += 5) {
            *out++ = D_L40_003BFE20[table_base + ((shift + j) & 7) * 255];
        }
        first_word = buf.w[0] ^ (u32)scrambled;
        buf.w[0] = first_word;
        buf.w[1] = buf.w[1] ^ first_word;
        health = *(f32 *)&buf.w[1];
    }
    {
        s32 ok = health > zero;
        return ok;
    }
}

/* Handles the network messages and follow logic of one squad bot. Type 1 updates by argument: 0
   follow this player (pVar +0x304 and +0x29C), 1 set the target (+0x308, -1 for none), 2 a hop
   (destination +0x2D0, direction +0x370, velocity +0x380), 3 path node (+0x280), 4 killed (state
   0x1B), 5 respawn at a position, 6 release the squad, 7 aim point (+0x390). Type 2 destroys the
   bot (state 0x1C); types 4 and 5 are the ownership claim and hand-over. It then starts the hop
   when due, follows the player's hero (or blows the bot up when the player is dead) and, in
   state 0xC, tests sight to the target every 8th or 32nd frame, by moby address. uid is the
   bot's guber UID. */
void func_L40_003EEE80(s32 uid, u8 *moby) {
    u8 *guber = PTR(moby, 0x90);
    u8 *pvars = PTR(moby, 0x68);
    u8 *msg;
    u8 *player;

    if (U8(moby, 0x20) == 0x1C) {
        msg = PTR(guber, 0x38);
        while (msg != 0) {
            msg = func_L39_0066C3C8(msg, guber + 0x38);
        }
        return;
    }
    msg = PTR(guber, 0x38);
    while (msg != 0) {
        u8 *hdr = msg + 8;
        if (D_001A5CD0.time < S32(hdr, 8)) {
            msg = PTR(msg, 0x84);
            continue;
        }
        switch (S32(msg, 8)) {
        case 1: {
            u8 *data = msg + 0x18;
            switch (S32(hdr, 0xC)) {
            case 0: {
                S32(pvars, 0x304) = S32(data, 0);
                S32(pvars, 0x29C) = S32(data, 0);
                S32(pvars, 0x2B4) = D_001A5CD0.time;
                func_L40_003F0B28(moby, S32(pvars, 0x304));
                player = func_L39_0061BFB0(S32(pvars, 0x29C));
                if (player != 0 && PTR(player, 0x2558) != 0 && S32(pvars, 0x2C0) == -1) {
                    func_L40_0053DAE8(uid, S32(PTR(PTR(player, 0x2558), 4), 0x40));
                    S32(pvars, 0x2C0) = S32(PTR(PTR(player, 0x2558), 4), 0x40);
                }
                {
                    s32 t = -1;
                    if (player != 0 && PTR(player, 0x2558) != 0) {
                        t = S32(PTR(PTR(player, 0x2558), 4), 0x40);
                    }
                    func_L40_003ED980(moby, t);
                }
                func_L01_004450F0(moby, 0x17, -1);
                break;
            }
            case 1: {
                s32 new_target;
                new_target = S32(data, 0);
                S32(pvars, 0x308) = new_target;
                if (new_target == -1) {
                    if (S32(pvars, 0x29C) != 0) {
                        func_L01_004450F0(moby, 0x17, -1);
                    } else {
                        func_L01_004450F0(moby, 1, -1);
                    }
                } else {
                    if (U8(moby, 0x20) == 0x1B) {
                        break;
                    }
                    func_L01_004450F0(moby, 0xC, -1);
                }
                break;
            }
            case 2: {
                B_003EEE80 tmp;
                vu0_q a[1];
                vu0_q b[1];
                vu0_v4 d;
                {
                    tmp = *(B_003EEE80 *)data;
                    vec_sub_ab(&d, pvars + 0x2D0, &tmp);
                    data += 0x10;
                    b[0] = *(vu0_q *)&d;
                    a[0] = *(vu0_q *)&d;
                    *(vu0_q *)(pvars + 0x2D0) = *(vu0_q *)&tmp;
                    *(B_003EEE80 *)(pvars + 0x370) = *(B_003EEE80 *)data;
                    data += 0x10;
                    *(B_003EEE80 *)(pvars + 0x380) = *(B_003EEE80 *)data;
                    ((struct { u8 _p[0x2B4]; s32 v; } *)pvars)->v = S32(data, 0x10);
                    if (!(D_L40_00246D90 < (f32)(D_001A5CD0.time - S32(pvars, 0x2B4)))) {
                        U8(moby, 0x20) = 0x18;
                    }
                }
                break;
            }
            case 3:
                S32(pvars, 0x280) = S32(data, 0);
                break;
            case 4:
                func_L01_004450F0(moby, 0x1B, -1);
                func_L40_003F1660(moby, 0, 0, 8);
                S32(moby, 0x98) = 0;
                U16(moby, 0x34) = (U16(moby, 0x34) | 0x41) & ~0x1000;
                func_L39_005F2FF8(moby, 1);
                break;
            case 5: {
                u8 *t;
                func_L01_004450F0(moby, 0x17, -1);
                t = PTR(moby, 0x24);
                U16(moby, 0x34) &= ~0x41;
                U16(moby, 0x34) |= U16(t, 0x44) & 0x1000;
                S32(moby, 0x98) = S32(t, 0x10);
                F32(moby, 0x10) = F32(data, 0);
                data += 4;
                F32(moby, 0x14) = F32(data, 0);
                F32(moby, 0x18) = F32(data, 4) + 1.3f;
                F32(moby, 0x18) = func_003C3D30(moby + 0x10, 0, 0, 0.5f);
                S32(pvars, 0x2B4) = D_001A5CD0.time;
                break;
            }
            case 6:
                func_L40_003F0D58(moby);
                break;
            case 7: {
                B_003EEE80 tmp;
                {
                    tmp = *(B_003EEE80 *)data;
                    func_0038CF00(pvars + 0x390, &tmp);
                    func_0038CF00(pvars + 0x390, moby + 0x10);
                    *(vu0_q *)(pvars + 0x390) = *(vu0_q *)&tmp;
                    if (U8(moby, 0x20) == 1) {
                        func_L01_004450F0(moby, 3, -1);
                    }
                }
                break;
            }
            }
            msg = func_L39_0066C3C8(msg, guber + 0x38);
            break;
        }
        case 2:
            func_L01_004450F0(moby, 0x1C, -1);
            func_L39_0066C3C8(msg, guber + 0x38);
            return;
        case 4:
            if (func_L40_0053F018(moby) != 0 && U8(pvars, 0x33C) == 0) {
                u8 *reply;
                u8 *reply_cursor;
                U8(pvars, 0x33C) = 1;
                S32(pvars, 0x26C) = S32(msg, 0x18);
                reply = func_L39_0066C2B8();
                if (reply == 0) {
                    return;
                }
                reply_cursor = reply + func_L39_0066C280(5, uid, D_001A5CD0.time + 0x1F4, S32(hdr, 0xC), reply);
                *(s32 *)reply_cursor = S32(pvars, 0x26C);
                reply_cursor += 4;
                *(s32 *)reply = reply_cursor - reply;
            }
            msg = func_L39_0066C3C8(msg, guber + 0x38);
            break;
        case 5: {
            u8 *data;
            U8(pvars, 0x33C) = 1;
            data = msg + 0x18;
            if (S32(hdr, 0xC) != D_001A5CD0.id) {
                func_L40_0053F068(moby, S32(hdr, 0xC), S32(hdr, 8));
            } else {
                func_L40_0053F038(moby, S32(hdr, 8));
                S32(pvars, 0x300) = 2;
                U8(pvars, 0x33D) = 0;
                if (func_L39_0066C1F0(D_L40_00249750[0]) == 0) {
                    D_L40_00249750[0] = uid;
                } else {
                    D_L40_00249750[1] = uid;
                }
            }
            S32(pvars, 0x26C) = S32(data, 0);
            msg = func_L39_0066C3C8(msg, guber + 0x38);
            break;
        }
        default:
            msg = func_L39_0066C3C8(msg, guber + 0x38);
            break;
        }
    }
    if (U8(moby, 0x20) == 0x18 && D_L40_00246D94 < (f32)(D_001A5DF8[0] - S32(pvars, 0x2B4))) {
        if (S16(pvars, 0x254) != 0) {
            U8(moby, 0x20) = 0x19;
        } else {
            U8(moby, 0x20) = 0x17;
        }
        {
            f32 z = F32(moby, 0x18);
            *(vu0_q *)(moby + 0x10) = *(vu0_q *)(pvars + 0x2D0);
            F32(moby, 0x18) = z;
        }
        *(vu0_q *)(moby + 0xF0) = *(vu0_q *)(pvars + 0x370);
        *(vu0_q *)(pvars + 0x110) = *(vu0_q *)(pvars + 0x380);
        if (D_L40_00246E04 == 1) {
            {
                vu0_v4 tmp;
                {
                    *(vu0_q *)&tmp = *(vu0_q *)(pvars + 0x2D0);
                    func_L40_003F19E0(&tmp);
                }
            }
            {
                vu0_v4 tmp;
                {
                    *(vu0_q *)&tmp = *(vu0_q *)(pvars + 0x370);
                    func_L40_003F19E0(&tmp);
                }
            }
        }
        S32(pvars, 0x12C) = D_L40_0024112C - 1;
    }
    if (S32(pvars, 0x304) != 0) {
        if (U8(moby, 0x20) == 0x17 || U8(moby, 0x20) == 0x19) {
            s32 now = D_001A5DF8[0];
            if (D_L40_00246D90 < (f32)(now - S32(pvars, 0x2B4))) {
                S32(pvars, 0x2B4) = now;
                U8(moby, 0x20) = 0x18;
                func_L40_003EDC68(moby, uid, func_L40_0053F018(moby));
                return;
            }
        }
        player = func_L39_0061BFB0(S32(pvars, 0x29C));
        if (player != 0 && (dec_3EEE80(player + 0x19E6) ^ 0x14) != 0 && (u8)hit31_3EEE80(player) == 0 && (u8)alive_3EEE80(player)) {
            *(vu0_q *)(pvars + 0x340) = *(vu0_q *)(PTR(player, 0x2524) + 0x10);
            F32(pvars, 0x240) = F32(PTR(player, 0x2524), 0xF8);
            if (S16(pvars, 0x254) == 1) {
                if (U8(moby, 0x20) == 0x17) {
                    func_L01_004450F0(moby, 0x19, -1);
                }
            } else if (U8(moby, 0x20) == 0x19) {
                func_L01_004450F0(moby, 0x17, -1);
            }
            if (S32(pvars, 0x264) == 0x539) {
                func_L40_003F17E0(moby);
            }
        } else if (player != 0 && ((dec_3EEE80(player + 0x19E6) ^ 0x14) == 0 || (u8)hit31_3EEE80(player) != 0) && U8(moby, 0x20) != 0x1C) {
            u8 *explosion;
            func_L40_003F1568(moby);
            func_L39_0066C470(uid);
            func_L40_0053F6E0(moby);
            explosion = func_L01_003303B8(moby + 0x10, 0, 5, 5, 5, 10, 10, 3, 1.0f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0, 0x1010000, 0,
                                  0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            if (explosion != 0) {
                PTR(explosion, 0xB8) = moby;
            }
            func_L01_004450F0(moby, 0x25, -1);
            S32(moby, 0x98) = 0;
            U16(moby, 0x34) = (U16(moby, 0x34) | 0x41) & ~0x1000;
            func_L39_005F2FF8(moby, 1);
            return;
        }
        func_L40_003F11C8(moby, uid);
    }
    if (U8(moby, 0x20) != 0xC || S32(pvars, 0x308) == 0) {
        return;
    }
    if (((u32)S32(pvars, 0x29C) >> 28) == D_001A5CD0.id) {
        func_L39_0061BFB0(S32(pvars, 0x29C));
    }
    if (S32(pvars, 0x308) == -1) {
        if (S32(pvars, 0x304) != 0) {
            func_L01_004450F0(moby, 0x17, -1);
        } else {
            func_L01_004450F0(moby, 1, -1);
        }
    }
    PTR(pvars, 0x230) = func_L40_0053E760(S32(pvars, 0x308), pvars + 0x220, -1, 1);
    if (PTR(pvars, 0x230) == 0) {
        S16(pvars, 0x234) = 0;
        return;
    }
    {
        vu0_v4 b;
        vu0_v4 a;
        {
            vu0_v4 *target_ptr;
            b = *(vu0_v4 *)(pvars + 0x220);
            a = *(vu0_v4 *)(moby + 0x10);
            b.z += 0.1f;
            a.z += 0.5f;
            target_ptr = &b;
            if (S16(pvars, 0x234) == 1) {
                vu0_v4 *eye_ptr;
                if ((D_L40_0024112C & 0x1F) != (((s32)moby >> 8) & 0x1F)) {
                    return;
                }
                eye_ptr = &a;
                if (func_0038CF00(eye_ptr, target_ptr) < 50.0f) {
                    if (func_003D3CB0(eye_ptr, target_ptr, 0, moby, 0) == 0 ||
                        (D_L40_0025B998[0] != 0 && D_L40_0025B998[0] == PTR(pvars, 0x230))) {
                        S16(pvars, 0x234) = 1;
                    } else {
                        S16(pvars, 0x234) = 0;
                    }
                } else {
                    S16(pvars, 0x234) = 0;
                }
            } else {
                vu0_v4 *eye_ptr;
                if ((D_L40_0024112C & 7) != (((s32)moby >> 8) & 7)) {
                    return;
                }
                eye_ptr = &a;
                if (func_0038CF00(eye_ptr, target_ptr) < 50.0f) {
                    if (func_003D3CB0(eye_ptr, target_ptr, 0, moby, 0) == 0 ||
                        (D_L40_0025B998[0] != 0 && D_L40_0025B998[0] == PTR(pvars, 0x230))) {
                        S16(pvars, 0x234) = 1;
                    } else {
                        S16(pvars, 0x234) = 0;
                    }
                } else {
                    S16(pvars, 0x234) = 0;
                }
            }
        }
    }
}
/* localdecomp:end func_L40_003EEE80 */

/* localdecomp:start func_L40_003EFC00 */
#include "vu0.h"
__asm__(".extern D_L40_00246D94, 4");
extern f32 D_L40_00246D94;
extern s32 D_001A5DF8[];
extern void func_0038CE20(void *d, void *s, f32 k);
extern f32 func_0038CEA8(void *);
extern f32 func_0038D160(f32, f32);
extern void func_L40_003F1E48(u8 *m, void *p, f32 yaw);

/* Sets a hopping squad bot's per-frame velocity to the flat vector to its destination divided by
   the frames left in the hop (timed from pVar +0x2B4), and turns it towards the destination. */
void func_L40_003EFC00(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 to_dest;
    s32 frames_left;
    f32 speed;
    f32 yaw;
    f32 step;

    vec_sub_ba(&to_dest, pvars + 0x2D0, moby + 0x10);
    frames_left = *(s32 *)(pvars + 0x2B4) + (s32)D_L40_00246D94 - D_001A5DF8[0];
    frames_left = (s32)(frames_left * 0.06f);
    to_dest.z = 0.0f;
    if (frames_left <= 0) {
        frames_left = 0;
    }
    frames_left += 1;
    step = 1.0f / frames_left;
    func_0038CE20(pvars + 0x110, &to_dest, step);
    speed = func_0038CEA8(pvars + 0x110);
    if (speed == 0.0f) {
        *(s32 *)(pvars + 0x250) -= 1;
    } else {
        yaw = func_0038D160(*(f32 *)(pvars + 0x2D0) - *(f32 *)(moby + 0x10), *(f32 *)(pvars + 0x2D4) - *(f32 *)(moby + 0x14));
        if (frames_left != 1) {
            func_L40_003F1E48(moby, pvars + 0x2D0, yaw);
        } else {
            func_L40_003F1E48(moby, pvars + 0x2D0, yaw);
        }
        *(s32 *)(pvars + 0x250) -= 1;
    }
}
/* localdecomp:end func_L40_003EFC00 */
