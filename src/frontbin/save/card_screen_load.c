#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_003B39D8(void);
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern s32 func_003A0EC0(s32, s32, s32, s32, u8 *);
extern void func_003A0760(u8 *, u32);
extern void func_003B3910(void);
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
void func_003A0760(u8 *, u32);
extern s32 *func_003B42C0();
extern s32 *func_003B4380();
typedef struct { u8 pad0[0x18]; u16 h18; u8 pad1a[0x12E]; s32 f148; u8 pad14c[0x18]; s32 f164; s32 f168; u8 pad16c[8]; s32 f174; } S_003ADCB0;


/* localdecomp:start func_003B3750 */
extern void func_0039BDC0();
extern void func_003B3610();
extern void func_003B3640_003B3750();
extern s32 D_001D888C;
/* Card screen 3: requests a load from slot 0, enters game mode 4, then closes the card screen. */
void func_003B3750(void)
{
  s32 (*on_start)();
  s32 *step_ptr;
  s32 step;
  step = D_001D888C;
  step_ptr = &D_001D888C;
  switch (*step_ptr)
  {
    case 0:
      on_start = &func_003B3610;
      func_0039BDC0(on_start, 0, &func_003B3640_003B3750);

    case 1:
      func_003A0EC0(4, 1, 1, 0, 0);
 do { } while (0);
      step = *step_ptr;
      step = (s32) (step + 1);
      D_001D888C = step;
      return;

    case 2:
      func_003B39D8();
      break;

  }

}
/* localdecomp:end func_003B3750 */

/* localdecomp:start func_003B37E8 */
extern s32 D_001D888C;
extern s32 D_001D8898;
extern void func_0039BDC0();
extern void func_003B3610();
extern void func_003B36C8();
extern void func_003B39E0(void);
extern void func_003B3E60(void);
extern void func_003B39D8(void);
/* Card screen 8: requests a load from slot 0, shows the card message for 30 frames and then lets
   the player answer it. */
void func_003B37E8(void) {
    switch (D_001D888C) {
    case 0:
        func_0039BDC0(func_003B3610, 0, func_003B36C8);
        func_003B39E0();
        D_001D8898 = 30;
        D_001D888C++;
        break;
    case 1:
        func_003B39E0();
        { s32 frames_left = D_001D8898; if (frames_left > 0) { frames_left--; D_001D8898 = frames_left; } D_001D8898 = frames_left; if (frames_left == 0) func_003B3E60(); }
        break;
    case 2:
        func_003B39D8();
        break;
    }
}
/* localdecomp:end func_003B37E8 */

/* localdecomp:start func_003B38A8 */
extern s32 D_001D888C;
extern void func_003B39D8(void);
/* Card screen 5: does nothing for two frames and then closes the card screen. */
void func_003B38A8(void) {
    switch (D_001D888C) {
    case 0: D_001D888C = 1; break;
    case 1: D_001D888C = 2; break;
    case 2: func_003B39D8(); break;
    }
}
/* localdecomp:end func_003B38A8 */

/* localdecomp:start func_003B3910 */
__asm__(".extern D_001D8888, 4");
extern s32 D_001D8888;
extern void func_003B34A0(void);
extern void func_003B3410(void);
extern void func_003B3750(void);
extern void func_003B3530(void);
extern void func_003B37E8_003B3910(void);
extern void func_003B38A8(void);
extern void func_003B3378_003B3910(void);
extern void func_003B32D8_003B3910(void);
extern s32 func_003A0F98(s32, s32);
/* Runs one frame of whichever memory card screen is open (D_001D8888). With none open it leaves
   the current game mode. */
void func_003B3910(void) {
    switch (D_001D8888) {
    case 1:
        func_003B34A0();
        break;
    case 2:
        func_003B3410();
        break;
    case 3:
        func_003B3750();
        break;
    case 7:
        func_003B3530();
        break;
    case 8:
        func_003B37E8_003B3910();
        break;
    case 5:
        func_003B38A8();
        break;
    case 4:
        func_003B3378_003B3910();
        break;
    case 6:
        func_003B32D8_003B3910();
        break;
    case 0:
    default:
        func_003A0F98(0, 0);
        break;
    }
}
/* localdecomp:end func_003B3910 */

/* localdecomp:start func_003B39D8 */
extern s32 D_001D8888;
/* Closes the memory card screen. */
void func_003B39D8(void) {
    D_001D8888 = 0;
}
/* localdecomp:end func_003B39D8 */
