#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_00505BC8 */
s32 *libc_context_slot(void);
s32 bio_sock_non_fatal_error(s32);

/* BIO_fd_should_retry: Tells whether an I/O result means "try again": true when the result is 0 or -1 and the current error number is a non-fatal one.
 * Parameter arg0 is the result of a read or write. */
s32 bio_fd_should_retry(s32 i) {
    s32 retry;
    if (i == 0 || i == -1) {
        retry = bio_sock_non_fatal_error(*libc_context_slot());
    } else {
        retry = 0;
    }
    return retry;
}
/* localdecomp:end func_L39_00505BC8 */

/* localdecomp:start func_L39_00505C08 */
/* BIO_sock_non_fatal_error: Returns 1 for the error numbers that only mean "not now" (4, 0xB, 0x47, 0x77, 0x78: interrupted, would block and similar), else 0.
 * Parameter arg0 is the error number. */
s32 bio_sock_non_fatal_error(s32 err) {
    switch (err) {
    case 4:
    case 0xB:
    case 0x47:
    case 0x77:
    case 0x78:
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_00505C08 */
