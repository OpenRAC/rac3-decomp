#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/hero/hero_morph_end_send_mp.h"

/* localdecomp:start func_L39_00620AF8 */
typedef struct { u8 pad0[0x1A14]; u8 f1A14; } MorphEndHero;
extern s32 guber_event_exists_mp(void *, s32);
extern s32 guber_event_new(void *, s32, s32, s32);
extern void guber_event_write(s32, void *, s32);

/* For a local hero, queues an end-of-effect event (type 8 when `alternate` is set, else 6)
   carrying two bytes, unless one of that type is already queued. */
void hero_morph_end_send_mp(MorphEndHero *ratchet, s32 result_a, s32 alternate, s32 result_b) {
    u8 byte;
    s32 event;
    if (ratchet->f1A14 != 0) {
        if (alternate != 0) {
            if (guber_event_exists_mp(ratchet, 8) == 0) {
                event = guber_event_new(ratchet, 8, 0, 0);
                byte = result_a;
                guber_event_write(event, &byte, 1);
                byte = result_b;
                guber_event_write(event, &byte, 1);
            }
        } else {
            if (guber_event_exists_mp(ratchet, 6) == 0) {
                event = guber_event_new(ratchet, 6, 0, 0);
                byte = result_a;
                guber_event_write(event, &byte, 1);
                byte = result_b;
                guber_event_write(event, &byte, 1);
            }
        }
    }
}
/* localdecomp:end func_L39_00620AF8 */

/* localdecomp:start func_L39_00620BE8 */
void moby_class_copy_anims(s32, s32);

/* Gives 21 moby classes the interface data of class 0x171C (`moby_class_copy_anims`). */
void mp_class_interfaces_copy(void) {
    moby_class_copy_anims(0x18CB, 0x171C);
    moby_class_copy_anims(0x18CC, 0x171C);
    moby_class_copy_anims(0x18CF, 0x171C);
    moby_class_copy_anims(0x18CD, 0x171C);
    moby_class_copy_anims(0x1ADC, 0x171C);
    moby_class_copy_anims(0x16DB, 0x171C);
    moby_class_copy_anims(0x1CFC, 0x171C);
    moby_class_copy_anims(0x1E68, 0x171C);
    moby_class_copy_anims(0x1E07, 0x171C);
    moby_class_copy_anims(0x1CFB, 0x171C);
    moby_class_copy_anims(0x1E77, 0x171C);
    moby_class_copy_anims(0x1E78, 0x171C);
    moby_class_copy_anims(0x1CFD, 0x171C);
    moby_class_copy_anims(0x1CFE, 0x171C);
    moby_class_copy_anims(0x1E4C, 0x171C);
    moby_class_copy_anims(0x1E65, 0x171C);
    moby_class_copy_anims(0x1E4D, 0x171C);
    moby_class_copy_anims(0x1E69, 0x171C);
    moby_class_copy_anims(0x1E59, 0x171C);
    moby_class_copy_anims(0x1E7A, 0x171C);
    moby_class_copy_anims(0x1E83, 0x171C);
}
/* localdecomp:end func_L39_00620BE8 */

/* localdecomp:start func_L39_00620CF8 */
typedef struct {
    u8 pad0[30];
    s16 h30;
    u8 pad32[33 - 32];
    s8 b33;
    u8 pad34[128 - 34];
} MpWeaponRow;
typedef union {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} HeroAmmoDecodeBuf;
extern MpWeaponRow mp_weapon_table[];
extern u8 hero_weapon_bits_decode_table[];
extern s32 hero_weapon_upgraded_mp(u8 *, s32);

/* Returns the ammo a hero has for item `item` (-1 means the held item), read from its protected
   slot; 1 when the item's table row (the upgraded one if owned) has no ammo limit. */
s16 hero_ammo_mp(u8 *ratchet, s32 item) {
    MpWeaponRow *row;
    HeroAmmoDecodeBuf raw;
    u8 *ammo_slot;
    u8 *slot;
    u8 *dst;
    u16 ammo;
    u32 a;
    u32 b;
    s32 index, phase, column, j;

    if (item == -1) {
        item = *(s32 *)(ratchet + 0x478);
    }
    if (hero_weapon_upgraded_mp(ratchet, item)) {
        row = &mp_weapon_table[mp_weapon_table[item].b33];
    } else {
        row = &mp_weapon_table[item];
    }
    if (row->h30 == 0) {
        return 1;
    }
    ammo_slot = (u8 *)(item + (u32)ratchet);
    ammo_slot += 0x1A52;
    slot = ammo_slot;
    if (*slot == 0) {
        ammo = 0;
    } else {
        index = *slot;
        phase = ((u32)slot - index) & 7;
        column = index + 1;
        dst = raw.b;
        for (j = 0; j < 24; j += 3) {
            *dst++ = hero_weapon_bits_decode_table[((phase + j) & 7) * 209 + column];
        }
        a = raw.w[0] ^ (u32)slot;
        b = raw.w[1] ^ a;
        raw.w[0] = a;
        raw.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
        ammo = raw.h[2];
    }
    return ammo;
}
/* localdecomp:end func_L39_00620CF8 */
