#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00118E98 */
typedef struct Reent_116F98 {
    u8 pad0[0xC];
    void *err;
} Reent_116F98;
extern void *D_0019D880[];
extern char D_001B3300[];
extern s32 func_0011AD78(void *, char *, ...);
extern void func_00118E80(void);

void func_00118E98(char *file, s32 line, char *expr) {
    func_0011AD78(((Reent_116F98 *)D_0019D880[0])->err, D_001B3300, expr, file, line);
    func_00118E80();
}
/* localdecomp:end func_00118E98 */
TEXT_FILL(1);
