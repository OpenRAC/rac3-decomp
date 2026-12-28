#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L39_0055EE28 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x1F8];
    f32 unk_1F8[1];
} T_0055F8D8;
__asm__(".extern D_L39_0024B4F0, 4");
__asm__(".extern D_L39_0024B50C_0055EE28, 4");
__asm__(".extern D_L39_0024B510_0055EE28, 4");
extern f32 D_L39_0024B4F0;
extern f32 D_L39_0024B50C_0055EE28;
extern f32 D_L39_0024B510_0055EE28;
extern T_0055F8D8 D_L39_00352A40;
extern void moby_point_position_us(u8 *, s32, f32 *);
extern s32 moby_get_guber(void *);
extern f32 vec_distance_squared(void *, void *);
extern f32 vec_distance_us(void *, void *);
extern void vec_scale_us(f32 *, void *, f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 vec_length_xy_us(void *);

/* Computes the turret's aim yaw and pitch towards its target, leading a moving hero by his
   velocity scaled by distance over shot speed; turrets with pvars +0x230 set (probably the
   anti-vehicle ones) have their pitch clamped. */
void node_turret_aim_us(void *a0, struct NodeTurretAimRecord *a1) {
    NodeTurretAimView v;
    NodeTurretAimView pos;
    NodeTurretAimView d;
    NodeTurretAimView q;
    u8 *r;
    u8 *m;
    f32 dist;
    f32 off;
    f32 len;
    s32 i;

    m = 0;
    q.x = ((vu0_v4 *) a1->moby)->x * 0.0009765625f;
    q.y = ((vu0_v4 *) a1->moby)->y * 0.0009765625f;
    q.z = ((vu0_v4 *) a1->moby)->z * 0.0009765625f;
    q.w = 0;
    moby_point_position_us(a0, 2, &v.x);
    pos = q;
    r = (u8 *)moby_get_guber((void *)a1->moby);
    if (r != 0 && (r[3] & 0xF) == 0) {
        m = r;
    }
    if (m != 0) {
        dist = 23.0f;
        if (vec_distance_squared(&q, &v) < 4.0f) {
            dist = 15.0f;
        }
        dist = dist + dist * a1->unk_218;
        i = a1->unk_22C;
        if (i >= 0) {
            off = D_L39_00352A40.unk_1F8[i];
        } else {
            off = 0.0f;
        }
        len = vec_distance_us(&q, &v);
        vec_scale_us(&d.x, m + 0x140, len / (dist * NTSC_FRAME_TIME));
        vec_scale_us(&d.x, &d, off);
        vec_add_ab(&pos, &pos, &d);
    }
    vec_sub_ab(&d, &pos, &v);
    a1->angle = angle_add_us(fast_atan2_us(d.x, d.y), D_L39_0024B4F0 * DEG_TO_RAD(1.0f));
    a1->unk_214 = -fast_atan2_us(vec_length_xy_us(&d), d.z);
    if (a1->unk_230 != 0) {
        if (D_L39_0024B510_0055EE28 < a1->unk_214) {
            a1->unk_214 = D_L39_0024B510_0055EE28;
        }
        if (a1->unk_214 < D_L39_0024B50C_0055EE28) {
            a1->unk_214 = D_L39_0024B50C_0055EE28;
        }
    }
}
/* localdecomp:end func_L39_0055EE28 */
