#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0029B1C8 */
typedef struct { u8 pad[0x40]; } M_3BFAF8;
void func_002808E0(M_3BFAF8 *, void *);
void func_00280448(void *, void *, M_3BFAF8 *);
void func_0029B1C8(u8 *a, void *b, void *c, M_3BFAF8 *d) {
M_3BFAF8 m; if (d == 0) { func_002808E0(&m, a + 0xC0); func_00280448(b, c, &m); } else { func_00280448(b, c, d); }
}
/* localdecomp:end func_0029B1C8 */
