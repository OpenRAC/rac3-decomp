#include "common.h"

/* localdecomp:start func_L01_00499B20 */
extern void func_L01_00499B20();

extern s32 func_00381FF0(s32);
extern void func_003BAF90(s32, s32, s32);
/* Looks up string number a and fits it as a frame title, writing the text scale and frame angle. */
void func_L01_00499B20(s32 text_id, s32 scale_out, s32 angle_out) {
    func_003BAF90(func_00381FF0(text_id), scale_out, angle_out);
}
/* localdecomp:end func_L01_00499B20 */
