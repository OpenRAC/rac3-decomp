#ifndef STRUCTS_GLOBALS_VEHICLES_H
#define STRUCTS_GLOBALS_VEHICLES_H

/*
 * Globals of vehicles. A struct has the fields that the code reads and writes; the rest is unknown.
 */

#include "common.h"
#include "vu0.h"
#include "structs/vector.h"

struct Moby;

/* `camera_classes`, the data at 0x1C. */
struct CameraClassesCam {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ u8 *target[4];
    /* 0x30 */ u8 unk_30[0x10];
    /* 0x40 */ f32 unk_40[4];
    /* 0x50 */ f32 unk_50[4];
    /* 0x60 */ u8 unk_60[0x40];
    /* 0xA0 */ f32 unk_A0[4];
    /* 0xB0 */ f32 unk_B0[4];
    /* 0xC0 */ u8 unk_C0[0x20];
    /* 0xE0 */ f32 unk_E0[4];
};

/* `camera_classes`. */
struct CameraClasses {
    /* 0x00 */ u8 unk_00[0x1C];
    /* 0x1C */ struct CameraClassesCam *cam;
};

/* `camera_view`. */
struct CameraView {
    /* 0x000 */ u8 unk_00[0x140];
    /* 0x140 */ f32 x;
    /* 0x144 */ f32 y;
    /* 0x148 */ f32 z;
    /* 0x14C */ u8 unk_14C[0x4];
    /* 0x150 */ Vec4f pos150;
    /* 0x160 */ f32 mtx;
    /* 0x164 */ f32 y_164;
};

/* `collision_result`. */
struct CollisionResult {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ struct Moby *hit;
    /* 0x1C */ s32 count;
    /* 0x20 */ vu0_v4 pos;
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ vu0_v4 nrm;
};

/* `cutscene_player_state`. */
struct CutscenePlayerState {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 frame;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 scene_index;
    /* 0x40 */ s16 length;
    /* 0x42 */ u8 unk_42[0x2];
    /* 0x44 */ s16 unk_44;
    /* 0x46 */ u8 unk_46[0x2];
    /* 0x48 */ s16 unk_48;
    /* 0x4A */ u8 unk_4A[0x16];
    /* 0x60 */ s8 unk_60;
};

/* `front_published_camera`. */
struct FrontPublishedCamera {
    /* 0x00 */ vu0_v4 position;
};

/* `game_camera_block`. */
struct GameCameraBlock {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u8 unk_04[0x4];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* `level_load_context`. */
struct LevelLoadContext {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ void *data;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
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
    /* 0x48 */ void *heap;
    /* 0x4C */ void *mark4_c;
    /* 0x50 */ void *mark50;
    /* 0x54 */ void *mark54;
    /* 0x58 */ void *mark58;
    /* 0x5C */ void *mark5_c;
    /* 0x60 */ void *mark60;
    /* 0x64 */ void *mark64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ u8 unk_6C[0x4];
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 unk_78;
};

/* `message_slot0_owner`. */
struct MessageSlot0Owner {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0x4];
    /* 0x08 */ s32 unk_08;
};

/* `screen_ship_parts`, the data at 0x24. */
struct ScreenShipPartsUnk24 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[0x10];
    /* 0x24 */ f32 unk_24;
};

/* `screen_ship_parts`. */
struct ScreenShipParts {
    /* 0x00 */ u8 bsphere[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 state[0x4];
    /* 0x24 */ struct ScreenShipPartsUnk24 *pclass;
    /* 0x28 */ u8 next[0x4];
    /* 0x2C */ f32 scale;
    /* 0x30 */ u8 update_dist[0x4];
    /* 0x34 */ u16 mode_flags;
    /* 0x36 */ u8 occlusion[0x2C];
    /* 0x62 */ u8 lod_dist;
    /* 0x63 */ u8 metal_dist[0x5];
    /* 0x68 */ u8 *part_pvars;
    /* 0x6C */ u8 loop_sound[0x29];
    /* 0x95 */ u8 behavior;
    /* 0x96 */ u8 state_time[0x2];
    /* 0x98 */ s32 collision;
    /* 0x9C */ u8 ray_coll[0xE];
    /* 0xAA */ s16 oclass;
    /* 0xAC */ u8 pose_key[0x10];
    /* 0xBC */ u8 hit;
    /* 0xBD */ u8 shadow_dir[0x3];
    /* 0xC0 */ vu0_v4 matrix[2];
    /* 0xE0 */ vu0_v4 unk_E0;
    /* 0xF0 */ vu0_v4 x;
};

/* `ship_engine_state`. */
struct ShipEngineState {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09[0x13];
    /* 0x1C */ f32 unk_1C;
};

/* `ship_sequence_skip_frames`. */
struct ShipSequenceSkipFrames {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 advance;
};

/* `vehicle_level_paths`, the data at 0x20. */
struct VehicleLevelPathsPaths {
    /* 0x00 */ u8 unk_00[0x12];
    /* 0x12 */ s16 count;
    /* 0x14 */ u8 unk_14[0xC];
    /* 0x20 */ s32 *list;
    /* 0x24 */ u8 unk_24[0xC];
};

/* `vehicle_level_paths`. */
struct VehicleLevelPaths {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ struct VehicleLevelPathsPaths paths[1];
};

/* `vehicle_type_callbacks`. */
struct VehicleTypeCallbacks {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
};

/* `water_plane_scroll_offsets`. */
struct WaterPlaneScrollOffsets {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
};

/* `mp_hover_vehicle_mobys`, the data at 0x68, the data at 0x384, the data at 0x2D8. */
struct MpHoverVehicleMobysUnk68Unk384Unk2D8 {
    /* 0x0000 */ u8 unk_00[0x2D0];
    /* 0x02D0 */ s32 unk_2D0;
    /* 0x02D4 */ u8 unk_2D4[0x1712];
    /* 0x19E6 */ u8 unk_19E6;
    /* 0x19E7 */ u8 unk_19E7[0x2D];
    /* 0x1A14 */ u8 unk_1A14;
    /* 0x1A15 */ u8 unk_1A15[0x3];
};

/* `mp_hover_vehicle_mobys`, the data at 0x68, the data at 0x384, the data at 0x2DC. */
struct MpHoverVehicleMobysUnk68Unk384Unk2DC {
    /* 0x0000 */ u8 unk_00[0x2D0];
    /* 0x02D0 */ s32 unk_2D0;
    /* 0x02D4 */ u8 unk_2D4[0x1712];
    /* 0x19E6 */ u8 unk_19E6;
    /* 0x19E7 */ u8 unk_19E7[0x2D];
    /* 0x1A14 */ u8 unk_1A14;
    /* 0x1A15 */ u8 unk_1A15[0x3];
};

/* `mp_hover_vehicle_mobys`, the data at 0x68, the data at 0x384. */
struct MpHoverVehicleMobysUnk68Unk384 {
    /* 0x000 */ u8 unk_00[0x2D8];
    /* 0x2D8 */ struct MpHoverVehicleMobysUnk68Unk384Unk2D8 *unk_2D8;
    /* 0x2DC */ struct MpHoverVehicleMobysUnk68Unk384Unk2DC *unk_2DC;
    /* 0x2E0 */ u8 unk_2E0[0x48];
    /* 0x328 */ s32 unk_328;
};

/* `mp_hover_vehicle_mobys`, the data at 0x68. */
struct MpHoverVehicleMobysUnk68 {
    /* 0x000 */ void *unk_00;
    /* 0x004 */ u8 unk_04[0x2C];
    /* 0x030 */ u8 health[0x32];
    /* 0x062 */ u8 unk_62;
    /* 0x063 */ u8 unk_63[0x2A5];
    /* 0x308 */ s32 unk_308[18];
    /* 0x350 */ u8 unk_350[0x32];
    /* 0x382 */ u8 unk_382;
    /* 0x383 */ u8 unk_383[0x1];
    /* 0x384 */ struct MpHoverVehicleMobysUnk68Unk384 *vehicle;
    /* 0x388 */ u8 unk_388[0x24];
    /* 0x3AC */ s32 player;
    /* 0x3B0 */ u8 unk_3B0[0x20];
    /* 0x3D0 */ s32 unk_3D0;
    /* 0x3D4 */ u8 unk_3D4[0x5C];
    /* 0x430 */ s8 unk_430;
    /* 0x431 */ s8 unk_431;
    /* 0x432 */ s8 unk_432;
    /* 0x433 */ s8 unk_433;
    /* 0x434 */ s32 unk_434;
    /* 0x438 */ s32 unk_438;
};

/* `mp_hover_vehicle_mobys`, the data at 0x90, the data at 0x2D8. */
struct MpHoverVehicleMobysUnk90Unk2D8 {
    /* 0x0000 */ u8 unk_00[0x2D0];
    /* 0x02D0 */ s32 unk_2D0;
    /* 0x02D4 */ u8 unk_2D4[0x1712];
    /* 0x19E6 */ u8 unk_19E6;
    /* 0x19E7 */ u8 unk_19E7[0x2D];
    /* 0x1A14 */ u8 unk_1A14;
    /* 0x1A15 */ u8 unk_1A15[0x3];
};

/* `mp_hover_vehicle_mobys`, the data at 0x90, the data at 0x2DC. */
struct MpHoverVehicleMobysUnk90Unk2DC {
    /* 0x0000 */ u8 unk_00[0x2D0];
    /* 0x02D0 */ s32 unk_2D0;
    /* 0x02D4 */ u8 unk_2D4[0x1712];
    /* 0x19E6 */ u8 unk_19E6;
    /* 0x19E7 */ u8 unk_19E7[0x2D];
    /* 0x1A14 */ u8 unk_1A14;
    /* 0x1A15 */ u8 unk_1A15[0x3];
};

/* `mp_hover_vehicle_mobys`, the data at 0x90. */
struct MpHoverVehicleMobysUnk90 {
    /* 0x000 */ u8 unk_00[0x2D8];
    /* 0x2D8 */ struct MpHoverVehicleMobysUnk90Unk2D8 *unk_2D8;
    /* 0x2DC */ struct MpHoverVehicleMobysUnk90Unk2DC *unk_2DC;
    /* 0x2E0 */ u8 unk_2E0[0x48];
    /* 0x328 */ s32 unk_328;
};

/* `mp_hover_vehicle_mobys`, the data at 0x24. */
struct MpHoverVehicleMobysPclass {
    /* 0x00 */ u8 unk_00[0x46];
    /* 0x46 */ u8 unk_46;
};

/* `mp_hover_vehicle_mobys`. */
struct MpHoverVehicleMobys {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 pos[8];
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 unk_1C[0x7];
    /* 0x23 */ u8 opacity;
    /* 0x24 */ struct MpHoverVehicleMobysPclass *pclass;
    /* 0x28 */ u8 unk_28[0x8];
    /* 0x30 */ u8 update_dist;
    /* 0x31 */ u8 in_view;
    /* 0x32 */ s16 draw_dist;
    /* 0x34 */ u16 flags;
    /* 0x36 */ u8 unk_36[0x32];
    /* 0x68 */ struct MpHoverVehicleMobysUnk68 *pvars;
    /* 0x6C */ u8 unk_6C[0x3];
    /* 0x6F */ u8 shadow_range;
    /* 0x70 */ u8 unk_70[0x20];
    /* 0x90 */ struct MpHoverVehicleMobysUnk90 *guber;
    /* 0x94 */ u8 unk_94[0x1];
    /* 0x95 */ u8 state;
    /* 0x96 */ u8 unk_96[0x2];
    /* 0x98 */ s32 collision;
    /* 0x9C */ u8 unk_9C[0x20];
    /* 0xBC */ u8 class_byte;
    /* 0xBD */ u8 unk_BD[0x1];
    /* 0xBE */ u8 pending_flags;
    /* 0xBF */ u8 unk_BF[0x1];
};

/* `mp_local_player_count`. */
struct MpLocalPlayerCount {
    /* 0x00 */ s32 count;
};

/* `mp_request_slots`. */
struct MpRequestSlots {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 left_slot;
    /* 0x0C */ s32 right_slot;
    /* 0x10 */ s32 up_slot;
    /* 0x14 */ s32 down_slot;
    /* 0x18 */ u8 unk_18[0x4];
};

/* `mp_vehicles`. */
struct MpVehicles {
    /* 0x000 */ s32 uid;
    /* 0x004 */ u8 unk_04[0x10];
    /* 0x014 */ void *unk_14;
    /* 0x018 */ u8 unk_18[0x1D8];
    /* 0x1F0 */ vu0_v4 unk_1F0;
    /* 0x200 */ u8 unk_200[0x20];
    /* 0x220 */ vu0_v4 unk_220;
    /* 0x230 */ u8 unk_230[0x24];
    /* 0x254 */ s16 type;
    /* 0x256 */ u8 unk_256[0x6];
    /* 0x25C */ s16 uid2;
    /* 0x25E */ u8 unk_25E[0xE];
    /* 0x26C */ f32 ride_height;
    /* 0x270 */ u8 unk_270[0x40];
    /* 0x2B0 */ vu0_v4 pos;
    /* 0x2C0 */ u8 unk_2C0[0x10];
    /* 0x2D0 */ s32 moby;
    /* 0x2D4 */ u8 unk_2D4[0x4];
    /* 0x2D8 */ void *driver;
    /* 0x2DC */ void *gunner;
    /* 0x2E0 */ s32 time;
    /* 0x2E4 */ s32 time2;
    /* 0x2E8 */ u8 unk_2E8[0x10];
    /* 0x2F8 */ s32 flags;
    /* 0x2FC */ u8 unk_2FC[0xC];
    /* 0x308 */ f32 health;
    /* 0x30C */ u8 unk_30C[0xC];
    /* 0x318 */ s32 blend_frames;
    /* 0x31C */ s32 driver_grant_timer;
    /* 0x320 */ s32 gunner_grant_timer;
    /* 0x324 */ s32 unk_324;
    /* 0x328 */ u8 unk_328[0x18];
};

#endif
