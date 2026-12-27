#ifndef PVARS_DAXX_H
#define PVARS_DAXX_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the daxx code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by breakable_spinner_update. */
struct BreakableSpinnerVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 unk_34[0x3c];
    /* 0x70 */ struct ColourPulse pulse;
    /* 0x80 */ s32 leader_id;
    /* 0x84 */ s32 link_id;
    /* 0x88 */ f32 angle;
    /* 0x8C */ s16 timer;
    /* 0x8E */ s16 unk_8E;
};

/* Used by camera_l05_zone_update. */
struct CameraZoneVars {
    /* 0x00 */ s32 group_0;
    /* 0x04 */ s32 group_4;
    /* 0x08 */ s32 group_8;
    /* 0x0C */ s32 group_C;
    /* 0x10 */ s32 cuboid_index;
    /* 0x14 */ void *volume;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 angle;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 angle2;
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u8 unk_32;
    /* 0x33 */ u8 priority;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 map_path_index;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u8 unk_44;
    /* 0x45 */ u8 unk_45;
    /* 0x46 */ u8 unk_46;
    /* 0x47 */ u8 unk_47;
    /* 0x48 */ u8 unk_48;
    /* 0x49 */ u8 unk_49;
};

/* Used by moby_links_init and tether_link_update. */
struct DaxxRopeLinkVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ void *linked_8;
    /* 0x0C */ void *linked_C;
    /* 0x10 */ u8 unk_10;
};

/* Used by floor_button_is_pressed. */
struct FloorButtonIsPressedVars {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 unk_24[0xc];
    /* 0x30 */ s32 level_visited_index;
};

/* Used by four_attachment_moby_update_daxx. */
struct FourAttachmentMobyUpdateDaxxVars {
    /* 0x000 */ u8 unk_00[0x140];
    /* 0x140 */ s32 shrub_group;
};

/* Used by help_zone_update. */
struct HelpZoneVars {
    /* 0x00 */ s32 pvar;
};

/* Used by jet_emitter_spray. */
struct JetEmitterSprayVars {
    /* 0x00 */ s32 unk_00;
};

/* Used by level_voice_triggers_update. */
struct LevelVoiceTriggersVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[8];
    /* 0x10 */ s32 moby_index;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 voice_id_2C;
    /* 0x30 */ s32 voice_id_30;
    /* 0x34 */ s32 voice_id_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
};

/* Used by lobbed_l05_shot_update, lobbed_shot_marker_draw and lobbed_shot_spawn. */
struct LobbedShotVars {
    /* 0x00 */ s32 owner;
    /* 0x04 */ void *target;
    /* 0x08 */ s16 timer;
    /* 0x0A */ u8 unk_0A[2];
    /* 0x0C */ f32 t_per_frame;
    /* 0x10 */ vu0_v4 end_point;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ vu0_v4 bow;
    /* 0x50 */ f32 spin;
    /* 0x54 */ s32 burst_at_end;
    /* 0x58 */ f32 damage;
};

/* Used by moby_group_find_near_point, orbit_boss_beams_trace and 9 more. */
struct OrbitBossVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ u8 unk_70[0xc0];
    /* 0x130 */ struct ColourPulse pulse;
    /* 0x140 */ vu0_v4 target_point;
    /* 0x150 */ u8 unk_150[0x78];
    /* 0x1C8 */ f32 unk_1C8;
    /* 0x1CC */ u8 unk_1CC[0x7c];
    /* 0x248 */ f32 unk_248;
    /* 0x24C */ u8 unk_24C[0x14];
    /* 0x260 */ f32 unk_260;
    /* 0x264 */ f32 unk_264;
    /* 0x268 */ u8 unk_268[8];
    /* 0x270 */ s32 goal;
    /* 0x274 */ f32 turn;
    /* 0x278 */ f32 goal_angle_278;
    /* 0x27C */ f32 goal_angle_27C;
    /* 0x280 */ f32 pos_x;
    /* 0x284 */ f32 target;
    /* 0x288 */ u8 vel[4];
    /* 0x28C */ f32 radius;
    /* 0x290 */ f32 radius2;
    /* 0x294 */ u8 vel2[4];
    /* 0x298 */ f32 angle;
    /* 0x29C */ s32 unk_29C;
    /* 0x2A0 */ u8 unk_2A0[8];
    /* 0x2A8 */ s32 unk_2A8;
    /* 0x2AC */ s32 moby_group_index;
    /* 0x2B0 */ s32 unk_2B0;
    /* 0x2B4 */ s16 timer;
    /* 0x2B6 */ s16 unk_2B6;
    /* 0x2B8 */ u8 phase;
    /* 0x2B9 */ u8 unk_2B9;
    /* 0x2BA */ u8 state;
    /* 0x2BB */ u8 unk_2BB;
    /* 0x2BC */ u8 counter;
    /* 0x2BD */ u8 unk_2BD;
    /* 0x2BE */ u8 unk_2BE;
    /* 0x2BF */ u8 unk_2BF;
    /* 0x2C0 */ u8 unk_2C0;
    /* 0x2C1 */ u8 unk_2C1;
    /* 0x2C2 */ u8 unk_2C2[2];
    /* 0x2C4 */ s32 cuboid_index;
    /* 0x2C8 */ s32 track;
    /* 0x2CC */ s32 argument;
};

/* Used by nodes, teleporting_shooter_face_target and 3 more. */
struct TeleportingShooterVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ u8 unk_40[0x10];
    /* 0x50 */ s32 group;
    /* 0x54 */ s32 map_path_index;
    /* 0x58 */ u8 unk_58[0x48];
    /* 0xA0 */ f32 unk_A0;
    /* 0xA4 */ f32 unk_A4;
    /* 0xA8 */ f32 unk_A8;
    /* 0xAC */ u8 rate[4];
    /* 0xB0 */ f32 unk_B0;
    /* 0xB4 */ f32 unk_B4;
    /* 0xB8 */ f32 unk_B8;
    /* 0xBC */ s16 unk_BC;
    /* 0xBE */ s16 timer;
    /* 0xC0 */ u8 unk_C0[8];
    /* 0xC8 */ u8 counter;
    /* 0xC9 */ u8 unk_C9;
    /* 0xCA */ u8 attached_mask;
    /* 0xCB */ u8 unk_CB;
    /* 0xCC */ u8 unk_CC;
    /* 0xCD */ u8 bone;
    /* 0xCE */ u8 unk_CE;
    /* 0xCF */ u8 unk_CF[1];
    /* 0xD0 */ s32 sound;
};

/* Used by orbit_boss_beams_draw. */
struct OrbitBossBeamsVars {
    /* 0x000 */ u8 unk_00[0x2bb];
    /* 0x2BB */ u8 unk_2BB;
};

/* Used by orbit_boss_death_flash_draw and orbit_boss_death_glow_draw. */
struct OrbitBossDeathVars {
    /* 0x000 */ u8 unk_00[0x298];
    /* 0x298 */ f32 angle;
    /* 0x29C */ f32 progress;
    /* 0x2A0 */ u8 unk_2A0[0x23];
    /* 0x2C3 */ u8 unk_2C3;
};

/* Used by orbit_boss_frame_update_us. */
struct OrbitBossFrameVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[0x27a];
    /* 0x2B0 */ s32 sound;
};

/* Used by orbit_boss_warp_draw. */
struct OrbitBossWarpVars {
    /* 0x000 */ u8 unk_00[0x298];
    /* 0x298 */ f32 warp_texture;
    /* 0x29C */ u8 unk_29C[0x18];
    /* 0x2B4 */ s16 unk_2B4;
    /* 0x2B6 */ s16 unk_2B6;
    /* 0x2B8 */ u8 unk_2B8[1];
    /* 0x2B9 */ u8 unk_2B9;
};

/* Used by scatter_jet_emitter_spray. */
struct ScatterJetEmitterSprayVars {
    /* 0x00 */ s32 unk_00;
};

/* Used by swaying_spinner_update. */
struct SwayingSpinnerVars {
    /* 0x0000 */ u8 unk_00[0x30];
    /* 0x0030 */ u8 unk_30[0x3c];
    /* 0x006C */ s32 unk_6C;
    /* 0x0070 */ vu0_v4 wobble;
    /* 0x0080 */ u8 unk_80[0xb0];
    /* 0x0130 */ struct JointLayer layer;
    /* 0x0170 */ f32 angle;
    /* 0x0174 */ f32 angle2;
    /* 0x0178 */ u8 unk_178[8];
    /* 0x0180 */ long tie_group;
    /* 0x0188 */ s32 moby_group;
    /* 0x018C */ u8 unk_18C[4];
    /* 0x0190 */ u8 links[0x13fa];
    /* 0x158A */ u8 unk_158A;
};

/* Used by teleport_flash_draw. */
struct TeleportFlashVars {
    /* 0x00 */ u8 unk_00[0xbc];
    /* 0xBC */ s16 unk_BC;
    /* 0xBE */ s16 unk_BE;
    /* 0xC0 */ f32 warp_texture;
    /* 0xC4 */ u8 unk_C4[0xa];
    /* 0xCE */ u8 unk_CE;
};

/* Used by teleporting_shooter_is_preferred_target. */
struct TeleportingShooterIsPreferredTargetVars {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ s32 unk_70;
};

/* Used by toppling_piece_burst. */
struct TopplingPieceBurstVars {
    /* 0x00 */ u8 unk_00[0x19];
    /* 0x19 */ u8 unk_19;
};

/* Used by toppling_structure_init. */
struct TopplingStructureVars {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ s8 unk_18;
};

/* Used by triggered_explosive_update. */
struct TriggeredExplosiveVars {
    /* 0x00 */ u8 unk_00[0x6c];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ s32 linked_id;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ u8 class_byte;
};

#endif
