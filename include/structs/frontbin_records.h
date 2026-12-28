#ifndef STRUCTS_FRONTBIN_RECORDS_H
#define STRUCTS_FRONTBIN_RECORDS_H

/* Records that the frontbin code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "version.h"
#include "common.h"
#include "vu0.h"

struct Moby;

/* In particle_pool_slots. Used by add_pool_particle. In particle_pool_slots. Used by
   spawn_particle. */
struct ParticlePoolSlot4 {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 owner;
    /* 0x4C */ s32 unk_4C;
};

/* Used by armor_attach. */
struct ArmorAttachDest2 {
    /* 0x00 */ void *unk_00;
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ u8 unk_07;
    /* 0x08 */ u8 unk_08[0x18];
    /* 0x20 */ void *unk_20;
};

/* Used by armor_attach. */
struct ArmorAttachModel2 {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
};

/* Used by armor_relocate. */
struct ArmorRelocateModel2 {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03[1];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
};

/* Used by audio_decoder_end_put. */
struct AudioDecoderEndRecord2 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[0x28];
    /* 0x30 */ s32 header_size;
    /* 0x34 */ u8 unk_34[4];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
};

/* Used by audio_decoder_free_spans. */
struct AudioDecoderFreeRecord2 {
    /* 0x00 */ u8 unk_00[0x48];
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 buffer_size;
    /* 0x50 */ u8 unk_50[8];
    /* 0x58 */ s32 write_offset;
};

/* Used by audio_decoder_is_preloaded. */
struct AudioDecoderIsRecord2 {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 state;
    /* 0x08 */ u8 unk_08[0x44];
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 unk_50;
};

/* Used by audio_decoder_reset. */
struct AudioDecoderResetRecord2 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0x2c];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34[4];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ u8 unk_40[4];
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ u8 unk_48[8];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ u8 unk_54[4];
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
};

/* Used by bar_widget_construct, hud_gui_construct, 6 more and 3 more. */
struct Widget2 {
    /* 0x000 */ u8 unk_00[0x10];
    /* 0x010 */ u8 unk_10[0x14];
    /* 0x024 */ void *unk_24;
    /* 0x028 */ u8 unk_28[0x4];
    /* 0x02C */ s32 unk_2C;
    /* 0x030 */ u8 unk_30[0x4];
    /* 0x034 */ s32 max_value;
    /* 0x038 */ s32 color;
    /* 0x03C */ u8 unk_3C[0x10];
    /* 0x04C */ u8 unk_4C[0x2c];
    /* 0x078 */ u8 unk_78[0x58];
    /* 0x0D0 */ u8 unk_D0[0x40];
    /* 0x110 */ u8 unk_110[0x30];
    /* 0x140 */ u8 unk_140[0x3c];
    /* 0x17C */ u8 unk_17C[0x54];
    /* 0x1D0 */ u8 unk_1D0[0x40];
    /* 0x210 */ u8 unk_210[0x34];
    /* 0x244 */ u8 unk_244[0x3c];
    /* 0x280 */ u8 unk_280[0x21c];
    /* 0x49C */ u8 unk_49C[0x3c];
    /* 0x4D8 */ u8 unk_4D8[0x3c];
    /* 0x514 */ u8 unk_514[0x3c];
    /* 0x550 */ u8 unk_550[0x3c];
    /* 0x58C */ u8 unk_58C[0x3c];
    /* 0x5C8 */ u8 unk_5C8[0x30];
    /* 0x5F8 */ u8 unk_5F8[0x30];
    /* 0x628 */ u8 unk_628[0x1c0];
    /* 0x7E8 */ u8 unk_7E8[0x88];
    /* 0x870 */ u8 unk_870[0x88];
    /* 0x8F8 */ u8 unk_8F8[0x88];
    /* 0x980 */ u8 unk_980[0x88];
    /* 0xA08 */ u8 unk_A08[0x88];
    /* 0xA90 */ u8 unk_A90[0x88];
    /* 0xB18 */ void *unk_B18;
    /* 0xB1C */ void *unk_B1C;
};

/* Used by bar_widget_destroy, sprite_widget_destroy and 2 more. */
struct BarWidgetDestroyRecord2 {
    /* 0x00 */ s32 widget;
    /* 0x04 */ s32 block_4;
    /* 0x08 */ s32 block_8;
    /* 0x0C */ s32 block_C;
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15;
    /* 0x16 */ u8 unk_16;
    /* 0x17 */ u8 unk_17;
    /* 0x18 */ u8 unk_18[8];
    /* 0x20 */ s32 pool;
    /* 0x24 */ void *unk_24;
    /* 0x28 */ s32 block_28;
    /* 0x2C */ u8 unk_2C;
};

/* Used by block_pool_init. */
struct BlockPoolRecord2 {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 buffer;
    /* 0x08 */ s32 buffer_size;
    /* 0x0C */ s32 block_size;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
};

/* Used by camera_blend_lerp, camera_blend_orbit and 2 more. */
struct CameraBlendCam2 {
    /* 0x00 */ vu0_v4 cam;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 centre;
    /* 0x40 */ u8 unk_40[0x54];
    /* 0x94 */ s32 player;
};

/* Used by camera_blend_orbit. */
struct CameraBlendOrbitRecord3 {
    /* 0x000 */ vu0_v4 unk_00;
    /* 0x010 */ u8 unk_10[0x180];
    /* 0x190 */ vu0_v4 centre;
    /* 0x1A0 */ u8 unk_1A0[0x102];
    /* 0x2A2 */ u8 unk_2A2;
    /* 0x2A3 */ u8 unk_2A3[0xDD];
    /* 0x380 */ vu0_v4 unk_380;
    /* 0x390 */ vu0_v4 unk_390;
    /* 0x3A0 */ vu0_v4 unk_3A0;
};

/* Used by camera_blend_pose_to_world. */
struct CameraBlendPoseRecord2 {
    /* 0x00 */ u8 unk_00[2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03[0x4d];
    /* 0x50 */ vu0_v4 unk_50;
    /* 0x60 */ vu0_v4 unk_60;
    /* 0x70 */ u8 unk_70[0x50];
    /* 0xC0 */ vu0_v4 unk_C0;
    /* 0xD0 */ vu0_v4 unk_D0;
};

/* In camera_views. Used by camera_blend_start. */
struct CameraView2 {
    /* 0x000 */ vu0_v4 unk_00;
    /* 0x010 */ u8 unk_10[0x40];
    /* 0x050 */ s32 rgb;
    /* 0x054 */ u8 unk_54[0x1ec];
    /* 0x240 */ s32 unk_240;
    /* 0x244 */ u8 unk_244[0xac];
    /* 0x2F0 */ vu0_v4 centre;
    /* 0x300 */ u8 quat[0x10];
    /* 0x310 */ u8 unk_310[0x40];
    /* 0x350 */ vu0_v4 quat_350;
    /* 0x360 */ vu0_v4 centre2;
    /* 0x370 */ vu0_v4 quat_370;
    /* 0x380 */ vu0_v4 unk_380;
    /* 0x390 */ u8 unk_390[0x10];
    /* 0x3A0 */ vu0_v4 unk_3A0;
};

/* Used by camera_blend_step. */
struct CameraBlendStepRecord2 {
    /* 0x000 */ vu0_v4 centre;
    /* 0x010 */ u8 unk_10[0x370];
    /* 0x380 */ vu0_v4 cam;
    /* 0x390 */ vu0_v4 unk_390;
    /* 0x3A0 */ vu0_v4 unk_3A0;
};

/* Used by camera_blend_to_hero_relative. */
struct CameraBlendToRecord2 {
    /* 0x000 */ u8 unk_00[0x190];
    /* 0x190 */ u8 origin[0x180];
    /* 0x310 */ u8 unk_310[0x20];
    /* 0x330 */ vu0_v4 unk_330;
    /* 0x340 */ vu0_v4 unk_340;
    /* 0x350 */ vu0_v4 unk_350;
    /* 0x360 */ u8 target[0x10];
    /* 0x370 */ vu0_v4 unk_370;
};

/* Used by camera_manager_update and fog_update_from_volume. */
struct FogUpdateFromCamera2 {
    /* 0x000 */ vu0_v4 unk_00;
    /* 0x010 */ u8 unk_10[0x10];
    /* 0x020 */ u8 unk_20[0x10];
    /* 0x030 */ u8 unk_30[0x10];
    /* 0x040 */ u8 unk_40[0x10];
    /* 0x050 */ void *active_cam;
    /* 0x054 */ void *cam;
    /* 0x058 */ u8 unk_58[0x248];
    /* 0x2A0 */ s16 unk_2A0;
    /* 0x2A2 */ u8 unk_2A2[0xde];
    /* 0x380 */ vu0_v4 matrix;
    /* 0x390 */ vu0_v4 unk_390;
    /* 0x3A0 */ vu0_v4 unk_3A0;
    /* 0x3B0 */ u8 unk_3B0[0x60];
    /* 0x410 */ vu0_v4 unk_410;
    /* 0x420 */ u8 unk_420[0x34];
    /* 0x454 */ s32 unk_454;
    /* 0x458 */ s32 timer;
};

/* Used by camera_mode_eligible, camera_select and 3 more. */
struct CameraModeEligibleRecord2 {
    /* 0x00 */ vu0_v4 camera;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ u8 unk_40[0x30];
    /* 0x70 */ void *unk_70;
    /* 0x74 */ u8 unk_74[4];
    /* 0x78 */ f32 blend_speed;
    /* 0x7C */ u8 priority;
    /* 0x7D */ u8 unk_7D;
    /* 0x7E */ s16 ending;
    /* 0x80 */ u8 unk_80[4];
    /* 0x84 */ s16 unk_84;
    /* 0x86 */ s16 unk_86;
    /* 0x88 */ u8 unk_88[4];
    /* 0x8C */ s16 front_camera_class_index;
    /* 0x8E */ s16 unk_8E;
    /* 0x90 */ u8 unk_90[4];
    /* 0x94 */ s32 view_index;
};

/* Used by camera_mode_eligible and camera_select. */
struct CameraModeEligibleRecord4 {
    /* 0x00 */ u8 unk_00[0x74];
    /* 0x74 */ u8 unk_74[0x8];
    /* 0x7C */ u8 unk_7C;
    /* 0x7D */ u8 unk_7D[7];
    /* 0x84 */ s16 unk_84;
    /* 0x86 */ s16 kind;
    /* 0x88 */ u8 unk_88[4];
    /* 0x8C */ s16 mode_row;
};

/* Used by camera_mode_eligible. */
struct CameraModeEligibleRule2 {
    /* 0x00 */ s32 state;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ u8 priority;
    /* 0x09 */ u8 asked_for;
};

/* Used by camera_switch and front_camera_class_init. */
struct FrontCameraClassPrevious2 {
    /* 0x00 */ vu0_v4 camera;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ u8 unk_40[0x3d];
    /* 0x7D */ u8 unk_7D;
    /* 0x7E */ s16 transition;
    /* 0x80 */ u8 unk_80[0xc];
    /* 0x8C */ s16 front_camera_class_index;
    /* 0x8E */ s16 unk_8E;
};

/* Used by clank_ring_init. */
struct ClankRingWidget2 {
    /* 0x00 */ u8 unk_00[0x48];
    /* 0x48 */ s16 unk_48;
    /* 0x4A */ s16 unk_4A;
    /* 0x4C */ u8 unk_4C[0xc];
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ u8 unk_60[0x14];
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 unk_78;
};

/* Used by configure_graphics_setup_dma_chain. */
struct ConfigureGraphicsSetupSkipTag2 {
    /* 0x00 */ u32 next_tag;
    /* 0x04 */ u32 packet_write;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
};

/* Used by dma_link_texture_side_chain. */
struct DmaLinkTextureSkipTag2 {
    /* 0x00 */ u32 next_tag;
    /* 0x04 */ u32 packet_write;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
};

/* Used by draw_gradient_quad. */
struct DrawGradientQuadRecord2 {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ long unk_08;
    /* 0x10 */ long unk_10;
    /* 0x18 */ long unk_18;
    /* 0x20 */ long unk_20;
    /* 0x28 */ long unk_28;
    /* 0x30 */ long unk_30;
    /* 0x38 */ long unk_38;
};

/* Used by widget3d_draw. */
struct DrawNativeQuadsTransform {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u8 unk_04[0x24];
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ u8 unk_2C[4];
    /* 0x30 */ vu0_v4 unk_30;
};

/* Used by draw_textured_quad. */
struct DrawTexturedQuadRecord2 {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ long tex;
    /* 0x10 */ long unk_10;
    /* 0x18 */ long colors;
    /* 0x20 */ long colors2;
    /* 0x28 */ long unk_28;
    /* 0x30 */ long unk_30;
    /* 0x38 */ long unk_38;
    /* 0x40 */ long unk_40;
    /* 0x48 */ long unk_48;
    /* 0x50 */ long unk_50;
    /* 0x58 */ long unk_58;
    /* 0x60 */ long unk_60;
    /* 0x68 */ long unk_68;
    /* 0x70 */ long unk_70;
    /* 0x78 */ long unk_78;
};

/* Used by draw_textured_quad and hud_arc. */
struct DrawTexturedQuadColors {
    /* 0x00 */ s32 colors;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* Used by font_draw_string and font_draw_string_gradient. */
struct FontDrawStringPacket {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x10];
};

/* Used by font_set_window_forward and text_box_init. */
struct FontSetWindowBox {
    /* 0x00 */ s16 top;
    /* 0x02 */ s16 bottom;
    /* 0x04 */ s16 left;
    /* 0x06 */ s16 right;
    /* 0x08 */ s16 anchor_x;
    /* 0x0A */ s16 anchor_y;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ s16 line_height;
    /* 0x12 */ s16 flags;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
};

/* Used by front_end_run. */
struct FrontEndRunRecord {
    /* 0x00 */ s32 dest;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[4];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 unk_24[0x34];
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ u8 unk_5C[4];
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ u8 unk_64[0x1FFF9C];
    /* 0x200000 */ u8 unk_200000[0x10];
};

/* Used by front_scene_load. */
struct FrontSceneLoadRecord2 {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u8 unk_02[2];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u16 unk_08;
    /* 0x0A */ u8 unk_0A[2];
    /* 0x0C */ u16 unk_0C;
    /* 0x0E */ u8 unk_0E[2];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[0x10];
};

/* Used by fx_quad_build and fx_quad_setup. */
struct FxQuadRecord4 {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ long unk_70;
    /* 0x78 */ long tex0;
    /* 0x80 */ long unk_80;
    /* 0x88 */ long unk_88;
};

/* Used by fx_strip_vu1_setup. */
struct FxStripVu1Packet2 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 unk_20[0x80];
    /* 0xA0 */ s32 unk_A0;
    /* 0xA4 */ s32 unk_A4;
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ f32 fog_mul;
    /* 0xB0 */ vu0_v4 unk_B0;
    /* 0xC0 */ vu0_v4 unk_C0;
    /* 0xD0 */ f32 fog_far_int;
    /* 0xD4 */ f32 unk_D4;
    /* 0xD8 */ s32 unk_D8;
    /* 0xDC */ s32 unk_DC;
    /* 0xE0 */ s32 unk_E0;
    /* 0xE4 */ s32 unk_E4;
    /* 0xE8 */ s32 unk_E8;
    /* 0xEC */ s32 unk_EC;
    /* 0xF0 */ u8 unk_F0[0x10];
};

/* Used by game_reset_to_new, memcard_read_slot_summary and 3 more. */
struct SaveSection {
    /* 0x00 */ s32 section;
    /* 0x04 */ s32 stored_crc;
    /* 0x08 */ u8 unk_08[0x2a];
    /* 0x32 */ u8 unk_32;
};

/* Used by gui_behavior_destroy, gui_keyframe_behavior_destroy and gui_pooled_behavior_destroy. */
struct GuiBehavior2 {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ void *unk_04;
    /* 0x08 */ u8 unk_08[0x20];
    /* 0x28 */ s32 block;
    /* 0x2C */ void *pool;
};

/* In disc_toc. Used by gui_memory_map_construct, play_movie and queue_movie. */
struct DiscToc2 {
    /* 0x0000 */ u8 unk_00[4];
    /* 0x0004 */ s32 unk_04;
    /* 0x0008 */ u8 unk_08[0x494c + DISC_TOC_SHIFT];
    /* 0x4954 */ s32 unk_4954;
    /* 0x4958 */ u8 unk_4958[0x1870];
    /* 0x61C8 */ s32 unk_61C8;
    /* 0x61CC */ s32 sectors;
};

/* Used by gui_sweep_init. */
struct GuiSweepRecord {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 last;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 context;
    /* 0x10 */ s32 callback;
};

/* Used by hud_counter_init, hud_counter_init_small and hud_counter_init_timed. */
struct HudCounterWidget2 {
    /* 0x00 */ u8 unk_00[0x48];
    /* 0x48 */ s16 unk_48;
    /* 0x4A */ s16 unk_4A;
    /* 0x4C */ u8 unk_4C[0xc];
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ u8 unk_60[0x1c];
    /* 0x7C */ s32 unk_7C;
};

/* Used by hud_draw_sprite_gradient. */
struct HudDrawSpriteRegs2 {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ long unk_08;
    /* 0x10 */ long unk_10;
    /* 0x18 */ long unk_18;
    /* 0x20 */ long unk_20;
    /* 0x28 */ long unk_28;
    /* 0x30 */ long unk_30;
    /* 0x38 */ long unk_38;
    /* 0x40 */ long unk_40;
    /* 0x48 */ long unk_48;
    /* 0x50 */ long unk_50;
    /* 0x58 */ long unk_58;
    /* 0x60 */ long unk_60;
    /* 0x68 */ long unk_68;
};

/* Used by hud_draw_sprite_gradient. */
struct HudDrawSpriteColors2 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* Used by hud_gui_init, message_box_update and 3 more. */
struct SpriteWidgetRecord2 {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ s32 pool;
    /* 0x24 */ u8 unk_24[4];
    /* 0x28 */ s32 sprite;
    /* 0x2C */ s8 unk_2C;
};

/* One entry of an image table: where the picture is, from the start of the table's data, and its size. */
struct ImageTableEntry2 {
    /* 0x00 */ s32 offset;
    /* 0x04 */ s32 size;
};

/* Used by image_loader_request. */
struct ImageLoaderRequestRecord2 {
    /* 0x00 */ s32 state;
    /* 0x04 */ u8 unk_04[8];
    /* 0x0C */ s32 buffer;
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ s32 table;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
};

/* Used by image_loader_update. */
struct ImageLoaderRecord2 {
    /* 0x00 */ s32 ready;
    /* 0x04 */ u8 unk_04[8];
    /* 0x0C */ s32 dest;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
};

/* Used by image_unpacker_update. */
struct ImageUnpackerRecord {
    /* 0x00 */ s32 state;
    /* 0x04 */ u8 unk_04[8];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
};

/* Used by init_memory_slots. */
struct InitMemorySlotsRecord2 {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ u32 unk_14;
    /* 0x18 */ u32 unk_18;
    /* 0x1C */ u8 unk_1C[0x4c];
    /* 0x68 */ u32 unk_68;
    /* 0x6C */ u32 unk_6C;
    /* 0x70 */ u32 unk_70;
    /* 0x74 */ u32 unk_74;
    /* 0x78 */ u32 unk_78;
    /* 0x7C */ u32 unk_7C;
    /* 0x80 */ u32 unk_80;
    /* 0x84 */ u32 unk_84;
    /* 0x88 */ u32 unk_88;
    /* 0x8C */ u32 high_end;
    /* 0x90 */ u32 unk_90;
    /* 0x94 */ u32 unk_94;
    /* 0x98 */ u32 unk_98;
    /* 0x9C */ u32 unk_9C;
};

/* Used by lerp_color4_method. */
struct LerpColor4MethodRecord2 {
    /* 0x00 */ s32 color;
    /* 0x04 */ s32 color2;
    /* 0x08 */ s32 color3;
    /* 0x0C */ s32 color4;
};

/* Used by lerp_float4_pairs_method. */
struct LerpFloat4PairsObject2 {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
};

/* Used by level_frame_count_update. */
struct LevelFrameCountRecord2 {
    /* 0x000 */ u8 unk_00[0x100];
    /* 0x100 */ f32 unk_100;
    /* 0x104 */ f32 unk_104;
    /* 0x108 */ f32 unk_108;
    /* 0x10C */ f32 unk_10C;
    /* 0x110 */ u8 unk_110[0x90];
    /* 0x1A0 */ s32 unk_1A0;
};

/* Used by light_pieces_release. */
struct LightPiecesReleaseLists {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s32 buffer;
};

/* Used by list_widget_animate_scroll, list_widget_finish_scroll and 5 more. */
struct ListWidgetRecord2 {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ s32 row_count;
    /* 0x10 */ u8 unk_10[0xc];
    /* 0x1C */ s32 scroll_state;
    /* 0x20 */ u8 unk_20[0x34];
    /* 0x54 */ f32 row_height;
    /* 0x58 */ f32 offset;
    /* 0x5C */ u8 unk_5C[4];
    /* 0x60 */ f32 width_60;
    /* 0x64 */ f32 height_64;
    /* 0x68 */ u8 unk_68[4];
    /* 0x6C */ f32 frame;
    /* 0x70 */ u8 unk_70[0xc];
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 width_84;
    /* 0x88 */ f32 height_88;
    /* 0x8C */ u8 unk_8C[0x1c];
    /* 0xA8 */ u8 visible;
    /* 0xA9 */ u8 visible2;
};

/* Used by list_widget_construct, list_widget_set_highlight and 2 more. */
struct ListWidgetRecord5 {
    /* 0x00 */ s8 list;
    /* 0x01 */ u8 unk_01[0x77];
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ u8 unk_7C[8];
    /* 0x84 */ f32 width;
    /* 0x88 */ u8 unk_88[0x18];
    /* 0xA0 */ f32 margin;
    /* 0xA4 */ f32 unk_A4;
    /* 0xA8 */ u8 unk_A8[1];
    /* 0xA9 */ s8 unk_A9;
};

/* Used by list_widget_set_colors. */
struct ListWidgetSetRecord3 {
    /* 0x00 */ u8 unk_00[0x8c];
    /* 0x8C */ s32 color0;
    /* 0x90 */ s32 color1;
    /* 0x94 */ s32 color2;
    /* 0x98 */ s32 color3;
};

/* Used by list_widget_set_highlight. */
struct ListWidgetSetValues {
    /* 0x00 */ u8 unk_00[0x5c];
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 width;
    /* 0x64 */ f32 height;
    /* 0x68 */ f32 end_offset;
    /* 0x6C */ f32 end_angle;
};

/* Used by load_cutscene_chunk. */
struct LoadCutsceneChunkRecord4 {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u8 unk_02[6];
    /* 0x08 */ u16 unk_08;
    /* 0x0A */ u8 unk_0A[2];
    /* 0x0C */ u16 unk_0C;
    /* 0x0E */ u8 unk_0E[2];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[0x10];
};

/* Used by matrix_to_angles and moby_record_motion. */
struct MatrixToAnglesRecord2 {
    /* 0x00 */ f32 first_angle;
    /* 0x04 */ f32 angle;
    /* 0x08 */ f32 angle2;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ u8 unk_30[0xc];
    /* 0x3C */ s32 unk_3C;
};

/* Used by matrix_to_angles. */
struct MatrixToAnglesRecord4 {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
};

/* Used by matrix_to_quaternion. */
struct MatrixToQuaternionRecord2 {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
};

/* Used by memcard_update. */
struct MemcardRecord4 {
    /* 0x00 */ u8 unk_00[0x1c];
    /* 0x1C */ u8 unk_1C;
    /* 0x1D */ u8 unk_1D;
    /* 0x1E */ u8 unk_1E[7];
    /* 0x25 */ u8 unk_25;
    /* 0x26 */ u8 unk_26[3];
    /* 0x29 */ u8 unk_29;
    /* 0x2A */ u8 unk_2A[3];
    /* 0x2D */ u8 unk_2D;
};

/* Used by memcard_update. */
struct MemcardRecord5 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 transfer_size;
    /* 0x10 */ s32 unk_10;
};

/* Used by message_box_init. */
struct MessageBoxPosition2 {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* Used by message_box_init. */
struct MessageBoxTextColor2 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* Used by message_screen_moby_draw. */
struct MessageScreenMobyRecord {
    /* 0x00 */ s32 texture;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ long tex0_out;
    /* 0x10 */ u8 unk_10[0x41];
    /* 0x51 */ u8 unk_51;
};

/* Used by moby_get_reaction_values. */
struct MobyGetReactionRecord {
    /* 0x00 */ u8 unk_00[1];
    /* 0x01 */ u8 keyframe;
    /* 0x02 */ u8 unk_02[2];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
};

/* Used by moby_upload_palettes. */
struct MobyUploadPalettesSkipTag {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 packet_write;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ u8 unk_10[0x10];
};

/* Used by moby_upload_palettes. */
struct MobyUploadPalettesTag {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 packet_write;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ u8 unk_10[0x10];
};

/* Used by options_reload_language. */
struct OptionsReloadLanguageBanks {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[4];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ s32 unk_20;
};

/* Used by particle_textures_init. */
struct ParticleTexturesHeader2 {
    /* 0x00 */ s32 entry_count;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ s32 data_offset;
    /* 0x0C */ s32 data_size;
    /* 0x10 */ u8 unk_10[0x10];
};

/* Used by scene_apply_camera_key. */
struct SceneApplyCameraRecord2 {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ f32 angles_x;
};

/* Used by shrub_build_texture_dma. */
struct ShrubBuildTextureSkipTag {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
};

/* Used by sky_shell_rotate. */
struct SkyShellRotateHeader {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s16 angle_x;
    /* 0x06 */ s16 angle_y;
    /* 0x08 */ s16 angle_z;
    /* 0x0A */ s16 spin_x;
    /* 0x0C */ s16 spin_y;
    /* 0x0E */ s16 spin_z;
};

/* Used by sound_record_set_field_front. */
struct SoundRecordSetRecord {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ void *unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[0x24];
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ vu0_v4 unk_50;
};

/* Used by sound_slot_start_callback. */
struct SoundSlotStartRecord2 {
    /* 0x00 */ s32 handle;
    /* 0x04 */ u8 unk_04[0xc];
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 unk_11[0xb];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 unk_20[0x20];
    /* 0x40 */ s32 unk_40;
};

/* Used by sprite_widget_init. */
struct SpriteWidgetRecord4 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* Used by tfrag_upload_textures. */
struct TfragUploadTexturesSkipTag {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
};

/* Used by tween_play and weapon_panel_reset_wheel_front. */
struct WeaponPanelResetTween2 {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ s32 direction;
    /* 0x20 */ u8 unk_20[8];
    /* 0x28 */ u8 unk_28;
};

/* Used by update_letterbox. */
struct UpdateLetterboxVertices2 {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ long unk_08;
    /* 0x10 */ long unk_10;
    /* 0x18 */ long unk_18;
    /* 0x20 */ long unk_20;
    /* 0x28 */ long unk_28;
    /* 0x30 */ long unk_30;
    /* 0x38 */ long unk_38;
};

/* Used by upload_texture. */
struct UploadTexturePacket {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ s16 block;
    /* 0x26 */ u8 buffer_width;
    /* 0x27 */ u8 unk_27[9];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ u8 unk_38[0x18];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ u8 unk_54[0xc];
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ u8 unk_68[4];
    /* 0x6C */ s32 unk_6C;
};

/* Used by vi_buf_count. */
struct ViBufCountRecord2 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18[0x28];
    /* 0x40 */ s32 unk_40;
};

/* Used by vi_buf_stop_dma. */
struct ViBufStopRecord2 {
    /* 0x00 */ u8 unk_00[0x1c];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
};

/* Used by view_matrices_update. */
struct ViewMatricesRecord {
    /* 0x000 */ f32 unk_00;
    /* 0x004 */ f32 unk_04;
    /* 0x008 */ f32 unk_08;
    /* 0x00C */ f32 unk_0C;
    /* 0x010 */ f32 unk_10;
    /* 0x014 */ f32 unk_14;
    /* 0x018 */ f32 unk_18;
    /* 0x01C */ f32 unk_1C;
    /* 0x020 */ f32 unk_20;
    /* 0x024 */ f32 unk_24;
    /* 0x028 */ f32 unk_28;
    /* 0x02C */ f32 unk_2C;
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ f32 unk_34;
    /* 0x038 */ f32 unk_38;
    /* 0x03C */ f32 unk_3C;
    /* 0x040 */ u8 unk_40[0x40];
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ f32 unk_84;
    /* 0x088 */ f32 unk_88;
    /* 0x08C */ f32 unk_8C;
    /* 0x090 */ f32 unk_90;
    /* 0x094 */ f32 unk_94;
    /* 0x098 */ f32 unk_98;
    /* 0x09C */ f32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ f32 unk_A4;
    /* 0x0A8 */ f32 unk_A8;
    /* 0x0AC */ f32 unk_AC;
    /* 0x0B0 */ f32 unk_B0;
    /* 0x0B4 */ f32 unk_B4;
    /* 0x0B8 */ f32 unk_B8;
    /* 0x0BC */ f32 unk_BC;
    /* 0x0C0 */ u8 unk_C0[0x60];
    /* 0x120 */ vu0_v4 unk_120;
    /* 0x130 */ vu0_v4 unk_130;
};

/* Used by view_matrices_update. */
struct ViewMatricesProj {
    /* 0x000 */ u8 unk_00[0x160];
    /* 0x160 */ vu0_v4 unk_160;
    /* 0x170 */ vu0_v4 unk_170;
    /* 0x180 */ u8 unk_180[0x20];
    /* 0x1A0 */ f32 unk_1A0;
    /* 0x1A4 */ f32 unk_1A4;
    /* 0x1A8 */ f32 unk_1A8;
    /* 0x1AC */ u8 unk_1AC[0x14];
    /* 0x1C0 */ f32 scale;
    /* 0x1C4 */ f32 unk_1C4;
};

/* Used by vo_buf_get_data and vo_buf_is_full. */
struct VoBufRecord {
    /* 0x00 */ s32 vo_buf;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
};

/* Used by voice_update_callback. */
struct VoiceUpdateCallbackRecord2 {
    /* 0x00 */ s32 handle;
    /* 0x04 */ u8 unk_04[0xc];
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 unk_11[2];
    /* 0x13 */ u8 unk_13;
    /* 0x14 */ u8 unk_14[8];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 unk_20[0x20];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u8 unk_44[8];
    /* 0x4C */ s32 unk_4C;
};

/* Used by widget3d_destroy. */
struct Widget3dDestroyWidget2 {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s32 pool;
    /* 0x24 */ void *unk_24;
    /* 0x28 */ s32 block_28;
    /* 0x2C */ s32 block_2C;
    /* 0x30 */ u8 unk_30[8];
    /* 0x38 */ u8 unk_38;
    /* 0x39 */ u8 unk_39;
};

/* Used by widget3d_init. */
struct Widget3dRecord2 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* Used by widget_init. */
struct WidgetRecord2 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* Used by ease_hermite_evaluate. */
struct EaseHermiteEvaluateCurve {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
};

/* Used by list_widget_release. */
struct ListWidgetReleaseList {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01[0x17];
    /* 0x18 */ s32 slot;
};

/* Used by music_transition_start_callback. */
struct MusicTransitionStartCallbackChannel {
    /* 0x00 */ u8 unk_00[0xa];
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ u8 unk_0C[0x4];
    /* 0x10 */ s16 unk_10;
};

/* Used by pool_free. */
struct PoolFreePool {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
};

/* Used by stream_voice_start. */
struct StreamVoiceStartRecord {
    /* 0x000 */ u8 unk_00[0xc4];
    /* 0x0C4 */ void *unk_C4;
    /* 0x0C8 */ u16 unk_C8;
    /* 0x0CA */ s16 unk_CA;
    /* 0x0CC */ s16 volume;
    /* 0x0CE */ u8 unk_CE[0xe];
    /* 0x0DC */ s32 moby;
    /* 0x0E0 */ u8 unk_E0[0x8];
    /* 0x0E8 */ f32 unk_E8;
    /* 0x0EC */ u8 unk_EC[0x14];
    /* 0x100 */ s32 unk_100;
};

/* Used by stream_voice_started_callback. */
struct StreamVoiceStartedCallbackChannel {
    /* 0x00 */ u8 unk_00[0xa];
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ u8 unk_0C[0x14];
    /* 0x20 */ s32 slot;
};

/* Used by begin_dma_section. */
struct BeginDmaSectionD001D9EA0 {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 unk_28[0x1c];
    /* 0x44 */ s32 unk_44;
};

/* Used by fx_quad_setup. */
struct FxQuadSetupMode {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* Used by fx_screen_rect, fx_screen_rect_textured_rotated and 5 more. */
struct FxScreenRectFrontDmaCursor {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ u32 unk_14;
    /* 0x18 */ u32 unk_18;
    /* 0x1C */ u32 unk_1C;
    /* 0x20 */ unsigned long unk_20;
    /* 0x28 */ u32 unk_28;
    /* 0x2C */ u32 unk_2C;
};

/* Used by gui_page_current_place and gui_page_index. */
struct GuiPageCurrentPlacePage {
    /* 0x000 */ u8 unk_00[0x1bc];
    /* 0x1BC */ s32 unk_1BC;
    /* 0x1C0 */ s32 unk_1C0;
};

/* Used by moby_play_sound and sound_stop. */
struct MobyPlaySoundSlotBase {
    /* 0x000 */ u8 unk_00[0xca];
    /* 0x0CA */ s16 sound_index;
    /* 0x0CC */ u8 unk_CC[0x10];
    /* 0x0DC */ s32 moby;
    /* 0x0E0 */ u8 unk_E0[0x20];
    /* 0x100 */ s32 unk_100;
    /* 0x104 */ u8 unk_104[0x4];
    /* 0x108 */ s32 unk_108;
};

/* Used by view_matrices_update. */
struct ViewMatricesD00225B80 {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ u8 unk_30[0xc];
    /* 0x3C */ f32 unk_3C;
};

#endif
