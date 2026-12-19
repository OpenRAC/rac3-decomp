#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_001932A0 */
extern u8 D_0024139D;
extern char D_00240B70[];
extern char D_00240B78[];
extern void func_0012E820(void);
extern s32 func_00120B70(char *, char *, s32);
extern s32 func_001205B0(char *, char *);
extern void func_00193178(char *);
extern void *func_00192F68(void);
extern void func_001264E0(s32);
__asm__(".extern D_0024139D_001932A0, 16");
extern u8 D_0024139D_001932A0;

void func_001932A0(s32 argc, char **argv) {
    extern void func_0027B1C0(void);
    void (*fn)(void);

    func_0012E820();
    D_0024139D = 0;
    if (argc > 0) {
        do {
            if (func_00120B70(*argv, D_00240B70, 5) == 0) {
                func_00193178(*argv + 5);
                D_0024139D_001932A0 = D_0024139D + 1;
            } else if (func_001205B0(*argv, D_00240B78) == 0) {
                D_0024139D_001932A0 = D_0024139D + 1;
            }
            argv++;
        } while (--argc != 0);
    }
    fn = func_0027B1C0;
    for (;;) {
        fn();
        fn = (void (*)(void))func_00192F68();
        func_001264E0(0);
        func_001264E0(2);
    }
}
/* localdecomp:end func_001932A0 */
