#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_moby_records.h"
#include "vu0.h"

/* localdecomp:start func_L05_003DCBF0 */
extern struct MobySpawnCopyRecord *moby_spawn(s32, s32);
extern s32 rand_below(s32);
extern void matrix_from_angles(void *, void *);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void matrix_to_angles(void *, void *);
extern void moby_update_bounds(void *);

/*
 * Like a plain copy spawn, but half the time the copy is turned 180 degrees about the source's
 * third axis. Stores kind and returns the new moby, or 0.
 */
struct MobySpawnCopyRecord *moby_spawn_copy_random_turn(struct Moby *source, s32 moby_class, s32 kind) {
    f32 basis[4][4];
    struct MobySpawnCopyRecord *copy = moby_spawn(moby_class, 0x80);
    if (copy != 0) {
        copy->unk_32 = 0xFF;
        copy->unk_31 = 1;
        copy->unk_2C *= source->scale / source->pclass->scale;
        copy->position = source->position;
        if (rand_below(2) != 0) {
            matrix_from_angles(basis, &source->rotation);
            vec_rotate_axis(basis[0], basis[0], basis[2], 3.1415927f);
            vec_rotate_axis(basis[1], basis[1], basis[2], 3.1415927f);
            matrix_to_angles(basis, &copy->angles);
        } else {
            copy->angles = source->rotation;
        }
        copy->light = source->light;
        copy->unk_34 = 0;
        copy->kind = kind;
        moby_update_bounds(copy);
        return copy;
    }
    return 0;
}
/* localdecomp:end func_L05_003DCBF0 */
