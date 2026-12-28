#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "structs/pad.h"
extern struct Pad *hero_pad_us;
extern s32 timer_tick_us(void *);
extern void func_0039BEC0_003C6C28(s32, s32, s32, s32, s32);
extern struct Hero hero_us;
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);


/* localdecomp:start func_L03_003C6C28 */
extern s32 D_L03_00242940[];
extern f32 D_L03_001DEF10;
extern f32 D_L03_001DEF14;
extern f32 D_L03_001DEF18;
extern void moby_point_local(void *, void *, f32, f32, f32);
extern f32 dist2_xy(void *, void *);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern void vec_random_direction_length(void *, f32, f32);
extern f32 vec_length_xy_us(void *);
extern s32 rand_below_us(s32);
extern s32 colour_lerp_us(s32, s32, f32);
extern u8 *particle_spawn_spin(void *, void *, f32, s32, s32, s32);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);
extern void phoenix_station_glints_update_us(struct Moby *o);

/* Updates a second usable station: near it a prompt (text 0x8BC) opens screen 5 (page 2). When
   that screen signals back, it sprays drifting colored particles around itself, 30 on the first
   frame and then 5 a frame until its 120-frame timer runs out. */
void phoenix_spray_station_update_us(struct Moby *a0) {
    struct Phoenix2Vars *m;
    vu0_v4 p;
    vu0_v4 r;
    vu0_v4 pos;
    s32 n;
    s32 i;
    f32 len;
    f32 x;
    f32 y;
    f32 f;
    s32 col;
    s32 c1;
    s32 c2;
    s32 k;
    f32 sz;

    m = a0->pvar;
    switch (a0->state) {
    case 0:
        moby_set_state(a0, 1, -1);
        break;
    case 1:
        moby_point_local(a0, &pos, D_L03_001DEF10, D_L03_001DEF14, D_L03_001DEF18);
        if (hero_us.body_kind == 0 && hero_us.guise_timer == 0 &&
            dist2_xy(&pos, &hero_us.pos) < 1.44f && hero_us.ground_frames != 0) {
            f = hero_us.rot.z;
            if (-3.1415927f < f && f < 0.0f) {
                message_slot_show(0, 1, 0x8BC, 1, 0, 0, 0);
                if (hero_pad_us->pressed & 0x10) {
                    func_0039BEC0_003C6C28(5, 1, 2, 0, 0);
                }
            }
        }
        if (D_L03_00242940[0x76C / 4] != 0) {
            D_L03_00242940[0x76C / 4] = 0;
            moby_set_state(a0, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(a0)) {
            n = 30;
            m->timer = 120;
        } else {
            n = 5;
            if (timer_tick_us(m)) {
                moby_set_state(a0, 1, -1);
            }
        }
        for (i = 0; i < n; i++) {
            vec_random_direction_length(&r, NTSC_FRAME_TIME, 0.0333333351f);
            len = vec_length_xy_us(&r);
            if (rand_below_us(2)) {
                p.x = rand_range_us(-3.0f, 3.0f) + rand_range_us(0.3f, 1.0f) * r.x / len + 2.4f;
                p.y = rand_range_us(0.3f, 1.0f) * r.y / len + -1.4f;
            } else {
                p.x = rand_range_us(0.3f, 1.0f) * r.x / len + 2.4f;
                x = rand_range_us(-0.5f, 3.0f);
                y = rand_range_us(-0.5f, 4.0f);
                p.y = x + y + rand_range_us(0.3f, 1.0f) * r.y / len;
            }
            p.z = rand_range_us(0.5f, 3.0f);
            vec_add_ba(&p, &p, &a0->position);
            c1 = rand_below_us(0x7F);
            c2 = rand_below_us(0x7F);
            col = colour_lerp_us(0x7F000000 | (c1 << 16) | (c2 << 8) | rand_below_us(0x7F), 0x7FB0B0B0, 0.8f);
            sz = rand_range_us(1.2f, 2.4f);
            k = (rand_int_us(30, 80));
            particle_spawn_spin(&p, &r, sz, k, rand_int_us(-4, 4), col);
        }
        break;
    }
    if (a0->in_view != 0) {
        moby_colour_pulse(a0, m->phase, 0x7FA0A0A0, 0x7F505050, DEG_TO_RAD(480.0f) * NTSC_FRAME_TIME);
    }
    phoenix_station_glints_update_us(a0);
}
/* localdecomp:end func_L03_003C6C28 */
