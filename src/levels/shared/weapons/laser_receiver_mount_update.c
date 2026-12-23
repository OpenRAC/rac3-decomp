#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L04_003BA870 */
typedef int u128_3BA870 __attribute__((mode(TI)));
extern s32 moby_is_triggered(void *);
extern s32 class_sound_play(s32, s32, void *, s32);
extern f32 fast_atan2(f32, f32);
extern void refractor_spinner_update(void *, void *, void *, s32, s32);
extern void moby_update_bounds(void *);
extern void moby_ground_probe(void *);
extern u8 camera_transform_marcadia[];
extern void mat3_from_euler_vu0(u8 *, u8 *);
extern void laser_receiver_mount_stretch_strut(u8 *, u8 *);
extern f32 vec_distance_squared(void *, void *);
extern s32 level_current;

/* Update for a receiver mount: follows its parent receiver's position and heading, plays a sound
   once when the parent is triggered, spins its moving part and stretches its strut to the floor,
   or to the ceiling when upside down. On level 11 it copies the parent's full rotation. */
void laser_receiver_mount_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 stretch;
    if (*(u16 *)(moby + 0x34) & 0x80) {
        return;
    }
    if (moby[0x20] == 0) {
        *(s32 *)(pvars + 0xA0) = 0;
    }
    if (moby_is_triggered(*(void **)(moby + 0xB8)) != 0) {
        if (*(s32 *)(pvars + 0xA0) == 0) {
            class_sound_play(0, 0, moby, 0x1931);
            *(s32 *)(pvars + 0xA0) = 1;
        }
    } else {
        *(s32 *)(pvars + 0xA0) = 0;
    }
    *(u128_3BA870 *)(moby + 0x10) = *(u128_3BA870 *)(*(u8 **)(moby + 0xB8) + 0x10);
    if (*(f32 *)(moby + 0xF8) != fast_atan2(*(f32 *)(*(u8 **)(moby + 0xB8) + 0xC0), *(f32 *)(*(u8 **)(moby + 0xB8) + 0xC4))) {
        *(f32 *)(moby + 0xF8) = fast_atan2(*(f32 *)(*(u8 **)(moby + 0xB8) + 0xC0), *(f32 *)(*(u8 **)(moby + 0xB8) + 0xC4));
        mat3_from_euler_vu0(moby + 0xC0, moby + 0xF0);
    }
    if (level_current == 11) {
        u8 *p = *(u8 **)(moby + 0xB8);
        *(f32 *)(moby + 0xF8) = *(f32 *)(p + 0xF8);
        *(f32 *)(moby + 0xF0) = *(f32 *)(p + 0xF0);
        *(f32 *)(moby + 0xF4) = *(f32 *)(p + 0xF4);
        mat3_from_euler_vu0(moby + 0xC0, moby + 0xF0);
    }
    refractor_spinner_update(pvars, pvars + 4, pvars + 0x10, 0, moby_is_triggered(*(void **)(moby + 0xB8)));
    laser_receiver_mount_stretch_strut(moby, pvars);
    moby_update_bounds(moby);
    if (*(f32 *)(pvars + 0x88) != 0.0f) {
        stretch = *(f32 *)(pvars + 0x88) / 5000.0f * 1024.0f;
        *(f32 *)(moby + 0xC) += fabs_asm(stretch) * 0.55f;
        if (*(f32 *)(moby + 0xF0) == 3.1415927f) {
            stretch = -stretch;
        }
        *(f32 *)(moby + 8) += stretch * 0.5f;
    }
    if (moby[0x31] != 0) {
        if (vec_distance_squared(camera_transform_marcadia, moby + 0x10) < 576.0f) {
            moby_ground_probe(moby);
            moby[0x6F] = 0x16;
        }
    }
}
/* localdecomp:end func_L04_003BA870 */

/* localdecomp:start func_L04_003BAA98 */
typedef int u128_3BAA98 __attribute__((mode(TI)));
extern u8 *moby_spawn(s32, s32);
extern void refractor_spinner_init(u8 *, u8 *, void *, void *, s32);
extern void mat3_from_euler_vu0(u8 *, u8 *);
extern void laser_receiver_mount_init_strut(u8 *, u8 *);

/* Spawns the class 0x192F mount for a receiver and returns it, copying its placement; a negative
   value at receiver pvar +4 turns the mount upside down. */
u8 *laser_receiver_mount_spawn(u8 *receiver) {
    u8 *receiver_pvars = *(u8 **)(receiver + 0x68);
    u8 *mount = moby_spawn(0x192F, 0xC0);
    u8 *pvars;
    u8 *angles;
    if (mount != 0) {
        *(u8 **)(mount + 0xB8) = receiver;
        pvars = *(u8 **)(mount + 0x68);
        mount[0x30] = receiver[0x30];
        *(u16 *)(mount + 0x32) = *(u16 *)(receiver + 0x32);
        mount[0x31] = receiver[0x31];
        mount[0x20] = 1;
        *(long *)(mount + 0x38) = *(long *)(receiver + 0x38);
        *(u128_3BAA98 *)(mount + 0x10) = *(u128_3BAA98 *)(receiver + 0x10);
        refractor_spinner_init(mount, pvars, pvars + 4, pvars + 0x10, 0);
        laser_receiver_mount_init_strut(mount, pvars);
        angles = mount + 0xF0;
        qzero(mount + 0xF0);
        *(f32 *)(mount + 0xF8) = *(f32 *)(receiver + 0xF8);
        if (*(s32 *)(receiver_pvars + 4) < 0) {
            *(f32 *)(mount + 0xF0) = 3.1415927f;
            *(f32 *)(pvars + 8) = -*(f32 *)(pvars + 8);
        }
        mat3_from_euler_vu0(mount + 0xC0, angles);
        *(u16 *)(mount + 0x34) |= 0x104;
        *(s32 *)(pvars + 0xA0) = 0;
    }
    return mount;
}
/* localdecomp:end func_L04_003BAA98 */

/* localdecomp:start func_L04_003BAB98 */
extern void moby_joint_point_local(u8 *, s32, void *);
extern void joint_layer_hook(u8 *, s32, void *);
extern void fill_words(void *, s32, s32);

/* Sets up the mount's strut: records the rest height of the joint at class point 1 and hooks a
   cleared joint layer there. */
void laser_receiver_mount_init_strut(u8 *moby, u8 *pvars) {
    f32 joint_pos[4];
    moby_joint_point_local(moby, 1, joint_pos);
    *(s32 *)(pvars + 0xC) = 0;
    *(f32 *)(pvars + 8) = joint_pos[2];
    qzero(pvars + 0x90);
    fill_words(pvars + 0x50, 0, 0x40);
    joint_layer_hook(moby, 1, pvars + 0x50);
}
/* localdecomp:end func_L04_003BAB98 */

/* localdecomp:start func_L04_003BAC10 */
typedef int u128_3BAC10 __attribute__((mode(TI)));
extern f32 vec_distance_squared(void *, void *);
extern f32 ground_l04_height_below(void *);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern s32 level_current;
extern u8 zero_vector[8];

/* When the mount has moved, measures the gap between its strut and the floor (the ceiling if
   upside down), limits it to 3 units either way and stores it as the strut's stretch. On level
   11 the stored stretch is zeroed. */
void laser_receiver_mount_stretch_strut(u8 *moby, u8 *pvars) {
    f32 gap;
    s32 level;
    if (vec_distance_squared(moby + 0x10, pvars + 0x90) < 0.001f) {
        return;
    }
    if (*(f32 *)(moby + 0xF0) == 3.1415927f) {
        gap = *(f32 *)(moby + 0x18) - ground_l04_height_below(moby + 0x10) - *(f32 *)(pvars + 8);
    } else {
        gap = raycast_down_height_front(moby + 0x10, 0, 0, 0.5f) - *(f32 *)(moby + 0x18) - *(f32 *)(pvars + 8);
    }
    if (gap > 3.0f) {
        gap = 3.0f;
    } else if (gap < -3.0f) {
        gap = -3.0f;
    }
    level = level_current;
    *(f32 *)(pvars + 0x88) = *(f32 *)(pvars + 0xC) = gap * (1024.0f / *(f32 *)(moby + 0x2C));
    if (level == 11) {
        *(f32 *)(pvars + 0x88) = 0.0f;
        *(u128_3BAC10 *)(pvars + 0x70) = *(u128_3BAC10 *)zero_vector;
    }
    *(u128_3BAC10 *)(pvars + 0x90) = *(u128_3BAC10 *)(moby + 0x10);
}
/* localdecomp:end func_L04_003BAC10 */

/* localdecomp:start func_L04_003BAD68 */
typedef int u128_3BAD68 __attribute__((mode(TI)));
extern s32 moby_is_triggered(void *);
extern s32 class_sound_play(s32, s32, void *, s32);
extern f32 fast_atan2(f32, f32);
extern void refractor_spinner_update(void *, void *, void *, s32, s32);
extern void moby_update_bounds(void *);
extern void moby_ground_probe(void *);
extern void laser_receiver_second_mount_stretch_strut(u8 *, u8 *);
extern u8 camera_transform_marcadia[];

/* Update for a receiver mount: follows its parent receiver's position and heading, plays a sound
   once when the parent is triggered, spins its moving part and stretches its strut to the floor,
   or to the ceiling when upside down. */
void laser_receiver_second_mount_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *p;
    f32 stretch;
    if (*(u16 *)(moby + 0x34) & 0x80) {
        return;
    }
    if (moby[0x20] == 0) {
        *(s32 *)(pvars + 0xA0) = 0;
    }
    if (moby_is_triggered(*(void **)(moby + 0xB8)) != 0) {
        if (*(s32 *)(pvars + 0xA0) == 0) {
            class_sound_play(0, 0, moby, 0x1931);
            *(s32 *)(pvars + 0xA0) = 1;
        }
    } else {
        *(s32 *)(pvars + 0xA0) = 0;
    }
    *(u128_3BAD68 *)(moby + 0x10) = *(u128_3BAD68 *)(*(u8 **)(moby + 0xB8) + 0x10);
    if (*(f32 *)(moby + 0xF8) != fast_atan2(*(f32 *)(*(u8 **)(moby + 0xB8) + 0xC0), *(f32 *)(*(u8 **)(moby + 0xB8) + 0xC4))) {
        *(f32 *)(moby + 0xF8) = fast_atan2(*(f32 *)(*(u8 **)(moby + 0xB8) + 0xC0), *(f32 *)(*(u8 **)(moby + 0xB8) + 0xC4));
        mat3_from_euler_vu0(moby + 0xC0, moby + 0xF0);
    }
    refractor_spinner_update(pvars, pvars + 4, pvars + 0x10, 0, moby_is_triggered(*(void **)(moby + 0xB8)));
    laser_receiver_second_mount_stretch_strut(moby, pvars);
    moby_update_bounds(moby);
    if (*(f32 *)(pvars + 0x88) != 0.0f) {
        stretch = *(f32 *)(pvars + 0x88) / 5000.0f * 1024.0f;
        *(f32 *)(moby + 0xC) += fabs_asm(stretch) * 0.55f;
        if (*(f32 *)(moby + 0xF0) == 3.1415927f) {
            stretch = -stretch;
        }
        *(f32 *)(moby + 8) += stretch * 0.5f;
    }
    if (moby[0x31] != 0) {
        if (vec_distance_squared(camera_transform_marcadia, moby + 0x10) < 576.0f) {
            moby_ground_probe(moby);
            moby[0x6F] = 0x16;
        }
    }
}
/* localdecomp:end func_L04_003BAD68 */

/* localdecomp:start func_L04_003BAF58 */
typedef int u128_3BAF58 __attribute__((mode(TI)));
extern void laser_receiver_second_mount_init_strut(u8 *, u8 *);

/* Spawns the class 0x1930 mount for a receiver and returns it, copying its placement; a negative
   value at receiver pvar +8 turns the mount upside down. */
u8 *laser_receiver_second_mount_spawn(u8 *receiver) {
    u8 *receiver_pvars = *(u8 **)(receiver + 0x68);
    u8 *mount = moby_spawn(0x1930, 0xC0);
    u8 *pvars;
    u8 *angles;
    if (mount != 0) {
        *(u8 **)(mount + 0xB8) = receiver;
        pvars = *(u8 **)(mount + 0x68);
        mount[0x30] = receiver[0x30];
        *(u16 *)(mount + 0x32) = *(u16 *)(receiver + 0x32);
        mount[0x31] = receiver[0x31];
        mount[0x20] = 1;
        *(long *)(mount + 0x38) = *(long *)(receiver + 0x38);
        *(u128_3BAF58 *)(mount + 0x10) = *(u128_3BAF58 *)(receiver + 0x10);
        refractor_spinner_init(mount, pvars, pvars + 4, pvars + 0x10, 0);
        laser_receiver_second_mount_init_strut(mount, pvars);
        angles = mount + 0xF0;
        qzero(mount + 0xF0);
        *(f32 *)(mount + 0xF8) = *(f32 *)(receiver + 0xF8);
        if (*(s32 *)(receiver_pvars + 8) < 0) {
            *(f32 *)(mount + 0xF0) = 3.1415927f;
            *(f32 *)(pvars + 8) = -*(f32 *)(pvars + 8);
        }
        mat3_from_euler_vu0(mount + 0xC0, angles);
        *(u16 *)(mount + 0x34) |= 0x104;
        *(s32 *)(pvars + 0xA0) = 0;
    }
    return mount;
}
/* localdecomp:end func_L04_003BAF58 */

/* localdecomp:start func_L04_003BB058 */
extern void moby_joint_point_local(u8 *, s32, void *);
extern void joint_layer_hook(u8 *, s32, void *);
extern void fill_words(void *, s32, s32);

/* Sets up the mount's strut: records the rest height of the joint at class point 1 and hooks a
   cleared joint layer there. */
void laser_receiver_second_mount_init_strut(u8 *moby, u8 *pvars) {
    f32 joint_pos[4];
    moby_joint_point_local(moby, 1, joint_pos);
    *(s32 *)(pvars + 0xC) = 0;
    *(f32 *)(pvars + 8) = joint_pos[2];
    qzero(pvars + 0x90);
    fill_words(pvars + 0x50, 0, 0x40);
    joint_layer_hook(moby, 1, pvars + 0x50);
}
/* localdecomp:end func_L04_003BB058 */

/* localdecomp:start func_L04_003BB0D0 */
typedef int u128_3BB0D0 __attribute__((mode(TI)));
extern f32 vec_distance_squared(void *, void *);
extern f32 ground_l04_height_below(void *);
extern f32 raycast_down_height_front(void *, s32, s32, f32);

/* When the mount has moved, measures the gap between its strut and the floor (the ceiling if
   upside down), limits it to 3 units either way and stores it as the strut's stretch. */
void laser_receiver_second_mount_stretch_strut(u8 *moby, u8 *pvars) {
    f32 gap;
    if (vec_distance_squared(moby + 0x10, pvars + 0x90) < 0.001f) {
        return;
    }
    if (*(f32 *)(moby + 0xF0) == 3.1415927f) {
        gap = *(f32 *)(moby + 0x18) - ground_l04_height_below(moby + 0x10) - *(f32 *)(pvars + 8);
    } else {
        gap = raycast_down_height_front(moby + 0x10, 0, 0, 0.5f) - *(f32 *)(moby + 0x18) - *(f32 *)(pvars + 8);
    }
    if (gap > 3.0f) {
        gap = 3.0f;
    } else if (gap < -3.0f) {
        gap = -3.0f;
    }
    *(f32 *)(pvars + 0x88) = *(f32 *)(pvars + 0xC) = gap * (1024.0f / *(f32 *)(moby + 0x2C));
    *(u128_3BB0D0 *)(pvars + 0x90) = *(u128_3BB0D0 *)(moby + 0x10);
}
/* localdecomp:end func_L04_003BB0D0 */
