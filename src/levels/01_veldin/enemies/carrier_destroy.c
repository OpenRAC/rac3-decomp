#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_0021de20.h"
#include "names/variants/levels/01_veldin/enemies/carrier_destroy.h"
#include "vu0.h"

/* localdecomp:start func_L01_003B0F48 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B0F48;
typedef struct { V4_3B0F48 r[4]; } CarrierJointMatrix;
extern V4_3B0F48 camera_position;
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
void carrier_muzzle_glow_draw(void *moby) {
    V4_3B0F48 glow_pos;
    CarrierJointMatrix joint_matrix;
    V4_3B0F48 offset;
    V4_3B0F48 to_camera;
    V4_3B0F48 forward;
    f32 facing;
    func_0043A778(moby, 11, &glow_pos);
    func_0043A6E0(moby, 11, &joint_matrix);
    func_0040E828(&offset, &D_001DE5A0_sda, &joint_matrix);
    vec_add_ba(&glow_pos, &glow_pos, &offset);
    vec_sub_ab(&to_camera, &camera_position, &glow_pos);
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
void carrier_joint_glows_draw(void *moby) {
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
typedef struct { u8 p[0x80]; } CarrierSoundSlot;
extern CarrierSoundSlot sound_slots_base[];
extern s16 *moby_groups[];
extern u8 *moby_array;
__asm__(".extern D_L01_001E001C, 16");
extern u8 *moby_array_sda;
__asm__(".extern D_001E001C_sda, 4");
extern s32 moby_group_total;
__asm__(".extern D_001E0058_sda, 4");
extern void sound_stop(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void carrier_flag_group_mobys(void *);
extern void carrier_break_apart(void *);
extern void moby_remove(void *);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Destroys the carrier: stops its sound, removes its pilot and group, breaks it apart, spawns an
   explosion and removes the moby. */
void carrier_destroy(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 sound_slot = *(s32 *)(pvars + 0x334);
    s16 *member;
    if (sound_slot != -1) {
        u8 *slot = (u8 *)&sound_slots_base[sound_slot];
        if (*(u8 **)(slot + 0xDC) == moby && *(slot + 0xD0) != 0) {
            sound_stop(sound_slot);
        }
    }
    *(s32 *)(pvars + 0x334) = -1;
    moby_play_sound(4, 0, moby);
    *(s32 *)(moby + 0x98) = 0;
    carrier_flag_group_mobys(moby);
    if (*(s32 *)(pvars + 0x2E0) != -1) {
        moby_remove(moby_array_sda + (*(s32 *)(pvars + 0x2E0) << 8));
    }
    member = moby_groups[*(s32 *)(pvars + 0x2E4)];
    while ((*(s32 *)(pvars + 0x2E4) & 0xFF) != 0xFF && moby_group_total >= *(s32 *)(pvars + 0x2E4) && member != 0
           && (member[-1] >= 0 || member == moby_groups[*(s32 *)(pvars + 0x2E4)])) {
        u8 *other = moby_array + ((*(u16 *)member & 0x7FFF) << 8);
        if (other == 0) break;
        member++;
        moby_remove(other);
    }
    carrier_break_apart(moby);
    explosion_spawn(moby + 16, 0, 25, 20, 20, 20, 20, 0, 1.25f, 0.0f, 10.0f, 5.0f,
                      0, 1, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    moby_remove(moby);
}
/* localdecomp:end func_L01_003B1128 */
