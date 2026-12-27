#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_10.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/zeldrin_starport_records.h"
#include "vu0.h"

/* localdecomp:start func_L10_003C64B0 */
extern struct MobySpawnRemainsCopy *moby_spawn(s32, s32);
extern void matrix_from_angles(void *, void *);
extern s32 rand_int(s32, s32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void matrix_to_angles(void *, void *);
extern void moby_update_bounds(struct MobySpawnRemainsCopy *);

/* Spawns a moby of class class_id as a stand-in for src: same position, relative scale and
   color, turned about its own up axis by a random multiple of 45 degrees. Returns it, or 0 if
   the spawn fails. */
struct MobySpawnRemainsCopy *moby_spawn_remains_random_turn(struct Moby *src, s32 class_id, s32 a2) {
    vu0_v4 basis[2];
    vu0_v4 up_axis[2];
    struct MobySpawnRemainsCopy *copy;
    f32 angle;

    copy = moby_spawn(class_id, 0x80);
    if (copy != 0) {
        copy->unk_32 = 0xFF;
        copy->unk_31 = 1;
        copy->unk_2C = copy->unk_2C * (src->scale / src->pclass->scale);
        *(vu0_v4 *)&copy->unk_10 = *(vu0_v4 *)&src->position;
        matrix_from_angles(basis, &src->rotation);
        angle = (f32)rand_int(0, 7) * 3.1415927f * 0.25f;
        vec_rotate_axis(&basis[0], &basis[0], up_axis, angle);
        vec_rotate_axis(&basis[1], &basis[1], up_axis, angle);
        matrix_to_angles(basis, (u8 *)copy + 0xF0);
        copy->light = src->light;
        copy->unk_30 = a2;
        copy->unk_34 = 0;
        moby_update_bounds(copy);
        return copy;
    }
    return 0;
}
/* localdecomp:end func_L10_003C64B0 */

/* localdecomp:start func_L10_003C65D8 */
__asm__(".extern D_L10_001DE8A4, 4");
extern f32 breakable_remains_explosion_height_zeldrin;
extern u8 zero_vector_zeldrin[8];
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void crate_debris_spawn(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove(void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Update for a breakable prop: on damage it throws debris, leaves a class 0x1EB2 moby turned at
   random in its place, sets off a small explosion above it, drops bolts and removes itself. */
void breakable_leave_remains_update_zeldrin(struct Moby *moby) {
    vu0_v4 point;
    vu0_v4 temp;

    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_play_sound(0, 0, moby);
        crate_debris_spawn(moby, 0xF, zero_vector_zeldrin, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 3.0f, 6.0f,
                          3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        moby_spawn_remains_random_turn(moby, 0x1EB2, 0);
        *(vu0_q *)&temp = 0;
        temp.z = breakable_remains_explosion_height_zeldrin * 29.976019f * moby->scale;
        point = temp;
        vec_rotate_by_matrix(&point, &point, moby->matrix);
        vec_add_ab(&point, &point, &moby->position);
        explosion_spawn(&point, 0, 0, 0, 0, 2, 5, 0, moby->scale * 10.491607f, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x27B2F3, 0xBDFFF, 0, 0, 0, 0, 0x7F27B2F3, 0x280BDFFF, 0, 0);
        bolts_drop_level(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L10_003C65D8 */
