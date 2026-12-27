#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"

/*
 * NTSC-U version of `hero_weapon_tap_check_mp` in
 * src/levels/shared/hero/hero_strafe_buttons_update_mp.c. Constants changed from PAL to NTSC-U: 17
 * -> 20.
 */
extern s32 timer_tick_short_us(s16 *timer);
extern u8 hero_value_decode_table_us[];
#include "vu0.h"
#include "structs/globals_vehicles.h"

/* localdecomp:start func_L39_0063A8B0 */
typedef union Buf_0063D0F8 {
    u8 b[8];
    u32 w[2];
} Buf_0063D0F8;


extern struct MpRequestSlots mp_request_slots_us[];
extern s32 pad_buttons_pressed_mp(void *);
extern s32 pad_buttons_released_mp(void *);
void quick_select_cancel_mp(u8);

/* reads an obfuscated 32-bit state stored as an index byte at q */
static __inline__ s32 get_state_0063D0F8(u8 *q) {
    Buf_0063D0F8 buf;
    u8 *b;
    s32 m;
    s32 k;
    s32 n;
    s32 i;
    long t;

    t = *q;
    if (t == 0) {
        return 0;
    }
    n = *q;
    m = n + 1;
    k = ((s32)q - n) & 7;
    b = buf.b;
    for (i = 0; i < 40; i += 5) {
        *b++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    buf.w[0] ^= (u32)q;
    buf.w[1] ^= buf.w[0];
    return buf.w[1];
}

/*
 * Watches for a quick tap of triangle: on release within 20 frames of the press, requests a weapon
 * swap and marks the player's flag (`quick_select_cancel_mp`). Skipped in state 0x37 and while a
 * menu or +0x251C is active.
 */
void hero_weapon_tap_check_mp_us(struct MpHero *o) {
    timer_tick_short_us(&o->timer_24A6);
    timer_tick_short_us(&o->timer_24A8);
    if ((get_state_0063D0F8(&o->state) ^ 0x37) == 0) {
        return;
    }
    if (o->unk_251C != 0 || o->tilt_disabled != 0 || mp_request_slots_us[o->player_index].unk_00 != 0) {
        return;
    }
    if (pad_buttons_pressed_mp(o->pad) & 0x10) {
        o->timer_24A6 = 0x14;
    }
    if (o->timer_24A6 != 0) {
        if (pad_buttons_released_mp(o->pad) & 0x10) {
            o->unk_24AA = 1;
            quick_select_cancel_mp(o->local_player);
            if (o->timer_24A8 == 0) {
                o->timer_24A8 = 0x14;
            }
        }
    }
}
/* localdecomp:end func_L39_0063A8B0 */
