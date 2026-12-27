#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/camera.h"

extern s32 mp_preview_clip_pending_us;
extern s32 D_001DDBAC_sda;
extern s32 D_001DDBB0_sda_006B54A8;
extern s32 D_001DDBB4_sda;
extern s32 D_001DDBB8_sda;

/* localdecomp:start func_L39_006B54A8 */

typedef struct {
    u8 pad0[0x10];
    vu0_v4 unk_10;
    u8 pad20[0x12];
    s16 unk_32;
    u16 unk_34;
    u8 pad36[0x12];
    f32 unk_48;
    u8 pad4C[0x14];
    u8 unk_60;
    u8 pad61[0x1D];
    u8 unk_7E;
    u8 pad7F[0x41];
    vu0_v4 unk_C0;
    vu0_v4 unk_D0;
    vu0_v4 unk_E0;
    vu0_v4 unk_F0;
} ProfileEditorPositionData;

typedef struct {
    vu0_v4 r[4];
} ProfileEditorRowsRef;


__asm__(".extern D_L39_0024145C, 16");
__asm__(".extern D_L39_00242A90, 16");
__asm__(".extern D_L39_0024D358, 16");
__asm__(".extern D_001DDA60_sda, 4");
__asm__(".extern D_001DDA50_sda_006B54A8, 4");
__asm__(".extern D_001DDB80_sda, 4");
__asm__(".extern D_001DDB90_sda, 4");
__asm__(".extern D_001DDB68_sda, 4");
__asm__(".extern D_001DDB58_sda, 4");
__asm__(".extern D_001DDBA8_sda, 4");
__asm__(".extern D_001DDA10_sda, 4");
__asm__(".extern D_001DDA14_sda, 1");
__asm__(".extern D_001E1AC8_sda, 4");
__asm__(".extern D_001E0404_sda, 4");
__asm__(".extern D_001DDBAC_sda, 4");
__asm__(".extern D_001DDBB0_sda_006B54A8, 4");
__asm__(".extern D_001DDBB4_sda, 4");
__asm__(".extern D_001DDBB8_sda, 4");
extern s32 current_level_mp_us;
extern s32 mp_pending_game_mode_us;
extern ProfileEditorPositionData *mp_preview_models_us[];
extern s32 mp_preview_skin_class_ids_us[];
extern ProfileEditorPositionData *mp_preview_attachment_us;
typedef struct {
    vu0_q pos;
    vu0_q unk_10;
    u8 unk_20[48];
} ProfileEditorVectorData5;
extern struct GameCamera mp_game_cameras_us[];
extern ProfileEditorVectorData5 view_camera_mp_us;
extern s32 D_001DDBA8_sda;
extern s32 D_001DDA10_sda;
extern u8 D_001DDA14_sda;
extern ProfileEditorPositionData *D_001E1AC8_sda;
extern vu0_v4 D_001DDA60_sda __attribute__((section(".sdata")));
extern vu0_v4 D_001DDA50_sda_006B54A8 __attribute__((section(".sdata")));
extern vu0_v4 D_001DDB80_sda __attribute__((section(".sdata")));
extern vu0_v4 D_001DDB90_sda __attribute__((section(".sdata")));
extern f32 D_001DDB68_sda[] __attribute__((section(".sdata")));
extern s32 D_001DDB58_sda[] __attribute__((section(".sdata")));
extern s32 D_001E0404_sda;
extern f32 mp_view_context_us[];

extern void mp_class_interfaces_copy(void);
extern ProfileEditorPositionData *moby_spawn_us(s32, s32);
extern void moby_init_us(void *, s32);
extern void moby_pack_render_fields_us(void *, s32, s32, s32, s32);
extern s32 rand_below_mp_us(s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_update_bounds_us(void *);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void occlusion_update_us(void);
extern void copy_memory_aligned_us(void *, void *, s32);
extern void view_matrices_update_us(void);
extern void view_projection_setup_mp(void);
extern s32 mp_disable_interrupts_us(void);
extern void moby_draw_setup_us(void);
extern void moby_clear_scratch_table_us(void);
extern void moby_save_scratch_table_us(void);
extern void anim_pose_slots_update_us(void);
extern void draw_environment_emit_mp_us(void);
extern void moby_joint_matrix_us(void *, s32, void *);
extern void moby_anim_advance_us(void *);
extern void sound_volume_us(s32, s32, s32, s32);
extern void tex_upload_object_textures(void *, s32);
extern void moby_restore_scratch_table_us(void);
extern void moby_draw_finish_us(void);
extern void packet_add_irq_tag_us(s32);
extern void mp_enable_interrupts_us(void);
extern void packet_wait_flags_us(s32);
extern void patch_moby_gifs_us(void);

/* Prepare and animate the selected skin and its joint attachment. Draw both models and restore
   the previous view. */
void mp_profile_editor_draw_preview_us(void) {
    ProfileEditorRowsRef m;
    ProfileEditorPositionData *list[4];
    s32 n = 0;
    s32 i;
    f32 save;

    if (current_level_mp_us != 0x27) {
        return;
    }
    if (--D_001DDBA8_sda <= 0) {
        D_001DDBA8_sda = 0;
    } else {
        D_001DDA10_sda = -1;
    }
    if (D_001DDA10_sda == -1) {
        return;
    }
    mp_class_interfaces_copy();
    if (mp_pending_game_mode_us == 0) {
        return;
    }
    if (mp_preview_models_us[D_001DDA10_sda] == 0) {
        mp_preview_models_us[D_001DDA10_sda] = moby_spawn_us(mp_preview_skin_class_ids_us[D_001DDA10_sda], 0);
        moby_init_us(mp_preview_models_us[D_001DDA10_sda], mp_preview_skin_class_ids_us[D_001DDA10_sda]);
        mp_preview_models_us[D_001DDA10_sda]->unk_32 = 0xC0;
        moby_pack_render_fields_us(mp_preview_models_us[D_001DDA10_sda], 0x808080, 0, 0, 0);
        *(vu0_q *)&mp_preview_models_us[D_001DDA10_sda]->unk_F0 = *(vu0_q *)&D_001DDA60_sda;
        mp_preview_models_us[D_001DDA10_sda]->unk_7E |= 0x80;
        mp_preview_models_us[D_001DDA10_sda]->unk_7E &= 0x8F;
        i = rand_below_mp_us(4);
        mp_preview_models_us[D_001DDA10_sda]->unk_48 = D_001DDB68_sda[i];
        moby_anim_blend_us(mp_preview_models_us[D_001DDA10_sda], D_001DDB58_sda[i], 0, 10);
        moby_update_bounds_us(mp_preview_models_us[D_001DDA10_sda]);
    }
    if (mp_preview_attachment_us == 0) {
        mp_preview_attachment_us = moby_spawn_us(0x1094, 0);
        moby_pack_render_fields_us(mp_preview_attachment_us, 0x808080, 0, 0, 0);
        moby_init_us(mp_preview_attachment_us, 0x1094);
        mp_preview_attachment_us->unk_32 = 0xC0;
        mp_preview_attachment_us->unk_F0.z = 3.1415927f;
        moby_anim_blend_us(mp_preview_attachment_us, 1, 0, 10);
    }
    mat3_from_euler_vu0_us(view_camera_mp_us.unk_20, &D_001DDA50_sda_006B54A8);
    D_001E0404_sda = 0;
    occlusion_update_us();
    *(vu0_q *)&mp_game_cameras_us[0].position.x = view_camera_mp_us.pos;
    *(vu0_q *)&mp_game_cameras_us[0].angles.x = view_camera_mp_us.unk_10;
    copy_memory_aligned_us((u8 *)&mp_game_cameras_us[0].forward, view_camera_mp_us.unk_20, 0x30);
    view_matrices_update_us();
    save = mp_view_context_us[44];
    mp_view_context_us[44] = 0.62f;
    view_projection_setup_mp();
    mp_disable_interrupts_us();
    moby_draw_setup_us();
    moby_clear_scratch_table_us();
    moby_save_scratch_table_us();
    view_camera_mp_us.pos = *(vu0_q *)&D_001DDB80_sda;
    view_matrices_update_us();
    anim_pose_slots_update_us();
    draw_environment_emit_mp_us();
    mp_preview_models_us[D_001DDA10_sda]->unk_7E &= 0x8F;
    mp_preview_models_us[D_001DDA10_sda]->unk_7E |= (D_001DDA14_sda << 4) & 0x70;
    *(vu0_q *)&mp_preview_models_us[D_001DDA10_sda]->unk_10 = *(vu0_q *)&D_001DDB90_sda;
    if ((mp_preview_models_us[D_001DDA10_sda]->unk_60 & 2) && rand_below_mp_us(2) == 0) {
        i = rand_below_mp_us(4);
        moby_anim_blend_us(mp_preview_models_us[D_001DDA10_sda], D_001DDB58_sda[i], 0, 10);
        mp_preview_models_us[D_001DDA10_sda]->unk_48 = D_001DDB68_sda[i];
    }
    moby_joint_matrix_us(mp_preview_models_us[D_001DDA10_sda], 0, &m);
    *(vu0_q *)&mp_preview_attachment_us->unk_10 = *(vu0_q *)&m.r[3];
    *(vu0_q *)&mp_preview_attachment_us->unk_C0 = *(vu0_q *)&m.r[0];
    *(vu0_q *)&mp_preview_attachment_us->unk_D0 = *(vu0_q *)&m.r[1];
    *(vu0_q *)&mp_preview_attachment_us->unk_E0 = *(vu0_q *)&m.r[2];
    *(vu0_q *)&mp_preview_attachment_us->unk_F0 = *(vu0_q *)&m.r[3];
    mp_preview_attachment_us->unk_34 |= 0x100;
    moby_anim_advance_us(mp_preview_models_us[D_001DDA10_sda]);
    moby_anim_advance_us(D_001E1AC8_sda);
    moby_update_bounds_us(mp_preview_models_us[D_001DDA10_sda]);
    moby_update_bounds_us(D_001E1AC8_sda);
    if (mp_preview_clip_pending_us == 1) {
        sound_volume_us(D_001DDBAC_sda, D_001DDBB0_sda_006B54A8, D_001DDBB4_sda, D_001DDBB8_sda);
        mp_preview_clip_pending_us = 0;
    }
    tex_upload_object_textures(mp_preview_models_us[D_001DDA10_sda], 1);
    tex_upload_object_textures(mp_preview_attachment_us, 1);
    list[n++] = mp_preview_models_us[D_001DDA10_sda];
    moby_restore_scratch_table_us();
    moby_draw_finish_us();
    packet_add_irq_tag_us(0x2080000);
    sound_volume_us(0, 0x1FF, 0, 0x19F);
    mp_enable_interrupts_us();
    packet_wait_flags_us(0x10);
    patch_moby_gifs_us();
    mp_view_context_us[44] = save;
    view_projection_setup_mp();
    D_001DDA10_sda = -1;
}
/* localdecomp:end func_L39_006B54A8 */
