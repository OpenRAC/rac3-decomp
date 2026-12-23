#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "vu0.h"

/* localdecomp:start func_L01_003BE3D0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3BE3D0;
typedef struct { V4_3BE3D0 r[4]; } JointGlowMatrix;
extern V4_3BE3D0 camera_position;
extern u8 D_001DEB00_sda[8];
__asm__(".extern D_001DEB00_sda, 8");
extern f32 D_001DEB10_sda;
__asm__(".extern D_001DEB10_sda, 4");
extern s32 D_001DEB14_sda;
__asm__(".extern D_001DEB14_sda, 4");
extern s32 D_001DEB18_sda;
__asm__(".extern D_001DEB18_sda, 4");
extern f32 D_001DEAF0_sda;
__asm__(".extern D_001DEAF0_sda, 4");
extern f32 D_001DEAF4_sda;
__asm__(".extern D_001DEAF4_sda, 4");
extern void func_0043A778(void *, s32, void *);
extern void func_0043A6E0(void *, s32, void *);
extern void func_0040E828(void *, void *, void *);
extern void func_0040E620(void *dst, void *src, f32 s);
extern f32 func_0040E428(void *, void *);
extern s32 func_0040F550(s32, s32, f32);
extern void func_004518A0(void *, s32, f32, f32);

/* Draws a glow at the moby's point 11 when the joint's forward axis faces the camera closely
   enough: the more directly it points at the camera, the further the color is blended towards
   the bright one. */
void moby_joint_glow_draw(void *moby) {
    V4_3BE3D0 glow_position;
    JointGlowMatrix joint_matrix;
    V4_3BE3D0 offset;
    V4_3BE3D0 to_camera;
    V4_3BE3D0 joint_forward;
    f32 facing;
    func_0043A778(moby, 11, &glow_position);
    func_0043A6E0(moby, 11, &joint_matrix);
    func_0040E828(&offset, &D_001DEB00_sda, &joint_matrix);
    vec_add_ba(&glow_position, &glow_position, &offset);
    vec_sub_ab(&to_camera, &camera_position, &glow_position);
    func_0040E620(&to_camera, &to_camera, 1.0f);
    joint_forward = joint_matrix.r[0];
    facing = func_0040E428(&to_camera, &joint_forward);
    if (D_001DEB10_sda < facing) {
        facing = facing * facing;
        func_004518A0(&glow_position, func_0040F550(D_001DEB18_sda, D_001DEB14_sda, facing), D_001DEAF4_sda, D_001DEAF0_sda);
    }
}
/* localdecomp:end func_L01_003BE3D0 */

/* localdecomp:start func_L01_003BE4B0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3BE4B0;
typedef struct { V4_3BE4B0 r[4]; } JointSpriteMatrix;
extern u8 D_001DEB40_sda[8];
__asm__(".extern D_001DEB40_sda, 8");
extern u8 D_001DEB70_sda[8];
__asm__(".extern D_001DEB70_sda, 8");
extern u8 D_001DEB30_sda[8];
__asm__(".extern D_001DEB30_sda, 8");
extern u8 D_001DEB20_sda[8];
__asm__(".extern D_001DEB20_sda, 8");
extern void func_0043A778(void *, s32, void *);
extern void func_0043A6E0(void *, s32, void *);
extern void func_0040E828(void *, void *, void *);
extern void func_004518A0(void *, s32, f32, f32);

/* Draws three glow sprites at the moby's point 8, each with its own offset in the joint's space,
   color and two sizes. */
void moby_joint_sprites_draw(void *moby) {
    V4_3BE4B0 sprite_position;
    JointSpriteMatrix joint_matrix;
    V4_3BE4B0 offset;
    s32 i;
    for (i = 0; i < 3; i++) {
        func_0043A778(moby, 8, &sprite_position);
        func_0043A6E0(moby, 8, &joint_matrix);
        func_0040E828(&offset, (V4_3BE4B0 *)D_001DEB40_sda + i, &joint_matrix);
        vec_add_ab(&sprite_position, &sprite_position, &offset);
        func_004518A0(&sprite_position, ((s32 *)D_001DEB70_sda)[i], ((f32 *)D_001DEB30_sda)[i], ((f32 *)D_001DEB20_sda)[i]);
    }
}
/* localdecomp:end func_L01_003BE4B0 */
