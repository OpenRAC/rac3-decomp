#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/variants/levels/24_insomniac_museum/collision/coll_line_damage_skip_hero.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/collision_types.h"
#include "structs/hero_types.h"


/* localdecomp:start func_L24_003B8878 */


extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_scale(f32 *, f32 *, f32);
extern void damage_info_fill(WhipDamageRecord *s, struct Moby *o, s32 a, GatlingVec4 *v, f32 f);
extern s32 coll_line(s32 a, s32 b, s32 c, struct Moby *o, WhipDamageRecord *s);
extern struct Hero hero;


/* Traces a line that damages what it meets, pushing along the moby's facing, with the hero's
   moby set to have no collision record for the duration. Returns what the line test returns. */
s32 coll_line_damage_skip_hero(struct Moby *moby, s32 from, s32 to, s32 damage_type, s32 a4, s32 a5, s32 coll_flags, f32 damage, f32 push) {
    GatlingVec4 push_dir;
    WhipDamageRecord record;
    struct Hero *b;
    struct BodyRecord *p;
    s32 hit;

    if (moby->mode_flags & 0x100) {
        push_dir.q = *(vu0_q *)&moby->matrix[0];
    } else {
        push_dir.f[0] = fast_cos(moby->rotation.z);
        push_dir.f[1] = fast_sin(moby->rotation.z);
        push_dir.f[2] = 0.0f;
    }
    vec_scale(push_dir.f, push_dir.f, push);
    push_dir.f[2] = 1.0f;
    push_dir.f[3] = 5627.9248046875f;
    damage_info_fill(&record, moby, damage_type, &push_dir, damage);
    b = &hero;
    record.unk_18 = a4;
    record.unk_19 = a5;
    record.oclass = moby->oclass;
    record.moby = moby;
    b->body_moby->collision = 0;
    hit = coll_line(from, to, coll_flags, moby, &record);
    p = (struct BodyRecord *)b->body_moby;
    p->collision = ((BodyRecordUnk24 *)p->pclass)->unk_10;
    return hit;
}
/* localdecomp:end func_L24_003B8878 */
