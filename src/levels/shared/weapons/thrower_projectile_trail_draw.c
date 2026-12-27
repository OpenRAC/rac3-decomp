#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l02_001de99c.h"
#include "names/levels/single/d_l02_001de9d8.h"
#include "names/levels/single/d_l02_0021b460.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"
#include "vu0.h"

/* localdecomp:start func_L02_00351780 */
extern u16 *moby_groups[];
extern u8 *moby_array;
__asm__(".extern D_L02_001DE99C, 16");
extern s32 moby_group_total;

typedef struct {
    /* 0x000 */ u8 pad_00[0x2D8];
    /* 0x2D8 */ s32 unk_2D8;
} MobyGroupAlertClassVars;


/* Walks the moby's group list and sets the word at pvars +0x2D8 to 1 on every member of the same
   class as the moby. */
void moby_group_alert_class(struct Moby *moby) {
    u16 *entry;
    struct Moby *member;
    if (moby->group == 0xFF)
        return;
    entry = moby_groups[moby->group];
    /* An entry with the top bit set is the last one of the list. */
    while (moby->group != 0xFF && moby->group <= moby_group_total && entry != 0 &&
           ((s16)entry[-1] >= 0 || entry == moby_groups[moby->group])) {
        member = moby_array + ((*entry & 0x7FFF) << 8);
        if (member == 0)
            break;
        if (member->oclass == moby->oclass)
            ((MobyGroupAlertClassVars *)member->pvar)->unk_2D8 = 1;
        entry++;
    }
}
/* localdecomp:end func_L02_00351780 */

/* localdecomp:start func_L02_00351838 */
extern void vec_set_length(void *, void *, f32);
extern void fx_trail(void *, s32, void *, void *, s32, s32, s32, s32, f32, s32);

/* Draw callback of the thrown projectile: sets the two edges of its trail 1.5 units to either
   side, horizontally, and draws the trail from the recorded history. */
void thrower_projectile_trail_draw(struct Moby *moby) {
    struct ThrowerProjectileTrailVars *pvars = moby->pvar;
    struct ThrowerProjectileTrailOwnerVars *owner_pvars = moby->parent->pvar;
    vu0_v4 side;
    vec_sub_ba(&side, &pvars->unk_30, &moby->position);
    side.z = 0.0f;
    vec_set_length(&side, &side, 1.0f);
    vec_set_length(&side, &side, 1.5f);
    owner_pvars->unk_720 = side;
    owner_pvars->unk_720.w = 1.0f;
    vec_sub_ba(&side, &pvars->unk_30, &moby->position);
    side.z = 0.0f;
    vec_set_length(&side, &side, 1.0f);
    vec_set_length(&side, &side, -1.5f);
    owner_pvars->vertices = side;
    owner_pvars->vertices.w = 1.0f;
    fx_trail(&owner_pvars->vertices, 0x1E, owner_pvars->unk_310, owner_pvars->unk_510, owner_pvars->unk_914, owner_pvars->steps,
                      0x2096006B, 0x450030, owner_pvars->tex, 5);
}
/* localdecomp:end func_L02_00351838 */

/* localdecomp:start func_L02_00351950 */

typedef struct {
    s32 w[4];
} S_350840_V;

typedef struct {
    u8 pad0[0x310];
    vu0_q hist[32];
    S_350840_V slots[64];
    s32 unk_910;
    s32 head;
    s32 count;
} S_350840_Vars;

typedef struct {
    u8 pad0[0x68];
    S_350840_Vars *vars;
} S_350840_Pv;


extern void matrix_from_angles_xyz(S_350840_V *, S_350840_V *);

/* Records the projectile's position in the next slot of its 30-entry trail history, clears that
   slot's matrix angles and counts the entry, up to 30. */
void thrower_projectile_trail_record(struct Moby *moby) {
    S_350840_Vars *trail = (*(S_350840_Pv **)&moby->parent)->vars;
    S_350840_V angles;
    trail->unk_910 = 0;
    trail->head = (trail->head + 1) % 30;
    if (trail->count < 30) {
        trail->count++;
    }
    angles.w[0] = 0;
    angles.w[1] = 0;
    angles.w[2] = 0;
    angles.w[3] = 0;
    matrix_from_angles_xyz(&trail->slots[trail->head], &angles);
    *(trail->hist + trail->head) = *(vu0_q *)&moby->position;
}
/* localdecomp:end func_L02_00351950 */
