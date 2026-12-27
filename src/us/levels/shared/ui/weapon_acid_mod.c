#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/enemy.h"
extern u8 item_flags_us[];
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/globals_ui.h"
#include "structs/weapon.h"
extern struct AcidModSlots acid_mod_slots_us[];

/* localdecomp:start func_L01_0031AC38 */
typedef struct {
    /* 0x00 */ s32 timer;
    /* 0x04 */ s32 color;
    /* 0x08 */ s32 amount;
    /* 0x0C */ s32 zero;
    /* 0x10 */ f32 speed;
    /* 0x14 */ u8 *owner;
    /* 0x18 */ s32 arg;
    /* 0x1C */ s32 active;
} AcidSlotRecord;
typedef struct {
    /* 0x00 */ f32 per_second;
    /* 0x04 */ s32 seconds;
    /* 0x08 */ u8 pad8[8];
} AcidRow;
extern struct WeaponRow weapon_table_l01_us[];
extern u8 item_weapon_rows_us[];
extern AcidRow D_L01_002749C0[][204];
extern struct DamageRecord *moby_damage_record_us(struct Moby *);
extern s32 acid_mod_find_slot(s32);
extern void get_moby_color_us(u8 *, s32 *, s32 *, s32 *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ u8 *unk_10;
} WeaponAcidModVars;


/* the item (through the `item_weapon_rows_us` map) is owned and at level 2 */
static __inline__ u8 isV2_0031B090(s32 n) {
    if (weapon_table_l01_us[item_weapon_rows_us[n]].is_weapon) {
        if (weapon_table_l01_us[item_weapon_rows_us[n]].level == 2) return 1;
        return 0;
    }
    return 0;
}
/* the item (through the `item_weapon_rows_us` map) is owned and at level 3; the u8 flag gives retail's andi */
static __inline__ u8 isV3_0031B090(s32 n) {
    u8 v3;
    return v3 = weapon_table_l01_us[item_weapon_rows_us[n]].is_weapon && weapon_table_l01_us[item_weapon_rows_us[n]].level == 3;
}
/* Tries to put acid on a hit target: only if the weapon's base item has the acid mod (flag bit
   3), the target is a live enemy with health and is not already affected. Returns 0 when a slot
   was taken, 1 otherwise; damage and duration come from the stronger table at weapon level 2 or
   3. */
s32 weapon_acid_mod_us(struct Moby *m, s32 weapon, s32 arg) {
    s32 result = 1;
    s32 mode;
    s32 effective = ((struct WeaponRow *)(weapon * 240 + (u8 *)weapon_table_l01_us))->prev_row;
    unsigned long flags;
    struct DamageRecord *health;
    s32 i;
    s32 r, g, b;
    AcidSlotRecord *entry;
    if (effective == 0) effective = weapon;
    flags = item_flags_us[effective];
    if (((flags >> 3) & 1) == 0) return 1;
    mode = 0;
    if (isV2_0031B090(effective) || isV3_0031B090(effective)) mode = 1;
    if (m->pclass->kind != 5) return 1;
    if ((m->mode_flags & 0x1000) == 0) return 1;
    if ((s8)m->state < 0) return 1;
    if (m->collision == 0) return 1;
    health = moby_damage_record_us(m);
    if (health == 0) return 1;
    if (health->health <= 0.0f) return 1;
    if (acid_mod_find_slot((s32)m) != -1) return 1;
    for (i = 0; i < 30; i++) {
        if (acid_mod_slots_us[i].id == 0) {
            u8 *q;
            s32 got = 0;
            entry = (AcidSlotRecord *)&acid_mod_slots_us[i];
            entry->owner = m;
            entry->timer = D_L01_002749C0[mode][weapon].seconds * 60;
            entry->speed = D_L01_002749C0[mode][weapon].per_second * 0.01666667f;
            if (m->mode_flags & 0x20) {
                q = ((WeaponAcidModVars *)m->pvar)->unk_10;
                if (q != 0 && *(s16 *)q != 0) {
                    r = q[4]; g = q[5]; b = q[6];
                    got = 1;
                }
            }
            if (!got) get_moby_color_us(entry->owner, &r, &g, &b);
            entry->color = (b << 16) + (g << 8) + r;
            entry->amount = 0x8000;
            entry->arg = arg;
            entry->zero = 0;
            entry->active = 1;
            result = 0;
            break;
        }
    }
    return result;
}
/* localdecomp:end func_L01_0031AC38 */
