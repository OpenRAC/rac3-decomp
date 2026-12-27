#ifndef STRUCTS_VELDIN_RECORDS_H
#define STRUCTS_VELDIN_RECORDS_H

/* Records that the veldin code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "structs/enemy.h"
#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by func_L01_0046C260. */
struct ClassL01_0046c260Puff {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 growth_time;
    /* 0x14 */ f32 growth_rate;
    /* 0x18 */ u16 age;
    /* 0x1A */ u8 spin;
    /* 0x1B */ u8 unk_1B[1];
    /* 0x1C */ f32 water_height;
};

/* Used by func_L01_0046C260. */
struct ClassL01_0046c260Record {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ u8 spin;
    /* 0x09 */ u8 unk_09[1];
    /* 0x0A */ u8 unk_0A[2];
    /* 0x0C */ f32 size;
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ vu0_v4 puff;
};

/* Used by func_L01_0046E318. */
struct ClassL01_0046e318Record {
    /* 0x00 */ u8 unk_00[2];
    /* 0x02 */ u8 texture;
    /* 0x03 */ u8 unk_03[5];
    /* 0x08 */ u8 spin;
    /* 0x09 */ u8 unk_09[1];
    /* 0x0A */ u8 unk_0A[2];
    /* 0x0C */ f32 size;
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ vu0_v4 puff;
};

/* Used by func_L01_0046E318. */
struct ClassL01_0046e318Puff {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ f32 floor_z;
    /* 0x14 */ u8 spin;
    /* 0x15 */ u8 unk_15[3];
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ void *unk_1C;
};

/* Used by moby_spawn_random_roll. */
struct MobySpawnRandomRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ u8 unk_20[0x4];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x4];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 type;
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ s16 unk_32;
    /* 0x34 */ s16 unk_34;
    /* 0x36 */ u8 unk_36[2];
    /* 0x38 */ long lighting;
    /* 0x40 */ u8 unk_40[0x58];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 unk_9C[0x54];
    /* 0xF0 */ vu0_v4 unk_F0;
};

/* Used by button_sequence_start_update. */
struct ButtonSequenceStartRecord {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 unk_28[0x4];
    /* 0x2C */ s32 unk_2C;
};

/* Used by carrier_fire_shot. */
struct CarrierFireShotRecord {
    /* 0x000 */ struct EnemyBlocks blocks;
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ u8 unk_70[0x2E4];
    /* 0x354 */ s32 unk_354;
};

/* Used by veldin_events_update. */
struct VeldinEventsHelpData {
    /* 0x0000 */ u8 unk_00[0x9d0];
    /* 0x09D0 */ u16 unk_9D0;
    /* 0x09D2 */ u8 unk_9D2[0x1012];
    /* 0x19E4 */ u16 unk_19E4;
};

/* Used by qwack_beam_target. */
struct QwackBeamTargetBlockers {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x70];
    /* 0x98 */ s32 unk_98;
};

/* Used by tyhrranoid_group_alert. */
struct TyhrranoidGroupAlertRecord {
    /* 0x000 */ u8 unk_00[0x2e8];
    /* 0x2E8 */ s32 unk_2E8;
    /* 0x2EC */ u8 unk_2EC[0xc];
    /* 0x2F8 */ s32 unk_2F8;
};

/* Used by tyhrranoid_two_eyed_init. */
struct TyhrranoidTwoEyedRecord {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x62];
    /* 0x98 */ s32 unk_98;
};

/* Used by clank_section_controller_update, coil_ball_spawn and 18 more. */
struct VeldinEventsHeroPosition {
    /* 0x0000 */ u8 unk_00[0x4];
    /* 0x0004 */ f32 position_y;
    /* 0x0008 */ u8 unk_08[0x176];
    /* 0x017E */ s16 unk_17E;
    /* 0x0180 */ u8 unk_180[0x11c];
    /* 0x029C */ f32 unk_29C;
    /* 0x02A0 */ u8 unk_2A0[0xf08];
    /* 0x11A8 */ s32 unk_11A8;
    /* 0x11AC */ u8 unk_11AC[0x484];
    /* 0x1630 */ s32 unk_1630;
    /* 0x1634 */ u8 unk_1634[0x3a8];
    /* 0x19DC */ f32 unk_19DC;
    /* 0x19E0 */ u8 unk_19E0[0xb60];
    /* 0x2540 */ void *unk_2540;
    /* 0x2544 */ s32 unk_2544;
    /* 0x2548 */ u8 unk_2548[0x4];
    /* 0x254C */ s32 seat_state;
    /* 0x2550 */ u8 unk_2550[0x2f4];
    /* 0x2844 */ s32 unk_2844;
};

#endif
