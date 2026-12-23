#include "common.h"

/* localdecomp:start func_L40_00423E90 */
typedef int Q_00423E90 __attribute__((mode(TI)));

typedef union Buf_00423E90 {
    u8 b[8];
    u32 w[2];
    u16 h[4];
    f32 f[4];
    Q_00423E90 q;
} Buf_00423E90;

typedef struct Ent_00423E90 {
    s16 h0;
    u8 pad2[0x1E - 0x2];
    s16 h1E;
    u8 pad20;
    s8 b21;
    u8 pad22[0x80 - 0x22];
} Ent_00423E90;

typedef struct V_00423E90 {
    u8 pad0[0x78];
    s32 w78;
    s32 w7C;
    s32 w80;
} V_00423E90;

typedef struct G_00423E90 {
    u8 pad0[8];
    u32 w8;
} G_00423E90;

extern G_00423E90 D_001A5CD0;
extern u8 D_L40_003BFE20[];
extern u8 D_L40_003BFE21[];
extern u8 D_L40_003AA040[];
extern u8 D_L40_003AA041[];
__asm__(".extern D_L40_00247EC8, 16");
extern u32 D_L40_00247EC8;
extern Ent_00423E90 D_L40_003C2ED0[];

extern s32 func_L39_005F3488(s32, s32, void *, s32);
extern s32 func_L39_005F3718(s32, void *);
extern s32 func_L40_004224E0(u8 *a0);
extern s32 func_L40_00422540(u8 *a0);
extern s32 func_L40_00422550(u8 *);
extern s32 func_L40_00422560(u8 *a0);
extern void func_L39_00673540(void *, s32, s32);
extern s32 func_L39_00648AE0(u8 *, s32);
extern void func_L01_00451F60(s32, s32, s32);
extern void func_L40_003DA6A8(s32, u8 *);
extern s32 func_L39_00648840(void *, s32);
extern void func_L39_00648960(void *, s32);

/* Gives a pickup's content to a player. For a weapon pickup it adds the weapon's ammo
   (func_L39_00673540) and writes the new count in the scrambled field; for the health pickup it
   raises health to the maximum and shows a hint. It plays the pickup sound for the local
   console. The static decoders read values the game keeps scrambled in the player struct
   (+0x19E4, +0x19E6, +0x2476, +0x2554). @param pickup the pickup moby @param player the player
   @return 1 when given, 0 when the player is missing or dead */
s32 func_L40_00423E90(u8 *pickup, u8 *player) {
    V_00423E90 *pvar = *(V_00423E90 **)(pickup + 0x68);
    f32 health;
    f32 max_health;
    u32 x;
    s16 is_alive;

    if (player != 0) {
    f32 zero = 0.0f;
    {
        u8 *q = player + 0x2476;
        Buf_00423E90 buf;
        s32 n, k, m, i;
        u8 *d;
        if (*q == 0) {
            health = zero;
        } else {
            n = *q;
            k = ((u32)q - n) & 7;
            m = n + 1;
            d = buf.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = D_L40_003BFE20[m + ((k + i) & 7) * 255];
            }
            buf.w[0] ^= (u32)q;
            buf.w[1] ^= buf.w[0];
            health = buf.f[1];
        }
    }
    is_alive = zero < health;
    if ((u8)is_alive) {
    {
        u8 *q = player + 0x19E6;
        Buf_00423E90 buf;
        s32 n, k, m, i;
        u8 *d;
        if (*q == 0) {
            x = 0;
        } else {
            n = *q;
            k = ((u32)q - n) & 7;
            m = n + 1;
            d = buf.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = D_L40_003BFE20[m + ((k + i) & 7) * 255];
            }
            buf.w[0] ^= (u32)q;
            buf.w[1] ^= buf.w[0];
            x = buf.w[1];
        }
    }
    if ((x ^ 20) != 0) {
    if ((*(u32 *)player >> 28) == D_001A5CD0.w8) {
        s32 sound_handle = func_L39_005F3488(1, 0, pickup, 0x1ABA);
        {
            Buf_00423E90 sound_offset;
            sound_offset.q = 0;
            sound_offset.f[2] = 0.5f;
            func_L39_005F3718(sound_handle, &sound_offset);
        }
    }
    if (func_L40_004224E0(pickup)) {
        Ent_00423E90 *weapon_row;
        s32 i;
        func_L39_00673540(player + 0x1A40, pvar->w7C, 0);
        i = pvar->w7C;
        if (func_L39_00648AE0(player, i)) {
            weapon_row = D_L40_003C2ED0 + D_L40_003C2ED0[i].b21;
        } else {
            weapon_row = &D_L40_003C2ED0[i];
        }
        {
            u8 *q;
            s16 ammo;
            u8 *hk;
            Buf_00423E90 buf;
            u32 key;
            s32 k, m, j, swap;
            u8 *dp;

            q = (u8 *)(pvar->w7C + (u32)player); q += 0x1A52;
            ammo = weapon_row->h1E;
            hk = q;
            if (*q == 0) {
                *q = ++D_L40_003AA040[0];
            } else {
                swap = *q;
                *q = D_L40_003AA041[0];
                D_L40_003AA041[0] = swap;
            }
            key = ((u32 *)D_L40_003AA040)[((u32)hk * D_L40_00247EC8) % 418];
            k = ((u32)q - *q) & 7;
            buf.h[2] = ammo;
            buf.w[0] = (u32)q ^ key;
            buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
            m = *q + 1;
            dp = buf.b;
            for (j = 0; j < 24; j += 3) {
                D_L40_003AA040[((k + j) & 7) * 209 + m] = *dp++;
            }
        }
        if (player[0x1A14] != 0) {
            Ent_00423E90 *weapon_row2;
            i = pvar->w7C;
            if (func_L39_00648AE0(player, i)) {
                weapon_row2 = D_L40_003C2ED0 + D_L40_003C2ED0[i].b21;
            } else {
                weapon_row2 = &D_L40_003C2ED0[i];
            }
            func_L01_00451F60(weapon_row2->h0, -1, player[0x24C9]);
        }
    } else if (func_L40_00422540(pickup)) {
        Ent_00423E90 *weapon_row;
        s32 i;
        func_L39_00673540(player + 0x1A40, pvar->w80, 0);
        i = pvar->w80;
        if (func_L39_00648AE0(player, i)) {
            weapon_row = D_L40_003C2ED0 + D_L40_003C2ED0[i].b21;
        } else {
            weapon_row = &D_L40_003C2ED0[i];
        }
        {
            u8 *q;
            s16 ammo;
            u8 *hk;
            Buf_00423E90 buf;
            u32 key;
            s32 k, m, j, swap;
            u8 *dp;

            q = (u8 *)(pvar->w80 + (u32)player); q += 0x1A52;
            ammo = weapon_row->h1E;
            hk = q;
            if (*q == 0) {
                *q = ++D_L40_003AA040[0];
            } else {
                swap = *q;
                *q = D_L40_003AA041[0];
                D_L40_003AA041[0] = swap;
            }
            key = ((u32 *)D_L40_003AA040)[((u32)hk * D_L40_00247EC8) % 418];
            k = ((u32)q - *q) & 7;
            buf.h[2] = ammo;
            buf.w[0] = (u32)q ^ key;
            buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
            m = *q + 1;
            dp = buf.b;
            for (j = 0; j < 24; j += 3) {
                D_L40_003AA040[((k + j) & 7) * 209 + m] = *dp++;
            }
        }
        if (player[0x1A14] != 0) {
            Ent_00423E90 *weapon_row2;
            i = pvar->w80;
            if (func_L39_00648AE0(player, i)) {
                weapon_row2 = D_L40_003C2ED0 + D_L40_003C2ED0[i].b21;
            } else {
                weapon_row2 = &D_L40_003C2ED0[i];
            }
            func_L01_00451F60(weapon_row2->h0, -1, player[0x24C9]);
        }
    } else if (func_L40_00422550(pickup)) {
        if (pvar->w78 != 0) {
            func_L40_003DA6A8(pvar->w78, player);
            pvar->w78 = 0;
        }
        {
            u8 *q = player + 0x2554;
            Buf_00423E90 buf;
            s32 n, k, m, i;
            u8 *d;
            if (*q == 0) {
                max_health = 0.0f;
            } else {
                n = *q;
                k = ((u32)q - n) & 7;
                m = n + 1;
                d = buf.b;
                for (i = 0; i < 40; i += 5) {
                    *d++ = D_L40_003BFE20[m + ((k + i) & 7) * 255];
                }
                buf.w[0] ^= (u32)q;
                buf.w[1] ^= buf.w[0];
                max_health = buf.f[1];
            }
        }
        {
            u8 *q = player + 0x2476;
            u8 *hk = q;
            Buf_00423E90 buf;
            u32 key;
            s32 k, m, i, swap;
            u8 *d;
            if (*q == 0) {
                *q = ++D_L40_003BFE20[0];
            } else {
                swap = *q;
                *q = D_L40_003BFE21[0];
                D_L40_003BFE21[0] = swap;
            }
            key = ((u32 *)D_L40_003BFE20)[((u32)hk * D_L40_00247EC8) % 510];
            k = ((u32)q - *q) & 7;
            buf.w[0] = (u32)q ^ key;
            buf.f[1] = max_health;
            buf.w[1] ^= key;
            m = *q + 1;
            d = buf.b;
            for (i = 0; i < 40; i += 5) {
                D_L40_003BFE20[m + ((k + i) & 7) * 255] = *d++;
            }
        }
        if (player[0x1A14] != 0) {
            *(s32 *)(player + 0x2514) = 300;
            if (func_L39_00648840(player, 15) == 0) {
                func_L39_00648960(player, 15);
            } else {
                func_L01_00451F60(0x1250, -1, player[0x24C9]);
            }
        }
    } else {
        func_L40_00422560(pickup);
    }
    return 1;
    }
    }
    }
    return 0;
}
/* localdecomp:end func_L40_00423E90 */


/* localdecomp:start func_L40_00424540 */
#include "vu0.h"

extern s32 D_L40_0024112C;
extern s32 D_L40_00249848;
extern s32 D_L40_0024984C;
extern s32 D_L40_00248380;
extern s32 D_L40_00247710;
__asm__(".extern D_L40_00247710, 4");
extern s32 D_L40_00247714;
__asm__(".extern D_L40_00247714, 4");

struct L40_00424540_obj {
    u8 pad[0xAA];
    s16 type;
};

/* Effects of a pickup being broken or taken: a sound, expanding rings and, depending on how many
   were used recently (counters D_L40_00247714 and D_L40_00248380), debris pieces; then sets
   state 3 and clears the word at +0x98. @param moby the pickup moby @param unused not used
   @param source the hitting moby, or 0 */
void func_L40_00424540(u8 *moby, s32 unused, u8 *source) {
    extern s32 func_L39_005F33E0(s32, s32, void *);
    extern u8 *func_L01_004653B8(void *, s32, s32, f32, f32, f32, f32, f32);
    extern f32 func_L01_00448248(s32 *, s32, s32);
    extern void func_L01_00451FE0(void *, s32, u8 *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
    extern void func_L01_004450F0(void *, s32, s32);
    vu0_v4 pos;
    vu0_v4 dir;
    vu0_v4 zero;
    s32 i;
    s32 debris_count;
    s32 debris_mask;
    s32 frames_since_last;
    s32 sound_handle;

    if (abs_asm(D_L40_0024112C - D_L40_00249848) >= 2) {
        sound_handle = func_L39_005F33E0(0, 0, moby);
        *(vu0_q *)&dir = 0;
        dir.z = 0.5f;
        func_L39_005F3718(sound_handle, &dir);
        D_L40_00249848 = D_L40_0024112C;
    }
    if (abs_asm(D_L40_0024112C - D_L40_0024984C) >= 2) {
        D_L40_0024984C = D_L40_0024112C;
    }
    *(vu0_q *)&pos = *(vu0_q *)(moby + 0x10);
    pos.z = pos.z + 0.3f;
    func_L01_004653B8(&pos, 1, 0x40808080, 0.3f, 1.01f, 1.075f, 0.05f, 50000.0f);
    for (i = 0; i < 5; i++) {
        func_L01_004653B8(&pos, 1, 0x40808080, 0.3f, 1.01f, 1.07f, 0.05f, 50000.0f);
    }
    if (source != 0) {
        *(vu0_q *)&dir = *(vu0_q *)(source + 0x10);
    } else {
        qzero(&dir);
        dir.z = 1.0f;
    }
    frames_since_last = abs_asm(D_L40_0024112C - D_L40_00247710);
    if (frames_since_last >= 0xC9) {
        D_L40_00247710 = D_L40_0024112C;
        D_L40_00247714 = 0;
    } else if (D_L40_0024112C != D_L40_00247710) {
        func_L01_00448248(&D_L40_00247714, 0, frames_since_last >> 2);
        D_L40_00247710 = D_L40_0024112C;
    }
    if (D_L40_00248380 >= 0xFB && D_L40_00247714 < 5) {
        debris_count = 4;
    } else if (D_L40_00248380 >= 0xC9 && D_L40_00247714 < 10) {
        debris_count = 3;
    } else if (D_L40_00248380 >= 0x97 && D_L40_00247714 < 15) {
        debris_count = 2;
    } else {
        debris_count = 0;
        if (D_L40_00248380 >= 0x65) {
            debris_count = D_L40_00247714 < 20;
        }
    }
    if (debris_count != 0) {
        debris_mask = 0;
        D_L40_00247714 = D_L40_00247714 + debris_count;
        switch (((struct L40_00424540_obj *)moby)->type) {
        case 0x1FF:
        case 0x1ABA:
        case 0x1ABB:
        case 0x1ABC:
        case 0x1ABD:
        case 0x1ABE:
        case 0x1ABF:
        case 0x1AC0:
        case 0x1AC1:
        case 0x1AF2:
        case 0x1B09:
        case 0x1B0A:
        case 0x1B0B:
        case 0x1B4B:
            switch (debris_count) {
            case 1:
                debris_mask = 1;
                break;
            case 2:
                debris_mask = 5;
                break;
            case 3:
            default:
                debris_mask = 0x25;
                break;
            }
            break;
        case 0x1F5:
        case 0x200:
            debris_mask = (1 << (debris_count - 1)) - 1;
            if (!(debris_mask < 0x10)) {
                debris_mask = 0xF;
            }
            break;
        }
        if (debris_mask != 0) {
            qzero(&zero);
            func_L01_00451FE0(moby, debris_mask, (u8 *)&zero, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        }
    }
    *(u16 *)(moby + 0x34) = *(u16 *)(moby + 0x34) | 1;
    func_L01_004450F0(moby, 3, -1);
    *(s32 *)(moby + 0x98) = 0;
    moby[0xBC] = 0xC;
}
/* localdecomp:end func_L40_00424540 */
