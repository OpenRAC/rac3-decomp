#include "common.h"

/* NTSC-U counterpart of func_L03_00411220 (src/levels/03_starship_phoenix/L03_00411220.c): the cutscene
 * frame thresholds are compared as stored, where PAL scales each one by (n * 5 + 2) / 6. */
/* localdecomp:start func_L03_0040E258 */
typedef struct { u8 p0[0x20]; void *f20; u8 p24[0xC]; s32 f30; } S_00411220;
typedef struct { u8 p0[0x30]; s32 f30; s32 f34; } S2_00411220;
typedef struct { u8 p0[4]; s32 f4; } R_00411220;
extern S_00411220 D_L03_002E5CE0;
extern S2_00411220 D_L03_001E6880;
extern f32 D_L03_001D6B64_0040E258;
extern u8 D_L03_001D6AD0;
extern u8 D_L03_001D6AC5;
extern u8 D_L03_001D6B90_0040E258;
extern u8 D_L03_001D6BA8_0040E258;
extern u8 D_L03_001D6BC0_0040E258;
extern u8 D_L03_001D6BD8_0040E258;
extern u8 D_L03_001D6BF0_0040E258;
extern u8 D_L03_001D6C08_0040E258;
extern u8 D_L03_001D6C20_0040E258;
extern R_00411220 D_L03_001D6B90_0040E258a;
__asm__(".extern D_L03_001D6B90_0040E258a, 16");
extern R_00411220 D_L03_001D6BA8_0040E258a;
__asm__(".extern D_L03_001D6BA8_0040E258a, 16");
extern R_00411220 D_L03_001D6BC0_0040E258a;
__asm__(".extern D_L03_001D6BC0_0040E258a, 16");
extern R_00411220 D_L03_001D6BD8_0040E258a;
__asm__(".extern D_L03_001D6BD8_0040E258a, 16");
extern R_00411220 D_L03_001D6BF0_0040E258a;
__asm__(".extern D_L03_001D6BF0_0040E258a, 16");
extern R_00411220 D_L03_001D6C08_0040E258a;
__asm__(".extern D_L03_001D6C08_0040E258a, 16");
extern s32 D_L03_001D6C38_0040E258;
extern u8 D_L03_001D6C50_0040E258;
extern s32 D_L03_001D6C68_0040E258;
extern s32 D_L03_001D6C78_0040E258;
extern s32 D_L03_002E5D30[];
extern s32 D_L03_002E5D90[];
extern s32 D_L03_002E5E00[];
extern s32 D_L03_002E5E70[];
extern s32 D_L03_002E5ED0[];
extern s32 D_L03_002E5F30[];
extern s32 D_L03_002E5F90[];
extern s32 D_001D545C;
__asm__(".extern D_001D545C, 16");
extern void func_L01_004203A8(void *, s32, s32, s32, s32, s32, s32);
extern void func_L03_0040DA90(void *, void *, void *, s32);

void func_L03_0040E258(void) {
    void *a;
    void *b;
    void *c;
    void *d;
    s32 e;
    s32 i;
    s32 t;
    s32 *r;

    D_L03_001D6B64_0040E258 = 1.0f;
    D_L03_002E5CE0.f20 = &D_L03_001D6AD0;
    D_L03_002E5CE0.f30 = 1;
    a = 0;
    c = 0;
    b = 0;
    d = 0;
    e = 0;
    D_L03_001D6AC5 = 0;
    if (D_001D545C == 3) {
        switch (D_L03_001E6880.f30) {
        case 0:
            t = D_L03_001E6880.f34;
            a = D_L03_002E5D30;
            if (t < D_L03_001D6B90_0040E258a.f4) b = &D_L03_001D6B90_0040E258;
            else if (t < D_L03_001D6BA8_0040E258a.f4) b = &D_L03_001D6BA8_0040E258;
            else if (t < D_L03_001D6BC0_0040E258a.f4) b = &D_L03_001D6BC0_0040E258;
            else if (t < D_L03_001D6BD8_0040E258a.f4) b = &D_L03_001D6BD8_0040E258;
            else if (t < D_L03_001D6BF0_0040E258a.f4) b = &D_L03_001D6BF0_0040E258;
            else if (t < D_L03_001D6C08_0040E258a.f4) b = &D_L03_001D6C08_0040E258;
            else b = &D_L03_001D6C20_0040E258;
            break;
        case 2:
            r = &D_L03_001D6C38_0040E258;
            if (D_L03_001E6880.f34 < *r) {
                D_L03_002E5CE0.f30 = 0;
                e = 1;
                for (i = 0; i < 4 && D_L03_001D6AC5 == 0; i++) {
                    if (D_L03_001E6880.f34 >= (&D_L03_001D6C68_0040E258)[i]) {
                        if (D_L03_001E6880.f34 <= (&D_L03_001D6C78_0040E258)[i]) {
                            D_L03_001D6AC5 = 1;
                        }
                    }
                }
                c = &D_L03_001D6C50_0040E258;
            } else {
                b = r;
            }
            if (D_L03_001E6880.f34 <= D_L03_002E5D90[21]) d = D_L03_002E5D90;
            else d = D_L03_002E5E00;
            break;
        case 12:
            if (D_L03_001E6880.f34 >= D_L03_002E5E70[14]) a = D_L03_002E5E70;
            break;
        case 13:
            if (D_L03_001E6880.f34 < D_L03_002E5ED0[15]) a = D_L03_002E5ED0;
            else a = D_L03_002E5F30;
            break;
        case 17:
            a = D_L03_002E5F90;
            break;
        }
    }
    if (a != 0) {
        func_L01_004203A8(a, (s32)b, (s32)c, e, 0, 1, 0);
    } else if (d != 0) {
        func_L03_0040DA90(d, b, c, e);
    }
}
/* localdecomp:end func_L03_0040E258 */
