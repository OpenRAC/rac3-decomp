#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void func_003C4CE8(void *, void *, f32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern int func_003C4D58(unsigned char *);
extern void func_003C4C18(f32 *v, f32 r);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003C4B40 */
/* Returns 1 if class_id is in the range 500 to 540. */
s32 func_003C4B40(s32 class_id) {
    return (u32)(class_id - 500) < 41;
}
/* localdecomp:end func_003C4B40 */

/* localdecomp:start func_003C4B50 */
extern s32 func_003C4B40_003C4B50(s16);
extern u32 D_001DA49C[];
extern u32 D_001DA4A4[];
/* Returns 1 if moby points into the moby array and its class id (+0xAA) is in the range 500 to
   540. */
s32 func_003C4B50(u32 moby) {
    if (moby == 0) return 0;
    if (moby < D_001DA49C[0]) return 0;
    if (D_001DA4A4[0] >= moby) {
        return func_003C4B40_003C4B50(*(s16 *)((u8 *)moby + 0xAA)) != 0;
    }
    return 0;
}
/* localdecomp:end func_003C4B50 */

LINKER_REMNANT("asm/remnants", func_003C4BA0);

/* localdecomp:start func_003C4BB0 */
extern f32 func_0038CEA8(s32 a);
extern void func_0038CF68(s32 a, s32 b, f32 x);
/* Shortens vec to max_length if it is longer. */
void func_003C4BB0(s32 vec, f32 max_length) {
    if (max_length < func_0038CEA8(vec)) func_0038CF68(vec, vec, max_length);
}
/* localdecomp:end func_003C4BB0 */

LINKER_REMNANT("asm/remnants", func_003C4C00);

/* localdecomp:start func_003C4C18 */
extern f32 func_003824E0(f32, f32);
/* Adds a separate random offset in [-amount, amount) to each of x, y and z. */
void func_003C4C18(f32 *vec, f32 amount) {
    vec[0] += func_003824E0(-amount, amount);
    vec[1] += func_003824E0(-amount, amount);
    vec[2] += func_003824E0(-amount, amount);
}
/* localdecomp:end func_003C4C18 */

LINKER_REMNANT("asm/remnants", func_003C4C98);

/* localdecomp:start func_003C4CE8 */
#include "vu0.h"
extern void func_0038CF68(s32 a, s32 b, f32 x);
/* Builds a quaternion from an axis and the sine of half the angle: xyz is the axis at length
   sin_half, w is sqrt(1 - sin_half squared). */
void func_003C4CE8(void *quat, void *axis, f32 sin_half) {
    f32 w;
    func_0038CF68((s32)quat, (s32)axis, sin_half);
    w = 1.0f - sin_half * sin_half;
    w = sqrt_asm(w);
    *(f32*)((u8*)quat + 0xC) = w;
}
/* localdecomp:end func_003C4CE8 */

LINKER_REMNANT("asm/remnants", func_003C4D38);

/* localdecomp:start func_003C4D58 */
/* Returns the moby's moving-collision record (the word at +8 of its pvars), or 0 if it has no
   pvars or lacks flag 0x20 at +0x34. */
int func_003C4D58(unsigned char *moby) {
    unsigned char *pvars;
    int flags;

    if (moby != 0)
        goto check_flags;
failure:
    return 0;
check_flags:
    flags = *(unsigned short *)(moby + 0x34) & 0x20;
    if (flags == 0)
        goto failure;
    pvars = *(unsigned char **)(moby + 0x68);
    if (pvars == 0)
        goto failure;
    return *(int *)(pvars + 8);
}
/* localdecomp:end func_003C4D58 */

LINKER_REMNANT("asm/remnants", func_003C4D90);

/* localdecomp:start func_003C4DA8 */
typedef int u128_3BF838 __attribute__((mode(TI)));
typedef struct { u128_3BF838 r[4]; } M_3BF838;
extern void func_0038D328();
extern void func_0038D5B0();
extern void func_0038D640();
extern void func_003C48A8();
/* Fills a moving-collision record with a moby's motion this frame: the angles of the turn from
   old_angles to new_angles, and the movement vector at +0x10. With flag 2 at +0x3C the old
   angles are also stored at +0x20. */
void func_003C4DA8(u8 *record, u128_3BF838 *movement, u128_3BF838 *old_angles, void *new_angles) {
    M_3BF838 old_matrix, old_inverse, new_matrix, turn_matrix;
    func_0038D328(&old_matrix, old_angles);
    func_0038D5B0(&old_inverse, &old_matrix);
    func_0038D328(&new_matrix, new_angles);
    func_0038D640(&turn_matrix, &old_inverse, &new_matrix);
    func_003C48A8(&turn_matrix, record);
    if (*(s32 *)(record + 0x3C) & 2) {
        *(u128_3BF838 *)(record + 0x20) = *old_angles;
    }
    *(u128_3BF838 *)(record + 0x10) = *movement;
}
/* localdecomp:end func_003C4DA8 */

LINKER_REMNANT("asm/remnants", func_003C4E68);

extern s32 func_0038D058(f32 *);
/* localdecomp:start func_003C4E80 */
/* func_003C4E80 log: from the US draft; inline asm abs.s replaced by vu0.h fabs_asm */
#include "vu0.h"
extern s32 func_0038D058(f32 *);
/* Packs a vector into four bytes: x, y and z offset by 127 and a shared scale byte n (1 to 255),
   so that each component is (byte - 127) * n * 0.0001. */
void func_003C4E80(void *in, void *packed) {
    f32 *v = (f32 *)in;
    f32 bytes[4];
    f32 x, y, z, ax, ay, az, largest, to_bytes;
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
    bytes[3] = scale_byte;
    to_bytes = 1.0f / (bytes[3] * 0.0001f);
    bytes[0] = x * to_bytes + 127.0f;
    bytes[1] = y * to_bytes + 127.0f;
    bytes[2] = z * to_bytes + 127.0f;
    *(s32 *)packed = func_0038D058(bytes);
}
/* localdecomp:end func_003C4E80 */

LINKER_REMNANT("asm/remnants", func_003C4F88);

/* localdecomp:start func_003C5060 */
typedef struct { u8 pad[0x40]; } M_3BFAF8;
void func_0038D5B0(M_3BFAF8 *, void *);
void func_0038D000(void *, void *, M_3BFAF8 *);
/* Writes in rotated by matrix to out. With no matrix, uses the one derived from the moby's
   matrix at +0xC0 by func_0038D5B0, probably its inverse, which takes a world vector into the
   moby's own space. */
void func_003C5060(u8 *moby, void *out, void *in, M_3BFAF8 *matrix) {
M_3BFAF8 inverse; if (matrix == 0) { func_0038D5B0(&inverse, moby + 0xC0); func_0038D000(out, in, &inverse); } else { func_0038D000(out, in, matrix); }
}
/* localdecomp:end func_003C5060 */

LINKER_REMNANT("asm/remnants", func_003C50C8);

/* localdecomp:start func_003C50E8 */
/* Returns the z component of vec after func_003C5060, probably its height in the moby's own
   space. */
f32 func_003C50E8(s32 moby, s32 vec, s32 matrix) {
    f32 local[4];
    func_003C5060(moby, local, vec, matrix);
    return local[2];
}
/* localdecomp:end func_003C50E8 */

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3BFBA8;
typedef int Q_3BFBA8 __attribute__((mode(TI)));
extern f32 D_001D5C00;
extern void func_0038CE20(f32 *, void *, f32);
/* localdecomp:start func_003C5110 */
/* Writes the unit horizontal direction from pos towards the vertical axis through D_001D5C00,
   reversed when up is zero. This is the up or down direction for gravity around an axis. Same
   code as boot_elf's func_003C54C8. */
void func_003C5110(void *pos, f32 *out, s32 up) {
    Q_3BFBA8 axis_point, position, toward;
    __asm__("lqc2 %0, %1" : "=j"(axis_point) : "m"(D_001D5C00));
    __asm__("lqc2 %0, %1" : "=j"(position) : "m"(*(V4_3BFBA8 *)pos));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(toward) : "j"(axis_point), "j"(position));
    __asm__("sqc2 %1, %0" : "=m"(*(V4_3BFBA8 *)out) : "j"(toward));
    out[2] = 0;
    ((void (*)(void *, f32))func_0038CF68)(out, 1.0f);
    if (up == 0) {
        func_0038CE20(out, out, -1.0f);
    }
}
/* localdecomp:end func_003C5110 */
