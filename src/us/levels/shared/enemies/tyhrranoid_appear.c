#include "common.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L13_003AF8C0 (src/levels/shared/L13_003AF7F0.c): 0.02 -> 0.0166667 */
/* localdecomp:start func_L13_003ADAD8 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) W4_003AF8C0;
typedef struct { char p0[0x10]; s32 f10; char p1[0x10]; f32 f24; char p2[0x1c]; u16 f44; } TyhrranoidClassView;
typedef struct DormantTyhrranoidMoby {
    char p0[0x23];
    u8 b23;
    TyhrranoidClassView *f24;
    char p28[4];
    f32 f2c;
    char p30[4];
    u16 f34;
    char p36[0x32];
    struct DormantTyhrranoidVars *f68;
    char p6c[0x2c];
    s32 f98;
} DormantTyhrranoidMoby;
typedef struct { char p0[0x10]; W4_003AF8C0 f10; char p1[0xa0]; W4_003AF8C0 fC0; char p2[0x20]; W4_003AF8C0 fF0; } R_003AF8C0;
typedef struct DormantTyhrranoidVars {
    char p0[0x200];
    f32 f200;
    char p1[0x3D8 - 0x204];
    s32 f3D8;
    f32 f3DC;
} DormantTyhrranoidVars;

extern f32 tyhrranoid_appear_forward_speed_us;
__asm__(".extern D_L13_001DE720, 4");
extern f32 tyhrranoid_appear_start_scale_us;
__asm__(".extern D_L13_001DE724, 4");
extern f32 D_L13_001DE72C;
__asm__(".extern D_L13_001DE72C, 4");
extern void func_00388BD0(void *, void *);
extern void func_003886E8(void *, void *, f32);
extern void moby_set_state(void *, s32, s32);

void tyhrranoid_appear(DormantTyhrranoidMoby *a0, W4_003AF8C0 *a1, f32 f, s32 a2) {
    W4_003AF8C0 v;
    DormantTyhrranoidVars *p;

    qzero(&v);
    p = (DormantTyhrranoidVars *)a0->f68;
    v.z = f;
    ((R_003AF8C0 *)a0)->f10 = *a1;
    ((R_003AF8C0 *)a0)->fF0 = v;
    func_00388BD0((char *)a0 + 0xC0, &v);
    a0->f34 = (a0->f34 & 0xFFBE);
    a0->f34 |= a0->f24->f44 & 0x1000;
    a0->f98 = a0->f24->f10;
    p->f3DC = tyhrranoid_appear_start_scale_us;
    a0->f2c = a0->f24->f24 * p->f3DC;
    p->f3D8 = a2;
    func_003886E8((char *)p + 0x1F0, (char *)a0 + 0xC0, tyhrranoid_appear_forward_speed_us * 0.0166666675f);
    p->f200 = tyhrranoid_appear_forward_speed_us * 0.0166666675f;
    a0->b23 = (s32)(D_L13_001DE72C * 0.0166666675f * 127.0f);
    a0->f34 |= 0x2800;
    moby_set_state(a0, 0x26, 0);
}
/* localdecomp:end func_L13_003ADAD8 */
