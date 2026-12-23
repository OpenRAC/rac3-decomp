#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

typedef struct VidcomicHeroWeaponView {
    u8 pad0[0x1B04];
    s32 x1B04;
    u8 pad1[0x1B24 - 0x1B08];
    u8 *x1B24;
    u8 pad2[0x25C0 - 0x1B28];
    u8 *x25C0;
} VidcomicHeroWeaponView;

typedef struct {
    u8 pad0[0x25C0];
    u8 *p25C0;
    s32 w25C4;
} VidcomicHeroStateView;

extern VidcomicHeroStateView hero;
extern u8 *moby_spawn(s32, s32);
extern void hero_anim_set(s32, s32, f32);
extern s32 hero_change_state_vidcomic(s32, s32);

typedef struct {
    u8 pad0[0x43];
    u8 b43;
} VidcomicRecoilBody;
typedef struct {
    u8 pad0[0xC08];
    s32 w_C08;
    u8 pad1[0x1AC0 - 0xC0C];
    s32 w_1AC0;
    u8 pad2[0x25C0 - 0x1AC4];
    VidcomicRecoilBody *p_25C0;
    s32 w_25C4;
    u8 pad3[0x25CC - 0x25C8];
    s32 w_25CC;
    u8 pad4[0x25E9 - 0x25D0];
    u8 b_25E9;
    u8 pad5[0x25EB - 0x25EA];
    u8 b_25EB;
} VidcomicHeroRecoilView;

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
