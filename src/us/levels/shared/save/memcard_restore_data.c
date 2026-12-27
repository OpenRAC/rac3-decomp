#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/save_types.h"


/* localdecomp:start func_L39_005A6B50 */
extern s32 D_001D79B0_sda;
extern FillSaveSlotInfoView D_1A43E0;
extern s32 save_checksum_ok_us();
extern s32 savegame_block_size_us();
extern s32 func_11D2EC();
extern void copy_memory_aligned_us();

/* Parses a saved-data block of tagged records against a table, copying each record that matches a
 * table entry into place, counting mismatches in sizes, checks and a total size from `savegame_block_size_us`,
 * and returns the number of failures. */
s32 memcard_restore_data_us(u8 *p, u8 *end, s32 idx, FillSaveSlotInfoSaveSection *tab) {
    s32 fail, total, i, n;
    u8 *dst, *data;
    s32 *slot;
    s32 val;

    if (save_checksum_ok_us(p) == 0) return 1;
    p += 8;
    fail = 0;
    total = 8;
    for (i = 0; tab[i].unk_00 != 0; i++) tab[i].unk_0C = 0;
    while (p < end && *(s32 *)p != -1) {
        for (i = 0; tab[i].unk_00 != 0; i++) {
            if (tab[i].unk_08 == *(s32 *)p) break;
        }
        if (tab[i].unk_00 != 0) {
            dst = tab[i].unk_00 + idx * tab[i].copy_size;
            if (((s32 *)p)[1] == tab[i].copy_size) {
                tab[i].unk_0C = 1;
                n = tab[i].copy_size;
            } else if (((s32 *)p)[1] < tab[i].copy_size) {
                n = ((s32 *)p)[1];
                tab[i].unk_0C = -1;
            } else {
                tab[i].unk_0C = -2;
                n = tab[i].copy_size;
            }
            data = p + 8;
            if (func_11D2EC(dst, data, n)) D_001D79B0_sda++;
            if (tab[i].unk_08 != 0x1770) {
                copy_memory_aligned_us(dst, data, n);
                total += 8 + ((n + 3) & ~3);
            } else {
                total += 8 + ((((s32 *)p)[1] + 3) & ~3);
            }
        } else {
            fail++;
        }
        p += 8 + ((((s32 *)p)[1] + 3) & ~3);
    }
    total += 8;
    if (total != savegame_block_size_us(tab)) fail++;
    p += 8;
    for (i = 0; tab[i].unk_00 != 0 && tab[i].unk_08 != *(s32 *)p; i++) {
        if (tab[i].unk_0C <= 0) fail++;
    }
    slot = &D_1A43E0.c[((MemcardRestoreDataView *)&D_1A43E0)->unk_14C].f24;
    val = *slot;
    val += fail;
    *slot = val;
    return fail;
}
/* localdecomp:end func_L39_005A6B50 */
