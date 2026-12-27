#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/shared_effects_records.h"
#include "common.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_effects.h"
#include "structs/weapon.h"
#include "structs/effects_types.h"
#include "structs/enemy.h"

extern struct ShockModSlots shock_mod_slots_us[];

extern void vec_set_length_us(void *, void *, f32);
extern void vec_scale_us(void *, void *, f32);

/* localdecomp:start func_L01_0034BF98 */
typedef struct { f32 damage, arc_damage; s32 seconds; f32 interval; } Row;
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
extern struct WeaponRow weapon_table_l01_us[];
extern u8 item_flags_us[];
extern u8 item_weapon_rows_us[];
extern s32 held_item_us[];
extern Row D_L01_002822A0_0034BF98[][204];
__asm__(".extern D_L01_001DD418, 4");
extern s32 shock_mod_moby_us;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ u8 *unk_10;
} WeaponShockModVarsView;


/* the item (through the `item_weapon_rows_us` map) is owned and at the given level */
static __inline__ u8 atLevel_0034C9F0(s32 n, s32 level) {
    if (weapon_table_l01_us[item_weapon_rows_us[n]].is_weapon) {
        if (weapon_table_l01_us[item_weapon_rows_us[n]].level == level) return 1;
        return 0;
    }
    return 0;
}
/* the item (through the `item_weapon_rows_us` map) is owned and at level 3 */
static __inline__ u8 isV3_0034C9F0(s32 n) {
    u8 v3;
    return v3 = weapon_table_l01_us[item_weapon_rows_us[n]].is_weapon && weapon_table_l01_us[item_weapon_rows_us[n]].level == 3;
}
/* Applies a gun's shock mod to a target: if the item has the mod and the target is a live enemy
   not already shocked, deals the first damage and takes a free slot for the arcs that follow,
   finishing the target at once if that damage kills it. Returns 0 when a slot was taken and 1
   otherwise. */
s32 weapon_shock_mod_us(struct ClassL01_0034bf98Record *m, s32 weapon, s32 owner) {
    extern struct DamageRecord *moby_damage_record_us(struct ClassL01_0034bf98Record *);
    extern s32 shock_slot_find(s32);
    extern void get_moby_color_us(u8 *, s32 *, s32 *, s32 *);
    extern void damage_info_fill(void *, s32, s32, f32, void *);
    extern void damage_queue(u8 *, void *);
    f32 direction[4] __attribute__((aligned(16)));
    ShockHit hit;
    s32 result = 1;
    s32 bank1_level = 2; /* the first item level of the second table bank */
    s32 mode;
    s32 effective = ((struct WeaponRow *)(weapon * 240 + (u8 *)weapon_table_l01_us))->prev_row;
    unsigned long flags;
    struct DamageRecord *health;
    s32 i;
    s32 r, g, b;
    s32 override;
    ShockSlot *slot;
    if (effective == 0) effective = weapon;
    flags = item_flags_us[effective];
    if (((flags >> 1) & 1) == 0) return 1;
    mode = 0;
    if (atLevel_0034C9F0(effective, bank1_level) || isV3_0034C9F0(effective)) mode = 1;
    if ((*(u8 **)&m->unk_24)[0x46] != 5) return 1;
    if ((m->mode_flags & 0x1000) == 0) return 1;
    if (m->state < 0) return 1;
    if (m->collision == 0) return 1;
    {
        struct DamageRecord *hp = moby_damage_record_us(m);
        if (hp == 0) return 1;
        if (hp->health <= 0.0f) return 1;
    }
    if (shock_slot_find((s32)m) != -1) return 1;
    override = held_item_us[0];
    for (i = 0; i < 30; i++) {
        if (shock_mod_slots_us[i].unk_18 == 0) {
            u8 *q;
            s32 got;
            slot = (ShockSlot *)&shock_mod_slots_us[i];
            slot->timer = D_L01_002822A0_0034BF98[mode][weapon].seconds * 60;
            slot->arc = D_L01_002822A0_0034BF98[mode][weapon].arc_damage;
            if (override == 0x27) slot->arc = ((struct WeaponRow *)(item_weapon_rows_us[0x27] * 240 + (u8 *)weapon_table_l01_us))->damage * 0.25f;
            else if (override == 0x77) slot->arc = ((struct WeaponRow *)(item_weapon_rows_us[0x77] * 240 + (u8 *)weapon_table_l01_us))->damage * 0.25f;
            else if (override == 0x2F) slot->arc = ((struct WeaponRow *)(item_weapon_rows_us[0x2F] * 240 + (u8 *)weapon_table_l01_us))->damage * 0.25f;
            else if (override == 0x15) slot->arc = ((struct WeaponRow *)(item_weapon_rows_us[0x15] * 240 + (u8 *)weapon_table_l01_us))->damage * 0.25f;
            else if (override == 0x47) slot->arc = ((struct WeaponRow *)(item_weapon_rows_us[0x47] * 240 + (u8 *)weapon_table_l01_us))->damage * 0.25f;
            slot->rate = D_L01_002822A0_0034BF98[mode][weapon].interval;
            slot->target = m;
            slot->owner = owner;
            slot->zero = 0;
            health = moby_damage_record_us(m);
            health->health -= D_L01_002822A0_0034BF98[mode][weapon].damage;
            got = 0;
            if (((struct Moby *)slot->target)->mode_flags & 0x20) {
                q = ((WeaponShockModVarsView *)((struct Moby *)slot->target)->pvar)->unk_10;
                if (q != 0 && *(s16 *)q != 0) {
                    r = q[4]; g = q[5]; b = q[6];
                    got = 1;
                }
            }
            if (!got) get_moby_color_us(slot->target, &r, &g, &b);
            slot->threshold = 0.0f;
            slot->amount = 0xFF0000;
            slot->active = 1;
            slot->color = (b << 16) + (g << 8) + r;
            result = 0;
            if (health->health <= slot->threshold && shock_mod_moby_us != 0) {
                s32 who;
                vec_scale_us(direction, (slot->target + 0xC0), -1.0f);
                vec_set_length_us(&hit, &hit, 0.00166666682f);
                who = slot->owner;
                *(s32 *)&((struct Moby *)shock_mod_moby_us)->parent = who;
                damage_info_fill(&hit, who, 0x410000, 0.001f, direction);
                hit.position = *(vu0_q *)direction;
                ((vu0_v4 *) &hit)->w = 5627.9248046875f;
                hit.kind = 5;
                hit.enabled = 1;
                hit.active = 1;
                hit.class_id = ((struct Moby *)slot->target)->oclass;
                damage_queue(slot->target, &hit);
                slot->target = 0;
            }
            break;
        }
    }
    return result;
}
/* localdecomp:end func_L01_0034BF98 */
