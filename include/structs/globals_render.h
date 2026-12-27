#ifndef STRUCTS_GLOBALS_RENDER_H
#define STRUCTS_GLOBALS_RENDER_H

/*
 * Globals of drawing. A struct has the fields that the code reads and writes; the rest is unknown.
 */

#include "common.h"
#include "vu0.h"

/* `banded_overlay_record`. */
struct BandedOverlayRecord {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ u32 base_color;
    /* 0x08 */ unsigned long base_blend;
    /* 0x10 */ s32 first_height;
    /* 0x14 */ u32 first_color;
    /* 0x18 */ unsigned long first_blend;
    /* 0x20 */ s32 second_height;
    /* 0x24 */ u32 second_color;
    /* 0x28 */ unsigned long second_blend;
};

/* `camera_blend_states`. */
struct CameraBlendStates {
    /* 0x000 */ u8 unk_00[0x2];
    /* 0x002 */ u8 unk_02;
    /* 0x003 */ u8 unk_03;
    /* 0x004 */ u8 unk_04[0x4C];
    /* 0x050 */ vu0_q unk_50;
    /* 0x060 */ vu0_q unk_60;
    /* 0x070 */ u8 unk_70[0x50];
    /* 0x0C0 */ vu0_q unk_C0;
    /* 0x0D0 */ vu0_q unk_D0;
    /* 0x0E0 */ u8 unk_E0[0x380];
};

/* `camera_type_table`. */
struct CameraTypeTable {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 type_check;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 handler;
    /* 0x10 */ s32 unk_10;
};

/* `camera_views`, the data at 0x150, the data at 0x40. */
struct CameraViewsUnk150X {
    /* 0x00 */ vu0_q x;
};

/* `camera_views`, the data at 0x150. */
struct CameraViewsUnk150 {
    /* 0x000 */ u8 unk_00[0x40];
    /* 0x040 */ struct CameraViewsUnk150X x;
    /* 0x050 */ u8 unk_50[0x8];
    /* 0x058 */ f32 unk_58;
    /* 0x05C */ u8 unk_5C[0x24];
    /* 0x080 */ vu0_v4 unk_80;
    /* 0x090 */ u8 unk_90[0x6C];
    /* 0x0FC */ s32 unk_FC;
    /* 0x100 */ s32 unk_100;
    /* 0x104 */ u8 unk_104[0xC];
};

/* `camera_views`, the data at 0x60, the data at 0x20. */
struct CameraViewsUnk60X {
    /* 0x00 */ vu0_q x;
};

/* `camera_views`, the data at 0x60, the data at 0x60. */
struct CameraViewsUnk60Unk60 {
    /* 0x00 */ vu0_q x;
};

/* `camera_views`, the data at 0x60. */
struct CameraViewsUnk60 {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ struct CameraViewsUnk60X x;
    /* 0x30 */ u8 unk_30[0x20];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 y;
    /* 0x58 */ f32 z;
    /* 0x5C */ u8 unk_5C[0x4];
    /* 0x60 */ struct CameraViewsUnk60Unk60 unk_60;
    /* 0x70 */ vu0_v4 unk_70;
    /* 0x80 */ vu0_v4 unk_80;
    /* 0x90 */ vu0_q unk_90;
    /* 0xA0 */ f32 unk_A0;
    /* 0xA4 */ f32 unk_A4;
    /* 0xA8 */ f32 unk_A8;
    /* 0xAC */ f32 unk_AC[5];
};

/* `camera_views`. */
struct CameraViews {
    /* 0x000 */ vu0_q unk_00;
    /* 0x010 */ vu0_q unk_10;
    /* 0x020 */ u8 unk_20[0x24];
    /* 0x044 */ u8 *unk_44;
    /* 0x048 */ u8 unk_48[0x8];
    /* 0x050 */ void *unk_50;
    /* 0x054 */ u8 unk_54[0xC];
    /* 0x060 */ struct CameraViewsUnk60 unk_60;
    /* 0x120 */ u8 unk_120[0x20];
    /* 0x140 */ f32 x;
    /* 0x144 */ f32 y;
    /* 0x148 */ u8 unk_148[0x8];
    /* 0x150 */ struct CameraViewsUnk150 unk_150;
    /* 0x260 */ u8 unk_260[0x58];
    /* 0x2B8 */ f32 unk_2B8;
    /* 0x2BC */ u8 unk_2BC[0xC];
    /* 0x2C8 */ f32 unk_2C8;
    /* 0x2CC */ u8 unk_2CC[0x58];
    /* 0x324 */ s32 unk_324;
    /* 0x328 */ u8 unk_328[0x58];
    /* 0x380 */ f32 unk_380;
    /* 0x384 */ f32 unk_384;
    /* 0x388 */ f32 unk_388;
    /* 0x38C */ u8 unk_38C[0x4];
    /* 0x390 */ f32 unk_390;
    /* 0x394 */ f32 unk_394;
    /* 0x398 */ f32 unk_398;
    /* 0x39C */ u8 unk_39C[0x4];
    /* 0x3A0 */ f32 unk_3A0;
    /* 0x3A4 */ f32 unk_3A4;
    /* 0x3A8 */ f32 unk_3A8;
    /* 0x3AC */ u8 unk_3AC[0x4];
    /* 0x3B0 */ f32 unk_3B0;
    /* 0x3B4 */ f32 unk_3B4;
    /* 0x3B8 */ f32 unk_3B8;
    /* 0x3BC */ u8 unk_3BC[0x4];
    /* 0x3C0 */ f32 unk_3C0;
    /* 0x3C4 */ f32 unk_3C4;
    /* 0x3C8 */ f32 unk_3C8;
    /* 0x3CC */ u8 unk_3CC[0x4];
    /* 0x3D0 */ f32 unk_3D0;
    /* 0x3D4 */ f32 unk_3D4;
    /* 0x3D8 */ f32 unk_3D8;
    /* 0x3DC */ u8 unk_3DC[0x4];
    /* 0x3E0 */ vu0_q unk_3E0;
    /* 0x3F0 */ u8 unk_3F0[0x34];
    /* 0x424 */ f32 unk_424;
    /* 0x428 */ f32 unk_428;
    /* 0x42C */ f32 unk_42C;
    /* 0x430 */ f32 unk_430;
    /* 0x434 */ f32 unk_434;
    /* 0x438 */ u8 unk_438;
    /* 0x439 */ u8 unk_439;
    /* 0x43A */ s16 timer;
    /* 0x43C */ f32 unk_43C;
    /* 0x440 */ f32 unk_440;
    /* 0x444 */ u8 unk_444[0xC];
    /* 0x450 */ s32 unk_450;
    /* 0x454 */ u8 unk_454[0xC];
};

/* `env_fog_volumes`. */
struct EnvFogVolumes {
    /* 0x00 */ u8 unk_00[0x50];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ u8 unk_7C[0x4];
};

/* `gs_buffer_addresses`. */
struct GsBufferAddresses {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 gs_address;
    /* 0x08 */ s32 buffer;
};

/* `hud_archive`, the data at 0x18. */
struct HudArchiveUnk18 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0x4];
};

/* `hud_archive`. */
struct HudArchive {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 size;
    /* 0x28 */ u8 unk_28[0x8];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 size_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 size_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 size_44;
};

/* `iop_upload_records`. */
struct IopUploadRecords {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 reserve_qwords;
    /* 0x08 */ s32 tag;
    /* 0x0C */ u8 unk_0C[0x4];
};

/* `light_piece_lists`. */
struct LightPieceLists {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ void *unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[0x1C];
};

/* `occlusion_direction_table_alt`. */
struct OcclusionDirectionTableAlt {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
};

/* `point_light_piece_lists_mp`. */
struct PointLightPieceListsMp {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ void *unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[0xC];
    /* 0x20 */ vu0_q unk_20;
};

/* `point_lights`. */
struct PointLights {
    /* 0x00 */ f32 red;
    /* 0x04 */ f32 green;
    /* 0x08 */ f32 blue;
    /* 0x0C */ f32 zero;
    /* 0x10 */ f32 pos[3];
    /* 0x1C */ f32 w;
};

/* `render_view_state`. */
struct RenderViewState {
    /* 0x0000 */ s32 fog_color;
    /* 0x0004 */ s32 unk_04;
    /* 0x0008 */ s32 unk_08;
    /* 0x000C */ s32 unk_0C;
    /* 0x0010 */ vu0_q unk_10;
    /* 0x0020 */ vu0_q unk_20;
    /* 0x0030 */ vu0_q unk_30;
    /* 0x0040 */ vu0_q unk_40;
    /* 0x0050 */ vu0_q unk_50;
    /* 0x0060 */ vu0_q unk_60;
    /* 0x0070 */ s32 unk_70;
    /* 0x0074 */ s32 unk_74;
    /* 0x0078 */ s32 unk_78;
    /* 0x007C */ s32 unk_7C;
    /* 0x0080 */ s32 unk_80;
    /* 0x0084 */ s32 unk_84;
    /* 0x0088 */ s32 unk_88;
    /* 0x008C */ s32 unk_8C;
    /* 0x0090 */ s32 unk_90;
    /* 0x0094 */ s32 unk_94;
    /* 0x0098 */ s32 unk_98;
    /* 0x009C */ s32 unk_9C;
    /* 0x00A0 */ f32 near_clip;
    /* 0x00A4 */ f32 far_clip;
    /* 0x00A8 */ f32 aspect_x;
    /* 0x00AC */ f32 aspect_y;
    /* 0x00B0 */ f32 fov;
    /* 0x00B4 */ f32 unk_B4;
    /* 0x00B8 */ f32 unk_B8;
    /* 0x00BC */ f32 unk_BC;
    /* 0x00C0 */ f32 proj;
    /* 0x00C4 */ f32 unk_C4;
    /* 0x00C8 */ f32 unk_C8;
    /* 0x00CC */ f32 unk_CC;
    /* 0x00D0 */ f32 unk_D0;
    /* 0x00D4 */ f32 unk_D4;
    /* 0x00D8 */ f32 unk_D8;
    /* 0x00DC */ f32 unk_DC;
    /* 0x00E0 */ f32 unk_E0;
    /* 0x00E4 */ f32 unk_E4;
    /* 0x00E8 */ f32 unk_E8;
    /* 0x00EC */ f32 unk_EC;
    /* 0x00F0 */ f32 unk_F0;
    /* 0x00F4 */ f32 unk_F4;
    /* 0x00F8 */ f32 unk_F8;
    /* 0x00FC */ f32 unk_FC;
    /* 0x0100 */ f32 proj2[16];
    /* 0x0140 */ f32 proj3;
    /* 0x0144 */ u8 unk_144[0x10];
    /* 0x0154 */ f32 unk_154;
    /* 0x0158 */ u8 unk_158[0x10];
    /* 0x0168 */ f32 unk_168;
    /* 0x016C */ u8 unk_16C[0xC];
    /* 0x0178 */ f32 unk_178;
    /* 0x017C */ u8 unk_17C[0x4];
    /* 0x0180 */ f32 unk_180;
    /* 0x0184 */ f32 unk_184;
    /* 0x0188 */ f32 unk_188;
    /* 0x018C */ f32 unk_18C;
    /* 0x0190 */ vu0_q unk_190;
    /* 0x01A0 */ vu0_q unk_1A0;
    /* 0x01B0 */ f32 unk_1B0;
    /* 0x01B4 */ f32 unk_1B4;
    /* 0x01B8 */ f32 unk_1B8;
    /* 0x01BC */ f32 unk_1BC;
    /* 0x01C0 */ s32 unk_1C0;
    /* 0x01C4 */ f32 unk_1C4;
    /* 0x01C8 */ f32 unk_1C8;
    /* 0x01CC */ f32 unk_1CC;
    /* 0x01D0 */ f32 unk_1D0;
    /* 0x01D4 */ f32 unk_1D4;
    /* 0x01D8 */ f32 unk_1D8;
    /* 0x01DC */ f32 unk_1DC;
    /* 0x01E0 */ f32 unk_1E0;
    /* 0x01E4 */ f32 unk_1E4;
    /* 0x01E8 */ f32 unk_1E8;
    /* 0x01EC */ f32 unk_1EC;
    /* 0x01F0 */ vu0_q unk_1F0;
    /* 0x0200 */ vu0_q unk_200;
    /* 0x0210 */ f32 half_width;
    /* 0x0214 */ f32 half_height;
    /* 0x0218 */ f32 scr_x;
    /* 0x021C */ f32 scr_y;
    /* 0x0220 */ f32 fog_mul;
    /* 0x0224 */ f32 fog_add;
    /* 0x0228 */ f32 fog_near_dist;
    /* 0x022C */ f32 fog_far_dist;
    /* 0x0230 */ f32 fog_slope;
    /* 0x0234 */ f32 fog_base;
    /* 0x0238 */ f32 fog_near_int;
    /* 0x023C */ f32 fog_far_int;
    /* 0x0240 */ s32 unk_240;
    /* 0x0244 */ s32 unk_244;
    /* 0x0248 */ s32 unk_248;
    /* 0x024C */ s32 unk_24C;
    /* 0x0250 */ s32 unk_250;
    /* 0x0254 */ s32 unk_254;
    /* 0x0258 */ s32 unk_258;
    /* 0x025C */ s32 unk_25C;
    /* 0x0260 */ s32 unk_260;
    /* 0x0264 */ s32 unk_264;
    /* 0x0268 */ s32 unk_268;
};

/* `reticle_marker_queue`, the data at 0x0. */
struct ReticleMarkerQueueItems {
    /* 0x00 */ vu0_q point;
    /* 0x10 */ f32 size;
    /* 0x14 */ u32 unk_14;
    /* 0x18 */ s32 texture;
    /* 0x1C */ f32 angle;
    /* 0x20 */ void *owner;
    /* 0x24 */ u8 has_point;
    /* 0x25 */ u8 view;
    /* 0x26 */ s16 shrink;
    /* 0x28 */ f32 step;
    /* 0x2C */ s32 kind;
    /* 0x30 */ f32 screen_x;
    /* 0x34 */ f32 screen_y;
    /* 0x38 */ f32 w;
    /* 0x3C */ f32 unk_3C;
};

/* `reticle_marker_queue`. */
struct ReticleMarkerQueue {
    /* 0x000 */ struct ReticleMarkerQueueItems items[14];
    /* 0x380 */ s32 count;
};

/* `screen_state`. */
struct ScreenState {
    /* 0x000 */ u8 unk_00[0x10];
    /* 0x010 */ unsigned long page;
    /* 0x018 */ u8 unk_18[0x58];
    /* 0x070 */ unsigned long nloop;
    /* 0x078 */ unsigned long eop;
    /* 0x080 */ u8 unk_80[0x28];
    /* 0x0A8 */ unsigned long nreg;
    /* 0x0B0 */ unsigned long regs0;
    /* 0x0B8 */ u8 unk_B8[0x8];
    /* 0x0C0 */ unsigned long unk_C0;
    /* 0x0C8 */ u8 unk_C8[0x80];
    /* 0x148 */ unsigned long nloop_148;
    /* 0x150 */ s16 width;
    /* 0x152 */ s16 height;
    /* 0x154 */ u8 unk_154[0x2C];
    /* 0x180 */ unsigned long nreg_180;
    /* 0x188 */ unsigned long regs0_188;
    /* 0x190 */ u8 unk_190[0x8];
    /* 0x198 */ unsigned long unk_198;
    /* 0x1A0 */ u8 unk_1A0[0x80];
    /* 0x220 */ s16 unk_220;
    /* 0x222 */ s16 unk_222;
    /* 0x224 */ s16 pixel_format;
    /* 0x226 */ s16 frame_page;
    /* 0x228 */ s16 unk_228;
    /* 0x22A */ s16 unk_22A;
    /* 0x22C */ s16 display_format;
    /* 0x22E */ s16 display_page;
    /* 0x230 */ u8 unk_230[0x4];
    /* 0x234 */ s16 unk_234;
    /* 0x236 */ u8 unk_236[0x2];
    /* 0x238 */ s16 offset_x;
    /* 0x23A */ s16 offset_y;
    /* 0x23C */ s16 depth_format;
    /* 0x23E */ s16 depth_page;
    /* 0x240 */ s32 status;
    /* 0x244 */ u8 unk_244[0x4];
};

/* `shrub_texture_addresses`. */
struct ShrubTextureAddresses {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
};

/* `sky_data`. */
struct SkyData {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ u8 unk_08[0x4];
    /* 0x0C */ s16 count;
    /* 0x0E */ u8 unk_0E[0x2];
    /* 0x10 */ u8 *buffer;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ void *arr[1];
};

/* `suck_vortex_bolts`. */
struct SuckVortexBolts {
    /* 0x00 */ s16 ring;
    /* 0x02 */ s16 seg;
    /* 0x04 */ f32 dist;
    /* 0x08 */ u8 unk_08[0x4];
    /* 0x0C */ s32 fast;
    /* 0x10 */ f32 fraction;
    /* 0x14 */ f32 rate;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 *part;
};

/* `texture_cache_entries`. */
struct TextureCacheEntries {
    /* 0x00 */ unsigned long tex0;
    /* 0x08 */ u16 pixel_offset;
    /* 0x0A */ u16 palette_offset;
    /* 0x0C */ u8 width_log2;
    /* 0x0D */ u8 height_log2;
    /* 0x0E */ s16 psm;
};

/* `texture_table_mp`. */
struct TextureTableMp {
    /* 0x00 */ unsigned long tex0;
    /* 0x08 */ u16 image;
    /* 0x0A */ u16 palette;
    /* 0x0C */ u8 width;
    /* 0x0D */ u8 height;
    /* 0x0E */ s16 format;
};

/* `video_pal_flag_mp`. */
struct VideoPalFlagMp {
    /* 0x00 */ s32 pal;
    /* 0x04 */ u8 unk_04[0xA9];
    /* 0xAD */ u8 unk_AD;
    /* 0xAE */ u8 unk_AE[0x9];
    /* 0xB7 */ u8 language;
};

/* `view_matrices`. */
struct ViewMatrices {
    /* 0x000 */ u8 unk_00[0x4];
    /* 0x004 */ f32 unk_04;
    /* 0x008 */ u8 unk_08[0x8];
    /* 0x010 */ f32 unk_10;
    /* 0x014 */ u8 unk_14[0x4];
    /* 0x018 */ f32 unk_18;
    /* 0x01C */ u8 unk_1C[0x4];
    /* 0x020 */ f32 unk_20;
    /* 0x024 */ u8 unk_24[0x4];
    /* 0x028 */ f32 unk_28;
    /* 0x02C */ u8 unk_2C[0x10];
    /* 0x03C */ f32 unk_3C;
    /* 0x040 */ u8 unk_40[0x100];
    /* 0x140 */ f32 x;
    /* 0x144 */ f32 y;
    /* 0x148 */ f32 z;
    /* 0x14C */ u8 unk_14C[0x14];
    /* 0x160 */ f32 unk_160;
    /* 0x164 */ f32 unk_164;
    /* 0x168 */ f32 unk_168;
};

/* `weapon_arcs`. */
struct WeaponArcs {
    /* 0x00 */ f32 start_offset;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 unk_0C[0x4];
    /* 0x10 */ f32 end_offset;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 unk_1C[0x4];
    /* 0x20 */ vu0_v4 start;
    /* 0x30 */ vu0_v4 pos;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ s32 linger_frames;
    /* 0x8C */ void *weapon;
    /* 0x90 */ void *target;
    /* 0x94 */ s32 timer;
    /* 0x98 */ s32 duration;
    /* 0x9C */ s32 arrived;
};

#endif
