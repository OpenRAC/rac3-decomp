#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"

/* localdecomp:start func_L19_00345188 */
#include "vu0.h"
extern f32 D_L19_001DD2E8;
__asm__(".extern D_L19_001DD2E8, 4");
extern f32 angle_add_us(f32, f32);
extern void moby_remove_us(void *);

/*
 * Update of a flying piece: moves it by its velocity under gravity, spins it, and removes it when
 * the counter runs out.
 */
void debris_l19_piece_update_us(struct Moby *a0) {
    struct DebrisPiece2Vars *s = a0->pvar;

    a0->scale = a0->pclass->scale * D_L19_001DD2E8;
    s->unk_00.z = s->unk_00.z - 0.004166667f;
    vec_add_ba(&a0->position, &a0->position, s);
    vec_add_ab(&a0->rotation, &a0->rotation, &s->unk_10);
    a0->rotation.x = angle_add_us(a0->rotation.x, s->unk_10.x);
    a0->rotation.y = angle_add_us(a0->rotation.y, s->unk_10.y);
    a0->rotation.z = angle_add_us(a0->rotation.z, s->unk_10.z);
    a0->class_byte--;
    if (a0->class_byte == 0) {
        moby_remove_us(a0);
    }
}
/* localdecomp:end func_L19_00345188 */
