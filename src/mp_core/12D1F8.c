#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012D1F8 */
extern char *D_0019E130;
extern int D_0019EBE8[];
extern void func_0012D1E8(int a, int b);
extern void *func_0012D1A8(void *dst, void *src, int n);
extern int func_00120884();

char *func_0012D1F8(char *name, int argc, char **argv)
{
    char *p;
    char *buf;
    char *ret;
    int len;
    int i;

    p = D_0019E130;
    buf = p + 0x40;
    ret = buf;
    func_0012D1E8(D_0019EBE8[0], D_0019EBE8[1]);
    if (argc >= 16) {
        argc = 15;
    }
    func_0012D1A8(p, &buf, 4);
    p += 4;
    len = func_00120884(name) + 1;
    func_0012D1A8(buf, name, len);
    buf += len;
    for (i = 0; i < argc; i++) {
        func_0012D1A8(p, &buf, 4);
        p += 4;
        len = func_00120884(argv[i]) + 1;
        func_0012D1A8(buf, argv[i], len);
        buf += len;
    }
    return ret;
}
/* localdecomp:end func_0012D1F8 */
