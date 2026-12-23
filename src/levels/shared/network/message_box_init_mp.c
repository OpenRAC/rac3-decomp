#include "common.h"

/* localdecomp:start func_L39_006023D8 */
extern void func_11D534(void *, s32, s32);
extern s32 func_L39_00602190(void *);
extern void *func_L01_00521C90(s32, s32);
extern void func_003AB250();
extern void func_003AB428(void *, s32, s32);
extern void func_003AB458(void *, f32);
extern void func_003AAF00(void *, s32);
extern s32 *func_L39_006010E0(void *);
extern u8 D_L39_002453D0[];
extern u8 D_L39_002453E0[];
extern s32 D_L39_00242A50;

/* Initializes a message box: allocates its position, size and color blocks from the pool, sets
   up its two corner models and clears its text. */
void func_L39_006023D8(char *box, void *pool) {
    char *top;
    char *bracket;

    box[0x88] = 0;
    *(s32 *)(box + 0x18C) = 0;
    *(s32 *)(box + 0x188) = 0;
    *(s32 *)(box + 0x1A8) = 0;
    *(s32 *)(box + 0x1AC) = 0;
    *(s32 *)(box + 0x1B4) = 0x28;
    *(s32 *)(box + 0x1A4) = 1;
    *(s32 *)(box + 0x190) = 1;
    func_11D534(box + 0x1B8, 0, 0x78);
    if (pool != 0) {
        f32 *position;
        f32 *bg_color;
        s32 *size;
        s32 *text_color;

        position = func_L01_00521C90(0x10, func_L39_00602190(pool));
        position[0] = 255.0f;
        position[1] = 108.0f;
        ((s32 *)position)[2] = 0;
        ((s32 *)position)[3] = 0;
        *(f32 **)(box + 0) = position;
        bg_color = func_L01_00521C90(0x10, func_L39_00602190(pool));
        bg_color[0] = 0.0f;
        bg_color[1] = 0.0f;
        *(s32 *)bg_color = 0x600E5092;
        ((s32 *)bg_color)[2] = 0;
        ((s32 *)bg_color)[3] = 0;
        *(f32 **)(box + 8) = bg_color;
        size = func_L01_00521C90(0x10, func_L39_00602190(pool));
        *(s32 **)(box + 4) = size;
        size[1] = 0;
        size[2] = 0;
        size[3] = 0;
        size[0] = 0;
        text_color = func_L01_00521C90(0x10, func_L39_00602190(pool));
        *(s32 **)(box + 12) = text_color;
        text_color[1] = 0;
        text_color[2] = 0;
        text_color[3] = 0;
        text_color[0] = 0;
    }
    bracket = box + 0x10;
    top = box + 0x4C;
    func_003AB250(bracket, D_L39_002453D0, pool);
    func_003AB428(bracket, D_L39_00242A50 + 0x7090, 0xC);
    func_003AB458(bracket, 0.02f);
    func_003AAF00(bracket, 1);
    *func_L39_006010E0(bracket) = 0x332299DE;
    func_003AB250(top, D_L39_002453E0, pool);
    func_003AB428(top, D_L39_00242A50 + 0x7090, 0xD);
    func_003AAF00(top, 1);
    *func_L39_006010E0(top) = 0x332299DE;
    **(s32 **)(box + 12) = 0x8066CCFF;
    *(s32 *)(box + 0x198) = 0;
    **(s32 **)(box + 4) = 0;
}
/* localdecomp:end func_L39_006023D8 */
