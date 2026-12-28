#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby_types.h"

/* localdecomp:start func_L39_0051AC58 */


extern s32 D_001DF0BC_sda;
extern f32 D_001DF0B8_sda;
__asm__(".extern D_001DF0BC_sda, 4");
__asm__(".extern D_001DF0B8_sda, 4");

extern FlutterSpawnMoby *moby_spawn_us(s32, s32);
extern f32 rand_range_mp_us(f32, f32);
extern f32 rand_range_signed_mp_us(f32, f32);
extern f32 func_L39_005B25C8_0051AC58(void);
extern s32 rand_int_mp_us(s32, s32);
extern s32 mp_rand_us(void);
extern void vec_scale_us(void *, void *, f32);
extern void moby_update_bounds_us(void *);
extern void moby_set_colour(void *, s32, s32, s32);

/* Spawns a small moby (class 0x1AC) at pos, nudged along the velocity, with random tumble, spin and
 * colour values, then scales and updates it. Returns the moby. */
FlutterSpawnMoby *moby_1ac_piece_spawn_us(s32 unused, vu0_q *pos, f32 *vel) {
    FlutterSpawnMoby *obj;
    FlutterSpawnVars *st;

    obj = moby_spawn_us(0x1AC, 0x80);
    if (obj != 0) {
        obj->update_dist = 0x40;
        obj->draw_dist = 0x20;
        obj->in_view = 1;
        obj->mode_flags |= 0x1000;
        obj->state = 0;
        obj->class_byte = 0;
        *(vu0_q *)&obj->x = *pos;
        st = obj->pvar;
        obj->z += rand_range_mp_us(0.2f, 0.7f);
        obj->x += vel[0] * 3.0f;
        obj->y += vel[1] * 3.0f;
        *(vu0_q *)st = *(vu0_q *)vel;
        obj->unk_F4 = rand_range_signed_mp_us(DEG_TO_RAD(10.0f), DEG_TO_RAD(30.0f));
        obj->unk_F0 = rand_range_mp_us(DEG_TO_RAD(10.0f), DEG_TO_RAD(45.0f));
        st->unk_2C = rand_range_mp_us(200.0f, 370.0f) * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
        st->unk_24 = -1;
        if (mp_rand_us() & 1) {
            st->unk_24 = 1;
            obj->unk_F4 = -obj->unk_F4;
        }
        obj->angle = func_L39_005B25C8_0051AC58();
        st->unk_28 = -(rand_range_mp_us(200.0f, 550.0f) * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
        st->angle = func_L39_005B25C8_0051AC58();
        st->angle2 = func_L39_005B25C8_0051AC58();
        st->unk_1C = rand_int_mp_us((s32)((f32)D_001DF0BC_sda * 0.7f), (s32)((f32)D_001DF0BC_sda * 1.2f));
        obj->scale = obj->scale * D_001DF0B8_sda;
        st->unk_20 = rand_range_mp_us(-1.2f, -0.4f) * NTSC_FRAME_TIME;
        vec_scale_us(obj->unk_D0, obj->unk_D0, 0.5f);
        moby_update_bounds_us(obj);
        moby_set_colour(obj, 0x90, 0x90, 0);
    }
    return obj;
}
/* localdecomp:end func_L39_0051AC58 */
