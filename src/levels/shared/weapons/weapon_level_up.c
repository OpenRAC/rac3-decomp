#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

typedef struct {
    u8 b0;
    u8 pad1[0x45];
    s16 next_row;
    s16 prev_row;
    u8 pad4A[0x1E];
    s32 level_xp;
    u8 pad6C[0x1E];
    u16 max_ammo;
    u8 pad8C[0xF0 - 0x8C];
} WeaponUpgradeRow;
typedef struct {
    s32 v[12];
} QuickSelectExclusions;
typedef struct {
    u8 pad[6];
    s16 f6;
    u8 pad8[2];
} QuickSelectListEntry;
typedef struct {
    u8 b0;
    u8 pad[239];
} E_00416968;
typedef struct {
    u8 pad0[8];
    s32 w8;
    u8 padC[0xF0 - 0xC];
} S_416A10;
typedef struct {
    u8 pad0[0x84];
    u16 field_84;
    u8 pad86[8];
    u16 start_ammo;
    u8 pad90[0x60];
} Entry;
typedef struct {
    u8 b0;
    u8 b1;
    u8 pad[122];
    s32 f124;
    u8 pad2[4];
    u16 h132;
    u8 pad3[106];
} Ent_00416BF8;
typedef struct {
    s32 item;
    s32 level;
} VendorItemLevel;
typedef struct { s32 a[5]; } S5_004176B0;
typedef struct {
    u8 b0;
    u8 pad1[71];
    s16 prev_row;
    u8 pad2[58];
    u16 h132;
    u8 pad3[4];
    u16 max_ammo;
    u8 pad4[100];
} S_004176F8;
typedef int s128_417810 __attribute__((mode(TI)));
typedef struct {
    union {
        s128_417810 q[15];
        struct {
            u8 b0;
            u8 depth;
            u8 pad2[68];
            s16 child;
            s16 parent;
        } f;
    } u;
} S_417810;
typedef struct { unsigned char a; unsigned char b; char pad[238]; } S_00417920;

/* localdecomp:start func_L01_00418C80 */
extern void func_L01_00418C80(void);

extern s16 D_L01_001EA744[];
 
/* Clears the halfword D_L01_001EA744 (+0x84 of the screen state). */
void func_L01_00418C80(void) {
    D_L01_001EA744[0] = 0;
}
/* localdecomp:end func_L01_00418C80 */

/* localdecomp:start func_L01_00418C90 */
extern WeaponUpgradeRow weapon_table_l01[];
extern u8 item_weapon_rows[];
extern s32 item_xp[];
extern s32 item_ammo[];

/* Moves an item to its weapon row's next level, if it has one: raises the item's XP to at least
   the old row's threshold and, for a weapon, refills its ammo to the new row's maximum. */
void weapon_level_up(s32 item) {
    WeaponUpgradeRow *row = &weapon_table_l01[item_weapon_rows[item]];
    s16 next_row = row->next_row;
    if (next_row == 0) {
        return;
    }
    {
        s32 level_xp = row->level_xp;
        if (level_xp >= 0) {
            level_xp <<= 5;
            if (item_xp[item] < level_xp) {
                item_xp[item] = level_xp;
            }
        }
    }
    item_weapon_rows[item] = next_row;
    if (weapon_table_l01[item_weapon_rows[item]].b0 != 0) {
        item_ammo[item] = weapon_table_l01[item_weapon_rows[item]].max_ammo;
    }
}
/* localdecomp:end func_L01_00418C90 */

LINKER_REMNANT("asm/levels", func_L01_00418D40);

/* localdecomp:start func_L01_00418D48 */
extern WeaponUpgradeRow weapon_table_l01[];

/* Returns how many levels above its first one the weapon row chain containing this row has. */
s32 weapon_max_level(s32 row) {
    s32 count = 0;
    s32 cur_row = row;

    while (((WeaponUpgradeRow *)(cur_row * 240 + (s32)weapon_table_l01))->prev_row != 0) {
        cur_row = ((WeaponUpgradeRow *)(cur_row * 240 + (s32)weapon_table_l01))->prev_row;
    }
    if (((WeaponUpgradeRow *)(cur_row * 240 + (s32)weapon_table_l01))->next_row != 0) {
        do {
            cur_row = ((WeaponUpgradeRow *)(cur_row * 240 + (s32)weapon_table_l01))->next_row;
            count++;
        } while (((WeaponUpgradeRow *)(cur_row * 240 + (s32)weapon_table_l01))->next_row != 0);
    }
    return count;
}
/* localdecomp:end func_L01_00418D48 */

/* localdecomp:start func_L01_00418DE0 */
extern WeaponUpgradeRow weapon_table_l01[];
extern u8 item_weapon_rows[];
extern s32 weapon_max_level(s32);
/* Sets an item to the given level of its weapon row chain. Returns 1, or 0 if the chain does not
   go that high. */
s32 weapon_set_level(s32 item, s32 level) {
    s32 row = item;
    s32 ok = 0;
    s32 i;
    if (weapon_max_level(row) >= level) {
        while (((WeaponUpgradeRow *)(row * 240 + (s32)weapon_table_l01))->prev_row != 0) {
            row = ((WeaponUpgradeRow *)(row * 240 + (s32)weapon_table_l01))->prev_row;
            item = row;
        }
        for (i = 0; i < level; i++) {
            row = ((WeaponUpgradeRow *)(row * 240 + (s32)weapon_table_l01))->next_row;
        }
        item_weapon_rows[item] = row;
        ok = 1;
    }
    return ok;
}
/* localdecomp:end func_L01_00418DE0 */

/* localdecomp:start func_L01_00418EC8 */

extern QuickSelectExclusions quick_select_excluded_items;

/* Returns 1 if the item is in the zero-terminated list at `quick_select_excluded_items`, which keeps items off
   quick select. */
s32 item_quick_select_excluded(s32 item) {
    QuickSelectExclusions list = quick_select_excluded_items;
    s32 *entry;

    if (list.v[0] != 0) {
        entry = list.v;
        do {
            if (item == *entry) {
                return 1;
            }
            entry++;
        } while (*entry != 0);
    }
    return 0;
}
/* localdecomp:end func_L01_00418EC8 */

/* localdecomp:start func_L01_00418F70 */
extern QuickSelectListEntry quick_select_listed_items[];
/* Returns 1 if the item appears in the -1 terminated table at `quick_select_listed_items`, which makes it
   available on quick select. */
s32 item_quick_select_listed(s32 item) {
    s32 i;
    for (i = 0; quick_select_listed_items[i].f6 != -1; i++) {
        if (item == quick_select_listed_items[i].f6) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_00418F70 */

/* localdecomp:start func_L01_00418FB8 */
extern WeaponUpgradeRow weapon_table_l01[];
extern u8 item_weapon_rows[];
extern s32 item_quick_select_excluded(s32);
extern s32 item_quick_select_listed(s32);
/* Returns whether an item may be put on quick select: not items 2, 3, 9 or those in the
   exclusion list; items 36 to 38, weapons and those in the extra table may. */
s32 item_can_quick_select(s32 item) {
    if (item == 9) {
        return 0;
    }
    if (item == 3) {
        return 0;
    }
    if (item == 2) {
        return 0;
    }
    if ((u32)(item - 36) < 3) {
        return 1;
    }
    if (item_quick_select_excluded(item)) {
        return 0;
    }
    if (((E_00416968 *)&weapon_table_l01)[item_weapon_rows[item]].b0) {
        return 1;
    }
    return item_quick_select_listed(item) != 0;
}
/* localdecomp:end func_L01_00418FB8 */

/* localdecomp:start func_L01_00419060 */
extern WeaponUpgradeRow weapon_table_l01[];

extern s32 item_can_quick_select(s32);
extern u8 item_weapon_rows[];
extern s32 quick_select_rings;
extern s32 front_quick_select_items_second;

/* Puts a quick-selectable hand item into the first free slot of the two quick-select rings,
   unless it is already on one. */
void quick_select_add(s32 item) {
    s32 slot;

    if (item_can_quick_select(item) == 0) {
        return;
    }
    if ((((S_416A10 *)&weapon_table_l01) + item_weapon_rows[item])->w8 != 0 && item != 30) {
        return;
    }
    for (slot = 0; slot < 8 && (&quick_select_rings)[slot] != 0; slot++) {
        if ((&quick_select_rings)[slot] == item || (&front_quick_select_items_second)[slot] == item) {
            return;
        }
    }
    if (slot < 8) {
        (&quick_select_rings)[slot] = item;
        return;
    }
    for (slot = 0; slot < 8 && (&front_quick_select_items_second)[slot] != 0; slot++) {
    }
    if (slot < 8) {
        (&front_quick_select_items_second)[slot] = item;
    }
}
/* localdecomp:end func_L01_00419060 */

/* localdecomp:start func_L01_00419188 */
extern s32 vendor_stock_add(s32 idx);
extern WeaponUpgradeRow weapon_table_l01[];

extern u8 item_owned[];
extern u8 item_weapon_rows[];
extern u8 item_new[];
extern s32 item_ammo[];
extern s32 objectives_refresh_all(void);
extern void quick_select_add(s32);

/* Gives the player an item if not already owned: marks it owned and new, gives a gun without
   ammo its starting rounds, and adds it to the vendor stock and quick select. */
void item_give(s32 item) {
    Entry *row;

    if (item_owned[item] == 0) {
        item_owned[item] = 1;
        item_new[item] = 1;
        row = &((Entry *)&weapon_table_l01)[item_weapon_rows[item]];
        objectives_refresh_all();
        if (row->field_84 != 0 && item_ammo[item] == 0) {
            item_ammo[item] = row->start_ammo;
        }
        ((void (*)(s32))vendor_stock_add)(item);
        quick_select_add(item);
    }
}
/* localdecomp:end func_L01_00419188 */

/* localdecomp:start func_L01_00419248 */
extern WeaponUpgradeRow weapon_table_l01[];

extern u8 item_weapon_rows[];
extern u8 item_owned[];
/* Real table holds 32 slots; declared small so the address is one la. */
extern u16 vendor_stock[4];

/* Adds an item to the vendor's stock list if its weapon row is one the vendor handles: fills the
   item's existing for-sale slot or the first empty one, with bit 15 set if owned. Returns 1 if
   stored. */
s32 vendor_stock_add(s32 item) {
    Ent_00416BF8 *row = &((Ent_00416BF8 *)&weapon_table_l01)[item_weapon_rows[item]];
    s32 stored = 0;
    s32 i;
    u16 entry;
    s32 owned_bit;

    if (row->b0 != 0 && row->b1 == 0 && (row->f124 != 0 || row->h132 != 0)) {
        for (i = 0; i < 32; i++) {
            entry = vendor_stock[i];
            if (((entry & 0x3FFF) == item && !(entry & 0x4000)) || entry == 0xFFFF) {
                owned_bit = item_owned[item] ? 0x8000 : 0;
                vendor_stock[i] = item | owned_bit;
                stored = 1;
                break;
            }
        }
    }
    return stored;
}
/* localdecomp:end func_L01_00419248 */

LINKER_REMNANT("asm/levels", func_L01_00419310);

/* localdecomp:start func_L01_00419318 */
/* a weapon row (0xF0 bytes); `item_weapon_rows` is each item's current row */
typedef struct {
    u8 is_weapon;
    u8 level;           /* 0-7: V1 ... V5 (4), Mega, Giga, Omega (7) */
    u8 pad2[0xD0 - 2];
    s32 level_msg;      /* the message shown on reaching a new level, -1 for none */
    u8 padD4[0xF0 - 0xD4];
} WeaponMessageRow;

typedef struct {
    u16 seen;           /* times this help was shown */
    u8 pad2[10];
} HelpSeenCount;

typedef struct {
    u8 pad0[0xBE];
    u8 first_message;
} State_419318;

extern HelpSeenCount help_slots[];
extern State_419318 story_flags;
extern s32 weapons_all_max_level(void);
extern void message_show(s32 msg, s32 a, s32 b);
extern void help_queue_add(s32 msg, s32 help);
extern s32 hero_camera_allowed(void);

/* weapon_level_message: shows the item's level-up message (its row's +0xD0), then the help
   that goes with the item and its new level (`help_queue_add`: a message and its help
   entry, shown while the entry has never been shown). */
void weapon_level_message(s32 item) {
    s32 msg = ((WeaponMessageRow *)weapon_table_l01)[item_weapon_rows[item]].level_msg;

    if (msg == -1) {
        return;
    }
    if (story_flags.first_message == 0 && weapons_all_max_level()) {
        story_flags.first_message = 1;
        message_show(0x12B5, -1, 0);
    } else {
        message_show(msg, -1, 0);
    }
    if (help_slots[1].seen == 0) {
        help_queue_add(0x7B0, 1);
    }
    if (help_slots[91].seen == 0 && item == 0x27 && ((WeaponMessageRow *)weapon_table_l01)[item_weapon_rows[0x27]].level == 1) {
        help_queue_add(0xC98, 91);
    }
    /* reaching V5 */
    switch (item) {
    case 0x27:
        if (((WeaponMessageRow *)weapon_table_l01)[item_weapon_rows[0x27]].level == 4 && help_slots[321].seen == 0) {
            help_queue_add(0x173B, 321);
        }
        break;
    case 0x77:
        if (((WeaponMessageRow *)weapon_table_l01)[item_weapon_rows[0x77]].level == 4 && help_slots[322].seen == 0) {
            help_queue_add(0x173C, 322);
        }
        break;
    case 0x7F:
        if (((WeaponMessageRow *)weapon_table_l01)[item_weapon_rows[0x7F]].level == 4 && help_slots[323].seen == 0) {
            help_queue_add(0x173D, 323);
        }
        break;
    case 0x37:
        if (((WeaponMessageRow *)weapon_table_l01)[item_weapon_rows[0x37]].level == 4 && help_slots[324].seen == 0) {
            help_queue_add(0x173E, 324);
        }
        break;
    case 0x87:
        if (((WeaponMessageRow *)weapon_table_l01)[item_weapon_rows[0x87]].level == 4 && help_slots[325].seen == 0) {
            help_queue_add(0x173F, 325);
        }
        break;
    case 0x47:
        if (((WeaponMessageRow *)weapon_table_l01)[item_weapon_rows[0x47]].level == 4 && help_slots[326].seen == 0) {
            help_queue_add(0x1740, 326);
        }
        break;
    case 0x57:
        if (((WeaponMessageRow *)weapon_table_l01)[item_weapon_rows[0x57]].level == 4 && help_slots[327].seen == 0) {
            help_queue_add(0x1741, 327);
        }
        break;
    case 0x6F:
        if (((WeaponMessageRow *)weapon_table_l01)[item_weapon_rows[0x6F]].level == 4 && help_slots[328].seen == 0) {
            help_queue_add(0x1742, 328);
        }
        break;
    case 0x3F:
        if (((WeaponMessageRow *)weapon_table_l01)[item_weapon_rows[0x3F]].level == 4 && help_slots[329].seen == 0) {
            help_queue_add(0x1743, 329);
        }
        break;
    case 0x67:
        if (((WeaponMessageRow *)weapon_table_l01)[item_weapon_rows[0x67]].level == 4 && help_slots[330].seen == 0) {
            help_queue_add(0x1744, 330);
        }
        break;
    case 0x4F:
        if (((WeaponMessageRow *)weapon_table_l01)[item_weapon_rows[0x4F]].level == 4 && help_slots[331].seen == 0) {
            help_queue_add(0x1745, 331);
        }
        break;
    case 0x5F:
        if (((WeaponMessageRow *)weapon_table_l01)[item_weapon_rows[0x5F]].level == 4 && help_slots[332].seen == 0) {
            help_queue_add(0x1746, 332);
        }
        break;
    case 0x8F:
        if (((WeaponMessageRow *)weapon_table_l01)[item_weapon_rows[0x8F]].level == 4 && help_slots[333].seen == 0) {
            help_queue_add(0x1747, 333);
        }
        break;
    case 0x97:
        if (((WeaponMessageRow *)weapon_table_l01)[item_weapon_rows[0x97]].level == 4 && help_slots[334].seen == 0) {
            help_queue_add(0x1748, 334);
        }
        break;
    case 0x15:
        if (((WeaponMessageRow *)weapon_table_l01)[item_weapon_rows[0x15]].level == 4 && help_slots[335].seen == 0) {
            help_queue_add(0x1749, 335);
        }
        break;
    case 0x11:
        if (((WeaponMessageRow *)weapon_table_l01)[item_weapon_rows[0x11]].level == 4 && help_slots[336].seen == 0) {
            help_queue_add(0x174A, 336);
        }
        break;
    case 0x16:
        if (((WeaponMessageRow *)weapon_table_l01)[item_weapon_rows[0x16]].level == 4 && help_slots[337].seen == 0) {
            help_queue_add(0x174B, 337);
        }
        break;
    case 0x13:
        if (((WeaponMessageRow *)weapon_table_l01)[item_weapon_rows[0x13]].level == 4 && help_slots[338].seen == 0) {
            help_queue_add(0x174C, 338);
        }
        break;
    case 0x10:
        if (((WeaponMessageRow *)weapon_table_l01)[item_weapon_rows[0x10]].level == 4 && help_slots[339].seen == 0) {
            help_queue_add(0x174D, 339);
        }
        break;
    }
    if (((WeaponMessageRow *)weapon_table_l01)[item_weapon_rows[0x97]].level == 4 && item == 0x97) {
        help_queue_add(0x174E, 340);
    }
    if (help_slots[5898].seen == 0) {
        if ((((WeaponMessageRow *)weapon_table_l01)[item_weapon_rows[0x27]].level == 2 && item == 0x27) ||
            (((WeaponMessageRow *)weapon_table_l01)[item_weapon_rows[0x3F]].level == 3 && item == 0x3F) ||
            (((WeaponMessageRow *)weapon_table_l01)[item_weapon_rows[0x77]].level == 2 && item == 0x77) ||
            (((WeaponMessageRow *)weapon_table_l01)[item_weapon_rows[0x2F]].level == 2 && item == 0x2F) ||
            (((WeaponMessageRow *)weapon_table_l01)[item_weapon_rows[0x10]].level == 2 && item == 0x10) ||
            (((WeaponMessageRow *)weapon_table_l01)[item_weapon_rows[0x13]].level == 2 && item == 0x13) ||
            (((WeaponMessageRow *)weapon_table_l01)[item_weapon_rows[0x11]].level == 2 && item == 0x11) ||
            (((WeaponMessageRow *)weapon_table_l01)[item_weapon_rows[0x5F]].level == 2 && item == 0x5F)) {
            if (hero_camera_allowed() != 2 && hero_camera_allowed() != 1) {
                help_queue_add(0x170A, 320);
            }
        }
    }
    /* reaching Omega */
    if (((WeaponMessageRow *)weapon_table_l01)[item_weapon_rows[item]].level == 7 && help_slots[341].seen == 0) {
        help_queue_add(0x174F, 341);
    }
}
/* localdecomp:end func_L01_00419318 */

/* localdecomp:start func_L01_00419C18 */
extern VendorItemLevel vendor_item_levels[];
extern unsigned char tyhrranosis_boss_defeated_flag[];
__asm__(".extern D_0014271D, 16");
extern unsigned char level_visited[8];
extern int challenge_mode_active(int a0, int a1);
/* Returns whether the vendor offers an item on the given level: always in challenge mode, for
   item 0x67 when `tyhrranosis_boss_defeated_flag` is set, and for listed items on their level or once that level's
   byte at `level_visited` is set. */
s32 vendor_item_available(s32 item, s32 level) {
    s32 i;

    if (challenge_mode_active(item, level) != 0) {
        return 1;
    }
    if (item == 0x67) {
        return tyhrranosis_boss_defeated_flag[0] != 0;
    }
    for (i = 0; vendor_item_levels[i].item != 0; i++) {
        if (item == vendor_item_levels[i].item) {
            if (vendor_item_levels[i].level == level || level_visited[vendor_item_levels[i].level] != 0) {
                return 1;
            }
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_00419C18 */

/* localdecomp:start func_L01_00419CC0 */
extern VendorItemLevel vendor_item_levels[];
/* Returns 1 if the item is in the vendor's item table `vendor_item_levels`. */
s32 vendor_item_listed(s32 item) {
    s32 i;
    for (i = 0; vendor_item_levels[i].item != 0; i++) {
        if (item == vendor_item_levels[i].item) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_00419CC0 */

/* localdecomp:start func_L01_00419D00 */
extern S5_004176B0 armor_name_text_ids;
/* Returns entry i of the five-word table at `armor_name_text_ids`. */
s32 armor_name_text_id(s32 index) {
    S5_004176B0 table = armor_name_text_ids;
    return table.a[index];
}
/* localdecomp:end func_L01_00419D00 */

/* localdecomp:start func_L01_00419D48 */
extern WeaponUpgradeRow weapon_table_l01[];
extern u8 item_weapon_rows[];
extern s32 item_ammo[];
extern s32 item_xp[];
extern s32 weapon_set_level(s32, s32);
extern s32 hero_item_request(s32);
/* Buys the Mega upgrade for an item: sets its chain to level 5, gives a gun full ammo, requests
   the new item on the hero and zeroes its XP. Returns 0 if it is not a weapon or has no such
   level. */
s32 weapon_buy_mega(s32 item) {
    s32 ok = 0;
    S_004176F8 *row;
    if ((((S_004176F8 *)&weapon_table_l01) + item_weapon_rows[item])->b0 != 0) {
        while ((((S_004176F8 *)&weapon_table_l01) + item)->prev_row != 0) {
            item = (((S_004176F8 *)&weapon_table_l01) + item)->prev_row;
        }
        ok = weapon_set_level(item, 5);
        if (ok != 0) {
            row = ((S_004176F8 *)&weapon_table_l01) + item_weapon_rows[item];
            if (row->h132 != 0) {
                item_ammo[item] = row->max_ammo;
            }
            hero_item_request(item);
            item_xp[item] = 0;
        }
    }
    return ok;
}
/* localdecomp:end func_L01_00419D48 */

/* localdecomp:start func_L01_00419E60 */
extern WeaponUpgradeRow weapon_table_l01[];



/* Copies the weapon row for the given level of an item's chain into out (the vendor's preview).
   Returns 1 if a row with that level exists. */
s32 weapon_row_at_level(S_417810 *out, s32 item, s32 level) {
    s32 found = 0;
    s32 i;

    if (level < 255) {
        while (((S_417810 *)&weapon_table_l01)[item].u.f.parent != 0) {
            item = ((S_417810 *)&weapon_table_l01)[item].u.f.parent;
        }
        for (i = 0; i < level && ((S_417810 *)&weapon_table_l01)[item].u.f.child != 0; i++) {
            item = ((S_417810 *)&weapon_table_l01)[item].u.f.child;
        }
        if (((S_417810 *)&weapon_table_l01)[item].u.f.depth == level) {
            found = 1;
            *out = ((S_417810 *)&weapon_table_l01)[item];
        }
    }
    return found;
}
/* localdecomp:end func_L01_00419E60 */

LINKER_REMNANT("asm/levels", func_L01_00419F68);

/* localdecomp:start func_L01_00419F70 */
extern WeaponUpgradeRow weapon_table_l01[];
extern unsigned char D_001425C9[];
/* Returns a tier from 0 to 2 for item 9 (probably the wrench) from its row's level byte: 2 from
   level 4, 1 above level 1, else 0. */
int item_9_level_tier(void)
{
    int one = 1;
    int level = (((S_00417920 *)&weapon_table_l01) + D_001425C9[0])->b;
    if (level >= 4) {
        return 2;
    }
    return one < level;
}
/* localdecomp:end func_L01_00419F70 */
