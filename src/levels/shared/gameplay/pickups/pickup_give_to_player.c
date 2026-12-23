#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/level_40.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_00423E90 */
typedef int Q_00423E90 __attribute__((mode(TI)));

typedef union PickupScrambleBuf {
    u8 b[8];
    u32 w[2];
    u16 h[4];
    f32 f[4];
    Q_00423E90 q;
} PickupScrambleBuf;

typedef struct PickupWeaponRow {
    s16 h0;
    u8 pad2[0x1E - 0x2];
    s16 h1E;
    u8 pad20;
    s8 b21;
    u8 pad22[0x80 - 0x22];
} PickupWeaponRow;

typedef struct PickupContentVars {
    u8 pad0[0x78];
    s32 w78;
    s32 w7C;
    s32 w80;
} PickupContentVars;

typedef struct G_00423E90 {
    u8 pad0[8];
    u32 w8;
} G_00423E90;

extern G_00423E90 mp_network_state;
extern u8 scramble_table[];
extern u8 scramble_spare_key[];
extern u8 hero_weapon_bits_decode_table[];
extern u8 hero_weapon_bits_spare_handle[];
__asm__(".extern D_L40_00247EC8, 16");
extern u32 scramble_key_multiplier;
extern PickupWeaponRow weapon_info_table[];

extern s32 class_sound_play_mp(s32, s32, void *, s32);
extern s32 sound_set_offset_mp(s32, void *);
extern s32 moby_has_attachment(u8 *a0);
extern s32 moby_is_class_1f1e(u8 *a0);
extern s32 moby_is_class_1af2(u8 *);
extern s32 moby_is_class_1b0b(u8 *a0);
extern void mp_weapon_give(void *, s32, s32);
extern s32 hero_weapon_upgraded_mp(u8 *, s32);
extern void message_show(s32, s32, s32);
extern void orb_trail_init(s32, u8 *);
extern s32 mp_profile_flag_test(void *, s32);
extern void help_show_mp(void *, s32);

/* Gives a pickup's content to a player. For a weapon pickup it adds the weapon's ammo
   (`mp_weapon_give`) and writes the new count in the scrambled field; for the health pickup it
   raises health to the maximum and shows a hint. It plays the pickup sound for the local
   console. The static decoders read values the game keeps scrambled in the player struct
   (+0x19E4, +0x19E6, +0x2476, +0x2554). @param pickup the pickup moby @param player the player
   @return 1 when given, 0 when the player is missing or dead */
s32 pickup_give_to_player(u8 *pickup, u8 *player) {
    PickupContentVars *pvar = *(PickupContentVars **)(pickup + 0x68);
    f32 health;
    f32 max_health;
    u32 x;
    s16 is_alive;

    if (player != 0) {
    f32 zero = 0.0f;
    {
        u8 *q = player + 0x2476;
        PickupScrambleBuf buf;
        s32 n, k, m, i;
        u8 *d;
        if (*q == 0) {
            health = zero;
        } else {
            n = *q;
            k = ((u32)q - n) & 7;
            m = n + 1;
            d = buf.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = scramble_table[m + ((k + i) & 7) * 255];
            }
            buf.w[0] ^= (u32)q;
            buf.w[1] ^= buf.w[0];
            health = buf.f[1];
        }
    }
    is_alive = zero < health;
    if ((u8)is_alive) {
    {
        u8 *q = player + 0x19E6;
        PickupScrambleBuf buf;
        s32 n, k, m, i;
        u8 *d;
        if (*q == 0) {
            x = 0;
        } else {
            n = *q;
            k = ((u32)q - n) & 7;
            m = n + 1;
            d = buf.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = scramble_table[m + ((k + i) & 7) * 255];
            }
            buf.w[0] ^= (u32)q;
            buf.w[1] ^= buf.w[0];
            x = buf.w[1];
        }
    }
    if ((x ^ 20) != 0) {
    if ((*(u32 *)player >> 28) == mp_network_state.w8) {
        s32 sound_handle = class_sound_play_mp(1, 0, pickup, 0x1ABA);
        {
            PickupScrambleBuf sound_offset;
            sound_offset.q = 0;
            sound_offset.f[2] = 0.5f;
            sound_set_offset_mp(sound_handle, &sound_offset);
        }
    }
    if (moby_has_attachment(pickup)) {
        PickupWeaponRow *weapon_row;
        s32 i;
        mp_weapon_give(player + 0x1A40, pvar->w7C, 0);
        i = pvar->w7C;
        if (hero_weapon_upgraded_mp(player, i)) {
            weapon_row = weapon_info_table + weapon_info_table[i].b21;
        } else {
            weapon_row = &weapon_info_table[i];
        }
        {
            u8 *q;
            s16 ammo;
            u8 *hk;
            PickupScrambleBuf buf;
            u32 key;
            s32 k, m, j, swap;
            u8 *dp;

            q = (u8 *)(pvar->w7C + (u32)player); q += 0x1A52;
            ammo = weapon_row->h1E;
            hk = q;
            if (*q == 0) {
                *q = ++hero_weapon_bits_decode_table[0];
            } else {
                swap = *q;
                *q = hero_weapon_bits_spare_handle[0];
                hero_weapon_bits_spare_handle[0] = swap;
            }
            key = ((u32 *)hero_weapon_bits_decode_table)[((u32)hk * scramble_key_multiplier) % 418];
            k = ((u32)q - *q) & 7;
            buf.h[2] = ammo;
            buf.w[0] = (u32)q ^ key;
            buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
            m = *q + 1;
            dp = buf.b;
            for (j = 0; j < 24; j += 3) {
                hero_weapon_bits_decode_table[((k + j) & 7) * 209 + m] = *dp++;
            }
        }
        if (player[0x1A14] != 0) {
            PickupWeaponRow *weapon_row2;
            i = pvar->w7C;
            if (hero_weapon_upgraded_mp(player, i)) {
                weapon_row2 = weapon_info_table + weapon_info_table[i].b21;
            } else {
                weapon_row2 = &weapon_info_table[i];
            }
            message_show(weapon_row2->h0, -1, player[0x24C9]);
        }
    } else if (moby_is_class_1f1e(pickup)) {
        PickupWeaponRow *weapon_row;
        s32 i;
        mp_weapon_give(player + 0x1A40, pvar->w80, 0);
        i = pvar->w80;
        if (hero_weapon_upgraded_mp(player, i)) {
            weapon_row = weapon_info_table + weapon_info_table[i].b21;
        } else {
            weapon_row = &weapon_info_table[i];
        }
        {
            u8 *q;
            s16 ammo;
            u8 *hk;
            PickupScrambleBuf buf;
            u32 key;
            s32 k, m, j, swap;
            u8 *dp;

            q = (u8 *)(pvar->w80 + (u32)player); q += 0x1A52;
            ammo = weapon_row->h1E;
            hk = q;
            if (*q == 0) {
                *q = ++hero_weapon_bits_decode_table[0];
            } else {
                swap = *q;
                *q = hero_weapon_bits_spare_handle[0];
                hero_weapon_bits_spare_handle[0] = swap;
            }
            key = ((u32 *)hero_weapon_bits_decode_table)[((u32)hk * scramble_key_multiplier) % 418];
            k = ((u32)q - *q) & 7;
            buf.h[2] = ammo;
            buf.w[0] = (u32)q ^ key;
            buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
            m = *q + 1;
            dp = buf.b;
            for (j = 0; j < 24; j += 3) {
                hero_weapon_bits_decode_table[((k + j) & 7) * 209 + m] = *dp++;
            }
        }
        if (player[0x1A14] != 0) {
            PickupWeaponRow *weapon_row2;
            i = pvar->w80;
            if (hero_weapon_upgraded_mp(player, i)) {
                weapon_row2 = weapon_info_table + weapon_info_table[i].b21;
            } else {
                weapon_row2 = &weapon_info_table[i];
            }
            message_show(weapon_row2->h0, -1, player[0x24C9]);
        }
    } else if (moby_is_class_1af2(pickup)) {
        if (pvar->w78 != 0) {
            orb_trail_init(pvar->w78, player);
            pvar->w78 = 0;
        }
        {
            u8 *q = player + 0x2554;
            PickupScrambleBuf buf;
            s32 n, k, m, i;
            u8 *d;
            if (*q == 0) {
                max_health = 0.0f;
            } else {
                n = *q;
                k = ((u32)q - n) & 7;
                m = n + 1;
                d = buf.b;
                for (i = 0; i < 40; i += 5) {
                    *d++ = scramble_table[m + ((k + i) & 7) * 255];
                }
                buf.w[0] ^= (u32)q;
                buf.w[1] ^= buf.w[0];
                max_health = buf.f[1];
            }
        }
        {
            u8 *q = player + 0x2476;
            u8 *hk = q;
            PickupScrambleBuf buf;
            u32 key;
            s32 k, m, i, swap;
            u8 *d;
            if (*q == 0) {
                *q = ++scramble_table[0];
            } else {
                swap = *q;
                *q = scramble_spare_key[0];
                scramble_spare_key[0] = swap;
            }
            key = ((u32 *)scramble_table)[((u32)hk * scramble_key_multiplier) % 510];
            k = ((u32)q - *q) & 7;
            buf.w[0] = (u32)q ^ key;
            buf.f[1] = max_health;
            buf.w[1] ^= key;
            m = *q + 1;
            d = buf.b;
            for (i = 0; i < 40; i += 5) {
                scramble_table[m + ((k + i) & 7) * 255] = *d++;
            }
        }
        if (player[0x1A14] != 0) {
            *(s32 *)(player + 0x2514) = 300;
            if (mp_profile_flag_test(player, 15) == 0) {
                help_show_mp(player, 15);
            } else {
                message_show(0x1250, -1, player[0x24C9]);
            }
        }
    } else {
        moby_is_class_1b0b(pickup);
    }
    return 1;
    }
    }
    }
    return 0;
}
/* localdecomp:end func_L40_00423E90 */


/* localdecomp:start func_L40_00424540 */
#include "vu0.h"

extern s32 frame_counter;
extern s32 pickup_break_sound_frame;
extern s32 D_L40_0024984C;
extern s32 D_L40_00248380;
extern s32 pickup_debris_last_frame;
__asm__(".extern D_L40_00247710, 4");
extern s32 pickup_debris_recent_count;
__asm__(".extern D_L40_00247714, 4");

struct L40_00424540_obj {
    u8 pad[0xAA];
    s16 type;
};

/* Effects of a pickup being broken or taken: a sound, expanding rings and, depending on how many
   were used recently (counters `pickup_debris_recent_count` and D_L40_00248380), debris pieces; then sets
   state 3 and clears the word at +0x98. @param moby the pickup moby @param unused not used
   @param source the hitting moby, or 0 */
void pickup_collect_effects(u8 *moby, s32 unused, u8 *source) {
    extern s32 moby_play_sound_mp(s32, s32, void *);
    extern u8 *particle_spawn_dust(void *, s32, s32, f32, f32, f32, f32, f32);
    extern f32 int_approach(s32 *, s32, s32);
    extern void func_L01_00451FE0(void *, s32, u8 *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
    extern void moby_set_state(void *, s32, s32);
    vu0_v4 pos;
    vu0_v4 dir;
    vu0_v4 zero;
    s32 i;
    s32 debris_count;
    s32 debris_mask;
    s32 frames_since_last;
    s32 sound_handle;

    if (abs_asm(frame_counter - pickup_break_sound_frame) >= 2) {
        sound_handle = moby_play_sound_mp(0, 0, moby);
        *(vu0_q *)&dir = 0;
        dir.z = 0.5f;
        sound_set_offset_mp(sound_handle, &dir);
        pickup_break_sound_frame = frame_counter;
    }
    if (abs_asm(frame_counter - D_L40_0024984C) >= 2) {
        D_L40_0024984C = frame_counter;
    }
    *(vu0_q *)&pos = *(vu0_q *)(moby + 0x10);
    pos.z = pos.z + 0.3f;
    particle_spawn_dust(&pos, 1, 0x40808080, 0.3f, 1.01f, 1.075f, 0.05f, 50000.0f);
    for (i = 0; i < 5; i++) {
        particle_spawn_dust(&pos, 1, 0x40808080, 0.3f, 1.01f, 1.07f, 0.05f, 50000.0f);
    }
    if (source != 0) {
        *(vu0_q *)&dir = *(vu0_q *)(source + 0x10);
    } else {
        qzero(&dir);
        dir.z = 1.0f;
    }
    frames_since_last = abs_asm(frame_counter - pickup_debris_last_frame);
    if (frames_since_last >= 0xC9) {
        pickup_debris_last_frame = frame_counter;
        pickup_debris_recent_count = 0;
    } else if (frame_counter != pickup_debris_last_frame) {
        int_approach(&pickup_debris_recent_count, 0, frames_since_last >> 2);
        pickup_debris_last_frame = frame_counter;
    }
    if (D_L40_00248380 >= 0xFB && pickup_debris_recent_count < 5) {
        debris_count = 4;
    } else if (D_L40_00248380 >= 0xC9 && pickup_debris_recent_count < 10) {
        debris_count = 3;
    } else if (D_L40_00248380 >= 0x97 && pickup_debris_recent_count < 15) {
        debris_count = 2;
    } else {
        debris_count = 0;
        if (D_L40_00248380 >= 0x65) {
            debris_count = pickup_debris_recent_count < 20;
        }
    }
    if (debris_count != 0) {
        debris_mask = 0;
        pickup_debris_recent_count = pickup_debris_recent_count + debris_count;
        switch (((struct L40_00424540_obj *)moby)->type) {
        case 0x1FF:
        case 0x1ABA:
        case 0x1ABB:
        case 0x1ABC:
        case 0x1ABD:
        case 0x1ABE:
        case 0x1ABF:
        case 0x1AC0:
        case 0x1AC1:
        case 0x1AF2:
        case 0x1B09:
        case 0x1B0A:
        case 0x1B0B:
        case 0x1B4B:
            switch (debris_count) {
            case 1:
                debris_mask = 1;
                break;
            case 2:
                debris_mask = 5;
                break;
            case 3:
            default:
                debris_mask = 0x25;
                break;
            }
            break;
        case 0x1F5:
        case 0x200:
            debris_mask = (1 << (debris_count - 1)) - 1;
            if (!(debris_mask < 0x10)) {
                debris_mask = 0xF;
            }
            break;
        }
        if (debris_mask != 0) {
            qzero(&zero);
            func_L01_00451FE0(moby, debris_mask, (u8 *)&zero, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        }
    }
    *(u16 *)(moby + 0x34) = *(u16 *)(moby + 0x34) | 1;
    moby_set_state(moby, 3, -1);
    *(s32 *)(moby + 0x98) = 0;
    moby[0xBC] = 0xC;
}
/* localdecomp:end func_L40_00424540 */
