#ifndef STRUCTS_BOOT_ELF_RECORDS_H
#define STRUCTS_BOOT_ELF_RECORDS_H

/* Records that the boot elf code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "version.h"
#include "common.h"
#include "vu0.h"

struct Moby;
struct GuiElementMethods;

/* Used by _getAllRefs and _motionComp0. */
struct GetAllRefsPmv {
    /* 0x00 */ s32 mv_x_0;
    /* 0x04 */ s32 mv_y_4;
    /* 0x08 */ s32 mv_x_8;
    /* 0x0C */ s32 mv_y_C;
    /* 0x10 */ s32 mv_x_10;
    /* 0x14 */ s32 mv_y_14;
    /* 0x18 */ s32 mv_x_18;
    /* 0x1C */ s32 mv_y_1C;
};

/* Used by _getAllRefs and _motionComp0. */
struct GetAllRefsSel {
    /* 0x00 */ s32 src_field_0;
    /* 0x04 */ s32 src_field_4;
    /* 0x08 */ s32 src_field_8;
    /* 0x0C */ s32 src_field_C;
};

/* Used by _groupOfPicturesHeader. */
struct GroupOfPicturesHeaderRecord {
    /* 0x000 */ u8 unk_00[0xfc];
    /* 0x0FC */ s32 unk_FC;
    /* 0x100 */ u8 unk_100[0xb4];
    /* 0x1B4 */ s32 unk_1B4;
    /* 0x1B8 */ s32 unk_1B8;
    /* 0x1BC */ u8 unk_1BC[0x6a0];
    /* 0x85C */ s32 unk_85C;
    /* 0x860 */ s32 unk_860;
    /* 0x864 */ s32 unk_864;
};

/* In particle_pool_slots. Used by add_pool_particle. In particle_pool_slots. Used by
   spawn_particle. */
struct ParticlePoolSlot {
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

/* Used by arena_init. */
struct ArenaRecord {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 size;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* Used by armor_attach. */
struct ArmorAttachDest {
    /* 0x00 */ void *unk_00;
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ u8 unk_07;
    /* 0x08 */ u8 unk_08[0x18];
    /* 0x20 */ void *unk_20;
};

/* Used by armor_attach. */
struct ArmorAttachModel {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
};

/* Used by armor_relocate. */
struct ArmorRelocateModel {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03[1];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
};

/* Used by audio_decoder_end_put. */
struct AudioDecoderEndRecord {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[0x28];
    /* 0x30 */ s32 header_count;
    /* 0x34 */ u8 unk_34[4];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
};

/* Used by audio_decoder_free_spans. */
struct AudioDecoderFreeRecord {
    /* 0x00 */ u8 unk_00[0x48];
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 iop_size;
    /* 0x50 */ u8 unk_50[8];
    /* 0x58 */ s32 write_pos;
};

/* Used by audio_decoder_is_preloaded. */
struct AudioDecoderIsRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 state;
    /* 0x08 */ u8 unk_08[0x44];
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 unk_50;
};

/* Used by audio_decoder_reset. */
struct AudioDecoderResetRecord {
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
struct Widget {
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
struct BarWidgetDestroyRecord {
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
struct BlockPoolRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 buffer;
    /* 0x08 */ s32 buffer_size;
    /* 0x0C */ s32 block_size;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
};

/* Used by camera_blend_lerp, camera_blend_orbit and 3 more. */
struct CameraBlendCam {
    /* 0x00 */ vu0_v4 cam;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 centre;
    /* 0x40 */ u8 unk_40[0x54];
    /* 0x94 */ s32 camera_view_index;
};

/* Used by camera_blend_orbit. */
struct CameraBlendOrbitRecord {
    /* 0x00 */ f32 angle;
    /* 0x04 */ f32 angle2;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ s32 timer;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18[8];
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ u8 quat[0x10];
    /* 0x50 */ vu0_v4 unk_50;
    /* 0x60 */ vu0_v4 unk_60;
};

/* Used by camera_blend_orbit. */
struct CameraBlendOrbitRecord2 {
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
struct CameraBlendPoseRecord {
    /* 0x00 */ u8 unk_00[2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03[0x4d];
    /* 0x50 */ vu0_v4 unk_50;
    /* 0x60 */ vu0_v4 unk_60;
    /* 0x70 */ u8 unk_70[0x50];
    /* 0xC0 */ vu0_v4 unk_C0;
    /* 0xD0 */ vu0_v4 unk_D0;
};

/* In camera_views. Used by camera_blend_start and camera_shake_apply. */
struct CameraViewRecord {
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

/* Used by camera_blend_to_hero_relative. */
struct CameraBlendToRecord {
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
struct FogUpdateFromCamera {
    /* 0x000 */ vu0_v4 unk_00;
    /* 0x010 */ u8 unk_10[0x10];
    /* 0x020 */ u8 unk_20[0x10];
    /* 0x030 */ u8 unk_30[0x10];
    /* 0x040 */ u8 unk_40[0x10];
    /* 0x050 */ void *active_cam;
    /* 0x054 */ s32 cam;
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
struct CameraModeEligibleRecord {
    /* 0x00 */ vu0_v4 camera;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ u8 unk_40[0x24];
    /* 0x64 */ u8 unk_64[0xC];
    /* 0x70 */ void *unk_70;
    /* 0x74 */ u8 unk_74[4];
    /* 0x78 */ f32 blend_speed;
    /* 0x7C */ u8 unk_7C;
    /* 0x7D */ u8 unk_7D;
    /* 0x7E */ s16 unk_7E;
    /* 0x80 */ u8 unk_80[4];
    /* 0x84 */ s16 unk_84;
    /* 0x86 */ s16 unk_86;
    /* 0x88 */ u8 unk_88[4];
    /* 0x8C */ s16 camera_type_index;
    /* 0x8E */ s16 unk_8E;
    /* 0x90 */ u8 unk_90[4];
    /* 0x94 */ s32 view_index;
    /* 0x98 */ u8 unk_98[0x18];
    /* 0xB0 */ u8 unk_B0[0x10];
};

/* Used by camera_switch and front_camera_class_init. */
struct FrontCameraClassPrevious {
    /* 0x00 */ vu0_v4 camera;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ u8 unk_40[0x24];
    /* 0x64 */ u8 unk_64[0x19];
    /* 0x7D */ u8 unk_7D;
    /* 0x7E */ s16 transition;
    /* 0x80 */ u8 unk_80[0xc];
    /* 0x8C */ s16 camera_type_index;
    /* 0x8E */ s16 unk_8E;
};

/* Used by camera_switch. */
struct CameraSwitchView {
    /* 0x000 */ vu0_v4 unk_00;
    /* 0x010 */ u8 unk_10[0x40];
    /* 0x050 */ void *previous_50;
    /* 0x054 */ void *previous_54;
    /* 0x058 */ u8 unk_58[0x248];
    /* 0x2A0 */ s16 unk_2A0;
    /* 0x2A2 */ u8 unk_2A2[1];
    /* 0x2A3 */ u8 unk_2A3;
    /* 0x2A4 */ u8 unk_2A4[0x1b0];
    /* 0x454 */ s32 unk_454;
    /* 0x458 */ s32 unk_458;
};

/* Used by clank_ring_init. */
struct ClankRingWidget {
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

/* In packet_write_ptr. Used by configure_graphics_setup_dma_chain, dma_link_texture_side_chain
   and 14 more. */
struct PacketWritePtrRecord {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 packet_write;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ long unk_10;
    /* 0x18 */ u8 unk_18[0xc];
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

/* Used by configure_graphics_setup_dma_chain. */
struct ConfigureGraphicsSetupSkipTag {
    /* 0x00 */ u32 next_tag;
    /* 0x04 */ u32 packet_write;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
};

/* Used by dma_link_texture_side_chain. */
struct DmaLinkTextureSkipTag {
    /* 0x00 */ u32 next_tag;
    /* 0x04 */ u32 packet_write;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
};

/* Used by draw_gradient_quad. */
struct DrawGradientQuadRecord {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ long unk_08;
    /* 0x10 */ long unk_10;
    /* 0x18 */ long unk_18;
    /* 0x20 */ long unk_20;
    /* 0x28 */ long unk_28;
    /* 0x30 */ long unk_30;
    /* 0x38 */ long unk_38;
};

/* Used by draw_textured_quad. */
struct DrawTexturedQuadRecord {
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
struct DrawTexturedQuadRecord3 {
    /* 0x00 */ s32 colors;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* Used by dualPrimeVector. */
struct DualPrimeVectorDmv {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 timer;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* Used by font_draw_string and font_draw_string_gradient. */
struct FontDrawStringPacketStart {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x10];
};

/* Used by font_set_window_forward and text_box_init. */
struct FontSetWindowTextBox {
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

/* Used by front_scene_load. */
struct FrontSceneLoadRecord {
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

/* Used by frontend_run_boot. */
struct FrontendRunBootImg {
    /* 0x00 */ s32 buffer;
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

/* In cd_scmd_send_buffer. Used by func_00122810, func_0012BD50 and 3 more. */
struct CdScmdSendBuffer {
    /* 0x00 */ s32 send;
    /* 0x04 */ s32 port;
    /* 0x08 */ s32 slot;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ void *iop_buffer;
};

/* In cd_scmd_receive_buffer. Used by func_0012B300 and sce_cd_get_error. */
struct CdScmdReceiveBuffer {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* In dma_channel_registers. Used by func_0012D678. */
struct DmaChannelRegister {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u8 unk_04[0xc];
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ u8 unk_14[0x1c];
    /* 0x30 */ u32 unk_30;
    /* 0x34 */ u8 unk_34[0xc];
    /* 0x40 */ u32 unk_40;
    /* 0x44 */ u8 unk_44[0xc];
    /* 0x50 */ u32 unk_50;
    /* 0x54 */ u8 unk_54[0x2c];
    /* 0x80 */ u32 unk_80;
};

/* Used by fx_quad_build and fx_quad_setup. */
struct FxQuadRecord3 {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ long unk_70;
    /* 0x78 */ long tex0;
    /* 0x80 */ long unk_80;
    /* 0x88 */ long unk_88;
};

/* Used by fx_screen_rect. */
struct FxScreenRectVertices {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ long unk_08;
    /* 0x10 */ long unk_10;
    /* 0x18 */ long unk_18;
};

/* Used by game_reset_to_new, memcard_read_slot_summary and 3 more. */
struct SaveRecord {
    /* 0x00 */ s32 length;
    /* 0x04 */ s32 copy_size;
    /* 0x08 */ u8 unk_08[0x4];
    /* 0x0C */ u8 unk_0C[0x4];
    /* 0x10 */ u8 unk_10[0x22];
    /* 0x32 */ u8 unk_32;
    /* 0x33 */ u8 unk_33[0x55];
    /* 0x88 */ u8 unk_88[0x10];
};

/* Used by gui_behavior_destroy, gui_keyframe_behavior_destroy and gui_pooled_behavior_destroy. */
struct GuiBehavior {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ void *unk_04;
    /* 0x08 */ u8 unk_08[0x20];
    /* 0x28 */ s32 block;
    /* 0x2C */ void *pool;
};

/* In disc_toc. Used by gui_memory_map_construct, play_movie and queue_movie. */
struct DiscTocRecord {
    /* 0x0000 */ u8 unk_00[4];
    /* 0x0004 */ s32 unk_04;
    /* 0x0008 */ u8 unk_08[0x494c];
    /* 0x4954 */ s32 unk_4954;
    /* 0x4958 */ u8 unk_4958[0x1870];
    /* 0x61C8 */ s32 unk_61C8;
    /* 0x61CC */ s32 unk_61CC;
};

/* Used by gui_sweep_init. */
struct GuiSweepSweeper {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 last;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 context;
    /* 0x10 */ s32 callback_fn;
};

/* Used by hud_counter_init, hud_counter_init_small and hud_counter_init_timed. */
struct HudCounterWidget {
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
struct HudDrawSpriteRegs {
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
struct HudDrawSpriteColors {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* Used by hud_gui_init, message_box_update and 3 more. */
struct SpriteWidgetRecord {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ s32 pool;
    /* 0x24 */ u8 unk_24[4];
    /* 0x28 */ s32 sprite;
    /* 0x2C */ s8 unk_2C;
};

/* One entry of an image table: where the picture is, from the start of the table's data, and its size. */
struct ImageTableEntry {
    /* 0x00 */ s32 offset;
    /* 0x04 */ s32 size;
};

/* Used by image_loader_request. */
struct ImageLoaderRequestRecord {
    /* 0x00 */ s32 state;
    /* 0x04 */ u8 unk_04[8];
    /* 0x0C */ s32 buffer;
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ s32 table;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
};

/* Used by image_loader_update. */
struct ImageLoaderRecord {
    /* 0x00 */ s32 done_state;
    /* 0x04 */ u8 unk_04[8];
    /* 0x0C */ s32 buffer;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
};

/* Used by image_unpacker_update. */
struct ImageUnpackerJob {
    /* 0x00 */ s32 state;
    /* 0x04 */ u8 unk_04[8];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
};

/* Used by init_memory_slots. */
struct InitMemorySlotsRecord {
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
struct LerpColor4MethodRecord {
    /* 0x00 */ s32 color;
    /* 0x04 */ s32 color2;
    /* 0x08 */ s32 color3;
    /* 0x0C */ s32 color4;
};

/* Used by lerp_float4_pairs_method. */
struct LerpFloat4PairsObject {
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

/* In render_view_state. Used by level_change and view_matrices_update. */
struct RenderViewStateRecord {
    /* 0x000 */ u8 unk_00[0x160];
    /* 0x160 */ vu0_v4 unk_160;
    /* 0x170 */ vu0_v4 unk_170;
    /* 0x180 */ u8 unk_180[0x20];
    /* 0x1A0 */ f32 unk_1A0;
    /* 0x1A4 */ f32 unk_1A4;
    /* 0x1A8 */ f32 unk_1A8;
    /* 0x1AC */ u8 unk_1AC[0x14];
    /* 0x1C0 */ f32 scale_1C0;
    /* 0x1C4 */ f32 scale_1C4;
    /* 0x1C8 */ u8 unk_1C8[0x60];
    /* 0x228 */ s32 unk_228;
    /* 0x22C */ f32 fog_far_dist;
    /* 0x230 */ u8 unk_230[8];
    /* 0x238 */ f32 fog_near_int;
    /* 0x23C */ f32 fog_far_int;
    /* 0x240 */ u8 unk_240[0x10];
    /* 0x250 */ s32 unk_250;
    /* 0x254 */ s32 unk_254;
    /* 0x258 */ s32 unk_258;
};

/* Used by level_frame_count_update. */
struct LevelFrameCountRecord {
    /* 0x000 */ u8 unk_00[0x100];
    /* 0x100 */ f32 unk_100;
    /* 0x104 */ f32 unk_104;
    /* 0x108 */ f32 unk_108;
    /* 0x10C */ f32 unk_10C;
    /* 0x110 */ u8 unk_110[0x90];
    /* 0x1A0 */ s32 unk_1A0;
};

/* Used by light_pieces_release. */
struct LightPiecesReleaseCache {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s32 buffer;
};

/* Used by list_widget_animate_scroll, list_widget_finish_scroll and 5 more. */
struct ListWidgetRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 next_top;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ s32 row_count;
    /* 0x10 */ u8 unk_10[0xc];
    /* 0x1C */ s32 scroll_state;
    /* 0x20 */ u8 unk_20[0x34];
    /* 0x54 */ f32 row_spacing;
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
    /* 0xA8 */ u8 visible_A8;
    /* 0xA9 */ u8 visible_A9;
};

/* Used by list_widget_construct, list_widget_set_highlight and 2 more. */
struct ListWidgetRecord3 {
    /* 0x00 */ s8 list;
    /* 0x01 */ u8 unk_01[0x6f];
    /* 0x70 */ f32 x_offset;
    /* 0x74 */ u8 visible;
    /* 0x75 */ u8 unk_75[3];
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 width;
    /* 0x88 */ f32 height_88;
    /* 0x8C */ u8 unk_8C[0x14];
    /* 0xA0 */ f32 inset;
    /* 0xA4 */ f32 height_A4;
    /* 0xA8 */ u8 unk_A8[1];
    /* 0xA9 */ s8 unk_A9;
};

/* Used by list_widget_construct. */
struct ListWidgetConstructWords {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 unk_20[0x30];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ u8 unk_5C[0x1c];
    /* 0x78 */ s32 unk_78;
};

/* Used by list_widget_set_colors. */
struct ListWidgetSetRecord2 {
    /* 0x00 */ u8 unk_00[0x8c];
    /* 0x8C */ s32 color0;
    /* 0x90 */ s32 color1;
    /* 0x94 */ s32 color2;
    /* 0x98 */ s32 color3;
};

/* Used by list_widget_set_highlight. */
struct ListWidgetSetFloatPtr {
    /* 0x00 */ u8 unk_00[0x5c];
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 width;
    /* 0x64 */ f32 height;
    /* 0x68 */ f32 arrow_offset;
    /* 0x6C */ f32 arrow_value;
};

/* Used by load_cutscene_chunk. */
struct LoadCutsceneChunkRecord3 {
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
struct MatrixToAnglesRecord {
    /* 0x00 */ f32 angles;
    /* 0x04 */ f32 angle;
    /* 0x08 */ f32 saved_z;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ u8 unk_30[0xc];
    /* 0x3C */ s32 unk_3C;
};

/* Used by matrix_to_angles. */
struct MatrixToAnglesRecord3 {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
};

/* Used by matrix_to_quaternion. */
struct MatrixToQuaternionRecord {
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

/* Used by mc_get_info_complete. */
struct McGetInfoReply {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[0x88];
    /* 0x90 */ s32 unk_90;
};

/* Used by memcard_update. */
struct MemcardRecord3 {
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
struct MemcardDiscData {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 io_size;
    /* 0x10 */ s32 unk_10;
};

/* Used by message_box_init. */
struct MessageBoxPosition {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* Used by message_box_init. */
struct MessageBoxTextColor {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* In scene_caption_state. Used by message_screen_moby_draw and message_screen_text_draw. */
struct SceneCaptionState {
    /* 0x00 */ s32 image;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ long tex0_out;
    /* 0x10 */ u8 scale_y[0x41];
    /* 0x51 */ u8 unk_51;
};

/* Used by moby_get_reaction_values. */
struct MobyGetReactionParams {
    /* 0x00 */ u8 unk_00[1];
    /* 0x01 */ u8 key;
    /* 0x02 */ u8 unk_02[2];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
};

/* Used by moby_get_reaction_values_boot_us. */
struct MobyGetReactionRecord2 {
    /* 0x00 */ u8 unk_00[1];
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02[2];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
};

/* Used by moby_play_sound. */
struct MobyPlaySoundSlotData {
    /* 0x000 */ u8 unk_00[0xca];
    /* 0x0CA */ s16 sound_index;
    /* 0x0CC */ u8 unk_CC[0x10];
    /* 0x0DC */ s32 moby;
    /* 0x0E0 */ u8 unk_E0[0x28];
    /* 0x108 */ s32 unk_108;
};

/* Used by moby_upload_palettes. */
struct MobyUploadPalettesPatch {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 packet_write;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ u8 unk_10[0x10];
};

/* Used by movie_playback_loop, mpeg_is_end and 5 more. */
struct VideoDecMpeg {
    /* 0x00 */ s32 width;
    /* 0x04 */ s32 height;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[0x34];
    /* 0x40 */ void *work;
    /* 0x44 */ u8 unk_44[4];
    /* 0x48 */ u8 unk_48[0x60];
    /* 0xA8 */ s32 state;
};

/* Used by mpeg_byte_align_boot, mpeg_skip_bits_boot and 2 more. */
struct MpegSkipRecord {
    /* 0x000 */ u8 unk_00[0x828];
    /* 0x828 */ s32 unk_828;
    /* 0x82C */ s32 command_type;
    /* 0x830 */ u8 unk_830[0x18];
    /* 0x848 */ s32 unk_848;
    /* 0x84C */ s32 unk_84C;
};

/* Used by mpeg_read_slice_header. */
struct MpegReadSlicePmv {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
};

/* Used by music_transition_start_callback. */
struct MusicTransitionStartChannel {
    /* 0x00 */ s32 handle;
    /* 0x04 */ u8 unk_04[6];
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ s16 unk_10;
};

/* Used by options_reload_language. */
struct OptionsReloadLanguageTextBundle {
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
struct ParticleTexturesHeader {
    /* 0x00 */ s32 entry_count;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ s32 data_offset;
    /* 0x0C */ s32 data_size;
};

/* Used by sce_ipu_stop_dma. */
struct SceIpuStopWords {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ u32 unk_14;
    /* 0x18 */ u32 unk_18;
    /* 0x1C */ u32 unk_1C;
    /* 0x20 */ u32 unk_20;
};

/* Used by scene_apply_camera_key. */
struct SceneApplyCameraRecord {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ f32 angles_x;
};

/* Used by screen_chunk_load and screen_tex_table_load. */
struct ScreenHeader {
    /* 0x00 */ s32 header;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ f32 scale;
    /* 0x0C */ s32 unk_0C;
};

/* Used by sky_shell_rotate. */
struct SkyShellRotateRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s16 angle_x;
    /* 0x06 */ s16 angle_y;
    /* 0x08 */ s16 angle_z;
    /* 0x0A */ s16 speed_x;
    /* 0x0C */ s16 speed_y;
    /* 0x0E */ s16 speed_z;
};

/* Used by sound_group_volumes_rebuild. */
struct SoundGroupVolumesRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 effects_setting;
    /* 0x0C */ s32 scaled_C;
    /* 0x10 */ s32 scaled_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18[0x10];
};

/* Used by sound_init. */
struct SoundVolumes {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
};

/* Used by sound_record_set_field_front. */
struct SoundRecordSetObject {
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
struct SoundSlotStartRecord {
    /* 0x00 */ s32 handle;
    /* 0x04 */ u8 unk_04[0xc];
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 unk_11[0xb];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 unk_20[0x20];
    /* 0x40 */ s32 unk_40;
};

/* Used by sound_start. */
struct SoundStartRecord2 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 pitch_low;
    /* 0x14 */ s32 pitch_high;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19[1];
    /* 0x1A */ s16 unk_1A;
};

/* Used by sprite_widget_init. */
struct SpriteWidgetRecord3 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* Used by stream_voice_started_callback. */
struct StreamVoiceStartedChannel {
    /* 0x00 */ s32 handle;
    /* 0x04 */ u8 unk_04[6];
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ u8 unk_0C[0x14];
    /* 0x20 */ s32 slot;
};

/* Used by tween_play and weapon_panel_reset_wheel_front. */
struct WeaponPanelResetTween {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ s32 direction;
    /* 0x20 */ u8 unk_20[8];
    /* 0x28 */ u8 unk_28;
};

/* Used by update_letterbox. */
struct UpdateLetterboxVertices {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ long unk_08;
    /* 0x10 */ long unk_10;
    /* 0x18 */ long unk_18;
    /* 0x20 */ long unk_20;
    /* 0x28 */ long unk_28;
    /* 0x30 */ long unk_30;
    /* 0x38 */ long unk_38;
};

/* Used by vi_buf_count. */
struct ViBufCountRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18[0x28];
    /* 0x40 */ s32 unk_40;
};

/* Used by vi_buf_stop_dma. */
struct ViBufStopRecord {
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

/* In view_matrices. Used by view_matrices_update. */
struct ViewMatrice {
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

/* Used by vo_buf_get_data and vo_buf_is_full. */
struct VoBufQueue {
    /* 0x00 */ s32 queue;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
};

/* Used by voice_update_callback. */
struct VoiceUpdateCallbackRecord {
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
struct Widget3dDestroyWidget {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s32 pool;
    /* 0x24 */ void *unk_24;
    /* 0x28 */ s32 block_28;
    /* 0x2C */ s32 block_2C;
    /* 0x30 */ u8 unk_30[8];
    /* 0x38 */ u8 unk_38;
    /* 0x39 */ u8 unk_39;
};

/* Used by widget3d_draw. */
struct Widget3dTransform {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u8 unk_04[0x24];
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ u8 unk_2C[4];
    /* 0x30 */ vu0_v4 unk_30;
};

/* Used by widget3d_init. */
struct Widget3dRecord {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* Used by widget_init. */
struct WidgetRecord {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* Used by add_pool_particle. */
struct AddPoolParticle {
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

/* Used by armor_load. */
struct ArmorLoadImage {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ s32 width;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ u8 unk_20[0x400];
    /* 0x420 */ u8 unk_420[0x10];
};

/* Used by draw_gradient_quad. */
struct DrawGradientQuadDmaTag {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ vu0_v4 unk_10;
};

/* Used by fx_strip_vu1_setup. */
struct FxStripVu1SetupPacketWritePtr {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 unk_20[0x40];
    /* 0x60 */ u8 unk_60[0x40];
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
    /* 0xF0 */ vu0_v4 unk_F0;
};

/* Used by gui_memory_map_construct. */
struct GuiMemoryMapConstructGui {
    /* 0x0000 */ u8 unk_00[0x4];
    /* 0x0004 */ u8 unk_04[0x24DC4];
    /* 0x24DC8 */ s32 unk_24DC8;
    /* 0x24DCC */ s32 unk_24DCC;
    /* 0x24DD0 */ s32 unk_24DD0;
    /* 0x24DD4 */ s32 unk_24DD4;
    /* 0x24DD8 */ s32 unk_24DD8;
    /* 0x24DDC */ u8 unk_24DDC[0x8];
    /* 0x24DE4 */ s32 unk_24DE4;
    /* 0x24DE8 */ s32 unk_24DE8;
    /* 0x24DEC */ s32 unk_24DEC;
    /* 0x24DF0 */ u8 tbl_a[0x20];
    /* 0x24E10 */ u8 tbl_b[0x10];
};

/* Used by hud_gui_movie_block_get. */
struct HudGuiMovieBlockGetQueue {
    /* 0x00 */ u8 unk_00[0x58];
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ u8 unk_64[0x4];
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ u8 unk_6C;
};

/* Used by level_sound_play. */
struct LevelSoundPlaySlotData {
    /* 0x00 */ u8 unk_00[0xca];
    /* 0xCA */ s16 sound_index;
    /* 0xCC */ u8 unk_CC[0x10];
    /* 0xDC */ s32 moby;
};

/* Used by matrix_from_angles_xyz. */
struct MatrixFromAnglesXyzAngles {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
};

/* Used by message_screen_scene_advance. */
struct MessageScreenSceneAdvanceScene {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ s32 frame;
    /* 0x38 */ u8 unk_38[0x8];
    /* 0x40 */ s16 length;
};

/* Used by moby_shadow_shapes_build_to. */
struct MobyShadowShapesBuildToOut {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
};

/* Used by moby_update_sound. */
struct MobyUpdateSoundSlot {
    /* 0x00 */ u8 unk_00[0xca];
    /* 0xCA */ s16 unk_CA;
    /* 0xCC */ u8 unk_CC[0x10];
    /* 0xDC */ void *unk_DC;
};

/* Used by mpeg_time_stamp_callback. */
struct MpegTimeStampCallbackCallbackData {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ unsigned long unk_08;
    /* 0x10 */ unsigned long unk_10;
};

/* Used by packet_buffers_reset. */
struct PacketBuffersResetBufferInfo {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
};

/* Used by patch_moby_gifs. */
struct PatchMobyGifsRecord {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ u32 unk_30;
    /* 0x34 */ u8 unk_34[0xc];
    /* 0x40 */ u32 unk_40;
};

/* Used by patch_tie_gifs. */
struct PatchTieGifsPacket2 {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ u32 unk_20;
    /* 0x24 */ u8 unk_24[0xf];
    /* 0x33 */ u8 tie_texture_vram_index;
    /* 0x34 */ u8 unk_34[0x1C];
    /* 0x50 */ u8 unk_50[0x10];
};

/* Used by screen_sound_banks_load. */
struct ScreenSoundBanksLoadEntry {
    /* 0x00 */ u8 unk_00[0x28];
    /* 0x28 */ s32 flag;
    /* 0x2C */ s32 flag2;
};

/* Used by shrub_patch_packet_textures. */
struct ShrubPatchPacketTexturesPacket {
    /* 0x00 */ u8 unk_00[0x13];
    /* 0x13 */ u8 unk_13;
    /* 0x14 */ u8 unk_14[0xc];
    /* 0x20 */ u32 unk_20;
    /* 0x24 */ u8 unk_24[0xc];
    /* 0x30 */ u32 unk_30;
    /* 0x34 */ u8 unk_34[0xC];
    /* 0x40 */ u8 unk_40[0x10];
};

/* Used by sound_init. */
struct Sound2 {
    /* 0x00 */ u8 unk_00[0x48];
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ u8 unk_50[0x30];
    /* 0x80 */ u8 unk_80[0x40];
    /* 0xC0 */ s32 unk_C0;
    /* 0xC4 */ u8 unk_C4[0xc];
    /* 0xD0 */ u8 unk_D0;
};

/* Used by sound_reset. */
struct SoundResetSound {
    /* 0x00 */ u8 unk_00[0x48];
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ u8 unk_4C[0x34];
    /* 0x80 */ u8 unk_80[0x40];
    /* 0xC0 */ s32 unk_C0;
    /* 0xC4 */ u8 unk_C4[0xc];
    /* 0xD0 */ u8 unk_D0;
};

/* Used by spawn_particle. */
struct SpawnParticle {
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

/* Used by text_widget_get_width. */
struct TextWidgetGetWidthWidget {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ f32 *unk_04;
    /* 0x08 */ u8 unk_08[0x20];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u8 unk_2C[0xc];
    /* 0x38 */ s32 unk_38;
};

/* Used by texture_queue_upload. */
struct TextureQueueUploadImage {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ u8 unk_20[0x400];
    /* 0x420 */ u8 unk_420[0x10];
};

/* Used by unload_cutscene. */
struct UnloadCutsceneRecord {
    /* 0x0000 */ u8 unk_00[0xb0];
    /* 0x00B0 */ f32 unk_B0;
    /* 0x00B4 */ u8 unk_B4[0x11ec];
    /* 0x12A0 */ s32 unk_12A0;
};

/* Used by camera_blend_orbit, camera_blend_to_hero_relative and 1 more. */
struct CameraBlendOrbitHeroInfo {
    /* 0x000 */ u8 unk_00[0x80];
    /* 0x080 */ u8 unk_80[0x70];
    /* 0x0F0 */ s32 unk_F0;
    /* 0x0F4 */ void *moby;
    /* 0x0F8 */ u8 unk_F8[0x8];
    /* 0x100 */ s32 unk_100;
};

/* Used by camera_switch and camera_view_handle_sync. */
struct CameraViewHandleSyncView {
    /* 0x000 */ u8 unk_00[0x50];
    /* 0x050 */ void *unk_50;
    /* 0x054 */ void *previous;
    /* 0x058 */ u8 unk_58[0x6c];
    /* 0x0C4 */ s32 unk_C4;
    /* 0x0C8 */ u8 unk_C8[0x1d8];
    /* 0x2A0 */ s16 unk_2A0;
    /* 0x2A2 */ u8 unk_2A2[0x1b2];
    /* 0x454 */ s32 unk_454;
    /* 0x458 */ s32 unk_458;
};

/* Used by container_widget_set_child_area. */
struct ContainerWidgetSetChildAreaRecord {
    /* 0x00 */ u8 unk_00[0x50];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 top;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 bottom;
};

/* Used by dir_from_angles. */
struct DirFromAnglesOut {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
};

/* Used by front_message_box_draw. */
struct FrontMessageBox {
    /* 0x000 */ u8 unk_00[0x4];
    /* 0x004 */ void *unk_04;
    /* 0x008 */ u8 unk_08[0x1a0];
    /* 0x1A8 */ s32 kind;
};

/* Used by fx_quad_setup. */
struct FxQuadSetupBlendEntry {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* Used by gui_manager_init. */
struct GuiManagerRecord {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18[0x48];
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ u8 unk_64[0x10];
    /* 0x74 */ s32 unk_74;
};

/* Used by gui_memory_map_construct. */
struct GuiMemoryMapConstructToc {
    /* 0x0000 */ u8 unk_00[0x4954 + DISC_TOC_SHIFT];
    /* 0x4954 */ s32 unk_4954;
    /* 0x4958 */ u8 unk_4958[0x1870];
    /* 0x61C8 */ s32 unk_61C8;
    /* 0x61CC */ s32 sectors;
};

/* Used by gui_page_clear_screens. */
struct GuiPageClearScreensOffset {
    /* 0x000 */ u8 unk_00[0xdc];
    /* 0x0DC */ s32 screen;
    /* 0x0E0 */ u8 unk_E0[0x3c];
    /* 0x11C */ s32 unk_11C;
    /* 0x120 */ u8 unk_120[0x3c];
    /* 0x15C */ s32 unk_15C;
};

/* Used by gui_page_current_place and gui_page_index. */
struct GuiPageCurrentPlaceContextRef {
    /* 0x000 */ u8 unk_00[0x1bc];
    /* 0x1BC */ s32 unk_1BC;
    /* 0x1C0 */ s32 unk_1C0;
};

/* Used by func_003B4258, func_003B4610 and 2 more. */
struct IconSourceSetObject {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ void *unk_04;
    /* 0x08 */ s32 texture;
};

/* Used by mpeg_peek_bits_boot and mpeg_skip_bits_boot. */
struct MpegPeekBitsBootBytes {
    /* 0x000 */ u8 unk_00[0x828];
    /* 0x828 */ s32 unk_828;
    /* 0x82C */ s32 unk_82C;
    /* 0x830 */ u8 unk_830[0x18];
    /* 0x848 */ s32 unk_848;
    /* 0x84C */ s32 unk_84C;
};

/* Used by sprite_widget_init. */
struct SpriteWidgetRecord5 {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
};

/* Used by sprite_widget_init. */
struct SpriteWidgetRecord6 {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
};

/* Used by tween_set_interpolator, tween_set_key_count and 3 more. */
struct TweenSetInterpolatorTween {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s32 mode;
    /* 0x24 */ f32 speed;
    /* 0x28 */ u8 unk_28[0x4];
    /* 0x2C */ s32 target;
    /* 0x30 */ u8 unk_30[0x50];
    /* 0x80 */ s32 interpolator;
    /* 0x84 */ s32 count;
};

/* Used by view_matrices_update. */
struct ViewMatricesSavedViewTransform {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ u8 unk_30[0xc];
    /* 0x3C */ f32 unk_3C;
};

/* Used by weapon_panel_reset_wheel_front. */
struct WeaponPanelResetWheelFrontPanel {
    /* 0x000 */ u8 unk_00[0x628];
    /* 0x628 */ u8 unk_628[0x1C0];
    /* 0x7E8 */ u8 unk_7E8[0x88];
    /* 0x870 */ u8 unk_870[0x88];
    /* 0x8F8 */ u8 unk_8F8[0x88];
    /* 0x980 */ u8 unk_980[0x88];
    /* 0xA08 */ u8 unk_A08[0x88];
    /* 0xA90 */ u8 unk_A90[0xA8];
    /* 0xB38 */ s32 unk_B38;
    /* 0xB3C */ s32 unk_B3C;
};

/* Used by widget_set_color_pair2. */
struct WidgetSetColorPair2Record {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ s32 color;
    /* 0x0C */ s32 color2;
};

/* Used by widget_set_color_pair. */
struct WidgetSetColorPairRecord {
    /* 0x00 */ s32 color;
    /* 0x04 */ s32 color2;
};

/* Used by widget_set_size. */
struct WidgetSetSizeRecord {
    /* 0x00 */ f32 width;
    /* 0x04 */ f32 height;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
};

/* Used by gui_text_set_font. */
struct GuiTextSetFontElement {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ struct GuiElementMethods *unk_08;
    /* 0x0C */ u8 unk_0C[0x4c];
    /* 0x58 */ s32 font;
};

#endif
