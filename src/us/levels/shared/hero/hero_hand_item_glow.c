#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
typedef struct {
    u8 pad0[0x24];
    s32 fire_sequence;
    u8 pad28[0xF0 - 0x28];
} WeaponRow;
extern struct Hero hero_us;
extern u8 item_weapon_rows_us[];
extern WeaponRow weapon_table_l01_us[];
extern f32 fast_sin_us(f32);
#include "vu0.h"
#include "structs/hero_types.h"
#include "structs/weapon.h"

/* localdecomp:start func_L01_004DF888 */
#include "vu0.h"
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
    u8 unk_25E9;
} HeroHandGlow;
extern f32 angle_add_us(f32, f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern u8 *particle_spawn_on_moby(void *, void *, s32, f32, s32, s32, f32, s32, s32, s32, f32, s32, s32);

/* inlined vector zero: the pointer parameter is the &v pseudo retail keeps in $s0 */
static __inline__ void vzero_004E3650(vu0_q *p) {
    qzero(p);
}

/* Once the hand item has been held for 23 frames, animates its glow color with a per-item pulse
   and for some items spawns glow particles on it; the choice depends on the item and its weapon
   level. The particles fade in with the frames held. */
void hero_hand_item_glow_us(void) {
    HandItemMoby *att;
    s32 color;
    s32 visible;
    f32 *phase;
    union { vu0_q q; f32 f[4]; } v;

    att = (HandItemMoby *)(*(HeroHandGlow *)&(*(struct Hero *)&hero_us)).attachment;
    if (att == 0) return;
    if (hero_us.state == 0x65) return;
    visible = !(att->flags & 1);
    if (!visible) return;
    if ((*(HeroHandGlow *)&(*(struct Hero *)&hero_us)).charge < 23) return;
    color = (*(HeroHandGlow *)&(*(struct Hero *)&hero_us)).charge - 15;
    if (color > 64) color = 64;
    if (color < 0) color = 0;
    color = (color << 24) | 0xFFFFFF;
    phase = &hero_us.item_slots[0].glow_phase;
    switch ((*(HeroHandGlow *)&(*(struct Hero *)&hero_us)).weapon) {
    case 17:
        if (((struct WeaponRow *)weapon_table_l01_us)[item_weapon_rows_us[17]].level >= 4) {
            *phase = angle_add_us(*phase, DEG_TO_RAD(140.0f) * NTSC_FRAME_TIME);
            att->color = colour_lerp_us(0xFFFF6060, 0xFF804020, fast_sin_us(*phase) * 0.5f + 0.5f);
            v.q = 0;
            v.f[0] = -0.07f;
            v.f[1] = -0.67f;
            particle_spawn_on_moby(&v, att, att->color & 0x30FFFFFF, 0.55f * 210000.0f, -1, 1, 0.15f, 2, 0, -1, 1.0f, 0, 0);
        } else {
            v.q = 0;
            v.f[0] = 0.06f;
            v.f[1] = -0.509f;
            if (hero_us.firing) {
                s32 c;
                *phase = angle_add_us(*phase, DEG_TO_RAD(370.0f) * NTSC_FRAME_TIME);
                att->color = colour_lerp_us(0xFF00FFFF, 0xFF104080, fast_sin_us(*phase) * 0.5f + 0.5f);
                c = 0x28FFFFFF;
                if (color < c) c = color;
                particle_spawn_on_moby(&v, att, att->color & c, 0.275f * 210000.0f, -1, 1, 0.1f, 2, 0, -1, 1.0f, 0, 0);
            } else {
                s32 c;
                *phase = angle_add_us(*phase, DEG_TO_RAD(200.0f) * NTSC_FRAME_TIME);
                att->color = colour_lerp_us(0xFF00FFFF, 0xFF104080, fast_sin_us(*phase) * 0.5f + 0.5f);
                c = 0x30FFFFFF;
                if (color < c) c = color;
                particle_spawn_on_moby(&v, att, att->color & c, 0.35f * 210000.0f, -1, 1, 0.1f, 2, 0, -1, 1.0f, 0, 0);
            }
        }
        break;
    case 16:
        if (((struct WeaponRow *)weapon_table_l01_us)[item_weapon_rows_us[16]].level != 0) {
            *phase = angle_add_us(*phase, DEG_TO_RAD(140.0f) * NTSC_FRAME_TIME);
            att->color = colour_lerp_us(0xFF202020, 0xFFEFEFEF, fast_sin_us(*phase) * 0.5f + 0.5f);
        } else {
            *phase = angle_add_us(*phase, DEG_TO_RAD(200.0f) * NTSC_FRAME_TIME);
            att->color = colour_lerp_us(0xFF202020, 0xFFEFEFEF, fast_sin_us(*phase) * 0.5f + 0.5f);
        }
        break;
    case 21:
        if (((struct WeaponRow *)weapon_table_l01_us)[item_weapon_rows_us[21]].level != 0) {
            *phase = angle_add_us(*phase, DEG_TO_RAD(140.0f) * NTSC_FRAME_TIME);
            att->color = colour_lerp_us(0xFF505050, 0xFFEFEFEF, fast_sin_us(*phase) * 0.5f + 0.5f);
        } else {
            *phase = angle_add_us(*phase, DEG_TO_RAD(170.0f) * NTSC_FRAME_TIME);
            att->color = colour_lerp_us(0xFF505050, 0xFFEFEFEF, fast_sin_us(*phase) * 0.5f + 0.5f);
        }
        break;
    case 95:
        if (((struct WeaponRow *)weapon_table_l01_us)[item_weapon_rows_us[95]].level >= 4) {
            *phase = angle_add_us(*phase, DEG_TO_RAD(160.0f) * NTSC_FRAME_TIME);
            att->color = colour_lerp_us(0xFF4F4F4F, 0xFFBFBFBF, fast_sin_us(*phase) * 0.5f + 0.5f);
            v.q = 0;
            v.f[1] = -0.5f;
            particle_spawn_on_moby(&v, att, att->color & 0x1EFF0040, 0.7f * 210000.0f, -1, 1, 0.15f, 2, 0, -1, 1.0f, 0, 0);
        } else {
            *phase = angle_add_us(*phase, DEG_TO_RAD(140.0f) * NTSC_FRAME_TIME);
            att->color = colour_lerp_us(0xFF2F2F2F, 0xFFAFAFAF, fast_sin_us(*phase) * 0.5f + 0.5f);
        }
        break;
    case 47:
        if (((struct WeaponRow *)weapon_table_l01_us)[item_weapon_rows_us[47]].level >= 4) {
            *phase = angle_add_us(*phase, DEG_TO_RAD(130.0f) * NTSC_FRAME_TIME);
            att->color = colour_lerp_us(0xFF0028C8, 0xFF10B4B4, fast_sin_us(*phase) * 0.5f + 0.5f);
            v.q = 0;
            v.f[1] = -0.5f;
            particle_spawn_on_moby(&v, att, att->color & 0x1AFFFFFF, 0.75f * 210000.0f, -1, 1, 0.15f, 2, 0, -1, 1.0f, 0, 0);
        } else {
            *phase = angle_add_us(*phase, DEG_TO_RAD(190.0f) * NTSC_FRAME_TIME);
            att->color = colour_lerp_us(0xFF0028C8, 0xFF10B4B4, fast_sin_us(*phase) * 0.5f + 0.5f);
            v.q = 0;
            v.f[0] = 0.15f;
            v.f[1] = -0.2f;
            particle_spawn_on_moby(&v, att, att->color & 0x1AFFFFFF, 0.5f * 210000.0f, -1, 1, 0.15f, 2, 0, -1, 1.0f, 0, 0);
        }
        break;
    case 55:
        *phase = angle_add_us(*phase, DEG_TO_RAD(160.0f) * NTSC_FRAME_TIME);
        att->color = colour_lerp_us(0xFF2F4F2F, 0xFF8FBF8F, fast_sin_us(*phase) * 0.5f + 0.5f);
        break;
    case 119:
        *phase = angle_add_us(*phase, DEG_TO_RAD(140.0f) * NTSC_FRAME_TIME);
        att->color = colour_lerp_us(0xFF2F2F2F, 0xFFAFAFAF, fast_sin_us(*phase) * 0.5f + 0.5f);
        break;
    case 135:
        *phase = angle_add_us(*phase, DEG_TO_RAD(140.0f) * NTSC_FRAME_TIME);
        att->color = colour_lerp_us(0xFF2F2F2F, 0xFFAFAFAF, fast_sin_us(*phase) * 0.5f + 0.5f);
        break;
    case 63:
        *phase = angle_add_us(*phase, DEG_TO_RAD(140.0f) * NTSC_FRAME_TIME);
        att->color = colour_lerp_us(0xFF2F2F2F, 0xFFAFAFAF, fast_sin_us(*phase) * 0.5f + 0.5f);
        break;
    case 151:
        *phase = angle_add_us(*phase, DEG_TO_RAD(140.0f) * NTSC_FRAME_TIME);
        att->color = colour_lerp_us(0xFF2F2F2F, 0xFFAFAFAF, fast_sin_us(*phase) * 0.5f + 0.5f);
        break;
    case 79:
        *phase = angle_add_us(*phase, DEG_TO_RAD(140.0f) * NTSC_FRAME_TIME);
        att->color = colour_lerp_us(0xFF2F2F2F, 0xFFAFAFAF, fast_sin_us(*phase) * 0.5f + 0.5f);
        break;
    case 71:
        *phase = angle_add_us(*phase, DEG_TO_RAD(140.0f) * NTSC_FRAME_TIME);
        att->color = colour_lerp_us(0xFF2F2F2F, 0xFFAFAFAF, fast_sin_us(*phase) * 0.5f + 0.5f);
        break;
    case 103:
        *phase = angle_add_us(*phase, DEG_TO_RAD(140.0f) * NTSC_FRAME_TIME);
        att->color = colour_lerp_us(0xFF2F2F2F, 0xFFAFAFAF, fast_sin_us(*phase) * 0.5f + 0.5f);
        break;
    case 143:
        *phase = angle_add_us(*phase, DEG_TO_RAD(140.0f) * NTSC_FRAME_TIME);
        att->color = colour_lerp_us(0xFF2F2F2F, 0xFFAFAFAF, fast_sin_us(*phase) * 0.5f + 0.5f);
        break;
    case 39:
        *phase = angle_add_us(*phase, DEG_TO_RAD(160.0f) * NTSC_FRAME_TIME);
        att->color = colour_lerp_us(0xFF3F3F3F, -1, fast_sin_us(*phase) * 0.5f + 0.5f);
        vzero_004E3650(&v.q);
        v.f[0] = 0.31f;
        v.f[1] = 0.12f;
        particle_spawn_on_moby(&v, att, 0x3F804020, 0.275f * 210000.0f, -1, 1, 0.2f, 2, 0, -1, 1.0f, 0, 0);
        if (((struct WeaponRow *)weapon_table_l01_us)[item_weapon_rows_us[39]].level != 0) {
            if (((struct WeaponRow *)weapon_table_l01_us)[item_weapon_rows_us[39]].level < 4) {
                vzero_004E3650(&v.q);
                v.f[0] = 0.27f;
                v.f[1] = -1.1f;
                v.f[2] = 0.2f;
                particle_spawn_on_moby(&v, att, 0x2F806020, 0.2f * 210000.0f, -1, 1, 0.2f, 2, 0, -1, 1.0f, 0, 0);
                v.f[2] = -0.15f;
                particle_spawn_on_moby(&v, att, 0x2F806020, 0.2f * 210000.0f, -1, 1, 0.2f, 2, 0, -1, 1.0f, 0, 0);
            }
        }
        if (((struct WeaponRow *)weapon_table_l01_us)[item_weapon_rows_us[39]].level >= 2) {
            if (((struct WeaponRow *)weapon_table_l01_us)[item_weapon_rows_us[39]].level < 4) {
                vzero_004E3650(&v.q);
                v.f[0] = 0.5f;
                v.f[1] = -0.4f;
                particle_spawn_on_moby(&v, att, 0x3F804020, 0.2f * 210000.0f, -1, 1, 0.2f, 2, 0, -1, 1.0f, 0, 0);
            }
        }
        if (((struct WeaponRow *)weapon_table_l01_us)[item_weapon_rows_us[39]].level >= 4) {
            v.f[0] = 0.27f;
            v.f[1] = -1.08f;
            v.f[2] = 0.2f;
            particle_spawn_on_moby(&v, att, 0x3F806020, 0.2f * 210000.0f, -1, 1, 0.2f, 2, 0, -1, 1.0f, 0, 0);
            v.f[2] = -0.15f;
            particle_spawn_on_moby(&v, att, 0x3F806020, 0.2f * 210000.0f, -1, 1, 0.2f, 2, 0, -1, 1.0f, 0, 0);
        }
        break;
    case 18:
        *phase = angle_add_us(*phase, DEG_TO_RAD(160.0f) * NTSC_FRAME_TIME);
        att->color = colour_lerp_us(0xFF4F4F4F, 0xFFBFBFBF, fast_sin_us(*phase) * 0.5f + 0.5f);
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
        *phase = angle_add_us(*phase, DEG_TO_RAD(160.0f) * NTSC_FRAME_TIME);
        att->color = colour_lerp_us(0xFF4F4F4F, 0xFFBFBFBF, fast_sin_us(*phase) * 0.5f + 0.5f);
        v.f[0] = 0.42f;
        v.f[1] = -0.24f;
        v.f[2] = -0.05f;
        particle_spawn_on_moby(&v, att, att->color & 0x4F0000FF, 0.075f * 210000.0f, -1, 1, 0.2f, 2, 0, -1, 1.0f, 0, 0);
        break;
    case 31:
        *phase = angle_add_us(*phase, DEG_TO_RAD(160.0f) * NTSC_FRAME_TIME);
        att->color = colour_lerp_us(0x4F4F4F4F, 0xFFBFBFBF, fast_sin_us(*phase) * 0.5f + 0.5f);
        break;
    }
}
/* localdecomp:end func_L01_004DF888 */
