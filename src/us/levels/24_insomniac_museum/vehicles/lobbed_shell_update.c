#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L24_00350620 */
typedef struct {
    vu0_q dir;
    u8 *owner;
    s32 flags;
    u8 b58;
    u8 b59;
    u16 oclass;
    f32 f5C;
    s32 f60;
} LobbedShellHitUs;
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_scale_us(f32 *, void *, f32);
extern f32 vec_length_xy_us(void *);
extern f32 fast_atan2_us(f32, f32);
extern void particle_spawn_smoke_puff(void *, void *, u32, u32, s32, s32, s32, s32);
extern void moby_offset_along_gravity(void *, void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, s32, void *);
extern s32 coll_sphere_push(void *, s32, s32, f32);
extern void moby_play_sound_us(s32, s32, void *);
extern void blast_pieces_spawn_us(void *, void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void ball_damage_us(void *, s32, s32, void *, f32);
extern void moby_remove_us(void *);

/* Steps a projectile moby: on its first frame sets its velocity and smoke, then tests its path with
 * coll_line and coll_sphere_push; on a hit plays a sound, spawns blast pieces, applies ball_damage
 * and removes it. Also removes it outside the map. */
void lobbed_shell_update_us(struct Moby *obj) {
    u8 *pos = &obj->position;
    struct LobbedShellVars *s = obj->pvar;
    f32 a20[4];
    f32 from[4];
    f32 v40[4];
    f32 v50[4];
    f32 v60[4];
    s32 r0;
    s32 r1;
    f32 f;

    *(vu0_q *)a20 = *(vu0_q *)pos;
    *(vu0_q *)from = *(vu0_q *)pos;
    if (obj->state == 0) {
        *(vu0_q *)(v60) = 0;
        v60[0] = rand_range_us(-1.0f, 1.0f);
        v60[1] = rand_range_us(-1.0f, 1.0f);
        v60[2] = rand_range_us(-1.0f, 1.0f);
        *(vu0_q *)(v50) = *(vu0_q *)(v60);
        vec_set_length_us(v50, v50, rand_range_us(0.1f, 0.2f) * 0.016666668f);
        vec_set_length_us(v40, s, -rand_range_us(0.0016666668f, 0.016666668f));
        vec_add_ba(v50, v50, v40);
        vec_scale_us(v40, s, rand_range_us(0.0f, 1.0f));
        vec_add_ab(v40, v40, pos);
        r0 = rand_int_us(0x1C, 0x28);
        r1 = rand_int_us(0x28, 0x46);
        particle_spawn_smoke_puff(v40, v50, 0x6F00AFFF, 0x100000FF, r0, 0x28, r1, 1);
        vec_add_ba(pos, pos, s);
        obj->rotation.z = fast_atan2_us(s->direction.x, s->direction.y);
        obj->rotation.y = -fast_atan2_us(vec_length_xy_us(s), s->direction.z);
        moby_offset_along_gravity(obj, s, s, s->unk_18);
        ((LobbedShellHitUs *)v40)->owner = obj;
        ((LobbedShellHitUs *)v40)->flags = 0x10001;
        ((LobbedShellHitUs *)v40)->f5C = s->unk_20;
        ((LobbedShellHitUs *)v40)->f60 = 1;
        *(vu0_q *)v40 = *(vu0_q *)&s->direction;
        vec_set_length_us(v40, v40, s->unk_24);
        v40[3] = 5627.925f;
        ((LobbedShellHitUs *)v40)->b58 = s->unk_28;
        ((LobbedShellHitUs *)v40)->b59 = s->unk_2C;
        ((LobbedShellHitUs *)v40)->oclass = obj->oclass;
        if (coll_line_us(from, pos, 0, (s32)s->unk_10, v40) != 0
            || coll_sphere_push(pos, 0, (s32)s->unk_10, 0.2f) != 0) {
            moby_play_sound_us(0, 0, obj);
            f = s->scale;
            blast_pieces_spawn_us(obj, s, 0, (s32)(f * 5.0f), (s32)(f * 4.0f), (s32)(f * 10.0f), -1, 1, 1, -1, 0,
                              0x01010001, 0.0f, 0.0f, f * 4.0f, f + f, 9.0f, s->scale, f * 15.0f);
            ball_damage_us(pos, 0x10, (s32)(void *)s->unk_10, v40, s->scale * 4.0f);
            moby_remove_us(obj);
            return;
        }
    }
    if (obj->position.x < 2.0f || 1021.0f < obj->position.x || obj->position.y < 2.0f
        || 1021.0f < obj->position.y || obj->position.z < 2.0f || 1021.0f < obj->position.z) {
        moby_remove_us(obj);
    }
}
/* localdecomp:end func_L24_00350620 */
