#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"

extern s32 D_L01_001DE670_003B2F18;
extern s32 D_L01_001DE678_003B2F18;
extern s32 D_L01_001DE67C_003B2F18;
extern s32 D_L01_001DE680_003B2F18;
extern s32 D_L01_001DE684_003B2F18;
extern s32 D_L01_001DE688_003B2F18;
extern s32 D_L01_001DFBC0_003B2F18_b[];

/* localdecomp:start func_L01_003B2F18 */
extern s32 D_L01_001DFBC0_003B2F18;
extern void challenge_message_draw(s32, s32, s32, s32);

/* Returns the current frame number. */
static __inline__ s32 Frame_003B4718(void) {
    return D_L01_001DFBC0_003B2F18_b[0];
}

/* Shows the challenge text for this frame: the round's intro message for its first 300 frames,
   then an optional reminder that repeats on a period, otherwise any freshly queued message.
   Always returns 1. */
s32 challenge_message_update_us(s32 a0) {
    struct ChallengeMessageRecord *p;
    s32 dt;
    s32 x; /* p->0x10, set once: its load keeps sched1's birthing boost */
    s32 r;
    s32 a; /* the call argument: p->0x10, the period at 0x1C, then p->0x14 */

    if (D_L01_001DE670_003B2F18 == 0) {
        if (D_L01_001DE688_003B2F18 != 0) {
            if (D_L01_001DE688_003B2F18 + 1 < D_L01_001DFBC0_003B2F18) {
                D_L01_001DE678_003B2F18 = 0;
                D_L01_001DE67C_003B2F18 = 0;
                D_L01_001DE680_003B2F18 = 0;
                D_L01_001DE684_003B2F18 = 0;
                D_L01_001DE688_003B2F18 = 0;
            } else {
                challenge_message_draw(D_L01_001DE678_003B2F18, D_L01_001DE67C_003B2F18, D_L01_001DE680_003B2F18, D_L01_001DE684_003B2F18);
            }
        }
        return 1;
    }
    p = ((struct Moby *)D_L01_001DE670_003B2F18)->pvar;
    dt = Frame_003B4718() - p->unk_04;
    x = p->intro_text;
    if (x != 0) {
        a = x;
        if (dt < 300) {
            goto show;
        }
    }
    r = p->reminder_text;
    if (r != 0 && p->unk_18 < dt) {
        dt -= p->unk_18;
        a = p->text_or_period;
        if (dt % a < 300) {
            a = r;
show:
            challenge_message_draw(a, 0, 0, 0);
            return 1;
        }
    }
    if (D_L01_001DE688_003B2F18 != 0) {
        if (D_L01_001DE688_003B2F18 + 1 < Frame_003B4718()) {
            D_L01_001DE678_003B2F18 = 0;
            D_L01_001DE67C_003B2F18 = 0;
            D_L01_001DE680_003B2F18 = 0;
            D_L01_001DE684_003B2F18 = 0;
            D_L01_001DE688_003B2F18 = 0;
        } else {
            challenge_message_draw(D_L01_001DE678_003B2F18, D_L01_001DE67C_003B2F18, D_L01_001DE680_003B2F18, D_L01_001DE684_003B2F18);
        }
    }
    return 1;
}
/* localdecomp:end func_L01_003B2F18 */
