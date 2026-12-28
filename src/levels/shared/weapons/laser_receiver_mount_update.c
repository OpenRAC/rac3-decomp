#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"
#include "vu0.h"

/* localdecomp:start func_L04_003BA870 */
extern s32 moby_is_triggered(void *);
extern s32 class_sound_play(s32, s32, void *, s32);
extern f32 fast_atan2(f32, f32);
extern void refractor_spinner_update(void *, void *, void *, s32, s32);
extern void moby_update_bounds(void *);
extern void moby_ground_probe(void *);
extern u8 camera_transform_marcadia[];
extern void mat3_from_euler_vu0(u8 *, u8 *);
extern void laser_receiver_mount_stretch_strut(struct Moby *, struct LaserReceiverVars *);
extern f32 vec_distance_squared(void *, void *);
extern s32 level_current;

/* Update for a receiver mount: follows its parent receiver's position and heading, plays a sound
   once when the parent is triggered, spins its moving part and stretches its strut to the floor,
   or to the ceiling when upside down. On level 11 it copies the parent's full rotation. */
void laser_receiver_mount_update(struct Moby *moby) {
    struct LaserReceiverVars *pvars = moby->pvar;
    f32 stretch;
    if (moby->mode_flags & 0x80) {
        return;
    }
    if (moby->state == 0) {
        pvars->unk_A0 = 0;
    }
    if (moby_is_triggered(moby->parent) != 0) {
        if (pvars->unk_A0 == 0) {
            class_sound_play(0, 0, moby, 0x1931);
            pvars->unk_A0 = 1;
        }
    } else {
        pvars->unk_A0 = 0;
    }
    moby->position = moby->parent->position;
    if (moby->rotation.z != fast_atan2(moby->parent->matrix[0].x, moby->parent->matrix[0].y)) {
        moby->rotation.z = fast_atan2(moby->parent->matrix[0].x, moby->parent->matrix[0].y);
        mat3_from_euler_vu0(moby->matrix, &moby->rotation);
    }
    if (level_current == 11) {
        struct LaserReceiverMountRecord *p = (struct LaserReceiverMountRecord *)moby->parent;
        moby->rotation.z = p->rotation_z;
        moby->rotation.x = p->rotation_x;
        moby->rotation.y = p->rotation_y;
        mat3_from_euler_vu0(moby->matrix, &moby->rotation);
    }
    refractor_spinner_update(pvars, pvars->angle, pvars->joint_mod, 0, moby_is_triggered(moby->parent));
    laser_receiver_mount_stretch_strut(moby, pvars);
    moby_update_bounds(moby);
    if (pvars->unk_88 != 0.0f) {
        stretch = pvars->unk_88 / 5000.0f * 1024.0f;
        moby->bsphere.w += fabs_asm(stretch) * 0.55f;
        if (moby->rotation.x == DEG_TO_RAD(180.0f)) {
            stretch = -stretch;
        }
        moby->bsphere.z += stretch * 0.5f;
    }
    if (moby->in_view != 0) {
        if (vec_distance_squared(camera_transform_marcadia, &moby->position) < 576.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 0x16;
        }
    }
}
/* localdecomp:end func_L04_003BA870 */

/* localdecomp:start func_L04_003BAA98 */
extern struct Moby *moby_spawn(s32, s32);
extern void refractor_spinner_init(struct Moby *, struct LaserReceiver3Vars *, void *, void *, s32);
extern void laser_receiver_mount_init_strut(struct Moby *, struct LaserReceiver3Vars *);

/* Spawns the class 0x192F mount for a receiver and returns it, copying its placement; a negative
   value at receiver pvar +4 turns the mount upside down. */
struct Moby *laser_receiver_mount_spawn(struct Moby *receiver) {
    struct LaserReceiver2Vars *receiver_pvars = receiver->pvar;
    struct Moby *mount = moby_spawn(0x192F, 0xC0);
    struct LaserReceiver3Vars *pvars;
    u8 *angles;
    if (mount != 0) {
        mount->parent = receiver;
        pvars = mount->pvar;
        mount->update_dist = receiver->update_dist;
        mount->draw_dist = receiver->draw_dist;
        mount->in_view = receiver->in_view;
        mount->state = 1;
        mount->light = receiver->light;
        mount->position = receiver->position;
        refractor_spinner_init(mount, pvars, pvars->angle, pvars->joint_mod, 0);
        laser_receiver_mount_init_strut(mount, pvars);
        angles = &mount->rotation;
        qzero(&mount->rotation);
        mount->rotation.z = receiver->rotation.z;
        if (receiver_pvars->mount_a < 0) {
            mount->rotation.x = DEG_TO_RAD(180.0f);
            pvars->unk_08 = -pvars->unk_08;
        }
        mat3_from_euler_vu0(mount->matrix, angles);
        mount->mode_flags |= 0x104;
        pvars->unk_A0 = 0;
    }
    return mount;
}
/* localdecomp:end func_L04_003BAA98 */

/* localdecomp:start func_L04_003BAB98 */
extern void moby_joint_point_local(struct Moby *, s32, void *);
extern void joint_layer_hook(struct Moby *, s32, void *);
extern void fill_words(void *, s32, s32);

/* Sets up the mount's strut: records the rest height of the joint at class point 1 and hooks a
   cleared joint layer there. */
void laser_receiver_mount_init_strut(struct Moby *moby, struct LaserReceiver3Vars *pvars) {
    f32 joint_pos[4];
    moby_joint_point_local(moby, 1, joint_pos);
    pvars->unk_0C = 0;
    pvars->unk_08 = joint_pos[2];
    qzero(&pvars->unk_90);
    fill_words(&pvars->layer, 0, 0x40);
    joint_layer_hook(moby, 1, &pvars->layer);
}
/* localdecomp:end func_L04_003BAB98 */

/* localdecomp:start func_L04_003BAC10 */
extern f32 ground_l04_height_below(void *);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern u8 zero_vector[8];

/* When the mount has moved, measures the gap between its strut and the floor (the ceiling if
   upside down), limits it to 3 units either way and stores it as the strut's stretch. On level
   11 the stored stretch is zeroed. */
void laser_receiver_mount_stretch_strut(struct Moby *moby, struct LaserReceiverVars *pvars) {
    f32 gap;
    s32 level;
    if (vec_distance_squared(&moby->position, &pvars->position) < 0.001f) {
        return;
    }
    if (moby->rotation.x == DEG_TO_RAD(180.0f)) {
        gap = moby->position.z - ground_l04_height_below(&moby->position) - pvars->unk_08;
    } else {
        gap = raycast_down_height_front(&moby->position, 0, 0, 0.5f) - moby->position.z - pvars->unk_08;
    }
    if (gap > 3.0f) {
        gap = 3.0f;
    } else if (gap < -3.0f) {
        gap = -3.0f;
    }
    level = level_current;
    pvars->unk_88 = pvars->unk_0C = gap * (1024.0f / moby->scale);
    if (level == 11) {
        pvars->unk_88 = 0.0f;
        *(vu0_q *)&pvars->unk_70 = *(vu0_q *)zero_vector;
    }
    pvars->position = moby->position;
}
/* localdecomp:end func_L04_003BAC10 */

/* localdecomp:start func_L04_003BAD68 */
extern void laser_receiver_second_mount_stretch_strut(struct Moby *, struct LaserReceiverVars *);

/* Update for a receiver mount: follows its parent receiver's position and heading, plays a sound
   once when the parent is triggered, spins its moving part and stretches its strut to the floor,
   or to the ceiling when upside down. */
void laser_receiver_second_mount_update(struct Moby *moby) {
    struct LaserReceiverVars *pvars = moby->pvar;
    u8 *p;
    f32 stretch;
    if (moby->mode_flags & 0x80) {
        return;
    }
    if (moby->state == 0) {
        pvars->unk_A0 = 0;
    }
    if (moby_is_triggered(moby->parent) != 0) {
        if (pvars->unk_A0 == 0) {
            class_sound_play(0, 0, moby, 0x1931);
            pvars->unk_A0 = 1;
        }
    } else {
        pvars->unk_A0 = 0;
    }
    moby->position = moby->parent->position;
    if (moby->rotation.z != fast_atan2(moby->parent->matrix[0].x, moby->parent->matrix[0].y)) {
        moby->rotation.z = fast_atan2(moby->parent->matrix[0].x, moby->parent->matrix[0].y);
        mat3_from_euler_vu0(moby->matrix, &moby->rotation);
    }
    refractor_spinner_update(pvars, pvars->angle, pvars->joint_mod, 0, moby_is_triggered(moby->parent));
    laser_receiver_second_mount_stretch_strut(moby, pvars);
    moby_update_bounds(moby);
    if (pvars->unk_88 != 0.0f) {
        stretch = pvars->unk_88 / 5000.0f * 1024.0f;
        moby->bsphere.w += fabs_asm(stretch) * 0.55f;
        if (moby->rotation.x == DEG_TO_RAD(180.0f)) {
            stretch = -stretch;
        }
        moby->bsphere.z += stretch * 0.5f;
    }
    if (moby->in_view != 0) {
        if (vec_distance_squared(camera_transform_marcadia, &moby->position) < 576.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 0x16;
        }
    }
}
/* localdecomp:end func_L04_003BAD68 */

/* localdecomp:start func_L04_003BAF58 */
extern void laser_receiver_second_mount_init_strut(struct Moby *, struct LaserReceiver3Vars *);

/* Spawns the class 0x1930 mount for a receiver and returns it, copying its placement; a negative
   value at receiver pvar +8 turns the mount upside down. */
struct Moby *laser_receiver_second_mount_spawn(struct Moby *receiver) {
    struct LaserReceiver2Vars *receiver_pvars = receiver->pvar;
    struct Moby *mount = moby_spawn(0x1930, 0xC0);
    struct LaserReceiver3Vars *pvars;
    u8 *angles;
    if (mount != 0) {
        mount->parent = receiver;
        pvars = mount->pvar;
        mount->update_dist = receiver->update_dist;
        mount->draw_dist = receiver->draw_dist;
        mount->in_view = receiver->in_view;
        mount->state = 1;
        mount->light = receiver->light;
        mount->position = receiver->position;
        refractor_spinner_init(mount, pvars, pvars->angle, pvars->joint_mod, 0);
        laser_receiver_second_mount_init_strut(mount, pvars);
        angles = &mount->rotation;
        qzero(&mount->rotation);
        mount->rotation.z = receiver->rotation.z;
        if (receiver_pvars->unk_08 < 0) {
            mount->rotation.x = DEG_TO_RAD(180.0f);
            pvars->unk_08 = -pvars->unk_08;
        }
        mat3_from_euler_vu0(mount->matrix, angles);
        mount->mode_flags |= 0x104;
        pvars->unk_A0 = 0;
    }
    return mount;
}
/* localdecomp:end func_L04_003BAF58 */

/* localdecomp:start func_L04_003BB058 */

/* Sets up the mount's strut: records the rest height of the joint at class point 1 and hooks a
   cleared joint layer there. */
void laser_receiver_second_mount_init_strut(struct Moby *moby, struct LaserReceiver3Vars *pvars) {
    f32 joint_pos[4];
    moby_joint_point_local(moby, 1, joint_pos);
    pvars->unk_0C = 0;
    pvars->unk_08 = joint_pos[2];
    qzero(&pvars->unk_90);
    fill_words(&pvars->layer, 0, 0x40);
    joint_layer_hook(moby, 1, &pvars->layer);
}
/* localdecomp:end func_L04_003BB058 */

/* localdecomp:start func_L04_003BB0D0 */

/* When the mount has moved, measures the gap between its strut and the floor (the ceiling if
   upside down), limits it to 3 units either way and stores it as the strut's stretch. */
void laser_receiver_second_mount_stretch_strut(struct Moby *moby, struct LaserReceiverVars *pvars) {
    f32 gap;
    if (vec_distance_squared(&moby->position, &pvars->position) < 0.001f) {
        return;
    }
    if (moby->rotation.x == DEG_TO_RAD(180.0f)) {
        gap = moby->position.z - ground_l04_height_below(&moby->position) - pvars->unk_08;
    } else {
        gap = raycast_down_height_front(&moby->position, 0, 0, 0.5f) - moby->position.z - pvars->unk_08;
    }
    if (gap > 3.0f) {
        gap = 3.0f;
    } else if (gap < -3.0f) {
        gap = -3.0f;
    }
    pvars->unk_88 = pvars->unk_0C = gap * (1024.0f / moby->scale);
    pvars->position = moby->position;
}
/* localdecomp:end func_L04_003BB0D0 */
