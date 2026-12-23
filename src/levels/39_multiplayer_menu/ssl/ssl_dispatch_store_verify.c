#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_004BB4C0.c, which this file was cut from */
extern s32 (*ssl_name_compare_hook[])(void);
extern s32 (*ssl_name_count_hook[])(void);
extern s32 (*ssl_name_entry_hook[])(void);
extern s32 (*ssl_store_new_hook[])(void);
extern s32 (*ssl_find_subject_hook[])(void);
extern s32 (*ssl_store_ctx_new_hook[])(void);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* declared by functions of L39_004BBE70.c, which this file was cut from */
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* localdecomp:start func_L39_004BC120 */
__asm__(".extern D_L39_0044343C, 16");
extern s32 (*ssl_store_verify_hook[])(void);

/* ssl_dispatch_store_verify: Return the result of setting the store verification callback or
 * zero without a method. */
s32 ssl_dispatch_store_verify(void) {
    if (ssl_store_verify_hook[0] != 0) {
        return ssl_store_verify_hook[0]();
    }
    return 0;
}
/* localdecomp:end func_L39_004BC120 */

/* localdecomp:start func_L39_004BC150 */
__asm__(".extern D_L39_00443428, 16");
extern s32 (*ssl_find_subject_hook[])(void);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* from rac4-decomp's func_L00_004F7F50 */
/* ssl_dispatch_find_subject: Look up a certificate by subject through the store method. Return
 * its status or zero if unavailable. */
s32 ssl_dispatch_find_subject(void) {
    if (ssl_find_subject_hook[0] != 0) {
        return ssl_find_subject_hook[0]();
    }
    ERR_put_error(26, 147, 14, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004BC150 */

/* localdecomp:start func_L39_004BC198 */
__asm__(".extern D_L39_00443440, 16");
extern s32 (*ssl_store_ctx_new_hook[])(void);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* from rac4-decomp's func_L00_004F7F98 */
/* ssl_dispatch_store_ctx_new: Return a fresh verification context or null if the allocator hook
 * is missing. */
s32 ssl_dispatch_store_ctx_new(void) {
 if (ssl_store_ctx_new_hook[0] != 0) { return ssl_store_ctx_new_hook[0](); }
 ERR_put_error(26, 153, 14, 0, 0);
 return 0;
}
/* localdecomp:end func_L39_004BC198 */
