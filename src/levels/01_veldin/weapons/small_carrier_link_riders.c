#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_003BE1C8 */
typedef struct { u8 p0[0x68]; u8 *f68; } O;
typedef struct { u8 p0[0x324]; s32 f324; s32 f328; u8 p32C[8]; s32 f334; u8 p338[0xC]; s32 f344; } P;
extern u8 *D_L01_001E001C_E1C8_a;
__asm__(".extern D_L01_001E001C_E1C8_a, 16");
extern u8 *D_L01_001E001C_E1C8_b;
__asm__(".extern D_L01_001E001C_E1C8_b, 16");
extern s32 D_001E0058_sda;
__asm__(".extern D_001E0058_sda, 4");
extern s16 *D_L01_0021DE20[];
extern void func_L01_003BD608(void *, void *);

/* Links a carrier to its pilot and passenger group by moby index, storing the carrier's index in
   the pilot and in every member, then seats them. */
void func_L01_003BE1C8(O *carrier, O *pilot, s32 group) {
    P *pvars = (P *)carrier->f68;
    s16 *member;
    if (pilot != 0) {
        P *pilot_pvars = (P *)pilot->f68;
        pvars->f324 = ((u8 *)pilot - D_L01_001E001C_E1C8_a) >> 8;
        pilot_pvars->f344 = ((u8 *)carrier - D_L01_001E001C_E1C8_a) >> 8;
    }
    pvars->f328 = group;
    member = D_L01_0021DE20[group];
    while ((pvars->f328 & 0xFF) != 0xFF && pvars->f328 <= D_001E0058_sda && member != 0 && (member[-1] >= 0 || member == D_L01_0021DE20[pvars->f328])) {
        O *rider = (O *)(D_L01_001E001C_E1C8_b + ((*(u16 *)member & 0x7FFF) << 8));
        member++;
        if (rider == 0) break;
        ((P *)rider->f68)->f334 = ((u8 *)carrier - D_L01_001E001C_E1C8_b) >> 8;
    }
    func_L01_003BD608(carrier, pvars);
}
/* localdecomp:end func_L01_003BE1C8 */

/* localdecomp:start func_L01_003BE2B0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3BE2B0;
extern V4_3BE2B0 D_L01_001E29C0;
extern f32 D_001DEA64_sda;
__asm__(".extern D_001DEA64_sda, 4");
extern void func_0043A778(void *, s32, void *);
extern void func_0040E620(void *dst, void *src, f32 s);
extern void func_003CCC20(f32, void *, void *, void *, void *);

/* Probably fires a shot from the smaller carrier's gun: it starts at joint 11, nudged toward the
   camera, and heads along the line from joint 12 to joint 11 at 0.7 a frame. The second argument
   is passed through to the spawner. */
void func_L01_003BE2B0(u8 *moby, void *a1) {
    V4_3BE2B0 rear_joint;
    V4_3BE2B0 front_joint;
    V4_3BE2B0 muzzle_pos;
    V4_3BE2B0 velocity;
    u8 *pvars = *(u8 **)(moby + 0x68);
    func_0043A778(moby, 12, &rear_joint);
    func_0043A778(moby, 11, &front_joint);
    vec_sub_ba(&muzzle_pos, &D_L01_001E29C0, &front_joint);
    func_0040E620(&muzzle_pos, &muzzle_pos, D_001DEA64_sda);
    vec_add_ba(&muzzle_pos, &muzzle_pos, &front_joint);
    vec_sub_ab(&velocity, &front_joint, &rear_joint);
    func_0040E620(&velocity, &velocity, 0.70000005f);
    func_003CCC20((f32)pvars[0x44], moby, &muzzle_pos, &velocity, a1);
}
/* localdecomp:end func_L01_003BE2B0 */
