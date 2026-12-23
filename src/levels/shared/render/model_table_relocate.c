#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00602010 */
/* from rac2-decomp's func_00336CE8 (loop shape) */
__asm__(".extern D_001D734C_sda, 4");
extern s32 D_001D734C_sda;
extern char D_L39_002452A0[];
extern char D_L39_002452E0[];
extern char D_L39_00245310[];
__asm__(".extern D_L39_00242A5C, 16");
extern s32 D_L39_00242A5C;
extern void mp_debug_printf(void *, ...);
extern void widget3d_fix_up(s32);

/* Relocates the offsets in the file's table (count at word 6, pairs from word 7) to addresses
   and sets up each entry with `widget3d_fix_up`. */
void model_table_relocate(s32 *file) {
    s32 *entries;
    s32 count;
    s32 i;

    mp_debug_printf(D_L39_002452A0);
    entries = file + 7;
    count = file[6];
    mp_debug_printf(D_L39_002452E0, entries, count);
    for (i = 0; i < count; i++) {
        entries[i * 2 + 1] += (s32)file;
        widget3d_fix_up(entries[i * 2 + 1]);
        D_001D734C_sda = D_L39_00242A5C + 1;
    }
    mp_debug_printf(D_L39_00245310);
}
/* localdecomp:end func_L39_00602010 */
