#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0012D360(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012D318 */
extern char *func_0012D1F8(char *, s32, char **);
extern char *D_0019E130;
extern void func_00125EA0(char *p, s32 argc, char *s);
extern void func_0012D310();

void func_0012D318(char *name, s32 argc, char **argv) {
    char *p;
    p = func_0012D1F8(name, argc, argv);
    func_0012D310();
    func_00125EA0(p, argc, D_0019E130 + 4);
}
/* localdecomp:end func_0012D318 */

/* localdecomp:start func_0012D360 */
extern void func_0012D310(void);
extern void func_00125E80(s32);

void func_0012D360(s32 a) {
    func_0012D310();
    func_00125E80(a);
}
/* localdecomp:end func_0012D360 */
