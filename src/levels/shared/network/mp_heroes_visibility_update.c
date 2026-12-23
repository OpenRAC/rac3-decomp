#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_00241128.h"

/* localdecomp:start func_L39_0061C520 */
__asm__(".extern D_L39_00241120, 16");
extern s32 *mp_local_player_count;
extern s32 split_screen_view_index;
extern s32 mp_current_mode;
extern u8 hero_value_decode_table[];
typedef struct { u8 pad[0xA4]; u8 flags[0x100]; } MpPlayerViewSettings;
extern MpPlayerViewSettings mp_player_settings;
typedef struct { u8 pad[0x4500]; } MpLocalHeroRecord;
extern MpLocalHeroRecord mp_local_heroes[];
extern s32 hero_camera_option_active_mp(void *);
extern void hero_hand_item_restore_mp(void *, s32);
extern void mp_vehicle_view_mode_update(void);

/* Reads a protected 16-bit value: the byte at `slot` picks a slot in the scattered table
   `hero_value_decode_table`, whose bytes are gathered and unscrambled with a key made from the byte's
   address. A slot of 0 reads as 0. */
static __inline__ s16 dec16_0061C520(u8 *slot) {
    u32 raw[2];
    u32 mixed;
    u8 *dst;
    s32 column, phase, i;
    if (*slot == 0) {
        return 0;
    }
    column = *slot + 1;
    phase = ((s32)slot - *slot) & 7;
    dst = (u8 *)raw;
    for (i = 0; i < 24; i += 3) {
        *dst++ = hero_value_decode_table[column + ((phase + i) & 7) * 255];
    }
    raw[0] ^= (u32)slot;
    mixed = raw[1] ^ raw[0];
    raw[1] = (mixed >> 16) / (((mixed ^ (mixed >> 16)) << 16) + 1);
    return *(u16 *)&raw[1];
}

/* Reads a protected 32-bit value: the byte at `slot` picks a slot in the scattered table
   `hero_value_decode_table`, whose bytes are gathered and unscrambled with a key made from the byte's
   address. A slot of 0 reads as 0. */
static __inline__ u32 dec32_0061C520(u8 *slot) {
    u32 raw[2];
    u8 *dst;
    s32 column, phase, i;
    if (*slot == 0) {
        return 0;
    }
    column = *slot + 1;
    phase = ((s32)slot - *slot) & 7;
    dst = (u8 *)raw;
    for (i = 0; i < 40; i += 5) {
        *dst++ = hero_value_decode_table[column + ((phase + i) & 7) * 255];
    }
    raw[0] ^= (u32)slot;
    raw[1] ^= raw[0];
    return raw[1];
}

/* Returns whether the protected 32-bit value at `slot` equals `value`. */
static __inline__ s32 eq32_0061C520(u8 *slot, u32 value) {
    return dec32_0061C520(slot) == value;
}

/* Updates, for every multiplayer hero, whether his body and held-item mobys are drawn (mode bit
   0 of +0x34, probably "hidden"). The local hero's are hidden when one of what are probably the
   first-person cases applies; otherwise the bits are cleared (except in state 0x31 or with the
   special item), and a few item mobys stay hidden. */
void mp_heroes_visibility_update(void) {
    s32 i;
    for (i = 0; i < *mp_local_player_count; i++) {
        u8 *ratchet = (u8 *)&mp_local_heroes[i];
        if (ratchet != 0) {
            s32 j;
            u8 *item_slot;
            s32 s22, hidden, state_is_two;
            s32 first_person, qualifies, special_item;

            s22 = 0;
            if (dec16_0061C520(ratchet + 0x314) != 0
                || (ratchet[0x1A0A] != 0 && (eq32_0061C520(ratchet + 0x19E4, 1) || eq32_0061C520(ratchet + 0x19E4, 0x1D)))) {
                s22 = 1;
            }

            first_person = 0;
            if (mp_player_settings.flags[*(s32 *)(ratchet + 0x2544)] == 1) {
                qualifies = eq32_0061C520(ratchet + 0x19E4, 1) || eq32_0061C520(ratchet + 0x19E4, 0x1D) || ratchet[0x24FE] != 0 || ratchet[0x2500] != 0;
                if (qualifies == 1) {
                    first_person = 1;
                }
            }

            state_is_two = hero_camera_option_active_mp(ratchet) == 2;
            special_item = 0;
            if (eq32_0061C520(ratchet + 0x19E6, 0x14) || eq32_0061C520(ratchet + 0x19E4, 0x7A)) {
                if (ratchet[0x1A0A] != 0) {
                    special_item = 1;
                }
            }

            hidden = 0;
            if ((state_is_two || s22 || first_person || special_item) && i == split_screen_view_index) {
                hidden = 1;
                *(u16 *)(*(u8 **)(ratchet + 0x424) + 0x34) |= 1;
                item_slot = ratchet;
                for (j = 0; j < 6; j++) {
                    if (j != 0) {
                        if (*(u8 **)(item_slot + 0x450) != 0) {
                            *(u16 *)(*(u8 **)(item_slot + 0x450) + 0x34) |= 1;
                        }
                        if (*(u8 **)(item_slot + 0x454) != 0) {
                            *(u16 *)(*(u8 **)(item_slot + 0x454) + 0x34) |= 1;
                        }
                    }
                    item_slot += 0x50;
                }
                if (*(s32 *)(ratchet + 0x478) == 10 && *(u8 **)(ratchet + 0x450) != 0 && mp_current_mode == 0
                    && *(*(u8 **)(ratchet + 0x450) + 0x20) != 0) {
                    *(u16 *)(*(u8 **)(ratchet + 0x450) + 0x34) &= 0xFFBE;
                }
                hero_hand_item_restore_mp(ratchet, 1);
            }
            if (hidden == 0) {
                if (!eq32_0061C520(ratchet + 0x19E4, 0x31) && special_item == 0) {
                    *(u16 *)(*(u8 **)(ratchet + 0x424) + 0x34) &= 0xFFFE;
                    for (j = 0; j < 6; j++) {
                        u8 *slot_rec = ratchet + j * 0x50;
                        if (*(u8 **)(slot_rec + 0x450) != 0) {
                            *(u16 *)(*(u8 **)(slot_rec + 0x450) + 0x34) &= 0xFFFE;
                        }
                        if (*(u8 **)(slot_rec + 0x454) != 0) {
                            *(u16 *)(*(u8 **)(slot_rec + 0x454) + 0x34) &= 0xFFFE;
                        }
                    }
                    hero_hand_item_restore_mp(ratchet, 0);
                }
                if (*(s32 *)(ratchet + 0x251C) != 0 && *(s32 *)(ratchet + 0x478) == 10) {
                    if (*(u8 **)(ratchet + 0x450) != 0) {
                        *(u16 *)(*(u8 **)(ratchet + 0x450) + 0x34) |= 1;
                    }
                    if (*(u8 **)(ratchet + 0x454) != 0) {
                        *(u16 *)(*(u8 **)(ratchet + 0x454) + 0x34) |= 1;
                    }
                }
                if ((ratchet[0x1A10] != 0 && *(s32 *)(ratchet + 0x478) == 10) || ratchet[0x1A0B] != 0) {
                    if (*(u8 **)(ratchet + 0x450) != 0) {
                        *(u16 *)(*(u8 **)(ratchet + 0x450) + 0x34) |= 0x41;
                    }
                }
            }
        }
    }
    mp_vehicle_view_mode_update();
}
/* localdecomp:end func_L39_0061C520 */
