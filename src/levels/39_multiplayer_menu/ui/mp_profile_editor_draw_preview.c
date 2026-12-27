#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_profile_editor_draw_preview.h"
#include "vu0.h"
#include "structs/camera.h"

/* declared by functions of L39_006B7E90.c, which this file was cut from */
extern s32 mp_preview_clip_pending;
extern s32 D_001DDBDC_sda;
extern s32 D_001DDBE0_sda;
extern s32 D_001DDBE4_sda;
extern s32 D_001DDBE8_sda;

/* localdecomp:start func_L39_006B7EB0 */

typedef struct {
    u8 pad0[0x10];
    vu0_v4 position;
    u8 pad20[0x12];
    s16 renderFlags;
    u16 flags;
    u8 pad36[0x12];
    f32 animationTime;
    u8 pad4C[0x14];
    u8 state;
    u8 pad61[0x1D];
    u8 classFlag;
    u8 pad7F[0x41];
    vu0_v4 basisX;
    vu0_v4 basisY;
    vu0_v4 basisZ;
    vu0_v4 rotation;
} ProfileEditorPositionData;

typedef struct {
    vu0_v4 rows[4];
} ProfileEditorRowsRef;


__asm__(".extern D_L39_002412DC, 16");
__asm__(".extern D_L39_00242910, 16");
__asm__(".extern D_L39_0024D258, 16");
__asm__(".extern D_001DDA90_sda, 4");
__asm__(".extern D_001DDA80_sda, 4");
__asm__(".extern D_001DDBB0_sda, 4");
__asm__(".extern D_001DDBC0_sda, 4");
__asm__(".extern D_001DDB98_sda, 4");
__asm__(".extern D_001DDB88_sda, 4");
__asm__(".extern D_001DDBD8_sda, 4");
__asm__(".extern D_001DDA50_sda, 4");
__asm__(".extern D_001DDA54_sda, 1");
__asm__(".extern D_001E1B48_sda, 4");
__asm__(".extern D_001E0484_sda, 4");
__asm__(".extern D_001DDBDC_sda, 4");
__asm__(".extern D_001DDBE0_sda, 4");
__asm__(".extern D_001DDBE4_sda, 4");
__asm__(".extern D_001DDBE8_sda, 4");
extern s32 current_level_mp;
extern s32 mp_pending_game_mode;
extern ProfileEditorPositionData *mp_preview_models[];
extern s32 mp_preview_skin_class_ids[];
extern ProfileEditorPositionData *mp_preview_attachment;
typedef struct {
    vu0_q pos;
    vu0_q vector;
    u8 target[48];
} ProfileEditorVectorData5;
extern struct GameCamera mp_game_cameras[];
extern ProfileEditorVectorData5 view_camera_mp;
extern s32 D_001DDBD8_sda;
extern s32 mp_team_skin_preview;
extern u8 mp_preview_team;
extern ProfileEditorPositionData *mp_preview_attachment_sda;
extern vu0_v4 D_001DDA90_sda __attribute__((section(".sdata")));
extern vu0_v4 D_001DDA80_sda __attribute__((section(".sdata")));
extern vu0_v4 D_001DDBB0_sda __attribute__((section(".sdata")));
extern vu0_v4 D_001DDBC0_sda __attribute__((section(".sdata")));
extern f32 D_001DDB98_sda[] __attribute__((section(".sdata")));
extern s32 D_001DDB88_sda[] __attribute__((section(".sdata")));
extern s32 level_occlusion_mode;
extern f32 mp_view_context[];

extern void mp_class_interfaces_copy(void);
extern ProfileEditorPositionData *moby_spawn(s32, s32);
extern void moby_init(void *, s32);
extern void moby_pack_render_fields(void *, s32, s32, s32, s32);
extern s32 rand_below_mp(s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_update_bounds(void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void occlusion_update(void);
extern void copy_memory_aligned(void *, void *, s32);
extern void view_matrices_update(void);
extern void view_projection_setup_mp(void);
extern s32 mp_disable_interrupts(void);
extern void moby_draw_setup(void);
extern void moby_clear_scratch_table(void);
extern void moby_save_scratch_table(void);
extern void anim_pose_slots_update(void);
extern void draw_environment_emit_mp(void);
extern void moby_joint_matrix(void *, s32, void *);
extern void moby_anim_advance(void *);
extern void packet_set_scissor(s32, s32, s32, s32);
extern void tex_upload_object_textures(void *, s32);
extern void moby_restore_scratch_table(void);
extern void moby_draw_finish(void);
extern void packet_add_irq_tag(s32);
extern void mp_enable_interrupts(void);
extern void packet_wait_flags(s32);
extern void patch_moby_gifs(void);

/*
 * Prepare and animate the selected skin and its joint attachment. Draw both models and restore the
 * previous view.
 */
void mp_profile_editor_draw_preview(void) {
    ProfileEditorRowsRef jointMatrix;
    ProfileEditorPositionData *list[4];
    s32 modelIndex = 0;
    s32 i;
    f32 savedView;

    if (current_level_mp != 0x27) {
        return;
    }
    if (--D_001DDBD8_sda <= 0) {
        D_001DDBD8_sda = 0;
    } else {
        mp_team_skin_preview = -1;
    }
    if (mp_team_skin_preview == -1) {
        return;
    }
    mp_class_interfaces_copy();
    if (mp_pending_game_mode == 0) {
        return;
    }
    if (mp_preview_models[mp_team_skin_preview] == 0) {
        mp_preview_models[mp_team_skin_preview] = moby_spawn(mp_preview_skin_class_ids[mp_team_skin_preview], 0);
        moby_init(mp_preview_models[mp_team_skin_preview], mp_preview_skin_class_ids[mp_team_skin_preview]);
        mp_preview_models[mp_team_skin_preview]->renderFlags = 0xC0;
        moby_pack_render_fields(mp_preview_models[mp_team_skin_preview], 0x808080, 0, 0, 0);
        *(vu0_q *)&mp_preview_models[mp_team_skin_preview]->rotation = *(vu0_q *)&D_001DDA90_sda;
        mp_preview_models[mp_team_skin_preview]->classFlag |= 0x80;
        mp_preview_models[mp_team_skin_preview]->classFlag &= 0x8F;
        i = rand_below_mp(4);
        mp_preview_models[mp_team_skin_preview]->animationTime = D_001DDB98_sda[i];
        moby_anim_blend(mp_preview_models[mp_team_skin_preview], D_001DDB88_sda[i], 0, 8);
        moby_update_bounds(mp_preview_models[mp_team_skin_preview]);
    }
    if (mp_preview_attachment == 0) {
        mp_preview_attachment = moby_spawn(0x1094, 0);
        moby_pack_render_fields(mp_preview_attachment, 0x808080, 0, 0, 0);
        moby_init(mp_preview_attachment, 0x1094);
        mp_preview_attachment->renderFlags = 0xC0;
        mp_preview_attachment->rotation.z = 3.1415927f;
        moby_anim_blend(mp_preview_attachment, 1, 0, 8);
    }
    mat3_from_euler_vu0(view_camera_mp.target, &D_001DDA80_sda);
    level_occlusion_mode = 0;
    occlusion_update();
    *(vu0_q *)&mp_game_cameras[0].position.x = view_camera_mp.pos;
    *(vu0_q *)&mp_game_cameras[0].angles.x = view_camera_mp.vector;
    copy_memory_aligned((u8 *)&mp_game_cameras[0].forward, view_camera_mp.target, 0x30);
    view_matrices_update();
    /* Restore this projection value after drawing the preview. */
    savedView = mp_view_context[44];
    mp_view_context[44] = 0.62f;
    view_projection_setup_mp();
    mp_disable_interrupts();
    moby_draw_setup();
    moby_clear_scratch_table();
    moby_save_scratch_table();
    view_camera_mp.pos = *(vu0_q *)&D_001DDBB0_sda;
    view_matrices_update();
    anim_pose_slots_update();
    draw_environment_emit_mp();
    mp_preview_models[mp_team_skin_preview]->classFlag &= 0x8F;
    mp_preview_models[mp_team_skin_preview]->classFlag |= (mp_preview_team << 4) & 0x70;
    *(vu0_q *)&mp_preview_models[mp_team_skin_preview]->position = *(vu0_q *)&D_001DDBC0_sda;
    if ((mp_preview_models[mp_team_skin_preview]->state & 2) && rand_below_mp(2) == 0) {
        i = rand_below_mp(4);
        moby_anim_blend(mp_preview_models[mp_team_skin_preview], D_001DDB88_sda[i], 0, 8);
        mp_preview_models[mp_team_skin_preview]->animationTime = D_001DDB98_sda[i];
    }
    moby_joint_matrix(mp_preview_models[mp_team_skin_preview], 0, &jointMatrix);
    *(vu0_q *)&mp_preview_attachment->position = *(vu0_q *)&jointMatrix.rows[3];
    *(vu0_q *)&mp_preview_attachment->basisX = *(vu0_q *)&jointMatrix.rows[0];
    *(vu0_q *)&mp_preview_attachment->basisY = *(vu0_q *)&jointMatrix.rows[1];
    *(vu0_q *)&mp_preview_attachment->basisZ = *(vu0_q *)&jointMatrix.rows[2];
    *(vu0_q *)&mp_preview_attachment->rotation = *(vu0_q *)&jointMatrix.rows[3];
    mp_preview_attachment->flags |= 0x100;
    moby_anim_advance(mp_preview_models[mp_team_skin_preview]);
    moby_anim_advance(mp_preview_attachment_sda);
    moby_update_bounds(mp_preview_models[mp_team_skin_preview]);
    moby_update_bounds(mp_preview_attachment_sda);
    /* Only the next draw consumes the saved clipping rectangle. */
    if (mp_preview_clip_pending == 1) {
        packet_set_scissor(D_001DDBDC_sda, D_001DDBE0_sda, D_001DDBE4_sda, D_001DDBE8_sda);
        mp_preview_clip_pending = 0;
    }
    tex_upload_object_textures(mp_preview_models[mp_team_skin_preview], 1);
    tex_upload_object_textures(mp_preview_attachment, 1);
    list[modelIndex++] = mp_preview_models[mp_team_skin_preview];
    moby_restore_scratch_table();
    moby_draw_finish();
    packet_add_irq_tag(0x2080000);
    packet_set_scissor(0, 0x1FF, 0, 0x19F);
    mp_enable_interrupts();
    packet_wait_flags(0x10);
    patch_moby_gifs();
    mp_view_context[44] = savedView;
    view_projection_setup_mp();
    mp_team_skin_preview = -1;
}
/* localdecomp:end func_L39_006B7EB0 */
