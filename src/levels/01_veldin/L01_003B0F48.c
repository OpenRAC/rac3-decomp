#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_003B0F48 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B0F48;
typedef struct { V4_3B0F48 r[4]; } M4_3B0F48;
extern V4_3B0F48 D_L01_001E29C0;
extern u8 D_001DE5A0_sda[8];
__asm__(".extern D_001DE5A0_sda, 8");
extern void func_0043A778(void *, s32, void *);
extern void func_0043A6E0(void *, s32, void *);
extern void func_0040E828(void *, void *, void *);
extern void func_0040E620(void *dst, void *src, f32 s);
extern f32 func_0040E428(void *, void *);
extern s32 func_0040F550(s32, s32, f32);
extern void func_004518A0(void *, s32, f32, f32);

/* Draws a glow just off joint 11 when that joint faces the camera, brighter with the square of
   the facing value. */
void func_L01_003B0F48(void *moby) {
    V4_3B0F48 glow_pos;
    M4_3B0F48 joint_matrix;
    V4_3B0F48 offset;
    V4_3B0F48 to_camera;
    V4_3B0F48 forward;
    f32 facing;
    func_0043A778(moby, 11, &glow_pos);
    func_0043A6E0(moby, 11, &joint_matrix);
    func_0040E828(&offset, &D_001DE5A0_sda, &joint_matrix);
    vec_add_ba(&glow_pos, &glow_pos, &offset);
    vec_sub_ab(&to_camera, &D_L01_001E29C0, &glow_pos);
    func_0040E620(&to_camera, &to_camera, 1.0f);
    forward = joint_matrix.r[0];
    facing = func_0040E428(&to_camera, &forward);
    if (0.0f < facing) {
        facing = facing * facing;
        func_004518A0(&glow_pos, func_0040F550(0x806040, 0x80806040, facing), 0.5f, 0.1f);
    }
}
/* localdecomp:end func_L01_003B0F48 */

/* localdecomp:start func_L01_003B1040 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B1040;
typedef struct { V4_3B1040 r[4]; } M4_3B1040;
extern u8 D_001DE5D0_sda[8];
__asm__(".extern D_001DE5D0_sda, 8");
extern u8 D_001DE600_sda[8];
__asm__(".extern D_001DE600_sda, 8");
extern u8 D_001DE5C0_sda[8];
__asm__(".extern D_001DE5C0_sda, 8");
extern u8 D_001DE5B0_sda[8];
__asm__(".extern D_001DE5B0_sda, 8");
extern void func_0043A778(void *, s32, void *);
extern void func_0043A6E0(void *, s32, void *);
extern void func_0040E828(void *, void *, void *);
extern void func_004518A0(void *, s32, f32, f32);

/* Draws three glows at offsets from joint 8, each with its own color and two size values from
   tables. */
void func_L01_003B1040(void *moby) {
    V4_3B1040 glow_pos;
    M4_3B1040 joint_matrix;
    V4_3B1040 offset;
    s32 i;
    for (i = 0; i < 3; i++) {
        func_0043A778(moby, 8, &glow_pos);
        func_0043A6E0(moby, 8, &joint_matrix);
        func_0040E828(&offset, (V4_3B1040 *)D_001DE5D0_sda + i, &joint_matrix);
        vec_add_ab(&glow_pos, &glow_pos, &offset);
        func_004518A0(&glow_pos, ((s32 *)D_001DE600_sda)[i], ((f32 *)D_001DE5C0_sda)[i], ((f32 *)D_001DE5B0_sda)[i]);
    }
}
/* localdecomp:end func_L01_003B1040 */

/* localdecomp:start func_L01_003B1128 */
typedef struct { u8 p[0x80]; } E_3B1128;
extern E_3B1128 D_001A30B0[];
extern s16 *D_L01_0021DE20[];
extern u8 *D_L01_001E001C;
__asm__(".extern D_L01_001E001C, 16");
extern u8 *D_001E001C_sda;
__asm__(".extern D_001E001C_sda, 4");
extern s32 D_001E0058_sda;
__asm__(".extern D_001E0058_sda, 4");
extern void func_003A4F28(s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_003B0D48(void *);
extern void func_L01_003B0BD8(void *);
extern void func_003C2880(void *);
extern s32 func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Destroys the carrier: stops its sound, removes its pilot and group, breaks it apart, spawns an
   explosion and removes the moby. */
void func_L01_003B1128(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 sound_slot = *(s32 *)(pvars + 0x334);
    s16 *member;
    if (sound_slot != -1) {
        u8 *slot = (u8 *)&D_001A30B0[sound_slot];
        if (*(u8 **)(slot + 0xDC) == moby && *(slot + 0xD0) != 0) {
            func_003A4F28(sound_slot);
        }
    }
    *(s32 *)(pvars + 0x334) = -1;
    func_003A52A0(4, 0, moby);
    *(s32 *)(moby + 0x98) = 0;
    func_L01_003B0D48(moby);
    if (*(s32 *)(pvars + 0x2E0) != -1) {
        func_003C2880(D_001E001C_sda + (*(s32 *)(pvars + 0x2E0) << 8));
    }
    member = D_L01_0021DE20[*(s32 *)(pvars + 0x2E4)];
    while ((*(s32 *)(pvars + 0x2E4) & 0xFF) != 0xFF && D_001E0058_sda >= *(s32 *)(pvars + 0x2E4) && member != 0
           && (member[-1] >= 0 || member == D_L01_0021DE20[*(s32 *)(pvars + 0x2E4)])) {
        u8 *other = D_L01_001E001C + ((*(u16 *)member & 0x7FFF) << 8);
        if (other == 0) break;
        member++;
        func_003C2880(other);
    }
    func_L01_003B0BD8(moby);
    func_L01_003303B8(moby + 16, 0, 25, 20, 20, 20, 20, 0, 1.25f, 0.0f, 10.0f, 5.0f,
                      0, 1, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    func_003C2880(moby);
}
/* localdecomp:end func_L01_003B1128 */
