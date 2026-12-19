#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012C8C0 */
typedef struct {
    s32 a;
    s32 b;
} Pair_124488;

extern Pair_124488 D_0019E138[8];
extern s32 D_0019E130;
extern u8 D_0019DDB8[];
extern s32 func_0012C8A0(s32);
extern void func_0012C8B0(s32, s32);
extern void func_0012C858(u32, void *, s32);
extern void func_001264E0(s32);

void func_0012C8C0(void) {
    u32 i;

    func_0012C8B0(D_0019E138[0].a, D_0019E138[0].b);
    func_0012C858(0x80075000, D_0019DDB8, 0x330);
    func_001264E0(0);
    func_001264E0(2);
    func_0012C8B0(D_0019E138[1].a, D_0019E138[1].b);
    func_0012C8B0(D_0019E138[2].a, D_0019E138[2].b);
    for (i = 3; i < 8; i++) {
        func_0012C8B0(D_0019E138[i].a, func_0012C8A0(D_0019E138[i].a));
    }
    D_0019E130 = func_0012C8A0(3);
}
/* localdecomp:end func_0012C8C0 */
