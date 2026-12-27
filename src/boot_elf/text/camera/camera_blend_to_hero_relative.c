#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/camera/camera_blend_to_hero_relative.h"
#include "structs/boot_elf_records.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/frontbin_records.h"
#include "structs/globals_render.h"
#include "structs/camera_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

void copy_qwords(void *, void *, s32);
extern struct CameraViews camera_views[];
s32 func_00381C88(void *, s32, s32, s32);
extern void vec_set_length(s32 a, s32 b, f32 x);

/* localdecomp:start func_00383AA8 */
extern void camera_blend_orbit_setup();
extern u8 camera_views_00383AA8[];
/* Re-expresses a player's blend target position (camera+0x360) relative to the hero: takes the
   hero object's three rotation axes, stores its forward and up, and turns the position into yaw,
   pitch and distance around the hero (camera+0x310). */
void camera_blend_to_hero_relative(s32 player) {
    vu0_q axes[3];
    struct CameraBlendToRecord *camera = camera_views_00383AA8 + player * 0x460;
    struct CameraBlendOrbitHeroInfo *hero_info = (struct CameraBlendOrbitHeroInfo *)&camera->unk_00[336];
    vec_set_length((s32)&axes[0], hero_info->unk_F0 + 0xC0, 1.0f);
    vec_set_length((s32)&axes[1], hero_info->unk_F0 + 0xD0, 1.0f);
    vec_set_length((s32)&axes[2], hero_info->unk_F0 + 0xE0, 1.0f);
    *(vu0_q *)&camera->unk_330 = axes[0];
    *(vu0_q *)&camera->unk_340 = axes[2];
    camera_blend_orbit_setup(camera->unk_310, camera->target, camera->origin, &axes[0], &axes[1], &axes[2]);
    camera->unk_350 = camera->unk_370;
}
/* localdecomp:end func_00383AA8 */

/* localdecomp:start func_00383B80 */
extern struct CameraBlendStates camera_blend_states_00383B80[];
/* When the previous blend mode was 0, copies the stored world-space position and rotation into
   the target slots used by the other modes. If the current mode is 2, the hero's per-frame
   movement (camera+0x1C0, probably) is added to the position. */
void camera_blend_pose_from_world(s32 player) {
    s32 offset = player * 0x460;
    struct CameraBlendStates *blend = (struct CameraBlendStates *)((u8 *)camera_blend_states_00383B80 + offset);
    u8 *player_base;
    if (blend->unk_02 == 0) {
        blend->unk_C0 = blend->unk_50;
        if (blend->unk_03 == 2) {
            player_base = (u8 *)camera_blend_states_00383B80 - 0xE0;
            __asm__ __volatile__("lqc2 $vf2, 0xC0(%0)" : : "r"(blend));
            __asm__ __volatile__("lqc2 $vf1, 0(%0)\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0xC0(%1)" : : "r"((offset + (s32)player_base)), "r"(blend) : "memory");
        }
        blend->unk_D0 = blend->unk_60;
    }
}
/* localdecomp:end func_00383B80 */

/* localdecomp:start func_00383BD8 */
extern u8 camera_blend_states[];
/* The reverse of `camera_blend_pose_from_world`: when the previous blend mode was not 0, copies the position and
   rotation from the relative-mode slots back into the mode 0 slots. */
void camera_blend_pose_to_world(s32 player) {
    struct CameraBlendPoseRecord *blend = camera_blend_states + player * 0x460;
    if (blend->unk_02 != 0) {
        blend->unk_50 = blend->unk_C0;
        blend->unk_60 = blend->unk_D0;
    }
}
/* localdecomp:end func_00383BD8 */

/* localdecomp:start func_00383C10 */
/* Sets up the current blend for the player of camera cam. A newly requested blend (state 1)
   records cam's pose as the target of its mode; a change of mode on a running blend converts the
   stored pose. The blend is then marked running, and the pending progress values (mode 0) or the
   frame count (modes 1 and 2) are set. */
void camera_blend_start(struct CameraBlendCam2 *cam) {
    extern void camera_blend_to_hero_relative(s32);
    extern void camera_blend_pose_from_world(s32);
    extern void camera_blend_pose_to_world(s32);
    extern void vec_set_length(s32, s32, f32);
    extern void camera_blend_orbit_setup();
    extern void matrix_rotation_to_quaternion(void *, void *);
    vu0_q axes[3];
    s32 player = cam->player;
    struct CameraViewRecord *camera = (struct CameraViewRecord *)&camera_views[player];
    CameraBlendStartStateUs *blend = (CameraBlendStartStateUs *)&camera->unk_244[92];
    if (blend->state == 1) {
        if (blend->mode == 0) {
            camera->centre=cam->centre;
            matrix_rotation_to_quaternion(camera->quat,cam);
        } else if (blend->mode == 2) {
            camera->centre2=cam->centre;
            matrix_rotation_to_quaternion(&camera->quat_370,cam);
            camera_blend_to_hero_relative(player);
        } else {
            vec_set_length((s32)&axes[0],camera->unk_240+0xC0,1.0f);
            vec_set_length((s32)&axes[1],camera->unk_240+0xD0,1.0f);
            vec_set_length((s32)&axes[2],camera->unk_240+0xE0,1.0f);
            camera_blend_orbit_setup(camera->unk_310,(u8 *)cam+0x30,camera->unk_50+0x30,&axes[0],&axes[1],&axes[2]);
            matrix_rotation_to_quaternion(&camera->quat_350,cam);
            camera->quat_370=camera->quat_350;
        }
    } else {
        if (blend->mode==2) {
            camera_blend_pose_from_world(player);
            camera_blend_to_hero_relative(player);
        } else if (blend->mode==1) {
            camera_blend_pose_from_world(player);
            camera->quat_350=camera->quat_370;
        } else if (blend->mode==0) {
            camera_blend_pose_to_world(player);
        }
    }
    blend->state=3;
    blend->previous=blend->mode;
    if(blend->mode==0) {
        CameraBlendProgress *pending=&blend->a;
        pending->unk_10=pending->unk_1C;
        pending->unk_14=pending->unk_18;
        pending->unk_1C=0;
        blend->unk_40=blend->unk_50;
        blend->a.unk_00=pending->unk_0C;
        pending->unk_0C=0;
        pending->unk_04=pending->unk_08;
        blend->unk_30=blend->unk_60;
    } else {
        CameraBlendTiming *timing=&blend->r;
        /* The duration grows by 5/6 of a frame per request, rounded up: the 60 to 50 Hz ratio,
           probably. */
        timing->counter++;
        timing->ticks=(timing->counter*5+2)/6;
        timing->rate=1.0f/timing->ticks;
    }
}
/* localdecomp:end func_00383C10 */
