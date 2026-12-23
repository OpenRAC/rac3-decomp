#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_0066B708 */
extern u8 mp_network_state_us[];
extern u8 *mp_player_from_moby(s32);
extern s32 *vehicle_find_by_moby(s32);
extern s32 *unit_find_by_moby(s32);
extern s32 shot_event_add(s32, s32, s32, s32, s32, s32, s32, s32);

static __inline__ s32 PadWord(s32 off) {
    return *(s32 *)(mp_network_state_us + off);
}

/* Returns -1 when the global block's field 8 is negative or its field 0x170 is set; otherwise looks
 * up a key for the target (a3) through three lookups and returns `shot_event_add` with the
 * object's own key, that key, a1, a2 and a4. */
s32 shot_event_send(u8 *obj, s32 a1, s32 a2, s32 a3, s32 a4) {
    s32 key;
    u8 *p;
    s32 *q;

    if (PadWord(8) < 0 || PadWord(0x170) != 0) {
        return -1;
    }
    key = 0;
    p = mp_player_from_moby(a3);
    if (p != 0) {
        key = *(s32 *)(*(u8 **)(*(u8 **)(p + 0x2558) + 4) + 0x38);
    } else {
        q = vehicle_find_by_moby(a3);
        if (q != 0) {
            key = *q;
        } else {
            q = unit_find_by_moby(a3);
            if (q != 0) {
                key = *q;
            }
        }
    }
    return shot_event_add(*(s32 *)(*(u8 **)(*(u8 **)(obj + 0x2558) + 4) + 0x38), key, a1, 1, 0, 0, a2, a4);
}
/* localdecomp:end func_L39_0066B708 */
