#include "common.h"
#include "names/levels/data_11.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_11.h"
#include "pvars/obani_moons.h"
#include "structs/moby.h"
#include "structs/globals_hero.h"

/* localdecomp:start func_L11_0034F0F0 */
#include "vu0.h"
extern vu0_v4 camera_position;
extern struct GameCameras game_cameras;
extern struct Moby *moby_spawn(s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void gravity_direction(void *, void *, s32);
extern void vec3_cross(void *, void *, void *);
extern s32 sphere_frustum_classify(void *, f32);
extern f32 vec_distance(void *, void *);
extern f32 vec3_dot(void *, void *);
extern f32 fast_asin(f32);
extern void blast_effect_burst(struct Moby *, void *);

/* Spawns a blast effect moby (class 0x11E5) at pos, oriented towards the camera, and emits its
   first burst of particles. The counts set how many of each particle kind are spawned and size
   scales them. Returns the moby, or 0 if none could be spawned. */
struct Moby *blast_effect_spawn(vu0_v4 *pos, s32 shake_camera, s32 sprite_pair_count, s32 fast_sprite_count, s32 slow_sprite_count, s32 smoke_count, s32 glare_count, s32 a7, f32 size, s32 draw_dome, s32 a9, s32 color)
{
    vu0_v4 d;
    vu0_v4 m[1];
    vu0_v4 p;
    vu0_v4 e;
    struct Moby *moby;
    f32 zf;
    struct BlastEffectVars *pvars;
    struct GameCameras *pl;

    moby = moby_spawn(0x11E5, 0x80);
    if (moby != 0) {
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->state = 0;
        pl = &game_cameras;
        moby->position = *pos;
        pvars = moby->pvar;
        moby->position.w = 1.0f;
        vec_sub_ba(&d, pl, &moby->position);
        vec_set_length(&d, &d, 1.0f);
        gravity_direction(&moby->position, m, 1);
        moby->matrix[0] = d;
        vec3_cross(&moby->matrix[1], moby->matrix, m);
        vec_set_length(&moby->matrix[1], &moby->matrix[1], 1.0f);
        vec3_cross(&moby->matrix[2], &moby->matrix[1], moby->matrix);
        zf = 0.0f;
        moby->matrix[2].w = zf;
        moby->matrix[1].w = zf;
        moby->matrix[0].w = zf;
        pvars->sprite_pair_count = sprite_pair_count;
        pvars->fast_sprite_count = fast_sprite_count;
        pvars->slow_sprite_count = slow_sprite_count;
        pvars->smoke_count = smoke_count;
        pvars->glare_count = glare_count;
        pvars->draw_dome = draw_dome;
        pvars->unk_00 = 0x32;
        pvars->unk_02 = 0x32;
        pvars->unk_08 = size + size;
        pvars->unk_0C = size * 4.0f;
        pvars->unk_1C = a9;
        pvars->unk_18 = a7;
        pvars->color = color;
        pvars->size = size;
        p = moby->position;
        p.w = size * 3.0f;
        if (sphere_frustum_classify(&p, 128.0f) == 1) {
            pvars->unk_04 = 8;
            pvars->unk_10 = 0.125f;
            if (shake_camera != 0 && vec_distance(pos, &camera_position) < 48.0f) {
                pl->timer = 0x21;
                pl->unk_20 = 0.075f;
                pl->unk_2C = 0;
            }
            if (pvars->unk_18 != 0) {
                vec_sub_ab(&e, &moby->position, &camera_position);
                vec_set_length(&e, &e, 1.0f);
                if (1.5707964f - fast_asin(vec3_dot(&e, (u8 *)&camera_position + 0x20)) < 0.4537856f) {
                    pvars->unk_18 = 1;
                } else {
                    pvars->unk_18 = 0;
                }
            }
        } else {
            pvars->unk_04 = 0;
            pvars->unk_18 = 0;
        }
        blast_effect_burst(moby, m);
    }
    return moby;
}
/* localdecomp:end func_L11_0034F0F0 */
