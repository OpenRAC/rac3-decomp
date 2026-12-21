#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 dme_cached_peer_key_mode;
extern s32 dme_get_key(s32, u8 *);

/* localdecomp:start dme_peer_key_mode */
/* dme_peer_key_mode: Check once for a session key in slot -1. Return the cached mode, 1 with a
 * key or 2 without. */
s32 dme_peer_key_mode(void) {
    if (dme_cached_peer_key_mode == 0) {
        if (dme_get_key(-1, 0) == 0) {
            dme_cached_peer_key_mode = 1;
        } else {
            dme_cached_peer_key_mode = 2;
        }
    }
    return dme_cached_peer_key_mode;
}
/* localdecomp:end dme_peer_key_mode */

extern s32 dme_random_word(void);

/* localdecomp:start dme_peer_random_id */
/* dme_peer_random_id: Call func_00152768 until it returns a nonzero random word. Return that
 * word as a transport ID or sequence seed. */
s32 dme_peer_random_id(void) {
    s32 id;

    while (!(id = dme_random_word())) {
    }
    return id;
}
/* localdecomp:end dme_peer_random_id */
