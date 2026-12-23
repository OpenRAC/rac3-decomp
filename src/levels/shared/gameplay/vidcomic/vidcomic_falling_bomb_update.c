#include "common.h"
#include "names/levels/data_35.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_35.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L35_003A2728 */
#include "vu0.h"
typedef struct {
    vu0_v4 v0;
    s32 w10;
    u8 pad14[4];
    f32 f18;
} VidcomicFallingBombVars;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 b20;
    u8 pad21[3];
    u8 *p24;
    u8 pad28[4];
    f32 f2C;
    u8 pad30[0x38];
    VidcomicFallingBombVars *p68;
} VidcomicFallingBombMoby;
extern f32 vidcomic_falling_bomb_explosion_scale;
__asm__(".extern D_L35_001DE954, 4");
extern f32 vidcomic_falling_bomb_view_radius;
__asm__(".extern D_L35_001DE958, 4");
extern f32 vidcomic_falling_bomb_radius;
__asm__(".extern D_L35_001DE95C, 4");
extern vu0_v4 vidcomic_coll_hit_point;
extern u8 vidcomic_zero_vector[8];
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern f32 vec3_dot(void *, void *);
extern s32 vidcomic_point_in_view(void *, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern void vidcomic_ball_damage(u8 *, void *, s32, s32, f32, s32, s32, f32);
extern void explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_remove(void *);

/* Update of a falling explosive: state 0 applies gravity and moves it until it strikes something
   while moving towards the contact point, or leaves the view; state 1 damages what is around,
   spawns an explosion and removes it. */
void vidcomic_falling_bomb_update(u8 *moby_ptr) {
    VidcomicFallingBombMoby *moby = (VidcomicFallingBombMoby *)moby_ptr;
    s32 state = moby->b20;
    VidcomicFallingBombVars *pvars = moby->p68;
    vu0_v4 to_contact;
    vu0_v4 gravity;

    switch (state) {
    case 0:
        qzero(&gravity);
        gravity.z = pvars->f18;
        vec_add_ba(&pvars->v0, &pvars->v0, &gravity);
        vec_add_ba(&moby->pos, &moby->pos, &pvars->v0);
        if ((coll_sphere_push(&moby->pos, 0, moby_ptr, vidcomic_falling_bomb_radius * moby->f2C / *(f32 *)(moby->p24 + 0x24)) != 0 &&
             (vec_sub_ba(&to_contact, &vidcomic_coll_hit_point, &moby->pos), vec3_dot(&to_contact, &gravity) > 0.0f)) ||
            vidcomic_point_in_view(&moby->pos, vidcomic_falling_bomb_view_radius) == 0) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        if (moby_state_entered(moby)) {
            vidcomic_ball_damage(moby_ptr, vidcomic_zero_vector, 1, -1, 1.0f, 0, 0, vidcomic_falling_bomb_radius * moby->f2C / *(f32 *)(moby->p24 + 0x24));
            if (pvars->w10 != 0) {
                vidcomic_ball_damage(moby_ptr, vidcomic_zero_vector, 0, -1, 1.0f, 0, 0, vidcomic_falling_bomb_radius * moby->f2C / *(f32 *)(moby->p24 + 0x24));
            }
            explosion_spawn(&moby->pos, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, vidcomic_falling_bomb_explosion_scale, 0.0f, 0.0f, 2.0f, 1, 1, 0, 0, 1,
                              1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF,
                              0x280000FF, 0x3064FF, 0);
            moby_remove(moby);
        }
        break;
    }
}
/* localdecomp:end func_L35_003A2728 */
