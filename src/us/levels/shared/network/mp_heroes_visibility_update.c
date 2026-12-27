#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/moby.h"
#include "structs/shared_network_records.h"
#include "structs/globals_hero.h"
#include "structs/globals_movie.h"
#include "structs/network_types.h"

/*
 * NTSC-U version of `mp_heroes_visibility_update`: the same code, NTSC-U addresses
 * (`mp_player_settings_us` for the core table).
 */
/* localdecomp:start func_L39_00619DA8 */
__asm__(".extern D_L39_002412A0, 16");
extern s32 *mp_local_player_count_us;
extern s32 split_screen_view_index_us;
extern s32 D_L39_002412A8;
extern u8 hero_value_decode_table_us[];
extern struct MpPlayerSettings mp_player_settings_us;
extern struct MpLocalHeroes mp_local_heroes_us[];
extern s32 hero_camera_option_active_mp_us(void *);
extern void hero_hand_item_restore_mp(void *, s32);
extern void mp_vehicle_view_mode_update(void);


static __inline__ s16 dec16_00619DA8(u8 *q) {
    u32 buf[2];
    u32 y;
    u8 *b;
    s32 m, k, j;
    if (*q == 0) {
        return 0;
    }
    m = *q + 1;
    k = ((s32)q - *q) & 7;
    b = (u8 *)buf;
    for (j = 0; j < 24; j += 3) {
        *b++ = hero_value_decode_table_us[m + ((k + j) & 7) * 255];
    }
    buf[0] ^= (u32)q;
    y = buf[1] ^ buf[0];
    buf[1] = (y >> 16) / (((y ^ (y >> 16)) << 16) + 1);
    return *(u16 *)&buf[1];
}

static __inline__ u32 dec32_00619DA8(u8 *q) {
    u32 buf[2];
    u8 *b;
    s32 m, k, j;
    if (*q == 0) {
        return 0;
    }
    m = *q + 1;
    k = ((s32)q - *q) & 7;
    b = (u8 *)buf;
    for (j = 0; j < 40; j += 5) {
        *b++ = hero_value_decode_table_us[m + ((k + j) & 7) * 255];
    }
    buf[0] ^= (u32)q;
    buf[1] ^= buf[0];
    return buf[1];
}

static __inline__ s32 eq32_00619DA8(u8 *q, u32 v) {
    return dec32_00619DA8(q) == v;
}

/* Updates, for every multiplayer hero, whether his body and held-item mobys are drawn (mode bit 0
   of +0x34, probably "hidden"). The local hero's are hidden when one of what are probably the
   first-person cases applies; otherwise the bits are cleared (except in state 0x31 or with the
   special item), and a few item mobys stay hidden. */
void mp_heroes_visibility_update_us(void) {
    s32 i;
    for (i = 0; i < *mp_local_player_count_us; i++) {
        struct MpHero *p = (struct MpHero *)&mp_local_heroes_us[i];
        if (p != 0) {
            s32 jj;
            struct MpHero *e;
            s32 s22, s17, t11;
            s32 s21, c, s18;

            s22 = 0;
            if (dec16_00619DA8(p->unk_314) != 0
                || (p->can_look != 0 && (eq32_00619DA8(&p->state, 1) || eq32_00619DA8(&p->state, 0x1D)))) {
                s22 = 1;
            }

            s21 = 0;
            if (mp_player_settings_us.time[p->player_index] == 1) {
                c = eq32_00619DA8(&p->state, 1) || eq32_00619DA8(&p->state, 0x1D) || p->unk_24FE != 0 || p->unk_2500 != 0;
                if (c == 1) {
                    s21 = 1;
                }
            }

            t11 = hero_camera_option_active_mp_us(p) == 2;
            s18 = 0;
            if (eq32_00619DA8(p->state_type, 0x14) || eq32_00619DA8(&p->state, 0x7A)) {
                if (p->can_look != 0) {
                    s18 = 1;
                }
            }

            s17 = 0;
            if ((t11 || s22 || s21 || s18) && i == split_screen_view_index_us) {
                s17 = 1;
                ((MpHeroUnk424 *)p->unk_424)->unk_34 |= 1;
                e = p;
                for (jj = 0; jj < 6; jj++) {
                    if (jj != 0) {
                        if (e->item_moby != 0) {
                            e->item_moby->mode_flags |= 1;
                        }
                        if (e->unk_454 != 0) {
                            ((MpHeroUnk454 *)e->unk_454)->unk_34 |= 1;
                        }
                    }
                    e = (struct MpHero *)&e->unk_50;
                }
                if (p->item_in_hand == 10 && (u8 *)p->item_moby != 0 && D_L39_002412A8 == 0
                    && *(&p->item_moby->state) != 0) {
                    p->item_moby->mode_flags &= 0xFFBE;
                }
                hero_hand_item_restore_mp(p, 1);
            }
            if (s17 == 0) {
                if (!eq32_00619DA8(&p->state, 0x31) && s18 == 0) {
                    ((MpHeroUnk424 *)p->unk_424)->unk_34 &= 0xFFFE;
                    for (jj = 0; jj < 6; jj++) {
                        struct MpHeroesVisibilitySlotRec *sl = (u8 *)p + jj * 0x50;
                        if (sl->unk_450 != 0) {
                            ((MpHeroesVisibilitySlotRecUnk450 *)sl->unk_450)->unk_34 &= 0xFFFE;
                        }
                        if (sl->unk_454 != 0) {
                            ((MpHeroesVisibilitySlotRecUnk454 *)sl->unk_454)->unk_34 &= 0xFFFE;
                        }
                    }
                    hero_hand_item_restore_mp(p, 0);
                }
                if (p->unk_251C != 0 && p->item_in_hand == 10) {
                    if ((u8 *)p->item_moby != 0) {
                        p->item_moby->mode_flags |= 1;
                    }
                    if ((u8 *)p->unk_454 != 0) {
                        ((MpHeroUnk454 *)p->unk_454)->unk_34 |= 1;
                    }
                }
                if ((p->fall_fade_pending != 0 && p->item_in_hand == 10) || p->no_firing != 0) {
                    if ((u8 *)p->item_moby != 0) {
                        p->item_moby->mode_flags |= 0x41;
                    }
                }
            }
        }
    }
    mp_vehicle_view_mode_update();
}
/* localdecomp:end func_L39_00619DA8 */
