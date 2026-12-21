#include "common.h"

/* localdecomp:start func_L39_0057D548 */
/*
 * config_value_set: One handler of the menu's name/value command chain (func_L39_006DE8D8 tries
 * the handlers in turn). Reads the integer in text (func_00118F88). If the command name matches
 * the first string (D_L39_00242460) it stores the value in D_001A6A80.unk0; if it matches the
 * second (D_L39_00242470), in unk4; if it begins with the five characters at D_L39_00242480 it
 * reads an index from the rest of the name and stores the value in the 0xC0-entry table unkC
 * when the index is below 0xC0. Always returns 0.
 */
extern u8 D_L39_00242460[];
extern u8 D_L39_00242470[];
extern u8 D_L39_00242480[];
typedef struct {
    s32 first;
    s32 second;
    s32 unk8;
    s32 indexed[0xC0];
} S_0057D548;

extern S_0057D548 D_001A6A80;
extern s32 func_00118F88(s32);
extern s32 func_001205B0(s32, s32);
extern s32 func_00120B70(u8 *, u8 *, s32);

s32 func_L39_0057D548(s32 name, s32 text) {
    s32 value = func_00118F88(text);
    u32 index;

    if (func_001205B0(name, (s32)D_L39_00242460) == 0) {
        D_001A6A80.first = value;
    } else if (func_001205B0(name, (s32)D_L39_00242470) == 0) {
        D_001A6A80.second = value;
    } else if (func_00120B70((u8 *)name, D_L39_00242480, 5) == 0) {
        index = func_00118F88(name + 5);
        if (index < 0xC0) {
            D_001A6A80.indexed[index] = value;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_0057D548 */
