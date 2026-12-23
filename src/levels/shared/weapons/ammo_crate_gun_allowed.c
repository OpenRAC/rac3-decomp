#include "common.h"

/* localdecomp:start func_L01_00443EA0 */
extern u8 D_L01_001FDBD0[];
extern u8 *D_L01_001FD180[];

/* Copies the settings of one class's interface data (bytes, several words and a list) from class
   `src_class` to class `dst_class`; does nothing if they are the same. */
void func_L01_00443EA0(s32 dst_class, s32 src_class) {
    u8 *src;
    u8 *dst;
    s32 i;

    if (dst_class == src_class) {
        return;
    }
    src = D_L01_001FD180[D_L01_001FDBD0[src_class]];
    dst = D_L01_001FD180[D_L01_001FDBD0[dst_class]];
    dst[0xC] = src[0xC];
    dst[0xA] = src[0xA];
    dst[0xD] = src[0xD];
    *(s32 *)(dst + 0x18) = *(s32 *)(src + 0x18);
    *(s32 *)(dst + 0x1C) = *(s32 *)(src + 0x1C);
    *(s32 *)(dst + 0x28) = *(s32 *)(src + 0x28);
    i = 0;
    if (src[0xC] != 0) {
        s32 *dst_words;
        s32 *src_words;

        dst_words = (s32 *)(dst + 0x48);
        src_words = (s32 *)(src + 0x48);
        do {
            *dst_words = *src_words;
            i++;
            src_words++;
            dst_words++;
        } while (i < src[0xC]);
    }
}
/* localdecomp:end func_L01_00443EA0 */

/* localdecomp:start func_L01_00443F50 */
/* Returns 0 for the items that ammo crates never supply, else 1. */
s32 func_L01_00443F50(s32 item) {
    s32 allowed = 0;
    if (item != 22 && item != 167 && item != 192 && item != 193 && item != 194 && item != 195 && item != 196 && item != 111 && item != 87) {
        allowed = item != 151;
    }
    return allowed;
}
/* localdecomp:end func_L01_00443F50 */

/* localdecomp:start func_L01_00443FB0 */
typedef struct Entry_00443FB0 {
    u8 pad[0x8A];
    u16 count;
    u8 tail[0x64];
} Entry_00443FB0;
extern u8 D_001425C0[];
extern s32 D_001427F0[];
extern u8 D_00142CA0[];
extern u8 D_L01_002C5600[];
/* Picks what an ammo crate gives: a random owned, crate-allowed gun that uses ammo, preferring
   those not full. Writes the item to `out_item` and returns 1, or 2 one time in five; returns 0
   if no gun qualifies. */
s32 func_L01_00443FB0(s32 crate, s32 *out_item) {
    extern s32 func_L01_00443F50(s32 a0);
    extern s32 func_00382468(s32 limit);
    s32 i;
    s32 candidates;
    s32 not_full;
    s32 result = 1;
    candidates = not_full = 0;
    for (i = 0; i < 156; i++) {
        if (D_00142CA0[i] && ((Entry_00443FB0 *)(D_L01_002C5600 + D_001425C0[i] * 240))->count && func_L01_00443F50(i)) {
            if (D_001427F0[i] < ((Entry_00443FB0 *)(D_L01_002C5600 + D_001425C0[i] * 240))->count) not_full++;
            candidates++;
        }
    }
    if (!candidates) return 0;
    if (not_full) {
        s32 pick = func_00382468(not_full);
        for (i = 0; i < 156; i++) {
            if (D_00142CA0[i] && ((Entry_00443FB0 *)(D_L01_002C5600 + D_001425C0[i] * 240))->count &&
                D_001427F0[i] < ((Entry_00443FB0 *)(D_L01_002C5600 + D_001425C0[i] * 240))->count && func_L01_00443F50(i)) {
                if (pick == 0) {
                    *out_item = i;
                    goto selected;
                }
                pick--;
            }
        }
    } else {
        s32 pick = func_00382468(candidates);
        s32 j;
        for (j = 0; j < 156; j++) {
            if (D_00142CA0[j] && ((Entry_00443FB0 *)(D_L01_002C5600 + D_001425C0[j] * 240))->count && func_L01_00443F50(j)) {
                if (pick == 0) {
                    *out_item = j;
                    goto selected;
                }
                pick--;
            }
        }
    }
selected:
    if (!func_00382468(5)) result = 2;
    return result;
}
/* localdecomp:end func_L01_00443FB0 */

/* localdecomp:start func_L01_00444200 */
extern s32 func_L01_0041A4F0(void);
extern void func_003E54E0(s32 a);
extern u8 D_00142660[];

/* Counts a challenge-mode kill toward the next bolt multiplier step, raising the multiplier
   (with its HUD display) once enough have been made. The multiplier stops at 20. */
void func_L01_00444200(void)
{
    u8 *record;

    if (func_L01_0041A4F0() != 0) {
        record = D_00142660;
        if (record[0x5A] + 1 < 0x14) {
            record[0x5B] = record[0x5B] + 1;
            if (((record[0x5B] & 0xFF) << 1) >= record[0x5A] + 1) {
                func_003E54E0(0x96);
                record[0x5B] = 0;
                record[0x5A] = record[0x5A] + 1;
            }
        }
    }
}
/* localdecomp:end func_L01_00444200 */

/* localdecomp:start func_L01_00444288 */
typedef struct { s16 classes[4]; u8 pad[16]; } Row_00444288;
extern Row_00444288 D_L01_001DA5A8[];
extern u16 D_001A1F18[][2];
/* Adds one to a per-group tally for the moby's class: finds which of 64 four-class groups it
   belongs to and increments that group's counter 0 or 1 (by `mode`), up to 9999. */
void func_L01_00444288(u8 *moby,s32 mode) {
    s32 group=-1;
    s32 i,j;
    s32 class_id=*(s16 *)(moby+0xaa);
    for(i=0;i<64;i++) {
        for(j=0;j<4;j++) {
            if(class_id==D_L01_001DA5A8[i].classes[j]) {
                group=i;
                break;
            }
        }
        if(group!=-1) break;
    }
    if(group!=-1) {
        u16 *tally;
        if(mode==0) tally=&D_001A1F18[group][0];
        else if(mode==1) tally=&D_001A1F18[group][mode];
        else return;
        if(*tally<9999) ++*tally;
    }
}
/* localdecomp:end func_L01_00444288 */

/* localdecomp:start func_L01_00444350 */
__asm__(".extern D_L01_001D7BE0, 4");
extern s32 D_L01_001D7BE0;
extern s32 D_001A2018[];
extern s16 D_L01_002C4F60[];
extern s16 D_L01_002C4FE8[];

/* Returns the bolts for a kill in the running challenge: a base value per challenge, reduced by
   a tenth for every so many kills already made, down to a tenth. */
s32 func_L01_00444350(void) {
    s32 challenge = D_L01_001D7BE0;
    s32 step = D_001A2018[challenge] / D_L01_002C4F60[challenge];

    if (step >= 10) {
        step = 9;
    }
    return (1.0f - step * 0.1f) * D_L01_002C4FE8[challenge];
}
/* localdecomp:end func_L01_00444350 */

/* localdecomp:start func_L01_004443E8 */
typedef struct {
    u8 pad0[0x10];
    f32 pos[3];
    u8 pad1C[0x24 - 0x1C];
    u8 *cls;
    u8 pad28[0x7F - 0x28];
    u8 hits;
    u8 pad80[0xB0 - 0x80];
    u8 kind;
    u8 flags;
    s16 id;
    s16 b4;
    u16 b6;
} M_004443E8;
typedef struct {
    u8 pad0[0x80];
    f32 pos[4];
    u8 pad90[0x25C4 - 0x90];
    s32 state;
    u8 pad25C8[0x25E4 - 0x25C8];
    u8 mode;
    u8 pad25E5[0x25F3 - 0x25E5];
    u8 b25F3;
    u8 pad25F4[0x28C8 - 0x25F4];
    u8 xp_shift;
} H_004443E8;
typedef struct {
    u8 pad0[8];
    s32 w8;
    u8 pad0C[0x34 - 0xC];
    s32 w34;
    s32 w38;
    s32 w3C;
} S_004443E8;
typedef struct {
    u8 pad0[0x7B];
    u8 b7B;
    u8 pad7C[0xE4 - 0x7C];
    u8 bE4;
} T_004443E8;
typedef struct {
    u8 pad0[0x17];
    u8 b17;
} R_004443E8;
typedef struct {
    u8 pad0[1];
    u8 b1;
    u8 pad2[0xF0 - 2];
} Rec_004443E8;

extern H_004443E8 D_001A4BE0;
extern u8 D_001426BA[];
extern T_004443E8 D_001426E0;
extern u8 D_001BBE90[];
extern u8 D_001BBC40[];
extern s32 D_00142DE0[];
extern s32 D_001D545C;
extern u8 D_L01_001D60C8[] __attribute__((section(".sdata")));
extern u8 D_L01_001D60D0[] __attribute__((section(".sdata")));
extern u8 D_L01_001D60D8[] __attribute__((section(".sdata")));
extern u8 D_L01_001D60E0[] __attribute__((section(".sdata")));
extern s16 D_L01_001D60E8;
extern s16 D_L01_001D60EA;
extern f32 D_L01_001DAA34;
__asm__(".extern D_L01_001D7BE0, 4");
extern s32 D_L01_001DFF40;
extern u8 D_L01_001DFE80[] __attribute__((section(".sdata")));
extern M_004443E8 *D_L01_001E0200[2];
extern s32 D_L01_0021FF38[][0x9C];
typedef struct {
    u8 p0[0x464];
    u8 x464[1];
} K_004443E8;
extern K_004443E8 D_L01_00236B90;
extern K_004443E8 D_L01_00237800;
extern f32 D_L01_002F1600[];

extern s32 func_003C4B50(M_004443E8 *);
extern R_004443E8 *func_00382348(M_004443E8 *);
extern void func_003E4D10(s32);
extern s32 func_00382498(s32, s32);
extern f32 func_0038CF00(void *, void *);
extern void func_L01_0044D360(M_004443E8 *, s32, s32, s32, f32, s32, s32);
extern s32 func_00381FF0(s32);
extern void func_L01_00415D40(s32, s32, s32, s32);
extern void func_L01_00415C98(s32, s32);
extern s32 func_003A0EC0(s32, s32, s32, s32, u8 *);

/* from rac2-decomp's func_002A6C58 */
void func_L01_004443E8(M_004443E8 *moby, s32 hit_flags, s32 killer) {
    S_004443E8 *bank_p;
    s32 xp_mult;
    u16 b6;
    s32 f400;
    s32 f100;
    s32 f1000;
    s32 tracked;
    s32 bolts;
    s32 banked_bolts;
    s32 banked_xp;
    s32 flags;
    f32 xp;
    f32 hero_mult;
    s32 i;
    R_004443E8 *damage;

    if (moby->id < 0) {
        return;
    }
    if (moby->flags & 0x80) {
        return;
    }
    moby->hits++;
    xp_mult = 1;
    if (moby->cls != 0 && moby->cls[0x46] == 5) {
        xp_mult = (D_001426BA[0] + 1) << D_001A4BE0.xp_shift;
        func_L01_00444288((u8 *)moby, 0);
        func_L01_00444200();
    } else if (func_003C4B50(moby) != 0) {
        xp_mult = (D_001426BA[0] + 1) << D_001A4BE0.xp_shift;
    }
    b6 = moby->b6;
    f100 = hit_flags & 0x100;
    hero_mult = xp_mult;
    tracked = 1;
    f1000 = hit_flags & 0x1000;
    f400 = hit_flags & 0x400;
    while (tracked >= 0 && moby != D_L01_001E0200[tracked]) {
        tracked--;
    }
    if (b6 != 0 || D_L01_001D7BE0 != -1) {
        if (D_001A4BE0.mode != 1 && D_001A4BE0.mode != 2) {
            banked_bolts = (((S_004443E8 *)D_00142660)->w38 + 0x31) / 0x32;
            if (D_L01_001D7BE0 != -1 && tracked < 0 && func_003C4B50(moby) == 0) {
                bolts = func_L01_00444350();
            } else {
                s32 b = D_001BBE90[(moby->id >> 1) + (D_001D545C << 10)];
                if ((moby->id & 1) ? (b >> 4) & 8 : b & 8) {
                    bolts = func_L01_004006C8(D_L01_001D60E0, moby->b6, moby->id);
                } else {
                    bolts = func_L01_004006C8(D_L01_001D60D8, moby->b6, moby->id);
                }
            }
            bolts <<= D_001A4BE0.xp_shift;
            if (func_L01_0041A4F0() != 0) {
                f32 fb = bolts;
                s32 v;
                if (D_001D545C != 7 || D_001426E0.b7B == 0) {
                    v = fb * D_L01_002F1600[D_001D545C];
                } else {
                    v = fb * D_L01_001DAA34;
                }
                bolts = v;
            }
            damage = func_00382348(moby);
            if (damage != 0 && damage->b17 != 0xFF &&
                (func_L01_0041A4F0() != 0 || ((Rec_004443E8 *)D_L01_002C5600)[D_001425C0[damage->b17]].b1 != 4)) {
                if (tracked >= 0) {
                    s32 total_damage = 0;
                    for (i = 0; i < 0x9C; i++) {
                        total_damage += D_L01_0021FF38[tracked][i];
                    }
                    if (total_damage != 0) {
                        f32 per_damage = (f32)(bolts + banked_bolts) * (1.0f / (f32)total_damage);
                        s32 j;
                        for (j = 0; j < 0x9C; j++) {
                            f32 v = per_damage * (f32)D_L01_0021FF38[tracked][j];
                            if (v > 2147483648.0f) {
                                v = 2147483648.0f;
                            }
                            D_00142DE0[j] += (s32)v;
                        }
                    }
                    D_L01_001E0200[tracked] = 0;
                } else {
                    D_00142DE0[damage->b17] += bolts + banked_bolts;
                }
            }
            bank_p = (S_004443E8 *)D_00142660;
            bank_p->w38 -= banked_bolts;
            if (func_L01_0041A4F0() != 0 || bank_p->w8 < 100) {
                bank_p->w34 += bolts + banked_bolts;
            }
            func_003E4D10(0x258);
        }
    }
    banked_xp = 0;
    if (f1000 == 0) {
        banked_xp = (((S_004443E8 *)D_00142660)->w3C + 0x31) / 0x32;
        ((S_004443E8 *)D_00142660)->w3C -= banked_xp;
    }
    if (D_L01_001D7BE0 != -1) {
        xp = func_00382498(D_L01_001D60E8, D_L01_001D60EA);
        if (tracked >= 0) {
            xp *= 10.0f;
        }
    } else {
        s32 b = D_001BBE90[(moby->id >> 1) + (D_001D545C << 10)];
        if ((moby->id & 1) ? (b >> 4) & 8 : b & 8) {
            xp = func_L01_004006C8(D_L01_001D60D0, moby->b4, moby->id);
        } else {
            xp = func_L01_004006C8(D_L01_001D60C8, moby->b4, moby->id);
        }
    }
    if (moby->id >= 0 && !(moby->flags & 0x80)) {
        s32 kind;
        if (D_L01_001D7BE0 != -1 && func_003C4B50(moby) == 0) {
            D_001A2018[D_L01_001D7BE0]++;
        }
        if (moby->id & 1) {
            u8 *p = &D_001BBE90[(moby->id >> 1) + (D_001D545C << 10)];
            if (((*p >> 4) & 7) != 7) {
                *p += 0x10;
            }
        } else {
            u8 *p = &D_001BBE90[(moby->id >> 1) + (D_001D545C << 10)];
            if ((*p & 7) != 7) {
                *p += 1;
            }
        }
        D_L01_00236B90.x464[moby->id] = moby->kind + 2;
        kind = moby->kind;
        if (kind == 0xFF || (!(D_L01_001DFE80[(u8)kind] & 0x80) && (D_001BBC40[(u8)kind + D_001D545C * 16] & 0x80))) {
            D_L01_00237800.x464[moby->id] = kind + 2;
        }
    }
    xp *= hero_mult;
    xp += banked_xp;
    flags = 1;
    if (f100) {
        flags = 5;
    }
    if (D_001A4BE0.b25F3 != 0 || (hit_flags & 0x200)) {
        flags |= 2;
    }
    if (D_001A4BE0.state == 0x10 && func_0038CF00(D_001A4BE0.pos, moby->pos) < 4.0f) {
        flags |= 2;
    }
    if (f400) {
        flags |= 0x10;
    }
    flags |= 8;
    if (D_L01_001DFF40 < 100) {
        flags |= 2;
    }
    if (xp < 0.0f) {
        xp = 0.0f;
    }
    if (xp > 0.0f) {
        s32 spread = 0;
        if (xp >= 8.0f) {
            spread = xp * 0.25f;
        } else if (xp >= 2.0f) {
            spread = 1;
        }
        func_L01_0044D360(moby, (s32)xp - spread, (s32)xp + spread, flags, 0.0f, -1, killer);
    }
    if (D_001426E0.bE4 == 0 && func_L01_0041A4F0() != 0) {
        s32 a = func_00381FF0(0x8DE);
        func_L01_00415D40(a, 0, func_00381FF0(0x827), 1);
        func_L01_00415C98(0x40, 0);
        func_003A0EC0(4, 1, 10, 0, 0);
        D_001426E0.bE4 = 1;
    }
}
/* localdecomp:end func_L01_004443E8 */
