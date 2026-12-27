#ifndef STRUCTS_SHARED_RENDER_RECORDS_H
#define STRUCTS_SHARED_RENDER_RECORDS_H

/* Records that the shared render code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by charge_orb_damage_touching. */
struct ChargeOrbDamageRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[3];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ void *entry;
};

/* Used by charge_orb_spawn_gather_smoke. */
struct ChargeOrbSpawnStillVars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 life;
};

/* Used by charge_orb_spawn_gather_smoke. */
struct ChargeOrbSpawnSmokeVars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 frames;
};

/* Used by func_L39_005FDE40 and func_L39_006005E8. */
struct ClassL39_005fde40Matrix {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u8 unk_04[0x24];
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ u8 unk_2C[4];
    /* 0x30 */ vu0_v4 unk_30;
};

/* Used by gs_textured_rect_add. */
struct GsTexturedRectCornerColours {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
};

/* Used by held_10a5_fire_message_fill. */
struct Held10a5FirePlayer {
    /* 0x0000 */ u8 unk_00[0x1a14];
    /* 0x1A14 */ u8 unk_1A14;
    /* 0x1A15 */ u8 unk_1A15[0x2ad8];
    /* 0x44ED */ u8 unk_44ED;
    /* 0x44EE */ u8 unk_44EE;
};

/* Used by held_10a5_fire_message_fill. */
struct Held10a5FireVelocity {
    /* 0x00 */ vu0_v4 unk_00;
};

/* Used by hydra_arc_strip_draw. */
struct HydraArcStripSmoke {
    /* 0x00 */ u8 unk_00[3];
    /* 0x03 */ u8 flags;
    /* 0x04 */ u8 unk_04[5];
    /* 0x09 */ u8 flags2;
    /* 0x0A */ s16 unk_0A;
};

/* Used by hydra_arc_strip_draw. */
struct HydraArcStripSmokeVars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 unk_0C[0x10];
    /* 0x1C */ f32 unk_1C;
};

/* Used by image_unpacker_set_source_mp. */
struct ImageUnpackerSetRecord {
    /* 0x00 */ s32 state;
    /* 0x04 */ u8 unk_04[8];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
};

/* Used by light_moby_spawn. */
struct LightMobyRecord {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 unk_11;
    /* 0x12 */ u8 unk_12;
    /* 0x13 */ u8 unk_13;
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15;
    /* 0x16 */ u8 unk_16;
    /* 0x17 */ u8 unk_17;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u8 unk_1A;
    /* 0x1B */ u8 unk_1B;
    /* 0x1C */ u8 unk_1C;
    /* 0x1D */ u8 unk_1D;
    /* 0x1E */ u8 unk_1E;
    /* 0x1F */ u8 unk_1F;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ u8 draw_dist;
    /* 0x3D */ u8 unk_3D;
    /* 0x3E */ u8 unk_3E;
    /* 0x3F */ u8 unk_3F;
    /* 0x40 */ u16 unk_40;
    /* 0x42 */ u16 unk_42;
    /* 0x44 */ u16 unk_44;
    /* 0x46 */ u16 unk_46;
    /* 0x48 */ u8 unk_48;
    /* 0x49 */ u8 unk_49;
};

/* Used by refractor_beam_ribbons_draw. */
struct RefractorBeamRibbonsRecord {
    /* 0x00 */ s32 texture;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 mode;
    /* 0x14 */ u8 unk_14[0xc];
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 unk_30;
};

/* Used by suck_vortex_release. */
struct SuckVortexReleaseParticle {
    /* 0x00 */ u8 unk_00[0xa];
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ vu0_v4 unk_30;
};

/* Used by suck_vortex_update. */
struct SuckVortexParticle {
    /* 0x00 */ u8 unk_00[2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[6];
    /* 0x0A */ s16 unk_0A;
};

/* Used by suck_vortex_update. */
struct SuckVortexRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
};

/* Used by suck_vortex_update. */
struct SuckVortexRecord2 {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
};

/* Used by charge_orb_spawn_gather_smoke. */
struct ChargeOrbSpawnGatherSmokeParticle {
    /* 0x00 */ u8 unk_00[0x3];
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[0x6];
    /* 0x0A */ s16 frames;
};

/* Used by charge_orb_spawn_gather_smoke. */
struct ChargeOrbSpawnGatherSmokeRecord {
    /* 0x00 */ u8 unk_00[0x3];
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[0x6];
    /* 0x0A */ s16 life;
};

/* Used by held_10a5_fire_message_fill. */
struct Held10a5FireMessageFillMessage {
    /* 0x00 */ u8 unk_00[0x3];
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[0x4];
    /* 0x08 */ s32 unk_08;
};

/* Used by held_10a5_fire_message_fill. */
struct Held10a5FireMessageFillRecord {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 unk_24[0x2c];
    /* 0x50 */ void *unk_50;
};

/* Used by hydra_arc_strip_draw. */
struct HydraArcStripWeapon {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02[0x6a];
    /* 0x6C */ f32 unk_6C;
};

/* Used by sharpshooter_update. */
struct SharpshooterVars2 {
    /* 0x000 */ u8 unk_00[0x44];
    /* 0x044 */ u8 damage;
    /* 0x045 */ u8 unk_45;
    /* 0x046 */ u8 damage2;
    /* 0x047 */ u8 unk_47[0x18];
    /* 0x05F */ u8 unk_5F;
    /* 0x060 */ u8 unk_60[0x18];
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ u8 unk_7C[0x28];
    /* 0x0A4 */ f32 unk_A4;
    /* 0x0A8 */ u8 unk_A8[0x178];
    /* 0x220 */ vu0_v4 point;
    /* 0x230 */ void *unk_230;
    /* 0x234 */ s16 unk_234;
    /* 0x236 */ u8 unk_236[0x9a];
    /* 0x2D0 */ s32 unk_2D0;
    /* 0x2D4 */ u8 unk_2D4[0x4];
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ u8 unk_2DC[0x4];
    /* 0x2E0 */ s32 unk_2E0;
    /* 0x2E4 */ s32 counter;
    /* 0x2E8 */ u8 unk_2E8[0x8];
    /* 0x2F0 */ vu0_v4 point2;
    /* 0x300 */ vu0_v4 point4;
    /* 0x310 */ vu0_v4 point5;
    /* 0x320 */ u8 unk_320[0x18];
    /* 0x338 */ f32 unk_338;
    /* 0x33C */ u8 unk_33C[0x4];
    /* 0x340 */ s32 unk_340;
    /* 0x344 */ u8 unk_344[0x3c];
    /* 0x380 */ s32 unk_380;
    /* 0x384 */ s32 unk_384;
    /* 0x388 */ u8 unk_388[0x8];
    /* 0x390 */ vu0_v4 point3;
    /* 0x3A0 */ s32 map_path_index;
    /* 0x3A4 */ u8 unk_3A4[0x4];
    /* 0x3A8 */ s32 vel;
    /* 0x3AC */ f32 target;
    /* 0x3B0 */ u8 unk_3B0[0x8];
    /* 0x3B8 */ f32 position_z;
    /* 0x3BC */ u8 unk_3BC[0x4];
    /* 0x3C0 */ s32 unk_3C0;
    /* 0x3C4 */ u8 unk_3C4[0xc];
    /* 0x3D0 */ s16 unk_3D0;
    /* 0x3D2 */ s16 unk_3D2;
    /* 0x3D4 */ s32 id_index;
    /* 0x3D8 */ u8 unk_3D8[0x4];
    /* 0x3DC */ s32 unk_3DC;
};

/* Used by sharpshooter_update. */
struct SharpshooterVars3 {
    /* 0x000 */ u8 unk_00[0x44];
    /* 0x044 */ u8 damage;
    /* 0x045 */ u8 unk_45;
    /* 0x046 */ u8 unk_46;
    /* 0x047 */ u8 unk_47[0x18];
    /* 0x05F */ u8 unk_5F;
    /* 0x060 */ u8 unk_60[0x18];
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ u8 unk_7C[0x28];
    /* 0x0A4 */ f32 unk_A4;
    /* 0x0A8 */ u8 unk_A8[0x178];
    /* 0x220 */ vu0_v4 unk_220;
    /* 0x230 */ void *unk_230;
    /* 0x234 */ s16 unk_234;
    /* 0x236 */ u8 unk_236[0x9a];
    /* 0x2D0 */ s32 unk_2D0;
    /* 0x2D4 */ u8 unk_2D4[0x4];
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ u8 unk_2DC[0x4];
    /* 0x2E0 */ s32 duration;
    /* 0x2E4 */ s32 counter;
    /* 0x2E8 */ u8 unk_2E8[0x8];
    /* 0x2F0 */ vu0_v4 unk_2F0;
    /* 0x300 */ vu0_v4 unk_300;
    /* 0x310 */ vu0_v4 unk_310;
    /* 0x320 */ u8 unk_320[0x18];
    /* 0x338 */ f32 vertical;
    /* 0x33C */ u8 unk_33C[0x4];
    /* 0x340 */ s32 unk_340;
    /* 0x344 */ u8 unk_344[0x3c];
    /* 0x380 */ s32 unk_380;
    /* 0x384 */ s32 unk_384;
    /* 0x388 */ u8 unk_388[0x8];
    /* 0x390 */ vu0_v4 point;
    /* 0x3A0 */ s32 unk_3A0;
    /* 0x3A4 */ u8 unk_3A4[0x4];
    /* 0x3A8 */ s32 unk_3A8;
    /* 0x3AC */ f32 unk_3AC;
    /* 0x3B0 */ u8 unk_3B0[0x8];
    /* 0x3B8 */ f32 position_z;
    /* 0x3BC */ u8 unk_3BC[0x4];
    /* 0x3C0 */ s32 unk_3C0;
    /* 0x3C4 */ u8 unk_3C4[0xc];
    /* 0x3D0 */ s16 unk_3D0;
    /* 0x3D2 */ s16 unk_3D2;
    /* 0x3D4 */ s32 id_index;
    /* 0x3D8 */ u8 unk_3D8[0x4];
    /* 0x3DC */ s32 unk_3DC;
};

/* Used by shield_holds. */
struct ShieldHoldsRatchet {
    /* 0x0000 */ u8 unk_00[0x25c0];
    /* 0x25C0 */ void *body_moby;
    /* 0x25C4 */ s32 state;
    /* 0x25C8 */ u8 unk_25C8[0x4];
    /* 0x25CC */ s32 state_type;
    /* 0x25D0 */ u8 unk_25D0[0x14];
    /* 0x25E4 */ u8 body_kind;
    /* 0x25E5 */ u8 unk_25E5[0x26b];
    /* 0x2850 */ s32 health;
};

/* Used by swingshot_cable_draw. */
struct SwingshotCablePlayer {
    /* 0x0000 */ u8 unk_00[0x23a0];
    /* 0x23A0 */ f32 unk_23A0;
    /* 0x23A4 */ f32 unk_23A4;
};

/* Used by DrawFramebufferRect. */
struct DrawFramebufferRectPacket {
    /* 0x00 */ long unk_00;
    /* 0x08 */ long unk_08;
    /* 0x10 */ long unk_10;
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

/* Used by megaturret_update. */
struct MegaturretRatchet {
    /* 0x0000 */ u8 unk_00[0x25c4];
    /* 0x25C4 */ s32 state;
    /* 0x25C8 */ u8 unk_25C8[0x2f4];
    /* 0x28BC */ s32 aim_fire_delay;
};

/* Used by ninjabot_update. */
struct NinjabotRecord {
    /* 0x000 */ u8 unk_00[0x10];
    /* 0x010 */ vu0_v4 unk_10;
    /* 0x020 */ u8 unk_20[0x960];
    /* 0x980 */ vu0_v4 unk_980;
};

/* Used by sharpshooter_update. */
struct SharpshooterRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
};

/* Used by suck_vortex_update. */
struct SuckVortexPart {
    /* 0x00 */ u8 unk_00[0xa];
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ f32 unk_0C;
};

/* Used by texture_paging_begin. */
struct TexturePagingBeginRecord {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 unk_28[0x1c];
    /* 0x44 */ s32 unk_44;
};

#endif
