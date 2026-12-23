#include "common.h"

/* localdecomp:start func_L01_00415D40 */
/* Ps2EeAs only uses $gp for these if it knows they are small before the use. */
__asm__(".extern D_L01_001D654C, 4");
__asm__(".extern D_L01_001D6550, 4");
__asm__(".extern D_L01_001D6554, 4");
__asm__(".extern D_L01_001D6558, 1");
extern s32 D_L01_001D654C;
extern s32 D_L01_001D6550;
extern s32 D_L01_001D6554;
extern u8 D_L01_001D6558;
/* Sets the three text pointers and the flag byte that the screen state uses (D_L01_001D654C to
   D_L01_001D6558). */
void func_L01_00415D40(s32 first_text, s32 second_text, s32 third_text, u8 flag) {
    D_L01_001D654C = first_text;
    D_L01_001D6550 = second_text;
    D_L01_001D6554 = third_text;
    D_L01_001D6558 = flag;
}
/* localdecomp:end func_L01_00415D40 */

/* localdecomp:start func_L01_00415D58 */
extern s32 D_L01_001EA700[];
/* Returns the type of the current screen (word +0x40 of D_L01_001EA6C0); 0 after it is closed. */
s32 func_L01_00415D58(void) {
    return D_L01_001EA700[0];
}
/* localdecomp:end func_L01_00415D58 */

/* localdecomp:start func_L01_00415D68 */
extern s32 D_L01_001EA748[];

/* Returns the word at +0x88 of the screen state, set on opening to 1 unless func_L01_0045A6F0
   returns 3 or 0x12. */
s32 func_L01_00415D68(void) {
    return D_L01_001EA748[0];
}
/* localdecomp:end func_L01_00415D68 */

/* localdecomp:start func_L01_00415D78 */
extern s32 D_L01_001EA700[];
extern s32 func_003A0EA8(s32);
extern void func_0013C1D0(s32);
extern void func_003A1D00(void);
extern void func_0013B620(void);
extern void func_L01_004606A8(s32);

/* Closes the current screen: unless func_003A0EA8(3) is nonzero, plays sound 77 and pumps the
   sound system; then clears the pad history and the screen type. */
void func_L01_00415D78(void) {
    if (func_003A0EA8(3) == 0) {
        func_0013C1D0(77);
        func_003A1D00();
        func_0013B620();
    }
    func_L01_004606A8(0);
    D_L01_001EA700[0] = 0;
}
/* localdecomp:end func_L01_00415D78 */

/* localdecomp:start func_L01_00415DC8 */
extern s32 D_L01_001EA754[];
/* Stores a0 in the word at +0x94 of the screen state D_L01_001EA6C0. */
void func_L01_00415DC8(s32 value) {
    D_L01_001EA754[0] = value;
}
/* localdecomp:end func_L01_00415DC8 */

/* localdecomp:start func_L01_00415DD8 */
typedef struct {
    u8 pad0[0x40];
    s32 x40;
    u8 pad44[0x10];
    s32 x54;
    s32 x58;
    s32 a5C[4];
    s32 a6C[4];
    s16 x7C;
    s16 x7E;
    s32 x80;
    u8 pad84[4];
    s32 x88;
} S_00415DD8;
extern s32 D_001D545C;
extern s32 D_L01_001F3F40[];
__asm__(".extern D_L01_001DFB90, 4");
extern s32 D_L01_001DFB90;
__asm__(".extern D_L02_001D655C, 4");
extern s32 D_L02_001D655C;
extern s32 D_001425AC[];
extern S_00415DD8 D_L01_001EA6C0;
extern s32 D_L01_001D6694;
extern s32 func_L01_0045A6F0(void);
extern void func_0013C1A0(s32);
extern s32 func_L01_00418C50(void);
extern void func_L01_0045F328(s32);
extern void func_L01_004AAD58(s32, s32, s32);
extern void func_L01_00418618(void);

/* Opens a screen of the given type: resets its state in D_L01_001EA6C0, plays the opening sound
   and pauses the music (outside game mode 3), and searches for a clear circle around the
   camera's focus. */
void func_L01_00415DD8(s32 screen_type, s32 argument) {
    s32 i;
    S_00415DD8 *screen;
    s32 flag;
    if ((D_001D545C == 8 && D_L01_001F3F40[0] == 1) || (D_001D545C == 0x13 && D_L01_001F3F40[0] == 0)) {
        D_L01_001DFB90 = 2;
        func_L01_00415DC8(2);
    }
    if (D_001D545C == 0x16 || D_001D545C == 0x17) {
        D_L01_001DFB90 = 3;
        func_L01_00415DC8(3);
    }
    D_L02_001D655C = screen_type;
    if (screen_type == 5) {
        D_L01_001EA6C0.x80 = D_001425AC[0];
    } else {
        D_L01_001EA6C0.x80 = 0;
    }
    screen = &D_L01_001EA6C0;
    screen->x54 = argument;
    screen->x7E = screen_type == 0xC;
    screen->x40 = screen_type;
    screen->x7C = 0;
    screen->x58 = 0;
    if (func_L01_0045A6F0() != 3 && func_L01_0045A6F0() != 0x12) {
        flag = 1;
    } else {
        flag = 0;
    }
    screen->x88 = flag;
    if (D_L01_001D6694 != 3) {
        func_0013C1A0(0x4D);
        if (func_L01_00418C50() == 0 && screen_type != 0xC) {
            func_L01_0045F328(0);
        }
    }
    for (i = 0; i < 4; i++) {
        D_L01_001EA6C0.a5C[i] = 0;
        D_L01_001EA6C0.a6C[i] = 0;
    }
    if (screen_type == 10) {
        func_L01_004AAD58(0x12, 0, 0);
    }
    func_L01_00418618();
}
/* localdecomp:end func_L01_00415DD8 */
