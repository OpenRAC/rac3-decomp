#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/globals_movie.h"

/* localdecomp:start func_L39_00644920 */
#include "vu0.h"

extern struct MpPlayerSettings mp_player_settings_us;
extern void func_0038CF68_00644920(void *, s32, f32);

/* Sets a view's mode (0, 1 or 2): updates its per-slot flag, clears two vectors and sets angle
 * limits and a scale for each mode (mode 1 also sets +-6 offsets). */
void hero_camera_set_mp_us(struct MpHero *o, s32 mode) {
    if (mode == 0) {
        mp_player_settings_us.time[o->player_index] = 0;
        qzero(&o->look_cam_offset);
        qzero(&o->unk_1270);
        o->look_eye_height = 1.15f;
        o->look_cam_flags |= 1;
        o->look_cam_limit_down = DEG_TO_RAD(89.0f);
        o->look_cam_limit_up = -DEG_TO_RAD(89.0f);
        o->look_cam_mode = 0;
        o->lockon_strafing = 0;
    } else {
        func_0038CF68_00644920(&o->look_cam_fwd_copy, (s32)o->own_camera + 0x380, 1.0f);
        qzero(&o->look_cam_offset);
        qzero(&o->unk_1270);
        o->look_cam_flags &= 0xFFFE;
        switch (mode) {
        case 2: {
            f32 p = DEG_TO_RAD(89.0f);
            f32 n = -DEG_TO_RAD(89.0f);
            f32 c = 1.15f;
            mp_player_settings_us.time[o->player_index] = mode;
            o->look_cam_mode = mode;
            o->look_cam_limit_down = p;
            o->look_cam_limit_up = n;
            o->look_eye_height = c;
            break;
        }
        case 1: {
            f32 a = -6.0f;
            f32 b = 6.0f;
            f32 c = DEG_TO_RAD(70.0f);
            f32 e = -DEG_TO_RAD(70.0f);
            f32 g = 2.0f;
            mp_player_settings_us.time[o->player_index] = mode;
            o->look_eye_height = g;
            o->look_cam_mode = mode;
            o->look_cam_offset.x = a;
            o->look_cam_offset_len = b;
            o->look_cam_limit_down = c;
            o->look_cam_limit_up = e;
            *(s32 *)&o->look_cam_offset.z = 0;
            break;
        }
        }
    }
}
/* localdecomp:end func_L39_00644920 */
