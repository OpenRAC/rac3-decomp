#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern s32 func_0017EA38(u8 *request, void (*callback)(void *), void *context);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_002999F8 */
extern void func_00299C80(void);
extern s32 func_0028C328(s32, s32, s32, s32, u8 *);
extern void func_002889D8();
extern void func_002999C0();
extern void func_002999E8();
extern s32 D_00243BDC;
void func_002999F8(void)
{
  void (*callback)();
  s32 *state;
  s32 temp_3;
  temp_3 = D_00243BDC;
  state = &D_00243BDC;
  switch (*state)
  {
    case 0:
      callback = &func_002999C0;
      func_002889D8(callback, 0, &func_002999E8);

    case 1:
      func_0028C328(4, 1, 1, 0, 0);
 do { } while (0);
      temp_3 = *state;
      temp_3 = (s32) (temp_3 + 1);
      D_00243BDC = temp_3;
      return;

    case 2:
      func_00299C80();
      break;

  }

}
/* localdecomp:end func_002999F8 */

/* localdecomp:start func_00299A90 */
extern s32 D_00243BDC;
extern s32 D_00243BE8;
extern void func_002889D8();
extern void func_002999C0();
extern void func_002999F0();
extern void func_00299C88(void);
extern void func_0029A0C8(void);
extern void func_00299C80(void);
void func_00299A90(void) {
    switch (D_00243BDC) {
    case 0:
        func_002889D8(func_002999C0, 0, func_002999F0);
        func_00299C88();
        D_00243BE8 = 30;
        D_00243BDC++;
        break;
    case 1:
        func_00299C88();
        { s32 t = D_00243BE8; if (t > 0) { t--; D_00243BE8 = t; } D_00243BE8 = t; if (t == 0) func_0029A0C8(); }
        break;
    case 2:
        func_00299C80();
        break;
    }
}
/* localdecomp:end func_00299A90 */

/* localdecomp:start func_00299B50 */
extern s32 D_00243BDC;
extern void func_00299C80(void);
void func_00299B50(void) {
    switch (D_00243BDC) {
    case 0: D_00243BDC = 1; break;
    case 1: D_00243BDC = 2; break;
    case 2: func_00299C80(); break;
    }
}
/* localdecomp:end func_00299B50 */
