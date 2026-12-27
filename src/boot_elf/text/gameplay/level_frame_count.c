#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/gameplay/level_frame_count.h"
#include "structs/boot_elf_records.h"
#include "structs/hero.h"
#include "structs/pad.h"
#include "structs/globals_render.h"
#include "structs/globals_ui.h"
#include "structs/moby.h"
#include "structs/render_types.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void front_reset_frame_draw_counts(void);
extern void level_frame_count_update(void);
extern s32 camera_track_apply(void);
/* --- end of declarations from other files --- */

/* declarations of 3E15B0.c's earlier functions (tools/port_from_us.py) */
extern s32 game_mode_pending;

/* localdecomp:start func_003E58D8 */
extern struct Pad *hero_pad_003E58D8;
extern u8 hero_body_kind[];
extern s32 game_mode;
extern s32 moby_draw_callback_count;
extern s32 moby_effect_callback_count;
extern s32 draw_callback_early_count;
extern s32 draw_callback_middle_count;
extern s32 draw_callbacks_late_count;
extern s32 flat_decal_count;
extern s16 clank_ring_bot_count;
extern s16 clank_ring_command_counts;
extern s16 clank_ring_choice_6_available;
extern s16 clank_ring_choice_5_available;
extern s16 clank_ring_choice_7_available;

/*
 * Zeroes six words at `moby_draw_callback_count`-`flat_decal_count`; then, when the hero is Clank,
 * bit 0x10 of the pad's word is clear and neither `game_mode_pending` nor `game_mode` is 4, also
 * zeroes the five halfwords at `clank_ring_bot_count`-`clank_ring_choice_7_available`.
 */
void front_reset_frame_draw_counts(void) {
    moby_draw_callback_count = 0;
    draw_callback_early_count = 0;
    draw_callback_middle_count = 0;
    moby_effect_callback_count = 0;
    draw_callbacks_late_count = 0;
    flat_decal_count = 0;
    if ((hero_body_kind[0] == 1) && !(hero_pad_003E58D8->held & 0x10) && (game_mode != 4) && (game_mode_pending != 4)) {
        clank_ring_bot_count = 0;
        clank_ring_command_counts = 0;
        clank_ring_choice_6_available = 0;
        clank_ring_choice_5_available = 0;
        clank_ring_choice_7_available = 0;
    }
}
/* localdecomp:end func_003E58D8 */


/* localdecomp:start func_003E5970 */
__asm__(".extern D_001D95C8_003E5970, 4");
__asm__(".extern D_001D4C38_gp_003E0068, 4");
__asm__(".extern D_001D545C_003E5970, 4");
extern u8 *hero_pad_003E5970;
extern s32 D_001D95C8_003E5970;
extern s32 play_time_ticks_gp_003E0068;
extern s32 play_time_ticks_003E5970;
extern s32 level_current;
extern s32 level_frame_counter;
extern s32 D_001D5BC4_003E5970;
extern s32 D_001DA580_003E5970;
extern s32 D_001D9110_003E5970;
extern s32 bolt_rate_frames[];
/* Per-frame counters: counts how long the sticks and buttons have been idle, advances the frame
   count, adds a frame to this level's bolt-rate total while the rate is on and the player was
   active in the last 750 frames, and resets D_001D9110 when a frame was skipped. */
void level_frame_count_update(void) {
    struct LevelFrameCountRecord *pad = hero_pad_003E5970;
    s32 *level_frames;
    if (pad->unk_1A0 != 0) {
        D_001D95C8_003E5970 = 0;
    } else if (pad->unk_108 != 0.0f) {
        D_001D95C8_003E5970 = 0;
    } else if (pad->unk_10C != 0.0f) {
        D_001D95C8_003E5970 = 0;
    } else if (pad->unk_100 != 0.0f) {
        D_001D95C8_003E5970 = 0;
    } else if (pad->unk_104 != 0.0f) {
        D_001D95C8_003E5970 = 0;
    } else {
        D_001D95C8_003E5970 = D_001D95C8_003E5970 + 1;
    }
    level_frame_counter += 1;
    play_time_ticks_gp_003E0068 = play_time_ticks_003E5970 + 1;
    if (D_001D5BC4_003E5970 != 0 && D_001D95C8_003E5970 < 0x2EE) {
        level_frames = &bolt_rate_frames[level_current];
        *level_frames += 1;
    }
    if (D_001DA580_003E5970 != play_time_ticks_003E5970 - 1) {
        D_001D9110_003E5970 = -1;
    }
}
/* localdecomp:end func_003E5970 */
TEXT_PADDING(2);

LINKER_REMNANT("asm/boot_elf/remnants", func_003E5A80);

/* localdecomp:start func_003E5A98 */
#include "vu0.h"
#include "structs/cutscene.h"
typedef unsigned int Q_003E5A98 __attribute__((mode(TI)));
typedef struct {
    /* 0x00 */ f32 v[3];
    /* 0x0C */ u8 tag;
    /* 0x0D */ u8 pad[3];
    /* 0x10 */ f32 r[4];
} CameraKeyEntry;
extern CutscenePlayback cutscene_playback;
extern struct RenderViewState render_view_state;
extern f32 camera_views[];
extern f32 D_002224A0[];
extern u8 cutscene_joint_scale_enabled;
extern f32 cutscene_camera_fov_scale;
extern f32 cutscene_camera_pull_back;
extern void view_projection_setup();
extern void matrix_unit(void *);
extern void func_00130088(void *, void *, f32);
extern void func_00130130(void *, void *, f32);
extern void func_0012FFE0(void *, void *, f32);
extern void vec_set_length(s32, s32, f32);
extern void camera_shake_apply(s32, void *, s32);
extern void camera_publish_view(s32);

/* Places the camera from the current entry of the list at `cutscene_playback`: copies its position, takes
   its field of view (scaled while `cutscene_joint_scale_enabled` is set) and builds the view axes from its three
   angles; with that flag set the camera is also pushed back by `cutscene_camera_pull_back`. Returns the entry's
   tag byte. */
s32 camera_track_apply(void) {
    f32 rotation[16] __attribute__((aligned(16)));
    f32 offset[4] __attribute__((aligned(16)));
    CameraKeyEntry *entry = &((CameraKeyEntry *)cutscene_playback.camera_keys)[cutscene_playback.chunk_frame];
    f32 *angles_fov = entry->r;
    s32 tag = entry->tag;
    render_view_state.fov = angles_fov[3];
    if (cutscene_joint_scale_enabled) render_view_state.fov *= cutscene_camera_fov_scale;
    view_projection_setup();
    *(Q_003E5A98 *)camera_views = *(Q_003E5A98 *)entry;
    matrix_unit(rotation);
    func_00130088(rotation, rotation, angles_fov[0]);
    func_00130130(rotation, rotation, angles_fov[1]);
    func_0012FFE0(rotation, rotation, angles_fov[2]);
    camera_views[0x380 / 4] = -rotation[8];
    camera_views[0x390 / 4] = -rotation[0];
    camera_views[0x3A0 / 4] = rotation[4];
    camera_views[0x384 / 4] = -rotation[9];
    camera_views[0x394 / 4] = -rotation[1];
    camera_views[0x3A4 / 4] = rotation[5];
    camera_views[0x388 / 4] = -rotation[10];
    camera_views[0x398 / 4] = -rotation[2];
    camera_views[0x3A8 / 4] = rotation[6];
    if (cutscene_joint_scale_enabled && cutscene_camera_pull_back != 0.0f) {
        *(Q_003E5A98 *)offset = *(Q_003E5A98 *)&camera_views[0x380 / 4];
        vec_set_length((s32)offset, (s32)offset, cutscene_camera_pull_back);
        vec_sub_ab(camera_views, camera_views, offset);
    }
    camera_shake_apply(0, D_002224A0, 0);
    camera_shake_apply(0, D_002224A0 + 4, 1);
    camera_shake_apply(0, D_002224A0 + 8, 2);
    camera_publish_view(0);
    return tag;
}
/* localdecomp:end func_003E5A98 */
