#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_14.h"
#include "names/us/levels/shared.h"
#include "structs/koros_records.h"

#include "vu0.h"
void koros_blast_breakable_destroy_us(struct KorosBlastBreakableRecord2 *a0);

/* localdecomp:start func_L14_0035BED8 */
typedef struct {
    vu0_v4 m;
    u8 *obj;
    s32 flags;
    s32 f28;
    f32 f2C;
    s32 f30;
} KorosBlastDamage;
extern u8 D_L14_001D66B0_0035BED8;
extern s32 D_L14_001D67B8_0035BED8;
extern void crate_debris_spawn_us(void *, s32, u8 *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 ball_damage_us(void *, s32, void *, void *, f32);
extern void skill_point_award(s32);
extern void bolts_drop_level(void *, s32, f32);
extern void koros_blast_breakable_particles_us(struct KorosBlastBreakableRecord2 *, f32, f32);
extern void moby_remove_us(void *);

/* Moby death or break routine: spawns debris, deals ball_damage at its position when the +0xE8
 * value is 1.0, counts breaks in a global (calling `skill_point_award` with 0x11 at 100), drops
 * bolts, then removes the moby. */
void koros_blast_breakable_destroy_us(struct KorosBlastBreakableRecord2 *a0) {
    KorosBlastDamage blk;
    vu0_v4 v;
    vu0_v4 *pv;
    KorosBlastDamage *pb;
    crate_debris_spawn_us(a0, 0x7FFF, &D_L14_001D66B0_0035BED8, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
    if (a0->unk_E8 == 1.0f) {
        pv = &v;
        pb = &blk;
        blk.f2C = 2.0f;
        blk.m = a0->unk_C0;
        blk.obj = a0;
        blk.f30 = 0;
        vec_set_length_us(pv, a0->unk_E0, 0.5f);
        *pv = a0->unk_10;
        blk.flags = 0x8000000;
        v.z += 1.1f;
        ball_damage_us(pv, 0x10, a0, pb, 1.4f);
    }
    D_L14_001D67B8_0035BED8 = D_L14_001D67B8_0035BED8 + 1;
    if (D_L14_001D67B8_0035BED8 >= 100) {
        skill_point_award(0x11);
    }
    bolts_drop_level(a0, 1, 0.0f);
    koros_blast_breakable_particles_us(a0, -0.06666667f, -0.16666667f);
    moby_remove_us(a0);
}
/* localdecomp:end func_L14_0035BED8 */
