#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00295C08 */
extern f32 D_00243680;
void func_00295C08(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
  arg1 = arg1 - 1;
  if (arg0 <= 0 || arg0 >= arg1) {
    D_00243680 = 0.0f;
  } else if (arg2 >= arg0) {
    D_00243680 = (f32)arg0 / (f32)arg2;
  } else if (arg1 - arg3 < arg0) {
    D_00243680 = (f32)(arg1 - arg0) / (f32)arg3;
  } else {
    D_00243680 = 1.0f;
  }
  D_00243680 = 1.0f - D_00243680;
}
/* localdecomp:end func_00295C08 */

/* localdecomp:start func_00295CB0 */
extern f32 D_00243680;
void func_00295CB0(f32 a) {
    D_00243680 = a;
}
/* localdecomp:end func_00295CB0 */
