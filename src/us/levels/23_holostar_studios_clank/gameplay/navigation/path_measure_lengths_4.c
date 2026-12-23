#include "common.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L23_003B8008 (src/levels/23_holostar_studios_clank/L23_003B7530.c) */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
typedef struct {
    s32 id;
    s32 x4;
    f32 x8;
    f32 xC;
    f32 x10;
    f32 x14;
    s32 x18;
    u8 pad1C[4];
    V4 x20;
    f32 x30;
    f32 x34;
    f32 x38;
} PathSliderVars;
typedef struct {
    u8 pad0[0x10];
    V4 pos;
    u8 x20;
    u8 pad21[0xB];
    f32 scale;
    u8 x30;
    u8 pad31[0x37];
    PathSliderVars *vars;
    u8 pad6C[0xF0 - 0x6C];
    f32 xF0;
    f32 xF4;
    f32 xF8;
} PathSliderMoby;
#include "vu0.h"
extern f32 func_00388978(f32);
#include "vu0.h"
extern f32 func_00388978(f32);
#include "vu0.h"
extern f32 path_total_length_holostar_us;
extern u8 *coll_hit_moby_holostar[];
void path_measure_lengths(s32);
void path_point_at_distance(void *out, s32 idx, f32 dist);
extern void moby_set_state(void *, s32, s32);
extern void func_003BEC60(f32 *, void *, f32, f32, f32, f32);
extern f32 func_00388A28(f32, f32);
extern f32 func_00389380(f32, f32);
extern void func_003886E8(void *, void *, f32);
extern s32 func_003CE740(void *, void *, s32, void *, void *);
extern s32 damage_queue_get(void *, s32, s32);
extern s32 moby_state_entered(u8 *);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern f32 rand_range_signed(f32, f32);
extern f32 func_0037E250(f32, f32);
extern s32 coll_sphere_push(void *a0, s32 a1, u8 *a2, f32 f12);
extern void func_0039FE80(s32, s32, void *);
extern s32 func_L01_0032FE90(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_003BD360(void *);

/* localdecomp:start func_L23_003B6610 */
#include "vu0.h"
extern f32 path_slider_flipped_scale_holostar_us;
__asm__(".extern D_L23_001DE55C, 4");
extern f32 path_slider_flipped_half_length_holostar_us;
__asm__(".extern D_L23_001DE560, 4");
extern f32 D_L23_001DE558_003B6610;
__asm__(".extern D_L23_001DE558_003B6610, 4");
extern f32 D_L23_001DE554_003B6610;
__asm__(".extern D_L23_001DE554_003B6610, 4");
extern f32 path_total_length_holostar_us;
extern u8 *coll_hit_moby_holostar[];
extern void path_measure_lengths(s32);
extern void path_point_at_distance(void *out, s32 idx, f32 dist);
extern void moby_set_state(void *, s32, s32);
extern void func_003BEC60(f32 *, void *, f32, f32, f32, f32);
extern f32 func_00388A28(f32, f32);
extern f32 func_00389380(f32, f32);
extern void func_003886E8(void *, void *, f32);
extern s32 func_003CE740(void *, void *, s32, void *, void *);
extern s32 damage_queue_get(void *, s32, s32);
extern s32 moby_state_entered(u8 *);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern f32 rand_range_signed(f32, f32);
extern f32 func_0037E250(f32, f32);
extern s32 coll_sphere_push(void *a0, s32 a1, u8 *a2, f32 f12);
extern void func_0039FE80(s32, s32, void *);
extern s32 func_L01_0032FE90(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_003BD360(void *);

/* Steps a moby that slides back and forth along a path: state 0 sets up its range and scale, state
 * 1 eases it between two ends, derives its position and heading from two path points, and checks
 * collision with coll_line. */
void path_slider_flipped_update_holostar_us(PathSliderMoby *m)
{
    PathSliderVars *v = m->vars;
    V4 a;
    V4 b;
    V4 d;
    V4 c;
    V4 f;
    V4 e;
    f32 z;

    if (m->x20 == 0) {
        path_measure_lengths(v->id);
        m->scale *= path_slider_flipped_scale_holostar_us;
        v->x18 = 0;
        v->x10 = v->x8;
        v->x8 += path_slider_flipped_half_length_holostar_us + 0.001f;
        v->xC += path_total_length_holostar_us - 0.001f - path_slider_flipped_half_length_holostar_us;
        m->x30 = 0xFE;
        moby_set_state(m, 1, -1);
        return;
    }
    if (m->x20 == 1) {
        if (v->x18 == 0) {
            func_003BEC60(&v->x10, &v->x14, v->xC, D_L23_001DE558_003B6610, D_L23_001DE558_003B6610, D_L23_001DE554_003B6610);
        } else {
            func_003BEC60(&v->x10, &v->x14, v->x8, D_L23_001DE558_003B6610, D_L23_001DE558_003B6610, D_L23_001DE554_003B6610);
        }
        path_point_at_distance(&a, v->id, v->x10 - path_slider_flipped_half_length_holostar_us);
        path_point_at_distance(&b, v->id, v->x10 + path_slider_flipped_half_length_holostar_us);
        m->xF8 = func_00389380(func_00388A28(b.x - a.x, b.y - a.y), v->x4 != 0 ? 0.0f : 3.1415927f);
        vec_add_ab(&m->pos, &a, &b);
        func_003886E8(&m->pos, &m->pos, 0.5f);
        if (v->x18 == 0 && fabs_asm(v->x10 - v->xC) < 0.01f) {
            v->x18 = 1;
        } else if (v->x18 == 1 && fabs_asm(v->x10 - v->x8) < 0.01f) {
            v->x18 = 0;
        }
        c = b;
        d = b;
        c.z += 1.0f;
        d.z = 0.01f;
        if (!(func_003CE740(&c, &d, 0, m, 0) != 0 && coll_hit_moby_holostar[0] != 0 &&
              (*(u16 *)(coll_hit_moby_holostar[0] + 0xAA) == 0x1C26 || *(u16 *)(coll_hit_moby_holostar[0] + 0xAA) == 0x1C27))) {
            e = a;
            f = a;
            e.z += 1.0f;
            f.z = 0.01f;
            if (!(func_003CE740(&e, &f, 0, m, 0) != 0 && coll_hit_moby_holostar[0] != 0 &&
                  (*(u16 *)(coll_hit_moby_holostar[0] + 0xAA) == 0x1C26 || *(u16 *)(coll_hit_moby_holostar[0] + 0xAA) == 0x1C27))) {
                moby_set_state(m, 2, -1);
            }
        }
        if (damage_queue_get(m, -1, 0) != 0) {
            moby_set_state(m, 3, -1);
        }
    } else if (m->x20 == 2) {
        if (moby_state_entered((u8 *)m) != 0) {
            v->x20.x = func_00388960(m->xF8) * v->x14;
            v->x20.y = func_00388978(m->xF8) * v->x14;
            v->x20.z = 0.0f;
            z = v->x20.z;
            v->x30 = rand_range_signed(z, 0.008726647f);
            v->x34 = func_0037E250(0.008726647f, 0.017453294f);
            v->x38 = rand_range_signed(z, 0.008726647f);
            if (v->x18 == 1) {
                v->x34 = -v->x34;
            }
        }
        v->x20.z += -0.0027777778f;
        vec_add_ba(&m->pos, &m->pos, &v->x20);
        m->xF0 = func_00389380(m->xF0, v->x30);
        m->xF4 = func_00389380(m->xF4, v->x34);
        m->xF8 = func_00389380(m->xF8, v->x38);
        if (coll_sphere_push(&m->pos, 0, (u8 *)m, path_slider_flipped_half_length_holostar_us) != 0) {
            moby_set_state(m, 3, -1);
        }
    } else if (m->x20 == 3) {
        func_0039FE80(0, 0, m);
        func_L01_0032FE90((u8 *)&m->pos, 1, 4, 10, 2, 10, 20, 4, path_slider_flipped_scale_holostar_us + path_slider_flipped_scale_holostar_us, 0.0f, 0.0f, 0.0f,
                          0, 1, 1, 0, 1, 0, 0, 0, 0x388EF7, 0x63F7, 0x70000000, 0x700020FF, 0x8FAF, 0x70303280,
                          0x7F004020, 0x280000FF, 0x3064FF, 0);
        func_003BD360(m);
    }
}
/* localdecomp:end func_L23_003B6610 */
