#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_hero_records.h"

/*
 * NTSC-U version of `hero_remote_force_state_mp`. Constants changed from PAL to NTSC-U: 126 ->
 * 151.
 */
/* localdecomp:start func_L39_00663420 */
extern u8 hero_value_decode_table_us[];
extern void hero_reset_collision_mp(struct FlagRecord *);
extern void hero_find_aim_target_mp(struct FlagRecord *, s32);
extern void hero_place_mp_us(void *, void *, void *, s32, s32, s32, s32);

/* Handles a menu command for a menu object: reads an obfuscated check byte from the object several
 * times to decide whether the command is allowed, then calls `hero_reset_collision_mp` and
 * `hero_find_aim_target_mp` (for command 0x2B) and `hero_place_mp_us`. */
void hero_remote_force_state_mp_us(struct FlagRecord *o, s32 cmd) {
    u32 buf[2];
    s32 x1, x2, x3, x4, x5, x6, x7;
    u8 c = o->recorded_state;

    {
        u8 *p = o->unk_19E4;
        u8 *b;
        s32 m;
        s32 k;
        s32 n;
        s32 i;

        if (*p == 0) {
            x1 = 0;
        } else {
            n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x1 = buf[1];
        }
    }
    if (c != x1) {
        return;
    }
    {
        u8 *p = o->state_type;
        u8 *b;
        s32 m;
        s32 k;
        s32 n;
        s32 i;

        if (*p == 0) {
            x2 = 0;
        } else {
            n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x2 = buf[1];
        }
    }
    if ((x2 ^ 0x14) == 0 && cmd == 0x76) {
        return;
    }
    {
        u8 *p = o->unk_19E4;
        u8 *b;
        s32 m;
        s32 k;
        s32 n;
        s32 i;

        if (*p == 0) {
            x3 = 0;
        } else {
            n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x3 = buf[1];
        }
    }
    if ((x3 ^ 0x90) == 0 && o->state_timer >= 0x97) {
        goto act;
    }
    {
        u8 *p = o->unk_19E4;
        u8 *b;
        s32 m;
        s32 k;
        s32 n;
        s32 i;

        if (*p == 0) {
            x4 = 0;
        } else {
            n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x4 = buf[1];
        }
    }
    if ((x4 ^ 0x7E) == 0 && o->state_timer >= 0xB) {
        goto act;
    }
    {
        u8 *p = o->unk_19E4;
        u8 *b;
        s32 m;
        s32 k;
        s32 n;
        s32 i;

        if (*p == 0) {
            x5 = 0;
        } else {
            n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x5 = buf[1];
        }
    }
    if ((x5 ^ 0x7A) == 0 && o->state_timer >= 0xB) {
        goto act;
    }
    {
        u8 *p = o->unk_19E4;
        u8 *b;
        s32 m;
        s32 k;
        s32 n;
        s32 i;

        if (*p == 0) {
            x6 = 0;
        } else {
            n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x6 = buf[1];
        }
    }
    if ((x6 ^ 0x76) != 0) {
        return;
    }
act:
    {
        u8 *p = o->unk_19E4;
        u8 *b;
        s32 m;
        s32 k;
        s32 n;
        s32 i;

        if (*p == 0) {
            x7 = 0;
        } else {
            n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x7 = buf[1];
        }
    }
    if ((x7 ^ 0x7E) == 0) {
        hero_reset_collision_mp(o);
    }
    if (cmd == 0x2B) {
        hero_find_aim_target_mp(o, 1);
    }
    hero_place_mp_us(o, &o->received_position, o->unk_4D60, cmd, 0, 0, 0);
}
/* localdecomp:end func_L39_00663420 */
