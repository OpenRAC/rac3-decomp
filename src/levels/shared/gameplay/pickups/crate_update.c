#include "common.h"

/* localdecomp:start func_L01_0033AC58 */
__asm__(".extern D_L01_001DCFB8, 4");
extern s32 D_L01_001DCFB8;
/* Interface table getter: for kind 1 writes 28 to size_out and returns D_L01_001DCFB8, else
   returns 0. Probably the crate class's. */
s32 *func_L01_0033AC58(s32 class_id, s32 kind, s32 *size_out) {
    if (kind == 1) {
        *size_out = 28;
        return &D_L01_001DCFB8;
    }
    return 0;
}
/* localdecomp:end func_L01_0033AC58 */

/* localdecomp:start func_L01_0033AC78 */
#include "vu0.h"
typedef unsigned long U64_0033AC78;
typedef int Q_0033AC78 __attribute__((mode(TI)));
typedef struct {
    u8 pad[0x28C];
    u8 *p28c;
    u8 *p290;
    u8 p294[0x35C - 0x294];
    u8 *p35c;
    u8 p360[0x36E - 0x360];
    s16 s36e;
    u8 p370[0x538 - 0x370];
    u8 *p538;
    u8 p53c[0x25C0 - 0x53C];
    u8 *p25c0;
    u8 p25c4[8];
    s32 i25cc;
} Hero_0033AC78;
extern s32 D_001D545C_sda;
__asm__(".extern D_001D545C_sda, 4");
extern s32 D_L01_001DFB40;
__asm__(".extern D_L01_001DFB40, 16");
extern Hero_0033AC78 D_001A4BE0;
extern s32 D_001A5E08[];
extern s32 D_001A71AC[];
extern u8 D_L01_001EEA80[];
extern void func_003C2880(void *);
extern void func_L01_0033B530(void *);
extern s32 func_L01_0044C108(void *);
extern f32 func_0038CE68(void *, void *);
extern void func_L01_0033CBC0(void *);
extern u8 *func_L01_00447490(void *, s32, s32);
extern s32 func_L01_004561B8(void *);
extern void func_L01_0033C520(void *, s32, void *);
extern void func_L01_0033C030(void *);
extern f32 func_003824E0(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_003D4D00(void *, s32, void *, void *, f32);
extern void func_L01_00447718(void *, void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void func_L01_004AA7E8(void *, s32);
extern s32 func_00382498(s32, s32);
extern void func_L01_0033D188(void *, s32);
extern s32 func_0038DC20(void *, f32);
extern s32 func_L01_0040E020(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_00445C48(void *, s32, s32, s32);
extern f32 func_0038CF38(void *, void *);
extern s32 func_L01_00445D30(void *, void *, s32, s32);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern void func_003A52A0(s32, s32, void *);
extern void func_L01_0043B9E8(void *, s32, s32, s32);

typedef struct { Q_0033AC78 v; u8 *m; s32 flags; s32 unused; f32 f; s32 zero; } Hit_0033AC78;

/* Update of crates (classes 0x1F4 to 0x200): breaks them on damage or contact, runs the lit fuse
   of 0x1F9, the explosive blast over 18 frames, a cooldown, and the respawn that puts a broken
   crate back on its stack. */
void func_L01_0033AC78(u8 *moby) {
    Hit_0033AC78 hit;
    Hit_0033AC78 *ph;
    Q_0033AC78 center;
    u8 *member;
    u8 *member_vars;
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *h;
    s32 other_hit;
    s32 breaks;
    s32 touched;
    f32 f;
    Hero_0033AC78 *hero;
    Hero_0033AC78 *hero2;
    Hero_0033AC78 *hero3;

    if (*(s16 *)(moby + 0xAA) == 0x1FA) {
        func_003C2880(moby);
        return;
    }
    if ((*(u16 *)(moby + 0x34) & 0x80) && D_001D545C_sda == 4) return;
    if (!moby[0x20]) func_L01_0033B530(moby);
    if (!func_L01_0044C108(moby + 0x10)) return;
    h = vars + 0x30;
    if (((*(s32 *)(vars + 0xDC) & 12) && *(s32 *)(vars + 0xE4) != D_L01_001DFB40) || func_0038CE68(vars + 0xC0, vars + 0xC0) > 0.0f)
        func_L01_0033CBC0(moby);
    if (!*(u8 **)(vars + 0xD0)) *(u16 *)(h + 0x1E) |= 1;
    h = func_L01_00447490(moby, 0xB030001, 0);
    other_hit = 0;
    if (h && *(s32 *)(h + 0x24) == 0x2000000) {
        h = 0;
        other_hit = 1;
    }
    switch (moby[0x20]) {
    case 1:
        if (func_L01_004561B8(moby)) *(s32 *)(vars + 0x130) = 0;
        if (*(s16 *)(moby + 0xAA) == 0x1F9 && ((hero = &D_001A4BE0, hero->p290 == moby) || hero->p28c == moby ||
                                           (hero->p35c == moby && !hero->s36e) || hero->p538 == moby || other_hit)) {
            hero2 = &D_001A4BE0;
            if (hero2->i25cc == 15) {
                func_L01_0033C520(moby, 1, 0);
                func_L01_0033C030(moby);
                return;
            }
            moby[0xBC] = 0;
            moby[0x20] = 5;
            return;
        }
        if (!h || !(*(f32 *)(h + 0x2C) > 0.0f)) return;
        breaks = 1;
        if (*(s16 *)(moby + 0xAA) == 0x1F6 && !(*(s32 *)(h + 0x24) & 0x20000) &&
            *(s16 *)(*(u8 **)(h + 0x20) + 0xAA) != 0x1F9)
            breaks = 0;
        if (*(s16 *)(moby + 0xAA) == 0x1F9) {
            moby[0x20] = 5;
            if (*(s32 *)(h + 0x24) & 0x20000) moby[0xBC] = 1;
            else moby[0xBC] = (s32)((func_003824E0(5.0f, 15.0f) * 5.0f + 2.0f) / 6.0f);
            *(U64_0033AC78 *)(vars + 0xE8) = *(U64_0033AC78 *)(moby + 0x38);
            breaks = 0;
        }
        if (breaks) {
            if (*(s16 *)(moby + 0xAA) == 0x1F8) {
                if (!*(u8 **)(h + 0x20) ||
                    (*(s16 *)(*(u8 **)(h + 0x20) + 0xAA) != 71 && *(s16 *)(*(u8 **)(h + 0x20) + 0xAA) != 0) ||
                    D_001A5E08[0] != 9)
                    break;
                func_L01_0033C520(moby, 0, h);
                func_L01_0033C030(moby);
            } else {
                func_L01_0033C520(moby, *(s16 *)(moby + 0xAA) == 0x1F9, h);
                func_L01_0033C030(moby);
            }
            breaks = 0;
        }
        break;
    case 2:
        if (--moby[0xBC] == 255) {
            moby[0xA8] = 255;
            moby[0x20] = 1;
        }
        return;
    /* Explosive blast: a growing ball of damage. */
    case 3:
        if (*(s16 *)(moby + 0xAA) == 0x1F9 && vars[0xFA] < 18) {
            ph = &hit;
            hit.f = 2.0f;
            hit.v = *(Q_0033AC78 *)(moby + 0xC0);
            hit.m = moby;
            hit.zero = 0;
            func_0038CF68(&center, moby + 0xE0, 0.5f);
            vec_add_ab(&center, &center, moby + 0x10);
            f = (f32)vars[0xFA] / 17.0f;
            hit.flags = 0x30001;
            func_003D4D00(&center, 16, moby, ph, f + f);
            hit.flags = 0x30000;
            hero3 = &D_001A4BE0;
            touched = func_003D4D00(&center, 16, hero3->p25c0, 0, f * 3.0f);
            if (touched)
                func_L01_00447718(moby, &center, D_L01_001EEA80, touched, (s32)hero3->p25c0, 0x10000, 0, 0x30000, -1,
                                  4.0f, 1.0f, 1.0f);
            ++vars[0xFA];
            break;
        }
        if (vars[0xF8]) {
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
            func_L01_004AA7E8(moby, 1);
            if (*(s16 *)(moby + 0xB4) >= 2) *(s16 *)(moby + 0xB4) = 1;
            moby[0x20] = 6;
            if (vars[0xF9] != 255) vars[0xF9] = func_00382498(30, 60);
        } else {
            func_L01_0033D188(moby, 1);
            return;
        }
        break;
    /* Waiting to respawn. */
    case 6:
        ++*(s32 *)(vars + 0x130);
        if (vars[0xF9] == 255) return;
        hit.v = *(Q_0033AC78 *)(moby + 0x10);
        *(f32 *)((u8 *)&hit + 8) += 0.5f;
        *(f32 *)((u8 *)&hit + 12) = 1.0f;
        if (func_0038DC20(&hit, (f32)*(s16 *)(moby + 0x32)) != -1 || !func_L01_0040E020(vars + 0xF9)) break;
        moby[0x7F] = 0;
        if (moby[0x21] == 255) {
            func_L01_004450F0(moby, 1, -1);
            *(u16 *)(moby + 0x34) &= 0xFFBE;
            *(u16 *)(moby + 0x34) |= *(u16 *)(*(u8 **)(moby + 0x24) + 0x44) & 0x1000;
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
            return;
        }
        func_L01_00445C48(&member, moby[0x21], 0, 0);
        while (member) {
            if (moby != member && !(func_0038CF38(moby + 0x10, member + 0x10) > 0.1f) && member[0x20] == 1 &&
                !*(u8 **)((member_vars = *(u8 **)(member + 0x68)) + 0xD0)) {
                *(Q_0033AC78 *)(moby + 0x10) = *(Q_0033AC78 *)(member + 0x10);
                *(f32 *)(moby + 0x18) += 1.0f;
                *(u8 **)(member_vars + 0xD0) = moby;
                *(u8 **)(vars + 0xD4) = member;
                *(u8 **)(vars + 0xD0) = 0;
                moby[0x20] = 1;
                moby[0x31] = 1;
                *(u16 *)(moby + 0x34) &= 0xFFFE;
                *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
                *(u16 *)(moby + 0x34) |= 0x1000;
                break;
            }
            func_L01_00445D30(&member, member, 0, 0);
        }
        if (moby[0x20] != 1) {
            *(f32 *)(moby + 0x18) = func_003C3D30(moby + 0x10, 0, 0, 0.5f);
            moby[0x20] = 1;
            *(s32 *)(vars + 0xD0) = 0;
            *(s32 *)(vars + 0xD4) = 0;
            moby[0x31] = 1;
            *(u16 *)(moby + 0x34) &= 0xFFFE;
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        }
        break;
    /* Fuse lit: blink faster near the end, then break. */
    case 5:
        if (!moby[0xBC]) {
            moby[0xBC] = 149;
            *(U64_0033AC78 *)(vars + 0xE8) = *(U64_0033AC78 *)(moby + 0x38);
        } else if (moby[0xBC] >= 13 && h) {
            moby[0xBC] = (s32)((func_003824E0(5.0f, 15.0f) * 5.0f + 2.0f) / 6.0f);
        }
        if (moby[0xBC] % 50 == 47 || moby[0xBC] == 11) func_003A52A0(1, 32, moby);
        if (moby[0xBC] % 50 >= 34 || moby[0xBC] < 12) func_L01_0043B9E8(moby, 200, 64, 64);
        else *(U64_0033AC78 *)(moby + 0x38) = *(U64_0033AC78 *)(vars + 0xE8);
        if (moby[0xBC] == 1 || D_001A71AC[0] == 22) {
            *(U64_0033AC78 *)(moby + 0x38) = *(U64_0033AC78 *)(vars + 0xE8);
            func_L01_0033C520(moby, 1, 0);
            func_L01_0033C030(moby);
        }
        moby[0xA8] = 255;
        --moby[0xBC];
        return;
    case 4:
        if (func_L01_0040E020(moby + 0xBC)) {
            moby[0x20] = 1;
            *(u16 *)(moby + 0x34) &= 0xFFFE;
        }
        break;
    default:
        return;
    }
    moby[0xA8] = 255;
}
/* localdecomp:end func_L01_0033AC78 */
