#ifndef STRUCTS_SHARED_AUDIO_RECORDS_H
#define STRUCTS_SHARED_AUDIO_RECORDS_H

/* Records that the shared audio code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "version.h"
#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by ambient_sound_start. */
struct AmbientSoundRecord {
    /* 0x000 */ u8 unk_00[0xca];
    /* 0x0CA */ s16 sound_index;
    /* 0x0CC */ u8 unk_CC[0x10];
    /* 0x0DC */ s32 handle_arg;
    /* 0x0E0 */ u8 unk_E0[0x34];
    /* 0x114 */ s32 moby_arg;
};

/* Used by audio_dec_create_mp. */
struct AudioDecCreateRecord {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 format;
    /* 0x08 */ u8 unk_08[0x28];
    /* 0x30 */ u32 unk_30;
    /* 0x34 */ u32 buffer;
    /* 0x38 */ u32 unk_38;
    /* 0x3C */ u32 unk_3C;
    /* 0x40 */ u32 buffer_size_40;
    /* 0x44 */ u32 unk_44;
    /* 0x48 */ u32 iop_address;
    /* 0x4C */ u32 buffer_size_4C;
    /* 0x50 */ u32 unk_50;
    /* 0x54 */ u8 unk_54[4];
    /* 0x58 */ u32 unk_58;
    /* 0x5C */ u32 unk_5C;
};

/* Used by audio_dec_send_block_mp and audio_dec_send_channels_mp. */
struct AudioDecSendRecord {
    /* 0x00 */ s32 object;
    /* 0x04 */ u8 unk_04[0x14];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 unk_20[0x14];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u8 unk_44[4];
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ u8 unk_4C[4];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ u8 unk_54[0xc];
    /* 0x60 */ s32 unk_60;
};

/* In mp_stream_state. Used by disc_read_start_mp and stream_pump_mp. */
struct MpStreamStateRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s16 read_status;
    /* 0x06 */ u8 unk_06[2];
    /* 0x08 */ s32 second;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ s32 sectors;
    /* 0x14 */ s32 buffer;
    /* 0x18 */ s32 read_callback;
    /* 0x1C */ s32 read_callback_arg;
    /* 0x20 */ u8 unk_20[0x20];
    /* 0x40 */ u8 unk_40[0x10];
};

/* In music_state. Used by help_reset, music_Pause and music_request_track. */
struct MusicState2 {
    /* 0x00 */ u8 unk_00[0x3c];
    /* 0x3C */ s16 track_3C;
    /* 0x3E */ s16 argument;
    /* 0x40 */ u8 unk_40[8];
    /* 0x48 */ s16 track_48;
    /* 0x4A */ u8 unk_4A[4];
    /* 0x4E */ s16 unk_4E;
    /* 0x50 */ s16 unk_50;
    /* 0x52 */ s16 unk_52;
    /* 0x54 */ u8 unk_54[0x1c];
    /* 0x70 */ s16 unk_70;
    /* 0x72 */ u8 unk_72[4];
    /* 0x76 */ u16 unk_76;
    /* 0x78 */ s16 unk_78;
    /* 0x7A */ s16 unk_7A;
    /* 0x7C */ u8 unk_7C[0x1c];
    /* 0x98 */ s16 unk_98;
    /* 0x9A */ u8 unk_9A[4];
    /* 0x9E */ u16 unk_9E;
    /* 0xA0 */ u8 unk_A0[0x26];
    /* 0xC6 */ s16 unk_C6;
    /* 0xC8 */ s16 unk_C8;
    /* 0xCA */ s16 unk_CA;
};

/* Used by laser_emitter_init, laser_receiver_init and 3 more. */
struct OrbitBossRecord {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ u16 mode_flags;
    /* 0x36 */ u8 unk_36[0x37];
    /* 0x6D */ u8 unk_6D;
    /* 0x6E */ u8 unk_6E[0x2a];
    /* 0x98 */ s32 collision;
};

/* Used by lava_stream_add. */
struct LavaStreamAddRecord {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ s32 life;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 curve;
};

/* Used by lava_stream_add_point. */
struct LavaStreamAddShot {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 gravity;
    /* 0x3C */ s32 unk_3C;
};

/* In mp_sound_state. Used by mp_movie_mode_enter, sound_bank_load_first_mp and 2 more. */
struct MpSoundStateRecord {
    /* 0x00 */ u8 unk_00[0x43];
    /* 0x43 */ u8 unk_43;
    /* 0x44 */ u8 unk_44[4];
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ u8 unk_50[0x30];
    /* 0x80 */ u8 unk_80[0x10];
    /* 0x90 */ u32 cookie;
    /* 0x94 */ u8 unk_94[0x2c];
    /* 0xC0 */ s32 unk_C0;
    /* 0xC4 */ u8 unk_C4[0xc];
    /* 0xD0 */ u8 unk_D0;
};

/* Used by music_zone_update_mp. */
struct MusicZoneVars {
    /* 0x00 */ s32 track_0;
    /* 0x04 */ s32 track_4;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 argument_C;
    /* 0x10 */ s32 argument_10;
};

/* Used by music_zone_update_mp. */
struct MusicZoneRecord {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ void *pvars;
    /* 0x0C */ u8 unk_0C[0x34];
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ vu0_v4 unk_50;
};

/* Used by reverb_zone_update_mp. */
struct ReverbZoneRecord {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ void *pvars;
    /* 0x0C */ u8 unk_0C[0x34];
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ vu0_v4 unk_50;
};

/* In mp_disc_directory. Used by sound_bank_load_entry_mp and sound_bank_load_first_mp. */
struct MpDiscDirectoryRecord {
    /* 0x0000 */ u8 unk_00[0x79a4 + DISC_TOC_SHIFT];
    /* 0x79A4 */ s32 unk_79A4;
    /* 0x79A8 */ u8 unk_79A8[0x10];
    /* 0x79B8 */ s32 unk_79B8;
};

/* Used by sound_emitter_box_update_mp and sound_emitter_box_falloff_update_mp. */
struct SoundEmitterBoxVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 timer;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 sound;
    /* 0x18 */ s32 unk_18;
};

/* Used by sound_emitter_box_falloff_update_mp and sound_emitter_box_update_mp. */
struct SoundEmitterBoxRecord {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ void *pvars;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x20];
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ vu0_v4 unk_50;
};

/* Used by sound_emitter_grid_update_mp. */
struct SoundEmitterGridVars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[0xc];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 sound_volume_grid_index;
};

/* Used by sound_emitter_grid_update_mp. */
struct SoundEmitterGridRecord {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ void *pvars;
    /* 0x0C */ u8 unk_0C[0x34];
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ vu0_v4 unk_50;
};

/* Used by sound_emitter_inside_box_update_mp. */
struct SoundEmitterInsideVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 timer;
    /* 0x10 */ s32 sound;
};

/* Used by sound_emitter_inside_box_update_mp. */
struct SoundEmitterInsideRecord {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ void *pvars;
    /* 0x0C */ u8 unk_0C[0x34];
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ vu0_v4 unk_50;
};

/* Used by sound_emitter_random_box_update_mp. */
struct SoundEmitterRandomRecord {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ void *pvars;
    /* 0x0C */ f32 radius;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x20];
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ vu0_v4 unk_50;
};

/* Used by sound_emitter_sphere_update_mp. */
struct SoundEmitterSphereVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 timer;
    /* 0x10 */ s32 slot_index;
    /* 0x14 */ s32 unk_14;
};

/* Used by sound_emitter_sphere_update_mp. */
struct SoundEmitterSphereRecord {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ void *pvars;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 unk_10[0x30];
    /* 0x40 */ vu0_v4 unk_40;
};

/* Used by sound_emitter_switchable_box_update_mp. */
struct SoundEmitterSwitchableRecord {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ void *pvars;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x20];
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ vu0_v4 unk_50;
};

/* Used by lava_stream_update. */
struct LavaStreamRecord {
    /* 0x00 */ u8 unk_00[0xb2];
    /* 0xB2 */ s16 uid;
    /* 0xB4 */ u8 unk_B4[0x2];
    /* 0xB6 */ u16 unk_B6;
};

/* Used by reverb_zone_update. */
struct ReverbZoneVars {
    /* 0x00 */ u8 reverb_type;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 feedback;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ s32 depth;
};

/* Used by sound_play_at_object. */
struct SoundPlayAtObjectSound {
    /* 0x000 */ u8 unk_00[0xca];
    /* 0x0CA */ s16 unk_CA;
    /* 0x0CC */ u8 unk_CC[0x34];
    /* 0x100 */ s32 unk_100;
};

/* Used by sound_play_variant. */
struct SoundPlayVariantSound {
    /* 0x00 */ u8 unk_00[0xca];
    /* 0xCA */ s16 unk_CA;
    /* 0xCC */ u8 unk_CC[0x10];
    /* 0xDC */ s32 moby;
};

/* Used by sound_stop_all. */
struct SoundStopAllSlot {
    /* 0x00 */ u8 unk_00[0x48];
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ u8 unk_4C[0x34];
    /* 0x80 */ u8 unk_80[0x40];
    /* 0xC0 */ s32 unk_C0;
    /* 0xC4 */ u8 unk_C4[0xc];
    /* 0xD0 */ u8 unk_D0;
};

/* Used by camera_vehicle_aim, hero_camera_update and 10 more. */
struct MenuReadButtonsRepeatRecord {
    /* 0x000 */ u8 unk_00[0x100];
    /* 0x100 */ f32 unk_100;
    /* 0x104 */ u8 unk_104[0x4];
    /* 0x108 */ f32 stick_x;
    /* 0x10C */ f32 unk_10C;
    /* 0x110 */ u8 unk_110[0x90];
    /* 0x1A0 */ s32 unk_1A0;
    /* 0x1A4 */ s32 unk_1A4;
    /* 0x1A8 */ u8 unk_1A8[0x4];
    /* 0x1AC */ s32 unk_1AC;
    /* 0x1B0 */ s32 unk_1B0;
    /* 0x1B4 */ u8 unk_1B4[0x8];
    /* 0x1BC */ s32 unk_1BC;
    /* 0x1C0 */ s32 held;
    /* 0x1C4 */ s32 pressed;
    /* 0x1C8 */ u8 unk_1C8[0x4];
    /* 0x1CC */ s32 unk_1CC;
    /* 0x1D0 */ u8 unk_1D0[0x4];
    /* 0x1D4 */ s32 unk_1D4;
    /* 0x1D8 */ u8 unk_1D8[0x170];
    /* 0x348 */ s32 unk_348;
};

/* Used by sound_init. */
struct SoundMpSoundState {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
};

/* Used by sound_set_pitch and sound_set_volume. */
struct SoundSetPitchSound {
    /* 0x00 */ u8 unk_00[0xcc];
    /* 0xCC */ s16 volume;
    /* 0xCE */ u8 unk_CE[0xa];
    /* 0xD8 */ s32 pitch;
};

#endif
