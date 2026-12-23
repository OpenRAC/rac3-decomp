#include "common.h"

/* localdecomp:start func_L01_00451290 */
extern void func_003C5180(void *);
 
/* Gives the level's up vector at the moby's position; the output and direction flag are passed
   straight on to func_003C5180. */
void func_L01_00451290(void *moby) {
    func_003C5180((u8 *)moby + 0x10);
}
/* localdecomp:end func_L01_00451290 */

/* localdecomp:start func_L01_004512B0 */
#include "vu0.h"
extern s32 D_L01_001D673C_004512B0;
__asm__(".extern D_L01_001D673C_004512B0, 16");
extern void func_003C5180_004512B0(void *, void *, s32);

/* Gives in b the level's up vector at point a: (0, 0, 1, 0) on ordinary levels, otherwise the
   result of func_003C5180. */
void func_L01_004512B0(void *point, void *out) {
    vu0_q q;

    if (D_L01_001D673C_004512B0 == 0) {
        __asm__("vmr32.xyzw %0, $vf0" : "=j"(q));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)out) : "j"(q));
    } else {
        func_003C5180_004512B0(point, out, 1);
    }
}
/* localdecomp:end func_L01_004512B0 */

/* localdecomp:start func_L01_004512E8 */
extern void func_L01_004512B0_004512E8(void *);
 
/* level_up_at for the moby's position. */
void func_L01_004512E8(void *moby) {
    func_L01_004512B0_004512E8((u8 *)moby + 0x10);
}
/* localdecomp:end func_L01_004512E8 */
