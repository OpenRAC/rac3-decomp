#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "structs/marcadia_records.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/weapons_types.h"
#include "structs/cuboid.h"

/*
 * NTSC-U version of `beam_follower_init` in src/levels/04_marcadia/weapons/beam_follower_update.c.
 * Constants changed from PAL to NTSC-U: 0.02 -> 0.0166667; 0.0032 -> 0.00222222; 0.00188496 ->
 * 0.001309; 0.0418879 -> 0.0349066.
 */
/* localdecomp:start func_L04_00365950 */


extern u16 *moby_group_table_marcadia_us[];
extern u8 *moby_array_base_marcadia_us;
__asm__(".extern D_L04_001DFE1C, 16");
extern u8 *cuboid_table_us;
__asm__(".extern D_L04_001DFF00, 16");
extern u8 progress_flags_us[];
extern s32 D_001DFE58_sda;
__asm__(".extern D_001DFE58_sda, 4");
extern s32 D_001D545C_sda_00365950;
__asm__(".extern D_001D545C_sda_00365950, 4");
extern f32 D_001DD834_sda;
__asm__(".extern D_001DD834_sda, 4");

extern void moby_point_position_us(void *, s32, void *);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_attachments_place(void *, void *);
extern void moby_build_attachment_transforms(void *, void *, s32, s32, s32, s32, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void refractor_spinner_init(void *, void *, void *, void *, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);

/* Initialises a moby that owns a list of child mobys: sets their flags, links two of them by class
 * (0x1860, 0x11C1) to this moby and places them at its joints, then calls `moby_build_attachment_transforms` and
 * sets walker tuning. */
void beam_follower_init_us(struct Moby *a0, struct BeamFollowerRecord *a1) {
    u16 *p;
    struct Moby *e;
    vu0_v4 t;
    vu0_q v;
    Cuboid *q;
    u8 *pos;
    s32 f;
    f32 turn;
    BeamFollowerWalkParams *state = (BeamFollowerWalkParams *)a1;

    a0->update_dist = 0x20;
    a0->draw_dist = 0x20;
    *(vu0_v4 *)&a1->goal = *(vu0_v4 *)&a0->position;
    p = moby_group_table_marcadia_us[a1->moby_group];

    for (;;) {
        f = a1->moby_group;
        if ((u8)f == 0xFF) break;
        if (D_001DFE58_sda < f) break;
        if (p == 0) break;
        if ((s16)p[-1] < 0 && p != moby_group_table_marcadia_us[f]) break;
        e = moby_array_base_marcadia_us + ((*p & 0x7FFF) << 8);
        if (e == 0) break;
        e->mode_flags |= 0x41;
        if (e->oclass == 0x1860) {
            a1->receiver = e;
            e->parent = a0;
            moby_point_position_us(a0, 0, &t);
            *(vu0_v4 *)&e->position = t;
        } else if (e->oclass == 0x11C1) {
            e->parent = a0;
            moby_point_position_us(a0, 1, &t);
            *(vu0_v4 *)&e->position = t;
        }
        p++;
    }

    pos = &a0->rotation;
    moby_build_attachment_transforms(a0, a1->links, 4, a1->moby_group, -1, -1, 7, 0);

    state->unk_34 = 0.1f;
    state->unk_38 = 0.1f;
    state->unk_30 = 0.2f;
    state->unk_3C = 0.1f;
    state->unk_40 = DEG_TO_RAD(35.0f);
    state->unk_60 = DEG_TO_RAD(5.0f);
    state->unk_64 = 0.75f;
    state->unk_68 |= 4;
    state->unk_5C = 0;
    turn = D_001DD834_sda;
    turn *= NTSC_FRAME_TIME;
    a0->mode_flags |= 0x100;
    walker_set_params(a0, 0.00222222228f, turn, DEG_TO_RAD(0.075f), DEG_TO_RAD(120.0f) * NTSC_FRAME_TIME);
    a1->unk_300 = 0;
    *(vu0_v4 *)&a1->position = *(vu0_v4 *)&a0->position;
    *(vu0_v4 *)&a1->rotation = *(vu0_v4 *)&a0->rotation;
    refractor_spinner_init(a0, a1->speed, a1->angle, a1->joint_mod, 0);
    a1->timer = 0x5A;
    if (a0->mission != 0xFF) {
        if ((progress_flags_us[a0->mission + (D_001D545C_sda_00365950 << 4)] & 0x80) != 0) {
            q = cuboid_table_us + (a1->cuboid_index << 7);
            v = *(vu0_q *)&q->position;
            *(vu0_q *)&a0->position = v;
            *(vu0_q *)&a1->goal = v;
            *(vu0_v4 *)&a0->rotation = q->angles;
            mat3_from_euler_vu0_us(&a0->matrix[0], pos);
            moby_attachments_place(a0, a1->links);
            *(vu0_v4 *)&a1->position = *(vu0_v4 *)&a0->position;
            *(vu0_v4 *)&a1->rotation = *(vu0_v4 *)&a0->rotation;
            a1->unk_300 = 1;
        }
    }
    moby_set_state(a0, 1, -1);
    moby_anim_blend_us(a0, 0, 0, 0);
}
/* localdecomp:end func_L04_00365950 */
