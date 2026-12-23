#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003BB0D8(void);
extern void func_003BB0E8(s32);
extern void func_003BB180(void);
extern s32 func_003BB118(u32);
extern s32 func_003BB148(s32);
extern s32 func_003BB100(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003BB0D8 */
extern s32 D_0037FA44[];
 
/* Sets the request word D_0037FA44 to 7. */
void func_003BB0D8(void) {
    D_0037FA44[0] = 7;
}
/* localdecomp:end func_003BB0D8 */

/* localdecomp:start func_003BB0E8 */
typedef struct {
    char pad_0[0x74];
    s32 field_74;      
    s32 field_78;       
} TargetStruct_0037BA20;

extern TargetStruct_0037BA20 D_0037F9D0;

/* Sets the request word D_0037FA44 to 1 and stores the level (callers pass the current one)
   after it. */
void func_003BB0E8(s32 level) {
    D_0037F9D0.field_74 = 1;
    D_0037F9D0.field_78 = level;
}
/* localdecomp:end func_003BB0E8 */

/* localdecomp:start func_003BB100 */
extern s32 D_0037FA44[];
/* Returns whether the request word D_0037FA44 equals request. */
s32 func_003BB100(s32 request) {
    return D_0037FA44[0] == request;
}
/* localdecomp:end func_003BB100 */

/* localdecomp:start func_003BB118 */
/* Returns the address of save screen text buffer index (0 to 3), or 0 for any other index. */
s32 func_003BB118(u32 index) {
    if (index < 4) {
        return ((struct { s32 pad[3]; s32 arr[4]; } *)&D_0037F9D0)->arr[index];
    }
    return 0;
}
/* localdecomp:end func_003BB118 */

LINKER_REMNANT("asm/remnants", func_003BB140);

/* localdecomp:start func_003BB148 */
extern s8 D_001D8BF0[1];
/* Returns the picture id of the level from D_001D8BF0, or -1 for levels of 60 or more. */
s32 func_003BB148(s32 level) {
    if (level >= 60) return -1;
    return D_001D8BF0[level];
}
/* localdecomp:end func_003BB148 */

LINKER_REMNANT("asm/remnants", func_003BB170);

/* localdecomp:start func_003BB180 */
typedef struct { u8 pad[0xC]; u8 *buf[4]; } S_3B5CA0;
extern S_3B5CA0 D_0037F9D0_003BB180[];
extern u8 D_002CFFC0[];
extern void func_0038CB78();
/* Clears the save screen's four 0x800-byte text buffers and records their addresses. */
void func_003BB180(void) {
    s32 i;
    u8 *storage = D_002CFFC0;
    for (i = 0; i < 4; i++) { u8 *buffer = storage + i * 0x800; D_0037F9D0_003BB180[0].buf[i] = buffer; func_0038CB78(buffer, 0, 0x800); }
}
/* localdecomp:end func_003BB180 */
