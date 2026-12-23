#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l02_001de99c.h"
#include "names/levels/single/d_l02_001de9d8.h"
#include "names/levels/single/d_l02_0021b460.h"
#include "vu0.h"

/* localdecomp:start func_L02_00351780 */
extern u16 *moby_groups[];
extern u8 *moby_array;
__asm__(".extern D_L02_001DE99C, 16");
extern s32 moby_group_total;

/* Walks the moby's group list and sets the word at pvars +0x2D8 to 1 on every member of the same
   class as the moby. */
void moby_group_alert_class(u8 *moby) {
    u16 *entry;
    u8 *member;
    if (moby[0x21] == 0xFF)
        return;
    entry = moby_groups[moby[0x21]];
    /* An entry with the top bit set is the last one of the list. */
    while (moby[0x21] != 0xFF && moby[0x21] <= moby_group_total && entry != 0 &&
           ((s16)entry[-1] >= 0 || entry == moby_groups[moby[0x21]])) {
        member = moby_array + ((*entry & 0x7FFF) << 8);
        if (member == 0)
            break;
        if (*(s16 *)(member + 0xAA) == *(s16 *)(moby + 0xAA))
            *(s32 *)(*(u8 **)(member + 0x68) + 0x2D8) = 1;
        entry++;
    }
}
/* localdecomp:end func_L02_00351780 */

/* localdecomp:start func_L02_00351838 */
extern void vec_set_length(void *, void *, f32);
extern void fx_trail(void *, s32, void *, void *, s32, s32, s32, s32, f32, s32);

/* Draw callback of the thrown projectile: sets the two edges of its trail 1.5 units to either
   side, horizontally, and draws the trail from the recorded history. */
void thrower_projectile_trail_draw(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *owner_pvars = *(u8 **)(*(u8 **)(moby + 0xB8) + 0x68);
    vu0_v4 side;
    vec_sub_ba(&side, pvars + 0x30, moby + 0x10);
    side.z = 0.0f;
    vec_set_length(&side, &side, 1.0f);
    vec_set_length(&side, &side, 1.5f);
    *(vu0_v4 *)(owner_pvars + 0x720) = side;
    *(f32 *)(owner_pvars + 0x72C) = 1.0f;
    vec_sub_ba(&side, pvars + 0x30, moby + 0x10);
    side.z = 0.0f;
    vec_set_length(&side, &side, 1.0f);
    vec_set_length(&side, &side, -1.5f);
    *(vu0_v4 *)(owner_pvars + 0x710) = side;
    *(f32 *)(owner_pvars + 0x71C) = 1.0f;
    fx_trail(owner_pvars + 0x710, 0x1E, owner_pvars + 0x310, owner_pvars + 0x510, *(s32 *)(owner_pvars + 0x914), *(s32 *)(owner_pvars + 0x918),
                      0x2096006B, 0x450030, *(f32 *)(owner_pvars + 0x910), 5);
}
/* localdecomp:end func_L02_00351838 */

/* localdecomp:start func_L02_00351950 */
typedef int u128_350840 __attribute__((mode(TI)));

typedef struct {
    s32 w[4];
} S_350840_V;

typedef struct {
    u8 pad0[0x310];
    u128_350840 hist[32];
    S_350840_V slots[64];
    s32 w910;
    s32 head;
    s32 count;
} S_350840_Vars;

typedef struct {
    u8 pad0[0x68];
    S_350840_Vars *vars;
} S_350840_Pv;

typedef struct {
    u8 pad0[0x10];
    u128_350840 pos;
    u8 pad20[0x98];
    S_350840_Pv *pv;
} ThrowerProjectileTrailMoby;

extern void matrix_from_angles_xyz(S_350840_V *, S_350840_V *);

/* Records the projectile's position in the next slot of its 30-entry trail history, clears that
   slot's matrix angles and counts the entry, up to 30. */
void thrower_projectile_trail_record(ThrowerProjectileTrailMoby *moby) {
    S_350840_Vars *trail = moby->pv->vars;
    S_350840_V angles;
    trail->w910 = 0;
    trail->head = (trail->head + 1) % 30;
    if (trail->count < 30) {
        trail->count++;
    }
    angles.w[0] = 0;
    angles.w[1] = 0;
    angles.w[2] = 0;
    angles.w[3] = 0;
    matrix_from_angles_xyz(&trail->slots[trail->head], &angles);
    *(trail->hist + trail->head) = moby->pos;
}
/* localdecomp:end func_L02_00351950 */
