#include "common.h"
#include "vu0.h"

/* declared by functions of L01_00450F00.c, which this file was cut from */
extern void func_0038D000(void *, void *, void *);

/* localdecomp:start func_L01_00451020 */
extern void func_0038D000(void *, void *, void *);

/* Gives in v a vector of length x along the moby's first matrix axis (probably forward). */
void func_L01_00451020(u8 *moby, f32 *v, f32 length) {
    qzero(v);
    v[0] = length;
    func_0038D000(v, v, moby + 0xC0);
}
/* localdecomp:end func_L01_00451020 */

/* localdecomp:start func_L01_00451048 */
extern void func_003C5060(void *, void *, f32);
extern void func_0038CFB8(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);

/* Takes a vector into the moby's frame (func_003C5060), sets its horizontal length to f and
   turns it back into the world. */
void func_L01_00451048(u8 *moby, void *out, f32 length) {
    func_003C5060(moby, out, length);
    func_0038CFB8(out, out, length);
    func_0038D000(out, out, moby + 192);
}
/* localdecomp:end func_L01_00451048 */

/* localdecomp:start func_L01_004510A8 */
extern void func_0038D000(void *, void *, void *);
extern void func_003C5060(void *, void *, f32);

/* Takes a vector into the moby's frame (func_003C5060), replaces its z with f and turns it back
   into the world. */
void func_L01_004510A8(u8 *moby, u8 *out, float height)
{
    ((void (*)(u8 *a, u8 *b))func_003C5060)(moby, out);
    *(float *)(out + 8) = height;
    ((void (*)(u8 *a, u8 *b, u8 *c))func_0038D000)(out, out, moby + 192);
}
/* localdecomp:end func_L01_004510A8 */

/* localdecomp:start func_L01_004510F8 */
extern void func_003C5060();
extern f32 func_0038CED8(f32 *);
/* Returns the horizontal length of a vector as seen in the moby's frame. */
f32 func_L01_004510F8(s32 moby, s32 vec, s32 player) {
    f32 local[4];
    func_003C5060(moby, local, vec, player);
    return func_0038CED8(local);
}
/* localdecomp:end func_L01_004510F8 */
