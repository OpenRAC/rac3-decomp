#include "common.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L39_005FFB48 */

/* Copies one quadword (16 bytes) from src to dst. */
void vec_copy_unless_flag_mp(vu0_q *dst, vu0_q *src) {
    *dst = *src;
}
/* localdecomp:end func_L39_005FFB48 */

LINKER_REMNANT("asm/levels", func_L39_005FFB58);

/* localdecomp:start func_L39_005FFB60 */
/* the file already declares vu0_q (above `vec_copy_unless_flag_mp`); the candidate's own typedef clashed */
/* Copies one quadword (16 bytes) from src to dst. */
void vec_copy_quad_mp(vu0_q *dst, vu0_q *src) {
    *dst = *src;
}
/* localdecomp:end func_L39_005FFB60 */
