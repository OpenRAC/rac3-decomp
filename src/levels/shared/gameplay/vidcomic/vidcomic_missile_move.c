#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/gameplay_types.h"
#include "structs/moby.h"

/* declared by functions of L30_0034EB98.c, which this file was cut from */
extern void moby_set_state(void *, s32, s32);
extern void vidcomic_missile_move(struct Moby *);

/* localdecomp:start func_L30_003509A8 */
#include "vu0.h"
extern s32 coll_sphere_push(f32 *, s32, u8 *, f32);
__asm__(".extern D_L30_001DD730, 4");
extern f32 vidcomic_missile_hit_radius;
extern s32 vidcomic_coll_hit_moby __attribute__((section(".data")));
extern struct Hero hero;
/* Moves the shot by its velocity and checks it against the world with a sphere. A hit on
   anything but the hero or the gadget he holds switches it to state 1 (explode). */
void vidcomic_missile_move(struct Moby *moby) {
    vec_add_ab(&moby->position, &moby->position, ((VidcomicMissileTrailVidcomicMissileVars *)moby->pvar)->unk_30);
    if (coll_sphere_push((f32 *)&moby->position, 0x10, (u8 *)moby, vidcomic_missile_hit_radius) != 0) {
        s32 hit_moby = vidcomic_coll_hit_moby;
        if (hit_moby == 0 || (hit_moby != (s32)hero.body_moby && hit_moby != (s32)hero.vidcomic_weapon_moby)) {
            moby_set_state(moby, 1, -1);
        }
    }
}
/* localdecomp:end func_L30_003509A8 */
