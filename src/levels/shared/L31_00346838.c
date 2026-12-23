#include "common.h"
#include "vu0.h"

/* declared by functions of L31_00346798.c, which this file was cut from */
extern s32 func_L31_00346838(void *, void *, vu0_v4 *, s32, f32, f32);

/* localdecomp:start func_L31_00346838 */
#include "vu0.h"

extern s32 func_L31_00346838(void *, void *, vu0_v4 *, s32, f32, f32);

typedef struct {
    u8 pad[0x18];
    s32 x18;
} G_001E9180;
__asm__(".extern D_L31_001DCFCC, 4");
__asm__(".extern D_L31_001DCFD0, 4");
extern f32 D_L31_001DCFCC;
extern f32 D_L31_001DCFD0;
extern G_001E9180 D_L31_001E9180;
extern vu0_v4 D_L31_001E91A0;
extern void func_0038CF68(void *, void *, f32);
extern int func_003D3CB0(void *, void *, int, void *, int);
extern s32 func_L30_003445B8(s32);
extern void func_L30_00343830(s32, void *, void *, f32);
extern f32 func_0038CF00(void *, void *);

/* Casts a ray from h above the position along dir for len (plus a margin). On a hit that is
   closer than len, or when force is set, moves the position so the ray origin ends len short of
   the hit. Returns 1 if the ray hit. */
s32 func_L31_00346838(void *moby, void *pos_ptr, vu0_v4 *dir, s32 force, f32 length, f32 height) {
    vu0_v4 origin;
    vu0_v4 end;
    vu0_v4 delta;
    vu0_v4 adjusted;
    vu0_v4 *pos = pos_ptr;

    *(vu0_q *)&origin = *(vu0_q *)pos;
    origin.z += height;
    func_0038CF68(&delta, dir, length + D_L31_001DCFCC);
    vec_add_ab(&end, &origin, &delta);
    if (func_003D3CB0(&origin, &end, 2, moby, 0)) {
        if (D_L31_001E9180.x18 != 0 && func_L30_003445B8(D_L31_001E9180.x18)) {
            func_L30_00343830(D_L31_001E9180.x18, &adjusted, &origin, length + D_L31_001DCFD0);
        }
        if (func_0038CF00(&origin, &D_L31_001E91A0) < length || force != 0) {
            vec_sub_ab(&delta, &origin, &D_L31_001E91A0);
            func_0038CF68(&delta, &delta, length);
            vec_add_ba(&origin, &D_L31_001E91A0, &delta);
            *(vu0_q *)pos = *(vu0_q *)&origin;
            pos->z -= height;
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L31_00346838 */
