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

/* localdecomp:start func_L39_004BC090 */
__asm__(".extern D_L39_0044342C, 16");
extern s32 (*ssl_store_new_hook[])(void);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* from rac4-decomp's func_L00_004F7E90 */
/* ssl_dispatch_store_new: Return a new certificate store through the method table or null if
 * unavailable. */
s32 ssl_dispatch_store_new(void) {
    if (ssl_store_new_hook[0] != 0) {
        return ssl_store_new_hook[0]();
    }
    ERR_put_error(26, 148, 14, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004BC090 */
