#include "common.h"

/* localdecomp:start func_L39_005517C8 */
#include "vu0.h"
typedef int Q_5517C8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_5517C8;
typedef struct {
    V4_5517C8 out;
    V4_5517C8 pos;
    f32 angle;
    f32 len;
    u8 pad28[8];
} Rec_5517C8;

extern void func_0038CE20(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_003C4840(f32 *q, void *axis, f32 angle);
extern void func_0038D850(void *out, void *a, void *b);

/* Places one trail point's offset position: the recorded position plus its radius, straight up
   for the first point or a near-zero angle, else sideways from the segment to the previous point
   and turned by the angle. Sets the width in w to 0.15. */
void func_L39_005517C8(u8 *trail, s32 index) {
    Rec_5517C8 *rec = (Rec_5517C8 *)trail;
    V4_5517C8 world_up;
    V4_5517C8 offset;
    V4_5517C8 segment;
    V4_5517C8 axis;

    *(Q_5517C8 *)&world_up = 0;
    world_up.z = 1.0f;
    if ((f32)index == 0.0f || __builtin_fabsf(rec[index].angle) < 0.00001f) {
        func_0038CE20(&offset, &world_up, rec[index].len);
    } else {
        vec_sub_ba(&segment, &rec[index].pos, &rec[index - 1].pos);
        func_0038CF68(&axis, &segment, 1.0f);
        func_003C4840((f32 *)&axis, &axis, rec[index].angle);
        func_0038D850(&offset, &world_up, &axis);
        func_0038CE20(&offset, &offset, rec[index].len);
    }
    vec_add_ba(&rec[index].out, &rec[index].pos, &offset);
    rec[index].out.w = 0.15f;
}
/* localdecomp:end func_L39_005517C8 */
