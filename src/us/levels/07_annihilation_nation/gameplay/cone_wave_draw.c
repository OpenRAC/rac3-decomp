#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
extern f32 rand_range_us(f32, f32);
#include "vu0.h"
#include "vu0.h"
#include "structs/gameplay_types.h"
extern f32 angle_wrap_us(f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void dir_from_angles_us(void *, f32, f32, f32);


/* localdecomp:start func_L07_003101E8 */
#include "vu0.h"
typedef struct {
    f32 w[0x1C];
    f32 unk_70;
    s32 unk_74;
    f32 unk_78;
    u8 unk_7C;
} S_00310558;

extern s32 annihilation_frame_counter_us;
extern f32 fast_fmod(f32, f32);
extern void matrix_from_angles_us(void *, void *);
extern long fx_tex0_us(s32);
extern void fx_quad_draw_us(void *, void *, s32);
extern s32 colour_lerp_us(s32, s32, f32);

/* Draw callback of the cone wave: draws a curved sheet of 5 by 10 quads at the wave's radius with
   a scrolling texture, fading with the fade timer, then three jittering lines of 28 segments
   along the arc. */
void cone_wave_draw_us(struct Moby *moby) {
    ConeWaveDrawView q;
    vu0_v4 mtx[4];
    vu0_v4 rot;
    struct ConeWaveVars *s;
    f32 r;
    f32 scroll;
    f32 p0, p1;
    f32 y0, y1;
    f32 amp;
    f32 a;
    f32 lat0, lat1, lat, tilt, prevLat, prevTilt;
    s32 c0, c1;
    s32 i, j, k, m;

    if (moby == 0 || moby->state == 0xFE || moby->state == 0xFD || moby->oclass != 0xABE) {
        return;
    }
    s = moby->pvar;
    r = s->unk_70 * s->unk_78;
    scroll = fast_fmod((f32)annihilation_frame_counter_us, 30.0f) / 30.0f;
    rot = moby->rotation;
    rot.x = 0.0f;
    matrix_from_angles_us(mtx, &rot);
    mtx[3] = moby->position;
    q.tex0 = fx_tex0_us(0x15);
    q.unk_80 = 0xFF9000000260L;
    q.unk_88 = 0x8000000048L;
    q.unk_70 = 0;
    for (i = 0; i < 5; i++) {
        p0 = (f32)i * DEG_TO_RAD(4.0f) / 5.0f - DEG_TO_RAD(2.0f);
        p1 = (f32)(i + 1) * DEG_TO_RAD(4.0f) / 5.0f - DEG_TO_RAD(2.0f);
        for (j = 0; j < 10; j++) {
            y0 = angle_wrap_us((f32)j * DEG_TO_RAD(80.0f) / 10.0f) - DEG_TO_RAD(40.0f);
            y1 = angle_wrap_us((f32)(j + 1) * DEG_TO_RAD(80.0f) / 10.0f) - DEG_TO_RAD(40.0f);
            q.uv[0] = scroll + (fast_cos_us(y0) + 1.0f) * 0.5f;
            q.uv[2] = scroll + (fast_cos_us(y1) + 1.0f) * 0.5f;
            q.uv[4] = scroll + (fast_cos_us(y0) + 1.0f) * 0.5f;
            q.uv[6] = scroll + (fast_cos_us(y1) + 1.0f) * 0.5f;
            q.uv[1] = (fast_sin_us(p0) + 1.0f) * 0.5f;
            q.uv[3] = (fast_sin_us(p0) + 1.0f) * 0.5f;
            q.uv[5] = (fast_sin_us(p1) + 1.0f) * 0.5f;
            q.uv[7] = (fast_sin_us(p1) + 1.0f) * 0.5f;
            if (s->timer != 0) {
                amp = (f32)s->timer / 15.0f * 64.0f;
            } else {
                amp = 64.0f;
            }
            c0 = (s32)(amp * fast_sin_us((f32)i * DEG_TO_RAD(180.0f) / 5.0f));
            c1 = (s32)(amp * fast_sin_us((f32)(i + 1) * DEG_TO_RAD(180.0f) / 5.0f));
            q.col[0] = j != 0 ? (c0 << 24) | 0xA06060 : 0xA06060;
            q.col[1] = j != 9 ? (c0 << 24) | 0xA06060 : 0xA06060;
            q.col[2] = j != 0 ? (c1 << 24) | 0xA06060 : 0xA06060;
            q.col[3] = j != 9 ? (c1 << 24) | 0xA06060 : 0xA06060;
            dir_from_angles_us(&q.m[0], r, y0, p0);
            dir_from_angles_us(&q.m[1], r, y1, p0);
            dir_from_angles_us(&q.m[2], r, y0, p1);
            dir_from_angles_us(&q.m[3], r, y1, p1);
            q.m[0].w = 1.0f;
            q.m[1].w = 1.0f;
            q.m[2].w = 1.0f;
            q.m[3].w = 1.0f;
            fx_quad_draw_us(&q, mtx, 0);
        }
    }
    q.tex0 = fx_tex0_us(0xE);
    for (k = 0; k < 3; k++) {
        prevTilt = prevLat = 0.0f;
        for (m = 0; m < 28; m++) {
            lat0 = angle_wrap_us((f32)m * DEG_TO_RAD(80.0f) / 28.0f) - DEG_TO_RAD(40.0f);
            lat1 = angle_wrap_us((f32)(m + 1) * DEG_TO_RAD(80.0f) / 28.0f) - DEG_TO_RAD(40.0f);
            lat = rand_range_us(lat0, lat1);
            if (m == 0) {
                prevLat = lat0;
            } else if (m == 27) {
                lat = lat1;
            }
            q.uv[1] = 0.0f;
            q.uv[3] = 0.0f;
            q.uv[5] = 1.0f;
            q.uv[2] = (f32)(m + 1) / 28.0f;
            q.uv[0] = (f32)m / 28.0f;
            q.uv[7] = 1.0f;
            q.uv[4] = (f32)m / 28.0f;
            q.uv[6] = (f32)(m + 1) / 28.0f;
            if (s->timer != 0) {
                a = q.uv[5] - (f32)s->timer / 15.0f;
            } else {
                a = q.uv[1];
            }
            if (a < 0.0f) {
                a = 0.0f;
            }
            q.col[0] = q.col[1] = q.col[2] = q.col[3] = colour_lerp_us(0x7FC04070, 0xFF0000, a);
            tilt = ((S_00310558 *)s)->w[m] * DEG_TO_RAD(1.0f) * rand_range_us(-1.0f, 1.0f) * s->unk_78 * 3.0f;
            if (DEG_TO_RAD(1.6f) < tilt) {
                tilt = DEG_TO_RAD(1.6f);
            }
            if (tilt < -DEG_TO_RAD(1.6f)) {
                tilt = -DEG_TO_RAD(1.6f);
            }
            if (m == 0) {
                prevTilt = 0.0f;
            }
            dir_from_angles_us(&q.m[0], r, prevLat, prevTilt);
            dir_from_angles_us(&q.m[1], r, lat, tilt);
            dir_from_angles_us(&q.m[2], r, prevLat, prevTilt);
            dir_from_angles_us(&q.m[3], r, lat, tilt);
            prevTilt = tilt;
            prevLat = lat;
            q.m[2].z -= 0.15f;
            q.m[3].z -= 0.15f;
            q.m[0].w = 1.0f;
            q.m[1].w = 1.0f;
            q.m[2].w = 1.0f;
            q.m[3].w = 1.0f;
            fx_quad_draw_us(&q, mtx, 0);
        }
    }
}
/* localdecomp:end func_L07_003101E8 */
