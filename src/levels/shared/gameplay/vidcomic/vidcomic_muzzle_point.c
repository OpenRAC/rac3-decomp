#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "structs/hero.h"


/* localdecomp:start func_L30_004E6A48 */
#include "vu0.h"
extern f32 vidcomic_muzzle_height;
__asm__(".extern D_L30_001DBFC8, 4");
extern f32 vidcomic_muzzle_height_state_a3;
__asm__(".extern D_L30_001DBFCC, 4");
extern f32 vidcomic_muzzle_distance;
__asm__(".extern D_L30_001DBFD0, 4");
extern s32 hero_moby[];
extern u8 hero_position[];
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);

/* Writes to out the point the vid-comic hero's shot starts from: a fixed distance from his
   position along the aim angle, raised by a height that differs in state 0xA3. */
void vidcomic_muzzle_point(void *out, f32 angle) {
    vu0_v4 offset;

    offset.x = fast_cos(angle) * vidcomic_muzzle_distance;
    offset.z = fast_sin(angle) * vidcomic_muzzle_distance;
    offset.z += hero_moby[1] == 0xA3 ? vidcomic_muzzle_height_state_a3 : vidcomic_muzzle_height;
    vec_add_ab(out, hero_position, &offset);
}
/* localdecomp:end func_L30_004E6A48 */
