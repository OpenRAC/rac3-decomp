#include "common.h"

typedef struct { u8 p0[0x20]; u8 b20; u8 p21[0x47]; void *w68; } M_3D5548;
typedef struct {
    void (*fn0)(void *);
} Iface;
typedef struct {
    char pad0[0x30];
    int timer;
    char pad34[0x3E - 0x34];
    unsigned char b62;
    char pad3F[0x40 - 0x3F];
    float f64;
} Vars;
typedef struct {
    char pad0[0x30];
    unsigned char b48;
    char pad31[0x32 - 0x31];
    short h50;
} Obj;

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L12_003D4B18.c, which this file was cut from */
extern void func_L01_004450F0(Obj *, int, int);

/* localdecomp:start func_L12_003D5A50 */
#include "vu0.h"

/* func_L12_003D5A50 log:
   - first draft: 100 diff (missing func_0038CF68 prototype), then 12 diff.
   - idx/array pointer taken before the 1.0f store; .extern 4 on the .lit flags (they go through $gp).
   - the three 0.0f stores through a float temporary in the order EC, DC, CC give retail's swc1 order.
   - else-branch stores 0x34 then 0x30; 26 deg constant 0.45378560f.
   - last 6 diff: the 0x2700($gp) load scheduled after the v+0x34 store; D_L12_001DEFB0/DEFC8 are
     tunables in the level's .lit (read-only), declared const: MATCH.
*/

typedef struct {
    u8 p0[0x20];
    f32 f20;
    s32 i24;
    s32 i28;
    s32 i2C;
    u8 p30[0x380 - 0x30];
    vu0_v4 v380;
    u8 p390[0x460 - 0x390];
} E_003D5A50;

extern s32 D_001D52F0;
__asm__(".extern D_001D52F0, 16");
extern E_003D5A50 D_L12_001E2780[];
extern const s32 D_L12_001DEFB0;
__asm__(".extern D_L12_001DEFB0, 4");
extern const s32 D_L12_001DEFC8;
__asm__(".extern D_L12_001DEFC8, 4");
extern void func_003A52A0(s32, s32, void *);
extern void func_003CD250(void *);
extern void func_003C5180(void *, void *, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern s32 func_0038DC20(void *, f32);
extern f32 func_L01_0040E548(void *, void *);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038D0C8(f32);
extern void func_L12_003D5D08(void *, void *);

/* Starts the rocket's explosion: hides it, sets state 4, plays a sound, frees the trail, turns
   it to face the camera and shakes the view or flags a screen flash when the blast is on screen
   and close. Then spawns the explosion particles. */
void func_L12_003D5A50(u8 *moby, u8 *pvars) {
    vu0_v4 to_camera;
    vu0_v4 up;
    vu0_v4 sphere;
    vu0_v4 to_blast;
    E_003D5A50 *camera;

    moby[0x31] = 0;
    moby[0x30] = 0xFF;
    *(u16 *)(moby + 0x34) |= 1;
    func_L01_004450F0((Obj *)moby, 4, -1);
    func_003A52A0(1, 0, moby);
    if (*(void **)(pvars + 0x2C) != 0) {
        func_003CD250(*(void **)(pvars + 0x2C));
        *(void **)(pvars + 0x2C) = 0;
    }
    camera = &D_L12_001E2780[D_001D52F0];
    *(f32 *)(moby + 0x1C) = 1.0f;
    vec_sub_ba(&to_camera, camera, moby + 0x10);
    func_0038CF68(&to_camera, &to_camera, 1.0f);
    func_003C5180(moby + 0x10, &up, 1);
    *(u128_t *)(moby + 0xC0) = *(u128_t *)&to_camera;
    func_0038CE90(moby + 0xD0, moby + 0xC0, &up);
    func_0038CF68(moby + 0xD0, moby + 0xD0, 1.0f);
    func_0038CE90(moby + 0xE0, moby + 0xD0, moby + 0xC0);
    {
        f32 z = 0.0f;
        *(f32 *)(moby + 0xEC) = z;
        *(f32 *)(moby + 0xDC) = z;
        *(f32 *)(moby + 0xCC) = z;
    }
    *(s32 *)(pvars + 0x24) = 42;
    *(u128_t *)&sphere = *(u128_t *)(moby + 0x10);
    sphere.w = 5.25f;
    if (func_0038DC20(&sphere, 128.0f) == 1) {
        *(s32 *)(pvars + 0x34) = 8;
        if (D_L12_001DEFB0 != 0) {
            if (func_L01_0040E548(moby + 0x10, &D_L12_001E2780[D_001D52F0]) < 2304.0f) {
                D_L12_001E2780[0].i28 = 33;
                D_L12_001E2780[0].f20 = 0.075f;
                D_L12_001E2780[0].i2C = 0;
            }
        }
        if (D_L12_001DEFC8 != 0) {
            f32 a;
            vec_sub_ab(&to_blast, moby + 0x10, &D_L12_001E2780[D_001D52F0]);
            func_0038CF68(&to_blast, &to_blast, 1.0f);
            a = func_0038D0C8(func_0038CE68(&to_blast, &D_L12_001E2780[D_001D52F0].v380));
            *(s32 *)(pvars + 0x30) = 0;
            if (1.5707964f - a < 0.45378560f) {
                *(s32 *)(pvars + 0x30) = 1;
            }
        }
    } else {
        *(s32 *)(pvars + 0x34) = 0;
        *(s32 *)(pvars + 0x30) = 0;
    }
    func_L12_003D5D08(moby, &up);
}
/* localdecomp:end func_L12_003D5A50 */
