#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001dfe80.h"
#include "names/levels/single/d_l01_0021f6c0.h"
#include "names/variants/levels/shared/hero/hero_item_request.h"

LINKER_REMNANT("asm/levels", func_L01_0044CCC0);

/* localdecomp:start func_L01_0044CCC8 */
extern u8 item_owned_flags[] __attribute__((section(".sdata")));
extern s32 galaxy_map_level_list[];

/* Sets flag id (probably marking an item as obtained) and, the first time, appends ids below 30
   other than 24 to the list in `galaxy_map_level_list`. */
void hero_item_grant(s32 id) {
    s32 i;
    s32 used;

    if (item_owned_flags[id] == 0) {
        /* An empty counting loop with no effect on the result. */
        s32 t = 0;
        do {
            t++;
            if (t >= 60) {
                break;
            }
        } while (1);
        item_owned_flags[id] = 1;
        if (id < 30 && id != 24) {
            used = 0;
            for (i = 0; i < 60; i++) {
                if (galaxy_map_level_list[i] != 0) {
                    used++;
                }
            }
            galaxy_map_level_list[used] = id;
        }
    }
}
/* localdecomp:end func_L01_0044CCC8 */

/* localdecomp:start func_L01_0044CD60 */
typedef struct {
    u8 pad0[8];
    s32 w8;
    u8 padC[4];
    s32 w10;
    u8 pad14[0xF0 - 0x14];
} WeaponTableRow;

extern u8 item_weapon_rows[];
extern WeaponTableRow weapon_table_l01[];
extern s16 disc_read_state[];
extern s32 hand_item_request[];
extern s32 boots_item_request[];
extern s32 suit_item_request[];
extern s32 back_item_request[];
extern s32 gadget_is_ready(s32);
extern void gadget_prefetch(s32);
extern void recent_guns_push(s32);

/* Asks for an item in the slot its weapon table row gives (hand, or one of the three worn
   slots); a hand item also has its class loaded if it is not ready. Returns 1 when the request
   was made, 0 when a hand item's class cannot be taken yet. */
s32 hero_item_request(s32 item) {
    s32 asked;
    s32 slot;
    u8 *row_index;
    WeaponTableRow *table;
    WeaponTableRow *row;

    row_index = item_weapon_rows + item;
    table = weapon_table_l01;
    asked = 0;
    row = table + *row_index;
    slot = row->w8;
    if (slot == 0) {
        if (gadget_is_ready(row->w10) != 0 || disc_read_state[0] == 0) {
            hand_item_request[0] = item;
            recent_guns_push(item);
            if (gadget_is_ready((table + *row_index)->w10) == 0) {
                gadget_prefetch((table + *row_index)->w10);
            }
            asked = 1;
        }
    } else if (slot == 3) {
        back_item_request[0] = item;
        asked = 1;
    } else if (slot == 2) {
        suit_item_request[0] = item;
        asked = 1;
    } else if (slot == 1) {
        boots_item_request[0] = item;
        asked = 1;
    }
    return asked;
}
/* localdecomp:end func_L01_0044CD60 */

/* localdecomp:start func_L01_0044CE88 */
#include "structs/moby.h"

typedef struct {
    u8 pad0[0x1200];
    struct Moby *hand_moby;        /* 0x1200 */
    u8 pad1204[0x1228 - 0x1204];
    s32 item_in_hand;                 /* 0x1228 */
} HeroHeldItem;

typedef struct {
    u8 pad0;
    u8 b1;
    u8 pad2[0x10 - 2];
    s32 oclass;
    u8 pad14[0xF0 - 0x14];
} Item_0044CE88;

extern HeroHeldItem hero;
extern Item_0044CE88 weapon_table_l01_0044CE88[];

/* Returns the item a moby belongs to, probably the weapon that fired or made it: fixed pairs for
   the item the hero holds and for known classes, then the hand moby or its child, then the
   weapon table. Returns 0xFF when nothing matches. */
s32 moby_weapon_item(struct Moby *moby) {
    struct Moby *hand;
    s32 i;
    s32 oclass;

    if (moby == 0) {
        return 0xFF;
    }
    if (hero.item_in_hand == 0x87 && moby->oclass == 0x1893) {
        return 0x87;
    }
    if (hero.item_in_hand == 0x57 && moby->oclass == 0x1893) {
        return 0x57;
    }
    if (hero.item_in_hand == 0x77 && weapon_table_l01_0044CE88[item_weapon_rows[0x77]].b1 >= 4 && moby->oclass == 0x1855) {
        return 0x77;
    }
    if (hero.item_in_hand == 0x11 && (moby->oclass == 0xC59 || moby->oclass == 0x5C9)) {
        return 0x11;
    }
    if (hero.item_in_hand == 0x7F && moby->oclass == 0x47) {
        return 0x7F;
    }
    if (hero.item_in_hand == 0x47 && moby->oclass == 0x1195) {
        return 0x47;
    }
    switch (moby->oclass) {
    case 0x1195:
        return 0x16;
    case 0x1869:
    case 0x186D:
        return 0x67;
    case 0x1870:
    case 0x189B:
    case 0x1C59:
        return 0x8F;
    case 0x1871:
    case 0x1873:
        return 0x97;
    case 0x186A:
    case 0x186B:
        return 0x5F;
    case 0x1866:
    case 0x1867:
        return 0x4F;
    case 0xA65:
    case 0xA66:
    case 0xA82:
    case 0xC5A:
    case 0x1366:
        return 0x15;
    case 0xE64:
    case 0xECE:
        return 0x13;
    case 0x1864:
    case 0x1887:
    case 0x1894:
        return 0x3F;
    case 0x9A9:
    case 0xA9B:
        return 0x10;
    case 0x185B:
    case 0x1872:
    case 0x1892:
        return 0x87;
    case 0x1852:
    case 0x1853:
    case 0x1854:
    case 0x1855:
    case 0x188F:
    case 0x1893:
    case 0x1ADA:
    case 0x1AEC:
        return 0x57;
    case 0x1858:
    case 0x185A:
    case 0x1865:
    case 0x1885:
    case 0x1888:
    case 0x1898:
        return 0x77;
    case 0x5C9:
    case 0xB2E:
    case 0xC59:
        return 0x11;
    case 0x1843:
    case 0x1890:
    case 0x1CB8:
        return 0x7F;
    }
    hand = hero.hand_moby;
    if (moby == hand) {
        return hero.item_in_hand;
    }
    if (moby->parent != 0 && moby->parent == hand) {
        return hero.item_in_hand;
    }
    oclass = moby->oclass;
    for (i = 0; i < 156; i++) {
        Item_0044CE88 *row = &weapon_table_l01_0044CE88[item_weapon_rows[i]];
        if (oclass == row->oclass) {
            return i;
        }
        if (moby->parent != 0 && moby->parent->oclass == row->oclass) {
            return i;
        }
    }
    return 0xFF;
}
/* localdecomp:end func_L01_0044CE88 */

/* localdecomp:start func_L01_0044D360 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_44D360;
typedef struct { u8 p0[0x18]; f32 f18; } BoltFloorPath;
typedef struct {
    u8 pad0[0x32];
    u8 x32;
    u8 x33;
    u8 pad34[0x3C - 0x34];
    s32 x3C;
    u8 pad40[0x5A - 0x40];
    u8 x5A;
} BoltWallet;

extern s32 rand_below(s32);
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 quadratic_solve(f32 *, f32 *, f32, f32, f32);
extern void spline_line_first_hit_xy(s32, void *, void *, void *);
extern void bolt_coin_spawn(void *, void *, void *, s32, s32, s32);
extern s32 level_current;
__asm__(".extern D_001D545C, 4");
extern s32 bolt_drop_counts_toward_rate;
extern u8 level_progress_flags_copy[] __attribute__((section(".sdata")));
extern s32 bolt_rate_frames[];
extern s32 bolt_rate_bolts[];
extern BoltWallet player_bolts;
extern BoltFloorPath *map_path_table[];
extern u8 D_L01_00000258[];

/* Splits a bolt value into pickups (1 to 30000) and throws them out of the object, scaling the value by
   how fast the level is played (PAL). As rac2's moby_spawn_bolt_pickups_pal (src/pal/game/002AE6D8-g8.c). */
void bolts_drop(u8 *moby, s32 min_value, s32 max_value, s32 flags, s32 floor_path, s32 max_coins, f32 z_offset) {
    V4_44D360 offset;
    V4_44D360 position;
    V4_44D360 velocity;
    V4_44D360 half;
    V4_44D360 end;
    V4_44D360 hit;
    V4_44D360 correction;
    f32 t0, t1;
    s32 ones, fives, twenties, fifties, hundreds, fivehundreds, thousands, threethousands, tenthousands, thirtythousands;
    s32 value, remaining, scaled, q;
    f32 angle, x, y, duration;

    qzero(&offset);
    ones = 0; fives = 0; twenties = 0; fifties = 0; hundreds = 0; fivehundreds = 0; thousands = 0;
    threethousands = 0; tenthousands = 0; thirtythousands = 0;
    if (!(flags & 32) && moby[0xB0] != 255 && (u32)(*(u16 *)(moby + 0xAA) - 500) >= 41) {
        u32 index = moby[0xB0];
        u8 *table = level_progress_flags_copy;
        bolt_drop_counts_toward_rate = table[index] >> 7;
    }
    {
        s32 allowed = ((flags >> 5) ^ 1) & 1;
        scaled = 0;
        if (bolt_drop_counts_toward_rate) scaled = allowed;
    }
    if (!flags || (!min_value && !max_value)) return;
    if (min_value <= 0) min_value = 1;
    value = rand_below(max_value - min_value + 1) + min_value;
    if (value < 500 && scaled && bolt_rate_frames[level_current]) {
        s32 rate = bolt_rate_bolts[level_current] * 3000 / bolt_rate_frames[level_current];
        if (player_bolts.x32 || player_bolts.x33) rate /= 2;
#define limit ((s32)D_L01_00000258)
        if (rate < limit / 2) {
            if (rate <= limit * 3 / 10) {
                value *= 5;
            } else {
                value = value * (limit * 19 / 30 - rate) / (limit / 15);
            }
            if (player_bolts.x33) {
                if (value > limit * 10 / 3) value = limit * 10 / 3;
            } else if (value > limit * 5 / 3) value = limit * 5 / 3;
        } else if (limit < rate) {
            if (limit * 7 / 6 < rate) {
                value /= 10;
            } else {
                value = value * (limit * 6 / 5 - rate) / (limit * 4 / 15);
            }
            if (value <= 0) value = 1;
        }
#undef limit
    }
    remaining = value;
    if (flags & 8) {
        s32 count = max_coins;
#define TAKE(n, denom) q = remaining / denom; n = q; if (n > count) n = count; \
        count -= n; remaining -= n * denom
        TAKE(thirtythousands, 30000);
        if (count > 0) { TAKE(tenthousands, 10000);
        if (count > 0) { TAKE(threethousands, 3000);
        if (count > 0) { TAKE(thousands, 1000);
        if (count > 0) { TAKE(fivehundreds, 500);
        if (count > 0) { TAKE(hundreds, 100);
        if (count > 0) { TAKE(fifties, 50);
        if (count > 0) { TAKE(twenties, 20);
        if (count > 0) { TAKE(fives, 5);
        if (count > 0) { ones = remaining; if (remaining > count) ones = count; }
        }}}}}}}}
#undef TAKE
        remaining /= player_bolts.x5A + 1;
        player_bolts.x3C += remaining;
    } else {
#define SPLIT(n, denom) if (remaining >= denom) { q = remaining / denom; n = q; remaining -= n * denom; }
        SPLIT(thirtythousands, 30000); SPLIT(tenthousands, 10000); SPLIT(threethousands, 3000);
        SPLIT(thousands, 1000); SPLIT(fivehundreds, 500); SPLIT(hundreds, 100);
        SPLIT(fifties, 50); SPLIT(twenties, 20); SPLIT(fives, 5);
#undef SPLIT
        ones = remaining;
        if (thirtythousands < 0 || tenthousands < 0 || threethousands < 0 || thousands < 0 || fivehundreds < 0 ||
            hundreds < 0 || fifties < 0 || twenties < 0 || fives < 0 || ones < 0) {
            thirtythousands = thirtythousands < 0 ? 0 : thirtythousands; tenthousands = tenthousands < 0 ? 0 : tenthousands;
            threethousands = threethousands < 0 ? 0 : threethousands; thousands = thousands < 0 ? 0 : thousands;
            fivehundreds = fivehundreds < 0 ? 0 : fivehundreds; hundreds = hundreds < 0 ? 0 : hundreds;
            fifties = fifties < 0 ? 0 : fifties; twenties = twenties < 0 ? 0 : twenties;
            fives = fives < 0 ? 0 : fives; ones = ones < 0 ? 0 : ones;
        }
    }
    while (ones || fives || twenties || fifties || hundreds || fivehundreds || thousands || threethousands || tenthousands || thirtythousands) {
        vec_scale(&position, moby, 0.0009765625f);
        angle = rand_angle();
        x = fast_cos(angle) * (rand_range(0, 3) * 0.020000001f);
        velocity.x = x;
        y = fast_sin(angle) * (rand_range(0, 3) * 0.020000001f);
        velocity.y = y;
        velocity.z = 0;
        velocity.z = rand_range(3.700000047683716f, 6) * 0.020000001f;
        half.x = velocity.x; half.y = velocity.y; half.z = 0;
        vec_set_length(&half, &half, 0.5f);
        vec_add_ab(&position, &position, &half);
        position.z += z_offset;
        if (floor_path >= 0) {
            duration = 120;
            if ((f32)quadratic_solve(&t0, &t1, -0.0021600001f, velocity.z - (-0.0021600001f), position.z - map_path_table[floor_path]->f18) >= 1 && t0 > 0 && t0 < duration) duration = t0;
            vec_scale(&end, &velocity, duration);
            vec_add_ab(&end, &end, moby + 16);
            spline_line_first_hit_xy(floor_path, moby + 16, &end, &hit);
            vec_sub_ab(&end, &hit, &position);
            end.z = 0;
            vec_set_length(&correction, &end, 0.25f);
            vec_sub_ab(&end, &end, &correction);
            vec_scale(&end, &end, 1 / duration);
            velocity.x = end.x; velocity.y = end.y;
        }
        vec_add_ab(&velocity, &velocity, &offset);
        if (thirtythousands) { bolt_coin_spawn(moby, &position, &velocity, flags, 30000, scaled); thirtythousands--; }
        else if (tenthousands) { bolt_coin_spawn(moby, &position, &velocity, flags, 10000, scaled); tenthousands--; }
        else if (threethousands) { bolt_coin_spawn(moby, &position, &velocity, flags, 3000, scaled); threethousands--; }
        else if (thousands) { bolt_coin_spawn(moby, &position, &velocity, flags, 1000, scaled); thousands--; }
        else if (fivehundreds) { bolt_coin_spawn(moby, &position, &velocity, flags, 500, scaled); fivehundreds--; }
        else if (hundreds) { bolt_coin_spawn(moby, &position, &velocity, flags, 100, scaled); hundreds--; }
        else if (fifties) { bolt_coin_spawn(moby, &position, &velocity, flags, 50, scaled); fifties--; }
        else if (twenties) { bolt_coin_spawn(moby, &position, &velocity, flags, 20, scaled); twenties--; }
        else if (fives) { bolt_coin_spawn(moby, &position, &velocity, flags, 5, scaled); fives--; }
        else { bolt_coin_spawn(moby, &position, &velocity, flags, 1, scaled); ones--; }
    }
}
/* localdecomp:end func_L01_0044D360 */

/* localdecomp:start func_L01_0044DF00 */
extern s32 display_is_50hz[];
extern f32 frame_time_scale;
extern f32 frame_time_scale_squared;
extern f32 frame_time_scale_inverse;
extern f32 frame_seconds;
extern f32 frame_seconds_squared;
extern f32 frame_seconds_cubed;
extern s32 D_001D5320;
extern f32 frame_time_step;

/* Sets the frame timing globals: per-tick factors and frame time for 60 Hz (pal 0) or 50 Hz. */
void func_L01_0044DF00(s32 pal) {
    if (pal == 0) {
        display_is_50hz[0] = 0;
        frame_time_scale = 1.0f;
        frame_time_scale_squared = 1.0f;
        frame_time_scale_inverse = 1.0f;
        frame_seconds = 0.0166666675f;
        frame_seconds_squared = 0.000277777785f;
        frame_seconds_cubed = 4.62962953e-06f;
        D_001D5320 = 5;
        frame_time_step = 0.0166666675f;
    } else {
        display_is_50hz[0] = 1;
        frame_time_scale = 1.20000005f;
        frame_time_scale_squared = 1.44000006f;
        frame_time_scale_inverse = 0.833333313f;
        frame_seconds = 0.0200000014f;
        frame_seconds_squared = 0.000400000019f;
        frame_seconds_cubed = 7.99999998e-06f;
        D_001D5320 = 6;
        frame_time_step = 0.0199999996f;
    }
}
/* localdecomp:end func_L01_0044DF00 */

LINKER_REMNANT("asm/levels", func_L01_0044E020);
