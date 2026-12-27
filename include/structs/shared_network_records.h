#ifndef STRUCTS_SHARED_NETWORK_RECORDS_H
#define STRUCTS_SHARED_NETWORK_RECORDS_H

/* Records that the shared network code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by ball_bot_net_create. */
struct BallBotNetCreateMsg {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 header[0x10];
    /* 0x18 */ f32 position_x;
    /* 0x1C */ u8 unk_1C[0xc];
    /* 0x28 */ s32 team;
    /* 0x2C */ s32 team_2AC;
    /* 0x30 */ s32 moby;
};

/* Used by ball_bot_net_messages. */
struct BallBotNetHeader {
    /* 0x00 */ s32 state;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 uid;
};

/* Used by guber_event_clear and guber_event_free. */
struct GuberEventRecord {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[0x40];
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ u8 unk_54;
    /* 0x55 */ u8 unk_55;
    /* 0x56 */ u8 unk_56[2];
    /* 0x58 */ void *unk_58;
};

/* Used by guber_event_payload_noop and guber_event_receive. */
struct GuberEventRecord2 {
    /* 0x00 */ u32 header;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[0x48];
    /* 0x50 */ s32 unk_50;
};

/* Used by guber_owned_remove, guber_type7_hand_over and guber_type7_send_grant. */
struct GuberType7Record {
    /* 0x00 */ s32 uid_ptr;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[0x28];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
};

/* Used by guber_type7_lose_control_us. */
struct GuberType7LoseRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[0x2c];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ u8 unk_38[0x18];
    /* 0x50 */ u8 unk_50;
};

/* Used by guber_type7_owned_here. */
struct GuberType7OwnedRecord {
    /* 0x00 */ u8 unk_00[3];
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[0x24];
    /* 0x2C */ u8 unk_2C;
};

/* Used by guber_type7_send_hand_over. */
struct GuberType7SendRecord {
    /* 0x00 */ s32 uid;
    /* 0x04 */ u8 unk_04[0x2c];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34[0x14];
    /* 0x48 */ s32 client_byte;
};

/* Used by message_box_init_mp. */
struct MessageBoxRecord {
    /* 0x000 */ void *position;
    /* 0x004 */ void *size;
    /* 0x008 */ void *bg_color;
    /* 0x00C */ void *text_color;
    /* 0x010 */ u8 bracket[0x78];
    /* 0x088 */ s8 unk_88;
    /* 0x089 */ u8 unk_89[0xff];
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ s32 unk_18C;
    /* 0x190 */ s32 unk_190;
    /* 0x194 */ u8 unk_194[4];
    /* 0x198 */ s32 unk_198;
    /* 0x19C */ u8 unk_19C[8];
    /* 0x1A4 */ s32 unk_1A4;
    /* 0x1A8 */ s32 unk_1A8;
    /* 0x1AC */ s32 unk_1AC;
    /* 0x1B0 */ u8 unk_1B0[4];
    /* 0x1B4 */ s32 unk_1B4;
};

/* Used by message_box_init_mp. */
struct MessageBoxBgColor {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* Used by message_box_init_mp. */
struct MessageBoxSize {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* Used by mp_morph_creature_remove. */
struct MpMorphCreatureRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ u8 unk_20[0x48];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ u8 unk_6C[0x84];
    /* 0xF0 */ vu0_v4 rotation;
};

/* Used by quad_packet_init. */
struct QuadPacketRecord {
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
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 unk_40[0x10];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ long unk_70;
    /* 0x78 */ u8 unk_78[8];
    /* 0x80 */ long unk_80;
};

/* Used by ball_bot_net_think. */
struct BallBotNetThinkTargetPlayer {
    /* 0x0000 */ u8 unk_00[0x3];
    /* 0x0003 */ u8 unk_03;
    /* 0x0004 */ u8 unk_04[0x2524];
    /* 0x2528 */ void *unk_2528;
};

/* Used by base_core_think. */
struct BaseCoreThinkAttackerGuber {
    /* 0x0000 */ u8 unk_00[0x3];
    /* 0x0003 */ u8 unk_03;
    /* 0x0004 */ u8 unk_04[0x10];
    /* 0x0014 */ void *unk_14;
    /* 0x0018 */ u8 unk_18[0x252c];
    /* 0x2544 */ s32 unk_2544;
};

/* Used by guber_event_deliver. */
struct GuberEventDeliverEvent {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ s32 uid;
    /* 0x0C */ u8 unk_0C[0x48];
    /* 0x54 */ u8 unk_54;
};

/* Used by guber_event_receive. */
struct GuberEventReceiveNetState {
    /* 0x000 */ u8 unk_00[0x8];
    /* 0x008 */ s32 unk_08;
    /* 0x00C */ u8 unk_0C[0x11c];
    /* 0x128 */ s32 unk_128;
};

/* Used by mp_aim_target_search. */
struct MpAimTargetSearchRecord {
    /* 0x00 */ u8 unk_00[0xa];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B[0x5];
    /* 0x10 */ f32 scale;
};

/* Used by mp_heroes_visibility_update. */
struct MpHeroesVisibilitySlotRec {
    /* 0x000 */ u8 unk_00[0x450];
    /* 0x450 */ void *unk_450;
    /* 0x454 */ void *unk_454;
};

/* Used by mp_l39_match_hud_update. */
struct MpL39MatchHudRecord {
    /* 0x000 */ u8 unk_00[0x108];
    /* 0x108 */ f32 unk_108;
    /* 0x10C */ f32 unk_10C;
    /* 0x110 */ u8 unk_110[0x18];
    /* 0x128 */ f32 unk_128;
    /* 0x12C */ f32 unk_12C;
    /* 0x130 */ u8 unk_130[0x18];
    /* 0x148 */ f32 unk_148;
    /* 0x14C */ f32 unk_14C;
};

#endif
