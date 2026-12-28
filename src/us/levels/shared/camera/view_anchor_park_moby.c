#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/levels_records.h"
#include "vu0.h"
#include "structs/globals_camera.h"

/*
 * NTSC-U version of `view_anchor_park_moby` in src/levels/shared/L01_00303E30.c: speed threshold
 * 0.0016666668f (0.1/60) for 0.002f (0.1/50).
 */
/* localdecomp:start func_L01_00303C18 */
extern struct CameraTransform camera_transform_us[];
extern f32 vec3_dot_us(void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern f32 vec_length_us(void *);
extern f32 angle_between_us(f32, f32);

/* Places the moby at the anchor of entry +0xBC in `camera_transform` (probably a per-view camera
   record), then either parks it at (15, 15, 15) or shifts it along that record's axis to the
   record's position; without an anchor it sits at (5, 5, 5). */
void view_anchor_park_moby_us(struct ClassL01_00303c18Record *m) {
    vu0_v4 d, p;
    struct CameraTransform *s = &camera_transform_us[m->camera_transform_index];
    f32 t;
    if (s->object) {
        *(vu0_q *)&m->unk_10 = *(vu0_q *)&s->object->unk_10[32];
        vec_sub_ba(&d, &m->unk_10, &s->position);
        t = vec3_dot_us(&d, s->frame + 0xE0);
        vec_scale_us(&p, s->frame + 0xE0, t);
        vec_sub_ab(&d, &d, &p);
        if (fabs_asm(t) < 2.5f) {
            if (vec_length_us(&d) < 0.1f || angle_between_us(s->unk_1A8, s->yaw) < DEG_TO_RAD(135.0f) || s->unk_260 < 0.0016666668f) {
                m->unk_10.z = 15.0f;
                m->unk_10.y = 15.0f;
                m->unk_10.x = 15.0f;
            } else {
                t = vec3_dot_us(&m->unk_10, s->frame + 0xE0);
                vec_scale_us(&p, s->frame + 0xE0, t);
                vec_sub_ba(&d, &m->unk_10, &p);
                t = vec3_dot_us(&s->position, s->frame + 0xE0);
                vec_scale_us(&p, s->frame + 0xE0, t);
                vec_add_ab(&m->unk_10, &d, &p);
            }
        }
    } else {
        m->unk_10.z = 5.0f;
        m->unk_10.y = 5.0f;
        m->unk_10.x = 5.0f;
    }
}
/* localdecomp:end func_L01_00303C18 */
