#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start multitap_end */
extern void multitap_set_buffer();

/* multitap_end: Detach the shared multitap buffer when the game shuts down controller input. */
void multitap_end(void) {
    multitap_set_buffer(0);
}
/* localdecomp:end multitap_end */
