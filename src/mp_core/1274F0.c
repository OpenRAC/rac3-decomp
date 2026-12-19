#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_001274F0 */
#include "cpu.h"
typedef struct { s32 size; s32 count; u8 *rd; u8 *wr; u8 buf[1]; } R_120060;
void func_001274F0(R_120060 *p) {
    p->count++;
    p->wr++;
    if (p->wr == p->buf + p->size) {
        p->wr = p->buf;
    }
}
/* localdecomp:end func_001274F0 */

/* localdecomp:start func_00127530 */
typedef struct { s32 size; s32 count; u8 *rd; u8 *wr; u8 buf[1]; } R_1200A0;
void func_00127530(R_1200A0 *p) {
    p->count--;
    p->rd++;
    if (p->rd == p->buf + p->size) {
        p->rd = p->buf;
    }
}
/* localdecomp:end func_00127530 */
