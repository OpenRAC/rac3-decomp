#ifndef STRUCTS_HERO_TYPES_H
#define STRUCTS_HERO_TYPES_H

/* Types that several hero files use. */

#include "version.h"
#include "common.h"
#include "vu0.h"
#include "structs/effects_types.h"
#include "structs/globals_hero.h"
#include "structs/globals_save.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x2C];
    /* 0x2C */ f32 unk_2C;
} ClankThrowShot;

typedef struct {
    /* 0x00 */ u8 unk_00[5];
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ u8 unk_06[2];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 unk_0C[0x15];
    /* 0x21 */ u8 unk_21;
    /* 0x22 */ u8 unk_22[6];
    /* 0x28 */ f32 unk_28;
} GiantClankArmLayer;

typedef struct {
    /* 0x00 */ f32 m[16];
} HeroFacingMatrix;

typedef struct {
    /* 0x00 */ f32 v[4];
} HeroFacingVector;

typedef struct {
    /* 0x0000 */ u8 pad0[0x20];
    /* 0x0020 */ f32 m0[4][4];
    /* 0x0060 */ f32 m1[4][4];
    /* 0x00A0 */ u8 pad[0x1966];
    /* 0x1A06 */ u8 mode;
} HeroGravityFrame;

typedef struct {
    /* 0x000 */ u8 pad0[0x80];
    /* 0x080 */ f32 x;
    /* 0x084 */ f32 y;
    /* 0x088 */ u8 unk_88[0x10];
    /* 0x098 */ f32 angle;
    /* 0x09C */ u8 unk_9C[0x2B4];
    /* 0x350 */ f32 z;
    /* 0x354 */ u8 unk_354[0x674];
    /* 0x9C8 */ u16 counter;
} HeroWake;

typedef struct {
    /* 0x0000 */ u8 pad[32];
    /* 0x0020 */ u8 unk_20[64];
    /* 0x0060 */ u8 unk_60[0x19A6];
    /* 0x1A06 */ u8 mode;
} HeroWallGravityView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x1C];
    /* 0x1C */ s32 count;
    /* 0x20 */ u8 unk_20[0x20];
    /* 0x40 */ vu0_v4 normal;
} Hit_3A8;

typedef struct {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[0xD4];
} ItemDef;

typedef struct {
    /* 0x00 */ u8 pad[0xB0];
} JointSpringBytes;

typedef struct {
    /* 0x00 */ u8 pad0[0x60];
} __attribute__((aligned(16))) LoadImage;

typedef struct {
    /* 0x00 */ char pad0[35];
    /* 0x23 */ unsigned char f35;
    /* 0x24 */ char unk_24[8];
    /* 0x2C */ float f44;
    /* 0x30 */ unsigned char f48;
    /* 0x31 */ unsigned char f49;
    /* 0x32 */ unsigned short f50;
    /* 0x34 */ unsigned short f52;
    /* 0x36 */ char unk_36[2];
    /* 0x38 */ long long f56;
    /* 0x3C */ char unk_3C[34];
    /* 0x5E */ unsigned char f98;
    /* 0x5F */ char unk_5F[21];
    /* 0x74 */ int f120;
    /* 0x78 */ unsigned short f124;
    /* 0x7A */ char unk_7A[26];
    /* 0x94 */ int f152;
    /* 0x98 */ char unk_98[14];
    /* 0xA6 */ short f170;
} TrailMoby;

typedef struct {
    /* 0x000 */ char pad0[256];
    /* 0x100 */ int a[4];
    /* 0x110 */ int b[4];
    /* 0x120 */ TrailMoby *c[4];
    /* 0x130 */ float d[4];
    /* 0x140 */ int pad320;
    /* 0x144 */ TrailMoby *src;
    /* 0x148 */ int count;
} MobyTransformTrail;

typedef struct {
    /* 0x00 */ u8 unk_00[0x64];
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ u8 unk_68[4];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ u8 fade[4];
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ s32 unk_7C;
} QuickSelectRing;

typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 effect_;
} QuickSelectSlot;

typedef struct {
    /* 0x00 */ s32 w[11];
} Rec2C;

typedef struct {
    /* 0x00 */ u8 pad0[0x60];
    /* 0x60 */ f32 target_x;
    /* 0x64 */ f32 target_y;
    /* 0x68 */ f32 target_z;
    /* 0x6C */ u8 unk_6C[0x44];
} Spring;

typedef struct {
    /* 0x00 */ f32 v[4];
} Vec4_3A8;

struct Moby;

typedef union {
    u8 b[8];
    u32 w[2];
} AimPitchScrambleBuf;

typedef struct {
    /* 0x00 */ vu0_v4 position;
    /* 0x10 */ f32 pad10;
    /* 0x14 */ f32 pitch;
    /* 0x18 */ f32 yaw;
} CameraPose;

typedef struct {
    u32 unk_00 : 1;
    u32 b1 : 1;
} CarryPinFlags;

typedef struct {
    s32 unk_00;
    s32 moby_index;
    s32 unk_08;
    s32 cuboid_index;
    s32 flag;
    s32 cuboid_index2;
    s32 cuboid_index3;
    s32 unk_1C;
    s32 moby_index2;
    s32 cuboid_index4;
    s32 unk_28;
    s32 moby_index3;
    s32 moby_group;
    s32 cuboid_array_thran_index;
    s32 cuboid_index5;
    s32 unk_3C;
    struct {
        f32 x, y, z;
    } *marker;
    s16 counter;
    s16 counter2;
    s32 cuboid_array_thran_index2;
    s32 moby_index4;
} ClankSectionControllerUpdateView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ u8 *moby;
    /* 0x1C */ s32 surface;
    /* 0x20 */ vu0_v4 pos;
    /* 0x30 */ u8 unk_30[0x10];
    /* 0x40 */ vu0_v4 normal;
} CollisionHit;

typedef struct {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ void (*fn14)(void *);
    /* 0x18 */ u8 unk_18[0x18];
    /* 0x30 */ void (*fn30)(void *);
    /* 0x34 */ void (*fn34)(void *, s32, s32, s32, s32);
} CrankReleasePlayerHeroVtable;

typedef struct {
    /* 0x000 */ u8 pad0[0x18];
    /* 0x018 */ f32 unk_18;
    /* 0x01C */ u8 unk_1C[0x25F];
    /* 0x27B */ u8 unk_27B;
} CrankReleasePlayerView;

typedef struct {
    /* 0x0000 */ u8 pad0[0x14];
    /* 0x0014 */ CrankReleasePlayerHeroVtable *vt;
    /* 0x0018 */ u8 unk_18[0x88];
    /* 0x00A0 */ vu0_v4 pos;
    /* 0x00B0 */ f32 unk_B0;
    /* 0x00B4 */ f32 unk_B4;
    /* 0x00B8 */ f32 angle_x;
    /* 0x00BC */ u8 unk_BC[0x54];
    /* 0x0110 */ f32 unk_110;
    /* 0x0114 */ f32 unk_114;
    /* 0x0118 */ u8 unk_118[0x1D8];
    /* 0x02F0 */ s32 unk_2F0;
    /* 0x02F4 */ u8 unk_2F4[0x15C];
    /* 0x0450 */ s32 unk_450;
    /* 0x0454 */ u8 unk_454[0x16];
    /* 0x046A */ u8 unk_46A;
    /* 0x046B */ u8 unk_46B[0xD];
    /* 0x0478 */ s32 unk_478;
    /* 0x047C */ u8 unk_47C[0x19C];
    /* 0x0618 */ s32 rail_transfer_frames;
    /* 0x061C */ s32 grind_pose;
    /* 0x0620 */ u8 unk_620[0x9B0];
    /* 0x0FD0 */ f32 unk_FD0;
    /* 0x0FD4 */ u8 unk_FD4[0xA10];
    /* 0x19E4 */ u8 unk_19E4;
    /* 0x19E5 */ u8 pad19E5;
    /* 0x19E6 */ u8 unk_19E6;
    /* 0x19E7 */ u8 unk_19E7[0x2D];
    /* 0x1A14 */ u8 unk_1A14;
    /* 0x1A15 */ u8 unk_1A15[0x9A3];
    /* 0x23B8 */ f32 unk_23B8;
    /* 0x23BC */ u8 unk_23BC[0x160];
    /* 0x251C */ s32 unk_251C;
    /* 0x2520 */ u8 unk_2520[4];
    /* 0x2524 */ struct Moby *w;
    /* 0x2528 */ u8 unk_2528[0x8];
    /* 0x2530 */ CrankReleasePlayerView *h;
    /* 0x2534 */ s32 unk_2534;
    /* 0x2538 */ u8 unk_2538[0x10];
    /* 0x2548 */ s32 team;
    /* 0x254C */ s32 seat_state;
} CrankPlayer;

typedef union {
    vu0_v4 v;
    u8 b[8];
    u32 w[2];
} CrankReleasePlayerProtectedValueBuf;

typedef union {
    u8 b[8];
    u32 w[2];
} CrouchJumpDecodeBuf;

typedef struct {
    /* 0x00 */ u8 pad0[0x34];
    /* 0x34 */ s32 (*unk_34)(void *, s32, s32, s32, s32);
} CrouchJumpHeroVtable;

typedef struct {
    /* 0x000 */ u8 pad0[0x1A0];
    /* 0x1A0 */ s32 unk_1A0;
} CrouchJumpPadView;

typedef struct {
    /* 0x00 */ u8 a;
    /* 0x01 */ u8 b;
    /* 0x02 */ u8 enabled;
} Flag;

typedef union {
    f32 f;
    s32 i;
} FloatOrWord;

typedef union {
    f32 f[2];
    s32 i[2];
} FloatOrWordPair;

typedef struct {
    /* 0x000 */ char unk_00[0x1A8];
    /* 0x1A8 */ s32 unk_1A8;
} FloorThranMobyClass;

typedef struct {
    /* 0x0000 */ u8 pad[0x458C + DISC_TOC_SHIFT];
    /* 0x458C */ s32 unk_458C;
    /* 0x4590 */ struct DiscTocGadgets el[0x30];
} GadgetDiscToc;

typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s32 unk_04;
} GadgetPickupUpdateView;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 rotation_z;
    /* 0x14 */ s16 timer;
} GadgetPickupVarsUs;

typedef struct {
    /* 0x00 */ u8 *palette;
    /* 0x04 */ u8 *pixels;
    /* 0x08 */ u8 pad8[0xC];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18[0x34];
    /* 0x4C */ s32 width;
    /* 0x50 */ s32 height;
    /* 0x54 */ u8 unk_54[4];
} GadgetPreloadTextureUploadSource;

typedef union {
    vu0_q q;
    f32 f[4];
} GatlingVec4;

typedef struct {
    /* 0x00 */ f32 v[4];
} __attribute__((aligned(16))) GiantClankWeaponsUpdateView;

typedef struct {
    /* 0x0000 */ GiantClankWeaponsUpdateView unk_00;
    /* 0x0010 */ u8 unk_10[0x70];
    /* 0x0080 */ GiantClankWeaponsUpdateView pos;
    /* 0x0090 */ GiantClankWeaponsUpdateView rot;
    /* 0x00A0 */ u8 unk_A0[0x140];
    /* 0x01E0 */ s16 land_lockout;
    /* 0x01E2 */ s16 melee_idle_frames;
    /* 0x01E4 */ u8 unk_1E4[0x54];
    /* 0x0238 */ s32 look_lockout;
    /* 0x023C */ u8 unk_23C[0x120];
    /* 0x035C */ s32 ground_moby;
    /* 0x0360 */ u8 unk_360[0x1A0];
    /* 0x0500 */ GiantClankWeaponsUpdateView ledge_hang;
    /* 0x0510 */ u8 unk_510[0x6E8];
    /* 0x0BF8 */ struct Moby *own_moby;
    /* 0x0BFC */ u8 unk_BFC[0x824];
    /* 0x1420 */ GiantClankWeaponsUpdateView lockon_strafe_heading_vec;
    /* 0x1430 */ u8 unk_1430[4];
    /* 0x1434 */ s16 lockon_strafing;
    /* 0x1436 */ u8 lockon_strafe_back;
    /* 0x1437 */ u8 lockon_strafe_dir;
    /* 0x1438 */ f32 lockon_strafe_heading;
    /* 0x143C */ u8 unk_143C[0x274];
    /* 0x16B0 */ s32 look_cam_mode;
    /* 0x16B4 */ u8 unk_16B4[0x3CC];
    /* 0x1A80 */ GiantClankArmLayer *unk_1A80;
    /* 0x1A84 */ u8 unk_1A84[0x8];
    /* 0x1A8C */ s32 unk_1A8C;
    /* 0x1A90 */ s32 unk_1A90;
    /* 0x1A94 */ s32 unk_1A94;
    /* 0x1A98 */ s32 charge_shot_timer;
    /* 0x1A9C */ u8 unk_1A9C[0x824];
    /* 0x22C0 */ GiantClankWeaponsUpdateView glow_pos;
    /* 0x22D0 */ u8 unk_22D0[0x2F0];
    /* 0x25C0 */ struct Moby *body_moby;
    /* 0x25C4 */ s32 state;
    /* 0x25C8 */ u8 unk_25C8[0x1C];
    /* 0x25E4 */ u8 body_kind;
    /* 0x25E5 */ u8 unk_25E5[0x13];
    /* 0x25F8 */ s32 pending_item_0;
    /* 0x25FC */ u8 unk_25FC[0x23C];
    /* 0x2838 */ f32 stick_mag;
    /* 0x283C */ u8 unk_283C[0x30];
    /* 0x286C */ u8 *clank_effect;
    /* 0x2870 */ u8 unk_2870[0x18];
    /* 0x2888 */ s16 unk_2888;
    /* 0x288A */ s16 scale_step;
    /* 0x288C */ s16 guise_timer;
    /* 0x288E */ u8 unk_288E[0x1A];
    /* 0x28A8 */ s16 unk_28A8;
    /* 0x28AA */ s16 type;
} GiantClankHeroState;

typedef struct {
    /* 0x00 */ GiantClankWeaponsUpdateView m[4];
} GiantClankRiderUpdateView;

typedef struct {
    /* 0x00 */ vu0_v4 r[3];
} GiantClankShotSpawnView;

typedef union {
    s16 s;
    u16 u;
} SignedOrUnsignedShort;

typedef union {
    f32 f[4];
    s32 i[4];
} Vec4OrWords;

typedef struct {
    /* 0x0000 */ u8 pad0[0x80];
    /* 0x0080 */ vu0_v4 pos;
    /* 0x0090 */ u8 unk_90[0x20];
    /* 0x00B0 */ vu0_v4 unk_B0;
    /* 0x00C0 */ u8 unk_C0[0x1C4];
    /* 0x0284 */ f32 radius;
    /* 0x0288 */ u8 unk_288[0x38];
    /* 0x02C0 */ Vec4OrWords normal;
    /* 0x02D0 */ vu0_v4 water_surface_normal;
    /* 0x02E0 */ vu0_v4 down;
    /* 0x02F0 */ vu0_v4 ground_point;
    /* 0x0300 */ vu0_v4 last_ground;
    /* 0x0310 */ vu0_v4 gravity_dir_override;
    /* 0x0320 */ FloatOrWordPair unk_320;
    /* 0x0328 */ FloatOrWordPair unk_328;
    /* 0x0330 */ FloatOrWordPair unk_330;
    /* 0x0338 */ FloatOrWord unk_338;
    /* 0x033C */ f32 ground_clearance;
    /* 0x0340 */ FloatOrWord unk_340;
    /* 0x0344 */ FloatOrWord unk_344;
    /* 0x0348 */ FloatOrWord unk_348;
    /* 0x034C */ f32 downhill_yaw;
    /* 0x0350 */ f32 water_height;
    /* 0x0354 */ f32 quicksand_height;
    /* 0x0358 */ s32 in_water_frames;
    /* 0x035C */ void *ground_moby;
    /* 0x0360 */ s32 ground_frames;
    /* 0x0364 */ u8 unk_364[6];
    /* 0x036A */ s16 unk_36A;
    /* 0x036C */ SignedOrUnsignedShort unk_36C;
    /* 0x036E */ SignedOrUnsignedShort unk_36E;
    /* 0x0370 */ u8 unk_370[0xFC];
    /* 0x046C */ u8 landed_frames;
    /* 0x046D */ u8 unk_46D[0x783];
    /* 0x0BF0 */ void *last_landed_moby;
    /* 0x0BF4 */ u8 unk_BF4[0x87C];
    /* 0x1470 */ s16 ground_type;
    /* 0x1472 */ u8 unk_1472[0xD];
    /* 0x147F */ u8 ground_sound_class;
    /* 0x1480 */ u8 unk_1480[0x6F0];
    /* 0x1B70 */ s32 unk_1B70;
    /* 0x1B74 */ u8 unk_1B74[0xA4C];
    /* 0x25C0 */ void *moby;
    /* 0x25C4 */ u8 unk_25C4[8];
    /* 0x25CC */ s32 state_type;
    /* 0x25D0 */ u8 unk_25D0[0x24];
    /* 0x25F4 */ u8 mode;
} GroundProbeHero;

typedef struct {
    unsigned a:4;
    unsigned b:6;
    unsigned c:3;
    unsigned rest:19;
    /* 0x10 */ int pad;
    /* 0x14 */ int f8;
    /* 0x18 */ char unk_18[68];
    /* 0x5C */ int f50;
    /* 0x60 */ char f54;
    /* 0x61 */ char f55;
} GuberEventNewType1;

typedef struct {
    /* 0x00 */ u8 pad0[0x34];
    /* 0x34 */ u8 flags;
    /* 0x35 */ u8 unk_35[0x43];
    /* 0x78 */ s32 color;
} HandItemMoby;

typedef struct {
    /* 0x00 */ vu0_q row[3];
} HandOrientationMatrix;

typedef union {
    u8 b[16];
    u32 w[4];
    u16 h[8];
} HandleDecodeBuf;

typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[0xE4];
} HelpWeaponRow;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ u8 frames;
    /* 0x11 */ u8 sound;
    /* 0x12 */ u8 triggers;
    /* 0x13 */ u8 unk_13[0x9];
} HeroAnimSequence;

typedef struct {
    /* 0x00 */ u8 pad0[0x48];
    /* 0x48 */ HeroAnimSequence *anims[1];
} HeroAnimClass;

typedef struct {
    /* 0x00 */ u8 pad0[6];
    /* 0x06 */ u8 unk_06[2];
    /* 0x08 */ f32 unk_08[4];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 keyframe;
    /* 0x22 */ u8 unk_22[2];
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u8 unk_2C[4];
    /* 0x30 */ s16 unk_30;
    /* 0x32 */ u8 unk_32;
    /* 0x33 */ u8 unk_33;
    /* 0x34 */ s32 fading;
    /* 0x38 */ u8 *unk_38[2];
} HeroAnimLayer;

typedef struct {
    /* 0x00 */ u8 pad0[0x40];
    /* 0x40 */ u8 unk_40;
    /* 0x41 */ u8 keyframe;
    /* 0x42 */ u8 unk_42[2];
    /* 0x44 */ f32 unk_44;
} HeroAnimLayerCreateView;

typedef struct {
    /* 0x00 */ u8 *layer;
    /* 0x04 */ s32 keep;
    /* 0x08 */ f32 target;
    /* 0x0C */ f32 out;
} HeroAnimLayerEntry;

typedef struct {
    /* 0x00 */ u8 *anim;
    /* 0x04 */ s32 owner;
    /* 0x08 */ f32 scale;
    /* 0x0C */ s32 padC;
} HeroAnimLayerPlayHeroAnimLayerSlot;

typedef struct {
    /* 0x0000 */ u8 pad0[0x1AB0];
    /* 0x1AB0 */ HeroAnimLayerPlayHeroAnimLayerSlot slots[2];
    /* 0x1AD0 */ u8 unk_1AD0[0xAF0];
    /* 0x25C0 */ u8 *body_moby;
} HeroAnimLayerOwner;

typedef struct {
    /* 0x000 */ char data[0x600];
} HeroGuiseAnimRemapView;

typedef struct {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ HeroAnimClass *cls;
    /* 0x28 */ u8 unk_28[0x18];
    /* 0x40 */ u8 key;
    /* 0x41 */ u8 key_next;
    /* 0x42 */ u8 seq;
    /* 0x43 */ u8 seq_want;
    /* 0x44 */ f32 key_time;
    /* 0x48 */ u8 unk_48[0x10];
    /* 0x58 */ HeroGuiseAnimRemapView *pose_cur;
    /* 0x5C */ s32 pose_next;
    /* 0x60 */ u8 unk_60[0xC];
    /* 0x6C */ u8 slot_last;
    /* 0x6D */ u8 slot;
    /* 0x6E */ u8 triggers;
} HeroAnimMoby;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ u8 unk_10;
} HeroAnimSequenceView;

typedef struct {
    /* 0x00 */ u8 pad0[5];
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ u8 unk_06[2];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 unk_0C[0x17];
    /* 0x23 */ u8 unk_23;
    /* 0x24 */ u8 unk_24[4];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u8 unk_2C[0xC];
    /* 0x38 */ void *unk_38;
    /* 0x3C */ void *unk_3C;
} HeroArmLayer;

typedef struct {
    /* 0x000 */ u8 a[0x600];
    /* 0x600 */ u8 b[0x600];
} HeroArmLayersUpdateHeroArmLayerBuffers;

typedef struct {
    /* 0x00 */ vu0_q r[3];
} HeroArmLayersUpdateView;

typedef union {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} HeroAttackDecodeBuf;

typedef struct {
    /* 0x00 */ u8 pad0[0x34];
    /* 0x34 */ void (*fn34)(void *, s32, s32, s32, s32);
} HeroAttackMethods;

typedef struct {
    /* 0x000 */ u8 pad0[0x1A0];
    /* 0x1A0 */ u32 held;
    /* 0x1A4 */ u32 pressed;
} HeroAttackPad;

typedef struct {
    /* 0x00 */ u16 counter;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
} HeroAttackUseStat;

typedef struct {
    /* 0x0000 */ u8 unk_00[0xA0];
    /* 0x00A0 */ u8 unk_A0[0x18];
    /* 0x00B8 */ f32 unk_B8;
    /* 0x00BC */ u8 unk_BC[0x64];
    /* 0x0120 */ u8 unk_120[0x40];
    /* 0x0160 */ u8 unk_160[0x17E];
    /* 0x02DE */ s16 air_frames;
    /* 0x02E0 */ u8 unk_2E0[0x10];
    /* 0x02F0 */ s32 state_timer;
    /* 0x02F4 */ u8 unk_2F4[0x175];
    /* 0x0469 */ u8 unk_469;
    /* 0x046A */ u8 unk_46A[0x1A6];
    /* 0x0610 */ f32 anim_speed;
    /* 0x0614 */ u8 unk_614[8];
    /* 0x061C */ s32 anim_changing;
    /* 0x0620 */ u8 unk_620[8];
    /* 0x0628 */ f32 anim_frame;
    /* 0x062C */ u8 unk_62C[0x984];
    /* 0x0FB0 */ f32 target_speed;
    /* 0x0FB4 */ u8 unk_FB4[0xC];
    /* 0x0FC0 */ vu0_q move_dir;
    /* 0x0FD0 */ f32 move_yaw;
    /* 0x0FD4 */ u8 unk_FD4[0x6C];
    /* 0x1040 */ vu0_q attack_dir;
    /* 0x1050 */ u8 unk_1050[0x14];
    /* 0x1064 */ u8 *unk_1064;
    /* 0x1068 */ s32 heading_locked;
    /* 0x106C */ f32 attack_target_yaw;
    /* 0x1070 */ u8 unk_1070[4];
    /* 0x1074 */ f32 attack_speed_scale;
    /* 0x1078 */ u8 unk_1078[4];
    /* 0x107C */ s16 attack_record;
    /* 0x107E */ u8 unk_107E[0x988];
    /* 0x1A06 */ u8 gravity_mode;
} HeroAttackView;

typedef struct {
    /* 0x0000 */ u8 pad0[0x614];
    /* 0x0614 */ f32 anim_key_rate;
    /* 0x0618 */ u8 unk_618[8];
    /* 0x0620 */ s32 anim_blend_curve;
    /* 0x0624 */ u8 unk_624[0x11C];
    /* 0x0740 */ HeroAnimLayer *objA[2];
    /* 0x0748 */ HeroAnimLayer *objB[2];
    /* 0x0750 */ u8 unk_750[4];
    /* 0x0754 */ s32 unk_754;
    /* 0x0758 */ u8 unk_758[0x5EC];
    /* 0x0D44 */ f32 unk_D44;
    /* 0x0D48 */ u8 unk_D48[0x3C];
    /* 0x0D84 */ f32 unk_D84;
    /* 0x0D88 */ f32 unk_D88;
    /* 0x0D8C */ u8 unk_D8C[0x68];
    /* 0x0DF4 */ f32 unk_DF4;
    /* 0x0DF8 */ u8 unk_DF8[0x3C];
    /* 0x0E34 */ f32 unk_E34;
    /* 0x0E38 */ f32 unk_E38;
    /* 0x0E3C */ u8 unk_E3C[0x16E8];
    /* 0x2524 */ HeroAnimLayerCreateView *pl;
    /* 0x2528 */ u8 unk_2528[0x7D8];
    /* 0x2D00 */ u8 buf[4][0x400];
} HeroBodyLayersState;

typedef union {
    u8 b[8];
    u32 w[2];
} HeroCameraUpdateView;

typedef struct {
    /* 0x00 */ u8 player_index;
    /* 0x01 */ u8 state;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 unk_1C[0x14];
} HeroChangeStateHeroStatePacket;

typedef union {
    u8 b[0x2A00];
    s16 h[0x1500];
    u16 uh[0x1500];
    s32 i[0xA80];
    u32 u[0xA80];
    f32 f[0xA80];
    u8 *ptr[0xA80];
    vu0_q q[0x2A0];
} HeroChangeStateHolostarClankHero;

typedef union {
    u8 b[8];
    u32 w[2];
    u16 h[4];
    f32 f[2];
} HeroChangeStateProtectedValueBuf;

typedef struct {
    /* 0x000 */ u8 pad0[0x5E4];
    /* 0x5E4 */ f32 f5e4;
    /* 0x5E8 */ u8 unk_5E8[0x3C];
    /* 0x624 */ f32 unk_624;
    /* 0x628 */ f32 unk_628;
    /* 0x62C */ u8 unk_62C[0x68];
    /* 0x694 */ f32 unk_694;
    /* 0x698 */ u8 unk_698[0x3C];
    /* 0x6D4 */ f32 f6d4;
    /* 0x6D8 */ f32 f6d8;
} HeroClavicleSprings;

typedef struct {
    /* 0x0000 */ char pad0[0xA0];
    /* 0x00A0 */ vu0_q cur;
    /* 0x00B0 */ char unk_B0[0x1D10];
    /* 0x1DC0 */ vu0_q hist[32];
    /* 0x1FC0 */ char unk_1FC0[0x388];
    /* 0x2348 */ s32 pos;
    /* 0x234C */ s32 count;
} HeroCollisionPassView;

typedef union {
    u8 b[8];
    u32 w[2];
} HeroCollisionSizeUpdateView;

typedef struct {
    /* 0x0000 */ u8 pad0[0x1B8];
    /* 0x01B8 */ s32 timer;
    /* 0x01BC */ u8 unk_1BC[0x1044];
    /* 0x1200 */ u8 *attachment;
    /* 0x1204 */ u8 unk_1204[0x24];
    /* 0x1228 */ s32 weapon;
    /* 0x122C */ u8 unk_122C[0x1394];
    /* 0x25C0 */ u8 *moby;
    /* 0x25C4 */ s32 state;
    /* 0x25C8 */ u8 unk_25C8[0x250];
    /* 0x2818 */ unsigned long saved_color;
    /* 0x2820 */ s32 flashing;
} HeroDamageFlash;

typedef struct {
    /* 0x00 */ u8 pad0[0x40];
    /* 0x40 */ Vec4f angles;
    /* 0x50 */ Vec4f rates;
    /* 0x60 */ f32 target_x;
    /* 0x64 */ f32 target_y;
    /* 0x68 */ f32 target_z;
    /* 0x6C */ u8 unk_6C[0x38];
    /* 0xA4 */ f32 gain;
    /* 0xA8 */ f32 damping;
    /* 0xAC */ f32 one;
} JointSpring;

typedef struct {
    /* 0x000 */ JointSpring root;
    /* 0x0B0 */ JointSpring waist;
    /* 0x160 */ JointSpring others[6];
    /* 0x580 */ JointSpring other_clavicle;
    /* 0x630 */ JointSpring gun_clavicle;
} HeroDamageFlashSprings;

typedef struct {
    /* 0x00 */ s8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 player_index;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05[3];
    /* 0x08 */ s32 killer_uid;
} HeroDeathMessage;

typedef union {
    vu0_q move_vector;
    u8 b[8];
    u32 w[2];
} HeroDecayMomentumHeroValueDecodeBuffer;

typedef struct {
    /* 0x0000 */ u8 pad0[0x80];
    /* 0x0080 */ f32 origin[4];
    /* 0x0090 */ u8 unk_90[0x80];
    /* 0x0110 */ f32 velocity[4];
    /* 0x0120 */ u8 unk_120[0x1D0];
    /* 0x02F0 */ f32 point[4];
    /* 0x0300 */ u8 unk_300[0x3C];
    /* 0x033C */ f32 distance;
    /* 0x0340 */ u8 unk_340[0x14];
    /* 0x0354 */ f32 height;
    /* 0x0358 */ u8 unk_358[0x1148];
    /* 0x14A0 */ f32 direction[4];
    /* 0x14B0 */ u8 unk_14B0[0x60];
    /* 0x1510 */ GatlingVec4 transformed;
    /* 0x1520 */ GatlingVec4 position;
    /* 0x1530 */ u8 unk_1530[0x10];
    /* 0x1540 */ Vec4 rotation;
    /* 0x1550 */ u8 unk_1550[0x50];
    /* 0x15A0 */ f32 angle;
    /* 0x15A4 */ u8 unk_15A4[0x5C];
    /* 0x1600 */ f32 offset;
    /* 0x1604 */ u8 unk_1604[0xAC];
    /* 0x16B0 */ s32 mode;
    /* 0x16B4 */ u8 unk_16B4[0x18];
    /* 0x16CC */ f32 scale;
    /* 0x16D0 */ u8 unk_16D0[0xC];
    /* 0x16DC */ s32 blocked;
    /* 0x16E0 */ u8 unk_16E0[0xEE4];
    /* 0x25C4 */ s32 state;
    /* 0x25C8 */ u8 unk_25C8[0x4];
    /* 0x25CC */ s32 state_type;
    /* 0x25D0 */ u8 unk_25D0[0x14];
    /* 0x25E4 */ u8 character;
} HeroEyeView;

typedef struct {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ f32 weight;
    /* 0x0C */ u8 unk_0C[0x2C];
    /* 0x38 */ u8 *first;
    /* 0x3C */ u8 *second;
} HeroFindRailHeroFireLayer;

typedef struct {
    /* 0x00 */ vu0_q pos;
    /* 0x10 */ vu0_q rot;
    /* 0x20 */ u8 *moby[3];
    /* 0x2C */ u8 *pack;
    /* 0x30 */ u8 unk_30[0xA];
    /* 0x3A */ u8 thrown;
    /* 0x3B */ u8 unk_3B[0xD];
    /* 0x48 */ s32 item;
    /* 0x4C */ u8 unk_4C[0x4];
} HeroPlaceItemMobysView;

typedef struct {
    /* 0x0000 */ u8 unk_00[0x80];
    /* 0x0080 */ vu0_q unk_80;
    /* 0x0090 */ vu0_q unk_90;
    /* 0x00A0 */ u8 unk_A0[0xB90];
    /* 0x0C30 */ struct HeroAttachMats joint[16];
    /* 0x1030 */ u8 unk_1030[0x1B0];
    /* 0x11E0 */ HeroPlaceItemMobysView slot[7];
    /* 0x1410 */ u8 unk_1410[0xEB0];
    /* 0x22C0 */ vu0_q unk_22C0;
    /* 0x22D0 */ u8 unk_22D0[0x2F0];
    /* 0x25C0 */ u8 *moby;
} HeroFindRailView;

typedef union {
    u32 w[2];
    u8 b[8];
} HeroFireAnimStartView;

typedef struct {
    /* 0x0000 */ u8 pad0[0xE78];
    /* 0x0E78 */ s32 slots[2];
    /* 0x0E80 */ s32 padE80;
    /* 0x0E84 */ s32 cancel;
    /* 0x0E88 */ u8 unk_E88[0x2F8];
    /* 0x1180 */ s32 idleTimer;
    /* 0x1184 */ u8 unk_1184[0x41C];
    /* 0x15A0 */ f32 stick;
    /* 0x15A4 */ u8 unk_15A4[0x101C];
    /* 0x25C0 */ s32 moby;
    /* 0x25C4 */ s32 pad25C4;
    /* 0x25C8 */ s32 pad25C8;
    /* 0x25CC */ s32 controlMode;
    /* 0x25D0 */ u8 unk_25D0[0x19];
    /* 0x25E9 */ u8 active;
    /* 0x25EA */ u8 pad25EA;
    /* 0x25EB */ u8 flags;
    /* 0x25EC */ u8 dual;
    /* 0x25ED */ u8 unk_25ED[0x243];
    /* 0x2830 */ s32 animation;
    /* 0x2834 */ s32 item;
    /* 0x2838 */ u8 unk_2838[0x3C];
    /* 0x2874 */ s16 suppressed;
} HeroFireAnimState;

typedef struct {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ f32 unk_08;
} HeroFireLayer;

typedef struct {
    /* 0x0000 */ u8 pad0[0xE78];
    /* 0x0E78 */ u8 *objects[2];
    /* 0x0E80 */ u32 padp;
    /* 0x0E84 */ u32 pending;
    /* 0x0E88 */ u8 unk_E88[0x1738];
    /* 0x25C0 */ void *resource;
    /* 0x25C4 */ u8 unk_25C4[0x20];
    /* 0x25E4 */ u8 disabled;
    /* 0x25E5 */ u8 pad3[4];
    /* 0x25E9 */ u8 enabled;
    /* 0x25EA */ u8 pad4;
    /* 0x25EB */ u8 active;
    /* 0x25EC */ u8 mode;
} HeroFireResumeState;

typedef struct {
    /* 0x0000 */ u8 pad0[0x474];
    /* 0x0474 */ s32 unk_474;
    /* 0x0478 */ s32 item_in_hand;
    /* 0x047C */ u8 unk_47C[0x2CC];
    /* 0x0748 */ HeroFireLayer *unk_748[2];
    /* 0x0750 */ s32 unk_750;
    /* 0x0754 */ s32 fire_layers_fade;
    /* 0x0758 */ u8 unk_758[0x948];
    /* 0x10A0 */ s32 idle_look_timer;
    /* 0x10A4 */ u8 unk_10A4[0x942];
    /* 0x19E6 */ u8 unk_19E6;
    /* 0x19E7 */ u8 unk_19E7[0x1E];
    /* 0x1A05 */ u8 unk_1A05;
    /* 0x1A06 */ u8 pad1A06;
    /* 0x1A07 */ u8 firing;
    /* 0x1A08 */ u8 wading;
    /* 0x1A09 */ u8 unk_1A09[0xE];
    /* 0x1A17 */ u8 unk_1A17;
    /* 0x1A18 */ u8 unk_1A18[0xA30];
    /* 0x2448 */ s32 unk_2448;
    /* 0x244C */ s32 unk_244C;
    /* 0x2450 */ u8 unk_2450[0xAD];
    /* 0x24FD */ u8 unk_24FD;
    /* 0x24FE */ u8 unk_24FE[0x26];
    /* 0x2524 */ s32 body_moby;
    /* 0x2528 */ u8 unk_2528[0x58];
    /* 0x2580 */ u8 unk_2580[1];
} HeroFireStartState;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_q unk_10;
    /* 0x20 */ u8 unk_20[3];
    /* 0x23 */ u8 unk_23;
    /* 0x24 */ u8 unk_24[0xC];
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u16 unk_32;
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0xBA];
    /* 0xF0 */ vu0_q unk_F0;
} HeroFloatEffectMoby;

typedef struct {
    /* 0x0000 */ u8 unk_00[0xA0];
    /* 0x00A0 */ vu0_q unk_A0;
    /* 0x00B0 */ vu0_q unk_B0;
    /* 0x00C0 */ u8 unk_C0[0x60];
    /* 0x0120 */ u8 velocity[8];
    /* 0x0128 */ s32 unk_128;
    /* 0x012C */ u8 unk_12C[0x12C8];
    /* 0x13F4 */ HeroFloatEffectMoby *obj;
    /* 0x13F8 */ u8 unk_13F8[0x112C];
    /* 0x2524 */ HeroFloatEffectMoby *src;
} HeroFloatStateView;

typedef struct {
    /* 0x000 */ char unk_00[0x1A8];
    /* 0x1A8 */ s32 unk_1A8;
} HeroFloorMaterialFloranaView;

typedef struct {
    /* 0x0000 */ u8 unk_00[0x80];
    /* 0x0080 */ vu0_v4 pos;
    /* 0x0090 */ vu0_v4 rot;
    /* 0x00A0 */ u8 unk_A0[0x70];
    /* 0x0110 */ vu0_v4 vel;
    /* 0x0120 */ u8 unk_120[0x58];
    /* 0x0178 */ f32 forward_speed;
    /* 0x017C */ u8 unk_17C[0x18C];
    /* 0x0308 */ f32 unk_308;
    /* 0x030C */ u8 unk_30C[0x2C];
    /* 0x0338 */ f32 ground_z;
    /* 0x033C */ f32 ground_clearance;
    /* 0x0340 */ u8 unk_340[0x1C0];
    /* 0x0500 */ vu0_v4 ledge_hang;
    /* 0x0510 */ u8 unk_510[0x518];
    /* 0x0A28 */ s32 grapple_target_in_sight;
    /* 0x0A2C */ u8 unk_A2C[0x32];
    /* 0x0A5E */ s16 swing_target_in_sight;
    /* 0x0A60 */ u8 unk_A60[0x64];
    /* 0x0AC4 */ s32 unk_AC4;
    /* 0x0AC8 */ u8 unk_AC8[0x760];
    /* 0x1228 */ s32 unk_1228;
    /* 0x122C */ u8 unk_122C[0x24A];
    /* 0x1476 */ u8 in_puddle;
    /* 0x1477 */ u8 on_material_1;
    /* 0x1478 */ u8 on_material_3;
    /* 0x1479 */ u8 unk_1479[0x4];
    /* 0x147D */ u8 unk_147D;
    /* 0x147E */ u8 unk_147E;
    /* 0x147F */ u8 unk_147F[0xF51];
    /* 0x23D0 */ s16 draw_queue_count;
    /* 0x23D2 */ s16 glow_draw_queued;
    /* 0x23D4 */ u8 unk_23D4[0x1EC];
    /* 0x25C0 */ s32 unk_25C0;
    /* 0x25C4 */ s32 state;
    /* 0x25C8 */ u8 unk_25C8[0x1C];
    /* 0x25E4 */ u8 body_kind;
    /* 0x25E5 */ u8 look_cam_ready;
    /* 0x25E6 */ u8 unk_25E6[0x1];
    /* 0x25E7 */ u8 was_flag;
    /* 0x25E8 */ u8 item_select_blocked;
    /* 0x25E9 */ u8 unk_25E9[0x7];
    /* 0x25F0 */ u8 no_hold;
    /* 0x25F1 */ u8 unk_25F1[0x21B];
    /* 0x280C */ s32 camera_request;
} HeroFrameState;

typedef struct {
    /* 0x0000 */ u8 unk_00[0x12F8];
    /* 0x12F8 */ f32 unk_12F8;
    /* 0x12FC */ u8 unk_12FC[0x38];
    /* 0x1334 */ f32 unk_1334;
    /* 0x1338 */ f32 unk_1338;
    /* 0x133C */ u8 unk_133C[0x11C];
    /* 0x1458 */ f32 unk_1458;
    /* 0x145C */ u8 unk_145C[0x38];
    /* 0x1494 */ f32 unk_1494;
    /* 0x1498 */ f32 unk_1498;
} HeroFrameUpdateView;

typedef union {
    u8 b[8];
    u32 w[2];
} HeroGaitDecodeBuffer;

typedef struct {
    /* 0x0000 */ u8 unk_00[0x20E];
    /* 0x020E */ s16 fade;
    /* 0x0210 */ u8 unk_210[0xF5C];
    /* 0x116C */ s16 timer;
    /* 0x116E */ s16 flash;
    /* 0x1170 */ u8 unk_1170[0x184];
    /* 0x12F4 */ struct Moby *other;
    /* 0x12F8 */ u8 unk_12F8[0x12C8];
    /* 0x25C0 */ struct Moby *moby;
    /* 0x25C4 */ s32 state;
    /* 0x25C8 */ u8 unk_25C8[0x1C];
    /* 0x25E4 */ u8 critter;
    /* 0x25E5 */ u8 unk_25E5[0x29F];
    /* 0x2884 */ s16 pack_moves_locked;
} HeroGlowColorState;

typedef struct {
    /* 0x0000 */ u8 pad0[0x80];
    /* 0x0080 */ vu0_q pos;
    /* 0x0090 */ vu0_q rot;
    /* 0x00A0 */ u8 unk_A0[0x1984];
    /* 0x1A24 */ u8 *effect;
    /* 0x1A28 */ f32 phase;
    /* 0x1A2C */ u8 unk_1A2C[0x894];
    /* 0x22C0 */ vu0_q joint;
    /* 0x22D0 */ u8 unk_22D0[0x2F0];
    /* 0x25C0 */ u8 *moby;
    /* 0x25C4 */ u8 unk_25C4[0x2E4];
    /* 0x28A8 */ s16 timer;
    /* 0x28AA */ s16 type;
    /* 0x28AC */ s32 color;
} HeroGlowEffectState;

typedef struct {
    /* 0x0000 */ u8 pad[0x20E];
    /* 0x020E */ s16 mode;
    /* 0x0210 */ u8 unk_210[0x1818];
    /* 0x1A28 */ f32 phase;
} HeroGlowPhase;

typedef struct {
    /* 0x0000 */ u8 pad[8944];
    /* 0x22F0 */ vu0_q q[8];
    /* 0x2370 */ s32 i[8];
    /* 0x2390 */ f32 a[8];
    /* 0x23B0 */ f32 b[8];
    /* 0x23D0 */ s16 count;
} HeroGlowQueue;

typedef struct {
    /* 0x00 */ f32 v[4];
} HeroGroundMoveVec4f;

typedef struct {
    /* 0x0000 */ u8 pad0[0x80];
    /* 0x0080 */ f32 x;
    /* 0x0084 */ f32 y;
    /* 0x0088 */ u8 unk_88[0x8];
    /* 0x0090 */ vu0_q rot;
    /* 0x00A0 */ u8 unk_A0[0x54C];
    /* 0x05EC */ f32 yaw;
    /* 0x05F0 */ f32 pitch;
    /* 0x05F4 */ u8 unk_5F4[0x4C];
    /* 0x0640 */ f32 target_yaw;
    /* 0x0644 */ u8 unk_644[0x4];
    /* 0x0648 */ u8 *target;
    /* 0x064C */ u8 unk_64C[0x74];
    /* 0x06C0 */ vu0_q gun_matrix[3];
    /* 0x06F0 */ vu0_q gun_pos;
    /* 0x0700 */ vu0_q gun_rot;
    /* 0x0710 */ u8 unk_710[0x768];
    /* 0x0E78 */ u8 *hands[2];
    /* 0x0E80 */ u8 unk_E80[0x4];
    /* 0x0E84 */ s32 holster;
    /* 0x0E88 */ u8 unk_E88[0x5AC];
    /* 0x1434 */ s16 lock;
    /* 0x1436 */ u8 unk_1436[0x27A];
    /* 0x16B0 */ s32 camera_mode;
    /* 0x16B4 */ u8 unk_16B4[0xF0C];
    /* 0x25C0 */ void *moby;
    /* 0x25C4 */ u8 unk_25C4[0x8];
    /* 0x25CC */ s32 mode;
    /* 0x25D0 */ u8 unk_25D0[0x19];
    /* 0x25E9 */ u8 active;
    /* 0x25EA */ u8 unk_25EA[0x1];
    /* 0x25EB */ u8 flags;
    /* 0x25EC */ u8 unk_25EC[0x8];
    /* 0x25F4 */ u8 first_person;
    /* 0x25F5 */ u8 unk_25F5[0x23B];
    /* 0x2830 */ s32 anim;
    /* 0x2834 */ s32 item;
} HeroGunState;

typedef struct {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01[7];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[0x5];
    /* 0x11 */ u8 unk_11;
    /* 0x12 */ u8 unk_12[0x6];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 unk_24[0x2C];
} HeroHandSlot;

typedef struct {
    /* 0x0000 */ u8 pad0[0x2F0];
    /* 0x02F0 */ s32 unk_2F0;
    /* 0x02F4 */ u8 unk_2F4[0x2C];
    /* 0x0320 */ s16 unk_320;
    /* 0x0322 */ u8 unk_322[0x6];
    /* 0x0328 */ f32 unk_328;
    /* 0x032C */ u8 unk_32C[0x12C];
    /* 0x0458 */ HeroHandSlot ent[1];
    /* 0x04A8 */ u8 unk_4A8[0x180];
    /* 0x0628 */ f32 unk_628;
    /* 0x062C */ u8 unk_62C[0xEB8];
    /* 0x14E4 */ s32 unk_14E4;
    /* 0x14E8 */ u8 unk_14E8[0x54];
    /* 0x153C */ u8 unk_153C;
    /* 0x153D */ u8 unk_153D[0x4A7];
    /* 0x19E4 */ u8 unk_19E4;
    /* 0x19E5 */ u8 pad19E5;
    /* 0x19E6 */ u8 unk_19E6;
    /* 0x19E7 */ u8 unk_19E7[0x20];
    /* 0x1A07 */ u8 unk_1A07;
    /* 0x1A08 */ unsigned long unk_1A08;
    /* 0x1A10 */ u8 unk_1A10[0x30];
    /* 0x1A40 */ u8 queue;
    /* 0x1A41 */ u8 pad1A41;
    /* 0x1A42 */ u8 unk_1A42[1];
    /* 0x1A43 */ u8 unk_1A43[0xA45];
    /* 0x2488 */ s16 unk_2488;
    /* 0x248A */ u8 unk_248A[0xAA];
    /* 0x2534 */ void *unk_2534;
} HeroHandFire;

typedef struct {
    /* 0x0000 */ u8 pad0[0x2040];
    /* 0x2040 */ HandOrientationMatrix ring[16];
} HeroHandHistoryView;

typedef struct {
    /* 0x000 */ Spring root;
    /* 0x0B0 */ Spring waist;
    /* 0x160 */ Spring chest;
    /* 0x210 */ Spring neck;
} HeroHeadLookSprings;

typedef union {
    vu0_q height;
    struct {
        f32 x;
        f32 y;
        f32 z;
        f32 w;
    } v;
} HeroHeadLookView;

typedef union {
    u8 b[8];
    u32 w[2];
    u16 h[4];
    f32 f[2];
} HeroHealthDecodeBuf;

typedef struct {
    /* 0x00 */ u8 pad0[0x44];
    /* 0x44 */ f32 unk_44;
} HeroHealthRecord;

typedef struct {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ HeroHealthRecord *unk_04;
} HeroHealthLink;

typedef union {
    u8 b[8];
    u32 w[2];
} HeroHeightDecodeBuffer;

typedef struct {
    /* 0x00 */ u8 pad0[6];
    /* 0x06 */ u8 flags[2];
    /* 0x08 */ f32 opacity;
    /* 0x0C */ u8 unk_0C[12];
    /* 0x18 */ u8 *icon;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ u8 ids[2];
    /* 0x22 */ u8 modes[2];
    /* 0x24 */ f32 progress;
    /* 0x28 */ f32 scale;
    /* 0x2C */ f32 speed;
    /* 0x30 */ s16 transition;
    /* 0x32 */ u8 active;
    /* 0x33 */ u8 fading;
    /* 0x34 */ s32 destroy;
    /* 0x38 */ u8 *buffers[2];
} HeroHoldLayer;

typedef struct {
    /* 0x00 */ u8 pad0[0x40];
    /* 0x40 */ u8 ids[2];
    /* 0x42 */ u8 modes[2];
    /* 0x44 */ f32 progress;
} HeroLayerSourceMoby;

typedef struct {
    /* 0x0000 */ u8 pad0[0xC0C];
    /* 0x0C0C */ s32 anim_changing;
    /* 0x0C10 */ u8 unk_C10[0x260];
    /* 0x0E70 */ HeroHoldLayer *slots[2];
    /* 0x0E78 */ s32 fire_layers;
    /* 0x0E7C */ u8 unk_E7C[8];
    /* 0x0E84 */ s32 fire_layers_fade;
    /* 0x0E88 */ u8 unk_E88[0x1738];
    /* 0x25C0 */ HeroLayerSourceMoby *body_moby;
    /* 0x25C4 */ u8 unk_25C4[0x28];
    /* 0x25EC */ u8 hold_type;
    /* 0x25ED */ u8 unk_25ED[3];
    /* 0x25F0 */ u8 no_hold;
} HeroHoldLayerState;

typedef struct {
    /* 0x000 */ JointSpring root;
    /* 0x0B0 */ JointSpring waist;
    /* 0x160 */ JointSpring chest;
    /* 0x210 */ JointSpring neck;
    /* 0x2C0 */ JointSpring others[13];
    /* 0xBB0 */ JointSpring head;
    /* 0xC60 */ JointSpring clank;
} HeroIdleGlanceHeroJointSprings;

typedef struct {
    /* 0x00 */ u8 pad0[0x30];
    /* 0x30 */ u8 wrench_out;
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u8 unk_32[0xE];
    /* 0x40 */ s16 unk_40;
    /* 0x42 */ u8 unk_42[0xA];
    /* 0x4C */ s16 unk_4C;
} HeroItemSwitchView;

typedef struct {
    /* 0x0000 */ u8 pad0[0x80];
    /* 0x0080 */ vu0_q pos;
    /* 0x0090 */ vu0_q rot;
    /* 0x00A0 */ u8 unk_A0[0x1980];
    /* 0x1A20 */ u8 *effect;
    /* 0x1A24 */ u8 unk_1A24[0xB9C];
    /* 0x25C0 */ u8 *moby;
    /* 0x25C4 */ s32 state;
} HeroJoint5AttachmentState;

typedef struct {
    /* 0x000 */ u8 pad[0x320];
    /* 0x320 */ f32 outx;
    /* 0x324 */ f32 outy;
    /* 0x328 */ u8 unk_328[0x44];
    /* 0x36C */ f32 time0;
    /* 0x370 */ u8 unk_370[0x60];
    /* 0x3D0 */ f32 outx1;
    /* 0x3D4 */ f32 outy1;
    /* 0x3D8 */ u8 unk_3D8[0x44];
    /* 0x41C */ f32 time1;
    /* 0x420 */ u8 unk_420[0x60];
    /* 0x480 */ f32 target0;
    /* 0x484 */ u8 unk_484[0xAC];
    /* 0x530 */ f32 target1;
} HeroJointAndPointEffectsHeroJointSprings;

typedef struct {
    /* 0x000 */ JointSpring root;
    /* 0x0B0 */ JointSpring waist;
    /* 0x160 */ JointSpring chest;
    /* 0x210 */ JointSpring neck;
    /* 0x2C0 */ JointSpring legs[4];
    /* 0x580 */ JointSpring other_clavicle;
    /* 0x630 */ JointSpring gun_clavicle;
    /* 0x6E0 */ JointSpring elbow;
    /* 0x790 */ JointSpring spring11;
    /* 0x840 */ JointSpring eyes;
    /* 0x8F0 */ JointSpring tail[4];
} HeroJointSprings;

typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04[3];
    /* 0x10 */ f32 unk_10[2];
    /* 0x18 */ s32 unk_18[2];
} HeroL39UpdateStateMpHeroStateTuning;

typedef struct {
    /* 0x0000 */ u8 unk_00[0xA0];
    /* 0x00A0 */ u8 unk_A0[0x1974];
    /* 0x1A14 */ u8 unk_1A14;
    /* 0x1A15 */ u8 unk_1A15[0xAB4];
    /* 0x24C9 */ u8 unk_24C9;
    /* 0x24CA */ u8 unk_24CA[0x7E];
    /* 0x2548 */ s32 unk_2548;
} HeroL39UpdateStateView;

typedef struct {
    /* 0x00 */ vu0_v4 hang_pos;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 pad20[4];
    /* 0x24 */ f32 angle;
    /* 0x28 */ s32 found;
    /* 0x2C */ u8 unk_2C[8];
    /* 0x34 */ s32 flags;
    /* 0x38 */ void *moby;
} HeroLedgeGrab;

typedef struct {
    /* 0x00 */ vu0_v4 hang_pos;
    /* 0x10 */ vu0_v4 edge_pos;
    /* 0x20 */ u8 pad20[4];
    /* 0x24 */ f32 angle;
    /* 0x28 */ s32 found;
    /* 0x2C */ u8 unk_2C[8];
    /* 0x34 */ s32 flags;
    /* 0x38 */ s32 unk_38;
} HeroLedgeGrabMp;

typedef union {
    u8 b[8];
    u32 w[2];
} HeroLedgeSearchView;

typedef struct {
    /* 0x00 */ u8 pad0[0x48];
    /* 0x48 */ s32 (*unk_48)(void *);
} HeroLedgeVtableMp;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 collision;
} HeroLinkedMobyClass;

typedef struct {
    /* 0x00 */ u8 pad0[0x48];
    /* 0x48 */ HeroAnimSequenceView *e[1];
} HeroMobyClassView;

typedef struct {
    /* 0x0000 */ u8 pad0[0x80];
    /* 0x0080 */ f32 pos[4];
    /* 0x0090 */ u8 unk_90[0x80];
    /* 0x0110 */ f32 velocity[4];
    /* 0x0120 */ u8 unk_120[0x50];
    /* 0x0170 */ f32 speed;
    /* 0x0174 */ u8 unk_174[0x244C];
    /* 0x25C0 */ u8 *moby;
    /* 0x25C4 */ s32 state;
} HeroMotionParticles;

typedef struct {
    /* 0x00 */ u8 unk_00[0x2C];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 unk_30[0x10];
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ u8 unk_44[4];
    /* 0x48 */ s32 unk_48;
} HeroRumble;

typedef struct {
    /* 0x0000 */ u8 unk_00[0x20];
    /* 0x0020 */ u8 unk_20[0x80];
    /* 0x00A0 */ u8 unk_A0[0x80];
    /* 0x0120 */ u8 dir[0x28];
    /* 0x0148 */ f32 unk_148;
    /* 0x014C */ u8 unk_14C[0x160];
    /* 0x02AC */ f32 ground_distance;
    /* 0x02B0 */ u8 unk_2B0[0x2E];
    /* 0x02DE */ s16 air_frames;
    /* 0x02E0 */ u8 unk_2E0[0x10];
    /* 0x02F0 */ s32 state_timer;
    /* 0x02F4 */ u8 unk_2F4[0x25];
    /* 0x0319 */ u8 unk_319;
    /* 0x031A */ u8 unk_31A[0x14];
    /* 0x032E */ s16 timer;
    /* 0x0330 */ u8 unk_330[0x40];
    /* 0x0370 */ unsigned long unk_370;
    /* 0x0378 */ u8 unk_378;
    /* 0x0379 */ u8 unk_379;
    /* 0x037A */ u8 unk_37A[0xEF];
    /* 0x0469 */ u8 unk_469;
    /* 0x046A */ u8 unk_46A[0x1B2];
    /* 0x061C */ s32 anim_changing;
    /* 0x0620 */ u8 unk_620[8];
    /* 0x0628 */ f32 anim_frame;
    /* 0x062C */ u8 unk_62C[0x984];
    /* 0x0FB0 */ f32 target_speed;
    /* 0x0FB4 */ f32 ground_speed;
    /* 0x0FB8 */ u8 unk_FB8[0x8];
    /* 0x0FC0 */ vu0_q move_dir;
    /* 0x0FD0 */ f32 move_yaw;
    /* 0x0FD4 */ u8 unk_FD4[0x6C];
    /* 0x1040 */ vu0_q attack_dir;
    /* 0x1050 */ u8 unk_1050[0x14];
    /* 0x1064 */ u8 *unk_1064;
    /* 0x1068 */ s32 heading_locked;
    /* 0x106C */ f32 attack_target_yaw;
    /* 0x1070 */ u8 unk_1070[0xC];
    /* 0x107C */ s16 attack_record;
    /* 0x107E */ u8 unk_107E[0x2];
    /* 0x1080 */ f32 unk_1080;
    /* 0x1084 */ u8 unk_1084[0x9BC];
    /* 0x1A40 */ u8 unk_1A40;
    /* 0x1A41 */ u8 unk_1A41[0xAE3];
    /* 0x2524 */ void *body_moby;
    /* 0x2528 */ u8 unk_2528[8];
    /* 0x2530 */ HeroRumble *own_camera;
    /* 0x2534 */ s32 unk_2534;
} HeroMp;

typedef union {
    u8 b[8];
    u32 w[2];
    vu0_q q;
    f32 f[4];
} HeroOrientationUpdateView;

typedef struct {
    unsigned long x : 16;
    unsigned long y : 16;
    unsigned long z : 16;
    unsigned long seq : 8;
    unsigned long f56 : 1;
    unsigned long local_player : 1;
    unsigned long f58 : 2;
    unsigned long f60 : 4;
} HeroPacketHeader;

typedef struct {
    /* 0x000 */ u8 pad0[0x1A0];
    /* 0x1A0 */ u32 unk_1A0;
} HeroPad;

typedef union {
    u8 b[8];
    u32 w[2];
} HeroPendingDecodeBuf;

typedef struct {
    /* 0x00 */ u8 pad0[0x94];
    /* 0x94 */ s32 player;
} HeroPlaceView;

typedef struct {
    /* 0x000 */ u8 pad0[0x50];
    /* 0x050 */ HeroPlaceView *unk_50;
    /* 0x054 */ u8 unk_54[0x404];
    /* 0x458 */ s32 unk_458;
} HeroPlaceCamera;

typedef union {
    vu0_v4 eye;
    u8 b[8];
    u32 w[2];
} HeroPlaceDecodeBuf;

typedef struct {
    /* 0x00 */ u8 player_index;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 clear_pad;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ f32 pos[3];
    /* 0x10 */ f32 rot[3];
    /* 0x1C */ s16 state;
    /* 0x1E */ u8 unk_1E;
} HeroPlaceMessage;

typedef struct {
    /* 0x00 */ u8 pad0[0x30];
    /* 0x30 */ void (*unk_30)(void *);
    /* 0x34 */ void (*unk_34)(void *, s32, s32, s32, s32);
} HeroPlaceMethods;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 pad20[0x21];
    /* 0x41 */ u8 keyframe;
    /* 0x42 */ u8 pad42;
    /* 0x43 */ u8 sequence;
    /* 0x44 */ u8 unk_44[0x7C];
    /* 0xC0 */ u8 unk_C0[0x40];
} HeroPlaceMoby;

typedef struct {
    /* 0x0000 */ u8 pad0[0x14];
    /* 0x0014 */ HeroPlaceMethods *vt;
    /* 0x0018 */ u8 unk_18[0x8];
    /* 0x0020 */ vu0_v4 matrix_x;
    /* 0x0030 */ u8 pad30[0x10];
    /* 0x0040 */ vu0_v4 matrix_z;
    /* 0x0050 */ u8 unk_50[0x50];
    /* 0x00A0 */ vu0_v4 position;
    /* 0x00B0 */ vu0_v4 rotation;
    /* 0x00C0 */ u8 unk_C0[0x20];
    /* 0x00E0 */ f32 body_center[4];
    /* 0x00F0 */ u8 unk_F0[0x170];
    /* 0x0260 */ vu0_v4 ground_point;
    /* 0x0270 */ u8 unk_270[0x6E];
    /* 0x02DE */ s16 air_frames;
    /* 0x02E0 */ u8 unk_2E0[0x144];
    /* 0x0424 */ s32 unk_424;
    /* 0x0428 */ u8 unk_428[0xD78];
    /* 0x11A0 */ u8 unk_11A0[0x40];
    /* 0x11E0 */ f32 look_cam_yaw;
    /* 0x11E4 */ u8 unk_11E4[0x1C];
    /* 0x1200 */ s32 unk_1200;
    /* 0x1204 */ u8 unk_1204[0x7C];
    /* 0x1280 */ u16 look_cam_flags;
    /* 0x1282 */ u8 unk_1282[0xE];
    /* 0x1290 */ vu0_v4 look_cam_facing;
    /* 0x12A0 */ u8 unk_12A0[0x20];
    /* 0x12C0 */ f32 save;
    /* 0x12C4 */ u8 unk_12C4[0x8];
    /* 0x12CC */ s32 local_player2;
    /* 0x12D0 */ u8 unk_12D0[0x8];
    /* 0x12D8 */ s32 player_index2;
    /* 0x12DC */ u8 unk_12DC[0x50];
    /* 0x132C */ f32 look_eye_height;
    /* 0x1330 */ u8 unk_1330[0x4];
    /* 0x1334 */ s32 unk_1334;
    /* 0x1338 */ u8 unk_1338[0x2F8];
    /* 0x1630 */ u8 hero_trail[0x150];
    /* 0x1780 */ u8 item_trail[4];
    /* 0x1784 */ u8 unk_1784[0x262];
    /* 0x19E6 */ u8 unk_19E6;
    /* 0x19E7 */ u8 unk_19E7[0x1F];
    /* 0x1A06 */ u8 gravity_mode;
    /* 0x1A07 */ u8 unk_1A07[0xD];
    /* 0x1A14 */ u8 is_local;
    /* 0x1A15 */ u8 unk_1A15;
    /* 0x1A16 */ u8 unk_1A16[0xAB3];
    /* 0x24C9 */ u8 local_player;
    /* 0x24CA */ u8 unk_24CA[0x52];
    /* 0x251C */ s32 unk_251C;
    /* 0x2520 */ u8 unk_2520[0x4];
    /* 0x2524 */ HeroPlaceMoby *body_moby;
    /* 0x2528 */ u8 unk_2528[0x8];
    /* 0x2530 */ HeroPlaceCamera *own_camera;
    /* 0x2534 */ s32 unk_2534;
    /* 0x2538 */ f32 position_x;
    /* 0x253C */ f32 position_y;
    /* 0x2540 */ f32 position_z;
    /* 0x2544 */ s32 player_index;
    /* 0x2548 */ u8 unk_2548[0x1FA5];
    /* 0x44ED */ u8 unk_44ED;
} HeroPlaceViewMp;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_v4 direction;
    /* 0x20 */ u8 *target;
    /* 0x24 */ u32 flags;
    /* 0x28 */ u8 kind;
    /* 0x29 */ u8 unk_29[3];
    /* 0x2C */ f32 amount;
    /* 0x30 */ u32 flags30;
    /* 0x34 */ s32 pad34;
    /* 0x38 */ u8 *owner;
    /* 0x3C */ s32 pad3C;
} HeroQueuedDamage;

typedef struct {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 active;
    /* 0x02 */ u8 unk_02[0x3E];
    /* 0x40 */ vu0_q unk_40;
    /* 0x50 */ vu0_q unk_50;
    /* 0x60 */ vu0_q unk_60;
    /* 0x70 */ vu0_q unk_70;
    /* 0x80 */ vu0_q unk_80;
    /* 0x90 */ vu0_q unk_90;
    /* 0xA0 */ u8 unk_A0[0x10];
} HeroResetEffect;

typedef struct {
    /* 0x00 */ u8 a[0x10];
    /* 0x10 */ vu0_q pos;
    /* 0x20 */ u8 b[0x14];
    /* 0x34 */ u16 flags;
    /* 0x36 */ u8 c[0x2c];
    /* 0x62 */ u8 flag62;
    /* 0x63 */ u8 d[0x47];
    /* 0xAA */ s16 type;
    /* 0xAC */ u8 e[0x14];
    /* 0xC0 */ vu0_q rot[4];
} HeroResetMoby;

typedef struct {
    u8 pad0[0x80];
    vu0_q pos;
    vu0_q rot;
    u8 padA0[0xB58];
    u8 * own_moby;
    u8 padBFC[0x294];
    f32 unk_E90;
    f32 unk_E94;
    f32 unk_E98;
    u8 padE9C[0x2E4];
    s32 idle_timer;
    f32 glance_gain;
    f32 glance_damping;
    u8 pad118C[0x9C];
    struct {
        s32 value;
        u8 pad[0x4c];
    } saved[7];
    u8 pad1458[0x1168];
    HeroResetMoby * body_moby;
    u8 pad25C4[0x1C8];
    s32 reset[9];
    u8 pad27B0[0x5C];
    s32 camera_request;
    u8 pad2810[0x14];
    f32 pickup_reach;
    f32 pickup_reach_up;
    u8 pad282C[0x24];
    s32 count;
    s32 health_clank;
    s16 count2;
    u8 pad285A[0x2A];
    s16 pack_moves_locked;
    u8 tail[0x5A];
} HeroResetHero;

typedef struct {
    /* 0x0000 */ u8 unk_00[0x88];
    /* 0x0088 */ f32 unk_88;
    /* 0x008C */ u8 unk_8C[0x11c4];
    /* 0x1250 */ s32 unk_1250;
    /* 0x1254 */ u8 unk_1254[36];
    /* 0x1278 */ s32 unk_1278;
    /* 0x127C */ u8 unk_127C[4932];
    /* 0x25C0 */ s32 body_moby;
} HeroResetHeroBlock;

typedef struct {
    /* 0x00 */ u8 pad0[6];
    /* 0x06 */ s16 unk_06;
} HeroResetView;

typedef struct {
    /* 0x00 */ f32 m[3][4];
} HeroScaleMatrix;

typedef struct {
    /* 0x0000 */ u8 unk_00[0x84];
    /* 0x0084 */ f32 unk_84;
    /* 0x0088 */ u8 unk_88[0x10];
    /* 0x0098 */ s32 unk_98;
    /* 0x009C */ u8 unk_9C[0xB58];
    /* 0x0BF4 */ struct Moby *body_set;
    /* 0x0BF8 */ struct Moby *own_moby;
    /* 0x0BFC */ u8 unk_BFC[4];
    /* 0x0C00 */ f32 anim_rate;
    /* 0x0C04 */ f32 anim_key_rate;
    /* 0x0C08 */ u8 unk_C08[0xAC4];
    /* 0x16CC */ f32 look_eye_height;
    /* 0x16D0 */ u8 unk_16D0[0x380];
    /* 0x1A50 */ s32 unk_1A50;
    /* 0x1A54 */ u8 unk_1A54[4];
    /* 0x1A58 */ s32 unk_1A58;
    /* 0x1A5C */ u8 unk_1A5C[0x28];
    /* 0x1A84 */ s32 vehicle_health;
    /* 0x1A88 */ u8 unk_1A88[0x58];
    /* 0x1AE0 */ f32 unk_1AE0;
    /* 0x1AE4 */ f32 unk_1AE4;
    /* 0x1AE8 */ f32 unk_1AE8;
    /* 0x1AEC */ f32 unk_1AEC;
    /* 0x1AF0 */ f32 unk_1AF0;
    /* 0x1AF4 */ f32 unk_1AF4;
    /* 0x1AF8 */ u8 unk_1AF8[0xC];
    /* 0x1B04 */ s32 vidcomic_weapon;
    /* 0x1B08 */ s32 vidcomic_ammo;
    /* 0x1B0C */ f32 pos_y;
    /* 0x1B10 */ u8 unk_1B10[0x24];
    /* 0x1B34 */ s32 vidcomic_last_shot_frame;
    /* 0x1B38 */ u8 unk_1B38[0x58];
    /* 0x1B90 */ u8 unk_1B90[0x150];
    /* 0x1CE0 */ u8 unk_1CE0[0x8E0];
    /* 0x25C0 */ struct Moby *body_moby;
    /* 0x25C4 */ u8 unk_25C4[0x20];
    /* 0x25E4 */ u8 body_kind;
    /* 0x25E5 */ u8 look_cam_ready;
    /* 0x25E6 */ u8 unk_25E6;
    /* 0x25E7 */ u8 unk_25E7[0x269];
    /* 0x2850 */ s32 health;
    /* 0x2854 */ s32 health_clank;
    /* 0x2858 */ u16 health_ratchet;
} HeroSetCharacterVidcomic;

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ u8 unk_0C;
} ItemSwitchMobyClass;

typedef struct {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ ItemSwitchMobyClass *unk_24;
} ItemSwitchMoby;

typedef struct {
    /* 0x00 */ ItemSwitchMoby *moby;
    /* 0x04 */ ItemSwitchMoby *moby2;
    /* 0x08 */ u8 pad08[0x11];
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u8 unk_1A;
    /* 0x1B */ u8 pad1B;
    /* 0x1C */ u8 unk_1C;
    /* 0x1D */ u8 unk_1D;
    /* 0x1E */ u8 unk_1E[2];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u8 unk_2C[0x24];
} __attribute__((aligned(16))) HeroShadowUpdateView;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 moby_index;
    /* 0x08 */ u8 pad8[4];
    /* 0x0C */ f32 decel;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34[4];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ u8 *volume;
    /* 0x40 */ s32 unk_40[3];
    /* 0x4C */ s32 counter;
    /* 0x50 */ s32 moby_index2;
    /* 0x54 */ u8 unk_54[4];
    /* 0x58 */ s32 unk_58;
} HeroSlideToTargetPvars;

typedef struct {
    /* 0x0000 */ u8 pad[32];
    /* 0x0020 */ u8 unk_20[64];
    /* 0x0060 */ u8 unk_60[0x19A6];
    /* 0x1A06 */ u8 mode;
} HeroSlopeAngleView;

typedef union {
    vu0_q q;
    struct {
        f32 x;
        f32 y;
        f32 z;
        f32 w;
    } v;
} HeroSlopeLeanView;

typedef struct {
    /* 0x000 */ u8 pad0[0x10];
    /* 0x010 */ vu0_v4 unk_10;
    /* 0x020 */ u8 pad20[0x360];
    /* 0x380 */ u8 o380[0x10];
    /* 0x390 */ u8 unk_390[0xD0];
} HeroSpawnCamera;

typedef struct {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ s32 unk_14[3][4];
    /* 0x44 */ s32 unk_44[3][4];
    /* 0x74 */ s32 unk_74[3][4];
    /* 0xA4 */ u8 unk_A4[8];
} HeroSpawnLocalPrefs;

typedef struct {
    /* 0x00 */ u8 pad[0x28];
} HeroSpawnLocalView;

typedef struct {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ void (*unk_24)(void *, void *, void *, void *, s32);
} HeroSpawnMethods;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
} HeroSpawnNetState;

typedef union {
    vu0_q q;
    f32 f[4];
} HeroSpawnRemoteView;

typedef union {
    u8 b[8];
    u32 w[2];
    f32 f[2];
} HeroSpawnScrambleBuf;

typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 n;
    /* 0x0C */ s32 pad;
} HeroSpeedCurveSegment;

typedef struct {
    /* 0x00 */ s32 start;
    /* 0x04 */ s32 end;
    /* 0x08 */ u8 pad8[0xC];
    /* 0x14 */ HeroSpeedCurveSegment *arr;
    /* 0x18 */ s32 idx;
    /* 0x1C */ s32 cnt;
    /* 0x20 */ f32 val;
} HeroSpeedCurve;

typedef struct {
    /* 0x00 */ u8 v[8][16];
    /* 0x80 */ s32 a[8];
    /* 0xA0 */ f32 b[8];
    /* 0xC0 */ f32 c[8];
    /* 0xE0 */ s16 n;
} HeroSpriteQueue;

typedef struct {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 unk_10[8];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ u8 unk_1C[0x14];
} HeroStateJumpAttackDamageRecord;

typedef struct {
    /* 0x00 */ s32 w[4];
    /* 0x10 */ HeroPacketHeader hdr;
    /* 0x50 */ u8 data[0x88];
} HeroStatePacket;

typedef union {
    u8 b[8];
    u32 w[2];
    u16 h[4];
    f32 f[2];
} HeroStateStandHeroValueDecodeBuffer;

typedef struct {
    /* 0x00 */ u8 pad0[0x30];
    /* 0x30 */ void (*fn30)(void *);
} HeroStateStandHeroVtable;

typedef struct {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ f32 target;
    /* 0x10 */ u8 unk_10[0x24];
    /* 0x34 */ s32 unk_34;
} SwingTargetData;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 unk_20[0x48];
    /* 0x68 */ SwingTargetData *unk_68;
    /* 0x6C */ u8 unk_6C[0x8C];
    /* 0xF8 */ f32 unk_F8;
} SwingTarget;

typedef struct {
    /* 0x0000 */ u8 unk_00[0xA0];
    /* 0x00A0 */ vu0_v4 pos;
    /* 0x00B0 */ vu0_v4 rot;
    /* 0x00C0 */ vu0_v4 rotv;
    /* 0x00D0 */ u8 unk_D0[0x50];
    /* 0x0120 */ vu0_v4 vel;
    /* 0x0130 */ vu0_v4 push;
    /* 0x0140 */ vu0_v4 outside_push;
    /* 0x0150 */ u8 unk_150[0x15C];
    /* 0x02AC */ f32 ground_distance;
    /* 0x02B0 */ u8 unk_2B0[0x2E];
    /* 0x02DE */ s16 air_frames;
    /* 0x02E0 */ u8 unk_2E0[0x10];
    /* 0x02F0 */ s32 state_timer;
    /* 0x02F4 */ u8 unk_2F4[0x31C];
    /* 0x0610 */ f32 anim_speed;
    /* 0x0614 */ u8 unk_614[4];
    /* 0x0618 */ s32 anim_flags;
    /* 0x061C */ u8 unk_61C[0x9B4];
    /* 0x0FD0 */ f32 move_yaw;
    /* 0x0FD4 */ u8 unk_FD4[0x610];
    /* 0x15E4 */ SwingTarget *swing_target_moby;
    /* 0x15E8 */ u8 unk_15E8[4];
    /* 0x15EC */ s16 swing_hooked;
    /* 0x15EE */ u8 unk_15EE[2];
    /* 0x15F0 */ f32 swing_rest_length;
    /* 0x15F4 */ f32 swing_length;
    /* 0x15F8 */ f32 unk_15F8;
    /* 0x15FC */ f32 swing_yaw;
    /* 0x1600 */ f32 swing_gravity;
    /* 0x1604 */ f32 unk_1604;
    /* 0x1608 */ f32 unk_1608;
    /* 0x160C */ s16 swing_anim_dir;
    /* 0x160E */ s16 swing_entry_push;
    /* 0x1610 */ u8 unk_1610[4];
    /* 0x1614 */ f32 swing_rope_spring_k;
    /* 0x1618 */ f32 swing_rope_damping;
    /* 0x161C */ f32 damage;
    /* 0x1620 */ u8 unk_1620[0xE48];
    /* 0x2468 */ f32 stick_mag;
    /* 0x246C */ u8 unk_246C[0xB8];
    /* 0x2524 */ struct Moby *body_moby;
} HeroStateSwingView;

typedef union {
    u8 b[0x2900];
    s8 c[0x2900];
    s16 h[0x1480];
    u16 uh[0x1480];
    s32 i[0xA40];
    f32 f[0xA40];
    vu0_q q[0x290];
} HeroStateWords;

typedef struct {
    /* 0x00 */ f32 a;
    /* 0x04 */ f32 b;
} HeroStickMoveTiltScaledView;

typedef struct {
    /* 0x0000 */ u8 pad0[0x88];
    /* 0x0088 */ f32 pos_z;
    /* 0x008C */ u8 unk_8C[0x12C];
    /* 0x01B8 */ s32 state_timer;
    /* 0x01BC */ u8 unk_1BC[0x194];
    /* 0x0350 */ f32 water_height;
    /* 0x0354 */ u8 unk_354[0x3CC];
    /* 0x0720 */ f32 bob;
    /* 0x0724 */ f32 bob_rate;
    /* 0x0728 */ u8 unk_728[0x4];
    /* 0x072C */ f32 float_height;
    /* 0x0730 */ f32 float_rate;
    /* 0x0734 */ u8 unk_734[0x288];
    /* 0x09BC */ f32 bob_spring_rate;
    /* 0x09C0 */ u8 unk_9C0[0x1C04];
    /* 0x25C4 */ s32 state;
    /* 0x25C8 */ u8 unk_25C8[0xC];
    /* 0x25D4 */ s32 prev_state_type;
    /* 0x25D8 */ u8 unk_25D8[0x8];
    /* 0x25E0 */ s32 prev_state_type_b;
    /* 0x25E4 */ u8 critter_mode;
} HeroSurfaceFloatView;

typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 n;
} HeroThrustStep;

typedef struct {
    /* 0x00 */ s32 start;
    /* 0x04 */ s32 end;
    /* 0x08 */ u8 pad8[0xC];
    /* 0x14 */ HeroThrustStep *steps;
    /* 0x18 */ s32 idx;
    /* 0x1C */ s32 count;
    /* 0x20 */ f32 value;
} HeroThrustTable;

typedef struct {
    /* 0x00 */ u8 pad0[0x40];
    /* 0x40 */ u16 unk_40;
    /* 0x42 */ u8 unk_42[0x36];
    /* 0x78 */ u16 unk_78;
} HeroTimersUpdateVidcomicView;

typedef struct {
    /* 0x00 */ u8 pad0[0x28];
    /* 0x28 */ void (*fn28)(void *);
} HeroUpdateMethods;

typedef union {
    u8 b[0x2600];
    s8 c[0x2600];
    s16 h[0x1300];
    u16 uh[0x1300];
    s32 i[0x980];
    u32 u[0x980];
    f32 f[0x980];
    void *ptr[0x980];
    long d[0x4C0];
    vu0_q q[0x260];
} HeroUpdateStateFloranaHero;

typedef union {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} HeroUpdateStateHeroValueDecodeBuffer;

typedef struct {
    /* 0x00 */ u8 pad0[0x30];
    /* 0x30 */ void (*unk_30)(u8 *);
} HeroUpdateStateHeroVtable;

typedef union {
    u8 b[8];
    u32 w[2];
    u16 h[4];
    s16 s[4];
    f32 f[2];
} HeroUpdateTimersHeroValueDecodeBuffer;

typedef struct {
    u8 pad0[0x80];
    union {
        vu0_q q;
        f32 f[4];
    } unk_80;
    u8 pad90[0x40];
    vu0_q body_center;
    vu0_q pickup_point;
    vu0_q intended_vel;
    u8 pad100[0x70];
    f32 speed_own_a;
    u8 pad174[0x10];
    f32 carried_distance;
    u8 pad188[0x30];
    s32 state_timer;
    s32 state_type_frames;
    s32 substate_frames;
    s32 anim_frames_played;
    s32 stick_held_frames;
    s32 stick_idle_frames;
    s16 no_grab_timer;
    s16 item_unlock_timer;
    s32 wall_window;
    s32 counter;
    s16 invulnerable_frames;
    s16 unk_1DE;
    s16 land_lockout;
    u8 pad1E2[0x2];
    s16 thruster_wait;
    s16 unk_1E6;
    s32 idle_time;
    s16 idle_anim_delay;
    s16 walk_jump_window;
    s16 no_cap_timer;
    s16 unk_1F2;
    s16 unk_1F4;
    s16 unk_1F6;
    s16 jump_lockout_timer;
    s16 rumble_timer;
    s16 unk_1FC;
    s16 no_dive_timer;
    s16 unk_200;
    s16 stuck_frames;
    s16 zipline_lockout;
    s16 grapple_lockout_timer;
    s16 fidget_cooldown;
    s16 timer;
    s16 unk_20C;
    s16 unk_20E;
    s16 unk_210;
    s16 unk_212;
    s16 unk_214;
    s16 unk_216;
    s16 unk_218;
    s16 unk_21A;
    s16 unk_21C;
    u8 pad21E[0x4];
    s16 unk_222;
    s16 unk_224;
    s16 unk_226;
    s16 unk_228;
    s16 unk_22A;
    s16 unk_22C;
    u8 pad22E[0x2];
    s32 bolt_mult_timer;
    s32 giant_clank;
    s32 look_lockout;
    u8 pad23C[0xB4];
    vu0_q ground_point;
    u8 pad300[0x3C];
    f32 ground_clearance;
    u8 pad340[0x20];
    s32 ground_frames;
    u8 pad364[0x4];
    s16 gravity_boots_on;
    u8 pad36A[0x4];
    s16 air_frames;
    u8 pad370[0xEA0];
    s32 unk_1210;
    u8 pad1214[0x14];
    s32 unk_1228;
    u8 pad122C[0x208];
    s16 lockon_strafing;
    u8 pad1436[0x27A];
    s32 look_cam_mode;
    u8 pad16B4[0x32C];
    s32 unk_19E0;
    u8 pad19E4[0x65C];
    vu0_q unk_2040[32];
    u8 pad2240[0xA0];
    vu0_q saved_pos;
    u8 pad22F0[0x2D0];
    void *body_moby;
    s32 state;
    u8 pad25C8[0x4];
    s32 state_type;
    u8 pad25D0[0x14];
    u8 body_kind;
    u8 pad25E5[0x1];
    u8 unk_25E6;
    u8 pad25E7[0x2];
    u8 firing;
    u8 pad25EA[0x4];
    u8 tilt_disabled;
    u8 pad25EF[0x5];
    u8 gravity_mode;
    u8 pad25F5[0xFF];
    s32 pos_history_next;
    s32 pos_history_count;
    u8 pad26FC[0x128];
    f32 pickup_reach;
    f32 pickup_reach_up;
    u8 pad282C[0x24];
    s32 health;
    u8 pad2854[0x10];
    f32 unk_2864;
    u8 pad2868[0x24];
    s16 guise_timer;
    u8 pad288E[0x3A];
    u8 bolt_mult_exp;
    u8 unk_28C9;
} HeroUpdateTimersHolostarClankView;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0x6C];
} HeroUpdateTimersView;

typedef struct {
    /* 0x00 */ u8 pad[0x70];
} HeroUpdateVidcomicElem;

typedef union {
    u8 b[8];
    u32 w[2];
} HeroValueDecodeBuffer;

typedef struct {
    /* 0x00 */ u8 pad0[0x34];
    /* 0x34 */ s32 (*unk_34)(void *, s32, s32, s32, s32);
} HeroVtable;

typedef struct {
    /* 0x00 */ u8 pad0[0x48];
    /* 0x48 */ s32 sequence;
    /* 0x4C */ u8 unk_4C[0x4];
    /* 0x50 */ s32 hand_item;
    /* 0x54 */ u8 unk_54[0x4];
    /* 0x58 */ f32 mean;
    /* 0x5C */ f32 cooldown;
    /* 0x60 */ s32 cooldown_frames;
    /* 0x64 */ u8 unk_64[0xC];
} HeroWalkAnimHeroFidget;

typedef struct {
    /* 0x0000 */ u8 pad0[0x2F8];
    /* 0x02F8 */ s32 substate_frames;
    /* 0x02FC */ u8 unk_2FC[0xE8];
    /* 0x03E4 */ s16 lockon_strafing;
    /* 0x03E6 */ u8 lockon_strafe_back;
    /* 0x03E7 */ u8 pad3E7;
    /* 0x03E8 */ u8 unk_3E8[0x228];
    /* 0x0610 */ f32 anim_speed;
    /* 0x0614 */ u8 unk_614[0x9A0];
    /* 0x0FB4 */ f32 ground_speed;
    /* 0x0FB8 */ u8 unk_FB8[0x358];
    /* 0x1310 */ s32 look_cam_mode;
    /* 0x1314 */ u8 unk_1314[0x11A];
    /* 0x142E */ u8 run_start_blending;
    /* 0x142F */ u8 unk_142F[0x5B5];
    /* 0x19E4 */ u8 state;
    /* 0x19E5 */ u8 unk_19E5;
    /* 0x19E6 */ u8 unk_19E6[0xB3E];
    /* 0x2524 */ struct Moby *body_moby;
    /* 0x2528 */ u8 unk_2528[0xC];
    /* 0x2534 */ void *unk_2534;
} HeroWalkAnimView;

typedef union {
    u8 b[16];
    u32 w[4];
} HeroWalkDecodeBuffer;

typedef struct {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[0x43];
    /* 0x64 */ void (*fn64)(void);
} HeroWalkTurnView;

typedef struct {
    /* 0x0000 */ u8 pad0[0x20];
    /* 0x0020 */ vu0_v4 matrix_x;
    /* 0x0030 */ u8 pad30[0x78];
    /* 0x00A8 */ f32 unk_A8;
    /* 0x00AC */ u8 unk_AC[0xC];
    /* 0x00B8 */ f32 unk_B8;
    /* 0x00BC */ u8 unk_BC[0x64];
    /* 0x0120 */ f32 unk_120;
    /* 0x0124 */ u8 unk_124[0x3C];
    /* 0x0160 */ f32 unk_160;
    /* 0x0164 */ u8 unk_164[0x40];
    /* 0x01A4 */ f32 flat_speed;
    /* 0x01A8 */ u8 unk_1A8[0x118];
    /* 0x02C0 */ f32 ground_z_2C0;
    /* 0x02C4 */ u8 unk_2C4[0x4];
    /* 0x02C8 */ s32 in_water_frames;
    /* 0x02CC */ u8 unk_2CC[0x12];
    /* 0x02DE */ s16 air_frames;
    /* 0x02E0 */ u8 unk_2E0[0x44];
    /* 0x0324 */ s32 unk_324;
    /* 0x0328 */ u8 unk_328[0x12];
    /* 0x033A */ s16 unk_33A;
    /* 0x033C */ u8 unk_33C[0x94];
    /* 0x03D0 */ vu0_v4 unk_3D0;
    /* 0x03E0 */ u8 unk_3E0[0x4];
    /* 0x03E4 */ s16 lockon_strafing;
    /* 0x03E6 */ u8 lockon_strafe_back;
    /* 0x03E7 */ u8 unk_3E7[0x1];
    /* 0x03E8 */ f32 lockon_strafe_heading;
    /* 0x03EC */ u8 unk_3EC[0x88];
    /* 0x0474 */ s32 unk_474;
    /* 0x0478 */ s32 item_in_hand;
    /* 0x047C */ u8 unk_47C[0xB34];
    /* 0x0FB0 */ f32 target_speed;
    /* 0x0FB4 */ u8 unk_FB4[0xC];
    /* 0x0FC0 */ vu0_v4 move_dir;
    /* 0x0FD0 */ f32 move_yaw;
    /* 0x0FD4 */ u8 unk_FD4[0x4];
    /* 0x0FD8 */ f32 yaw_error;
    /* 0x0FDC */ u8 unk_FDC[0x334];
    /* 0x1310 */ s32 look_cam_mode;
    /* 0x1314 */ u8 unk_1314[0xFC];
    /* 0x1410 */ vu0_v4 run_dir;
    /* 0x1420 */ u8 unk_1420[0x8];
    /* 0x1428 */ f32 run_yaw;
    /* 0x142C */ u8 run_turning;
    /* 0x142D */ u8 unk_142D[0x2];
    /* 0x142F */ u8 skid;
    /* 0x1430 */ s32 release_flag;
    /* 0x1434 */ u8 unk_1434[0x16C];
    /* 0x15A0 */ vu0_v4 unk_15A0;
    /* 0x15B0 */ f32 unk_15B0;
    /* 0x15B4 */ u8 unk_15B4[0x430];
    /* 0x19E4 */ u8 state;
    /* 0x19E5 */ u8 unk_19E5;
    /* 0x19E6 */ u8 unk_19E6[0x1F];
    /* 0x1A05 */ u8 unk_1A05;
    /* 0x1A06 */ u8 gravity_mode;
    /* 0x1A07 */ u8 unk_1A07[0xA61];
    /* 0x2468 */ f32 stick_mag;
    /* 0x246C */ u8 unk_246C[0x20];
    /* 0x248C */ f32 unk_248C;
    /* 0x2490 */ u8 unk_2490[0xA4];
    /* 0x2534 */ s32 unk_2534;
} HeroWalkView;

typedef union {
    u8 b[8];
    u32 w[2];
    vu0_q q;
    f32 f[4];
} HeroWallCollideHeroValueDecodeBuffer;

typedef struct {
    /* 0x0000 */ u8 unk_00[0x40];
    /* 0x0040 */ u8 matrix[0x40];
    /* 0x0080 */ vu0_v4 position;
    /* 0x0090 */ vu0_v4 rotation;
    /* 0x00A0 */ u8 unk_A0[0x50];
    /* 0x00F0 */ vu0_v4 velocity;
    /* 0x0100 */ u8 unk_100[0x10];
    /* 0x0110 */ vu0_v4 motion;
    /* 0x0120 */ u8 unk_120[0xB4];
    /* 0x01D4 */ s32 next_state;
    /* 0x01D8 */ u8 unk_1D8[0x38];
    /* 0x0210 */ s16 timer;
    /* 0x0212 */ u8 unk_212[0x4E];
    /* 0x0260 */ vu0_v4 capsule;
    /* 0x0270 */ u8 unk_270[0x14];
    /* 0x0284 */ f32 radius;
    /* 0x0288 */ u8 unk_288[0x1C];
    /* 0x02A4 */ u8 contactA;
    /* 0x02A5 */ u8 contactB;
    /* 0x02A6 */ u8 unk_2A6[0xE];
    /* 0x02B4 */ void *hit_moby;
    /* 0x02B8 */ u8 unk_2B8[0x84];
    /* 0x033C */ f32 unk_33C;
    /* 0x0340 */ u8 unk_340[0x170];
    /* 0x04B0 */ vu0_v4 normal;
    /* 0x04C0 */ u8 unk_4C0[0xC];
    /* 0x04CC */ f32 old_heading;
    /* 0x04D0 */ u8 unk_4D0[0x20];
    /* 0x04F0 */ f32 gravity;
    /* 0x04F4 */ u8 unk_4F4[0x34];
    /* 0x0528 */ s32 disabled;
    /* 0x052C */ u8 unk_52C[0x2098];
    /* 0x25C4 */ s32 state;
    /* 0x25C8 */ u8 unk_25C8[4];
    /* 0x25CC */ s32 mode;
    /* 0x25D0 */ u8 unk_25D0[4];
    /* 0x25D4 */ s32 previous_mode;
    /* 0x25D8 */ u8 unk_25D8[8];
    /* 0x25E0 */ s32 third_mode;
    /* 0x25E4 */ u8 unk_25E4[0x10];
    /* 0x25F4 */ u8 special;
    /* 0x25F5 */ u8 unk_25F5[0x267];
    /* 0x285C */ s16 attached;
    /* 0x285E */ u8 kind;
    /* 0x285F */ u8 blocked;
    /* 0x2860 */ f32 reach;
} HeroWallProbeView;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_q pos;
} HeroWallSlideView;

typedef struct {
    /* 0x0000 */ u8 pad0[0x88];
    /* 0x0088 */ f32 feet;
    /* 0x008C */ u8 unk_8C[0x6C];
    /* 0x00F8 */ f32 intended_vel_z;
    /* 0x00FC */ u8 unk_FC[0x1C];
    /* 0x0118 */ f32 vel_z;
    /* 0x011C */ u8 unk_11C[0x120];
    /* 0x023C */ s32 drown_counter;
    /* 0x0240 */ u8 unk_240[0x110];
    /* 0x0350 */ f32 surface;
    /* 0x0354 */ u8 unk_354[0x11A];
    /* 0x046E */ u8 past_apex;
    /* 0x046F */ u8 unk_46F[0x1007];
    /* 0x1476 */ u8 water;
    /* 0x1477 */ u8 unk_1477[0x1149];
    /* 0x25C0 */ s32 body_moby;
    /* 0x25C4 */ s32 state;
    /* 0x25C8 */ s32 substate;
    /* 0x25CC */ s32 state_type;
    /* 0x25D0 */ u8 unk_25D0[0x278];
    /* 0x2848 */ f32 depth;
    /* 0x284C */ u8 unk_284C[0x4];
    /* 0x2850 */ s32 health;
} HeroWaterEntryView;

typedef struct {
    /* 0x00 */ u8 pad0[0x5];
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ u8 unk_06[0x2];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 unk_0C[0x17];
    /* 0x23 */ u8 unk_23;
    /* 0x24 */ u8 unk_24[0x4];
    /* 0x28 */ s32 unk_28;
} HeroWeaponLayersUpdateView;

typedef union {
    vu0_q rgba;
    f32 f[4];
} HookVector;

typedef union {
    u8 b[8];
    u16 h[4];
    u32 w[2];
} ItemSpawnValueBuf;

typedef struct {
    /* 0x000 */ u8 pad0[0x1A4];
    /* 0x1A4 */ u32 unk_1A4;
} ItemSwitchPad;

typedef struct {
    /* 0x00 */ u8 joint;
    /* 0x01 */ u8 active;
    /* 0x02 */ u8 pad2;
    /* 0x03 */ u8 set;
    /* 0x04 */ u8 unk_04[0x8];
    /* 0x0C */ f32 amount;
    /* 0x10 */ vu0_q a;
    /* 0x20 */ vu0_q b;
    /* 0x30 */ vu0_q c;
} JointTurn;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
} LayeredWaterScrollOffset;

typedef struct {
    /* 0x000 */ u8 pad0[0x1B0];
    /* 0x1B0 */ u16 count;
    /* 0x1B2 */ u8 unk_1B2[0x2];
    /* 0x1B4 */ u32 time;
    /* 0x1B8 */ u32 levels;
} LockOnKillRecord;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 pos[4];
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 unk_21[0xF];
    /* 0x30 */ unsigned long flags;
} LockOnTarget;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ HeroHeadLookView pos;
    /* 0x20 */ u8 pad20[0x23];
    /* 0x43 */ u8 sequence;
} LookTargetMoby;

typedef struct {
    /* 0x00 */ GatlingVec4 row[4];
} Mat4Rows;

typedef struct {
    /* 0x00 */ u8 pad[0x48];
    /* 0x48 */ u8 *entry[1];
} MobyClassSequences;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 height;
    /* 0x14 */ u8 pad14[0x14];
    /* 0x28 */ u8 range;
    /* 0x29 */ u8 priority;
    /* 0x2A */ u8 height8;
} MobyDamageRecord;

typedef struct {
    /* 0x000 */ char pad0[256];
    /* 0x100 */ int a[4];
    /* 0x110 */ int b[4];
    /* 0x120 */ TrailMoby *c[4];
    /* 0x130 */ float d[4];
    /* 0x140 */ int pad320;
    /* 0x144 */ TrailMoby *src;
    /* 0x148 */ int count;
} MobyTrail;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 pad11;
    /* 0x12 */ u8 anim_trigger_count;
    /* 0x13 */ u8 unk_13[0x9];
    /* 0x1C */ f32 *unk_1C[1];
} MpAnimSequence;

typedef struct {
    /* 0x00 */ u8 pad0[0x48];
    /* 0x48 */ MpAnimSequence *anim[1];
} MpAnimSequenceSet;

typedef struct {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ MpAnimSequenceSet *pclass;
    /* 0x28 */ u8 unk_28[0x18];
    /* 0x40 */ u8 keyframe;
    /* 0x41 */ u8 counter;
    /* 0x42 */ u8 anim_index;
    /* 0x43 */ u8 anim_index2;
    /* 0x44 */ f32 anim_time;
    /* 0x48 */ u8 unk_48[0x10];
    /* 0x58 */ f32 *prev_keyframe;
    /* 0x5C */ f32 *cur_keyframe;
    /* 0x60 */ u8 unk_60[0xC];
    /* 0x6C */ u8 loop_sound;
    /* 0x6D */ u8 sound_slot;
    /* 0x6E */ u8 anim_trigger_count;
    /* 0x6F */ u8 unk_6F[0x3B];
    /* 0xAA */ s16 oclass;
} MpAnimatedHeroMoby;

typedef struct {
    /* 0x00 */ u8 pad0[0x34];
    /* 0x34 */ s32 (*unk_34)(void *, s32, s32, s32, s32);
} MpGroundStateHeroVTable;

typedef struct {
    /* 0x000 */ u8 pad0[0x1A0];
    /* 0x1A0 */ s32 unk_1A0;
} MpGroundStatePad;

typedef struct {
    /* 0x0000 */ u8 pad0[0x610];
    /* 0x0610 */ f32 anim_speed;
    /* 0x0614 */ f32 anim_key_rate;
    /* 0x0618 */ s32 anim_flags;
    /* 0x061C */ s32 anim_changing;
    /* 0x0620 */ s32 anim_blend_curve;
    /* 0x0624 */ s32 anim_blend_step;
    /* 0x0628 */ f32 anim_frame;
    /* 0x062C */ f32 anim_step;
    /* 0x0630 */ s32 anim_loop_frame;
    /* 0x0634 */ s32 queued_anim_frame;
    /* 0x0638 */ s32 queued_frame_request;
    /* 0x063C */ u8 unk_63C[0x1EE8];
    /* 0x2524 */ MpAnimatedHeroMoby *body_moby;
} MpHeroAnimAdvanceState;

typedef struct {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ void (*unk_20)(void *);
} MpHeroInitVTable;

typedef struct {
    /* 0x00 */ u8 pad0;
    /* 0x01 */ u8 flag;
    /* 0x02 */ u8 unk_02[0x1E];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ u8 unk_2C[0x14];
    /* 0x40 */ f32 angle_x;
    /* 0x44 */ f32 angle2_x;
    /* 0x48 */ f32 angle3_x;
    /* 0x4C */ u8 pad3[4];
    /* 0x50 */ f32 direction_x;
    /* 0x54 */ f32 direction2_x;
    /* 0x58 */ f32 direction3_x;
    /* 0x5C */ u8 unk_5C[4];
    /* 0x60 */ f32 rate;
    /* 0x64 */ f32 rate2;
    /* 0x68 */ f32 rate3;
    /* 0x6C */ u8 unk_6C[0x34];
    /* 0xA0 */ s16 point;
    /* 0xA2 */ s16 slot;
    /* 0xA4 */ f32 target;
    /* 0xA8 */ f32 unk_A8;
    /* 0xAC */ f32 unk_AC;
} MpHeroJointSpringMotion;

typedef struct {
    /* 0x00 */ u8 pad0[0x34];
    /* 0x34 */ s32 (*unk_34)(void *, s32, s32, s32, s32);
    /* 0x38 */ u8 unk_38[0xC];
    /* 0x44 */ s32 (*unk_44)(void *);
} MpHeroMethods;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 radius;
    /* 0x14 */ f32 capsule_top;
    /* 0x18 */ f32 capsule_bottom;
    /* 0x1C */ u8 unk_1C[0x54];
} MpHeroSize;

typedef struct {
    /* 0x00 */ u8 name[8][16];
    /* 0x80 */ u8 tag[8][8];
} MpPlayerNameTable;

typedef union {
    u8 b[8];
    u32 w[2];
    u16 h[4];
    f32 f[2];
} MpProtectedBuf;

typedef union {
    u8 b[8];
    u32 w[2];
} MpProtectedByteBuffer;

typedef union {
    u8 b[8];
    u16 h[4];
    u32 w[2];
} MpProtectedValueBuf;

typedef struct {
    /* 0x00 */ u8 b[0x80];
} MpWrenchSoundSlot;

typedef union {
    u8 b[8];
    u32 w[2];
} ProtectedValueBuf;

typedef struct {
    /* 0x000 */ u8 pad0[0x174];
    /* 0x174 */ u16 quick_switches;
    /* 0x176 */ u8 unk_176[2];
    /* 0x178 */ u32 quick_switch_time;
    /* 0x17C */ u32 quick_switch_levels;
} QuickSwitchRecord;

typedef union {
    u8 b[8];
    u32 w[2];
    f32 f[2];
} ScrambledValueBuffer;

typedef struct {
    /* 0x0000 */ u8 unk_00[0x10E0];
    /* 0x10E0 */ f32 unk_10E0;
    /* 0x10E4 */ u8 unk_10E4[4];
    /* 0x10E8 */ f32 unk_10E8;
    /* 0x10EC */ u8 unk_10EC[0xA4];
    /* 0x1190 */ f32 unk_1190;
    /* 0x1194 */ f32 unk_1194;
    /* 0x1198 */ f32 unk_1198;
    /* 0x119C */ u8 unk_119C[0xA4];
    /* 0x1240 */ f32 unk_1240;
} Springs;

typedef struct {
    /* 0x00 */ s32 pad0[13];
    /* 0x34 */ s32 (*fn34)(void *, s32, s32, s32, s32);
} StandFireHeroVtable;

typedef struct {
    /* 0x00 */ u8 pad0[0x40];
    /* 0x40 */ u16 unk_40;
    /* 0x42 */ u8 unk_42[0x18];
    /* 0x5A */ u8 unk_5A;
    /* 0x5B */ u8 unk_5B;
    /* 0x5C */ u8 pad5C[0x1C];
    /* 0x78 */ u16 unk_78;
} Stats;

typedef union {
    u8 b[8];
    u32 w[2];
} SurfaceBobScrambleBuf;

typedef struct {
    /* 0x00 */ u8 pad0[0x39];
    /* 0x39 */ u8 unk_39;
} TakeHitAttackerVars;

typedef union {
    u8 b[8];
    u32 w[2];
    u16 h[4];
    f32 f[2];
} TakeHitDecodeBuf;

typedef struct {
    /* 0x00 */ u8 pad0[0x34];
    /* 0x34 */ s32 (*unk_34)(void *, s32, s32, s32, s32);
    /* 0x38 */ void (*unk_38)(void *, void *, s32, s32, s32);
} TakeHitHeroVtable;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 pad20[0x14];
    /* 0x34 */ u16 mode_flags;
    /* 0x36 */ u8 unk_36[0x32];
    /* 0x68 */ TakeHitAttackerVars *pvar;
    /* 0x6C */ u8 unk_6C[0x28];
    /* 0x94 */ s8 team;
    /* 0x95 */ u8 unk_95[0x13];
    /* 0xA8 */ u8 hit;
    /* 0xA9 */ u8 padA9;
    /* 0xAA */ s16 oclass;
} TakeHitMoby;

typedef union {
    u8 b[8];
    u32 w[2];
} TargetScoreDecodeBuf;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
} ThranWeaponCharacterUpdateView;

typedef struct {
    /* 0x00 */ vu0_v4 r[3];
} ThrowRotationMatrix;

typedef union {
    u8 b[8];
    u32 w[2];
} ThrowScrambleBuf;

typedef union {
    u8 b[8];
    u32 w[2];
} TryJumpDecodeBuf;

typedef struct {
    /* 0x00 */ u8 pad0[0x34];
    /* 0x34 */ void (*fn34)(void *, s32, s32, s32, s32);
} TryJumpHeroVtable;

typedef struct {
    /* 0x000 */ u8 pad0[0x1A0];
    /* 0x1A0 */ u32 unk_1A0;
} TryJumpPadView;

typedef struct {
    /* 0x0000 */ u8 pad0[0x14];
    /* 0x0014 */ TryJumpHeroVtable *vt;
    /* 0x0018 */ u8 unk_18[0x3CC];
    /* 0x03E4 */ s16 lockon_strafing;
    /* 0x03E6 */ u8 pad3E6;
    /* 0x03E7 */ u8 lockon_strafe_dir;
    /* 0x03E8 */ u8 unk_3E8[0xF28];
    /* 0x1310 */ s32 look_cam_mode;
    /* 0x1314 */ u8 unk_1314[0x6D0];
    /* 0x19E4 */ u8 state;
    /* 0x19E5 */ u8 unk_19E5[0xA83];
    /* 0x2468 */ f32 stick_mag;
    /* 0x246C */ u8 unk_246C[0xC8];
    /* 0x2534 */ TryJumpPadView *unk_2534;
    /* 0x2538 */ u8 unk_2538[0xC];
    /* 0x2544 */ s32 player_index;
} TryJumpHeroView;

typedef struct {
    /* 0x00 */ u8 pad0[0x30];
    /* 0x30 */ void (*unk_30)(void *);
} VT30;

typedef union {
    f32 f[4];
    vu0_q q;
} VectorQuadUnion;

typedef struct {
    /* 0x0000 */ u8 unk_00[0x184];
    /* 0x0184 */ f32 carried_distance;
    /* 0x0188 */ u8 unk_188[0x30];
    /* 0x01B8 */ s32 timer;
    /* 0x01BC */ u8 unk_1BC[0xDC];
    /* 0x0298 */ f32 wall_height;
    /* 0x029C */ f32 unk_29C;
    /* 0x02A0 */ f32 wall_normal_pitch;
    /* 0x02A4 */ u8 unk_2A4;
    /* 0x02A5 */ u8 unk_2A5[0x93F];
    /* 0x0BE4 */ f32 pitch;
    /* 0x0BE8 */ f32 yaw;
    /* 0x0BEC */ u8 unk_BEC[0x614];
    /* 0x1200 */ u8 *target;
    /* 0x1204 */ u8 unk_1204[0x16];
    /* 0x121A */ u8 active;
    /* 0x121B */ u8 unk_121B[0xD];
    /* 0x1228 */ s32 mode;
    /* 0x122C */ u8 unk_122C[0x484];
    /* 0x16B0 */ s32 camera_mode;
    /* 0x16B4 */ u8 unk_16B4[0x62C];
    /* 0x1CE0 */ u8 sound[0x100];
    /* 0x1DE0 */ u8 unk_1DE0[0x7E0];
    /* 0x25C0 */ u8 *moby;
    /* 0x25C4 */ s32 state;
} WrenchThrowHero;

typedef struct {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ unsigned long unk_30;
} ClankSectionControllerUpdateMobyArray;

typedef struct {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ s32 unk_0C;
} ClankSectionMobyUnk68;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} HeroBodyCollideThranContact;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} HeroBodyCollideVidcomicContact;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_q unk_10;
    /* 0x20 */ u8 unk_20[0x4];
    /* 0x24 */ u8 *unk_24;
    /* 0x28 */ u8 unk_28[0xC];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x2];
    /* 0x38 */ unsigned long saved_color;
    /* 0x40 */ u8 unk_40[0x3];
    /* 0x43 */ u8 unk_43;
    /* 0x44 */ u8 unk_44[0x7C];
    /* 0xC0 */ vu0_q unk_C0;
    /* 0xD0 */ vu0_q unk_D0;
    /* 0xE0 */ vu0_q unk_E0;
    /* 0xF0 */ vu0_q unk_F0;
} HeroBodyMobyView;

typedef struct {
    /* 0x0000 */ u8 unk_00[0x1536];
    /* 0x1536 */ s16 unk_1536;
    /* 0x1538 */ u8 unk_1538[0x2];
    /* 0x153A */ s16 unk_153A;
} HeroChangeStateMpRatchet;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_q unk_10;
    /* 0x20 */ u8 unk_20[0x14];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0xBA];
    /* 0xF0 */ vu0_q unk_F0;
} HeroGlowEffectStateEffectView;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0x4C];
} HeroInitMpUnk478Entry;

typedef struct {
    /* 0x0000 */ u8 unk_00[0x1536];
    /* 0x1536 */ s16 unk_1536;
    /* 0x1538 */ u8 unk_1538[0x2];
    /* 0x153A */ s16 unk_153A;
} HeroL39UpdateStateMpRatchet;

typedef struct {
    /* 0x00 */ u8 unk_00[0x3C];
    /* 0x3C */ s32 unk_3C;
} HeroLedgeSearchData;

typedef struct {
    /* 0x000 */ u8 unk_00[0x2B0];
    /* 0x2B0 */ f32 rate;
} HeroPositionZData;

typedef struct {
    /* 0x00 */ u8 unk_00[0x1A];
    /* 0x1A */ s16 unk_1A;
} HeroSlideToTargetPvarsVolume;

typedef struct {
    /* 0x00 */ u8 unk_00[0x86];
    /* 0x86 */ s16 unk_86;
} HeroTargetScoreMpCamTarget;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 target;
} HeroUnk1B30;

typedef struct {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ s32 unk_34;
} HeroUpdateStateFloranaVarsView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ s32 unk_34;
} HeroUpdateStateHolostarVarsView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ s32 unk_34;
} HeroUpdateStateMarcadiaVarsView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ s32 unk_34;
} HeroUpdateStateThranVarsView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ s32 unk_34;
} HeroUpdateStateTyhrranosisVarsView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ s32 unk_34;
} HeroUpdateStateVars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ f32 unk_18;
} HeroUpdateStateVidcomicIAB;

typedef struct {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ s32 unk_34;
} HeroUpdateStateVidcomicVarsView;

typedef struct {
    /* 0x0000 */ u8 unk_00[0x2524];
    /* 0x2524 */ void *unk_2524;
} HeroUpdateTimersGroundGuberUnk2D8;

typedef struct {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ s32 moby_stood_on;
} HeroWallSlideHit;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} HookGadgetHeroFocus;

typedef struct {
    /* 0x000 */ u8 unk_00[0x170];
    /* 0x170 */ vu0_q unk_170;
    /* 0x180 */ vu0_q unk_180;
    /* 0x190 */ vu0_q unk_190;
    /* 0x1A0 */ u8 unk_1A0[0xC];
    /* 0x1AC */ u32 unk_1AC;
} MpHeroNetData;

typedef struct {
    /* 0x000 */ u8 unk_00[0x18F];
    /* 0x18F */ s8 unk_18F;
    /* 0x190 */ u8 unk_190[0xB];
    /* 0x19B */ s8 unk_19B;
} SdaDataView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x78];
    /* 0x78 */ s16 unk_78;
} WrenchSparksVarsView;

#endif
