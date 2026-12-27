#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_00241128.h"
#include "structs/mp_hero.h"
#include "structs/moby.h"
#include "structs/shared_network_records.h"
#include "structs/globals_hero.h"
#include "structs/globals_movie.h"
#include "structs/network_types.h"

/* localdecomp:start func_L39_0061C520 */
__asm__(".extern D_L39_00241120, 16");
extern s32 *mp_local_player_count;
extern s32 split_screen_view_index;
extern s32 mp_current_mode;
extern u8 hero_value_decode_table[];
extern struct MpPlayerSettings mp_player_settings;
extern struct MpLocalHeroes mp_local_heroes[];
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
        struct MpHero *ratchet = (struct MpHero *)&mp_local_heroes[i];
        if (ratchet != 0) {
            s32 j;
            struct MpHero *item_slot;
            s32 s22, hidden, state_is_two;
            s32 first_person, qualifies, special_item;

            s22 = 0;
            if (dec16_0061C520(ratchet->unk_314) != 0
                || (ratchet->can_look != 0 && (eq32_0061C520(&ratchet->state, 1) || eq32_0061C520(&ratchet->state, 0x1D)))) {
                s22 = 1;
            }

            first_person = 0;
            if (mp_player_settings.time[ratchet->player_index] == 1) {
                qualifies = eq32_0061C520(&ratchet->state, 1) || eq32_0061C520(&ratchet->state, 0x1D) || ratchet->unk_24FE != 0 || ratchet->unk_2500 != 0;
                if (qualifies == 1) {
                    first_person = 1;
                }
            }

            state_is_two = hero_camera_option_active_mp(ratchet) == 2;
            special_item = 0;
            if (eq32_0061C520(ratchet->state_type, 0x14) || eq32_0061C520(&ratchet->state, 0x7A)) {
                if (ratchet->can_look != 0) {
                    special_item = 1;
                }
            }

            hidden = 0;
            if ((state_is_two || s22 || first_person || special_item) && i == split_screen_view_index) {
                hidden = 1;
                ((MpHeroUnk424 *)ratchet->unk_424)->unk_34 |= 1;
                item_slot = ratchet;
                for (j = 0; j < 6; j++) {
                    if (j != 0) {
                        if (item_slot->item_moby != 0) {
                            item_slot->item_moby->mode_flags |= 1;
                        }
                        if (item_slot->unk_454 != 0) {
                            ((MpHeroUnk454 *)item_slot->unk_454)->unk_34 |= 1;
                        }
                    }
                    item_slot = (struct MpHero *)&item_slot->unk_50;
                }
                if (ratchet->item_in_hand == 10 && (u8 *)ratchet->item_moby != 0 && mp_current_mode == 0
                    && *(&ratchet->item_moby->state) != 0) {
                    ratchet->item_moby->mode_flags &= 0xFFBE;
                }
                hero_hand_item_restore_mp(ratchet, 1);
            }
            if (hidden == 0) {
                if (!eq32_0061C520(&ratchet->state, 0x31) && special_item == 0) {
                    ((MpHeroUnk424 *)ratchet->unk_424)->unk_34 &= 0xFFFE;
                    for (j = 0; j < 6; j++) {
                        struct MpHeroesVisibilitySlotRec *slot_rec = (u8 *)ratchet + j * 0x50;
                        if (slot_rec->unk_450 != 0) {
                            ((MpHeroesVisibilitySlotRecUnk450 *)slot_rec->unk_450)->unk_34 &= 0xFFFE;
                        }
                        if (slot_rec->unk_454 != 0) {
                            ((MpHeroesVisibilitySlotRecUnk454 *)slot_rec->unk_454)->unk_34 &= 0xFFFE;
                        }
                    }
                    hero_hand_item_restore_mp(ratchet, 0);
                }
                if (ratchet->unk_251C != 0 && ratchet->item_in_hand == 10) {
                    if ((u8 *)ratchet->item_moby != 0) {
                        ratchet->item_moby->mode_flags |= 1;
                    }
                    if ((u8 *)ratchet->unk_454 != 0) {
                        ((MpHeroUnk454 *)ratchet->unk_454)->unk_34 |= 1;
                    }
                }
                if ((ratchet->fall_fade_pending != 0 && ratchet->item_in_hand == 10) || ratchet->no_firing != 0) {
                    if ((u8 *)ratchet->item_moby != 0) {
                        ratchet->item_moby->mode_flags |= 0x41;
                    }
                }
            }
        }
    }
    mp_vehicle_view_mode_update();
}
/* localdecomp:end func_L39_0061C520 */
