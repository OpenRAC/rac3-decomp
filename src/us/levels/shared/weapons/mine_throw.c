#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"
#include "structs/weapons_types.h"

/*
 * NTSC-U version of `mine_throw`. Constants changed from PAL to NTSC-U: 0.0002 -> 0.000166667;
 * 0.002 -> 0.00166667; 100 -> 120; 0.00472 -> 0.00327778; 0.00388 -> 0.00269444.
 */
extern f32 rand_range_mp_us(f32, f32);
extern u8 *mp_player_objects_us[8] __attribute__((section(".sdata")));
extern u8 coll_hit_point_mp_us[];
extern s32 coll_line_us(f32 *, u8 *, s32, u8 *, s32);
extern void vec_scale_us(f32 *, void *, f32);

/* localdecomp:start func_L39_0053B078 */
#include "vu0.h"
__asm__(".extern D_L39_0024CF20, 32");
__asm__(".extern D_L39_0024AEB8_0053B078, 4");
extern s32 D_L39_0024AEB8_0053B078;
extern void vec_set_length_us(void *, void *, f32);
extern s32 moby_moving_collision_us(s32);
extern void gravity_up_mp(struct MineThrowRecord *, u8 *, f32 *);
extern void vec_reflect(f32 *, f32 *, f32 *);


typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} MineThrowRecordUnk2524;


/* Throws the shot moby from position pos: adds a little random spread to its velocity (and the
   player's velocity on moving ground), sets its gravity direction and arming timer, and puts it
   on a wall it would otherwise pass through, reflecting and damping the velocity. */
void mine_throw_us(MineThrowPos *a0, struct Moby *m, u8 *a2) {
    struct MineThrowVars *v = m->pvar;
    struct MineThrowRecord *obj = 0;
    vu0_v4 d;
    vu0_v4 r;
    vu0_v4 w;

    if (v->mp_player_object_index < 8) {
        obj = mp_player_objects_us[((s16)v->mp_player_object_index)];
    }
    if (obj == 0) {
        return;
    }
    *(vu0_q *)&r = 0;
    r.x = rand_range_mp_us(-1.0f, 1.0f);
    r.y = rand_range_mp_us(-1.0f, 1.0f);
    r.z = rand_range_mp_us(-1.0f, 1.0f);
    m->state = 1;
    m->scale /= 0.65f;
    d = r;
    vec_set_length_us(&d, &d, rand_range_mp_us(0.000166666665f, 0.00166666682f));
    vec_add_ba(v, &d, a2);
    if (obj->unk_2CC != 0 && moby_moving_collision_us(obj->unk_2CC) != 0) {
        vec_add_ab(v, v, &obj->level_velocity);
    }
    v->unk_34 = 120;
    *(vu0_q *)&m->position = *(vu0_q *)a0;
    v->unk_36 = (obj != 0 && obj->magnet_mode != 0) ? -1 : 1;
    gravity_up_mp(obj, &m->position, &v->unk_20.x);
    vec_set_length_us(&v->unk_20, &v->unk_20, 0.00327777793f);
    *(vu0_q *)&r = ((MineThrowRecordUnk2524 *)obj->body_moby)->unk_10;
    r.z = a0->unk_08;
    if (coll_line_us(&r.x, a0, D_L39_0024AEB8_0053B078, obj->body_moby, 0) != 0) {
        *(vu0_q *)&m->position = *(vu0_q *)coll_hit_point_mp_us;
        vec_set_length_us(&w, coll_hit_point_mp_us + 0x20, 0.0026944445f);
        vec_add_ab(&m->position, &m->position, &w);
        vec_reflect((f32 *)v, (f32 *)v, (f32 *)(coll_hit_point_mp_us + 0x20));
        vec_scale_us((f32 *)v, v, 0.6f);
    }
}
/* localdecomp:end func_L39_0053B078 */
