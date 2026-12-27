#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_31.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L31_003A3D20 */
extern s32 D_L31_001DE9F4_003A3D20;
extern s32 D_L31_001DE9F8_003A3D20;
extern f32 D_L31_001DE9AC_003A3D20;
extern f32 D_L31_001DE9B0_003A3D20;
extern f32 D_L31_001DE9B4_003A3D20;
extern f32 D_L31_001DE9CC_003A3D20;
extern f32 D_L31_001DE9D4_003A3D20;
extern f32 D_L31_001DE9D8_003A3D20;
extern f32 D_L31_001DE9E4_003A3D20;
extern f32 D_L31_001DE9E8_003A3D20;
extern f32 D_L31_001DE9EC_003A3D20;
extern f32 vidcomic_enemy_recover_anim_speed_us;
__asm__(".extern D_L31_001DE9F4_003A3D20, 4");
__asm__(".extern D_L31_001DE9F8_003A3D20, 4");
__asm__(".extern D_L31_001DE9AC_003A3D20, 4");
__asm__(".extern D_L31_001DE9B0_003A3D20, 4");
__asm__(".extern D_L31_001DE9B4_003A3D20, 4");
__asm__(".extern D_L31_001DE9CC_003A3D20, 4");
__asm__(".extern D_L31_001DE9D4_003A3D20, 4");
__asm__(".extern D_L31_001DE9D8_003A3D20, 4");
__asm__(".extern D_L31_001DE9E4_003A3D20, 4");
__asm__(".extern D_L31_001DE9E8_003A3D20, 4");
__asm__(".extern D_L31_001DE9EC_003A3D20, 4");
__asm__(".extern D_L31_001DEA40, 4");
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);

/* Puts the enemy into a new state and starts the animation and playback speed that go with it. */
void vidcomic_enemy_enter_state_us(struct Moby *a0, s32 a1) {
    struct Moby *m = a0;
    s32 t;

    moby_set_state(m, a1, -1);
    switch (m->state) {
    case 0:
        break;
    case 1:
        if (m->cur_seq != 1) moby_anim_blend_us(m, 1, 0, D_L31_001DE9F4_003A3D20);
        break;
    case 2:
        if (m->cur_seq != 10) moby_anim_blend_us(m, 10, 0, D_L31_001DE9F8_003A3D20);
        break;
    case 3:
        if (m->cur_seq != 3) moby_anim_blend_us(m, 3, 0, D_L31_001DE9F4_003A3D20);
        m->anim_speed = D_L31_001DE9AC_003A3D20;
        break;
    case 4:
        if (m->cur_seq != 5) moby_anim_blend_us(m, 5, D_L31_001DE9B4_003A3D20, 5);
        m->anim_speed = D_L31_001DE9B0_003A3D20;
        break;
    case 5:
        if (m->cur_seq != 8) moby_anim_blend_us(m, 8, D_L31_001DE9D4_003A3D20, D_L31_001DE9D8_003A3D20);
        m->anim_speed = D_L31_001DE9CC_003A3D20;
        m->anim_time = m->anim_time + m->anim_step;
        break;
    case 6:
        if (m->cur_seq != 10) moby_anim_blend_us(m, 10, 0, D_L31_001DE9F8_003A3D20);
        break;
    case 7:
        t = D_L31_001DE9F4_003A3D20;
        if (m->cur_seq == 10) t = D_L31_001DE9F8_003A3D20;
        if (m->cur_seq != 1) moby_anim_blend_us(m, 1, 0, t);
        m->anim_speed = 1.0f;
        break;
    case 8:
        t = D_L31_001DE9F4_003A3D20;
        if (m->cur_seq == 10 || m->cur_seq == 7) t = D_L31_001DE9F8_003A3D20;
        if (m->cur_seq != 2) moby_anim_blend_us(m, 2, 0, t);
        break;
    case 9:
        if (m->cur_seq != 0) moby_anim_blend_us(m, 0, 0, D_L31_001DE9F4_003A3D20);
        m->anim_speed = 1.0f;
        break;
    case 10:
        moby_anim_blend_us(m, 7, D_L31_001DE9E8_003A3D20, D_L31_001DE9EC_003A3D20);
        m->anim_speed = D_L31_001DE9E4_003A3D20;
        m->anim_time = m->anim_time + m->anim_step;
        break;
    case 11:
        if (m->cur_seq != 6) moby_anim_blend_us(m, 6, 0, D_L31_001DE9F4_003A3D20);
        m->anim_speed = vidcomic_enemy_recover_anim_speed_us;
        break;
    case 12:
        if (m->cur_seq != 2) moby_anim_blend_us(m, 2, 0, D_L31_001DE9F4_003A3D20);
        break;
    case 13:
        if (m->cur_seq != 1) moby_anim_blend_us(m, 1, 0, D_L31_001DE9F4_003A3D20);
        m->anim_speed = 1.0f;
        break;
    case 66:
        break;
    }
}
/* localdecomp:end func_L31_003A3D20 */
