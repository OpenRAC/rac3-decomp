#ifndef STRUCTS_DAXX_RECORDS_H
#define STRUCTS_DAXX_RECORDS_H

/* Records that the daxx code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by breakable_spinner_update. */
struct BreakableSpinnerOther {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[0x5b];
    /* 0x7C */ u16 unk_7C;
    /* 0x7E */ u8 unk_7E[0x72];
    /* 0xF0 */ f32 rotation_x;
};

/* Used by camera_l05_zone_update. */
struct CameraZoneNewVolume {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 angle;
    /* 0x10 */ f32 angle2;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19[1];
    /* 0x1A */ u16 unk_1A;
    /* 0x1C */ u8 unk_1C[2];
    /* 0x1E */ u8 unk_1E;
    /* 0x1F */ u8 unk_1F;
    /* 0x20 */ vu0_v4 loc;
    /* 0x30 */ u8 unk_30[4];
    /* 0x34 */ s32 unk_34;
};

/* Used by camera_l05_zone_update. */
struct CameraZoneRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
};

/* Used by camera_request_state. */
struct CameraRequestRecord {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ void *camera_data;
    /* 0x74 */ u8 unk_74[0x14];
    /* 0x88 */ u8 state;
    /* 0x89 */ u8 unk_89[0xb];
    /* 0x94 */ s32 camera_position_index;
};

/* Used by camera_status_flags. */
struct CameraStatusFlagsRecord {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ u8 unk_40[0x30];
    /* 0x70 */ void *camera_data;
    /* 0x74 */ u8 unk_74[0x14];
    /* 0x88 */ u8 state;
    /* 0x89 */ u8 unk_89;
};

/* Used by tether_link_update. */
struct DaxxRopeLinkLinked {
    /* 0x00 */ u8 bsphere[0xaa];
    /* 0xAA */ s16 oclass;
    /* 0xAC */ u8 pose_key[0x14];
    /* 0xC0 */ vu0_v4 matrix;
    /* 0xD0 */ vu0_v4 unk_D0;
};

/* In camera_position. Used by orbit_boss_update. */
struct CameraPositionBossRecord {
    /* 0x0000 */ u8 unk_00[0x2c];
    /* 0x002C */ s32 unk_2C;
    /* 0x0030 */ u8 unk_30[0x10];
    /* 0x0040 */ f32 unk_40;
    /* 0x0044 */ u8 unk_44[4];
    /* 0x0048 */ s32 unk_48;
    /* 0x004C */ u8 unk_4C[0x1154];
    /* 0x11A0 */ f32 unk_11A0;
    /* 0x11A4 */ u8 unk_11A4[4];
    /* 0x11A8 */ s32 unk_11A8;
    /* 0x11AC */ s32 unk_11AC;
};

/* Used by toppling_piece_move and toppling_structure_update. */
struct TopplingPiece {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x14];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x8a];
    /* 0xC0 */ vu0_v4 unk_C0;
    /* 0xD0 */ vu0_v4 unk_D0;
    /* 0xE0 */ vu0_v4 unk_E0;
};

/* Used by camera_request_state. */
struct CameraRequestStateCameraData {
    /* 0x000 */ u8 unk_00[0xe0];
    /* 0x0E0 */ void *unk_E0;
    /* 0x0E4 */ u8 unk_E4[0x2c];
    /* 0x110 */ vu0_v4 unk_110;
};

/* Used by help_zone_update. */
struct HelpZoneHelpRecord {
    /* 0x00 */ u8 unk_00[0x60];
    /* 0x60 */ u16 unk_60;
    /* 0x62 */ u8 unk_62[0x2];
    /* 0x64 */ s32 unk_64;
};

/* Used by lobbed_shot_spawn. */
struct LobbedShotSpawnVars {
    /* 0x00 */ s32 owner;
    /* 0x04 */ s32 target;
    /* 0x08 */ s16 flight_frames;
    /* 0x0A */ u8 unk_0A[0x2];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ u8 unk_30[0x20];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 burst_at_end;
    /* 0x58 */ f32 damage;
};

/* Used by floor_button_is_pressed. */
struct FloorButtonIsPressedRecord {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x74];
    /* 0xAA */ s16 class_id;
};

/* Used by daxx_rope_link_update and tether_link_update. */
struct TetherLinkLinked8 {
    /* 0x00 */ u8 bsphere[0x10];
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ u8 state[0x8a];
    /* 0xAA */ s16 oclass;
    /* 0xAC */ u8 pose_key[0x44];
    /* 0xF0 */ vu0_v4 rotation;
};

#endif
