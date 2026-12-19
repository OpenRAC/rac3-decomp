#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00192330 */
extern void func_001921D0(u8 *t);

void func_00192330(u8 *t)
{
    t[3]++;
    if (t[3] == 24) {
        t[3] = 0;
        func_001921D0(t);
    }
}
/* localdecomp:end func_00192330 */

/* localdecomp:start func_00192360 */
void func_00192360(u8 *t) {
    if (t[3] == 0) {
        t[3] = 0x17;
        func_00192288(t);
    } else {
        t[3]--;
    }
}
/* localdecomp:end func_00192360 */

/* localdecomp:start func_00192388 */
extern void func_00192100(u8 *p);
extern void func_00192168(u8 *p);
extern void func_00192330(u8 *p);
extern void func_00192360(u8 *p);
void func_00192388(u8 *p, s32 n) {
    s32 v;
    func_00192100(p);
    v = p[2] + n;
    if (v >= 0) {
        if (v >= 60) {
            do {
                v -= 60;
                func_00192330(p);
            } while (v >= 60);
        }
    } else {
        do {
            v += 60;
            func_00192360(p);
        } while (v < 0);
    }
    p[2] = v;
    func_00192168(p);
}
/* localdecomp:end func_00192388 */
