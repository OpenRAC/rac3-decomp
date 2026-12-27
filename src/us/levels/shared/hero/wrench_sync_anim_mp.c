#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_hero_records.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"


/* localdecomp:start func_L39_0055A300 */
extern u8 hero_value_decode_table_us[];
extern u8 *guber_find(s32);
extern void moby_anim_keys_us(struct WrenchSyncAnimRecord *);
extern void moby_anim_blend_us(struct WrenchSyncAnimRecord *, s32, s32, s32);

/* Copies the animation state of the linked source moby into the target when it is in animation 0x30
 * or 0x31 (via moby_anim_keys), else starts animation 0xB with moby_anim_blend; gated by a
 * checksum-style test on a globals block. */
void wrench_sync_anim_mp_us(struct WrenchSyncAnimRecord *target)
{
    struct MpHero *globals;
    u8 *p;
    u8 *source;
    s32 state;
    s32 oldState;
    s32 x;
    long t;
    s32 i;

    globals = guber_find(target->uid);
    if (globals != 0) {
        u32 buf[2];
        u8 *b;
        p = &globals->state;
        x = 0;
        t = *p;
        if (t != 0) {
            s32 m;
            s32 k;
            s32 n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x = buf[1];
        }
        if ((x ^ 0x37) == 0) {
            source = globals->body_moby;
            oldState = source[0x43];
            state = 0xB;
            if (oldState == 0x30) state = 0x13;
            if (oldState == 0x31) state = 0x12;
            if ((u32)(state - 0x12) < 2) {
                u8 flag;
                target->wrench_anim_42 = state;
                target->wrench_anim_43 = state;
                target->anim_time = globals->body_moby->anim_time;
                target->flag = (((u8 *)globals->body_moby))[0x40];
                flag = (((u8 *)globals->body_moby))[0x41];
                target->flag2 = flag;
                if ((((u8 *)globals->body_moby))[0x42] != (((u8 *)globals->body_moby))[0x43])
                    target->flag = flag;
                moby_anim_keys_us(target);
            } else {
                moby_anim_blend_us(target, state, 0, 7);
            }
        } else {
            s32 old = target->wrench_anim_43;
            if (old == 0xB || old == 0x13 || old == 0x12)
                moby_anim_blend_us(target, 1, 0, 0x11);
        }
    }
}
/* localdecomp:end func_L39_0055A300 */
