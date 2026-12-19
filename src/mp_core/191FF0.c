#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00191FF0 */
extern s16 D_001A37C8[];
extern s32 func_00191F00(void);
extern void func_00126310(u32 *);
s32 func_00191FF0(void) {
 u32 buf[4];
s32 r; if (func_00191F00() != 0) { r = D_001A37C8[0]; } else { func_00126310(buf); r = (s32)buf[0] >> 21; if (((buf[0] >> 13) & 7) == 0) { r = 0x21C; } } return r;
}
/* localdecomp:end func_00191FF0 */
