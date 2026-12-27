#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_0021de20.h"
#include "names/variants/levels/01_veldin/weapons/small_carrier_link_riders.h"
#include "pvars/veldin.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L01_003BE1C8 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x68];
    /* 0x68 */ u8 *unk_68;
} O;
typedef struct {
    /* 0x000 */ u8 unk_00[0x324];
    /* 0x324 */ s32 unk_324;
    /* 0x328 */ s32 moby_group;
    /* 0x32C */ u8 unk_32C[8];
    /* 0x334 */ s32 unk_334;
    /* 0x338 */ u8 unk_338[0xC];
    /* 0x344 */ s32 unk_344;
} P;
extern u8 *moby_array_E1C8_a;
__asm__(".extern D_L01_001E001C_E1C8_a, 16");
extern u8 *moby_array_E1C8_b;
__asm__(".extern D_L01_001E001C_E1C8_b, 16");
extern s32 moby_group_total;
__asm__(".extern D_001E0058_sda, 4");
extern s16 *moby_groups[];
extern void small_carrier_seat_riders(void *, void *);

/* Links a carrier to its pilot and passenger group by moby index, storing the carrier's index in
   the pilot and in every member, then seats them. */
void small_carrier_link_riders(O *carrier, O *pilot, s32 group) {
    P *pvars = (P *)carrier->unk_68;
    s16 *member;
    if (pilot != 0) {
        P *pilot_pvars = (P *)pilot->unk_68;
        pvars->unk_324 = ((u8 *)pilot - moby_array_E1C8_a) >> 8;
        pilot_pvars->unk_344 = ((u8 *)carrier - moby_array_E1C8_a) >> 8;
    }
    pvars->moby_group = group;
    member = moby_groups[group];
    while ((pvars->moby_group & 0xFF) != 0xFF && pvars->moby_group <= moby_group_total && member != 0 && (member[-1] >= 0 || member == moby_groups[pvars->moby_group])) {
        O *rider = (O *)(moby_array_E1C8_b + ((*(u16 *)member & 0x7FFF) << 8));
        member++;
        if (rider == 0) break;
        ((P *)rider->unk_68)->unk_334 = ((u8 *)carrier - moby_array_E1C8_b) >> 8;
    }
    small_carrier_seat_riders(carrier, pvars);
}
/* localdecomp:end func_L01_003BE1C8 */

/* localdecomp:start func_L01_003BE2B0 */
extern vu0_v4 camera_position;
extern f32 D_001DEA64_sda;
__asm__(".extern D_001DEA64_sda, 4");
extern void func_0043A778(void *, s32, void *);
extern void func_0040E620(void *dst, void *src, f32 s);
extern void func_003CCC20(f32, void *, void *, void *, void *);

/* Probably fires a shot from the smaller carrier's gun: it starts at joint 11, nudged toward the
   camera, and heads along the line from joint 12 to joint 11 at 0.7 a frame. The second argument
   is passed through to the spawner. */
void small_carrier_fire_shot(struct Moby *moby, void *a1) {
    vu0_v4 rear_joint;
    vu0_v4 front_joint;
    vu0_v4 muzzle_pos;
    vu0_v4 velocity;
    struct SmallCarrierFireShotVars *pvars = moby->pvar;
    func_0043A778(moby, 12, &rear_joint);
    func_0043A778(moby, 11, &front_joint);
    vec_sub_ba(&muzzle_pos, &camera_position, &front_joint);
    func_0040E620(&muzzle_pos, &muzzle_pos, D_001DEA64_sda);
    vec_add_ba(&muzzle_pos, &muzzle_pos, &front_joint);
    vec_sub_ab(&velocity, &front_joint, &rear_joint);
    func_0040E620(&velocity, &velocity, 0.70000005f);
    func_003CCC20((f32)pvars->damage.damage, moby, &muzzle_pos, &velocity, a1);
}
/* localdecomp:end func_L01_003BE2B0 */
