#ifndef STRUCTS_MP_CORE_RECORDS_H
#define STRUCTS_MP_CORE_RECORDS_H

/* Records that the mp core code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by card_finish_info. */
struct CardFinishInfoReply {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[0x88];
    /* 0x90 */ s32 unk_90;
};

/* In mp_cd_special_reply. Used by cd_power_off, mp_sce_cd_break and 2 more. */
struct MpCdSpecialReply {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* Used by dme_endpoint_queue_capacity. */
struct DmeEndpointQueueRemoteWords {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0x14];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[0x14];
    /* 0x30 */ s32 unk_30;
};

/* Used by dme_field_value_changed and dme_object_field_changed. */
struct DmeShadow {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ f32 unk_10;
};

/* Used by func_0015D798. */
struct Class0015d798Record {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ u32 unk_14;
};

/* Used by func_0015D7D8 and func_0015D938. */
struct Class0015d7d8Context {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ u32 counter;
};

/* Used by func_0027BE90. */
struct Class0027be90Settings {
    /* 0x00 */ s32 state;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
};

/* Used by func_0027BE90. */
struct Class0027be90Candidate {
    /* 0x00 */ u8 unk_00[0x7c];
    /* 0x7C */ u8 unk_7C;
    /* 0x7D */ u8 unk_7D[7];
    /* 0x84 */ s16 unk_84;
    /* 0x86 */ s16 required_mode;
    /* 0x88 */ u8 unk_88[4];
    /* 0x8C */ s16 mp_camera_class_index;
};

/* Used by func_U_00294A48. */
struct ClassU_00294a48Record {
    /* 0x000 */ u8 unk_00[0x228];
    /* 0x228 */ f32 unk_228;
    /* 0x22C */ f32 unk_22C;
    /* 0x230 */ u8 unk_230[8];
    /* 0x238 */ f32 unk_238;
    /* 0x23C */ f32 unk_23C;
    /* 0x240 */ u8 unk_240[0x10];
    /* 0x250 */ s32 unk_250;
    /* 0x254 */ s32 unk_254;
    /* 0x258 */ s32 unk_258;
    /* 0x25C */ s32 red;
    /* 0x260 */ s32 green;
    /* 0x264 */ s32 blue;
};

/* Used by hero_push_send_mp, hero_remote_camera_mp and 9 more. */
struct NetRecord {
    /* 0x000 */ s32 player;
    /* 0x004 */ s32 unk_04;
    /* 0x008 */ u8 unk_08[0xc29];
    /* 0xC31 */ u8 unk_C31;
    /* 0xC32 */ u8 unk_C32[2];
    /* 0xC34 */ u8 unk_C34;
    /* 0xC35 */ u8 unk_C35[7];
    /* 0xC3C */ s32 unk_C3C;
    /* 0xC40 */ u8 unk_C40[1];
    /* 0xC41 */ s8 unk_C41;
    /* 0xC42 */ u8 unk_C42;
    /* 0xC43 */ u8 unk_C43[1];
    /* 0xC44 */ void *unk_C44;
};

/* Used by ipu_save_state. */
struct IpuSaveRecord {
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

/* Used by medius_send_career_stats_upload. */
struct MediusSendCareerRequest {
    /* 0x000 */ u8 unk_00[0x14];
    /* 0x014 */ u8 unk_14;
    /* 0x015 */ u8 unk_15[0x10];
    /* 0x025 */ u8 unk_25;
    /* 0x026 */ u8 unk_26[0xff];
    /* 0x125 */ u8 unk_125;
};

/* Used by medius_send_channel_create and medius_send_channel_join. */
struct MediusSendChannelRequest {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15[0x10];
    /* 0x25 */ u8 unk_25;
    /* 0x26 */ u8 unk_26[0x25];
    /* 0x4B */ u8 unk_4B;
    /* 0x4C */ u8 unk_4C[0x23];
    /* 0x6F */ u8 unk_6F;
    /* 0x70 */ u8 unk_70[0x1f];
    /* 0x8F */ u8 unk_8F;
};

/* Used by medius_send_chat_line and medius_send_chat_text_check. */
struct MediusSendChatRequest {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15[0x10];
    /* 0x25 */ u8 unk_25;
    /* 0x26 */ u8 unk_26[0x45];
    /* 0x6B */ u8 unk_6B;
    /* 0x6C */ u8 unk_6C[0x3];
    /* 0x6F */ u8 unk_6F;
};

/* Used by medius_send_clan_by_name, medius_send_clan_challenge, medius_send_clan_challenge_reply
   and 7 more. */
struct MediusSendClanRequest {
    /* 0x000 */ u8 unk_00[0x14];
    /* 0x014 */ u8 unk_14;
    /* 0x015 */ u8 unk_15[0x10];
    /* 0x025 */ u8 unk_25;
    /* 0x026 */ u8 unk_26[0x25];
    /* 0x04B */ u8 unk_4B;
    /* 0x04C */ u8 unk_4C[0xa1];
    /* 0x0ED */ u8 unk_ED;
    /* 0x0EE */ u8 unk_EE[0x5];
    /* 0x0F3 */ u8 unk_F3;
    /* 0x0F4 */ u8 unk_F4[0x3];
    /* 0x0F7 */ u8 unk_F7;
    /* 0x0F8 */ u8 unk_F8[0x33];
    /* 0x12B */ u8 unk_12B;
};

/* Used by medius_send_game_create and medius_send_game_leave_report. */
struct MediusSendGameRequest {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 unk_11[0x3];
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15[0x10];
    /* 0x25 */ u8 unk_25;
    /* 0x26 */ u8 unk_26[0x31];
    /* 0x57 */ u8 unk_57;
    /* 0x58 */ u8 unk_58[0x1f];
    /* 0x77 */ u8 unk_77;
    /* 0x78 */ u8 unk_78[0x1f];
    /* 0x97 */ u8 unk_97;
    /* 0x98 */ u8 unk_98[0x1f];
    /* 0xB7 */ u8 unk_B7;
};

/* Used by medius_send_login. */
struct MediusSendLoginRequest {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15[0x10];
    /* 0x25 */ u8 unk_25;
    /* 0x26 */ u8 unk_26[0x1f];
    /* 0x45 */ u8 unk_45;
    /* 0x46 */ u8 unk_46[0x1f];
    /* 0x65 */ u8 unk_65;
};

/* Used by medius_send_player_find. */
struct MediusSendPlayerRequest {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15[0x10];
    /* 0x25 */ u8 unk_25;
    /* 0x26 */ u8 unk_26[0x29];
    /* 0x4F */ u8 unk_4F;
};

/* Used by medius_send_session_close. */
struct MediusSendSessionRequest {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 unk_15;
    /* 0x16 */ u8 unk_16[0xf];
    /* 0x25 */ s8 unk_25;
};

/* Used by mp_allocate_sound. */
struct MpAllocateSoundDefinition {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 pitch_low;
    /* 0x14 */ s32 pitch_high;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19[1];
    /* 0x1A */ s16 unk_1A;
};

/* In mp_active_camera. Used by mp_build_view_matrices. */
struct MpActiveCamera {
    /* 0x000 */ f32 unk_00;
    /* 0x004 */ f32 unk_04;
    /* 0x008 */ f32 axis_x;
    /* 0x00C */ f32 unk_0C;
    /* 0x010 */ f32 unk_10;
    /* 0x014 */ f32 unk_14;
    /* 0x018 */ f32 axis_y;
    /* 0x01C */ f32 unk_1C;
    /* 0x020 */ f32 unk_20;
    /* 0x024 */ f32 unk_24;
    /* 0x028 */ f32 axis_z;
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

/* In mp_view_parameters. Used by mp_build_view_matrices and mp_load_transition_scene. */
struct MpViewParameter {
    /* 0x000 */ u8 unk_00[0x160];
    /* 0x160 */ vu0_v4 unk_160;
    /* 0x170 */ vu0_v4 unk_170;
    /* 0x180 */ u8 unk_180[0x20];
    /* 0x1A0 */ f32 bias_x;
    /* 0x1A4 */ f32 bias_y;
    /* 0x1A8 */ f32 bias_z;
    /* 0x1AC */ u8 unk_1AC[0x14];
    /* 0x1C0 */ f32 scale_1C0;
    /* 0x1C4 */ f32 scale_1C4;
    /* 0x1C8 */ u8 unk_1C8[0x60];
    /* 0x228 */ f32 mp_default_fog_near_distance;
    /* 0x22C */ f32 mp_default_fog_far_distance;
    /* 0x230 */ u8 unk_230[8];
    /* 0x238 */ f32 mp_default_fog_near_intensity;
    /* 0x23C */ f32 mp_default_fog_far_intensity;
    /* 0x240 */ u8 unk_240[0x10];
    /* 0x250 */ s32 mp_default_fog_red;
    /* 0x254 */ s32 mp_default_fog_green;
    /* 0x258 */ s32 mp_default_fog_blue;
    /* 0x25C */ s32 clear_red;
    /* 0x260 */ s32 green;
    /* 0x264 */ s32 blue;
};

/* In mp_memcard_block. Used by mp_check_card_format and mp_start_card_scan. */
struct MpMemcardBlock2 {
    /* 0x000 */ u8 unk_00[8];
    /* 0x008 */ s32 unk_08;
    /* 0x00C */ u8 unk_0C[4];
    /* 0x010 */ s32 unk_10;
    /* 0x014 */ s32 unk_14;
    /* 0x018 */ u8 unk_18[0x144];
    /* 0x15C */ s32 unk_15C;
    /* 0x160 */ u8 unk_160[4];
    /* 0x164 */ s32 unk_164;
    /* 0x168 */ s32 unk_168;
};

/* In mp_packet_cursor. Used by mp_draw_flat_box, mp_draw_glyph_quad_float and 8 more. */
struct MpPacketCursor {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 mp_packet_cursor_00292_ff0;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ vu0_v4 mp_font_print_tag;
    /* 0x20 */ u8 mp_packet_cursor[4];
    /* 0x24 */ s16 block;
    /* 0x26 */ u8 buffer_width;
    /* 0x27 */ u8 unk_27[9];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ u8 unk_38[0x18];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ u8 unk_54[0xc];
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s32 pixels;
    /* 0x68 */ u8 unk_68[4];
    /* 0x6C */ s32 unk_6C;
};

/* Used by mp_draw_flat_box. */
struct MpDrawFlatVertices {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ long unk_08;
    /* 0x10 */ long unk_10;
    /* 0x18 */ long unk_18;
};

/* Used by mp_draw_glyph_quad. */
struct MpDrawGlyphPacket {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ long unk_08;
    /* 0x10 */ long colour;
    /* 0x18 */ long unk_18;
    /* 0x20 */ long unk_20;
    /* 0x28 */ long unk_28;
    /* 0x30 */ long unk_30;
    /* 0x38 */ long unk_38;
    /* 0x40 */ long unk_40;
    /* 0x48 */ long unk_48;
    /* 0x50 */ long unk_50;
    /* 0x58 */ long unk_58;
};

/* Used by mp_draw_shaded_box. */
struct MpDrawShadedPacket {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ long unk_08;
    /* 0x10 */ long unk_10;
    /* 0x18 */ long unk_18;
    /* 0x20 */ long unk_20;
    /* 0x28 */ long unk_28;
    /* 0x30 */ long unk_30;
    /* 0x38 */ long unk_38;
};

/* Used by mp_emit_startup_sprite. */
struct MpEmitStartupVertices {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ long unk_08;
    /* 0x10 */ long unk_10;
    /* 0x18 */ long unk_18;
};

/* Used by mp_init_prompt_box and mp_init_text_box. */
struct MpBoxRecord {
    /* 0x00 */ s16 top;
    /* 0x02 */ s16 bottom;
    /* 0x04 */ s16 left;
    /* 0x06 */ s16 right;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ s16 line_height;
    /* 0x12 */ s16 flags;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
};

/* In mp_sound_state. Used by mp_init_sound_slots and mp_reset_sounds. */
struct MpSoundState2 {
    /* 0x00 */ s32 volume_0;
    /* 0x04 */ s32 volume_4;
    /* 0x08 */ s32 volume_8;
    /* 0x0C */ s32 volume_C;
    /* 0x10 */ s32 volume_10;
    /* 0x14 */ s32 volume_14;
    /* 0x18 */ u8 unk_18[0x30];
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ u8 unk_50[0x70];
    /* 0xC0 */ s32 unk_C0;
    /* 0xC4 */ u8 unk_C4[0xc];
    /* 0xD0 */ u8 unk_D0;
};

/* Used by mp_load_hud_resources. */
struct MpLoadHudDirectory {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[0x40];
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ u8 unk_5C[0x38];
    /* 0x94 */ s32 unk_94;
};

/* In mp_archive_header. Used by mp_load_hud_resources and mp_load_program_segments. */
struct MpArchiveHeader {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u8 unk_04[0x14];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
};

/* Used by mp_patch_level_geometry. */
struct MpPatchLevelHeader {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 mp_geometry_count;
    /* 0x08 */ f32 distance;
    /* 0x0C */ s32 unk_0C;
};

/* Used by mp_play_moby_sound. */
struct MpPlayMobyRecord {
    /* 0x000 */ u8 unk_00[0xca];
    /* 0x0CA */ s16 unk_CA;
    /* 0x0CC */ u8 unk_CC[0x10];
    /* 0x0DC */ s32 moby;
    /* 0x0E0 */ u8 unk_E0[0x28];
    /* 0x108 */ s32 unk_108;
};

/* Used by mp_read_reaction_sequence. */
struct MpReadReactionRecord {
    /* 0x00 */ u8 unk_00[1];
    /* 0x01 */ u8 frame;
    /* 0x02 */ u8 unk_02[2];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
};

/* Used by mp_read_slot_summary, mp_unpack_save_block and mp_validate_save_block. */
struct MpRecord {
    /* 0x00 */ s32 block;
    /* 0x04 */ s32 bytes;
    /* 0x08 */ u8 unk_08[0x2a];
    /* 0x32 */ u8 unk_32;
};

/* Used by mp_relocate_level_resources. */
struct MpRelocateLevelHeader {
    /* 0x00 */ s32 entry_count;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ s32 data_offset;
    /* 0x0C */ s32 data_size;
};

/* Used by mp_rotate_sky_layer. */
struct MpRotateSkyRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s16 next_x;
    /* 0x06 */ s16 next_y;
    /* 0x08 */ s16 next_z;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
};

/* In net_game_settings. Used by mp_select_loading_tip. */
struct NetGameSetting {
    /* 0x000 */ u8 unk_00[0x180];
    /* 0x180 */ s32 state;
    /* 0x184 */ u8 unk_184[0x12];
    /* 0x196 */ s8 unk_196;
    /* 0x197 */ s8 unk_197;
};

/* Used by mp_send_lobby_request_9. */
struct MpSendLobbyRecord {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15[0x10];
    /* 0x25 */ u8 unk_25;
    /* 0x26 */ u8 unk_26[0x25];
    /* 0x4B */ u8 unk_4B;
    /* 0x4C */ u8 unk_4C[0x1f];
    /* 0x6B */ u8 unk_6B;
};

/* Used by mp_set_sound_property. */
struct MpSetSoundObject {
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

/* Used by mp_transition_track_callback. */
struct MpTransitionTrackChannel {
    /* 0x00 */ s32 handle;
    /* 0x04 */ u8 unk_04[6];
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ s16 unk_10;
};

/* Used by mp_update_memory_cards. */
struct MpUpdateMemoryPayload {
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

/* Used by mp_update_memory_cards. */
struct MpUpdateMemoryRecord {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 transfer_bytes;
    /* 0x10 */ s32 unk_10;
};

/* Used by mp_update_mix_levels. */
struct MpUpdateMixCurrent {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 group_one_volume;
    /* 0x08 */ s32 effects_level;
    /* 0x0C */ s32 reduced_level_C;
    /* 0x10 */ s32 reduced_level_10;
    /* 0x14 */ s32 unk_14;
};

/* Used by mpeg_init_arena. */
struct MpegInitArenaRecord {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 size;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* Used by mpeg_read_group_header. */
struct MpegReadGroupDecoder {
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

/* Used by mpeg_read_slice. */
struct MpegReadSlicePredictors {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
};

/* Used by net_reset_voice_settings. */
struct NetResetVoiceRecord {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
};

/* Used by net_upload_career_stats. */
struct NetUploadCareerRecord {
    /* 0x00 */ u8 unk_00[0x28];
    /* 0x28 */ u32 unk_28;
    /* 0x2C */ u32 unk_2C;
    /* 0x30 */ u8 unk_30;
};

/* Used by peer_clear_room_slot, peer_detach_member, peer_api_close and peer_destroy_state. */
struct PeerRecord {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ u8 unk_14[0x48];
    /* 0x5C */ u32 pool_address;
    /* 0x60 */ u32 item;
    /* 0x64 */ u8 unk_64[0x2c];
    /* 0x90 */ u32 unk_90;
};

/* Used by sce_devctl. */
struct SceDevctlInput {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ void *unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* In mp_dma_channels. Used by sce_dma_reset. */
struct MpDmaChannel {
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

/* Used by voice_decode_parameters. */
struct VoiceDecodeParametersCodes {
    /* 0x00 */ s32 table_index;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
};

/* Used by voice_decode_parameters. */
struct VoiceDecodeParametersFrame {
    /* 0x00 */ f32 period;
    /* 0x04 */ f32 strength;
    /* 0x08 */ u8 unk_08[8];
    /* 0x10 */ f32 unk_10;
};

/* In voice_energy_band_edges. Used by voice_map_bin_energy. */
struct VoiceEnergyBandEdge {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 sample;
};

/* Used by func_0027BE90. */
struct CameraCurrent {
    /* 0x00 */ u8 unk_00[0x7c];
    /* 0x7C */ u8 unk_7C;
    /* 0x7D */ u8 unk_7D;
    /* 0x7E */ s16 unk_7E;
};

/* Used by medius_send_clan_ladder, medius_send_clan_member_list and 3 more. */
struct MediusSendClanLadderRequest {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15[0x3];
    /* 0x18 */ u32 unk_18;
    /* 0x1C */ u32 unk_1C;
    /* 0x20 */ u8 unk_20[0x8c];
    /* 0xAC */ s32 medius_upload_buffer;
    /* 0xB0 */ s32 unk_B0;
    /* 0xB4 */ u8 unk_B4[0x14];
    /* 0xC8 */ u8 unk_C8;
};

/* Used by mp_picture_tex0. */
struct MpPictureTex0Picture {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ s32 width_leading_bits;
    /* 0x0C */ s32 height_leading_bits;
};

/* Used by mp_reset_packet_buffers. */
struct MpResetPacketBuffersMemorySlots {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
};

/* Used by mp_reset_sounds. */
struct MpResetSoundsSlot {
    /* 0x00 */ u8 unk_00[0x48];
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ u8 unk_4C[0x74];
    /* 0xC0 */ s32 unk_C0;
    /* 0xC4 */ u8 unk_C4[0xc];
    /* 0xD0 */ u8 unk_D0;
};

/* Used by sce_gs_sync_v_callback. */
struct SceGsSyncVCallbackGraphics {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* Used by mp_begin_texture_chain. */
struct MpBeginTextureChainMpHudGroups {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 unk_28[0x1c];
    /* 0x44 */ s32 unk_44;
};

/* Used by mp_build_view_matrices. */
struct MpBuildViewMatricesMpScaledViewMatrix {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ u8 unk_30[0xc];
    /* 0x3C */ f32 unk_3C;
};

/* Used by mpeg_peek_bits and mpeg_skip_bits. */
struct MpegPeekBitsState {
    /* 0x000 */ u8 unk_00[0x828];
    /* 0x828 */ s32 unk_828;
    /* 0x82C */ s32 unk_82C;
    /* 0x830 */ u8 unk_830[0x18];
    /* 0x848 */ s32 unk_848;
    /* 0x84C */ s32 unk_84C;
};

/* Used by peer_active_queue_count and peer_media_capacity. */
struct PeerActiveQueueCountPool {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
};

/* Used by peer_broadcast. */
struct PeerBroadcastBuffer {
    /* 0x00 */ u8 unk_00[0x2];
    /* 0x02 */ u16 unk_02;
    /* 0x04 */ u8 unk_04[0x2];
    /* 0x06 */ u16 unk_06;
};

/* Used by peer_codec_mode, peer_codec_type and 1 more. */
struct PeerCodecModeCodec {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[0x4];
    /* 0x0C */ s32 unk_0C;
};

/* Used by peer_next_room_link, peer_previous_room_link and 1 more. */
struct PeerNextRoomLinkRoom {
    /* 0x00 */ void *unk_00;
    /* 0x04 */ void *unk_04;
    /* 0x08 */ u8 unk_08[0x4];
    /* 0x0C */ s32 unk_0C;
};

#endif
