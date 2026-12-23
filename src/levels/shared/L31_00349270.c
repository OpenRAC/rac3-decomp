#include "common.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
} Vec_00349D18;
typedef struct {
    u8 pad[0x68];
    Vec_00349D18 *w68;
} Obj_00349D18;

/* localdecomp:start func_L31_00349270 */
extern u8 *D_L31_001DF880;
extern void func_L30_0034CCD0(u8 *, f32 *, f32 *, f32 *, f32 *);
extern f32 func_0038D098(f32);
extern f32 func_003824E0(f32, f32);
extern f32 func_003C4088(f32, f32, f32);

/* Returns the x the enemy should patrol to next: a random point between it and the left or right
   side of its cuboid, chosen by which way it faces (its own x if it has no cuboid). */
f32 func_L31_00349270(u8 *moby) {
    s32 cuboid = *(s32 *)(*(u8 **)(moby + 0x68) + 0xC0);
    f32 bounds[4];
    f32 edge_x;
    f32 t;

    if (cuboid == -1) {
        return *(f32 *)(moby + 0x10);
    }
    func_L30_0034CCD0(D_L31_001DF880 + cuboid * 0x80, &bounds[0], &bounds[1], &bounds[2], &bounds[3]);
    if (func_0038D098(*(f32 *)(moby + 0xF8)) < 0.0f) {
        edge_x = bounds[0];
        t = func_003824E0(0.2f, 0.4f);
        return func_003C4088(edge_x, *(f32 *)(moby + 0x10), t);
    } else {
        edge_x = bounds[1];
        t = func_003824E0(0.6f, 0.8f);
        return func_003C4088(*(f32 *)(moby + 0x10), edge_x, t);
    }
}
/* localdecomp:end func_L31_00349270 */
