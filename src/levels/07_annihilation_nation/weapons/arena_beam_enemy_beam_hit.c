#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L07_003AB2B0 */
#include "vu0.h"

typedef struct {
    u8 pad[0x18];
    u8 kind;
    u8 flags;
    u16 id;
    u8 rest[0x14];
} ArenaBeamDamageInfo;

typedef struct {
    u8 pad[0x18];
    u8 *object;
    s32 result;
    vu0_v4 position;
} ArenaBeamLineResult;

extern ArenaBeamLineResult coll_line_result;
extern u8 *hero_moby[];

/* Deals the beam's damage: casts a line from the firing arm along the current beam, shortens the
   beam to where it hits and notes in pvars when it hits the hero. A hit moby of class 0x186D is
   put into state 4. */
void arena_beam_enemy_beam_hit(void *moby_ptr) {
    extern void moby_point_position(u8 *, s32, f32 *);
    extern void vec_scale(void *, void *, f32);
    extern void vec_set_length(void *, void *, f32);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern void moby_list_coll_on(void);
    extern s32 coll_line(void *, void *, s32, void *, void *);
    extern void moby_list_coll_off(void);
    extern f32 vec_distance(void *, void *);
    vu0_v4 start, end, direction;
    ArenaBeamDamageInfo hit;
    u8 *moby = moby_ptr;
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 result;
    f32 fraction, full_length;

    moby_point_position(moby, pvars[0x533], &start.x);
    if (*(f32 *)(pvars + 0x538) == 1.0f) {
        *(vu0_q *)&end = *(vu0_q *)(pvars + 0x520);
    } else {
        vec_sub_ba(&end, pvars + 0x520, &start);
        vec_scale(&end, &end, *(f32 *)(pvars + 0x538));
        vec_add_ab(&end, &start, &end);
    }
    vec_sub_ab(&direction, &end, &start);
    direction.z = 0.0f;
    vec_set_length(&direction, &direction, 1.0f);
    direction.z = 1.0f;
    direction.w = 5627.9248046875f;
    damage_info_fill(&hit, moby, 0x10001, (f32)pvars[0x44], &direction);
    hit.kind = 5;
    hit.id = *(u16 *)(moby + 0xAA);
    hit.flags = 2;
    moby_list_coll_on();
    result = coll_line(&start, &end, 0, moby, &hit);
    if (result != 0) {
        u8 *hit_moby = coll_line_result.object;
        if (hit_moby != 0 && *(s16 *)(hit_moby + 0xAA) == 0x186D && hit_moby[0x20] != 2 && hit_moby[0x20] != 5) {
            hit_moby[0x20] = 4;
        }
    }
    moby_list_coll_off();
    if (result != 0) {
        fraction = vec_distance(&start, &coll_line_result.position);
        full_length = vec_distance(&start, pvars + 0x520);
        fraction /= full_length;
        *(f32 *)(pvars + 0x538) = fraction;
        if (fraction > 1.0f) {
            *(f32 *)(pvars + 0x538) = 1.0f;
        }
        if (coll_line_result.object == hero_moby[0]) {
            pvars[0x532] = 1;
        }
    }
}
/* localdecomp:end func_L07_003AB2B0 */
