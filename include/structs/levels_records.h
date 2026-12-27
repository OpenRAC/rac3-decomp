#ifndef STRUCTS_LEVELS_RECORDS_H
#define STRUCTS_LEVELS_RECORDS_H

/* Records that the levels code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by camera_vehicle_init_mp, deployable_10a9_update_mp and 6 more. */
struct CameraVehicleRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 delta;
    /* 0x20 */ u8 unk_20[0x14];
    /* 0x34 */ u8 unk_34;
    /* 0x35 */ u8 unk_35[3];
    /* 0x38 */ long light;
    /* 0x40 */ u8 unk_40[1];
    /* 0x41 */ u8 unk_41;
    /* 0x42 */ u8 unk_42;
    /* 0x43 */ u8 sequence;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ u8 unk_48[0x50];
    /* 0x98 */ s32 collision;
    /* 0x9C */ u8 unk_9C[0x24];
    /* 0xC0 */ vu0_v4 unk_C0;
    /* 0xD0 */ vu0_v4 unk_D0;
    /* 0xE0 */ u8 unk_E0[0x10];
    /* 0xF0 */ vu0_v4 unk_F0;
};

/* Used by func_L01_00303C18. */
struct ClassL01_00303c18Record {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x9c];
    /* 0xBC */ u8 camera_transform_index;
};

/* Used by func_L01_0046BA78. */
struct ClassL01_0046ba78Record {
    /* 0x00 */ u8 unk_00[1];
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
};

/* Used by func_L01_0046BA78. */
struct ClassL01_0046ba78Record2 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ u8 kind;
    /* 0x19 */ u8 unk_19[3];
    /* 0x1C */ s32 unk_1C;
};

#endif
