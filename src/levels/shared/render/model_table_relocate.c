#include "common.h"

/* localdecomp:start func_L39_00602010 */
/* from rac2-decomp's func_00336CE8 (loop shape) */
__asm__(".extern D_001D734C_sda, 4");
extern s32 D_001D734C_sda;
extern char D_L39_002452A0[];
extern char D_L39_002452E0[];
extern char D_L39_00245310[];
__asm__(".extern D_L39_00242A5C, 16");
extern s32 D_L39_00242A5C;
extern void func_00128BF0(void *, ...);
extern void func_003A9CB8(s32);

/* Relocates the offsets in the file's table (count at word 6, pairs from word 7) to addresses
   and sets up each entry with func_003A9CB8. */
void func_L39_00602010(s32 *file) {
    s32 *entries;
    s32 count;
    s32 i;

    func_00128BF0(D_L39_002452A0);
    entries = file + 7;
    count = file[6];
    func_00128BF0(D_L39_002452E0, entries, count);
    for (i = 0; i < count; i++) {
        entries[i * 2 + 1] += (s32)file;
        func_003A9CB8(entries[i * 2 + 1]);
        D_001D734C_sda = D_L39_00242A5C + 1;
    }
    func_00128BF0(D_L39_00245310);
}
/* localdecomp:end func_L39_00602010 */
