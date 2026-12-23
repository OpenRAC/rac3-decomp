#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005FFB48 */
typedef int u128_t __attribute__((mode(TI)));

/* Copies one quadword (16 bytes) from src to dst. */
void vec_copy_unless_flag_mp(u128_t *dst, u128_t *src) {
    *dst = *src;
}
/* localdecomp:end func_L39_005FFB48 */

LINKER_REMNANT("asm/levels", func_L39_005FFB58);

/* localdecomp:start func_L39_005FFB60 */
/* the file already declares u128_t (above `vec_copy_unless_flag_mp`); the candidate's own typedef clashed */
/* Copies one quadword (16 bytes) from src to dst. */
void vec_copy_quad_mp(u128_t *dst, u128_t *src) {
    *dst = *src;
}
/* localdecomp:end func_L39_005FFB60 */
