#include "common.h"

typedef struct { u8 *f0; s32 f4, f8, fC; } E_005A8968;
typedef struct { s32 f0; u8 p4[0x20]; struct { s32 f24; u8 p28[0x9C]; } c[1]; } S_005A8968;
typedef struct { u8 p0[0x14C]; s32 f14C; } SH_005A8968;

/* localdecomp:start func_L39_005A88B0 */
typedef struct {
    int first, second, third, fourth;
    char stamp[8];
    int invalid;
} SaveInfoEntry;
typedef struct {
    char header[0x30];
    SaveInfoEntry entries[4];
} SaveInfoSlot;
extern SaveInfoSlot D_001A43E0[];
extern void *memcpy(void *, const void *, unsigned int);
int func_0039E788(char *a0);

/* from rac2-decomp's func_0029B0B0, renamed, constants adapted */
/* Fills the menu's summary of one save entry (slot, entry) from the save image at src: a damaged
   flag from the section checksum, four values and an 8-byte time stamp. */
void func_L39_005A88B0(char *src, int slot, int entry)
{
    D_001A43E0[slot].entries[entry].invalid = func_0039E788(src) == 0;
    src += 0x10;
    D_001A43E0[slot].entries[entry].first = *(int *)src;
    src += 0xC;
    D_001A43E0[slot].entries[entry].second = *(int *)src;
    D_001A43E0[slot].entries[entry].third = *(unsigned char *)(src + 0x32);
    src += 0x88;
    D_001A43E0[slot].entries[entry].fourth = *(int *)src;
    memcpy(D_001A43E0[slot].entries[entry].stamp, src + 0xC, 8);
}
/* localdecomp:end func_L39_005A88B0 */

/* localdecomp:start func_L39_005A8968 */
extern s32 D_001D79B0_sda;
extern S_005A8968 D_1A43E0;
extern s32 func_0039E788();
extern s32 func_0039E6A8();
extern s32 func_11D2EC();
extern void func_0038CC88();
/* Restores a save image into memory: after the checksum test, each chunk (id, size, data) is
   copied to the table entry with the same id, at copy number idx. Returns the number of problems
   (unknown, missing or resized chunks, or a wrong total), or 1 at once when the checksum fails. */
s32 func_L39_005A8968(u8 *cursor, u8 *end, s32 copy_index, E_005A8968 *table) {
    s32 problems, total, i, copy_size;
    u8 *dest, *chunk_data;
    s32 *slot;
    s32 val;

    if (func_0039E788(cursor) == 0) return 1;
    cursor += 8;
    problems = 0;
    total = 8;
    for (i = 0; table[i].f0 != 0; i++) table[i].fC = 0;
    while (cursor < end && *(s32 *)cursor != -1) {
        for (i = 0; table[i].f0 != 0; i++) {
            if (table[i].f8 == *(s32 *)cursor) break;
        }
        if (table[i].f0 != 0) {
            dest = table[i].f0 + copy_index * table[i].f4;
            if (((s32 *)cursor)[1] == table[i].f4) {
                table[i].fC = 1;
                copy_size = table[i].f4;
            } else if (((s32 *)cursor)[1] < table[i].f4) {
                copy_size = ((s32 *)cursor)[1];
                table[i].fC = -1;
            } else {
                table[i].fC = -2;
                copy_size = table[i].f4;
            }
            chunk_data = cursor + 8;
            if (func_11D2EC(dest, chunk_data, copy_size)) D_001D79B0_sda++;
            /* Chunk 0x1770 is compared but never copied back. */
            if (table[i].f8 != 0x1770) {
                func_0038CC88(dest, chunk_data, copy_size);
                total += 8 + ((copy_size + 3) & ~3);
            } else {
                total += 8 + ((((s32 *)cursor)[1] + 3) & ~3);
            }
        } else {
            problems++;
        }
        cursor += 8 + ((((s32 *)cursor)[1] + 3) & ~3);
    }
    total += 8;
    if (total != func_0039E6A8(table)) problems++;
    cursor += 8;
    for (i = 0; table[i].f0 != 0 && table[i].f8 != *(s32 *)cursor; i++) {
        if (table[i].fC <= 0) problems++;
    }
    slot = &D_1A43E0.c[((SH_005A8968 *)&D_1A43E0)->f14C].f24;
    val = *slot;
    val += problems;
    *slot = val;
    return problems;
}
/* localdecomp:end func_L39_005A8968 */

/* localdecomp:start func_L39_005A8BF8 */
typedef struct { u8 p0[0x148]; s32 f148; u8 p14C[0x10]; s32 f15C; u8 p160[4]; s32 f164; s32 f168; u8 p16C[8]; s32 f174; u8 p178[4]; s32 f17C; } M_005A8BF8;
__asm__(".extern D_001D79B8_sda, 4");
extern s32 D_001D79B8_sda;
__asm__(".extern D_240320, 16");
extern s32 D_240320;
extern u8 D_21E260[];
extern void func_139328(void *);
extern void func_192418(void *);
/* Reads the console clock and, when a save is wanted and allowed, builds the save image and
   posts memory card request 0x22. Returns 1 while that request is the pending one. */
s32 func_L39_005A8BF8(void) {
    func_139328(&D_240320);
    func_192418(&D_240320);
    if (((M_005A8BF8 *)&D_1A43E0)->f148 == -1) return 0;
    if (((M_005A8BF8 *)&D_1A43E0)->f17C != 0 && ((M_005A8BF8 *)&D_1A43E0)->f15C < 3 && ((M_005A8BF8 *)&D_1A43E0)->f164 < 0) {
        ((M_005A8BF8 *)&D_1A43E0)->f174 = (s32)D_21E260;
        func_0039E7C8(D_21E260, 0, &D_001D79B8_sda);
        if (((M_005A8BF8 *)&D_1A43E0)->f164 < 0) {
            ((M_005A8BF8 *)&D_1A43E0)->f164 = 0x22;
            ((M_005A8BF8 *)&D_1A43E0)->f168 = ((M_005A8BF8 *)&D_1A43E0)->f148;
        }
    }
    return ((M_005A8BF8 *)&D_1A43E0)->f164 == 0x22;
}
/* localdecomp:end func_L39_005A8BF8 */

/* localdecomp:start func_L39_005A8CC8 */
extern s32 D_1FC340[];
__asm__(".extern D_2402A0, 16");
__asm__(".extern D_2402D0, 16");
__asm__(".extern D_2402E0, 16");
extern s32 D_2402A0, D_2402D0, D_2402E0;
/* Resets five words to -1: D_2402A0, D_2402D0, D_2402E0 and elements 6 and 12 of D_1FC340. */
void func_L39_005A8CC8(void) {
    D_2402A0 = -1;
    D_2402D0 = -1;
    D_2402E0 = -1;
    D_1FC340[12] = -1;
    D_1FC340[6] = -1;
}
/* localdecomp:end func_L39_005A8CC8 */
