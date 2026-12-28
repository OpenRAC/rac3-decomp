#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_41.h"
#include "names/us/levels/shared.h"
#include "structs/shared_effects_records.h"
#include "common.h"
#include "vu0.h"
#include "structs/particle.h"
extern s32 *local_player_count_ptr_us;
extern s32 sphere_in_view_mp(void *, s32, f32);


/* localdecomp:start func_L41_0041B230 */
extern f32 camera_shake_record_l41_us[];
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern struct Particle *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern s32 rand_int_mp_us(s32, s32);
extern f32 rand_range_mp_us(f32, f32);
extern f32 rand_range_signed_mp_us(f32, f32);

/* When pos is in view, emits count smoke particles (a third as many with 3 or more players)
   scattered around it, with random speed and direction within 90 degrees of the heading towards
   `camera_shake_record_l41` (probably the camera). color is passed to particle_spawn_smoke and
   scale sets spread, speed and size. */
void smoke_plume_emit_us(f32 *pos, s32 count, u32 grow_max, f32 scale) {
    vu0_v4 probe;
    vu0_v4 p2;
    vu0_v4 dir;
    s32 sign = 1;
    s32 i;
    f32 ang;
    f32 r;
    f32 a;
    f32 b;
    struct Particle *p;
    SmokeData *q;
    *(vu0_q *)&probe = *(vu0_q *)pos;
    probe.w = 5.0f;
    if (sphere_in_view_mp(&probe, 0, 128.0f) != -1) {
        ang = fast_atan2_us(camera_shake_record_l41_us[0] - pos[0], camera_shake_record_l41_us[1] - pos[1]);
        if (!(*local_player_count_ptr_us < 3)) {
            count /= 3;
        }
        for (i = 0; i < count; i++) {
            sign = -sign;
            p2.x = pos[0] + rand_range_signed_mp_us(0.0f, 1.0f) * scale;
            p2.y = pos[1] + rand_range_signed_mp_us(0.0f, 1.0f) * scale;
            p2.z = pos[2] + rand_range_signed_mp_us(0.0f, 1.0f) * scale;
            r = rand_range_mp_us(NTSC_FRAME_TIME, 0.0333333351f) * scale;
            a = rand_range_signed_mp_us(0.0f, DEG_TO_RAD(80.0f));
            b = angle_add_us(ang, rand_range_signed_mp_us(0.0f, DEG_TO_RAD(90.0f)));
            dir_from_angles_us(&dir, r, b, a);
            p = particle_spawn_smoke_us(&p2, 0.0f, 1.0f, 1.05f, scale * 1.5f * 210000.0f, sign, &dir, grow_max, 0);
            if (p != 0) {
                q = &p->data.smoke;
                p->timer = (rand_int_mp_us(40, 70));
                p->draw_range = 0x44;
                q->state = 3;
                q->drift.w = (f32)((rand_int_mp_us(1, 10)));
                q->alpha = 0x40;
                p->blend = 0x44;
                q->fade_frames = p->timer;
            }
        }
    }
}
/* localdecomp:end func_L41_0041B230 */
