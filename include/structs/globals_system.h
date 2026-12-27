#ifndef STRUCTS_GLOBALS_SYSTEM_H
#define STRUCTS_GLOBALS_SYSTEM_H

/*
 * Globals of the system. A struct has the fields that the code reads and writes; the rest is unknown.
 */

#include "common.h"
#include "vu0.h"

/* `D_00143950_b`. */
struct D00143950B {
    /* 0x00 */ u8 unk_00[0xA4];
    /* 0xA4 */ u8 unk_A4;
    /* 0xA5 */ u8 unk_A5[0x8];
    /* 0xAD */ u8 unk_AD;
    /* 0xAE */ u8 unk_AE[0x8];
    /* 0xB6 */ u8 unk_B6;
};

/* `alarm_syscall_patches`. */
struct AlarmSyscallPatches {
    /* 0x00 */ u32 number;
    /* 0x04 */ u32 handler;
};

/* `arc_prop_arc_curve`. */
struct ArcPropArcCurve {
    /* 0x00 */ vu0_v4 pos;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ s32 color0;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 color1;
    /* 0x2C */ s32 unk_2C;
};

/* `armor_patch_blocks`. */
struct ArmorPatchBlocks {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
};

/* `buffer_pool_slots`. */
struct BufferPoolSlots {
    /* 0x00 */ s32 id;
    /* 0x04 */ u32 unk_04;
};

/* `camera_state`. */
struct CameraState {
    /* 0x000 */ u8 unk_00[0x140];
    /* 0x140 */ f32 unk_140;
    /* 0x144 */ f32 unk_144;
};

/* `cd_ncmd_client`. */
struct CdNcmdClient {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ s32 serve;
};

/* `cd_scmd_client`. */
struct CdScmdClient {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ s32 serve;
};

/* `coll_resolved_position`. */
struct CollResolvedPosition {
    /* 0x00 */ vu0_q position;
    /* 0x10 */ vu0_q normal;
};

/* `disc_read_default_mode`. */
struct DiscReadDefaultMode {
    /* 0x00 */ u8 unk_00[0x1];
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02[0x2];
};

/* `falling_scenery_kinds`. */
struct FallingSceneryKinds {
    /* 0x00 */ s32 oclass;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 unk_11[0x3];
};

/* `front_camera_views`, the data at 0x150, the data at 0x40. */
struct FrontCameraViewsUnk150X {
    /* 0x00 */ vu0_q x;
};

/* `front_camera_views`, the data at 0x150. */
struct FrontCameraViewsUnk150 {
    /* 0x000 */ u8 unk_00[0x40];
    /* 0x040 */ struct FrontCameraViewsUnk150X x;
    /* 0x050 */ u8 unk_50[0x8];
    /* 0x058 */ f32 unk_58;
    /* 0x05C */ u8 unk_5C[0x24];
    /* 0x080 */ vu0_v4 unk_80;
    /* 0x090 */ u8 unk_90[0x6C];
    /* 0x0FC */ s32 unk_FC;
    /* 0x100 */ s32 unk_100;
    /* 0x104 */ u8 unk_104[0xC];
};

/* `front_camera_views`, the data at 0x60, the data at 0x20. */
struct FrontCameraViewsUnk60X {
    /* 0x00 */ vu0_q x;
};

/* `front_camera_views`, the data at 0x60, the data at 0x60. */
struct FrontCameraViewsUnk60Unk60 {
    /* 0x00 */ vu0_q x;
};

/* `front_camera_views`, the data at 0x60. */
struct FrontCameraViewsUnk60 {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ struct FrontCameraViewsUnk60X x;
    /* 0x30 */ u8 unk_30[0x20];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 y;
    /* 0x58 */ f32 z;
    /* 0x5C */ u8 unk_5C[0x4];
    /* 0x60 */ struct FrontCameraViewsUnk60Unk60 unk_60;
    /* 0x70 */ vu0_v4 unk_70;
    /* 0x80 */ vu0_v4 unk_80;
    /* 0x90 */ vu0_q unk_90;
    /* 0xA0 */ f32 unk_A0;
    /* 0xA4 */ f32 unk_A4;
    /* 0xA8 */ f32 unk_A8;
    /* 0xAC */ f32 unk_AC[5];
};

/* `front_camera_views`. */
struct FrontCameraViews {
    /* 0x000 */ vu0_v4 unk_00;
    /* 0x010 */ vu0_q unk_10;
    /* 0x020 */ u8 unk_20[0x30];
    /* 0x050 */ void *unk_50;
    /* 0x054 */ u8 unk_54[0xC];
    /* 0x060 */ struct FrontCameraViewsUnk60 unk_60;
    /* 0x120 */ u8 unk_120[0x30];
    /* 0x150 */ struct FrontCameraViewsUnk150 unk_150;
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

/* `front_display_settings`. */
struct FrontDisplaySettings {
    /* 0x000 */ u8 unk_00[0x10];
    /* 0x010 */ unsigned long unk_10;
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
    /* 0x150 */ s16 x;
    /* 0x152 */ s16 y;
    /* 0x154 */ u8 unk_154[0x2C];
    /* 0x180 */ unsigned long nreg_180;
    /* 0x188 */ unsigned long regs0_188;
    /* 0x190 */ u8 unk_190[0x8];
    /* 0x198 */ unsigned long unk_198;
    /* 0x1A0 */ u8 unk_1A0[0x80];
    /* 0x220 */ s16 unk_220;
    /* 0x222 */ s16 unk_222;
    /* 0x224 */ s16 unk_224;
    /* 0x226 */ s16 unk_226;
    /* 0x228 */ s16 unk_228;
    /* 0x22A */ s16 unk_22A;
    /* 0x22C */ s16 unk_22C;
    /* 0x22E */ s16 unk_22E;
    /* 0x230 */ u8 unk_230[0x4];
    /* 0x234 */ s16 unk_234;
    /* 0x236 */ u8 unk_236[0x2];
    /* 0x238 */ s16 unk_238;
    /* 0x23A */ s16 unk_23A;
    /* 0x23C */ s16 unk_23C;
    /* 0x23E */ s16 unk_23E;
    /* 0x240 */ s32 unk_240;
    /* 0x244 */ u8 unk_244[0x4];
};

/* `front_render_camera`. */
struct FrontRenderCamera {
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
    /* 0x02C */ u8 unk_2C[0x14];
    /* 0x040 */ u8 unk_40[0x100];
    /* 0x140 */ f32 x;
    /* 0x144 */ f32 y;
    /* 0x148 */ f32 z;
    /* 0x14C */ u8 unk_14C[0x14];
    /* 0x160 */ f32 unk_160;
    /* 0x164 */ f32 unk_164;
    /* 0x168 */ f32 unk_168;
};

/* `front_vram_layout`. */
struct FrontVramLayout {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[0x4];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 tex;
    /* 0x14 */ u8 unk_14[0x4];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[0x4];
    /* 0x20 */ s32 vram_start;
    /* 0x24 */ s32 clut;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 high_vram;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
};

/* `fs_file_table`. */
struct FsFileTable {
    /* 0x00 */ s32 flags2;
    /* 0x04 */ s32 flags;
    /* 0x08 */ u8 unk_08[0x8];
};

/* `fs_request_buffer`. */
struct FsRequestBuffer {
    /* 0x000 */ s32 sema;
    /* 0x004 */ void *res;
    /* 0x008 */ s32 unk_08;
    /* 0x00C */ s32 flags;
    /* 0x010 */ void *unk_10;
    /* 0x014 */ s32 name;
    /* 0x018 */ u8 unk_18[0x4];
    /* 0x01C */ s32 unk_1C;
    /* 0x020 */ u8 unk_20[0x3F3];
    /* 0x413 */ s8 unk_413;
    /* 0x414 */ s32 unk_414;
};

/* `game_settings`. */
struct GameSettings {
    /* 0x00 */ s32 pal;
    /* 0x04 */ u8 unk_04[0x2];
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ u8 unk_07[0x9D];
    /* 0xA4 */ u8 arr;
    /* 0xA5 */ u8 unk_A5[0x8];
    /* 0xAD */ u8 unk_AD;
    /* 0xAE */ u8 unk_AE[0x8];
    /* 0xB6 */ u8 unk_B6;
    /* 0xB7 */ u8 language;
};

/* `game_settings_b`. */
struct GameSettingsB {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 level;
    /* 0x14 */ u8 unk_14[0x99];
    /* 0xAD */ u8 unk_AD;
};

/* `lens_flare`. */
struct LensFlare {
    /* 0x000 */ void *obj;
    /* 0x004 */ s32 state;
    /* 0x008 */ f32 unk_08;
    /* 0x00C */ u8 unk_0C[0x4];
    /* 0x010 */ s16 unk_10[16];
    /* 0x030 */ s16 unk_30[16];
    /* 0x050 */ s32 unk_50[16];
    /* 0x090 */ f32 unk_90[16];
    /* 0x0D0 */ f32 unk_D0[16];
};

/* `line_sounds`. */
struct LineSounds {
    /* 0x00 */ u8 active;
    /* 0x01 */ s8 unk_01;
    /* 0x02 */ s8 unk_02;
    /* 0x03 */ s8 unk_03;
    /* 0x04 */ u16 id;
    /* 0x06 */ u8 unk_06[0x2];
    /* 0x08 */ f32 radius;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[0x24];
    /* 0x40 */ vu0_q unk_40;
    /* 0x50 */ vu0_q unk_50;
};

/* `loadfile_buffer`. */
struct LoadfileBuffer {
    /* 0x000 */ s32 unk_00;
    /* 0x004 */ s32 args_size;
    /* 0x008 */ u8 unk_08[0xFC];
    /* 0x104 */ s8 args[252];
};

/* `mc_client`. */
struct McClient {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ s32 serve;
};

/* `mc_name_request`. */
struct McNameRequest {
    /* 0x000 */ s32 port;
    /* 0x004 */ s32 slot;
    /* 0x008 */ s32 mode;
    /* 0x00C */ s32 maxent;
    /* 0x010 */ void *table;
    /* 0x014 */ s8 name[1023];
    /* 0x413 */ s8 unk_413;
};

/* `mc_request`. */
struct McRequest {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 port;
    /* 0x08 */ s32 slot;
    /* 0x0C */ s32 tail_size;
    /* 0x10 */ s32 want_free;
    /* 0x14 */ s32 head_size;
    /* 0x18 */ u8 *tail_addr;
    /* 0x1C */ void *reply;
    /* 0x20 */ u8 head_bytes[16];
};

/* `memory_regions`. */
struct MemoryRegions {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
};

/* `movie_vo_buf`. */
struct MovieVoBuf {
    /* 0x00 */ s32 frames;
    /* 0x04 */ s32 tags;
    /* 0x08 */ u8 unk_08[0x8];
    /* 0x10 */ s32 capacity;
};

/* `mtap_client`. */
struct MtapClient {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ s32 serve;
};

/* `objective_tables`. */
struct ObjectiveTables {
    /* 0x00 */ s16 order_and_category;
    /* 0x02 */ u8 unk_02[0x6];
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 show_kind;
    /* 0x0C */ s32 show_arg;
    /* 0x10 */ s16 done_kind;
    /* 0x12 */ u8 unk_12[0x2];
    /* 0x14 */ s32 done_arg;
    /* 0x18 */ u16 flags;
    /* 0x1A */ u8 unk_1A[0xE];
    /* 0x28 */ s32 callback_arg;
    /* 0x2C */ s16 state;
    /* 0x2E */ s16 callback_value;
};

/* `packet_buffer_info`. */
struct PacketBufferInfo {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
};

/* `pad_port_slots`, the data at 0x0. */
struct PadPortSlotsUnk00 {
    /* 0x00 */ void *pad_area;
    /* 0x04 */ void *request;
    /* 0x08 */ u8 *iop_buffer;
    /* 0x0C */ s32 dma_id;
    /* 0x10 */ s32 is_open;
    /* 0x14 */ u8 unk_14[0x8];
};

/* `pad_port_slots`. */
struct PadPortSlots {
    /* 0x00 */ struct PadPortSlotsUnk00 *area;
    /* 0x04 */ void *send_buffer;
    /* 0x08 */ u8 unk_08[0x8];
    /* 0x10 */ s32 open;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
};

/* `pad_rpc_buffer`. */
struct PadRpcBuffer {
    /* 0x00 */ s32 command;
    /* 0x04 */ s32 port;
    /* 0x08 */ s32 slot;
    /* 0x0C */ s32 data;
    /* 0x10 */ s32 result;
    /* 0x14 */ s32 result_14;
};

/* `path_table`. */
struct PathTable {
    /* 0x00 */ s32 count;
    /* 0x04 */ u8 unk_04[0xC];
    /* 0x10 */ vu0_v4 pts[1];
};

/* `save_screen_block`. */
struct SaveScreenBlock {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ u8 *unk_0C[4];
    /* 0x1C */ u8 unk_1C[0x58];
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 level;
};

/* `save_screen_request_block`. */
struct SaveScreenRequestBlock {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ u8 *unk_0C[4];
    /* 0x1C */ u8 unk_1C[0x58];
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 level;
};

/* `snd_command_callbacks`. */
struct SndCommandCallbacks {
    /* 0x00 */ s32 done_callback;
    /* 0x04 */ u8 unk_04[0x4];
    /* 0x08 */ long arg;
};

/* `snd_load_callback`. */
struct SndLoadCallback {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ long arg;
};

/* `stream_state`. */
struct StreamState {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s16 read_status;
    /* 0x06 */ u8 read_break;
    /* 0x07 */ u8 suspended;
    /* 0x08 */ s32 read_sector;
    /* 0x0C */ u8 unk_0C[0x4];
    /* 0x10 */ s32 read_count;
    /* 0x14 */ s32 read_dest;
    /* 0x18 */ u8 unk_18[0x4];
    /* 0x1C */ s32 read_callback_arg;
    /* 0x20 */ u8 unk_20[0x4];
    /* 0x24 */ s32 voice_request;
    /* 0x28 */ s32 voice_request_moby;
    /* 0x2C */ s16 track_change_step;
    /* 0x2E */ u8 unk_2E[0x2];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 fade_length;
    /* 0x38 */ s32 change_delay;
    /* 0x3C */ s16 queued_track;
    /* 0x3E */ s16 queued_transition;
    /* 0x40 */ u8 unk_40;
    /* 0x41 */ u8 unk_41;
    /* 0x42 */ u8 unk_42;
    /* 0x43 */ u8 unk_43;
    /* 0x44 */ u32 unk_44;
    /* 0x48 */ s16 track;
    /* 0x4A */ s16 volume;
    /* 0x4C */ s16 flags;
    /* 0x4E */ s16 state;
    /* 0x50 */ u16 control;
    /* 0x52 */ u8 unk_52[0x2];
    /* 0x54 */ s16 unk_54;
    /* 0x56 */ u8 unk_56[0x2];
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ u8 unk_60[0xC];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ u8 unk_70[0x4];
    /* 0x74 */ s16 unk_74;
    /* 0x76 */ s16 unk_76;
    /* 0x78 */ u16 unk_78;
    /* 0x7A */ u8 unk_7A[0x1A];
    /* 0x94 */ s32 channel_words;
    /* 0x98 */ s16 sound_id;
    /* 0x9A */ s16 volume2;
    /* 0x9C */ s16 flags2;
    /* 0x9E */ s16 unk_9E;
    /* 0xA0 */ u8 unk_A0[0x10];
    /* 0xB0 */ s32 moby;
    /* 0xB4 */ u8 unk_B4[0x4];
    /* 0xB8 */ s32 timeout;
    /* 0xBC */ s32 unk_BC;
    /* 0xC0 */ u8 unk_C0[0x4];
    /* 0xC4 */ s16 unk_C4;
    /* 0xC6 */ s16 unk_C6;
    /* 0xC8 */ s16 unk_C8;
    /* 0xCA */ u8 unk_CA[0x2];
    /* 0xCC */ s16 unk_CC;
    /* 0xCE */ u8 unk_CE[0x6];
    /* 0xD4 */ s32 time_left;
};

/* `tie_instance_matrices_mp`. */
struct TieInstanceMatricesMp {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30[3];
    /* 0x3C */ f32 scale;
};

/* `timer_active_list`. */
struct TimerActiveList {
    /* 0x00 */ void *next;
    /* 0x04 */ void *prev;
};

/* `timer_counter_pool`. */
struct TimerCounterPool {
    /* 0x00 */ void *next;
    /* 0x04 */ u8 unk_04[0x3C];
};

/* `timer_system_state`. */
struct TimerSystemState {
    /* 0x00 */ unsigned long unk_00;
    /* 0x08 */ s32 id;
    /* 0x0C */ s32 serial;
    /* 0x10 */ s32 used_count;
    /* 0x14 */ void *unk_14;
    /* 0x18 */ void *alarm;
    /* 0x1C */ s32 unk_1C;
};

/* `tlb_syscall_table`. */
struct TlbSyscallTable {
    /* 0x00 */ s32 number;
    /* 0x04 */ s32 handler;
};

/* `transition_data_header`. */
struct TransitionDataHeader {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ u8 unk_10[0x8C];
    /* 0x9C */ s32 tbl[1];
};

/* `tty_input_ring`. */
struct TtyInputRing {
    /* 0x00 */ s32 size;
    /* 0x04 */ s32 count;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 write;
    /* 0x10 */ u8 data[16];
};

/* `tty_state`. */
struct TtyState {
    /* 0x00 */ s32 sock;
    /* 0x04 */ s32 len;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 busy;
    /* 0x10 */ void *pkt;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ void *ring;
};

/* `view_fog_settings`. */
struct ViewFogSettings {
    /* 0x000 */ u8 unk_00[0x228];
    /* 0x228 */ f32 fog_near_dist;
    /* 0x22C */ f32 fog_far_dist;
    /* 0x230 */ u8 unk_230[0x8];
    /* 0x238 */ f32 fog_near_int;
    /* 0x23C */ f32 fog_far_int;
    /* 0x240 */ u8 unk_240[0x10];
    /* 0x250 */ s32 unk_250;
    /* 0x254 */ s32 unk_254;
    /* 0x258 */ s32 unk_258;
};

/* `mp_libc_context`. */
struct MpLibcContext {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ void *unk_0C;
};

#endif
