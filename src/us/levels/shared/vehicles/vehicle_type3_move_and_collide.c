#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/vehicles_types.h"
extern void vec_scale_us(void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);

/* localdecomp:start func_L39_00532038 */


extern struct CollResult coll_result_mp_us;
extern s32 net_host_client_index_us[];

extern f32 vec_length_us(void *);
extern f32 vec3_dot_us(void *, void *);
extern f32 coll_sphere_cast(void *, void *, f32, s32, void *);
extern s32 collision_hit_material_us(void);
extern void vehicle_guber_event_new(void *, u32, s32, s32);

/* Moves the vehicle as a sphere: sweeps along the velocity, slides off what it hits (destroying
   the vehicle on surface types 3, 11 and 13), then probes down to snap to the ground and set the
   airborne flag. Always returns 0. */
s32 vehicle_type3_move_and_collide_us(struct Moby *a0, VehicleType3MoveAndCollideVehicleType3Record *s, vu0_v4 *pos, vu0_v4 *vel, vu0_v4 *out, s32 *hit, f32 max,
                      f32 a, f32 b) {
    vu0_v4 start;
    vu0_v4 v10;
    vu0_v4 dir;
    vu0_v4 p;
    vu0_v4 q;
    vu0_v4 v50;
    vu0_v4 n;
    f32 len;
    f32 t;
    f32 c;
    f32 d;

    c = b * 0.5f + 0.05f;
    p = *pos;
    start = *pos;
    *hit = 0;
    p.z += a + b;
    len = vec_length_us(vel);
    if (len <= 0.0f) {
        dir = a0->matrix[1];
    } else {
        vec_scale_us(&dir, vel, 1.0f / len);
    }
    vec_add_ab(&q, &p, vel);
    t = coll_sphere_cast(&p, &q, b, 4, a0);
    if (t < 1.0f) {
        s32 k = collision_hit_material_us();
        if (coll_result_mp_us.moby == 0 || coll_result_mp_us.moby->oclass != 0x10C4) {
            if (k == 13 || k == 3 || k == 11) {
                if (s->unk_308 > 0.0f) {
                    s->unk_308 = 0.0f;
                    vehicle_guber_event_new(s, 0xFFFFFFFF, 6, net_host_client_index_us[0]);
                }
            }
        }
        if (t >= 0.0f) {
            vec_scale_us(&q, vel, t);
            vec_add_ab(&p, &p, &q);
            vec_scale_us(&n, &coll_result_mp_us.normal, 0.01f);
            vec_add_ab(&p, &p, &n);
        }
        *out = *(vu0_v4 *)&coll_result_mp_us.pos;
        if (coll_result_mp_us.normal.z < 0.5f) {
            coll_result_mp_us.normal.z = 0.0f;
            vec_set_length_us(&n, &coll_result_mp_us.normal, 1.0f);
        }
        d = vec3_dot_us(vel, &n);
        vec_scale_us(&v50, &n, d * -1.01f);
        vec_add_ab(vel, vel, &v50);
        len = vec_length_us(vel);
        if (max < len) {
            vec_scale_us(vel, vel, max / len);
        }
        vec_scale_us(&v10, vel, 1.0f - t);
        vec_add_ab(&q, &p, &v10);
        t = coll_sphere_cast(&p, &q, b, 4, a0);
        if (t < 1.0f) {
            if (t >= 0.0f) {
                vec_scale_us(&q, &v10, t);
                vec_add_ba(&p, &p, &q);
                vec_scale_us(&n, &coll_result_mp_us.normal, 0.01f);
                vec_add_ab(&p, &p, &n);
            }
        } else {
            p = q;
        }
    } else if (t >= 1.0f) {
        p = q;
    }
    q = p;
    *pos = p;
    q.z -= a + c;
    t = coll_sphere_cast(&p, &q, c, 4, a0);
    if (t < 1.0f) {
        s32 k = collision_hit_material_us();
        if (coll_result_mp_us.moby == 0 || coll_result_mp_us.moby->oclass != 0x10C4) {
            if (k == 13 || k == 3 || k == 11) {
                if (s->unk_308 > 0.0f) {
                    s->unk_308 = 0.0f;
                    vehicle_guber_event_new(s, 0xFFFFFFFF, 6, net_host_client_index_us[0]);
                }
            }
        }
        if (t >= 0.0f) {
            vec_sub_ba(&v10, &q, &p);
            vec_scale_us(&q, &v10, t);
            vec_add_ab(pos, &p, &q);
        }
        vec_set_length_us(&n, &coll_result_mp_us.normal, 1.0f);
        if (n.z > 0.5f) {
            s->unk_300 = 0;
        } else {
            s->unk_300 = 1;
        }
    } else {
        *pos = q;
        s->unk_300 = 1;
    }
    pos->z = pos->z + c - b;
    return 0;
}
/* localdecomp:end func_L39_00532038 */
