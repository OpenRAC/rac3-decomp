#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0033AC78 (src/levels/shared/L01_0033AC58.c). */
#include "common.h"

/* localdecomp:start func_L01_0033A5C0 */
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
} CrateUpdateHero;
extern s32 D_001D545C_0033A5C0;
__asm__(".extern D_001D545C_0033A5C0, 4");
extern s32 D_L01_001DFBC0_0033A5C0;
__asm__(".extern D_L01_001DFBC0_0033A5C0, 16");
extern CrateUpdateHero hero_us;
extern s32 held_item_us[];
extern s32 hero_state_type_us[];
extern u8 ball_touched_mobys_us[];
extern void func_003BD360(void *);
extern void crate_init(void *);
extern s32 level_chunk_is_current_at(void *);
extern f32 func_00388730(void *, void *);
extern void func_L01_0033C4D0(void *);
extern u8 *damage_queue_get(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern void func_L01_0033BE30(void *, s32, void *);
extern void crate_drop_us(void *);
extern f32 func_0037E250(f32, f32);
extern void func_00388830(void *, void *, f32);
extern s32 func_003CF790(void *, s32, void *, void *, f32);
extern void blast_damage_apply(void *, void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void moby_sounds_stop(void *, s32);
extern s32 func_0037E208(s32, s32);
extern void func_L01_0033CA98(void *, s32);
extern s32 func_003894E8(void *, f32);
extern s32 fast_subtract_rotations_cf(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 GetFirstMobyInGroup(void *, s32, s32, s32);
extern f32 func_00388800(void *, void *);
extern s32 GetNextMobyInGroup(void *, void *, s32, s32);
extern f32 func_003BE7F0(void *, s32, s32, f32);
extern void func_0039FE80(s32, s32, void *);
extern void moby_set_colour(void *, s32, s32, s32);

typedef struct { Q_0033AC78 v; u8 *m; s32 flags; s32 unused; f32 f; s32 zero; } CrateBlastHit;

void crate_update_us(u8 *m) {
    CrateBlastHit hit;
    CrateBlastHit *ph;
    Q_0033AC78 pos;
    u8 *other;
    u8 *op;
    u8 *p = *(u8 **)(m + 0x68);
    u8 *h;
    s32 special;
    s32 ok;
    s32 effect;
    f32 f;
    CrateUpdateHero *hero;
    CrateUpdateHero *hero2;
    CrateUpdateHero *hero3;

    if (*(s16 *)(m + 0xAA) == 0x1FA) {
        func_003BD360(m);
        return;
    }
    if ((*(u16 *)(m + 0x34) & 0x80) && D_001D545C_0033A5C0 == 4) return;
    if (!m[0x20]) crate_init(m);
    if (!level_chunk_is_current_at(m + 0x10)) return;
    h = p + 0x30;
    if (((*(s32 *)(p + 0xDC) & 12) && *(s32 *)(p + 0xE4) != D_L01_001DFBC0_0033A5C0) || func_00388730(p + 0xC0, p + 0xC0) > 0.0f)
        func_L01_0033C4D0(m);
    if (!*(u8 **)(p + 0xD0)) *(u16 *)(h + 0x1E) |= 1;
    h = damage_queue_get(m, 0xB030001, 0);
    special = 0;
    if (h && *(s32 *)(h + 0x24) == 0x2000000) {
        h = 0;
        special = 1;
    }
    switch (m[0x20]) {
    case 1:
        if (moby_state_entered(m)) *(s32 *)(p + 0x130) = 0;
        if (*(s16 *)(m + 0xAA) == 0x1F9 && ((hero = &hero_us, hero->p290 == m) || hero->p28c == m ||
                                           (hero->p35c == m && !hero->s36e) || hero->p538 == m || special)) {
            hero2 = &hero_us;
            if (hero2->i25cc == 15) {
                func_L01_0033BE30(m, 1, 0);
                crate_drop_us(m);
                return;
            }
            m[0xBC] = 0;
            m[0x20] = 5;
            return;
        }
        if (!h || !(*(f32 *)(h + 0x2C) > 0.0f)) return;
        ok = 1;
        if (*(s16 *)(m + 0xAA) == 0x1F6 && !(*(s32 *)(h + 0x24) & 0x20000) &&
            *(s16 *)(*(u8 **)(h + 0x20) + 0xAA) != 0x1F9)
            ok = 0;
        if (*(s16 *)(m + 0xAA) == 0x1F9) {
            m[0x20] = 5;
            if (*(s32 *)(h + 0x24) & 0x20000) m[0xBC] = 1;
            else m[0xBC] = (s32)func_0037E250(5.0f, 15.0f);
            *(U64_0033AC78 *)(p + 0xE8) = *(U64_0033AC78 *)(m + 0x38);
            ok = 0;
        }
        if (ok) {
            if (*(s16 *)(m + 0xAA) == 0x1F8) {
                if (!*(u8 **)(h + 0x20) ||
                    (*(s16 *)(*(u8 **)(h + 0x20) + 0xAA) != 71 && *(s16 *)(*(u8 **)(h + 0x20) + 0xAA) != 0) ||
                    held_item_us[0] != 9)
                    break;
                func_L01_0033BE30(m, 0, h);
                crate_drop_us(m);
            } else {
                func_L01_0033BE30(m, *(s16 *)(m + 0xAA) == 0x1F9, h);
                crate_drop_us(m);
            }
            ok = 0;
        }
        break;
    case 2:
        if (--m[0xBC] == 255) {
            m[0xA8] = 255;
            m[0x20] = 1;
        }
        return;
    case 3:
        if (*(s16 *)(m + 0xAA) == 0x1F9 && p[0xFA] < 21) {
            ph = &hit;
            hit.f = 2.0f;
            hit.v = *(Q_0033AC78 *)(m + 0xC0);
            hit.m = m;
            hit.zero = 0;
            func_00388830(&pos, m + 0xE0, 0.5f);
            vec_add_ab(&pos, &pos, m + 0x10);
            f = (f32)p[0xFA] / 20.0f;
            hit.flags = 0x30001;
            func_003CF790(&pos, 16, m, ph, f + f);
            hit.flags = 0x30000;
            hero3 = &hero_us;
            effect = func_003CF790(&pos, 16, hero3->p25c0, 0, f * 3.0f);
            if (effect)
                blast_damage_apply(m, &pos, ball_touched_mobys_us, effect, (s32)hero3->p25c0, 0x10000, 0, 0x30000, -1,
                                  4.0f, 1.0f, 1.0f);
            ++p[0xFA];
            break;
        }
        if (p[0xF8]) {
            *(s32 *)(m + 0x98) = 0;
            *(u16 *)(m + 0x34) = (*(u16 *)(m + 0x34) | 0x41) & 0xEFFF;
            moby_sounds_stop(m, 1);
            if (*(s16 *)(m + 0xB4) >= 2) *(s16 *)(m + 0xB4) = 1;
            m[0x20] = 6;
            if (p[0xF9] != 255) p[0xF9] = func_0037E208(30, 60);
        } else {
            func_L01_0033CA98(m, 1);
            return;
        }
        break;
    case 6:
        ++*(s32 *)(p + 0x130);
        if (p[0xF9] == 255) return;
        hit.v = *(Q_0033AC78 *)(m + 0x10);
        *(f32 *)((u8 *)&hit + 8) += 0.5f;
        *(f32 *)((u8 *)&hit + 12) = 1.0f;
        if (func_003894E8(&hit, (f32)*(s16 *)(m + 0x32)) != -1 || !fast_subtract_rotations_cf(p + 0xF9)) break;
        m[0x7F] = 0;
        if (m[0x21] == 255) {
            moby_set_state(m, 1, -1);
            *(u16 *)(m + 0x34) &= 0xFFBE;
            *(u16 *)(m + 0x34) |= *(u16 *)(*(u8 **)(m + 0x24) + 0x44) & 0x1000;
            *(s32 *)(m + 0x98) = *(s32 *)(*(u8 **)(m + 0x24) + 0x10);
            return;
        }
        GetFirstMobyInGroup(&other, m[0x21], 0, 0);
        while (other) {
            if (m != other && !(func_00388800(m + 0x10, other + 0x10) > 0.1f) && other[0x20] == 1 &&
                !*(u8 **)((op = *(u8 **)(other + 0x68)) + 0xD0)) {
                *(Q_0033AC78 *)(m + 0x10) = *(Q_0033AC78 *)(other + 0x10);
                *(f32 *)(m + 0x18) += 1.0f;
                *(u8 **)(op + 0xD0) = m;
                *(u8 **)(p + 0xD4) = other;
                *(u8 **)(p + 0xD0) = 0;
                m[0x20] = 1;
                m[0x31] = 1;
                *(u16 *)(m + 0x34) &= 0xFFFE;
                *(s32 *)(m + 0x98) = *(s32 *)(*(u8 **)(m + 0x24) + 0x10);
                *(u16 *)(m + 0x34) |= 0x1000;
                break;
            }
            GetNextMobyInGroup(&other, other, 0, 0);
        }
        if (m[0x20] != 1) {
            *(f32 *)(m + 0x18) = func_003BE7F0(m + 0x10, 0, 0, 0.5f);
            m[0x20] = 1;
            *(s32 *)(p + 0xD0) = 0;
            *(s32 *)(p + 0xD4) = 0;
            m[0x31] = 1;
            *(u16 *)(m + 0x34) &= 0xFFFE;
            *(s32 *)(m + 0x98) = *(s32 *)(*(u8 **)(m + 0x24) + 0x10);
        }
        break;
    case 5:
        if (!m[0xBC]) {
            m[0xBC] = 179;
            *(U64_0033AC78 *)(p + 0xE8) = *(U64_0033AC78 *)(m + 0x38);
        } else if (m[0xBC] >= 16 && h) {
            m[0xBC] = (s32)func_0037E250(5.0f, 15.0f);
        }
        if (m[0xBC] % 60 == 57 || m[0xBC] == 13) func_0039FE80(1, 32, m);
        if (m[0xBC] % 60 >= 41 || m[0xBC] < 15) moby_set_colour(m, 200, 64, 64);
        else *(U64_0033AC78 *)(m + 0x38) = *(U64_0033AC78 *)(p + 0xE8);
        if (m[0xBC] == 1 || hero_state_type_us[0] == 22) {
            *(U64_0033AC78 *)(m + 0x38) = *(U64_0033AC78 *)(p + 0xE8);
            func_L01_0033BE30(m, 1, 0);
            crate_drop_us(m);
        }
        m[0xA8] = 255;
        --m[0xBC];
        return;
    case 4:
        if (fast_subtract_rotations_cf(m + 0xBC)) {
            m[0x20] = 1;
            *(u16 *)(m + 0x34) &= 0xFFFE;
        }
        break;
    default:
        return;
    }
    m[0xA8] = 255;
}
/* localdecomp:end func_L01_0033A5C0 */
