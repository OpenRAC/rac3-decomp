#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004C6098 */
/* ssl2_error_reason: Translate a peer error code into the reason recorded on the SSL error
 * queue. */
s32 ssl2_error_reason(s32 code) {
    switch (code) {
    case 1: return 0xCB;
    case 2: return 0xCA;
    case 4: return 0xC9;
    case 6: return 0xCC;
    }
    return 0xFD;
}
/* localdecomp:end func_L39_004C6098 */
