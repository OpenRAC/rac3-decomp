#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/enemy.h"

#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/pad.h"
extern struct DamageRecord *moby_damage_record_us(void *);

/* localdecomp:start func_L24_0034E938 */
#include "vu0.h"
extern void copy_matrix_rows3_us(void *, void *);
extern void matrix_transpose_rotation_us(void *, void *);
extern s32 timer_tick_short_us(void *);
extern f32 vec_distance_us(void *, void *);
extern void moby_point_position_us(void *, s32, void *);
extern u8 *lock_on_target_find(f32 *, f32 *, f32, f32, f32);
extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern struct Pad *hero_pad_us;
extern u8 D_L24_001E2040_0034E938[];
extern f32 D_L24_001E2180_0034E938[];
extern vu0_q D_L24_001E2190_0034E938;
__asm__(".extern D_L24_001DD4DC_0034E938, 4");
__asm__(".extern D_L24_001DD4E0_0034E938, 4");
__asm__(".extern D_L24_001DD4E4_0034E938, 4");
extern f32 D_L24_001DD4DC_0034E938;
extern f32 D_L24_001DD4E0_0034E938;
extern f32 D_L24_001DD4E4_0034E938;

typedef struct {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ u8 unk_20;
} VehicleLockOnUpdateData;


/* Per-frame update of a targeting moby: drops a lost target, finds a new one near a point on the
 * moby, keeps its height offset, and draws a reticle marker on it with reticle_marker_add. */
void vehicle_lock_on_update_us(struct Moby *obj) {
    struct Vehicle2Vars *s;
    u8 *t;
    u8 *m;
    struct DamageRecord *r;
    u8 m1[0x30];
    u8 m2[0x40];
    f32 v[4];
    f32 p[4];
    f32 f;

    obj->collision = 0;
    s = obj->pvar;
    copy_matrix_rows3_us(m1, D_L24_001E2040_0034E938);
    matrix_transpose_rotation_us(m2, m1);
    if ((hero_pad_us->held & 0xC3) == 0) {
        if (timer_tick_short_us(&s->timer) != 0 || s->target == 0 || ((struct Moby *)s->target)->state == 0xFE
            || ((struct Moby *)s->target)->state == 0xFD || ((struct Moby *)s->target)->in_view == 0) {
            s->target = 0;
            s->target_height = 0.0f;
        }
        *(vu0_q *)v = D_L24_001E2190_0034E938;
        v[1] = 0.0f;
        moby_point_position_us(obj, 2, p);
        m = lock_on_target_find(p, v, D_L24_001DD4DC_0034E938, D_L24_001DD4E0_0034E938, D_L24_001DD4E4_0034E938);
        if ((m != 0 && s->target == 0) || s->target == 0 || ((struct Moby *)s->target)->state == 0xFE
            || ((struct Moby *)s->target)->state == 0xFD || ((struct Moby *)s->target)->in_view == 0) {
            s->target_height = 0.0f;
            s->timer = 0x14;
            s->target = m;
            r = moby_damage_record_us(m);
            if (r != 0) {
                s->target_height = r->aim_height;
            }
        }
        if (s->target != 0 && timer_tick_short_us(&s->vehicle_shell_fire_delay) != 0) {
            t = s->target;
            if (t == 0 || ((VehicleLockOnUpdateData *)t)->unk_20 == 0xFE || ((VehicleLockOnUpdateData *)t)->unk_20 == 0xFD) {
                s->target = 0;
                s->target_height = 0.0f;
            } else {
                f = vec_distance_us(D_L24_001E2180_0034E938, t + 0x10) / 150.0f;
                *(vu0_q *)v = *(vu0_q *)&((struct Moby *)s->target)->position;
                v[2] = v[2] + s->target_height;
                *(vu0_q *)&s->out_direction = *(vu0_q *)v;
                reticle_marker_add(0, obj, 0xFF0FFF0F, v, 0x23, -1, 4, fabs_asm(0.9f - f * 0.65f), 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
            }
        }
    }
    obj->collision = obj->pclass->collision;
}
/* localdecomp:end func_L24_0034E938 */
