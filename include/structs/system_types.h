#ifndef STRUCTS_SYSTEM_TYPES_H
#define STRUCTS_SYSTEM_TYPES_H

/* Types that several system files use. */

#include "version.h"
#include "common.h"
#include "vu0.h"
#include "structs/audio_types.h"
#include "structs/globals_save.h"
#include "structs/ui_types.h"

typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ u8 unk_0A[2];
    /* 0x0C */ s16 unk_0C;
} ArmorImageHeader;

typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u8 pa[5];
    /* 0x0F */ u8 unk_0F;
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ s32 unk_14;
} ArmorMobyClass;

typedef struct {
    /* 0x00 */ u8 pad[0x18];
    /* 0x18 */ s32 a;
    /* 0x1C */ u8 unk_1C[0x14];
    /* 0x30 */ s32 b;
} Cache;

typedef struct {
    /* 0x00 */ u8 unk_00[0xB0];
    /* 0xB0 */ vu0_v4 v;
} HeroGravityView;

typedef struct {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ s16 sound_id;
    /* 0x1C */ s32 bank_index;
} Info_3A;

typedef struct {
    /* 0x00 */ char unk_00[0x18];
    /* 0x18 */ f32 float_field;
    /* 0x1C */ char unk_1C[0xC];
    /* 0x28 */ char byte_flag;
} InitContext;

typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 b;
} LevelSelectEntry;

typedef struct {
    /* 0x000 */ u8 unk_00[0x44];
    /* 0x044 */ s16 n;
    /* 0x046 */ u8 p1[0x15A];
    /* 0x1A0 */ void *slot[1];
} SceneMobyList;

typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ u8 unk_06[0x1A];
    /* 0x20 */ s32 unk_20;
} SkyLayer;

typedef struct {
    /* 0x00 */ unsigned long z;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
} SkyTexture;

typedef struct {
    /* 0x00 */ unsigned long tex;
    /* 0x08 */ u16 unk_08;
    /* 0x0A */ u16 unk_0A;
    /* 0x0C */ u16 width;
    /* 0x0E */ u16 height;
} Widget3dTexture;

typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ u8 unk_04[2];
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ u8 unk_0A[2];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ void *unk_10;
    /* 0x14 */ u8 *unk_14;
    /* 0x18 */ Widget3dTexture *unk_18;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 unk_20[4];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
} Widget3dModelDraw;

typedef struct {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ f32 unk_0C;
} WidgetModelHeaderUs;

struct Moby;

typedef struct {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[0x40];
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 size;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ u8 unk_68[0x2C];
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ u8 unk_98[4];
    /* 0x9C */ s32 unk_9C;
    /* 0xA0 */ s32 unk_A0;
    /* 0xA4 */ s32 unk_A4;
} ArchiveChunkDecompressHudHeader;

typedef union {
    struct {
        u8 p[0x1284 + DISC_TOC_SHIFT];
        s32 base;
    } d;
    struct {
        u8 p[0x1E78 + DISC_TOC_SHIFT];
        struct DiscTocUnk1E78 t[1];
    } c;
    struct {
        u8 p[0x224C + DISC_TOC_SHIFT];
        s32 base;
        s32 t[1];
    } g;
    struct {
        u8 p[0x2648 + DISC_TOC_SHIFT];
        s32 t[1][400];
    } a;
    struct {
        u8 p[0x7A04 + DISC_TOC_SHIFT];
        s32 base;
        struct DiscTocUnk1E78 e[1];
    } b;
    struct {
        u8 p[0x921C + DISC_TOC_SHIFT];
        s32 base;
    } h;
} BankLoadStoreCallbackView;

typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ s32 a[16];
} ClampF32BootView;

typedef struct {
    /* 0x0000 */ u8 unk_00[0x79A4 + DISC_TOC_SHIFT];
    /* 0x79A4 */ s32 unk_79A4;
    /* 0x79A8 */ u8 p1[0x10];
    /* 0x79B8 */ s32 unk_79B8;
} CommonBankToc;

typedef struct {
    /* 0x0000 */ u8 pad[0x1284 + DISC_TOC_SHIFT];
    /* 0x1284 */ s32 unk_1284;
    /* 0x1288 */ u8 unk_1288[0xB0];
    /* 0x1338 */ struct DiscTocUnk1338 e[1];
} CutsceneChunkToc;

typedef struct {
    /* 0x00 */ u8 b[8];
} FlareJointIds;

typedef struct {
    /* 0x00 */ vu0_q q[4];
} FlareQuadCorners;

typedef struct {
    /* 0x000 */ u8 unk_00[0x350];
    /* 0x350 */ f32 unk_350;
    /* 0x354 */ f32 unk_354;
    /* 0x358 */ f32 unk_358;
    /* 0x35C */ s32 unk_35C;
} FrontLightBlock;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} FrontPointLight;

typedef struct {
    /* 0x000 */ u8 unk_00[0x18];
    /* 0x018 */ unsigned long unk_18;
    /* 0x020 */ u8 unk_20[0x10];
    /* 0x030 */ vu0_q unk_30;
    /* 0x040 */ u8 unk_40[0x10];
    /* 0x050 */ unsigned long unk_50;
    /* 0x058 */ u8 unk_58[0x68];
    /* 0x0C0 */ vu0_q unk_C0;
    /* 0x0D0 */ u8 unk_D0[0x80];
    /* 0x150 */ s16 unk_150;
    /* 0x152 */ s16 unk_152;
    /* 0x154 */ s16 unk_154;
    /* 0x156 */ s16 unk_156;
    /* 0x158 */ s16 unk_158;
    /* 0x15A */ s16 half_height;
} GfxDrawBuffersView;

typedef struct {
    /* 0x000 */ s32 *position;
    /* 0x004 */ s32 *visibility;
    /* 0x008 */ s32 *fill_color;
    /* 0x00C */ s32 *text_color;
    /* 0x010 */ u8 bracket[0x3C];
    /* 0x04C */ u8 top_piece[0x3C];
    /* 0x088 */ u8 unk_88;
    /* 0x089 */ u8 unk_89[0xFF];
    /* 0x188 */ s32 half_width;
    /* 0x18C */ s32 half_height;
    /* 0x190 */ s32 line_count;
    /* 0x194 */ u8 unk_194[4];
    /* 0x198 */ s32 show_frames;
    /* 0x19C */ u8 unk_19C[8];
    /* 0x1A4 */ s32 unk_1A4;
    /* 0x1A8 */ s32 unk_1A8;
    /* 0x1AC */ s32 unk_1AC;
    /* 0x1B0 */ u8 unk_1B0[4];
    /* 0x1B4 */ s32 text_width;
    /* 0x1B8 */ u8 unk_1B8[0x78];
} GuiMessageBox;

typedef struct {
    /* 0x00 */ u8 pad[0x78];
    /* 0x78 */ s32 heap;
} Heap;

typedef struct {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ s32 hull;
    /* 0x1C */ u8 p1c[0x1C];
    /* 0x38 */ unsigned long unk_38;
} HullScreenState;

typedef struct {
    /* 0x00 */ u8 pad[0x40];
    /* 0x40 */ s32 off;
    /* 0x44 */ s32 size;
} ImgHdr;

typedef struct {
    u8 unk_00[0x1284 + DISC_TOC_SHIFT];
    s32 unk_1284;
    u8 p1[0xAF0];
    struct {
        s32 a;
        s32 b;
    } e[1];
} InitMemSlotsView;

typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 b;
} InitMemorySlotsView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x46];
    /* 0x46 */ u8 unk_46;
} KnockbackTargetClass;

typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 pad10[0xA];
    /* 0x1A */ u16 unk_1A;
    /* 0x1C */ u8 unk_1C[2];
    /* 0x1E */ u8 unk_1E;
    /* 0x1F */ u8 pad1F;
    /* 0x20 */ vu0_v4 unk_20;
} LaunchPadCameraVolume;

typedef struct {
    /* 0x00 */ u8 b[0x60];
} LoadImagePacket;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[0x9F];
    /* 0xC0 */ u8 mtx[0x40];
} Moby_3A;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s16 pad4;
    /* 0x06 */ s16 pad6;
    /* 0x08 */ s16 pad8;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s16 padC;
    /* 0x0E */ s16 padE;
    /* 0x10 */ s16 unk_10;
} MusicReplaceChannel;

typedef struct {
    /* 0x00 */ u8 unk_00[7];
    /* 0x07 */ u8 unk_07;
    /* 0x08 */ u8 unk_08[8];
} MusicStreamState;

typedef struct {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ s32 paint_job;
    /* 0x34 */ u8 unk_34[4];
    /* 0x38 */ unsigned long unk_38;
} PaintScreenState;

typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 offset;
    /* 0x04 */ s16 offset2;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 offset3;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ u32 w;
    /* 0x10 */ u8 pad[0x20];
} PointLightPieceLists;

typedef struct {
    /* 0x00 */ u8 pad0[0x7];
    /* 0x07 */ s8 unk_07;
} QueueUnseenTransitionCutsceneView;

typedef struct {
    /* 0x00 */ s32 off;
    /* 0x04 */ s32 cls;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ u8 remap[0x10];
} SceneClassEntry;

typedef struct {
    /* 0x00 */ u8 *p;
    /* 0x04 */ s32 n;
    /* 0x08 */ u8 unk_08[8];
} SceneClassPacket;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 red;
    /* 0x10 */ s32 green;
    /* 0x14 */ s32 blue;
    /* 0x18 */ f32 fog_near_dist;
    /* 0x1C */ f32 fog_far_dist;
    /* 0x20 */ f32 fog_near_int;
    /* 0x24 */ f32 fog_far_int;
} SceneFogSettings;

typedef struct {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 moby_class_id_index;
    /* 0x20 */ u8 unk_20[0xE];
    /* 0x2E */ s16 unk_2E;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34[4];
    /* 0x38 */ unsigned long unk_38;
} SceneLoadState;

typedef struct {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ f32 unk_24;
} SceneMobyClassScale;

typedef struct {
    /* 0x00 */ s32 oclass;
    /* 0x04 */ f32 position_x;
    /* 0x08 */ f32 position_y;
    /* 0x0C */ f32 position_z;
    /* 0x10 */ f32 rotation_x;
    /* 0x14 */ f32 rotation_y;
    /* 0x18 */ f32 rotation_z;
    /* 0x1C */ f32 scale;
    /* 0x20 */ u8 unk_20[8];
} SceneMobySpawn;

typedef struct {
    /* 0x00 */ s32 off;
    /* 0x04 */ u16 w;
    /* 0x06 */ u8 unk_06[0xA];
} SceneTextureEntry;

typedef struct {
    /* 0x00 */ u8 pad[0x64];
    /* 0x64 */ s32 scene;
    /* 0x68 */ s32 pvar;
} SceneUpdateMobysSceneLoadState;

typedef struct {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ u8 c;
} SceneUpdateMobysSceneMobyClass;

typedef struct {
    /* 0x000 */ u8 unk_00[0x10];
    /* 0x010 */ GsFrameBaseBits unk_10;
    /* 0x020 */ GsDisplayBits q18;
    /* 0x060 */ u8 unk_60[0x10];
    /* 0x070 */ GsGiftagBits t30;
    /* 0x0C0 */ GsFrameBaseBits q40;
    /* 0x0D0 */ unsigned long q48;
    /* 0x0D8 */ unsigned long q50;
    /* 0x0E0 */ unsigned long unk_E0;
    /* 0x0E8 */ u8 unk_E8[0x60];
    /* 0x148 */ GsGiftagBits tC0;
    /* 0x198 */ GsFrameBaseBits qD0;
    /* 0x1A8 */ unsigned long qD8;
    /* 0x1B0 */ unsigned long qE0;
    /* 0x1B8 */ u8 pE8[0x68];
    /* 0x220 */ s16 frame_width;
    /* 0x222 */ s16 frame_height;
    /* 0x224 */ s16 psm;
    /* 0x226 */ s16 h156;
    /* 0x228 */ s16 frame_width2;
    /* 0x22A */ s16 display_height;
    /* 0x22C */ s16 psm2;
    /* 0x22E */ s16 h15E;
    /* 0x230 */ s16 h160;
    /* 0x232 */ s16 h162;
    /* 0x234 */ s16 h164;
    /* 0x236 */ s16 h166;
    /* 0x238 */ s16 display_x;
    /* 0x23A */ s16 display_y;
    /* 0x23C */ s16 zpsm;
    /* 0x23E */ s16 h16E;
    /* 0x240 */ s32 w170;
} SetupFsAaBufferGfxDrawBuffers;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ u8 direction[0x10];
} ShadowCaster;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ void *unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
} ShadowDmaTag;

typedef struct {
    /* 0x00 */ u8 pad[0x84];
    /* 0x84 */ s32 unk_84;
} SkinGetPacketBufferInfo;

typedef struct {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[0x14];
    /* 0x30 */ s32 unk_30;
} SkinGetView;

typedef struct {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ u8 unk_0E[2];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20[1];
} SkyHeader;

typedef struct {
    u8 unk_00[0x1284 + DISC_TOC_SHIFT];
    s32 base;
    u8 p1[0xAD8];
    struct {
        s32 a;
        s32 b;
    } e[1];
} SkyRelocateView;

typedef struct {
    /* 0x00 */ u32 handle;
    /* 0x04 */ Info_3A *info;
    /* 0x08 */ s32 pad08;
    /* 0x0C */ s16 vol;
    /* 0x0E */ u16 cnt;
    /* 0x10 */ u8 state;
    /* 0x11 */ u8 unk_11[2];
    /* 0x13 */ u8 unk_13;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ Moby_3A *moby;
    /* 0x20 */ vu0_v4 pos;
    /* 0x30 */ vu0_v4 offs;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u8 unk_44[8];
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ u8 unk_50[4];
    /* 0x54 */ u8 unk_54[4];
    /* 0x58 */ s32 flags;
    /* 0x5C */ u8 unk_5C[36];
} Slot_3A;

typedef struct {
    u8 pad[0x7A04 + DISC_TOC_SHIFT];
    s32 base;
    struct {
        s32 a;
        s32 b;
    } e[1];
} SoundBankLoadGlobalView;

typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 b;
    /* 0x08 */ s32 c;
    /* 0x0C */ s32 d;
    /* 0x10 */ s32 e;
} SoundReverbParams;

typedef struct {
    /* 0x00 */ u8 pad[0x50];
    /* 0x50 */ f32 angle;
} SoundSlotPan;

typedef struct {
    /* 0x00 */ u8 pad[0x50];
    /* 0x50 */ u8 unk_50;
    /* 0x51 */ u8 unk_51[0x2F];
} SoundSlotState;

typedef struct {
    /* 0x000 */ struct DiscTocUnk1E78 l[0x29];
    /* 0x148 */ s32 pad;
} StreamLanguageSectors;

typedef struct {
    /* 0x00 */ u32 h;
    /* 0x04 */ s16 a;
    /* 0x06 */ s16 b;
    /* 0x08 */ s16 flags;
    /* 0x0A */ s16 st;
    /* 0x0C */ s16 fl;
    /* 0x0E */ u8 unk_0E[2];
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ u8 unk_12[2];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ s32 slot;
    /* 0x24 */ s32 timer;
} StreamUpdateChannel;

typedef struct {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s16 read_state;
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ u8 unk_07;
    /* 0x08 */ s32 sector;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ s32 count;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ void (*unk_18)(s32, s32);
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 unk_20[4];
    /* 0x24 */ s32 sound_id;
    /* 0x28 */ s32 moby;
    /* 0x2C */ s16 state;
    /* 0x2E */ u8 unk_2E[2];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s16 track;
    /* 0x3E */ s16 unk_3E;
    /* 0x40 */ u8 unk_40[4];
    /* 0x44 */ StreamUpdateChannel e[4];
} StreamUpdateState;

typedef struct {
    /* 0x00 */ u8 pad[0x24];
    /* 0x24 */ f32 scale;
} SwivelMobyClass;

typedef struct {
    /* 0x000 */ u8 pad0[0x5A4];
    /* 0x5A4 */ u32 unk_5A4;
} TeleportHelpSlots;

typedef struct {
    /* 0x00 */ vu0_v4 momentum;
    /* 0x10 */ u8 *owner;
    /* 0x14 */ s32 flags;
    /* 0x18 */ u8 type;
    /* 0x19 */ u8 mode;
    /* 0x1A */ u16 target_class;
    /* 0x1C */ f32 damage;
    /* 0x20 */ s32 enabled;
    /* 0x24 */ u8 unk_24[0xC];
} TeleportImpactRecord;

typedef union {
    vu0_q q;
    f32 f[4];
} TeleportVec4;

typedef struct {
    /* 0x00 */ s16 first;
    /* 0x02 */ s16 second;
} TfragTexturePair;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 image_count;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 moby_count;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 count;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ s32 unk_7C;
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ s32 unk_84;
    /* 0x88 */ s32 unk_88;
    /* 0x8C */ s32 unk_8C;
    /* 0x90 */ s32 unk_90;
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ s32 unk_98;
} TransitionSceneHeader;

typedef struct {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ f32 time;
    /* 0x1C */ s32 direction;
    /* 0x20 */ s32 mode;
    /* 0x24 */ f32 speed;
    /* 0x28 */ s8 running;
    /* 0x29 */ u8 unk_29[3];
    /* 0x2C */ s32 target;
    /* 0x30 */ u8 unk_30[0x50];
    /* 0x80 */ s32 interpolator;
    /* 0x84 */ s32 key_count;
} TweenConstructGuiTween;

typedef struct {
    /* 0x00 */ u8 pad[0x30];
    /* 0x30 */ f32 values[4][4];
    /* 0x70 */ f32 times[4];
} TweenConstructGuiTweenKeys;

typedef struct {
    /* 0x0000 */ s32 vol[8];
    /* 0x0020 */ s32 prev[8];
    /* 0x0040 */ u8 unk_40;
    /* 0x0041 */ u8 unk_41;
    /* 0x0042 */ u8 unk_42;
    /* 0x0043 */ u8 unk_43;
    /* 0x0044 */ s32 unk_44;
    /* 0x0048 */ s32 ring_i;
    /* 0x004C */ s32 pad4C;
    /* 0x0050 */ vu0_v4 ring[4];
    /* 0x0090 */ s32 tbl90[6];
    /* 0x00A8 */ s32 unk_A8;
    /* 0x00AC */ s16 state;
    /* 0x00AE */ s16 timer;
    /* 0x00B0 */ s32 padB0;
    /* 0x00B4 */ s32 unk_B4;
    /* 0x00B8 */ u8 unk_B8[8];
    /* 0x00C0 */ Slot_3A slots[52];
    /* 0x1AC0 */ vu0_v4 vecs[6];
    /* 0x1B20 */ s32 unk_1B20;
} UpdateAllPadsView;

typedef struct {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 w;
} __attribute__((aligned(16))) V4_3A;

typedef struct {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 tags;
    /* 0x08 */ s32 block_count;
    /* 0x0C */ s32 rewound_index;
    /* 0x10 */ s32 queued_blocks;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u32 dma;
    /* 0x20 */ u32 tadr;
    /* 0x24 */ u32 saved_in_qwc;
    /* 0x28 */ u32 saved_in_chcr;
    /* 0x2C */ u32 saved_out_madr;
    /* 0x30 */ u32 saved_out_qwc;
    /* 0x34 */ u32 saved_out_chcr;
    /* 0x38 */ u32 saved_bp;
    /* 0x3C */ u32 saved_ipu_ctrl;
    /* 0x40 */ s32 sema;
    /* 0x44 */ s32 active;
} ViBuf;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18[0x28];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
} ViBufAddDmaView;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 tags;
    /* 0x08 */ s32 block_count;
    /* 0x0C */ u8 unk_0C[0xC];
    /* 0x18 */ s32 total_size;
    /* 0x1C */ u8 unk_1C[0x24];
    /* 0x40 */ s32 sema;
    /* 0x44 */ u8 unk_44[4];
    /* 0x48 */ long unk_48;
    /* 0x50 */ s32 timestamps;
    /* 0x54 */ s32 timestamp_capacity;
} ViBufCreateView;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18[0x2C];
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ u8 unk_48[8];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
} ViBufResetView;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 pad[5];
} ViBufSemaParam;

typedef struct {
    /* 0x00 */ s32 base;
    /* 0x04 */ s32 size;
    /* 0x08 */ u32 block_size;
    /* 0x0C */ s32 used;
    /* 0x10 */ s32 count;
    /* 0x14 */ s32 free_list;
} Widget3dArchiveParseView;

typedef struct {
    /* 0x00 */ s32 id;
    /* 0x04 */ s32 model;
} Widget3dArchiveParseWidgetArchiveEntry;

typedef struct {
    /* 0x00 */ u8 *base;
    /* 0x04 */ u32 size;
    /* 0x08 */ s32 block_size;
    /* 0x0C */ u32 used;
    /* 0x10 */ s32 count;
    /* 0x14 */ void **free_list;
} Widget3dArchiveParseWidgetBlockPool;

typedef struct {
    /* 0x00 */ f32 m[16];
} Widget3dBoneMatrix;

typedef struct {
    /* 0x00 */ u8 unk_00[0x16];
    /* 0x16 */ s16 parent;
} Widget3dJoint;

typedef struct {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ f32 scale;
} Widget3dMeasureView;

typedef struct {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s16 bone_count;
    /* 0x06 */ u8 unk_06[2];
    /* 0x08 */ s16 frame_count;
    /* 0x0A */ s16 frame_size;
    /* 0x0C */ u8 unk_0C[0x14];
    /* 0x20 */ u8 *frames;
} Widget3dModelPose;

typedef struct {
    /* 0x00 */ s16 n;
    /* 0x02 */ u8 unk_02[4];
    /* 0x06 */ s16 bone;
    /* 0x08 */ u8 unk_08[8];
} Widget3dVertex;

typedef struct {
    /* 0x00 */ u8 unk_00[0xB0];
    /* 0xB0 */ f32 unk_B0;
    /* 0xB4 */ f32 unk_B4;
} WidgetCameraExtents;

typedef struct {
    /* 0x00 */ long point;
    /* 0x08 */ u8 pad8[8];
} WidgetModelPointBoot;

typedef struct {
    /* 0x00 */ s32 offset;
    /* 0x04 */ u8 unk_04[0x4];
} DataEntry;

typedef struct {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ unsigned long unk_18;
} GfxDrawBuffersDataView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ u16 unk_34;
} LaunchPadUpdateData;

typedef struct {
    /* 0x000 */ u8 unk_00[0x1A4];
    /* 0x1A4 */ u32 unk_1A4;
} PadControlledExhibitUpdateData;

typedef struct {
    /* 0x00 */ u32 handle;
    /* 0x04 */ s16 track;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 state;
    /* 0x0C */ s16 control;
    /* 0x0E */ u8 unk_0E[2];
} StreamPollChannel;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} TeleportDissolveVarsMoby;

typedef struct {
    /* 0x0000 */ u8 unk_00[0x1200];
    /* 0x1200 */ u8 *unk_1200;
    /* 0x1204 */ u8 *unk_1204;
    /* 0x1208 */ u8 *unk_1208;
} TeleportPadUpdateSlotAddr;

typedef struct {
    /* 0x00 */ u8 unk_00[0xD4];
    /* 0xD4 */ u8 *unk_D4;
} TeleportPadUpdateTextures;

typedef struct {
    /* 0x00 */ u8 unk_00[0x1C];
    /* 0x1C */ s32 unk_1C;
} TeleportPadUpdateVars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[8];
    /* 0x1C */ u16 unk_1C;
    /* 0x1E */ u8 unk_1E[0xA];
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 unk_29[0x17];
} TfragRecord;

typedef struct {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s16 width;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 mip_count;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
} TfragTextureEntry;

typedef struct {
    /* 0x00 */ u8 pad[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18[0x28];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u8 pad3[4];
    /* 0x48 */ unsigned long unk_48;
} ViBufEndPutView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x6];
    /* 0x06 */ s16 scratch_index;
} Widget3dMeasureVertex;

#endif
