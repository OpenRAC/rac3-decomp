#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_00397C90(void);
extern s32 func_00397CA8(void);
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void func_00397CC0();
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);

/* localdecomp:start func_00397C90 */
extern s32 D_001D5EE0;
/* Moves the state D_001D5EE0 from 0 to 1, probably starting a request; does nothing if it is
   already under way. */
void func_00397C90(void) {
    if (D_001D5EE0 == 0) D_001D5EE0 = 1;
}
/* localdecomp:end func_00397C90 */

/* localdecomp:start func_00397CA8 */
extern s32 D_001D5EE0;
/* Returns 1 when the state D_001D5EE0 is 3, probably meaning the request has finished. */
s32 func_00397CA8(void) {
    return D_001D5EE0 == 3;
}
/* localdecomp:end func_00397CA8 */

LINKER_REMNANT("asm/remnants", func_00397CB8);

/* localdecomp:start func_00397CC0 */
extern void func_0038A238(s32);
extern void func_13CA28(void);
extern s32 func_13B620(void);
extern void func_003A5430(void);
extern void func_003A2558(void);
extern void func_003A1C28(void);
extern s32 func_12EF10(void);
extern void func_121B38(void);
extern void func_124ED8(s32, s32, s32);
/* Shuts down sound and other subsystems, then calls func_00124ED8 with the three arguments,
   which are probably the path, argument count and argument list of another executable to run. */
void func_00397CC0(s32 path, s32 argc, s32 argv) {
    func_0038A238(5);
    func_13CA28();
    func_13B620();
    func_003A5430();
    func_003A2558();
    func_003A1C28();
    func_12EF10();
    func_121B38();
    func_124ED8(path, argc, argv);
}
/* localdecomp:end func_00397CC0 */
