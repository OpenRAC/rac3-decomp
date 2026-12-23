#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_004E3650 (src/levels/shared/L01_004E2988.c). */
#include "common.h"
typedef struct {
    u8 pad0[4688];
    s32 f1250;
    u8 pad1254[36];
    s32 f1278;
    u8 pad127C[4932];
    s32 f25C0;
} HeroBlock;
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x24];
    s32 fire_sequence;
    u8 pad28[0xF0 - 0x28];
} WeaponRow;
extern HeroBlock hero_us;
extern u8 item_weapon_rows_us[];
extern WeaponRow weapon_table_l01_us[];
extern f32 func_00388978(f32);
#include "vu0.h"
extern HeroBlock hero_us;
extern HeroBlock hero_us;
extern HeroBlock hero_us;
extern HeroBlock hero_us;

/* localdecomp:start func_L01_004DF888 */
#include "vu0.h"
/* log (best: MATCH):
 * v1 plain draft, switch of 18 case bodies: 645 diff
 * phase pointer local before the switch: 508; !(flags & 1) as a value (store-flag xori/andi)
 * qzero in cases 39/18 (retail's sq $0) + nested ifs for the level tests (no && range fold): 986 -> 57
 *   with qzero behind an inline vector-zero helper (its pointer param makes the &v pseudo kept in $s0)
 * callee prototype order (void *, void *, s32, f32, s32, s32, f32, ...) fixes arg-move order: 40
 * one variable for alpha -> colour: 18; per-arm min temp (no global pseudo): 8
 * `particle_spawn_on_moby` returns u8 * (its epilogue sets $v0; level 05 declares it so): MATCH
 */
typedef struct {
    u8 pad0[0x1200];
    u8 *attachment;
    u8 pad1204[0x1220 - 0x1204];
    s32 charge;
    u8 pad1224[4];
    s32 weapon;
    f32 phase;
    u8 pad1230[0x25C4 - 0x1230];
    s32 state;
    u8 pad25C8[0x25E9 - 0x25C8];
    u8 b25E9;
} HeroHandGlow;
typedef struct {
    u8 b0;
    u8 level;
    u8 pad2[0xF0 - 2];
} Gun_004E3650;
typedef struct {
    u8 pad0[0x34];
    u8 flags;
    u8 pad35[0x78 - 0x35];
    s32 color;
} HandItemMoby;
extern f32 func_00389380(f32, f32);
extern s32 func_003894A0(s32, s32, f32);
extern u8 *particle_spawn_on_moby(void *, void *, s32, f32, s32, s32, f32, s32, s32, s32, f32, s32, s32);

/* inlined vector zero: the pointer parameter is the &v pseudo retail keeps in $s0 */
static __inline__ void vzero_004E3650(u128_t *p) {
    qzero(p);
}

void hero_hand_item_glow_us(void) {
    HandItemMoby *att;
    s32 color;
    s32 visible;
    f32 *phase;
    union { u128_t q; f32 f[4]; } v;

    att = (HandItemMoby *)(*(HeroHandGlow *)&hero_us).attachment;
    if (att == 0) return;
    if ((*(HeroHandGlow *)&hero_us).state == 0x65) return;
    visible = !(att->flags & 1);
    if (!visible) return;
    if ((*(HeroHandGlow *)&hero_us).charge < 23) return;
    color = (*(HeroHandGlow *)&hero_us).charge - 15;
    if (color > 64) color = 64;
    if (color < 0) color = 0;
    color = (color << 24) | 0xFFFFFF;
    phase = &(*(HeroHandGlow *)&hero_us).phase;
    switch ((*(HeroHandGlow *)&hero_us).weapon) {
    case 17:
        if (((Gun_004E3650 *)weapon_table_l01_us)[item_weapon_rows_us[17]].level >= 4) {
            *phase = func_00389380(*phase, 0.040724352f);
            att->color = func_003894A0(0xFFFF6060, 0xFF804020, func_00388978(*phase) * 0.5f + 0.5f);
            v.q = 0;
            v.f[0] = -0.07f;
            v.f[1] = -0.67f;
            particle_spawn_on_moby(&v, att, att->color & 0x30FFFFFF, 0.55f * 210000.0f, -1, 1, 0.15f, 2, 0, -1, 1.0f, 0, 0);
        } else {
            v.q = 0;
            v.f[0] = 0.06f;
            v.f[1] = -0.509f;
            if ((*(HeroHandGlow *)&hero_us).b25E9) {
                s32 c;
                *phase = func_00389380(*phase, 0.107628644f);
                att->color = func_003894A0(0xFF00FFFF, 0xFF104080, func_00388978(*phase) * 0.5f + 0.5f);
                c = 0x28FFFFFF;
                if (color < c) c = color;
                particle_spawn_on_moby(&v, att, att->color & c, 0.275f * 210000.0f, -1, 1, 0.1f, 2, 0, -1, 1.0f, 0, 0);
            } else {
                s32 c;
                *phase = func_00389380(*phase, 0.0581776462f);
                att->color = func_003894A0(0xFF00FFFF, 0xFF104080, func_00388978(*phase) * 0.5f + 0.5f);
                c = 0x30FFFFFF;
                if (color < c) c = color;
                particle_spawn_on_moby(&v, att, att->color & c, 0.35f * 210000.0f, -1, 1, 0.1f, 2, 0, -1, 1.0f, 0, 0);
            }
        }
        break;
    case 16:
        if (((Gun_004E3650 *)weapon_table_l01_us)[item_weapon_rows_us[16]].level != 0) {
            *phase = func_00389380(*phase, 0.040724352f);
            att->color = func_003894A0(0xFF202020, 0xFFEFEFEF, func_00388978(*phase) * 0.5f + 0.5f);
        } else {
            *phase = func_00389380(*phase, 0.0581776462f);
            att->color = func_003894A0(0xFF202020, 0xFFEFEFEF, func_00388978(*phase) * 0.5f + 0.5f);
        }
        break;
    case 21:
        if (((Gun_004E3650 *)weapon_table_l01_us)[item_weapon_rows_us[21]].level != 0) {
            *phase = func_00389380(*phase, 0.040724352f);
            att->color = func_003894A0(0xFF505050, 0xFFEFEFEF, func_00388978(*phase) * 0.5f + 0.5f);
        } else {
            *phase = func_00389380(*phase, 0.0494509973f);
            att->color = func_003894A0(0xFF505050, 0xFFEFEFEF, func_00388978(*phase) * 0.5f + 0.5f);
        }
        break;
    case 95:
        if (((Gun_004E3650 *)weapon_table_l01_us)[item_weapon_rows_us[95]].level >= 4) {
            *phase = func_00389380(*phase, 0.0465421155f);
            att->color = func_003894A0(0xFF4F4F4F, 0xFFBFBFBF, func_00388978(*phase) * 0.5f + 0.5f);
            v.q = 0;
            v.f[1] = -0.5f;
            particle_spawn_on_moby(&v, att, att->color & 0x1EFF0040, 0.7f * 210000.0f, -1, 1, 0.15f, 2, 0, -1, 1.0f, 0, 0);
        } else {
            *phase = func_00389380(*phase, 0.040724352f);
            att->color = func_003894A0(0xFF2F2F2F, 0xFFAFAFAF, func_00388978(*phase) * 0.5f + 0.5f);
        }
        break;
    case 47:
        if (((Gun_004E3650 *)weapon_table_l01_us)[item_weapon_rows_us[47]].level >= 4) {
            *phase = func_00389380(*phase, 0.0378154702f);
            att->color = func_003894A0(0xFF0028C8, 0xFF10B4B4, func_00388978(*phase) * 0.5f + 0.5f);
            v.q = 0;
            v.f[1] = -0.5f;
            particle_spawn_on_moby(&v, att, att->color & 0x1AFFFFFF, 0.75f * 210000.0f, -1, 1, 0.15f, 2, 0, -1, 1.0f, 0, 0);
        } else {
            *phase = func_00389380(*phase, 0.0552687645f);
            att->color = func_003894A0(0xFF0028C8, 0xFF10B4B4, func_00388978(*phase) * 0.5f + 0.5f);
            v.q = 0;
            v.f[0] = 0.15f;
            v.f[1] = -0.2f;
            particle_spawn_on_moby(&v, att, att->color & 0x1AFFFFFF, 0.5f * 210000.0f, -1, 1, 0.15f, 2, 0, -1, 1.0f, 0, 0);
        }
        break;
    case 55:
        *phase = func_00389380(*phase, 0.0465421155f);
        att->color = func_003894A0(0xFF2F4F2F, 0xFF8FBF8F, func_00388978(*phase) * 0.5f + 0.5f);
        break;
    case 119:
        *phase = func_00389380(*phase, 0.040724352f);
        att->color = func_003894A0(0xFF2F2F2F, 0xFFAFAFAF, func_00388978(*phase) * 0.5f + 0.5f);
        break;
    case 135:
        *phase = func_00389380(*phase, 0.040724352f);
        att->color = func_003894A0(0xFF2F2F2F, 0xFFAFAFAF, func_00388978(*phase) * 0.5f + 0.5f);
        break;
    case 63:
        *phase = func_00389380(*phase, 0.040724352f);
        att->color = func_003894A0(0xFF2F2F2F, 0xFFAFAFAF, func_00388978(*phase) * 0.5f + 0.5f);
        break;
    case 151:
        *phase = func_00389380(*phase, 0.040724352f);
        att->color = func_003894A0(0xFF2F2F2F, 0xFFAFAFAF, func_00388978(*phase) * 0.5f + 0.5f);
        break;
    case 79:
        *phase = func_00389380(*phase, 0.040724352f);
        att->color = func_003894A0(0xFF2F2F2F, 0xFFAFAFAF, func_00388978(*phase) * 0.5f + 0.5f);
        break;
    case 71:
        *phase = func_00389380(*phase, 0.040724352f);
        att->color = func_003894A0(0xFF2F2F2F, 0xFFAFAFAF, func_00388978(*phase) * 0.5f + 0.5f);
        break;
    case 103:
        *phase = func_00389380(*phase, 0.040724352f);
        att->color = func_003894A0(0xFF2F2F2F, 0xFFAFAFAF, func_00388978(*phase) * 0.5f + 0.5f);
        break;
    case 143:
        *phase = func_00389380(*phase, 0.040724352f);
        att->color = func_003894A0(0xFF2F2F2F, 0xFFAFAFAF, func_00388978(*phase) * 0.5f + 0.5f);
        break;
    case 39:
        *phase = func_00389380(*phase, 0.0465421155f);
        att->color = func_003894A0(0xFF3F3F3F, -1, func_00388978(*phase) * 0.5f + 0.5f);
        vzero_004E3650(&v.q);
        v.f[0] = 0.31f;
        v.f[1] = 0.12f;
        particle_spawn_on_moby(&v, att, 0x3F804020, 0.275f * 210000.0f, -1, 1, 0.2f, 2, 0, -1, 1.0f, 0, 0);
        if (((Gun_004E3650 *)weapon_table_l01_us)[item_weapon_rows_us[39]].level != 0) {
            if (((Gun_004E3650 *)weapon_table_l01_us)[item_weapon_rows_us[39]].level < 4) {
                vzero_004E3650(&v.q);
                v.f[0] = 0.27f;
                v.f[1] = -1.1f;
                v.f[2] = 0.2f;
                particle_spawn_on_moby(&v, att, 0x2F806020, 0.2f * 210000.0f, -1, 1, 0.2f, 2, 0, -1, 1.0f, 0, 0);
                v.f[2] = -0.15f;
                particle_spawn_on_moby(&v, att, 0x2F806020, 0.2f * 210000.0f, -1, 1, 0.2f, 2, 0, -1, 1.0f, 0, 0);
            }
        }
        if (((Gun_004E3650 *)weapon_table_l01_us)[item_weapon_rows_us[39]].level >= 2) {
            if (((Gun_004E3650 *)weapon_table_l01_us)[item_weapon_rows_us[39]].level < 4) {
                vzero_004E3650(&v.q);
                v.f[0] = 0.5f;
                v.f[1] = -0.4f;
                particle_spawn_on_moby(&v, att, 0x3F804020, 0.2f * 210000.0f, -1, 1, 0.2f, 2, 0, -1, 1.0f, 0, 0);
            }
        }
        if (((Gun_004E3650 *)weapon_table_l01_us)[item_weapon_rows_us[39]].level >= 4) {
            v.f[0] = 0.27f;
            v.f[1] = -1.08f;
            v.f[2] = 0.2f;
            particle_spawn_on_moby(&v, att, 0x3F806020, 0.2f * 210000.0f, -1, 1, 0.2f, 2, 0, -1, 1.0f, 0, 0);
            v.f[2] = -0.15f;
            particle_spawn_on_moby(&v, att, 0x3F806020, 0.2f * 210000.0f, -1, 1, 0.2f, 2, 0, -1, 1.0f, 0, 0);
        }
        break;
    case 18:
        *phase = func_00389380(*phase, 0.0465421155f);
        att->color = func_003894A0(0xFF4F4F4F, 0xFFBFBFBF, func_00388978(*phase) * 0.5f + 0.5f);
        vzero_004E3650(&v.q);
        v.f[0] = -0.23f;
        v.f[1] = -0.52f;
        particle_spawn_on_moby(&v, att, att->color & 0x1E40FF40, 0.3f * 210000.0f, -1, 1, 0.2f, 2, 0, -1, 1.0f, 0, 0);
        v.f[0] = 0.23f;
        v.f[1] = -0.3f;
        v.f[2] = 0.17f;
        particle_spawn_on_moby(&v, att, att->color & 0x1E40FF40, 0.1f * 210000.0f, -1, 1, 0.1f, 2, 0, -1, 1.0f, 0, 0);
        v.f[2] = -v.f[2];
        particle_spawn_on_moby(&v, att, att->color & 0x1E40FF40, 0.1f * 210000.0f, -1, 1, 0.1f, 2, 0, -1, 1.0f, 0, 0);
        break;
    case 35:
        *phase = func_00389380(*phase, 0.0465421155f);
        att->color = func_003894A0(0xFF4F4F4F, 0xFFBFBFBF, func_00388978(*phase) * 0.5f + 0.5f);
        v.f[0] = 0.42f;
        v.f[1] = -0.24f;
        v.f[2] = -0.05f;
        particle_spawn_on_moby(&v, att, att->color & 0x4F0000FF, 0.075f * 210000.0f, -1, 1, 0.2f, 2, 0, -1, 1.0f, 0, 0);
        break;
    case 31:
        *phase = func_00389380(*phase, 0.0465421155f);
        att->color = func_003894A0(0x4F4F4F4F, 0xFFBFBFBF, func_00388978(*phase) * 0.5f + 0.5f);
        break;
    }
}
/* localdecomp:end func_L01_004DF888 */
