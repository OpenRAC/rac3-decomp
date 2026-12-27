#include "common.h"
#include "names/us/levels/level_07.h"
#include "pvars/annihilation_nation.h"
#include "structs/annihilation_nation_records.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L07_003D78E8 */
extern struct EnemyHatchPlaceGroupBlock *enemy_group_block(void *);
extern void arena_call_moby_callback(void *, void *);
extern void arena_track_moby(void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ u8 *unk_20;
} EnemyHatchPlaceMemberData;


/* Creates a linked effect object for obj: fills a record from `enemy_group_block`, copies its
 * position raised by 1.5 (shifted in x by f*3 when f is non-zero), copies the angle and stores out
 * in the obj's slot idx. */
void enemy_hatch_place_member_us(struct Moby *obj, struct EnemyHatchPlaceRecord *out, s32 a2, u8 idx, f32 f)
{
    struct EnemyHatchL07Vars *p = obj->pvar;
    struct EnemyHatchPlaceGroupBlock *q = enemy_group_block(out);

    q->unk_0E = 0x4B;
    if (p->unk_3C != 0) {
        q->unk_0E = 0xAF;
    }
    q->unk_1E = 0;
    out->position = obj->position;
    out->position.z = out->position.z + 1.5f;
    if (f != 0.0f) {
        out->position.x = out->position.x + f * 3.0f;
    }
    arena_call_moby_callback(q->callback, out);
    out->rotation_z = obj->rotation.z;
    arena_track_moby((void *)p->controller, out);
    ((EnemyHatchPlaceMemberData *)((u8 *)p + (idx << 2)))->unk_20 = out;
}
/* localdecomp:end func_L07_003D78E8 */
