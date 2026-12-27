#ifndef STRUCTS_RENDER_TYPES_H
#define STRUCTS_RENDER_TYPES_H

/* Types that several render files use. */

#include "common.h"
#include "structs/globals_weapons.h"
#include "structs/text_types.h"
#include "structs/vector.h"
#include "vu0.h"

typedef struct {
    /* 0x00 */ char pad[16];
} __attribute__((aligned(16))) Block16;

typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ u8 unk_20;
} HudSpriteOwner;

typedef struct {
    /* 0x00 */ void (*fn0)(void *);
} Iface;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 pos[0x10];
    /* 0x20 */ u8 unk_20;
} LensFlareSource;

typedef struct {
    /* 0x000 */ u8 unk_00[0x18];
    /* 0x018 */ s16 unk_18;
    /* 0x01A */ u8 unk_1A[0x142];
    /* 0x15C */ s32 unk_15C;
    /* 0x160 */ s32 unk_160;
    /* 0x164 */ s32 unk_164;
    /* 0x168 */ u8 unk_168[0x14];
    /* 0x17C */ s32 unk_17C;
} MemcardState;

typedef struct {
    /* 0x00 */ u8 pad[0x64];
    /* 0x64 */ void (*update)(void *);
    /* 0x68 */ u8 unk_68[0x42];
    /* 0xAA */ s16 oclass;
    /* 0xAC */ u8 unk_AC[0x54];
} OverlayMoby;

typedef struct {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ f32 scale;
} RedGlowClass;

typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ u8 *base;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ s16 unk_18;
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ s16 unk_1C;
    /* 0x1E */ s16 unk_1E;
} SkyCluster;

typedef struct {
    /* 0x00 */ u8 unk_00[0x90];
    /* 0x90 */ u32 unk_90;
    /* 0x94 */ u32 unk_94;
} SoundBankStatus;

typedef struct {
    /* 0x00 */ u8 unk_00[0x86];
    /* 0x86 */ s16 unk_86;
} TrackedCameraMode;

struct BeamHitMoby;
struct GuiTextCenterOnRectView;
struct Moby;
struct ShockwaveRingMobyUs;

typedef struct {
    /* 0x00 */ f32 fwd[4];
    /* 0x10 */ f32 up[4];
    /* 0x20 */ f32 side[4];
    /* 0x30 */ f32 org[4];
} ArcStripBasis;

typedef struct {
    /* 0x00 */ f32 v[4][4];
    /* 0x40 */ u32 col[4];
    /* 0x50 */ f32 uv[4][2];
    /* 0x70 */ unsigned long zero;
    /* 0x78 */ unsigned long texture;
    /* 0x80 */ unsigned long clamp;
    /* 0x88 */ unsigned long prim;
} ArcStripQuad;

typedef struct {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ s32 state;
    /* 0x34 */ u8 unk_34[7];
    /* 0x3B */ u8 unk_3B;
} ArenaResultDrawArenaResultVars;

typedef struct {
    /* 0x00 */ s32 state;
    /* 0x04 */ u8 unk_04[0x30];
    /* 0x34 */ s32 ring_start;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 buffered;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
} AudioDecPcmView;

typedef struct {
    /* 0x00 */ vu0_q v;
    /* 0x10 */ u8 pad10[8];
    /* 0x18 */ u8 unk_18;
    /* 0x1A */ s16 oclass;
    /* 0x1C */ u8 unk_1C[0x14];
} BeamDamageInfo;

typedef struct BeamHitMoby {
    u8 pad0[0x24];
    struct {
        u8 pad[0x46];
        u8 x46;
    } *pclass;
    u8 pad28[0xC];
    u16 flags34;
    u8 pad36[0x32];
    s32 *pvar;
    u8 pad6C[0x3E];
    s16 oclass;
    u8 padAC[0xC];
    struct BeamHitMoby *parent;
    u8 padBC[0x44];
} BeamHitMoby;

typedef struct {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ BeamHitMoby *unk_18;
    /* 0x1C */ s16 unk_1C;
} BeamDamageRecord;

typedef struct {
    /* 0x00 */ void (*unk_00)(void *, void *);
    /* 0x04 */ void (*unk_04)(void *, void *, s32);
} BeamReceiverOps;

typedef struct {
    /* 0x00 */ BeamHitMoby *(*unk_00)(void *, void *);
    /* 0x04 */ s32 (*unk_04)(void *, void *, void *);
} BeamSourceOps;

typedef struct {
    u8 pad0[0x24];
    struct {
        u8 pad[0x10];
        s32 x10;
    } *pclass;
    u8 pad28[0x70];
    s32 collision;
} BeamUpdateHeroMoby;

typedef struct {
    /* 0x00 */ vu0_v4 v[4];
    /* 0x40 */ u32 col[4];
    /* 0x50 */ f32 uv[4][2];
    /* 0x70 */ unsigned long unk_70;
    /* 0x78 */ unsigned long tex0;
    /* 0x80 */ unsigned long unk_80;
    /* 0x88 */ unsigned long gif;
} BigBlastQuad;

typedef struct {
    /* 0x00 */ char pad[48];
} CameraBasis3x4;

typedef struct {
    /* 0x00 */ char pad[48];
} CameraRotationRows;

typedef struct {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 u;
    /* 0x0C */ f32 v;
} DecalCorner;

typedef union {
    vu0_q q;
    Vec4f v;
} DecalVec4;

typedef struct {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ u8 unk_2C[4];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34[4];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ u8 pad40[8];
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
} DrawJitteredSpriteLineView;

typedef struct {
    /* 0x00 */ u8 pad[0x22];
    /* 0x22 */ u16 counter;
} DrawSaveSpinnerAndFadeView;

typedef struct {
    /* 0x00 */ vu0_v4 v;
    /* 0x10 */ u8 unk_10[8];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ s16 oclass;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 unk_24[0xC];
} DropMissileDamageInfoUs;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 unk_21[3];
    /* 0x24 */ u8 *cls;
    /* 0x28 */ u8 unk_28[0x4];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 unk_30[4];
    /* 0x34 */ u16 flags;
    /* 0x36 */ u8 unk_36[0x32];
    /* 0x68 */ u8 *vars;
    /* 0x6C */ u8 unk_6C[0x2C];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 unk_9C[0xE];
    /* 0xAA */ s16 oclass;
    /* 0xAC */ u8 unk_AC[0xC];
    /* 0xB8 */ u8 *owner;
    /* 0xBC */ u8 unk_BC[4];
    /* 0xC0 */ u8 mtx[0x30];
    /* 0xF0 */ f32 rot[4];
} DropMissileMobyUs;

typedef struct {
    u8 pad0[0x8];
    s32 life;
    u8 padC[0x16];
    s16 count;
    s32 color;
    u8 idx[4];
    u8 pad2C[4];
    struct {
        vu0_v4 pos[32];
        vu0_v4 vel[32];
        vu0_v4 g[8][4];
        vu0_v4 rot;
    } set[2];
} GreenOrbLightningBuildView;

typedef struct {
    /* 0x000 */ f32 roll_a;
    /* 0x004 */ f32 roll_b;
    /* 0x008 */ u8 pad8[0x4];
    /* 0x00C */ f32 unk_0C;
    /* 0x010 */ u8 pad10[0x4];
    /* 0x014 */ s16 rebuild_time;
    /* 0x016 */ s16 repeat;
    /* 0x018 */ s16 unk_18;
    /* 0x01A */ s16 unk_1A;
    /* 0x01C */ s32 first_time;
    /* 0x020 */ s16 timer;
    /* 0x022 */ s16 bolt_frames_left;
    /* 0x024 */ u8 unk_24[0x8];
    /* 0x02C */ f32 beam_length;
    /* 0x030 */ u8 pad30[0xC20];
    /* 0xC50 */ vu0_v4 beams[12];
    /* 0xD10 */ f32 beam_spin[12];
} GreenOrbUpdatePvars;

typedef struct {
    /* 0x0000 */ u8 pad[0x25C0];
    /* 0x25C0 */ u8 *player;
} HeroPlayerMobyView;

typedef struct {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ s32 max;
    /* 0x0C */ s32 *unk_0C;
    /* 0x10 */ u8 pad10[0x5C];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ u8 b[2];
    /* 0x72 */ u8 unk_72[2];
    /* 0x74 */ s32 max2;
    /* 0x78 */ u8 unk_78[4];
    /* 0x7C */ s32 unk_7C;
} HudAmmoCounter;

typedef struct {
    /* 0x00 */ s32 off;
    /* 0x04 */ s32 size;
} HudLoadHudBankEntry;

typedef struct {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ HudLoadHudBankEntry e[5];
} HudLoadHudArchive;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 *vt4;
} ImageLoaderView;

typedef struct {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ f32 shadow_dx;
    /* 0x24 */ f32 shadow_dy;
    /* 0x28 */ s32 shadow_color;
    /* 0x2C */ f32 depth;
    /* 0x30 */ u8 unk_30[0x8];
    /* 0x38 */ s32 color;
    /* 0x3C */ u8 unk_3C[0x14];
    /* 0x50 */ ImageLoaderView *loader;
} ImageLoadedWidget;

typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
} ImagePicture;

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ u8 pad10[0x38];
    /* 0x48 */ u16 image;
    /* 0x4A */ u8 unk_4A[4];
    /* 0x4E */ s8 unk_4E;
    /* 0x4F */ u8 pad4F;
    /* 0x50 */ struct GuiTextCenterOnRectView *loader;
} ImageSetWidget;

typedef struct {
    /* 0x00 */ u8 b[0x14];
} ImageUnpackerBoot;

typedef struct {
    /* 0x00 */ u8 pad0[2];
    /* 0x02 */ s16 cnt;
    /* 0x04 */ u8 unk_04[0xC];
    /* 0x10 */ s32 *list;
    /* 0x14 */ u8 pad14[0x1C];
} LevelArea;

typedef struct {
    /* 0x00 */ u8 hdr[0x30];
    /* 0x30 */ LevelArea e[1];
} LevelAreaList;

typedef struct {
    /* 0x00 */ u8 unk_00[7];
    /* 0x07 */ u8 unk_07;
    /* 0x08 */ u8 unk_08[8];
} LevelSwitchDirectView;

typedef struct {
    /* 0x00 */ s32 value;
    /* 0x04 */ void (*init)(s32, s32);
    /* 0x08 */ s32 (*step)();
    /* 0x0C */ void (*event)(s32);
    /* 0x10 */ void (*render)(void);
    /* 0x14 */ void (*finish)(void);
} LevelTransitionCallbacks;

typedef struct {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ u8 unk_30[0x40];
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ s32 unk_84;
    /* 0x88 */ s32 unk_88;
    /* 0x8C */ f32 unk_8C;
} LightBridgeSegmentPvars;

typedef struct {
    /* 0x00 */ u8 pad0[0x8C];
    /* 0x8C */ s32 unk_8C;
    /* 0x90 */ u8 unk_90[0x10];
} LockOnDrawSpritesPalView;

typedef struct {
    /* 0x00 */ DecalVec4 v[4];
    /* 0x40 */ s32 col[4];
    /* 0x50 */ f32 uv[4][2];
    /* 0x70 */ long unk_70;
    /* 0x78 */ long tex0;
    /* 0x80 */ long unk_80;
    /* 0x88 */ long unk_88;
} MegaturretGlowQuad;

typedef struct {
    /* 0x00 */ u16 box_fields[14];
} MpDialogTextBox;

typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 b;
    /* 0x08 */ s32 pad[2];
    /* 0x10 */ s32 counter;
} MpFeedTimer;

typedef struct {
    /* 0x00 */ u8 pad0[0x40];
    /* 0x40 */ s32 unk_40;
} MpStatusMessagesDrawView;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ MpStatusMessagesDrawView *unk_04;
} MpMatchUpdateView;

typedef struct {
    /* 0x000 */ u8 pad[0xd4];
    /* 0x0D4 */ u8 *id;
    /* 0x0D8 */ u8 unk_D8[0xac];
    /* 0x184 */ u8 *textures;
} N60TrailTextureTable;

typedef union {
    u8 b[0x1000];
    s8 c[0x1000];
    s16 h[0x800];
    u16 uh[0x800];
    s32 i[0x400];
    u32 u[0x400];
    f32 f[0x400];
    void *p[0x400];
    long d[0x200];
    vu0_q q[0x100];
} NinjabotPvars;

typedef struct {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ u8 unk_34[0x10];
    /* 0x044 */ u8 unk_44;
    /* 0x045 */ u8 unk_45;
    /* 0x046 */ u8 unk_46;
    /* 0x047 */ u8 unk_47[0x18];
    /* 0x05F */ u8 unk_5F;
    /* 0x060 */ u8 unk_60[0x10];
    /* 0x070 */ f32 unk_70;
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ f32 unk_7C;
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ u8 unk_84[0x18];
    /* 0x09C */ f32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ f32 unk_A4;
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ u8 unk_AC[0xB4];
    /* 0x160 */ u8 unk_160[0x16];
    /* 0x176 */ u8 unk_176;
    /* 0x177 */ u8 unk_177[0x32];
    /* 0x1A9 */ s8 unk_1A9;
    /* 0x1AA */ u8 unk_1AA[0xE];
    /* 0x1B8 */ f32 unk_1B8;
    /* 0x1BC */ f32 unk_1BC;
    /* 0x1C0 */ u8 unk_1C0[0x60];
    /* 0x220 */ f32 unk_220;
    /* 0x224 */ f32 unk_224;
    /* 0x228 */ f32 unk_228;
    /* 0x22C */ u8 unk_22C[0x4];
    /* 0x230 */ void *unk_230;
    /* 0x234 */ s16 unk_234;
    /* 0x236 */ u8 unk_236[0x9A];
    /* 0x2D0 */ s32 unk_2D0;
    /* 0x2D4 */ u8 unk_2D4[0x2];
    /* 0x2D6 */ s16 unk_2D6;
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ void *unk_2DC;
    /* 0x2E0 */ void *unk_2E0;
    /* 0x2E4 */ s32 unk_2E4;
    /* 0x2E8 */ u8 pad_2E8[0x4];
    /* 0x2EC */ s32 unk_2EC;
    /* 0x2F0 */ s32 unk_2F0;
    /* 0x2F4 */ s32 unk_2F4;
    /* 0x2F8 */ f32 unk_2F8;
    /* 0x2FC */ f32 unk_2FC;
    /* 0x300 */ u8 pad_300[0x8];
    /* 0x308 */ f32 unk_308;
    /* 0x30C */ f32 unk_30C;
    /* 0x310 */ s32 unk_310;
    /* 0x314 */ s32 unk_314;
    /* 0x318 */ u8 unk_318[0x8];
    /* 0x320 */ s32 unk_320;
    /* 0x324 */ s32 unk_324;
    /* 0x328 */ s32 unk_328;
    /* 0x32C */ s32 unk_32C;
    /* 0x330 */ s32 unk_330;
    /* 0x334 */ s32 unk_334;
    /* 0x338 */ s32 unk_338;
    /* 0x33C */ s32 unk_33C;
    /* 0x340 */ vu0_q unk_340;
    /* 0x350 */ u8 unk_350[0x4];
    /* 0x354 */ f32 unk_354;
    /* 0x358 */ u8 unk_358[0x8];
    /* 0x360 */ u8 unk_360[0x50];
    /* 0x3B0 */ void *unk_3B0;
    /* 0x3B4 */ u8 unk_3B4[0x51C];
    /* 0x8D0 */ s32 unk_8D0;
    /* 0x8D4 */ u8 unk_8D4[0x2];
    /* 0x8D6 */ u8 unk_8D6[0x2];
    /* 0x8D8 */ s32 unk_8D8;
    /* 0x8DC */ s32 unk_8DC;
    /* 0x8E0 */ s32 unk_8E0;
    /* 0x8E4 */ u8 unk_8E4[0x4];
    /* 0x8E8 */ s32 unk_8E8;
    /* 0x8EC */ u8 unk_8EC[0x1C];
    /* 0x908 */ s32 unk_908;
    /* 0x90C */ s32 unk_90C;
    /* 0x910 */ u8 pad_910[0x8];
    /* 0x918 */ f32 unk_918;
    /* 0x91C */ u8 unk_91C[0x4];
    /* 0x920 */ vu0_q unk_920;
    /* 0x930 */ s32 unk_930;
    /* 0x934 */ u8 unk_934[0x10];
    /* 0x944 */ s32 unk_944;
    /* 0x948 */ s32 unk_948;
    /* 0x94C */ s32 unk_94C;
    /* 0x950 */ s32 unk_950;
    /* 0x954 */ u8 unk_954[0x4];
    /* 0x958 */ s32 unk_958;
    /* 0x95C */ s32 unk_95C;
    /* 0x960 */ f32 unk_960;
    /* 0x964 */ f32 unk_964;
    /* 0x968 */ u8 unk_968[0x8];
    /* 0x970 */ s32 unk_970;
    /* 0x974 */ s32 unk_974;
    /* 0x978 */ u8 unk_978[0x8];
    /* 0x980 */ vu0_q unk_980;
    /* 0x990 */ u8 unk_990[0x10];
    /* 0x9A0 */ u8 unk_9A0[0x50];
    /* 0x9F0 */ s32 unk_9F0;
    /* 0x9F4 */ u8 unk_9F4[0x60C];
} NinjabotPvarsRecord;

typedef struct {
    /* 0x000 */ LensFlareSource *obj;
    /* 0x004 */ s32 state;
    /* 0x008 */ f32 unk_08;
    /* 0x00C */ s32 unk_0C;
    /* 0x010 */ s16 unk_10[16];
    /* 0x030 */ s16 unk_30[16];
    /* 0x050 */ s32 unk_50[16];
    /* 0x090 */ f32 unk_90[16];
    /* 0x0D0 */ f32 unk_D0[16];
} OcclusionCellLookupLensFlare;

typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ u16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ u16 unk_12;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ s16 unk_18;
    /* 0x1A */ s16 unk_1A;
} OverlayBoxLayout;

typedef struct {
    /* 0x00 */ u8 pad[8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
} OverlayCardState;

typedef struct {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 angles;
    /* 0x20 */ vu0_v4 start_position;
    /* 0x30 */ vu0_v4 angles2;
    /* 0x40 */ s32 state;
    /* 0x44 */ s32 input_delay;
    /* 0x48 */ u8 unk_48[0xC];
    /* 0x54 */ s32 arg;
    /* 0x58 */ s32 step;
    /* 0x5C */ s32 unk_5C[4];
    /* 0x6C */ s32 unk_6C[4];
    /* 0x7C */ s16 hide_frames;
    /* 0x7E */ s16 no_dim;
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ s16 answer;
    /* 0x86 */ u8 unk_86[0x2];
    /* 0x88 */ s32 flag;
    /* 0x8C */ u8 unk_8C[0x8];
    /* 0x94 */ s32 unk_94;
} OverlayDrawMpDialogOverlay;

typedef struct {
    /* 0x00 */ u8 pad0[0x40];
    /* 0x40 */ s32 state;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ u8 unk_48[0x10];
    /* 0x58 */ s32 state2;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ u8 unk_64[0x18];
    /* 0x7C */ s16 unk_7C;
    /* 0x7E */ s16 unk_7E;
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ u8 unk_84[0x14];
} OverlayDrawOverlayDialog;

typedef struct {
    /* 0x00 */ f32 pos[4];
    /* 0x10 */ f32 vel[4];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 angle;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ s32 color0;
    /* 0x30 */ s32 color1;
    /* 0x34 */ s32 time0;
    /* 0x38 */ s32 time1;
    /* 0x3C */ s32 flags;
    /* 0x40 */ s32 time2;
    /* 0x44 */ s32 time3;
    /* 0x48 */ u8 unk_48[4];
    /* 0x4C */ s32 kind;
} ParticleTemplate;

typedef struct {
    /* 0x00 */ u8 *image;
    /* 0x04 */ u8 *image2;
    /* 0x08 */ u8 unk_08[0xC];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[0x10];
    /* 0x2C */ s32 dbp;
    /* 0x30 */ u8 unk_30[0xC];
    /* 0x3C */ s32 dbw;
    /* 0x40 */ u8 unk_40[0xC];
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 unk_50;
} PifUploadState;

typedef struct {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ f32 unk_54;
} QuickSelectCameraOrbitQuickSelectOrbit;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_q pos;
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 unk_21[3];
    /* 0x24 */ RedGlowClass *cls;
    /* 0x28 */ u8 unk_28[4];
    /* 0x2C */ f32 scale;
    /* 0x30 */ u8 pad30[4];
    /* 0x34 */ u16 flags;
    /* 0x36 */ u8 unk_36[0x62];
    /* 0x98 */ s32 data;
    /* 0x9C */ u8 unk_9C[0x24];
    /* 0xC0 */ vu0_q rot[3];
    /* 0xF0 */ f32 angles[4];
} RedGlowMoby;

typedef struct {
    /* 0x000 */ vu0_v4 v[64];
    /* 0x400 */ vu0_v4 w[8][4];
    /* 0x600 */ vu0_v4 ang;
} RedOrbBoltSet;

typedef struct {
    /* 0x000 */ u8 pad0[0x8];
    /* 0x008 */ s32 unk_08;
    /* 0x00C */ u8 unk_0C[0x16];
    /* 0x022 */ s16 count;
    /* 0x024 */ s32 color;
    /* 0x028 */ u8 idx[4];
    /* 0x02C */ u8 unk_2C[4];
    /* 0x030 */ RedOrbBoltSet set[2];
} RedOrbBoltVars;

typedef struct {
    u8 pad0[0x8];
    s32 unk_08;
    u8 padC[0x16];
    s16 count;
    s32 color;
    u8 idx[4];
    u8 pad2C[4];
    struct {
        vu0_v4 v[64];
        vu0_v4 sel[4];
        vu0_v4 g[7][4];
        u8 pad600[0x10];
    } set[2];
} RedOrbWarpDrawView;

typedef struct {
    /* 0x00 */ vu0_v4 pos;
    /* 0x10 */ vu0_v4 v;
    /* 0x20 */ s32 state;
    /* 0x24 */ s32 timer;
} RefractorBeam;

typedef struct {
    /* 0x00 */ vu0_v4 pos[4];
    /* 0x40 */ u32 rgba[4];
    /* 0x50 */ f32 uv[4][2];
    /* 0x70 */ unsigned long count;
    /* 0x78 */ unsigned long tex;
    /* 0x80 */ unsigned long tex0;
    /* 0x88 */ unsigned long alpha;
} RefractorFlashQuad;

typedef struct {
    /* 0x00 */ void *unk_00;
    /* 0x04 */ void *unk_04;
    /* 0x08 */ void *unk_08;
    /* 0x0C */ u8 unk_0C[0xC];
    /* 0x18 */ s32 saved;
} RenderFrameView;

typedef struct {
    /* 0x000 */ u8 pad[0x40];
    /* 0x040 */ f32 phase;
    /* 0x044 */ f32 radius;
    /* 0x048 */ u8 unk_48[0x28];
    /* 0x070 */ f32 a;
    /* 0x074 */ f32 b;
    /* 0x078 */ f32 angle;
    /* 0x07C */ f32 angle2;
    /* 0x080 */ u8 unk_80[0x20];
    /* 0x0A0 */ vu0_v4 direction[24];
    /* 0x220 */ vu0_v4 result[24];
    /* 0x3A0 */ f32 angles[24];
} RiftCloseDrawState;

typedef struct {
    /* 0x00 */ vu0_v4 v[4];
    /* 0x40 */ u32 color[4];
    /* 0x50 */ f32 uv[4][2];
    /* 0x70 */ unsigned long unk_70;
    /* 0x78 */ u8 unk_78[0x10];
    /* 0x88 */ unsigned long tag;
} RiftLensPacket;

typedef struct {
    /* 0x000 */ u8 pad0[0x40];
    /* 0x040 */ f32 phase;
    /* 0x044 */ f32 radius;
    /* 0x048 */ u8 unk_48[0x20];
    /* 0x068 */ f32 scale;
    /* 0x06C */ u8 unk_6C[4];
    /* 0x070 */ f32 a;
    /* 0x074 */ f32 b;
    /* 0x078 */ f32 angle;
    /* 0x07C */ f32 angle2;
    /* 0x080 */ f32 openness;
    /* 0x084 */ u8 unk_84[4];
    /* 0x088 */ f32 spin;
    /* 0x08C */ u8 unk_8C[0x14];
    /* 0x0A0 */ vu0_v4 direction[24];
    /* 0x220 */ vu0_v4 result[24];
    /* 0x3A0 */ f32 angles[24];
} RiftPvars;

typedef struct {
    /* 0x00 */ s32 w;
    /* 0x04 */ s32 h;
} ScreenExtent;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u32 color;
    /* 0x08 */ unsigned long blend;
} ScreenFill;

typedef struct {
    /* 0x00 */ vu0_v4 v[4];
    /* 0x40 */ s32 col[4];
    /* 0x50 */ f32 uv[4][2];
    /* 0x70 */ long zero;
    /* 0x78 */ long tex;
    /* 0x80 */ long prim;
    /* 0x88 */ long mode;
} SearchlightQuadPacket;

typedef struct {
    /* 0x000 */ u8 pad0[0x340];
    /* 0x340 */ u8 *pts[16];
    /* 0x380 */ u8 unk_380[0x40];
    /* 0x3C0 */ s32 ids[5];
} SharpshooterPointLists;

typedef struct {
    /* 0x00 */ vu0_v4 dir;
    /* 0x10 */ u8 *source;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 oclass;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ s32 unk_20;
} SmallMissileHit;

typedef struct {
    /* 0x00 */ s32 v[2];
} SmallMissileSmokePair;

typedef union {
    struct {
        vu0_v4 a;
        vu0_v4 aim;
        vu0_v4 dir;
    } v;
    struct {
        vu0_v4 a;
        SmallMissileHit hit;
    } h;
    struct {
        vu0_v4 a;
        SmallMissileSmokePair pair;
    } t;
} ShieldShellDrawInfo;

typedef struct ShockwaveRingMobyUs {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_q pos;
    /* 0x20 */ s8 state;
    /* 0x21 */ u8 unk_21[0xB];
    /* 0x2C */ f32 scale;
    /* 0x30 */ u8 update_dist;
    /* 0x31 */ u8 in_view;
    /* 0x32 */ u16 draw_dist;
    /* 0x34 */ u8 unk_34[0x4];
    /* 0x38 */ unsigned long light;
    /* 0x40 */ u8 pad40[0x28];
    /* 0x68 */ void *pvar;
    /* 0x6C */ u8 unk_6C[0x4C];
    /* 0xB8 */ struct ShockwaveRingMobyUs *parent;
    /* 0xBC */ u8 unk_BC[0x3C];
    /* 0xF8 */ f32 rotz;
} ShockwaveRingMobyUs;

typedef struct {
    /* 0x00 */ vu0_q pos;
    /* 0x10 */ u8 pad10[0x8];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ u8 pad20[0x10];
    /* 0x30 */ vu0_q dir;
} ShockwaveRingVarsUs;

typedef struct {
    /* 0x00 */ u16 pad;
    /* 0x02 */ u16 flags;
} SkyDrawShellTexturedView;

typedef struct {
    /* 0x00 */ s16 n;
    /* 0x02 */ u16 flags;
    /* 0x04 */ u8 pad[0xC];
    /* 0x10 */ SkyCluster items[1];
} SkyShell;

typedef struct {
    /* 0x00 */ f32 v[4][4];
    /* 0x40 */ s32 col[4];
    /* 0x50 */ f32 q[8];
    /* 0x70 */ long unk_70;
    /* 0x78 */ long tex0;
    /* 0x80 */ long unk_80;
    /* 0x88 */ long unk_88;
} SpinningDecalPacket;

typedef struct {
    /* 0x00 */ u8 pad[0x24];
    /* 0x24 */ f32 scale;
} SpinningTrapClass;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_q pos;
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 unk_21[3];
    /* 0x24 */ SpinningTrapClass *cls;
    /* 0x28 */ u8 unk_28[4];
    /* 0x2C */ f32 scale;
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u16 unk_32;
    /* 0x34 */ u8 unk_34[4];
    /* 0x38 */ unsigned long flags38;
    /* 0x40 */ u8 unk_40[0x28];
    /* 0x68 */ void *vars;
    /* 0x6C */ u8 unk_6C[0x84];
    /* 0xF0 */ vu0_q rot;
} SpinningTrapMoby;

typedef struct {
    /* 0x00 */ void *unk_00;
    /* 0x04 */ void (*cb)(void *);
    /* 0x08 */ u8 unk_08[8];
    /* 0x10 */ u8 layer[0x40];
    /* 0x50 */ u8 unk_50[0x10];
    /* 0x60 */ SpinningTrapMoby *child;
} SpinningTrapInitVars;

typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 b;
} StructureDrawSparklesStructureSparkleColours;

typedef struct {
    /* 0x00 */ s16 start;
    /* 0x02 */ s16 end;
    /* 0x04 */ s16 text[7];
} SubtitleCue;

typedef struct {
    /* 0x00 */ f32 u;
    /* 0x04 */ f32 v;
} SuckArcUv;

typedef struct {
    /* 0x0000 */ u8 pad0[0x6C0];
    /* 0x06C0 */ struct CameraForward aim_matrix;
    /* 0x06F0 */ u8 unk_6F0[0x1ED0];
    /* 0x25C0 */ struct Moby *body_moby;
    /* 0x25C4 */ s32 state;
    /* 0x25C8 */ u8 unk_25C8[0x2AC];
    /* 0x2874 */ s16 gun_points_up;
} SuckHeroView;

typedef struct {
    /* 0x00 */ s16 ring;
    /* 0x02 */ s16 seg;
    /* 0x04 */ f32 dist;
    /* 0x08 */ u8 pad8[4];
    /* 0x0C */ s32 fast;
    /* 0x10 */ f32 t;
    /* 0x14 */ f32 rate;
    /* 0x18 */ f32 speed;
    /* 0x1C */ u8 *part;
} SuckVortexBolt;

typedef struct {
    /* 0x000 */ u8 pad0[0x1A4];
    /* 0x1A4 */ u8 *table;
} SuckVortexRefractDrawParticleTextureTable;

typedef struct {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ u8 *unk_14;
    /* 0x18 */ f32 angle;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 *unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u32 unk_30;
} SwingshotCableDrawSwingshotCableVars;

typedef union {
    u8 b[8];
    u32 w[2];
} SwingshotUpdateView;

typedef union {
    vu0_v4 v;
    SwingshotUpdateView buf;
} SwingshotCableDrawView;

typedef struct {
    /* 0x00 */ vu0_v4 v[4];
    /* 0x40 */ u32 col[4];
    /* 0x50 */ f32 uv[4][2];
    /* 0x70 */ unsigned long tag[4];
} SwingshotCableQuad;

typedef struct {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ f32 unk_04;
} SwingshotClawFlight;

typedef struct {
    /* 0x00 */ vu0_v4 v[3];
} SwingshotRotation;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 pad20[0x14];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x32];
    /* 0x68 */ SwingshotClawFlight *claw_pvars;
    /* 0x6C */ u8 unk_6C[0x54];
    /* 0xC0 */ SwingshotRotation m;
} SwingshotClawInstance;

typedef struct {
    /* 0x00 */ u8 pad0[0x34];
    /* 0x34 */ void (*fn34)(void *, s32, s32, s32, s32);
} SwingshotHeroVtable;

typedef struct {
    /* 0x0000 */ u8 pad0[0x14];
    /* 0x0014 */ SwingshotHeroVtable *vt;
    /* 0x0018 */ u8 unk_18[0x168];
    /* 0x0180 */ u8 unk_180[0x170];
    /* 0x02F0 */ s32 unk_2F0;
    /* 0x02F4 */ u8 unk_2F4[0x17C];
    /* 0x0470 */ s32 unk_470;
    /* 0x0474 */ u8 unk_474[0x19C];
    /* 0x0610 */ f32 unk_610;
    /* 0x0614 */ u8 unk_614[0xFCC];
    /* 0x15E0 */ u8 *unk_15E0;
    /* 0x15E4 */ u8 *unk_15E4;
    /* 0x15E8 */ u8 unk_15E8[0x4];
    /* 0x15EC */ s16 unk_15EC;
    /* 0x15EE */ u8 unk_15EE[0x3F6];
    /* 0x19E4 */ u8 scrambled;
    /* 0x19E5 */ u8 unk_19E5[0x2F];
    /* 0x1A14 */ u8 unk_1A14;
    /* 0x1A15 */ u8 unk_1A15[0x2B];
    /* 0x1A40 */ u8 unk_1A40;
    /* 0x1A41 */ u8 unk_1A41[0xA47];
    /* 0x2488 */ s16 unk_2488;
    /* 0x248A */ u8 unk_248A[0x3F];
    /* 0x24C9 */ u8 player;
} SwingshotHero;

typedef struct {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ SwingshotClawInstance *unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ SwingshotHero *player;
} SwingshotVars;

typedef struct {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 unk_21[0x13];
    /* 0x34 */ u8 unk_34;
    /* 0x35 */ u8 unk_35[0x2B];
    /* 0x60 */ u8 unk_60;
    /* 0x61 */ u8 unk_61[0x7];
    /* 0x68 */ SwingshotVars *unk_68;
    /* 0x6C */ u8 unk_6C[0x54];
    /* 0xC0 */ SwingshotRotation m;
} SwingshotMoby;

typedef struct {
    /* 0x00 */ Vec4f v;
    /* 0x10 */ vu0_q unk_10;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 angle;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
} ThrusterFlameParticle;

typedef struct {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ s16 mode;
    /* 0x22 */ s16 index;
    /* 0x24 */ u8 unk_24[8];
    /* 0x2C */ s16 zero;
    /* 0x2E */ s16 value;
    /* 0x30 */ u8 pad30[0x34];
    /* 0x64 */ s32 slot;
} TransitionDrawOverlayState;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u32 unk_10;
} TransitionDrawOverlayView;

typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s32 unk_08;
} TransitionDrawSceneGsBufferAddresses;

typedef union {
    f32 f[4];
    s32 i[4];
    s8 c[16];
    u8 b[16];
    s16 h[8];
    u16 uh[8];
    vu0_q q;
} __attribute__((aligned(16))) WalkerThrowerUpdateView;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
} DmaPacketCursorData;

typedef struct {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ unsigned long unk_18;
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ vu0_q unk_30;
    /* 0x40 */ u8 unk_40[0x10];
    /* 0x50 */ unsigned long unk_50;
    /* 0x58 */ u8 unk_58[0x68];
    /* 0xC0 */ vu0_q unk_C0;
} GfxDrawBuffersData;

typedef struct {
    /* 0x00 */ u8 pad0[0x1A];
    /* 0x1A */ u16 unk_1A;
    /* 0x1C */ u8 unk_1C[4];
} LitTieBoundsMp;

typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ u8 *base;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ s16 unk_18;
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ s16 unk_1C;
    /* 0x1E */ s16 unk_1E;
} NoZwriteBatchItem;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
} PacketWritePtrData;

typedef struct {
    /* 0x000 */ u8 unk_00[0x170];
    /* 0x170 */ u8 *unk_170;
    /* 0x174 */ u8 unk_174[0x10];
    /* 0x184 */ u8 *unk_184;
} ParticleTextureListsData;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 point;
} SharpshooterPointListsPts;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
} SwingshotCableDrawSwingshotCableVarsUnk14;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
} SwingshotHeroUnk15E4;

#endif
