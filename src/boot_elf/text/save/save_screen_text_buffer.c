#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003BB490(void);
extern void func_003BB4A0(s32);
extern void func_003BB538(void);
extern s32 func_003BB4D0(u32);
extern s32 func_003BB500(s32);
extern s32 func_003BB4B8(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003BB490 */
extern s32 D_0037FA44[];
 
/* Sets the request word at D_0037F9D0+0x74 to 7. */
void func_003BB490(void) {
    D_0037FA44[0] = 7;
}
/* localdecomp:end func_003BB490 */

/* localdecomp:start func_003BB4A0 */
typedef struct {
    char pad_0[0x74];
    s32 field_74;      
    s32 field_78;       
} TargetStruct_0037BA20;

extern TargetStruct_0037BA20 D_0037F9D0;

/* Sets the request word at D_0037F9D0+0x74 to 1 with the argument, a level number at its caller,
   at +0x78. */
void func_003BB4A0(s32 level) {
    D_0037F9D0.field_74 = 1;
    D_0037F9D0.field_78 = level;
}
/* localdecomp:end func_003BB4A0 */

/* localdecomp:start func_003BB4B8 */
extern s32 D_0037FA44[];
/* Returns whether the request word at D_0037F9D0+0x74 equals the argument. */
s32 func_003BB4B8(s32 request) {
    return D_0037FA44[0] == request;
}
/* localdecomp:end func_003BB4B8 */

/* localdecomp:start func_003BB4D0 */
/* Returns the text buffer for column i (0 to 3) of the save slot list, or 0 if i is out of
   range. */
s32 func_003BB4D0(u32 column) {
    if (column < 4) {
        return ((struct { s32 pad[3]; s32 arr[4]; } *)&D_0037F9D0)->arr[column];
    }
    return 0;
}
/* localdecomp:end func_003BB4D0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003BB4F8);

/* localdecomp:start func_003BB500 */
extern s8 D_001D8BF0[1];
/* Returns entry i of the signed byte table at D_001D8BF0 (the save screen uses it as a per-level
   image id), or -1 if i is 60 or more. */
s32 func_003BB500(s32 level) {
    if (level >= 60) return -1;
    return D_001D8BF0[level];
}
/* localdecomp:end func_003BB500 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003BB528);

/* US draft of func_003BB538 (rac3-uya-decomp func_003BB460, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: differs: did not build, or built to other bytes, in PAL. */


/* localdecomp:start func_003BB538 */
typedef struct { u8 pad[0xC]; u8 *buf[4]; } S_3B5CA0;
extern S_3B5CA0 D_0037F9D0_003BB538[];
extern u8 D_2CFFC0[];
extern void func_0038CF58();
/* Points the four text column buffers at consecutive 0x800 byte blocks from D_2CFFC0 and clears
   them. */
void func_003BB538(void) {
    s32 i;
    u8 *base = D_2CFFC0;
    for (i = 0; i < 4; i++) { u8 *buffer = base + i * 0x800; D_0037F9D0_003BB538[0].buf[i] = buffer; func_0038CF58(buffer, 0, 0x800); }
}
/* localdecomp:end func_003BB538 */
