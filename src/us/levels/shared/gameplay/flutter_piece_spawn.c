#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/moby_types.h"

/* localdecomp:start func_L01_00300250 */


extern s32 flutter_piece_lifetime_frames_us;
extern f32 flutter_piece_scale_factor_us;
__asm__(".extern D_L01_001DC498, 4");
__asm__(".extern D_L01_001DC494, 4");

extern u8 *moby_spawn_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 rand_angle_us(void);
extern s32 rand_int_us(s32, s32);
extern s32 random_next_us(void);
extern void vec_scale_us(void *, void *, f32);
extern void moby_update_bounds_us(u8 *);
extern void moby_set_colour(u8 *, s32, s32, s32);

/* Spawns a small yellow piece (class 0x1AC) a little above pos, thrown along vel, with random
   tilt, spin and lifetime. Returns it, or 0 when no moby is free. The first argument is not read.
   */
FlutterSpawnMoby *flutter_piece_spawn_us(s32 unused, vu0_q *pos, f32 *vel) {
    FlutterSpawnMoby *obj;
    FlutterSpawnVars *st;

    obj = (FlutterSpawnMoby *)moby_spawn_us(0x1AC, 0x80);
    if (obj != 0) {
        obj->update_dist = 0x40;
        obj->draw_dist = 0x20;
        obj->in_view = 1;
        obj->mode_flags |= 0x1000;
        obj->state = 0;
        obj->class_byte = 0;
        *(vu0_q *)&obj->x = *pos;
        st = obj->pvar;
        obj->z += rand_range_us(0.2f, 0.7f);
        obj->x += vel[0] * 3.0f;
        obj->y += vel[1] * 3.0f;
        *(vu0_q *)st = *(vu0_q *)vel;
        obj->unk_F4 = rand_range_signed_us(DEG_TO_RAD(10.0f), DEG_TO_RAD(30.0f));
        obj->unk_F0 = rand_range_us(DEG_TO_RAD(10.0f), DEG_TO_RAD(45.0f));
        st->unk_2C = rand_range_us(200.0f, 370.0f) * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
        st->unk_24 = -1;
        if (random_next_us() & 1) {
            st->unk_24 = 1;
            obj->unk_F4 = -obj->unk_F4;
        }
        obj->angle = rand_angle_us();
        st->unk_28 = -(rand_range_us(200.0f, 550.0f) * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
        st->angle = rand_angle_us();
        st->angle2 = rand_angle_us();
        st->unk_1C = rand_int_us((s32)((f32)flutter_piece_lifetime_frames_us * 0.7f), (s32)((f32)flutter_piece_lifetime_frames_us * 1.2f));
        obj->scale = obj->scale * flutter_piece_scale_factor_us;
        st->unk_20 = rand_range_us(-1.2f, -0.4f) * NTSC_FRAME_TIME;
        vec_scale_us(obj->unk_D0, obj->unk_D0, 0.5f);
        moby_update_bounds_us((u8 *)obj);
        moby_set_colour((u8 *)obj, 0x90, 0x90, 0);
    }
    return obj;
}
/* localdecomp:end func_L01_00300250 */
