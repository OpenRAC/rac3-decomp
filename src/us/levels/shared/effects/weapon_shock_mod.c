#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0034C9F0 (src/levels/shared/L01_00348620.c). */
#include "common.h"
#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[24];
    s32 x18;
    u8 pad1[20];
} S_27F600;
extern S_27F600 shock_mod_slots_us[];

extern void func_00388830(void *, void *, f32);
extern void func_003886E8(void *, void *, f32);

/* localdecomp:start func_L01_0034BF98 */
typedef struct { u8 active, level; u8 pad2[0x46]; s16 replacement; u8 pad4A[0x22]; f32 damage; u8 pad70[0x80]; } ShockWeaponEntry;
typedef struct { f32 damage, arc_damage; s32 seconds; f32 interval; } Row_0034C9F0;
typedef struct {
    s32 timer;
    s32 color;
    s32 amount;
    f32 threshold;
    f32 arc;
    f32 rate;
    u8 *target;
    s32 zero;
    s32 owner;
    s32 active;
    u8 pad28[8];
} ShockSlot;
typedef struct {
    s128 position;
    u8 pad10[8];
    u8 kind, active;
    u16 class_id;
    u8 pad1C[4];
    s32 enabled;
    u8 pad24[12];
} ShockHit;
extern ShockWeaponEntry weapon_table_l01_us[];
extern u8 item_flags_us[];
extern u8 item_weapon_rows_us[];
extern s32 held_item_us[];
extern Row_0034C9F0 D_L01_002822A0_0034BF98[][204];
__asm__(".extern D_L01_001DD418, 4");
extern s32 shock_mod_moby_us;

/* the item (through the `item_weapon_rows_us` map) is owned and at the given level */
static __inline__ u8 atLevel_0034C9F0(s32 n, s32 level) {
    if (weapon_table_l01_us[item_weapon_rows_us[n]].active) {
        if (weapon_table_l01_us[item_weapon_rows_us[n]].level == level) return 1;
        return 0;
    }
    return 0;
}
/* the item (through the `item_weapon_rows_us` map) is owned and at level 3 */
static __inline__ u8 isV3_0034C9F0(s32 n) {
    u8 v3;
    return v3 = weapon_table_l01_us[item_weapon_rows_us[n]].active && weapon_table_l01_us[item_weapon_rows_us[n]].level == 3;
}
s32 func_L01_0034BF98(u8 *m, s32 weapon, s32 owner) {
    extern f32 *func_0037E0B8(u8 *);
    extern s32 shock_slot_find(s32);
    extern void func_003C1A60(u8 *, s32 *, s32 *, s32 *);
    extern void damage_info_fill(void *, s32, s32, f32, void *);
    extern void damage_queue(u8 *, void *);
    f32 direction[4] __attribute__((aligned(16)));
    ShockHit hit;
    s32 result = 1;
    s32 bank1_level = 2; /* the first item level of the second table bank */
    s32 mode;
    s32 effective = ((ShockWeaponEntry *)(weapon * 240 + (u8 *)weapon_table_l01_us))->replacement;
    unsigned long flags;
    f32 *health;
    s32 i;
    s32 r, g, b;
    s32 override;
    ShockSlot *slot;
    if (effective == 0) effective = weapon;
    flags = item_flags_us[effective];
    if (((flags >> 1) & 1) == 0) return 1;
    mode = 0;
    if (atLevel_0034C9F0(effective, bank1_level) || isV3_0034C9F0(effective)) mode = 1;
    if ((*(u8 **)(m + 0x24))[0x46] != 5) return 1;
    if ((*(u16 *)(m + 0x34) & 0x1000) == 0) return 1;
    if (*(s8 *)(m + 0x20) < 0) return 1;
    if (*(s32 *)(m + 0x98) == 0) return 1;
    {
        f32 *hp = func_0037E0B8(m);
        if (hp == 0) return 1;
        if (*hp <= 0.0f) return 1;
    }
    if (shock_slot_find((s32)m) != -1) return 1;
    override = held_item_us[0];
    for (i = 0; i < 30; i++) {
        if (shock_mod_slots_us[i].x18 == 0) {
            u8 *q;
            s32 got;
            slot = (ShockSlot *)&shock_mod_slots_us[i];
            slot->timer = D_L01_002822A0_0034BF98[mode][weapon].seconds * 60;
            slot->arc = D_L01_002822A0_0034BF98[mode][weapon].arc_damage;
            if (override == 0x27) slot->arc = ((ShockWeaponEntry *)(item_weapon_rows_us[0x27] * 240 + (u8 *)weapon_table_l01_us))->damage * 0.25f;
            else if (override == 0x77) slot->arc = ((ShockWeaponEntry *)(item_weapon_rows_us[0x77] * 240 + (u8 *)weapon_table_l01_us))->damage * 0.25f;
            else if (override == 0x2F) slot->arc = ((ShockWeaponEntry *)(item_weapon_rows_us[0x2F] * 240 + (u8 *)weapon_table_l01_us))->damage * 0.25f;
            else if (override == 0x15) slot->arc = ((ShockWeaponEntry *)(item_weapon_rows_us[0x15] * 240 + (u8 *)weapon_table_l01_us))->damage * 0.25f;
            else if (override == 0x47) slot->arc = ((ShockWeaponEntry *)(item_weapon_rows_us[0x47] * 240 + (u8 *)weapon_table_l01_us))->damage * 0.25f;
            slot->rate = D_L01_002822A0_0034BF98[mode][weapon].interval;
            slot->target = m;
            slot->owner = owner;
            slot->zero = 0;
            health = func_0037E0B8(m);
            *health -= D_L01_002822A0_0034BF98[mode][weapon].damage;
            got = 0;
            if (*(u16 *)(slot->target + 0x34) & 0x20) {
                q = *(u8 **)(*(u8 **)(slot->target + 0x68) + 0x10);
                if (q != 0 && *(s16 *)q != 0) {
                    r = q[4]; g = q[5]; b = q[6];
                    got = 1;
                }
            }
            if (!got) func_003C1A60(slot->target, &r, &g, &b);
            slot->threshold = 0.0f;
            slot->amount = 0xFF0000;
            slot->active = 1;
            slot->color = (b << 16) + (g << 8) + r;
            result = 0;
            if (*health <= slot->threshold && shock_mod_moby_us != 0) {
                s32 who;
                func_003886E8(direction, (f32 *)(slot->target + 0xC0), -1.0f);
                func_00388830(&hit, &hit, 0.00166666682f);
                who = slot->owner;
                *(s32 *)(shock_mod_moby_us + 0xB8) = who;
                damage_info_fill(&hit, who, 0x410000, 0.001f, direction);
                hit.position = *(s128 *)direction;
                ((f32 *)&hit)[3] = 5627.9248046875f;
                hit.kind = 5;
                hit.enabled = 1;
                hit.active = 1;
                hit.class_id = *(u16 *)(slot->target + 0xAA);
                damage_queue(slot->target, &hit);
                slot->target = 0;
            }
            break;
        }
    }
    return result;
}
/* localdecomp:end func_L01_0034BF98 */
