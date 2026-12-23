#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0061C520 (src/levels/shared/L39_0061C520.c): the same code, NTSC-U addresses (`mp_player_settings_us` for the core table) */
/* localdecomp:start func_L39_00619DA8 */
__asm__(".extern D_L39_002412A0, 16");
extern s32 *mp_local_player_count_us;
extern s32 split_screen_view_index_us;
extern s32 D_L39_002412A8;
extern u8 hero_value_decode_table_us[];
typedef struct { u8 pad[0xA4]; u8 flags[0x100]; } MpPlayerViewSettings;
extern MpPlayerViewSettings mp_player_settings_us;
typedef struct { u8 pad[0x4500]; } MpLocalHeroRecord;
extern MpLocalHeroRecord mp_local_heroes_us[];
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

void mp_heroes_visibility_update(void) {
    s32 i;
    for (i = 0; i < *mp_local_player_count_us; i++) {
        u8 *p = (u8 *)&mp_local_heroes_us[i];
        if (p != 0) {
            s32 jj;
            u8 *e;
            s32 s22, s17, t11;
            s32 s21, c, s18;

            s22 = 0;
            if (dec16_00619DA8(p + 0x314) != 0
                || (p[0x1A0A] != 0 && (eq32_00619DA8(p + 0x19E4, 1) || eq32_00619DA8(p + 0x19E4, 0x1D)))) {
                s22 = 1;
            }

            s21 = 0;
            if (mp_player_settings_us.flags[*(s32 *)(p + 0x2544)] == 1) {
                c = eq32_00619DA8(p + 0x19E4, 1) || eq32_00619DA8(p + 0x19E4, 0x1D) || p[0x24FE] != 0 || p[0x2500] != 0;
                if (c == 1) {
                    s21 = 1;
                }
            }

            t11 = hero_camera_option_active_mp_us(p) == 2;
            s18 = 0;
            if (eq32_00619DA8(p + 0x19E6, 0x14) || eq32_00619DA8(p + 0x19E4, 0x7A)) {
                if (p[0x1A0A] != 0) {
                    s18 = 1;
                }
            }

            s17 = 0;
            if ((t11 || s22 || s21 || s18) && i == split_screen_view_index_us) {
                s17 = 1;
                *(u16 *)(*(u8 **)(p + 0x424) + 0x34) |= 1;
                e = p;
                for (jj = 0; jj < 6; jj++) {
                    if (jj != 0) {
                        if (*(u8 **)(e + 0x450) != 0) {
                            *(u16 *)(*(u8 **)(e + 0x450) + 0x34) |= 1;
                        }
                        if (*(u8 **)(e + 0x454) != 0) {
                            *(u16 *)(*(u8 **)(e + 0x454) + 0x34) |= 1;
                        }
                    }
                    e += 0x50;
                }
                if (*(s32 *)(p + 0x478) == 10 && *(u8 **)(p + 0x450) != 0 && D_L39_002412A8 == 0
                    && *(*(u8 **)(p + 0x450) + 0x20) != 0) {
                    *(u16 *)(*(u8 **)(p + 0x450) + 0x34) &= 0xFFBE;
                }
                hero_hand_item_restore_mp(p, 1);
            }
            if (s17 == 0) {
                if (!eq32_00619DA8(p + 0x19E4, 0x31) && s18 == 0) {
                    *(u16 *)(*(u8 **)(p + 0x424) + 0x34) &= 0xFFFE;
                    for (jj = 0; jj < 6; jj++) {
                        u8 *sl = p + jj * 0x50;
                        if (*(u8 **)(sl + 0x450) != 0) {
                            *(u16 *)(*(u8 **)(sl + 0x450) + 0x34) &= 0xFFFE;
                        }
                        if (*(u8 **)(sl + 0x454) != 0) {
                            *(u16 *)(*(u8 **)(sl + 0x454) + 0x34) &= 0xFFFE;
                        }
                    }
                    hero_hand_item_restore_mp(p, 0);
                }
                if (*(s32 *)(p + 0x251C) != 0 && *(s32 *)(p + 0x478) == 10) {
                    if (*(u8 **)(p + 0x450) != 0) {
                        *(u16 *)(*(u8 **)(p + 0x450) + 0x34) |= 1;
                    }
                    if (*(u8 **)(p + 0x454) != 0) {
                        *(u16 *)(*(u8 **)(p + 0x454) + 0x34) |= 1;
                    }
                }
                if ((p[0x1A10] != 0 && *(s32 *)(p + 0x478) == 10) || p[0x1A0B] != 0) {
                    if (*(u8 **)(p + 0x450) != 0) {
                        *(u16 *)(*(u8 **)(p + 0x450) + 0x34) |= 0x41;
                    }
                }
            }
        }
    }
    mp_vehicle_view_mode_update();
}
/* localdecomp:end func_L39_00619DA8 */
