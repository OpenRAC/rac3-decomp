#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"

/*
 * NTSC-U version of `hero_update_tilt` in src/levels/shared/hero/hero_wall_slide.c: spring
 * constants 0.015f/0.3f/5 degrees for PAL's 0.0216f/0.432f/6 degrees.
 */
/* localdecomp:start func_L01_004F07E8 */
#include "vu0.h"
extern struct Hero hero_us;
extern f32 angle_spring(void *, f32, void *, f32, f32, f32, s32);
extern void hero_rotate_by_angles(f32, f32, f32);
extern void hero_align_to_ground_us(void);
/* Keeps the hero's tilt up to date: in gravity mode 0 it springs his x and y angles back to
   upright (except in a few states), in modes 1 and 2 it aligns him with the ground. */
void hero_update_tilt_us(void) {
    vu0_q v;
    struct Hero *h = &hero_us;
    s32 mode = h->gravity_mode;
    if (h->unk_218) mode = 1;
    switch (mode) {
    case 0: {
        s32 state = h->state;
        if (state == 36 || state == 37 || h->state_type == 17 || state == 121 || state == 48 || state == 44 || state == 43) return;
        v = *(vu0_q *)&h->rot;
        angle_spring(&v, 0.0f, &h->rot_spring_velocity, 0.015f, 0.3f, DEG_TO_RAD(300.0f) * NTSC_FRAME_TIME, 0);
        angle_spring((u8 *)&v + 4, 0.0f, &h->unk_A4, 0.015f, 0.3f, DEG_TO_RAD(300.0f) * NTSC_FRAME_TIME, 0);
        hero_rotate_by_angles(h->rot_spring_velocity, h->unk_A4, 0.0f);
        break;
    }
    case 1:
    case 2:
        ((void (*)(s32))hero_align_to_ground_us)(mode);
        break;
    }
}
/* localdecomp:end func_L01_004F07E8 */
