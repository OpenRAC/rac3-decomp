#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00393348 */
typedef struct LookupEntry_38E730 {
    u16 key;
    u8 reserved[6];
} LookupEntry_38E730;
extern LookupEntry_38E730 *D_001D9EA4_00393348[];
/* Looks up key in the HUD's animation table (8-byte entries ending with 0xFFFF) and returns its
   index; a missing key gives the index of the terminator. Returns -1 past index 0x3FF. */
s32 func_00393348(s32 key) {
    LookupEntry_38E730 *entry = *D_001D9EA4_00393348;
    s32 index = 0;
    if (entry->key != 0xFFFF && entry->key != key) {
        LookupEntry_38E730 *cursor = entry;
        s32 current;
        for (;;) {
            cursor++;
            current = cursor->key;
            index++;
            if (current == 0xFFFF || current == key) break;
        }
    }
    return index <= 0x3FF ? index : -1;
}
/* localdecomp:end func_00393348 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003933A0);

/* localdecomp:start func_003933B0 */
typedef struct { u8 p0[0x14]; s32 a[8]; s32 b[16]; s32 c[1]; } S_0038E798;
typedef struct { u32 w; u32 x; } E_0038E798;
extern S_0038E798 *D_001D9EA0_003933B0[];
extern E_0038E798 *D_001D9EAC_003933B0[];
extern E_0038E798 *D_001D9EB0_003933B0[];
/* Records base (rounded up to 16) as the load address of a HUD texture bank and adds it to the
   source address of each of the bank's palette and image pages. Does nothing if the bank already
   has an address. */
void func_003933B0(s32 bank, s32 base) {
    s32 i;
    s32 j;
    s32 end;
    if (D_001D9EA0_003933B0[0]->c[bank] == 0) {
        base = (base + 0xF) & 0xFFFFFFF0;
        D_001D9EA0_003933B0[0]->c[bank] = base;
        i = (bank != 0) ? D_001D9EA0_003933B0[0]->a[bank - 1] : 0;
        end = D_001D9EA0_003933B0[0]->a[bank];
        for (j = i; j < end; j++) {
            D_001D9EB0_003933B0[0][j].w &= 0x7FFFFFFF;
            D_001D9EB0_003933B0[0][j].w += base;
        }
        i = (bank != 0) ? D_001D9EA0_003933B0[0]->b[bank - 1] : 0;
        end = D_001D9EA0_003933B0[0]->b[bank];
        for (j = i; j < end; j++) {
            D_001D9EAC_003933B0[0][j].w &= 0x7FFFFFFF;
            D_001D9EAC_003933B0[0][j].w += base;
        }
    }
}
/* localdecomp:end func_003933B0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00393510);

/* localdecomp:start func_00393518 */
extern u32 D_001D5D50;
/* Returns a quarter of the space left between D_001D5D50 (the end of the uploaded HUD textures)
   and 0x1D0000, or 0 if past it. */
u32 func_00393518(void) {
    u32 used_end = D_001D5D50;
    u32 words_free = 0;
    if (used_end <= 0x1CFFFF) words_free = (0x1D0000 - used_end) >> 2;
    return words_free;
}
/* localdecomp:end func_00393518 */
