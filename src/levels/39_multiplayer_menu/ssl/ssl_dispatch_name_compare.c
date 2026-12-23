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

/* localdecomp:start func_L39_004BBE70 */
__asm__(".extern D_L39_0044340C, 16");
extern s32 (*ssl_name_compare_hook[])(void);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* from rac4-decomp's func_L00_004F7C70 */
/* ssl_dispatch_name_compare: Return the registered X.509 name comparison result or zero when
 * unavailable. */
s32 ssl_dispatch_name_compare(void) {
 if (ssl_name_compare_hook[0] != 0) { return ssl_name_compare_hook[0](); }
 ERR_put_error(26, 121, 14, 0, 0);
 return 0;
}
/* localdecomp:end func_L39_004BBE70 */

/* localdecomp:start func_L39_004BBEB8 */
__asm__(".extern D_L39_00443410, 16");
extern s32 (*ssl_name_decode_hook[])(void);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* ssl_dispatch_name_decode: Return the decoded X.509 name or null if the DER reader is missing. */
s32 ssl_dispatch_name_decode(void) {
    if (ssl_name_decode_hook[0] != 0) {
        return ssl_name_decode_hook[0]();
    }
    ERR_put_error(26, 125, 14, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004BBEB8 */

LINKER_REMNANT("asm/levels", func_L39_004BBF00);

/* localdecomp:start func_L39_004BBF08 */
__asm__(".extern D_L39_0044341C, 16");
extern s32 (*ssl_name_count_hook[])(void);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* from rac4-decomp's func_L00_004F7D08 */
/* ssl_dispatch_name_count: Return the number of entries in a distinguished name or zero if the
 * method is missing. */
s32 ssl_dispatch_name_count(void) {
    if (ssl_name_count_hook[0] != 0) {
        return ssl_name_count_hook[0]();
    }
    ERR_put_error(26, 127, 14, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004BBF08 */

/* localdecomp:start func_L39_004BBF50 */
__asm__(".extern D_L39_00443420, 16");
extern s32 (*ssl_name_entry_hook[])(void);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* from rac4-decomp's func_L00_004F7D50 */
/* ssl_dispatch_name_entry: Return the selected distinguished name entry or null if the method is
 * missing. */
s32 ssl_dispatch_name_entry(void) {
    if (ssl_name_entry_hook[0] != 0) {
        return ssl_name_entry_hook[0]();
    }
    ERR_put_error(26, 126, 14, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004BBF50 */
