#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00398128(s32, s32);
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00398128 */
__asm__(".extern D_001D9F48, 4");
extern s32 D_001D5F00[];
extern s32 D_001D5EE8[];
extern s32 D_001D9F4C;
extern s32 D_001D9F48;
extern void func_13B0C8();
extern void func_003980A0();
typedef struct { u8 pad[0x10]; s32 a; u16 b; u8 pad2[0x1A]; } S_3934E8;
/* Builds a two-entry argument list (a buffer, and a copy of the 6 bytes at D_001D5F00 that
   func_13B0C8 extends from offset 5) and hands it with the path D_001D5EE8 to func_003980A0,
   probably to launch another executable. Both arguments are unused. */
void func_00398128(s32 x, s32 y) {
    S_3934E8 arg_buffer;
    s32 *path;
    s32 *second_arg;
    path = D_001D5EE8;
    second_arg = &arg_buffer.a;
    D_001D9F4C = (s32)second_arg;
    arg_buffer.a = D_001D5F00[0];
    arg_buffer.b = ((u16 *)D_001D5F00)[2];
    D_001D9F48 = (s32)&arg_buffer;
    func_13B0C8((u8 *)second_arg + 5);
    func_003980A0(path, 2, &D_001D9F48);
}
/* localdecomp:end func_00398128 */
