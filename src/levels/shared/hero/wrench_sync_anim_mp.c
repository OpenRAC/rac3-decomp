#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/levels_records.h"
#include "structs/mp_hero.h"
#include "structs/shared_hero_records.h"
#include "structs/moby.h"


/* localdecomp:start func_L39_0055AD78 */
extern u8 hero_value_decode_table[];
extern struct MpHero *guber_find(s32);
extern void moby_anim_keys(struct WrenchSyncAnimRecord *);
extern void moby_anim_blend(struct WrenchSyncAnimRecord *, s32, s32, s32);

/* Keeps the wrench's animation in step with the hero's. In hero state 0x37 it plays sequence
   0x13, 0x12 or 0xB according to the hero's sequence, copying the hero moby's frame and time for
   the first two; in any other state it blends back to sequence 1 from those. */
void wrench_sync_anim_mp(struct WrenchSyncAnimRecord *wrench)
{
    struct MpHero *ratchet;
    u8 *state_handle;
    struct Moby *ratchet_moby;
    s32 wrench_anim;
    s32 hero_anim;
    s32 ratchet_state;
    long t;
    s32 i;

    ratchet = guber_find(wrench->uid);
    if (ratchet != 0) {
        u32 buf[2];
        u8 *b;
        state_handle = &ratchet->state;
        ratchet_state = 0;
        t = *state_handle;
        if (t != 0) {
            s32 m;
            s32 k;
            s32 n = *state_handle;
            m = n + 1;
            k = ((s32)state_handle - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)state_handle;
            buf[1] ^= buf[0];
            ratchet_state = buf[1];
        }
        if ((ratchet_state ^ 0x37) == 0) {
            ratchet_moby = (struct Moby *)ratchet->body_moby;
            hero_anim = ratchet_moby->cur_seq;
            wrench_anim = 0xB;
            if (hero_anim == 0x30) wrench_anim = 0x13;
            if (hero_anim == 0x31) wrench_anim = 0x12;
            if ((u32)(wrench_anim - 0x12) < 2) {
                u8 flag;
                wrench->wrench_anim_42 = wrench_anim;
                wrench->wrench_anim_43 = wrench_anim;
                wrench->anim_time = ratchet->body_moby->anim_time;
                wrench->flag = ratchet->body_moby->prev_key;
                flag = ratchet->body_moby->cur_key;
                wrench->flag2 = flag;
                if (ratchet->body_moby->prev_seq != ratchet->body_moby->cur_seq)
                    wrench->flag = flag;
                moby_anim_keys(wrench);
            } else {
                moby_anim_blend(wrench, wrench_anim, 0, 6);
            }
        } else {
            s32 old = wrench->wrench_anim_43;
            if (old == 0xB || old == 0x13 || old == 0x12)
                moby_anim_blend(wrench, 1, 0, 0xE);
        }
    }
}
/* localdecomp:end func_L39_0055AD78 */
