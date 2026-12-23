#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "vu0.h"

/* localdecomp:start func_L01_00356BA8 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_356BA8;
typedef struct { V4_356BA8 r[4]; } TyhrranoidGunJointMatrix;
extern V4_356BA8 camera_position;
extern u8 D_001DD630_sda[8];
__asm__(".extern D_001DD630_sda, 8");
extern f32 D_001DD640_sda;
__asm__(".extern D_001DD640_sda, 4");
extern s32 D_001DD644_sda;
__asm__(".extern D_001DD644_sda, 4");
extern s32 D_001DD648_sda;
__asm__(".extern D_001DD648_sda, 4");
extern f32 D_001DD620_sda;
__asm__(".extern D_001DD620_sda, 4");
extern f32 D_001DD624_sda;
__asm__(".extern D_001DD624_sda, 4");
extern void func_0043A778(void *, s32, void *);
extern void func_0043A6E0(void *, s32, void *);
extern void func_0040E828(void *, void *, void *);
extern void func_0040E620(void *dst, void *src, f32 s);
extern f32 func_0040E428(void *, void *);
extern s32 func_0040F550(s32, s32, f32);
extern void func_004518A0(void *, s32, f32, f32);

/* Draw callback for the Tyhrranoid's gun: draws a glow just off joint 0 when the gun faces the
   camera enough, with color and strength rising with the square of that facing value. */
void tyhrranoid_gun_glow_draw(void *gun) {
    V4_356BA8 glow_pos;
    TyhrranoidGunJointMatrix joint_matrix;
    V4_356BA8 offset;
    V4_356BA8 to_camera;
    V4_356BA8 forward;
    f32 facing;
    func_0043A778(gun, 0, &glow_pos);
    func_0043A6E0(gun, 0, &joint_matrix);
    func_0040E828(&offset, &D_001DD630_sda, &joint_matrix);
    vec_add_ba(&glow_pos, &glow_pos, &offset);
    vec_sub_ab(&to_camera, &camera_position, &glow_pos);
    func_0040E620(&to_camera, &to_camera, 1.0f);
    forward = joint_matrix.r[0];
    facing = func_0040E428(&to_camera, &forward);
    if (D_001DD640_sda < facing) {
        facing = facing * facing;
        func_004518A0(&glow_pos, func_0040F550(D_001DD648_sda, D_001DD644_sda, facing), D_001DD624_sda, D_001DD620_sda);
    }
}
/* localdecomp:end func_L01_00356BA8 */
