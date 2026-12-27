#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L03_00433C70 */
typedef struct {
    u8 pad0[0x18];
    u8 unk_18;
    u8 unk_19;
    s16 oclass;
    u8 pad1C[0x30 - 0x1C];
} LineDamageRecord;
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_scale(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 coll_line(void *, void *, s32, void *, void *);

/* Casts a collision line carrying a damage record. The push is along the moby's matrix or
   facing, scaled, with 1 upwards; returns the line test's result. */
s32 coll_line_damage(struct Moby *moby, void *from, void *to, s32 damage_type, f32 damage, f32 push_scale, s32 b0, s32 b1, s32 coll_flags) {
    f32 push[4];
    LineDamageRecord record;
    if (moby->mode_flags & 0x100) {
        *(vu0_q *)push = *(vu0_q *)&moby->matrix[0];
    } else {
        push[0] = fast_cos(moby->rotation.z);
        push[1] = fast_sin(moby->rotation.z);
        push[2] = 0.0f;
    }
    vec_scale(push, push, push_scale);
    push[2] = 1.0f;
    push[3] = 5627.9248f;
    damage_info_fill(&record, moby, damage_type, damage, push);
    record.unk_18 = b0;
    record.unk_19 = b1;
    record.oclass = moby->oclass;
    return coll_line(from, to, coll_flags | 9, moby, &record);
}
/* localdecomp:end func_L03_00433C70 */
