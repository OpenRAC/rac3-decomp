#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/vidcomic/vidcomic_missile_move.h"

/* declared by functions of L30_0034EB98.c, which this file was cut from */
extern void moby_set_state(void *, s32, s32);
typedef struct { u8 pad[0x4]; s32 x4; f32 x8; f32 xC; u8 pad10[0x30 - 0x10]; u8 x30[1]; } VidcomicMissileVars;
typedef struct { u8 pad[0x10]; u8 x10[0x10]; u8 x20; u8 pad21[0x34 - 0x21]; u16 x34; u8 pad36[0x68 - 0x36]; VidcomicMissileVars *x68; u8 pad6C[0x98 - 0x6C]; s32 x98; } VidcomicMissile;
extern void vidcomic_missile_move(VidcomicMissile *);

/* localdecomp:start func_L30_003509A8 */
#include "vu0.h"
extern s32 coll_sphere_push(f32 *, s32, u8 *, f32);
__asm__(".extern D_L30_001DD730, 4");
extern f32 vidcomic_missile_hit_radius;
extern s32 vidcomic_coll_hit_moby __attribute__((section(".data")));
typedef struct { u8 pad0[0x1B24]; s32 held_gadget; u8 pad1B28[0x25C0 - 0x1B28]; s32 body_moby; } hero_T;
extern hero_T hero;
/* Moves the shot by its velocity and checks it against the world with a sphere. A hit on
   anything but the hero or the gadget he holds switches it to state 1 (explode). */
void vidcomic_missile_move(VidcomicMissile *moby) {
    vec_add_ab(moby->x10, moby->x10, moby->x68->x30);
    if (coll_sphere_push((f32 *)moby->x10, 0x10, (u8 *)moby, vidcomic_missile_hit_radius) != 0) {
        s32 hit_moby = vidcomic_coll_hit_moby;
        if (hit_moby == 0 || (hit_moby != hero.body_moby && hit_moby != hero.held_gadget)) {
            moby_set_state(moby, 1, -1);
        }
    }
}
/* localdecomp:end func_L30_003509A8 */
