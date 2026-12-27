#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_hero_records.h"
#include "structs/globals_movie.h"
#include "structs/hero_types.h"

/* NTSC-U version of `hero_camera_option_active_mp`: data addresses only. */
/* localdecomp:start func_L39_00637548 */

extern u8 hero_value_decode_table_us[];
extern struct MpPlayerSettings mp_player_settings_us;
extern s32 D_L39_002412A8;


typedef struct {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ u8 *unk_50;
} HeroCameraOptionRecordUnk2530;


__asm__(".extern D_L39_002412A8, 16");

/* reads an obfuscated 32-bit state stored as an index byte at q */
static __inline__ s32 get_state_00637548(struct GetStateRecord *q) {
    TargetScoreDecodeBuf buf;
    u8 *b;
    s32 m;
    s32 k;
    s32 n;
    s32 i;
    long t;

    t = q->unk_00;
    if (t == 0) {
        return 0;
    }
    n = q->unk_00;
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
 * Returns the player's setting byte at `mp_player_settings`+0xA4 (probably the camera or strafe
 * control option), or 0 when it cannot apply now: +0x35C set, game mode 2 or 6, a camera target of
 * type 5, or hero states 0x71, 0x31, 0x1C and 0x8E.
 */
s32 hero_camera_option_active_mp_us(struct GetStateRecord *obj) {
    struct HeroCameraOptionRecord *o = obj;
    HeroTargetScoreMpCamTarget *e;

    if (mp_player_settings_us.time[o->player_index] == 0) {
        return 0;
    }
    if (o->timer != 0) {
        return 0;
    }
    if (D_L39_002412A8 == 2 || D_L39_002412A8 == 6) {
        return 0;
    }
    if (o->is_local != 0) {
        e = ((HeroCameraOptionRecordUnk2530 *)o->own_camera)->unk_50;
        if (e != 0 && e->unk_86 == 5) {
            return 0;
        }
    }
    if ((get_state_00637548(o->unk_19E4) ^ 0x71) == 0) {
        return 0;
    }
    if ((get_state_00637548(o->unk_19E4) ^ 0x31) == 0) {
        return 0;
    }
    if ((get_state_00637548(o->unk_19E4) ^ 0x1C) == 0) {
        return 0;
    }
    if ((get_state_00637548(o->unk_19E4) ^ 0x8E) != 0) {
        return mp_player_settings_us.time[o->player_index];
    } else {
        return 0;
    }
}
/* localdecomp:end func_L39_00637548 */
