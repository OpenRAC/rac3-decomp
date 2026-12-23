#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004CA1F8 */
extern void ERR_put_error(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

/* from rac4-decomp's func_L00_00505FF8, renamed */
/* bio_socket_control_unsupported: Report a missing socket control method and return zero. */
s32 bio_socket_control_unsupported(void) {
    ERR_put_error(0x10, 0x6D, 0xE, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004CA1F8 */

/* localdecomp:start func_L39_004CA228 */
extern s32 bio_socket_non_fatal_error(s32);
extern s32 *func_L01_003E4008(s32);

/* from rac4-decomp's func_L00_00506028 */
/* bio_socket_should_retry: Return 1 if the last socket result and error code indicate a retry,
 * otherwise zero. */
s32 bio_socket_should_retry(s32 result) {
    s32 check = (u32)(result + 1) < 2U;
    s32 retry;
    if (check) {
        retry = bio_socket_non_fatal_error(*func_L01_003E4008(check));
    } else {
        retry = 0;
    }
    return retry;
}
/* localdecomp:end func_L39_004CA228 */

/* localdecomp:start func_L39_004CA268 */
/* bio_socket_non_fatal_error: Return 1 for a transient socket error or zero for a terminal one. */
s32 bio_socket_non_fatal_error(s32 error) {
    switch (error) {
    case 4:
    case 11:
    case 0x47:
    case 0x77:
    case 0x78:
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_004CA268 */
