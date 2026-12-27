#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/pickups/nanotech_holder_spawn.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_gameplay.h"
#include "structs/hero_types.h"


/* declared by functions of L01_003002A8.c, which this file was cut from */
extern struct Moby *moby_spawn(s32, s32);

/* localdecomp:start func_L01_00301798 */
extern s32 hero_max_health[];

/* Spawns the nanotech holder (class 0x326) inside a crate, with a color variant and three health
   amounts; when all three are 0 they default to a third, a quarter and a fifth of maximum
   health. Returns 0 if the crate's state is negative or no moby is free. */
struct Moby *nanotech_holder_spawn(struct Moby *crate, s32 variant, s32 amount_1, s32 amount_2, s32 amount_3) {
    struct Moby *moby;
    struct ClassL01_00301798Vars *pvars;
    s32 max_health;

    if ((s8)crate->state < 0)
        return 0;
    moby = moby_spawn(806, 192);
    if (moby != 0) {
        pvars = moby->pvar;
        moby->update_dist = 64;
        moby->state = 0;
        moby->parent = crate;
        pvars->variant = variant;
        pvars->unk_80 = amount_1;
        pvars->unk_84 = amount_2;
        pvars->unk_88 = amount_3;
        if (amount_1 == 0 && amount_2 == 0 && amount_3 == 0) {
            max_health = hero_max_health[0];
            pvars->unk_8C = 0;
            pvars->unk_84 = max_health / 4;
            pvars->unk_80 = max_health / 3;
            pvars->unk_88 = max_health / 5;
        } else {
            pvars->unk_8C = 1;
        }
        moby->mode_flags |= 65;
        moby->collision = 0;
        moby->position = crate->position;
    }
    return moby;
}
/* localdecomp:end func_L01_00301798 */

LINKER_REMNANT("asm/levels", func_L01_003018B0);

/* localdecomp:start func_L01_003018B8 */
extern struct CollResult coll_result;
extern f32 coll_hit_z[];
/* Makes a freed nanotech holder fall: rides a moving platform it has landed on, finds the ground
   with a collision line, and accelerates downward until it rests there. Outside the current
   level chunk it is put in state 5. */
void nanotech_holder_fall(struct Moby *moby)
{
    extern s32 level_chunk_is_current_at(void *);
    extern void moby_set_state(void *, s32, s32);
    extern void moby_pin_apply(void *, void *, void *, void *, void *, void *);
    extern void offset_down_gravity(GatlingVec4 *, GatlingVec4 *, GatlingVec4 *, f32);
    extern s32 coll_line(GatlingVec4 *, s32 *, s32, s32, s32);
    extern s32 moby_is_class_500_to_540(void *);
    extern s32 moby_moving_collision(void *);
    extern void moby_pin_set(void *, void *, void *, void *, void *, void *);
    GatlingVec4 bottom, top, zero;
    struct NanotechVars *pvars = moby->pvar;
    GatlingVec4 *position = (GatlingVec4 *)&moby->position;
    s32 hit_found = 0;
    f32 floor_z;
    if (!level_chunk_is_current_at(position)) {
        moby_set_state(moby, 5, -1);
        return;
    }
    if (pvars->platform) {
        qzero(&zero);
        moby_pin_apply(moby, pvars->platform, pvars->pin_position, &zero, position, &zero);
    }
    bottom = *position;
    offset_down_gravity(position, &bottom, &bottom, -0.5f);
    top = bottom;
    offset_down_gravity(position, &top, &top, 1.5f);
    if (coll_line(&bottom, (s32 *)&top, 2, (s32)moby, 0)) {
        hit_found = 1;
        floor_z = coll_hit_z[0];
    } else {
        floor_z = top.f[2];
    }
    if (hit_found && (u8 *)coll_result.moby) {
        if (moby_is_class_500_to_540(coll_result.moby)) {
            pvars->anchor.x = ((struct NanotechHolderFallObject *)coll_result.moby)->anchor_x;
            moby->position.x = pvars->anchor.x;
            pvars->anchor.y = ((struct NanotechHolderFallObject *)coll_result.moby)->anchor_y;
            moby->position.y = pvars->anchor.y;
            moby->position.z = coll_result.pos.z;
            *(GatlingVec4 *)&pvars->anchor = *(GatlingVec4 *)&moby->position;
            offset_down_gravity(&moby->position, &pvars->anchor, &pvars->anchor, -0.5f);
        } else if (!pvars->platform && moby_moving_collision(coll_result.moby)) {
            void *hit = coll_result.moby;
            pvars->platform = hit;
            moby_pin_set(moby, hit, &moby->position, &moby->rotation, pvars->pin_position, &zero);
        }
    }
    if (moby->position.z <= floor_z) {
        moby->position.z = floor_z;
        moby->class_byte = 0;
        *(s32 *)&pvars->unk_50 = 0;
    } else {
        moby->class_byte = 1;
        if (pvars->platform) pvars->unk_78 -= pvars->unk_50;
        else moby->position.z -= pvars->unk_50;
        pvars->unk_50 += 0.00392f;
        pvars->unk_50 = pvars->unk_50 > 0.3f ? 0.3f : pvars->unk_50;
    }
}
/* localdecomp:end func_L01_003018B8 */
