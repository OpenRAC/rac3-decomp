#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern s32 func_0027B918(s32 id);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0027B8A8 */
extern void *D_00243F80;
typedef struct { u8 pad0[0x2C]; s32 f2C; } S_00318CC0_0037DF28;
extern S_00318CC0_0037DF28 D_00278E80[];
__asm__(".extern D_00243F80, 16");
typedef struct { s32 unk00; s32 key; s32 unk08; s32 unk0C; } SelectorEntry_00382360;

s32 func_0027B8A8(s32 key)
{
    s32 found = -1;
    s32 i;
    for (i = 0; i < D_00278E80[0].f2C; i++) {
        if (((SelectorEntry_00382360 *)D_00243F80)[i].key == key) {
            found = i;
            break;
        }
    }
    return found;
}
/* localdecomp:end func_0027B8A8 */

/* localdecomp:start func_0027B918 */
extern s32 func_0027B8A8(s32);
__asm__(".extern D_00243F80, 16");
extern char D_00241A18;
__asm__(".extern D_00241A18, 1");
s32 func_0027B918(s32 id) {
    s32 s;
    s32 i = func_0027B8A8(id);
    s = (s32)&D_00241A18;
    if (i >= 0) { i <<= 4; i += (s32)D_00243F80; s = *(s32 *)i; }
    return s;
}
/* localdecomp:end func_0027B918 */
