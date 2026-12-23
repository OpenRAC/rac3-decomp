#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/camera/camera_reset_follow_mp.h"

/* localdecomp:start func_L39_0057B4C0 */
/* from this repository's `camera_reset_follow` (the same camera reset) */
typedef int u128_0057B4C0 __attribute__((mode(TI)));
extern u8 mp_game_cameras[];
extern u8 camera_follow_vars_mp[];
extern s32 mp_active_pad;
extern s32 mp_moby_instances;
extern u8 *hero_local_get(s32);
extern void hero_camera_publish_mp(u8 *);
extern u8 *camera_find_by_class(s32, s32);
extern void camera_track_hero_update(s32, s32);
extern void camera_class_init(u8 *);
extern void snapshot_camera(s32);
extern void camera_fov_reset(s32);

/* Makes a player's follow camera current again: clears the old camera object, looks up the class
   0 one, runs its class initializer, snaps the camera to it and resets the field of view.
   reset_timer also clears the word at camera +0x454. */
void camera_reset_follow_mp(s32 player, s32 reset_timer) {
    u8 *camera = mp_game_cameras + player * 0x460;
    u8 *camera_object;
    u8 *ratchet;
    f32 *object_pos;
    f32 *hero_pos;
    f32 *follow_pos;

    ratchet = hero_local_get(player);
    if (*(s32 *)(ratchet + 0x2530) != 0) {
        hero_camera_publish_mp(ratchet);
    } else {
        *(s32 *)(camera + 0x240) = mp_moby_instances;
        *(s32 *)(camera + 0x284) = mp_active_pad;
    }
    if (*(u8 **)(camera + 0x50) != 0) {
        *(s16 *)(*(u8 **)(camera + 0x50) + 0x8E) = 0;
        *(u8 *)(*(u8 **)(camera + 0x50) + 0x7D) = 0;
        *(s16 *)(*(u8 **)(camera + 0x50) + 0x7E) = 0;
    }
    *(u8 **)(camera + 0x50) = camera_find_by_class(player, 0);
    *(s16 *)(*(u8 **)(camera + 0x50) + 0x8E) = 1;
    *(u8 **)(*(u8 **)(camera + 0x50) + 0x70) = camera_follow_vars_mp + player * 0x780;
    *(u8 *)(*(u8 **)(camera + 0x50) + 0x7D) = 0;
    *(s16 *)(camera + 0x2A0) = 0;
    camera_track_hero_update(player, 1);
    if (reset_timer) {
        *(s32 *)(camera + 0x454) = 0;
    }
    camera_class_init(*(u8 **)(camera + 0x50));
    snapshot_camera(player);
    camera_object = *(u8 **)(camera + 0x50);
    *(u128_0057B4C0 *)camera = *(u128_0057B4C0 *)(camera_object + 0x30);
    object_pos = (f32 *)(camera_object + 0x64);
    object_pos[0] = ((f32 *)camera)[0];
    object_pos[1] = ((f32 *)camera)[1];
    object_pos[2] = ((f32 *)camera)[2];
    hero_pos = (f32 *)(camera + 0x190);
    follow_pos = (f32 *)(camera + 0x60);
    follow_pos[0] = hero_pos[0];
    follow_pos[1] = hero_pos[1];
    follow_pos[2] = hero_pos[2];
    camera_fov_reset(player);
}
/* localdecomp:end func_L39_0057B4C0 */

/* localdecomp:start func_L39_0057B610 */
/* LOG `cameras_level_init_mp` (MATCH with --as ps2as; float constants are built inline by Ps2EeAs, the file's flags lack @ps2as)
 * v1 plain structs: 168 diff. Fixes that mattered: qzero() for `sq $0` (vu0.h); .sdata/_sda float slot as
 * `extern f32 X[1]` + `.extern X, 4` ($gp); D_B850/B854 scalar + `.extern X, 16` (lui macro, no hoist);
 * separate temps for the first (clear) loop; sub-struct view at cam+0x60; f32 temp for the 5 stores;
 * (j*32 + (s32)D_B850) for the row (addu operand order); lhu id + (s16) cast for the call;
 * D_B940 and D_B840 as 1-element arrays with `.extern X, 64` (la macro, adjacent lui/addiu);
 * store order for the 0xB0..0xC0 quadwords (N,A,C) and the tail. vperm found nothing better than the hand fix. */
#include "vu0.h"
typedef int u128_0057B610 __attribute__((mode(TI)));
typedef struct Obj_fwd_0057B610 {
    u8 pad0[0x74];
    s32 w74;
    f32 f78;
    u8 b7C;
    u8 b7D;
    s16 h7E;
    s16 h80;
    s16 h82;
    s16 placement_index;
    s16 class_id;
    u8 pad88;
    u8 b89;
    s16 h8A;
    s16 mode_index;
    s16 h8E;
    u8 pad90[4];
    s32 player;
    u8 pad98[0xB0 - 0x98];
} CameraObjectMp;
struct Obj_fwd_0057B610;
typedef struct {
    u8 pad0[4];
    struct Obj_fwd_0057B610 *obj;
    u8 pad8[0x1C - 8];
    u8 b1C;
    u8 pad1D[2];
    u8 b1F;
} LevelCameraSettings;
typedef struct {
    u8 pad0[0xC];
    u16 hC;
    u8 pad0E[0x1C - 0xE];
    LevelCameraSettings *info;
} LevelCameraRow;
typedef struct {
    u8 pad0[0x20];
    s32 w20;
    s32 w24;
    f32 f28;
    f32 f2C;
    u8 pad30[0xAC - 0x30];
    f32 fAC;
    f32 fB0;
    f32 fB4;
    f32 fB8;
    f32 fBC;
    s32 wC0;
    s32 wC4;
    u8 padC8[4];
    s32 wCC;
    u8 padD0[0xE4 - 0xD0];
    s32 wE4;
    s32 wE8;
} Sub_0057B610;
typedef struct {
    u8 pad0[0x54];
    s32 w54;
    u8 pad58[0x80 - 0x58];
    s32 w80;
    s32 w84;
    f32 f88;
    f32 f8C;
    u128_0057B610 q90;
    u128_0057B610 qA0;
    u128_0057B610 qB0;
    u128_0057B610 qC0;
    u8 padD0[0x10C - 0xD0];
    f32 f10C;
    f32 f110;
    f32 f114;
    f32 f118;
    f32 f11C;
    s32 w120;
    s32 w124;
    u8 pad128[4];
    s32 w12C;
    u8 pad130[0x144 - 0x130];
    s32 w144;
    s32 w148;
    u8 pad14C[0x190 - 0x14C];
    u128_0057B610 q190;
    u8 pad1A0[0x1A8 - 0x1A0];
    f32 f1A8;
    u8 pad1AC[0x2A0 - 0x1AC];
    s16 h2A0;
    u8 pad2A2[0x3F0 - 0x2A2];
    s32 w3F0;
    s32 w3F4;
    u8 pad3F8[4];
    s32 w3FC;
    s32 w400;
    u8 pad404[0x410 - 0x404];
    u128_0057B610 q410;
    u8 pad420[0x450 - 0x420];
    s32 w450;
    s32 w454;
    u8 pad458[0x460 - 0x458];
} PlayerCameraMp;

extern s32 camera_ignore_mobys_mp[1];
__asm__(".extern D_L39_0024B940, 64");
extern CameraObjectMp camera_objects[];
extern u8 camera_object_used[];

extern s32 level_camera_count_mp;
__asm__(".extern D_L39_0024B854, 16");
extern LevelCameraRow *level_cameras_mp;
__asm__(".extern D_L39_0024B850, 16");
extern s32 view_callback_counts[1];
__asm__(".extern D_L39_0024B840, 64");
extern f32 mp_settings_bindings[1];
__asm__(".extern D_001D6C78_sda, 4");

extern void camera_fov_reset(s32);
extern void camera_volumes_clear(s32);
extern s32 camera_mode_index(s32);
extern void camera_reset_follow_mp(s32, s32);

/* Sets up the cameras of all four players: resets each view's state and field of view, clears
   its camera volumes, creates a camera object for every camera placed in the level and then
   makes the follow camera current. */
void cameras_level_init_mp(void) {
    s32 i;
    s32 player;
    s32 j;
    u16 class_id;
    f32 initial_value;
    PlayerCameraMp *cam;
    CameraObjectMp *camera_object;
    CameraObjectMp *slot;
    u8 *slot_used;
    u8 *used_flag;
    LevelCameraRow *placement;
    LevelCameraSettings *info;
    s32 *q;
    Sub_0057B610 *sub;

    for (i = 15; i >= 0; i--) {
        camera_ignore_mobys_mp[i] = 0;
    }
    for (player = 0; player < 4; player++) {
        cam = (PlayerCameraMp *)mp_game_cameras + player;
        cam->w450 = 0;
        cam->w454 = 0;
        camera_fov_reset(player);
        cam->w54 = 0;
        qzero(&cam->q410);
        cam->h2A0 = 0;
        sub = (Sub_0057B610 *)((u8 *)cam + 0x60);
        sub->w20 = 0;
        sub->w24 = 0;
        sub->f28 = 1.0f;
        sub->f2C = 1.0f;
        qzero(&cam->qB0);
        cam->q90 = *(u128_0057B610 *)&cam->w80;
        cam->qA0 = *(u128_0057B610 *)&cam->w80;
        cam->qC0 = cam->q190;
        mp_settings_bindings[player] = 0.85f;
        sub->wC4 = 0;
        sub->wE4 = 0;
        sub->wC0 = 0;
        sub->wCC = 0;
        sub->wE8 = 0;
        initial_value = cam->f1A8;
        sub->fBC = initial_value;
        sub->fB8 = initial_value;
        sub->fB4 = initial_value;
        sub->fB0 = initial_value;
        sub->fAC = initial_value;
        used_flag = &camera_object_used[player * 48];
        slot = &camera_objects[player * 48];
        for (j = 47; j >= 0; j--) {
            slot->h8E = 0;
            slot->player = player;
            *used_flag = 0;
            slot++;
            used_flag++;
        }
        camera_volumes_clear(player);
        j = 0;
        q = &cam->w3F0;
        if (level_camera_count_mp > 0) {
            slot_used = &camera_object_used[player * 48];
            camera_object = &camera_objects[player * 48];
            do {
                placement = (LevelCameraRow *)(j * 32 + (s32)level_cameras_mp);
                info = placement->info;
                camera_object->placement_index = j;
                info->obj = camera_object;
                j++;
                camera_object->h8E = 0;
                camera_object->b89 = 0;
                camera_object->h8A = 0;
                camera_object->h82 = -1;
                camera_object->h80 = -1;
                camera_object->b7D = 0;
                camera_object->h7E = 0;
                camera_object->f78 = -1.0f;
                camera_object->b7C = info->b1C;
                camera_object->w74 = info->b1F;
                class_id = placement->hC;
                *slot_used = 1;
                camera_object->class_id = class_id;
                camera_object->mode_index = camera_mode_index((s16)class_id);
                slot_used++;
                camera_object++;
            } while (j < level_camera_count_mp);
        }
        camera_reset_follow_mp(player, 1);
        cam->h2A0 = 0;
        q[3] = 0;
        q[1] = 0;
        cam->w3F0 = 0;
        q[4] = 0;
        view_callback_counts[player] = 0;
    }
}
/* localdecomp:end func_L39_0057B610 */
