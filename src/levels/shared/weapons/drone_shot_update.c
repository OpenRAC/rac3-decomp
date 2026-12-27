#include "common.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "structs/moby.h"


/* declared by functions of L19_003B8260.c, which this file was cut from */
extern s32 frame_counter;

/* localdecomp:start func_L19_003B8310 */
#include "vu0.h"

typedef struct {
    vu0_v4 unk_00;
    u8 pad10[8];
    u8 unk_18;
    u8 unk_19;
    u16 unk_1A;
    u8 pad1C[4];
    s32 unk_20;
    u8 pad24[0xC];
} DroneShotHit;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 velocity;
    struct Moby *target;
    s32 expiry_frame;
    void *owner;
    s32 kind;
} DroneShotVars;

extern vu0_v4 coll_hit_point_thran;
__asm__(".extern D_L19_001DF240, 16");
extern void vec_scale(void *, void *, f32);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern void damage_info_fill_unpushed(void *, void *, s32, f32);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern s32 ball_damage(void *, s32, f32, void *, void *);
extern void blast_pieces_spawn(void *, void *, s32, f32, f32, s32, s32, s32, f32, f32, f32, f32, s32, f32, s32, s32, s32, s32, s32);
extern void moby_remove(void *);
extern void draw_callback2_add(void *, void *);
extern void drone_shot_draw(void *);

/* Update of the enemy shot. Kind 1 steers toward a point just past its target, kind 2 toward the
   target's near side, keeping its speed. It explodes and is removed on hitting something,
   expiring or leaving the level bounds. */
void drone_shot_update(struct Moby *moby) {
    DroneShotVars *pvars = *(DroneShotVars **)&moby->pvar;
    vu0_v4 offset;
    vu0_v4 next_pos;
    DroneShotHit hit_info;

    switch (pvars->kind) {
    case 0:
        break;
    case 1:
        vec_sub_ba(&offset, &pvars->target->position, &moby->position);
        vec_scale(&offset, &offset, 1.1f);
        vec_add_ba(&next_pos, &moby->position, &offset);
        next_pos.z += 0.3f;
        vec_sub_ba(&offset, &next_pos, &moby->position);
        vec_set_length(&pvars->velocity, &offset, vec_length(&pvars->velocity));
        break;
    case 2:
        vec_sub_ab(&offset, &moby->position, &pvars->target->position);
        offset.z = 0.0f;
        vec_set_length(&offset, &offset, 1.0f);
        vec_add_ba(&next_pos, &pvars->target->position, &offset);
        vec_sub_ba(&offset, &next_pos, &moby->position);
        vec_set_length(&pvars->velocity, &offset, vec_length(&pvars->velocity));
        break;
    }
    offset = moby->position;
    vec_add_ab(&next_pos, &offset, &pvars->velocity);
    damage_info_fill_unpushed(&hit_info, moby, 0x10001, 10.0f);
    hit_info.unk_18 = 1;
    hit_info.unk_19 = 1;
    hit_info.unk_1A = *(u16 *)&moby->oclass;
    hit_info.unk_20 = 1;
    vec_set_length(&hit_info, &pvars->velocity, 1.0f);
    if (coll_line(&offset, &next_pos, 0, pvars->owner, &hit_info) != 0 || ball_damage(&next_pos, 0, 0.2f, pvars->owner, &hit_info) != 0) {
        moby->position = coll_hit_point_thran;
        blast_pieces_spawn(moby, &pvars->velocity, 0, 0.0f, 0.0f, 1, 1, 3, 0.0f, 0.0f, 9.0f, 0.3f, -1, 0.0f, 0, 1, -1, 0, 0x1010001);
        moby_remove(moby);
    } else {
        *(vu0_q *)&moby->position = *(vu0_q *)&next_pos;
        if (pvars->expiry_frame < frame_counter
            || moby->position.x < 2.0f || 1021.0f < moby->position.x
            || moby->position.y < 2.0f || 1021.0f < moby->position.y
            || moby->position.z < 2.0f || 1021.0f < moby->position.z) {
            blast_pieces_spawn(moby, &pvars->velocity, 0, 0.0f, 0.0f, 1, 1, 3, 0.0f, 0.0f, 9.0f, 0.3f, -1, 0.0f, 0, 1, -1, 0, 0x1010001);
            moby_remove(moby);
        } else {
            draw_callback2_add(drone_shot_draw, moby);
        }
    }
}
/* localdecomp:end func_L19_003B8310 */
