#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003C4FD0(f32 *v, f32 r);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003C4EF8 */
/* Returns 1 if the class id is in the range 500 to 540, probably the crate classes. */
s32 func_003C4EF8(s32 oclass) {
    return (u32)(oclass - 500) < 41;
}
/* localdecomp:end func_003C4EF8 */

/* localdecomp:start func_003C4F08 */
extern s32 func_003C4EF8_003C4F08(s16);
extern u32 D_001DA49C[];
extern u32 D_001DA4A4[];
/* Returns 1 if the address lies in the moby table and that moby's class id is in the 500 to 540
   range (probably a crate). */
s32 func_003C4F08(u32 moby) {
    if (moby == 0) return 0;
    if (moby < D_001DA49C[0]) return 0;
    if (D_001DA4A4[0] >= moby) {
        return func_003C4EF8_003C4F08(*(s16 *)((u8 *)moby + 0xAA)) != 0;
    }
    return 0;
}
/* localdecomp:end func_003C4F08 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C4F58);

/* localdecomp:start func_003C4F68 */
extern f32 func_0038D288(s32 a);
extern void func_0038D348(s32 a, s32 b, f32 x);
/* Shortens the vector in place to max_length if it is longer. */
void func_003C4F68(s32 vec, f32 max_length) {
    if (max_length < func_0038D288(vec)) func_0038D348(vec, vec, max_length);
}
/* localdecomp:end func_003C4F68 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C4FB8);

/* localdecomp:start func_003C4FD0 */
extern f32 func_003828C0(f32, f32);
/* Adds an independent random offset between -r and r to each of x, y and z. */
void func_003C4FD0(f32 *vec, f32 range) {
    vec[0] += func_003828C0(-range, range);
    vec[1] += func_003828C0(-range, range);
    vec[2] += func_003828C0(-range, range);
}
/* localdecomp:end func_003C4FD0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C5050);

/* localdecomp:start func_003C50A0 */
#include "vu0.h"
extern void func_0038D348(s32 a, s32 b, f32 x);
/* Builds a quaternion from an axis: scales the xyz part to length f, the sine of half the angle,
   and sets w to the matching cosine. The axis is passed through from the caller's second
   argument. */
void func_003C50A0(void *quat, f32 half_sine) {
    f32 half_cosine;
    ((void (*)(void *, f32))func_0038D348)(quat, half_sine);
    half_cosine = 1.0f - half_sine * half_sine;
    half_cosine = sqrt_asm(half_cosine);
    *(f32*)((u8*)quat + 0xC) = half_cosine;
}
/* localdecomp:end func_003C50A0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C50F0);

/* localdecomp:start func_003C5110 */
typedef struct {
    u8 pad00[0x34];
    u16 flags;
    u8 pad36[0x32];
    u32 *data;
} S_003C5110;
/* from rac4-decomp's func_00477FE0, with this game's field offset */
/* Returns the third word of the moby's pvars when its flag 0x20 is set, else 0. */
u32 func_003C5110(S_003C5110 *moby) {
    u32 *pvars;
    if (moby != 0)
        goto present;
empty:
    return 0;
present:
    if (!(moby->flags & 0x20))
        goto empty;
    pvars = moby->data;
    if (pvars == 0)
        goto empty;
    return pvars[2];
}
/* localdecomp:end func_003C5110 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C5148);

/* localdecomp:start func_003C5160 */
typedef int u128_3BF838 __attribute__((mode(TI)));
typedef struct { u128_3BF838 r[4]; } M_3BF838;
extern void func_0038D708();
extern void func_0038D990();
extern void func_0038DA20();
extern void func_003C4C60();
/* Records in a motion record how a moby moved this tick: the position change at +0x10, the Euler
   angles of its rotation change at the start, and the old rotation at +0x20 if flag 2 is set. */
void func_003C5160(u8 *record, u128_3BF838 *delta_pos, u128_3BF838 *old_rot, void *new_rot) {
    M_3BF838 m0, m1, m2, m3;
    func_0038D708(&m0, old_rot);
    func_0038D990(&m1, &m0);
    func_0038D708(&m2, new_rot);
    func_0038DA20(&m3, &m1, &m2);
    func_003C4C60(&m3, record);
    if (*(s32 *)(record + 0x3C) & 2) {
        *(u128_3BF838 *)(record + 0x20) = *old_rot;
    }
    *(u128_3BF838 *)(record + 0x10) = *delta_pos;
}
/* localdecomp:end func_003C5160 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C5220);

extern s32 func_0038D438(f32 *);
/* localdecomp:start func_003C5238 */
/* func_003C5238 log: from the US draft; inline asm abs.s replaced by vu0.h fabs_asm */
#include "vu0.h"
/* Packs a vector into four bytes: x, y and z as offsets from 127 and a fourth byte holding the
   scale, chosen from the largest component. */
void func_003C5238(void *vec, void *packed) {
    f32 *v = (f32 *)vec;
    f32 t[4];
    f32 x, y, z, ax, ay, az, largest, s;
    s32 scale_byte;
    x = v[0];
    y = v[1];
    z = v[2];
    ax = fabs_asm(x);
    ay = fabs_asm(y);
    az = fabs_asm(z);
    if (ay < ax) ay = ax;
    largest = ay;
    largest = (az < largest) ? largest : az;
    scale_byte = (s32)(largest * 10000.0f / 63.0f);
    if (scale_byte >= 256) scale_byte = 255;
    if (scale_byte <= 0) scale_byte = 1;
    t[3] = scale_byte;
    s = 1.0f / (t[3] * 0.0001f);
    t[0] = x * s + 127.0f;
    t[1] = y * s + 127.0f;
    t[2] = z * s + 127.0f;
    *(s32 *)packed = func_0038D438(t);
}
/* localdecomp:end func_003C5238 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C5340);

/* localdecomp:start func_003C5418 */
typedef struct { u8 pad[0x40]; } M_3BFAF8;
void func_0038D990(M_3BFAF8 *, void *);
void func_0038D3E0(void *, void *, M_3BFAF8 *);
/* Transforms the vector c by the given matrix, or, when it is null, by the transpose of the
   moby's rotation matrix, which takes it into the moby's local frame. The result goes to b. */
void func_003C5418(u8 *moby, void *out, void *in, M_3BFAF8 *matrix) {
M_3BFAF8 inverse; if (matrix == 0) { func_0038D990(&inverse, moby + 0xC0); func_0038D3E0(out, in, &inverse); } else { func_0038D3E0(out, in, matrix); }
}
/* localdecomp:end func_003C5418 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C5480);

/* localdecomp:start func_003C54A0 */
/* Returns the z component of the vector b transformed as func_003C5418 does, by default into the
   moby's local frame. */
f32 func_003C54A0(s32 moby, s32 vec, s32 matrix) {
    f32 v[4];
    func_003C5418(moby, v, vec, matrix);
    return v[2];
}
/* localdecomp:end func_003C54A0 */
