#ifndef STRUCTS_GAMEPLAY_TYPES_H
#define STRUCTS_GAMEPLAY_TYPES_H

/* Types that several gameplay files use. */

#include "common.h"
#include "vu0.h"
#include "structs/collision_types.h"
#include "structs/hero_types.h"
#include "structs/vector.h"

struct Moby;

typedef struct {
    /* 0x00 */ u8 pad[148];
    /* 0x94 */ u8 *(*fn)(u8 *);
} ActorClassTable;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ void *collision;
    /* 0x14 */ u8 pad14[0x32];
    /* 0x46 */ u8 unk_46;
} AimMobyClass;

typedef struct {
    /* 0x00 */ s32 id;
    /* 0x04 */ s32 val;
    /* 0x08 */ s32 idx;
    /* 0x0C */ s32 pad;
} ArmorListRow;

typedef struct {
    /* 0x000 */ u8 pad0[320];
    /* 0x140 */ ArmorListRow items[96];
    /* 0x740 */ s32 count;
} ArmorList;

typedef struct {
    /* 0x00 */ s32 v[5];
} ArmorPriceTable;

typedef struct {
    /* 0x00 */ u8 *p;
    /* 0x04 */ s32 eos;
    /* 0x08 */ s32 error;
    /* 0x0C */ s32 inf;
    /* 0x10 */ s32 tag;
    /* 0x14 */ s32 xclass;
    /* 0x18 */ s64 slen;
    /* 0x20 */ u8 *max;
    /* 0x24 */ u8 *q;
    /* 0x28 */ u8 **cursor;
    /* 0x2C */ s32 line;
} Asn1Ctx;

typedef struct {
    /* 0x00 */ s32 length;
    /* 0x04 */ s32 type;
    /* 0x08 */ u8 *data;
} Asn1String;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ void *collision;
    /* 0x14 */ u8 pad14[0x32];
    /* 0x46 */ u8 unk_46;
} AutoAimMobyClass;

typedef struct {
    /* 0x00 */ s32 start;
    /* 0x04 */ s32 end;
} ChecksumRegion;

typedef struct CryptoHandle {
    /* 0x00 */ u8 pad[0x30];
    /* 0x30 */ s32 *a;
    /* 0x34 */ struct CryptoHandle *b;
} CryptoHandle;

typedef struct {
    /* 0x00 */ u8 pad0[32];
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 unk_21[16];
    /* 0x31 */ u8 state2;
    /* 0x32 */ u8 unk_32[2];
    /* 0x34 */ u16 mode_flags;
} CutsceneHiddenMoby;

typedef struct {
    /* 0x00 */ u8 active;
    /* 0x01 */ u8 pad[0xEF];
} Ent4B6DF8;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 arr_index;
} GadgetReadJob;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
} GadgetSoundDma;

typedef struct {
    /* 0x00 */ s32 element_id;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 kind;
    /* 0x0C */ s32 color;
    /* 0x10 */ u8 pad[32];
} GuiTableElement;

typedef struct {
    /* 0x00 */ s32 port;
    /* 0x04 */ s32 slot;
    /* 0x08 */ s32 type;
    /* 0x0C */ s32 free;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s16 unk_18;
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 total;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 size;
    /* 0x2C */ s32 size2;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34[0x18];
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ u8 unk_50[0x18];
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ u8 unk_6C[0x18];
    /* 0x84 */ s32 unk_84;
    /* 0x88 */ u8 unk_88[0x18];
} MemcardPortState;

typedef struct {
    /* 0x00 */ s32 port;
    /* 0x04 */ s32 slot;
    /* 0x08 */ s32 type;
    /* 0x0C */ s32 free;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 format;
    /* 0x18 */ s16 counter;
    /* 0x1A */ s16 save_file;
    /* 0x1C */ s32 counter2;
    /* 0x20 */ s32 total;
    /* 0x24 */ s32 counter3;
    /* 0x28 */ s32 transfer_size;
    /* 0x2C */ s32 transfer_size2;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34[0x18];
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ u8 unk_50[0x18];
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ u8 unk_6C[0x18];
    /* 0x84 */ s32 unk_84;
    /* 0x88 */ u8 unk_88[0x18];
} MemcardSlot;

typedef struct {
    /* 0x00 */ f32 w[0x1C];
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ void *owner;
    /* 0x78 */ s16 unk_78;
    /* 0x7A */ s16 unk_7A;
    /* 0x7C */ f32 damage;
} ObaniShockwave;

typedef struct {
    /* 0x00 */ s16 a;
    /* 0x02 */ s16 b;
    /* 0x04 */ f32 c;
    /* 0x08 */ s32 d;
    /* 0x0C */ s32 e;
    /* 0x10 */ s32 f;
    /* 0x14 */ void *g;
} ParticleEmitter;

typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ s32 size;
    /* 0x08 */ u8 d[0x40];
} SaveChunk;

typedef struct {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ u8 unk_1C[0x14];
} ShotDamageHeaderView;

typedef struct {
    /* 0x00 */ u8 b[0x80];
} Snd80;

typedef struct {
    /* 0x00 */ u8 pad[0x90];
    /* 0x90 */ s32 slots[6];
} SoundStateBankHandles;

typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ f32 size_growth;
    /* 0x08 */ f32 base_size;
    /* 0x0C */ f32 ac;
    /* 0x10 */ f32 b0;
    /* 0x14 */ s32 color;
    /* 0x18 */ s32 end_rgba;
    /* 0x1C */ s32 bc;
} SparkParams;

typedef struct {
    /* 0x00 */ s32 id;
    /* 0x04 */ u8 unk_04[0x1C];
    /* 0x20 */ s32 cnt20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 pad30[0x10];
    /* 0x40 */ s32 cnt40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 flag50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
} SplashEmitterVars;

typedef struct {
    /* 0x00 */ f32 unk_00[3];
    /* 0x0C */ f32 unk_0C[3];
    /* 0x18 */ f32 unk_18[3];
    /* 0x24 */ f32 unk_24[3];
    /* 0x30 */ f32 unk_30[3];
    /* 0x3C */ f32 unk_3C[3];
    /* 0x48 */ u8 unk_48[0x8];
    /* 0x50 */ vu0_q unk_50;
    /* 0x60 */ vu0_q unk_60;
    /* 0x70 */ u8 unk_70[0x10];
} StormArcWobble;

typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 b;
    /* 0x08 */ s32 c;
} StormTargetFilter;

typedef struct {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ f32 unk_24;
} TitaniumBoltClass;

typedef struct {
    /* 0x00 */ s32 red;
    /* 0x04 */ s32 green;
    /* 0x08 */ s32 blue;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
} TransitionFogSettingsMp;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 class_id;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ u8 remap[0x10];
} TransitionMobyClassEntryMp;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ s32 image_count;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u8 unk_2C[4];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34[4];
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
    /* 0x6C */ u8 unk_6C[0x28];
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ s32 unk_98;
} TransitionSceneHeaderMp;

typedef struct {
    /* 0x00 */ u8 unk_00[0x2E];
    /* 0x2E */ s16 unk_2E;
    /* 0x30 */ u8 unk_30[8];
    /* 0x38 */ unsigned long unk_38;
} TransitionStateSceneMp;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ u8 unk_06[0xA];
} TransitionTextureEntryMp;

typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05[11];
    /* 0x10 */ u8 b16;
    /* 0x11 */ u8 unk_11[2];
    /* 0x13 */ u8 b19;
} VendorFlagRow;

typedef struct {
    /* 0x000 */ u8 unk_00[320];
    /* 0x140 */ VendorFlagRow e[76];
    /* 0x730 */ u8 p1[0x10];
    /* 0x740 */ s32 count;
    /* 0x744 */ u8 p2[44];
    /* 0x770 */ s32 f1904;
    /* 0x774 */ u8 p3[4];
    /* 0x778 */ s32 f1912;
} VendorFlagScreen;

typedef struct {
    /* 0x00 */ int key;
    /* 0x04 */ int off;
} VendorItemLevel;

typedef struct {
    /* 0x00 */ s16 h[4];
} ZapStrandTimers;

typedef struct {
    /* 0x00 */ vu0_q q;
} vu0_s;

struct BaseStructureGuber;
struct CanisterMoby;
struct DroidSpawnerMsg;
struct GalacticRangerOrderMoby;
struct MpHero;
struct PhoenixFollowerPvars;
struct ShotgunPlayer;

typedef struct AgentOfDoomMoby AgentOfDoomMoby;
typedef union SoldierBotL20AlertGroupView SoldierBotL20AlertGroupView;

typedef struct {
    /* 0x00 */ u8 *p;
    /* 0x04 */ s32 eos;
    /* 0x08 */ s32 error;
    /* 0x0C */ s32 inf;
    /* 0x10 */ s32 tag;
    /* 0x14 */ s32 xclass;
    /* 0x18 */ long slen;
    /* 0x20 */ u8 *max;
    /* 0x24 */ u8 *q;
} ASN1_CTX;

typedef union {
    vu0_q pos;
    f32 f[4];
} AgentOfDoomVector;

typedef struct {
    /* 0x000 */ u8 pad0[0x64];
    /* 0x064 */ f32 unk_64;
    /* 0x068 */ u8 unk_68[0xCC];
    /* 0x134 */ u8 goal[0xC];
    /* 0x140 */ AgentOfDoomMoby *moby;
    /* 0x144 */ u8 unk_144[0xC];
    /* 0x150 */ s32 unk_150;
    /* 0x154 */ u8 unk_154[0xC];
    /* 0x160 */ AgentOfDoomVector goal2;
    /* 0x170 */ AgentOfDoomVector unk_170;
    /* 0x180 */ AgentOfDoomVector unk_180;
    /* 0x190 */ AgentOfDoomVector unk_190;
    /* 0x1A0 */ AgentOfDoomVector unk_1A0;
    /* 0x1B0 */ u8 unk_1B0[0x10];
    /* 0x1C0 */ s32 unk_1C0;
    /* 0x1C4 */ u8 unk_1C4[4];
    /* 0x1C8 */ f32 vel_x;
    /* 0x1CC */ f32 target;
    /* 0x1D0 */ AgentOfDoomMoby *unk_1D0;
    /* 0x1D4 */ f32 unk_1D4;
} AgentOfDoomVars;

struct AgentOfDoomMoby {
    u8 pad0[0x10];
    union {
        vu0_q pos;
        f32 pf[4];
    };
    u8 state;
    u8 pad21[0x1F];
    u8 pad40[2];
    u8 anim;
    u8 cur_seq;
    u8 pad44[4];
    f32 speed;
    u8 pad4C[0x14];
    u8 anim_flags;
    u8 pad61[7];
    AgentOfDoomVars *vars;
    u8 pad6C[0xC];
    u32 glow_color;
    u8 pad7C[0x7C];
    f32 yaw;
};

typedef struct {
    /* 0x00 */ AgentOfDoomMoby *p;
    /* 0x04 */ s32 pad[3];
} AgentOfDoomUpdateView;

typedef struct {
    /* 0x00 */ u8 pad0[0xA];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B[0x3];
    /* 0x0E */ u8 unk_0E;
    /* 0x0F */ u8 padF;
    /* 0x10 */ f32 scale;
} AimL05ConeTargetSearchView;

typedef struct {
    /* 0x00 */ u8 pad0[0xA];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B[0x3];
    /* 0x0E */ u8 unk_0E;
    /* 0x0F */ u8 padF;
    /* 0x10 */ f32 scale;
} AimL35ConeTargetSearchView;

typedef union {
    f32 f[4];
    s32 i[4];
    vu0_q q;
} __attribute__((aligned(16))) AmoeboidUpdateView;

typedef struct {
    /* 0x000 */ u8 unk_00[0x220];
    /* 0x220 */ vu0_v4 unk_220;
    /* 0x230 */ u8 unk_230[0x10];
    /* 0x240 */ u8 layer[0x90];
    /* 0x2D0 */ s32 unk_2D0;
    /* 0x2D4 */ s32 unk_2D4;
    /* 0x2D8 */ u8 unk_2D8[0x38];
    /* 0x310 */ f32 unk_310;
    /* 0x314 */ f32 offset_x;
    /* 0x318 */ u8 unk_318[0x38];
    /* 0x350 */ u8 layer2[0x64];
    /* 0x3B4 */ f32 unk_3B4;
} AmoeboidUpkeepVars;

typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 pad14[0x30];
    /* 0x44 */ u16 unk_44;
} AquatosControllerInitView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ vu0_v4 position;
    /* 0x40 */ u8 unk_40[0x30];
    /* 0x70 */ vu0_v4 rotation;
} AquatosControllerPart1UpdateView;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[8];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ u8 unk_10[0x88];
    /* 0x98 */ s32 unk_98;
} AquatosControllerPart2UpdateView;

typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 pad20[4];
    /* 0x24 */ AquatosControllerInitView *unk_24;
    /* 0x28 */ u8 unk_28[0xC];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u16 unk_36;
    /* 0x38 */ u8 unk_38[0x60];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 unk_9C[0x54];
    /* 0xF0 */ vu0_v4 unk_F0;
} AquatosControllerUpdateView;

typedef struct {
    /* 0x000 */ s32 unk_00;
    /* 0x004 */ u8 unk_04[8];
    /* 0x00C */ s32 unk_0C;
    /* 0x010 */ u8 unk_10[0x490];
    /* 0x4A0 */ s32 unk_4A0;
} AquatosLinkedVars;

typedef struct {
    /* 0x000 */ s32 unk_00;
    /* 0x004 */ s32 unk_04;
    /* 0x008 */ s32 zone;
    /* 0x00C */ u8 unk_0C[0x18];
    /* 0x024 */ s32 sound;
    /* 0x028 */ u8 unk_28[0xC];
    /* 0x034 */ s32 flag;
    /* 0x038 */ u8 unk_38[4];
    /* 0x03C */ s32 flag2;
    /* 0x040 */ u8 unk_40[0x28];
    /* 0x068 */ s32 cuboid_index;
    /* 0x06C */ s32 unk_6C;
    /* 0x070 */ f32 frames;
    /* 0x074 */ s32 unk_74;
    /* 0x078 */ s32 unk_78;
    /* 0x07C */ s32 unk_7C;
    /* 0x080 */ vu0_v4 unk_80;
    /* 0x090 */ s32 unk_90;
    /* 0x094 */ s32 unk_94;
    /* 0x098 */ s32 unk_98;
    /* 0x09C */ s32 unk_9C;
    /* 0x0A0 */ s32 unk_A0;
    /* 0x0A4 */ u8 unk_A4[0x20];
    /* 0x0C4 */ s32 unk_C4;
    /* 0x0C8 */ s32 unk_C8;
    /* 0x0CC */ s32 unk_CC;
    /* 0x0D0 */ s32 unk_D0;
    /* 0x0D4 */ s32 unk_D4;
    /* 0x0D8 */ u8 unk_D8[4];
    /* 0x0DC */ s32 unk_DC;
    /* 0x0E0 */ s32 unk_E0;
    /* 0x0E4 */ s32 unk_E4;
    /* 0x0E8 */ s32 unk_E8;
    /* 0x0EC */ u8 unk_EC[8];
    /* 0x0F4 */ s32 unk_F4;
    /* 0x0F8 */ s32 unk_F8;
    /* 0x0FC */ s32 unk_FC;
    /* 0x100 */ u8 unk_100[0x18];
    /* 0x118 */ s32 unk_118;
    /* 0x11C */ s32 unk_11C;
    /* 0x120 */ s32 unk_120;
    /* 0x124 */ s32 unk_124;
    /* 0x128 */ s32 unk_128;
} AquatosPart1Vars;

typedef struct {
    /* 0x00 */ u8 pad[0xAA];
    /* 0xAA */ s16 unk_AA;
} AquatosSecurityUpdateView;

typedef struct {
    /* 0x00 */ vu0_q unk_00;
    /* 0x10 */ vu0_q unk_10;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 y24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ vu0_q unk_30;
    /* 0x40 */ vu0_q unk_40;
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ f32 unk_88;
    /* 0x8C */ f32 unk_8C;
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ f32 unk_94;
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ s32 owner;
    /* 0xA0 */ s32 frames;
    /* 0xA4 */ s32 unk_A4;
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ s32 unk_AC;
} ArcAddView;

typedef struct {
    /* 0x00 */ vu0_v4 push;
    /* 0x10 */ u8 unk_10[0x8];
    /* 0x18 */ u8 unk_18[0x1];
    /* 0x19 */ u8 unk_19[0x1];
    /* 0x1A */ u16 unk_1A;
    /* 0x1C */ u8 unk_1C[0x4];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 unk_24[0xc];
} ArcBurstDamageInfo;

typedef struct {
    /* 0x00 */ u8 pad0;
    /* 0x01 */ u8 level;
    /* 0x02 */ u8 unk_02[0x82];
    /* 0x84 */ u16 unk_84;
    /* 0x86 */ u8 unk_86[0x6A];
} ArenaItemLevelView;

typedef struct {
    /* 0x00 */ u8 pad[0x44];
    /* 0x44 */ s32 groups[3];
    /* 0x50 */ u8 gap[0x4E];
    /* 0x9E */ u8 mode;
    /* 0x9F */ u8 index;
} ArenaObstacleRoundVars;

typedef struct {
    /* 0x00 */ s32 pair[4][2];
    /* 0x20 */ s32 ids[4];
    /* 0x30 */ s32 snd30[4][2];
    /* 0x50 */ s32 snd50[4];
    /* 0x60 */ u8 unk_60[0x20];
    /* 0x80 */ f32 unk_80[5];
    /* 0x94 */ f32 unk_94[5];
    /* 0xA8 */ u8 unk_A8[0x4E];
    /* 0xF6 */ u8 unk_F6;
    /* 0xF7 */ u8 unk_F7;
    /* 0xF8 */ f32 unk_F8;
} ArenaSectionPvars;

typedef struct {
    /* 0x00 */ s32 ids[4];
} ArenaWeaponClassList;

typedef struct {
    /* 0x00 */ s32 w;
    /* 0x04 */ s16 h;
    /* 0x06 */ u8 pad[26];
} AsciiToCharsetInplaceBView;

typedef struct {
    /* 0x00 */ u8 pad[0x88];
    /* 0x88 */ s32 a[1];
} BallBotSpawnerNetThinkTeamCodeTable;

typedef struct {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ s32 (*unk_1C)(struct BaseStructureGuber *, s32);
} BaseStructureGuberVtable;

struct BaseStructureGuber {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ BaseStructureGuberVtable *vt;
};

typedef struct {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 oclass;
    /* 0x1C */ u8 unk_1C[0x14];
} __attribute__((aligned(16))) BeamUpdateView;

typedef struct {
    /* 0x000 */ u8 pad0[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[0xE];
    /* 0x044 */ u8 unk_44;
    /* 0x045 */ u8 unk_45;
    /* 0x046 */ u8 unk_46;
    /* 0x047 */ u8 unk_47[0x29];
    /* 0x070 */ u8 unk_70[0xE0];
    /* 0x150 */ f32 unk_150;
    /* 0x154 */ f32 unk_154;
    /* 0x158 */ f32 unk_158;
    /* 0x15C */ f32 unk_15C;
    /* 0x160 */ f32 unk_160;
    /* 0x164 */ u8 unk_164[0x18];
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ f32 unk_184;
    /* 0x188 */ u8 unk_188[0xF8];
    /* 0x280 */ vu0_q pos;
    /* 0x290 */ vu0_q unk_290;
    /* 0x2A0 */ u8 unk_2A0[0x160];
    /* 0x400 */ s32 unk_400;
    /* 0x404 */ u8 unk_404[0x8];
    /* 0x40C */ s32 unk_40C;
} BladeBotInitBladeBotVars;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 collision;
    /* 0x14 */ u8 pad14[0x30];
    /* 0x44 */ u16 unk_44;
} BobbingPlatformClass;

typedef struct {
    /* 0x00 */ u8 pad[0xAA];
    /* 0xAA */ u16 oclass;
} BoltCoinClassView;

typedef struct {
    /* 0x00 */ float scale;
    /* 0x04 */ float unk_04;
    /* 0x08 */ float unk_08;
    /* 0x0C */ float pitch;
    /* 0x10 */ float f;
    /* 0x14 */ float speed;
    /* 0x18 */ s32 bolts;
} BoltCoinKind;

typedef struct {
    /* 0x00 */ u8 pad[24];
    /* 0x18 */ s32 val;
} BoltPickupCollectView;

typedef struct {
    /* 0x000 */ BoltPickupCollectView arr[10];
} BoltCoinSpinInitView;

typedef struct {
    /* 0x00 */ float a[4];
    /* 0x10 */ float b[4];
} BoltCoinSpinPair;

typedef struct {
    /* 0x00 */ u8 b[0x50];
} __attribute__((aligned(16))) BoltCoinUpdateView;

typedef struct {
    /* 0x0000 */ u8 unk_00[0x80];
    /* 0x0080 */ f32 position[4];
    /* 0x0090 */ u8 unk_90[0x8];
    /* 0x0098 */ f32 yaw;
    /* 0x009C */ u8 unk_9C[0x54];
    /* 0x00F0 */ u8 motionState[0xA0];
    /* 0x0190 */ u8 unk_190[0x10];
    /* 0x01A0 */ f32 targetYaw;
    /* 0x01A4 */ u8 unk_1A4[0x14];
    /* 0x01B8 */ s32 modeTimer;
    /* 0x01BC */ u8 unk_1BC[0xA4C];
    /* 0x0C08 */ s32 animFlags;
    /* 0x0C0C */ s32 animBusy;
    /* 0x0C10 */ u8 unk_C10[0x5F0];
    /* 0x1200 */ s32 canInteract;
    /* 0x1204 */ u8 unk_1204[0x16];
    /* 0x121A */ u8 interactBusy;
    /* 0x121B */ u8 unk_121B[0xD];
    /* 0x1228 */ s32 groundState;
    /* 0x122C */ u8 unk_122C[0x1034];
    /* 0x2260 */ f32 stickY;
    /* 0x2264 */ f32 stickX;
    /* 0x2268 */ u8 unk_2268[0x358];
    /* 0x25C0 */ u8 *moby;
    /* 0x25C4 */ s32 moveState;
    /* 0x25C8 */ u8 unk_25C8[0x1C];
    /* 0x25E4 */ u8 disabled;
} BoltCrankUpdateCrankPlayer;

typedef struct {
    /* 0x00 */ u8 pad0[0x1A];
    /* 0x1A */ u16 oclass;
    /* 0x1C */ u8 unk_1C[0x14];
    /* 0x30 */ vu0_v4 unk_30;
} BoltDamageRecord;

typedef struct {
    /* 0x000 */ u8 pad[0x5C4];
    /* 0x5C4 */ u16 unk_5C4;
    /* 0x5C6 */ u16 unk_5C6;
    /* 0x5C8 */ u32 unk_5C8;
} BoltPurchaseHelpState;

typedef struct {
    /* 0x000 */ u8 unk_00[0x604];
    /* 0x604 */ f32 unk_604;
    /* 0x608 */ f32 unk_608;
    /* 0x60C */ s32 unk_60C;
    /* 0x610 */ s32 unk_610;
    /* 0x614 */ s32 unk_614;
    /* 0x618 */ u8 unk_618[0x8];
    /* 0x620 */ s32 unk_620;
    /* 0x624 */ u8 unk_624[0xDC];
} BoltShotUpdateWrenchBladeVars;

typedef struct {
    /* 0x00 */ vu0_v4 vector;
    /* 0x10 */ u8 *object;
    /* 0x14 */ u32 flags;
    /* 0x18 */ u8 mode;
    /* 0x19 */ u8 active;
    /* 0x1A */ u16 oclass;
    /* 0x1C */ f32 scale;
    /* 0x20 */ s32 enabled;
} BombDamageRecord;

typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 b;
    /* 0x08 */ s32 c;
} BombLauncherAimParams;

typedef struct {
    /* 0x00 */ vu0_q q[5];
} BombLightTemplate;

typedef struct {
    /* 0x00 */ vu0_v4 vector;
    /* 0x10 */ u8 *owner;
    /* 0x14 */ u32 flags;
    /* 0x18 */ u8 type;
    /* 0x19 */ u8 enabled;
    /* 0x1A */ u16 kind;
    /* 0x1C */ f32 scale;
    /* 0x20 */ s32 active;
} BombUnderwaterDamageRecord;

typedef struct {
    /* 0x00 */ s32 w[3];
} BombletSweepOptions;

typedef union {
    vu0_q q;
    f32 f[4];
} __attribute__((aligned(16))) BouncerBombletSpawnView;

typedef struct {
    /* 0x00 */ s32 tie_group;
    /* 0x04 */ f32 pos_z;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ f32 size;
    /* 0x10 */ u8 pad10[0x10];
    /* 0x20 */ u8 links[0x10];
} BreakablePropVars;

typedef struct {
    /* 0x00 */ u8 pad0[2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 pad3[5];
    /* 0x08 */ u8 unk_08;
} BurstParticle;

typedef struct {
    /* 0x00 */ u8 pad0[0x46];
    /* 0x46 */ u8 unk_46;
} CanisterHitClass;

typedef struct {
    /* 0x00 */ vu0_q pos;
    /* 0x10 */ vu0_q q1;
    /* 0x20 */ vu0_q dir;
} CanisterHitPoint;

typedef struct {
    /* 0x0000 */ u8 pad0[0x2544];
    /* 0x2544 */ s32 unk_2544;
} CanisterOwner;

typedef struct {
    /* 0x00 */ vu0_q vel;
    /* 0x10 */ f32 angle;
    /* 0x14 */ f32 angle2;
    /* 0x18 */ u8 unk_18[0x8];
    /* 0x20 */ vu0_q dir;
    /* 0x30 */ s32 parent;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 damage;
    /* 0x3C */ struct CanisterMoby *unk_3C;
    /* 0x40 */ CanisterOwner *ratchet;
} CanisterVars;

struct CanisterMoby {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_q pos;
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 unk_21[3];
    /* 0x24 */ CanisterHitClass *pclass;
    /* 0x28 */ u8 unk_28[0xC];
    /* 0x34 */ u16 mode_flags;
    /* 0x36 */ u8 unk_36[0x32];
    /* 0x68 */ CanisterVars *pvars;
    /* 0x6C */ u8 unk_6C[0x4C];
    /* 0xB8 */ s32 parent;
    /* 0xBC */ u8 unk_BC[0x34];
    /* 0xF0 */ f32 angle;
    /* 0xF4 */ f32 angle2;
};

typedef struct {
    /* 0x00 */ u8 pad0[0x28];
    /* 0x28 */ struct CanisterMoby *deployed;
} CanisterShotEvent;

typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 b;
    /* 0x08 */ s32 pad[2];
} CanisterSweepFilter;

typedef struct {
    /* 0x00 */ vu0_q dir;
    /* 0x10 */ vu0_q pos;
    /* 0x20 */ vu0_q vel;
    /* 0x30 */ struct CanisterMoby *hit;
    /* 0x34 */ CanisterSweepFilter *filter;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 pad50[2];
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 pad5C;
} CanisterSweep;

typedef struct {
    /* 0x00 */ u8 pad0[0x30];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ u8 unk_38[4];
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ u8 pad40[0x10];
    /* 0x50 */ u8 unk_50;
    /* 0x51 */ u8 unk_51[0x13];
    /* 0x64 */ s32 unk_64;
} ChallengeActivateVars;

typedef struct {
    /* 0x000 */ char pad0[0xA8];
    /* 0x0A8 */ int arr[3];
    /* 0x0B4 */ char unk_B4[0x58];
    /* 0x10C */ short cnt;
} ChallengeAmmoVars;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0x2E];
    /* 0x32 */ u8 counter;
    /* 0x33 */ u8 unk_33[5];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ u8 unk_40[2];
    /* 0x42 */ s16 unk_42;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ u8 unk_48[0x12];
    /* 0x5A */ u8 unk_5A;
    /* 0x5B */ u8 unk_5B;
    /* 0x5C */ u8 unk_5C[0x24];
} ChallengeBoltsBlock;

typedef struct {
    /* 0x00 */ u8 b[8];
} ChallengeClockStamp;

typedef struct {
    /* 0x00 */ int a;
    /* 0x04 */ int b;
    /* 0x08 */ int c;
} ChallengeDeployedClasses;

typedef struct {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad8[0x10];
    /* 0x18 */ s16 unk_18;
    /* 0x1A */ u8 unk_1A[3];
    /* 0x1D */ u8 type;
} ChallengeEnemyRecord;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 time;
    /* 0x08 */ struct Moby *obj;
    /* 0x0C */ s32 group;
    /* 0x10 */ u8 unk_10[0x6C];
    /* 0x7C */ s32 timeout;
    /* 0x80 */ s32 timeout2;
    /* 0x84 */ s32 check;
    /* 0x88 */ s32 first;
    /* 0x8C */ s32 second;
    /* 0x90 */ s32 single;
    /* 0x94 */ s32 all;
    /* 0x98 */ s32 dead;
    /* 0x9C */ s32 other;
    /* 0xA0 */ f32 val;
    /* 0xA4 */ s32 count;
    /* 0xA8 */ f32 val2;
    /* 0xAC */ s32 count2;
} ChallengeFailConditions;

typedef struct {
    /* 0x00 */ char pad0[0x20];
    /* 0x20 */ unsigned char unk_20;
    /* 0x21 */ char unk_21[0xE];
    /* 0x2F */ unsigned char unk_2F;
} ChallengeGroupMoby;

typedef struct {
    /* 0x00 */ vu0_v4 v[4];
    /* 0x40 */ s32 color[4];
    /* 0x50 */ f32 uv[4][2];
    /* 0x70 */ long unk_70;
    /* 0x78 */ long tex0;
    /* 0x80 */ long unk_80;
    /* 0x88 */ long unk_88;
} ChallengePlaneQuad;

typedef struct {
    /* 0x00 */ u8 pad0[0xE0];
    /* 0xE0 */ f32 scroll[2];
    /* 0xE8 */ u8 unk_E8[0x14];
    /* 0xFC */ u8 unk_FC;
} ChallengePlaneVars;

typedef struct {
    /* 0x00 */ u8 pad0[0x30];
    /* 0x30 */ s32 (*fn30)(s32);
    /* 0x34 */ s32 (*fn34)(void);
    /* 0x38 */ u8 unk_38[4];
    /* 0x3C */ s32 (*fn3C)(s32);
} ChallengePromptInterface;

typedef struct {
    /* 0x00 */ u8 unk_00[0xF7];
    /* 0xF7 */ u8 unk_F7;
    /* 0xF8 */ f32 unk_F8;
} ChallengeSparkVars;

typedef struct {
    /* 0x00 */ f32 ang;
    /* 0x04 */ f32 spin;
    /* 0x08 */ f32 h;
    /* 0x0C */ f32 dh;
} ChallengeSpawnerArc;

typedef struct {
    /* 0x00 */ ChallengeSpawnerArc e[4];
    /* 0x40 */ u8 pad40[0x3F];
    /* 0x7F */ u8 unk_7F;
    /* 0x80 */ u8 unk_80;
} ChallengeSpawnerArcVars;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 pad20[0x48];
    /* 0x68 */ ChallengeSpawnerArcVars *pvars;
} ChallengeSpawnerDrawView;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_v4 pos;
} ChallengeSpawnerDustView;

typedef struct {
    /* 0x00 */ u8 pad0[0x64];
    /* 0x64 */ s32 idx[3];
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ u8 unk_74[0x8];
    /* 0x7C */ u8 cnt[3];
} FadeOutOnTriggerUpdateView;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 pad20[0x48];
    /* 0x68 */ FadeOutOnTriggerUpdateView *pvars;
    /* 0x6C */ u8 unk_6C[0x8C];
    /* 0xF8 */ f32 rotation_z;
} ChallengeSpawnerReleaseView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x1C];
    /* 0x1C */ s32 (*unk_1C)(void);
    /* 0x20 */ u8 unk_20[0xC];
    /* 0x2C */ void (*unk_2C)(void *, f32);
    /* 0x30 */ s32 (*unk_30)(s32);
    /* 0x34 */ s32 (*unk_34)(void);
    /* 0x38 */ s32 (*unk_38)(void);
    /* 0x3C */ s32 (*unk_3C)(s32);
    /* 0x40 */ s32 (*unk_40)(void);
} ChallengeTerminalInterface;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[0x18];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 scene_id;
    /* 0x38 */ u8 unk_38[4];
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ u8 unk_40[0x10];
    /* 0x50 */ u8 unk_50;
    /* 0x51 */ u8 unk_51[0x13];
    /* 0x64 */ s32 unk_64;
} ChallengeTerminalVars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x58];
    /* 0x58 */ u8 *next;
    /* 0x5C */ u8 unk_5C[4];
    /* 0x60 */ s32 time;
} ChallengeTrackedVars;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 *unk_08;
    /* 0x0C */ s32 moby_group_index;
    /* 0x10 */ u8 pad10[0x24];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 zone;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 moby_group_index2;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 group;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ s32 unk_68;
} ChallengeWinConditions;

typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 valid;
    /* 0x08 */ s16 item;
    /* 0x0A */ u8 kind;
    /* 0x0B */ u8 pad;
} CheckPendingRequest;

typedef struct {
    /* 0x00 */ s32 pad0;
    /* 0x04 */ s32 stamp;
    /* 0x08 */ s32 last;
    /* 0x0C */ s32 player;
    /* 0x10 */ u8 pad10[0x20];
    /* 0x30 */ s32 values[8];
    /* 0x50 */ u8 flags[8];
    /* 0x58 */ CheckPendingRequest entries[8];
} CheckEventHandlerCheckMobyVars;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s16 request_id;
    /* 0x0A */ u8 unk_0A;
} CheckRequestEntry;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18[0x8];
    /* 0x20 */ u8 unk_20[0xC];
    /* 0x2C */ u8 unk_2C[0x4];
    /* 0x30 */ u8 unk_30[0x20];
    /* 0x50 */ u8 unk_50[0x8];
    /* 0x58 */ CheckRequestEntry unk_58[8];
} CheckRequestVars;

typedef struct {
    /* 0x000 */ s32 unk_00;
    /* 0x004 */ s16 n1;
    /* 0x006 */ s16 n2;
    /* 0x008 */ s32 total1;
    /* 0x00C */ s32 total2;
    /* 0x010 */ ChecksumRegion r1[50];
    /* 0x1A0 */ ChecksumRegion r2[50];
} ChecksumRegionLists;

typedef struct {
    /* 0x00 */ u8 pad[0x4C];
    /* 0x4C */ s32 (*fn)(void);
} ClassInterfaceWhipUs;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 collision;
    /* 0x14 */ u8 pad14[0x30];
    /* 0x44 */ u16 unk_44;
} ClockMobyClass;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    ClockMobyClass *pclass;
    u8 pad28[8];
    u8 update_dist;
    u8 in_view;
    u16 draw_dist;
    u16 mode_flags;
    u8 pad36[2];
    long light;
    u8 pad40[0x28];
    void *pvars;
    u8 pad6C[0x2A];
    u16 counter;
    s32 collision;
    u8 pad9C[0x24];
    vu0_q matrix;
    u8 padD0[0x20];
    union {
        vu0_q q;
        f32 f[4];
    } rotation;
} ClockMoby;

typedef struct {
    /* 0x00 */ u8 pad0[0x38];
    /* 0x38 */ s32 unk_38;
} ClockThreeOclockVars;

typedef struct {
    /* 0x00 */ vu0_v4 a;
    /* 0x10 */ vu0_v4 b;
    /* 0x20 */ vu0_v4 start;
    /* 0x30 */ vu0_v4 end;
    /* 0x40 */ f32 phase0[3];
    /* 0x4C */ f32 step0[3];
    /* 0x58 */ f32 size0[3];
    /* 0x64 */ f32 phase1[3];
    /* 0x70 */ f32 step1[3];
    /* 0x7C */ f32 size1[3];
    /* 0x88 */ s32 timer;
    /* 0x8C */ u8 *owner;
    /* 0x90 */ u8 *target;
    /* 0x94 */ s32 remaining;
    /* 0x98 */ s32 duration;
    /* 0x9C */ s32 done;
} CoilArcMotion;

typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 b;
} CoilExcludedTargets;

typedef struct {
    /* 0x00 */ u8 pad0[0x8C];
    /* 0x8C */ s32 used;
    /* 0x90 */ u8 unk_90[0x10];
} CoilRaysReleaseCoilArc;

typedef struct {
    /* 0x00 */ u8 pad[0xD4];
    /* 0xD4 */ s32 unk_D4;
} CoilSoundSlotView;

typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 b;
    /* 0x08 */ s32 c;
} CoilTargetFilter;

typedef struct {
    /* 0x00 */ vu0_v4 dir;
    /* 0x10 */ void *owner;
    /* 0x14 */ s32 flags;
    /* 0x18 */ u8 a;
    /* 0x19 */ u8 b;
    /* 0x1A */ u16 oclass;
    /* 0x1C */ f32 damage;
    /* 0x20 */ s32 g;
} ConeWaveDamage;

typedef struct {
    /* 0x00 */ f32 w[0x1C];
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ u8 damage;
} ConeWaveDamageConeWaveVars;

typedef struct {
    /* 0x00 */ vu0_v4 m[4];
    /* 0x40 */ s32 col[4];
    /* 0x50 */ f32 uv[8];
    /* 0x70 */ long unk_70;
    /* 0x78 */ long tex0;
    /* 0x80 */ long unk_80;
    /* 0x88 */ long unk_88;
} __attribute__((aligned(16))) ConeWaveDrawView;

typedef struct {
    /* 0x00 */ s32 words[39];
} ConnectWorldBlock;

typedef struct {
    /* 0x00 */ vu0_v4 dir;
    /* 0x10 */ void *owner;
    /* 0x14 */ s32 flags;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 oclass;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 unk_24[4];
    /* 0x28 */ s32 unk_28;
} CorkscrewDamageRecord;

typedef struct {
    /* 0x000 */ u8 pad[0x464];
    /* 0x464 */ u8 collected[0];
} CrankLevelState;

typedef struct {
    /* 0x00 */ vu0_q v;
    /* 0x10 */ u8 *moby;
    /* 0x14 */ s32 flags;
    /* 0x18 */ s32 unused;
    /* 0x1C */ f32 f;
    /* 0x20 */ s32 zero;
} CrateBlastHit;

typedef struct {
    /* 0x00 */ u8 pad0[0x40];
    /* 0x40 */ s16 unk_40;
    /* 0x42 */ u8 unk_42[0x36];
    /* 0x78 */ s32 unk_78;
} CrateBreakView;

typedef struct {
    /* 0x000 */ u8 pad0[0x64];
    /* 0x064 */ f32 pitch;
    /* 0x068 */ f32 unk_68;
    /* 0x06C */ u8 unk_6C[0x14];
    /* 0x080 */ u8 layer[0x68];
    /* 0x0E8 */ f32 unk_E8;
    /* 0x0EC */ u8 unk_EC[0x14];
    /* 0x100 */ vu0_v4 unk_100;
    /* 0x110 */ u8 unk_110[4];
    /* 0x114 */ s32 unk_114;
    /* 0x118 */ s32 unk_118;
    /* 0x11C */ u8 unk_11C[0x28];
    /* 0x144 */ s32 unk_144;
} CrewHeadPvars;

typedef struct {
    /* 0x00 */ s16 f34;
    /* 0x02 */ s16 f36;
    /* 0x04 */ s32 f38;
} CrystalBuyerUpdateView;

typedef struct {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 unk_1A;
    /* 0x1C */ u8 unk_1C[4];
} DamageInfo;

typedef struct {
    /* 0x00 */ s32 a[4];
} DebrisSmokeColors;

typedef struct {
    /* 0x00 */ u8 b[0x30];
} __attribute__((aligned(16))) Deployable10a9UpdateView;

typedef struct {
    /* 0x00 */ u64 *d;
    /* 0x04 */ s32 top;
    /* 0x08 */ s32 dmax;
    /* 0x0C */ s32 neg;
    /* 0x10 */ s32 flags;
} DhBuiltinMethodBigNum;

typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 b;
} DiscFileEntry;

typedef struct {
    unsigned long dx : 12;
    unsigned long dy : 11;
    unsigned long magh : 4;
    unsigned long magv : 2;
    unsigned long p0 : 3;
    unsigned long dw : 12;
    unsigned long dh : 11;
    unsigned long p1 : 9;
} DisplayWindow;

typedef struct {
    /* 0x000 */ u8 unk_00[0x270];
    /* 0x270 */ f32 vx;
    /* 0x274 */ f32 vy;
} DodgeMotionVars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ s32 life;
    /* 0x18 */ f32 scale;
    /* 0x1C */ s16 timer;
    /* 0x1E */ s16 opacity;
} DomeVars;

typedef struct DroidSpawnerMsg {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s32 type;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 time;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 data[3];
    /* 0x24 */ u8 unk_24[0x60];
    /* 0x84 */ struct DroidSpawnerMsg *next;
} DroidSpawnerMsg;

typedef struct {
    /* 0x00 */ s32 w[3];
} DroidSpawnerMsgPoint;

typedef struct {
    /* 0x00 */ u8 unk_00[0x88];
    /* 0x88 */ s32 unk_88[1];
} DroidSpawnerTickView;

typedef struct {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad8[0x24];
} DropAheadCheckView;

typedef struct {
    /* 0x00 */ u8 pad0[0x2C];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 pad30[0x10];
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ u8 unk_44[4];
    /* 0x48 */ s32 unk_48;
} DropOnceObjectUpdateVidcomicView;

typedef struct {
    /* 0x00 */ f32 pos[4];
    /* 0x10 */ f32 second[4];
    /* 0x20 */ f32 origin[4];
    /* 0x30 */ f32 attached[4];
    /* 0x40 */ f32 angle[3];
    /* 0x4C */ f32 velocity[3];
    /* 0x58 */ f32 scale[3];
    /* 0x64 */ f32 angle2[3];
    /* 0x70 */ f32 velocity2[3];
    /* 0x7C */ f32 scale2[3];
    /* 0x88 */ s32 timer;
    /* 0x8C */ s32 kind;
    /* 0x90 */ u8 *owner;
    /* 0x94 */ s32 remaining;
    /* 0x98 */ s32 duration;
    /* 0x9C */ s32 finished;
} Effect;

typedef struct {
    /* 0x000 */ u8 pad0[0x464];
    /* 0x464 */ u8 unk_464[1];
} ElevatorUpdateView;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 total;
    /* 0x14 */ u8 pad14[0x8];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 pad20[0x10];
    /* 0x30 */ s32 unk_30;
} EnemySpawnerCounts;

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 pad30[0x80];
} EnergyBallArc;

typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u8 unk_04[0x14];
    /* 0x18 */ f32 size;
    /* 0x1C */ s32 first;
    /* 0x20 */ u8 pad20[0x10];
    /* 0x30 */ vu0_v4 drift;
} EnergyBallArcVars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 unk_1A;
    /* 0x1C */ u8 unk_1C[0xC];
    /* 0x28 */ s32 shooter_id;
    /* 0x2C */ u8 unk_2C[0x4];
} EnergyBoltDamageRecord;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 unk_21[0x47];
    /* 0x68 */ void *pvars;
    /* 0x6C */ u8 unk_6C[0x3e];
    /* 0xAA */ u16 unk_AA;
    /* 0xAC */ u8 unk_AC[0x14];
    /* 0xC0 */ u8 unk_C0[0x10];
    /* 0xD0 */ u8 unk_D0[0x10];
    /* 0xE0 */ u8 unk_E0[0x10];
} EnergyBoltMoby;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ u8 slot[2][0x10];
    /* 0x30 */ u8 pad30[0x70];
    /* 0xA0 */ s32 timer;
} EruptionPatchUpdateEruptionPatchVars;

typedef struct {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ f32 shake_strength;
    /* 0x24 */ s32 pad24;
    /* 0x28 */ s32 shake_frames;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ f32 shake_strength2;
    /* 0x34 */ s32 pad34;
    /* 0x38 */ s32 shake_frames2;
    /* 0x3C */ s32 pad3C;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ s32 pad44;
    /* 0x48 */ s32 shake_frames3;
} EscapeAlarmCameraShake;

typedef struct {
    /* 0x000 */ u8 pad0[0x228];
    /* 0x228 */ f32 unk_228;
    /* 0x22C */ f32 unk_22C;
    /* 0x230 */ u8 unk_230[8];
    /* 0x238 */ f32 pulse;
    /* 0x23C */ f32 unk_23C;
    /* 0x240 */ u8 unk_240[0x10];
    /* 0x250 */ s32 unk_250;
    /* 0x254 */ s32 unk_254;
    /* 0x258 */ s32 unk_258;
} EscapeAlarmViewFog;

typedef struct {
    /* 0x00 */ vu0_v4 origin;
    /* 0x10 */ void *owner;
    /* 0x14 */ s32 life;
    /* 0x18 */ f32 scale;
    /* 0x1C */ s16 timer;
    /* 0x1E */ s16 opacity;
} ExplosionDomeSpawnExplosionDomeVars;

typedef struct {
    /* 0x00 */ u8 pad0[0x40];
    /* 0x40 */ f32 target;
    /* 0x44 */ f32 target2;
    /* 0x48 */ u8 vel[0x14];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ u8 unk_64[0xC];
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ f32 angle;
    /* 0x78 */ s16 unk_78;
    /* 0x7A */ s16 unk_7A;
    /* 0x7C */ u8 unk_7C[4];
    /* 0x80 */ u8 mask;
    /* 0x81 */ u8 mask2;
} FadeOutOnTriggerUpdateChallengeSpawnerVars;

typedef struct {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ char unk_10[0xC];
    /* 0x1C */ s32 descriptor;
    /* 0x20 */ s32 unk_20;
} FdNewType1;

typedef struct {
    /* 0x00 */ u8 pad[0x14];
    /* 0x14 */ s32 flags;
    /* 0x18 */ u8 unk_18[0x18];
} FlameJetDamage;

typedef struct {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ u8 unk_04[8];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 pad14[0x28];
    /* 0x3C */ s32 sound;
} FlameJetWarmupFlameJetVars;

typedef union {
    vu0_v4 v[2];
    DamageInfo i;
} FloranaFlameHazardUpdateView;

typedef struct {
    /* 0x000 */ u8 pad0[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ u8 unk_34[0x10];
    /* 0x044 */ u8 unk_44;
    /* 0x045 */ u8 unk_45[0x1A];
    /* 0x05F */ u8 unk_5F;
    /* 0x060 */ u8 unk_60[0x100];
    /* 0x160 */ u8 hit_block[0xC0];
    /* 0x220 */ vu0_v4 unk_220;
    /* 0x230 */ s32 target;
    /* 0x234 */ s16 unk_234;
    /* 0x236 */ u8 unk_236[0x9A];
    /* 0x2D0 */ s32 unk_2D0;
    /* 0x2D4 */ u8 unk_2D4[2];
    /* 0x2D6 */ s16 unk_2D6;
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ s32 unk_2DC;
    /* 0x2E0 */ vu0_v4 point2;
    /* 0x2F0 */ vu0_v4 point;
    /* 0x300 */ s32 zone;
    /* 0x304 */ u8 rate[0xC];
    /* 0x310 */ f32 yaw;
    /* 0x314 */ s32 unk_314;
    /* 0x318 */ u8 unk_318[8];
    /* 0x320 */ u8 goal[0x10];
} FloranaFlyerUpdateFlyingEnemyVars;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 pad14[0x30];
    /* 0x44 */ u16 unk_44;
} FlyingEnemyClassView;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[3];
    FlyingEnemyClassView *owner;
    u8 pad28[0xC];
    union {
        u16 w;
        u8 b0;
    } fl;
    u8 pad36[0xC];
    u8 unk_42;
    u8 unk_43;
    u8 pad44[4];
    f32 unk_48;
    u8 pad4C[0x14];
    u8 unk_60;
    u8 pad61[7];
    FloranaFlyerUpdateFlyingEnemyVars *d;
    u8 pad6C[0x29];
    u8 mode;
    u16 unk_96;
    s32 unk_98;
    u8 pad9C[0x20];
    u8 unk_BC;
    u8 padBD[0x37];
    f32 angle;
    f32 yaw;
} FloranaFlyerUpdateView;

typedef struct {
    /* 0x0000 */ u8 pad0[0xD8];
    /* 0x00D8 */ u16 unk_D8;
    /* 0x00DA */ u8 unk_DA[0x6];
    /* 0x00E0 */ u32 unk_E0;
    /* 0x00E4 */ u8 unk_E4[0x24];
    /* 0x0108 */ u16 unk_108;
    /* 0x010A */ u8 unk_10A[0x2];
    /* 0x010C */ u32 last_shown;
    /* 0x0110 */ u8 unk_110[0x60];
    /* 0x0170 */ u32 unk_170;
    /* 0x0174 */ u8 unk_174[0x30];
    /* 0x01A4 */ u16 unk_1A4;
    /* 0x01A6 */ u8 unk_1A6[0x12];
    /* 0x01B8 */ u32 unk_1B8;
    /* 0x01BC */ u8 unk_1BC[0x8];
    /* 0x01C4 */ u32 unk_1C4;
    /* 0x01C8 */ u16 unk_1C8;
    /* 0x01CA */ u8 unk_1CA[0xA];
    /* 0x01D4 */ u16 unk_1D4;
    /* 0x01D6 */ u8 unk_1D6[0x12];
    /* 0x01E8 */ u32 unk_1E8;
    /* 0x01EC */ u8 unk_1EC[0x4];
    /* 0x01F0 */ u32 last_shown2;
    /* 0x01F4 */ u8 unk_1F4[0x478];
    /* 0x066C */ u16 unk_66C;
    /* 0x066E */ u8 unk_66E[0xA];
    /* 0x0678 */ u16 unk_678;
    /* 0x067A */ u8 unk_67A[0x9A];
    /* 0x0714 */ u16 unk_714;
    /* 0x0716 */ u8 unk_716[0x556];
    /* 0x0C6C */ u16 unk_C6C;
    /* 0x0C6E */ u8 unk_C6E[0x6];
    /* 0x0C74 */ u32 unk_C74;
    /* 0x0C78 */ u8 unk_C78[0x3E0];
    /* 0x1058 */ u32 unk_1058;
} FloranaHelpShownView;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 counter;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ f32 health;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
} FloranaHelpTriggerVars;

typedef struct {
    /* 0x000 */ u16 unk_00;
    /* 0x002 */ u8 unk_02[0x16];
    /* 0x018 */ u16 unk_18;
    /* 0x01A */ u8 unk_1A[0x16];
    /* 0x030 */ u16 unk_30;
    /* 0x032 */ u8 unk_32[0xA];
    /* 0x03C */ u16 unk_3C;
    /* 0x03E */ u8 unk_3E[0x15A];
    /* 0x198 */ u16 unk_198;
    /* 0x19A */ u8 unk_19A[0x3A];
    /* 0x1D4 */ u16 unk_1D4;
} FloranaHelpUsageView;

typedef struct {
    /* 0x00 */ u8 pad[0x18];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 unk_1A;
    /* 0x1C */ u8 unk_1C[4];
} FloranaVentDamage;

typedef struct {
    s16 size2, size3, size, size22;
    union {
        unsigned long q8;
        struct {
            s16 f8;
            u8 fA, fB;
            s32 fC;
        } s;
    } u;
    vu0_v4 v[4];
} FloranaVentUpdateView;

typedef struct {
    /* 0x00 */ f32 pos[3];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 vel[3];
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 acc[3];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30[3];
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 pad40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 angle;
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ s32 timer;
    /* 0x54 */ u8 state;
    /* 0x55 */ u8 unk_55;
    /* 0x56 */ u8 unk_56[2];
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
} FlutterPieceMp;

typedef struct {
    /* 0x000 */ FlutterPieceMp p[10];
    /* 0x3C0 */ u8 pad[0x12];
    /* 0x3D2 */ u8 count;
    /* 0x3D3 */ u8 pad3D3;
    /* 0x3D4 */ f32 unk_3D4;
    /* 0x3D8 */ f32 unk_3D8;
} FlutterPiecesVarsMp;

typedef struct {
    /* 0x00 */ s32 mode;
    /* 0x04 */ s32 count;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 color0;
    /* 0x10 */ s32 color1;
    /* 0x14 */ f32 scale;
} FluxBeamRingSettings;

typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 b;
} FluxScopeShotStatus;

typedef struct {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[0x3];
    /* 0x039 */ u8 unk_39;
    /* 0x03A */ u8 unk_3A[0x4];
    /* 0x03E */ u8 unk_3E;
    /* 0x03F */ u8 unk_3F[0x1];
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 unk_44[0x14];
    /* 0x058 */ u8 unk_58;
    /* 0x059 */ u8 unk_59[0x1];
    /* 0x05A */ u8 unk_5A;
    /* 0x05B */ u8 unk_5B[0x15];
    /* 0x070 */ f32 unk_70;
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ f32 unk_7C;
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ u8 unk_84[0x18];
    /* 0x09C */ f32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ u8 unk_A4[0x4];
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ u8 unk_AC[0xC4];
    /* 0x170 */ u8 unk_170;
    /* 0x171 */ u8 unk_171[0x5];
    /* 0x176 */ u8 unk_176;
    /* 0x177 */ u8 unk_177[0x5];
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ f32 unk_184;
    /* 0x188 */ f32 unk_188;
    /* 0x18C */ f32 unk_18C;
    /* 0x190 */ f32 unk_190;
    /* 0x194 */ f32 unk_194;
    /* 0x198 */ u8 unk_198[0x4];
    /* 0x19C */ f32 unk_19C;
    /* 0x1A0 */ f32 unk_1A0;
    /* 0x1A4 */ u8 unk_1A4[0x4];
    /* 0x1A8 */ u8 unk_1A8;
    /* 0x1A9 */ u8 unk_1A9[0x29];
    /* 0x1D2 */ u8 unk_1D2;
    /* 0x1D3 */ u8 unk_1D3;
    /* 0x1D4 */ u8 unk_1D4[0x2];
    /* 0x1D6 */ u8 unk_1D6;
    /* 0x1D7 */ u8 unk_1D7;
    /* 0x1D8 */ u8 unk_1D8;
    /* 0x1D9 */ u8 unk_1D9;
    /* 0x1DA */ u8 unk_1DA;
    /* 0x1DB */ u8 unk_1DB;
    /* 0x1DC */ u8 unk_1DC[0xE8];
    /* 0x2C4 */ f32 unk_2C4;
    /* 0x2C8 */ u8 unk_2C8[0x18];
    /* 0x2E0 */ vu0_v4 home;
    /* 0x2F0 */ u8 unk_2F0[0x18];
    /* 0x308 */ f32 angle;
    /* 0x30C */ u8 unk_30C[0x4];
    /* 0x310 */ f32 unk_310;
} FlyingEnemyInitVars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ f32 scale;
} FlyingEnemyScaleClass;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ vu0_q pos;
    /* 0x40 */ u8 pad40[0x40];
} ForceFieldCuboid;

typedef struct {
    /* 0x00 */ f32 m[4][4];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ long unk_70;
    /* 0x78 */ long tex0;
    /* 0x80 */ long unk_80;
    /* 0x88 */ long unk_88;
    /* 0x90 */ f32 r[4][4];
    /* 0xD0 */ f32 rot[4];
} FxQuadPacket;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ u8 unk_10;
} GadgebotSequence;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 collision;
    /* 0x14 */ u8 pad14[0x30];
    /* 0x44 */ u16 unk_44;
    /* 0x46 */ u8 unk_46[0x2];
    /* 0x48 */ GadgebotSequence *unk_48;
    /* 0x4C */ u8 unk_4C[0x4];
    /* 0x50 */ GadgebotSequence *unk_50;
    /* 0x54 */ GadgebotSequence *unk_54;
} GadgebotClass;

typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 b;
} GadgebotGlowColours;

typedef struct {
    /* 0x000 */ u8 pad0[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[2];
    /* 0x038 */ u8 unk_38;
    /* 0x039 */ u8 unk_39[0x107];
    /* 0x140 */ f32 unk_140;
    /* 0x144 */ f32 unk_144;
    /* 0x148 */ f32 unk_148;
    /* 0x14C */ f32 unk_14C;
    /* 0x150 */ f32 unk_150;
    /* 0x154 */ u8 unk_154[0x18];
    /* 0x16C */ f32 unk_16C;
    /* 0x170 */ f32 unk_170;
    /* 0x174 */ f32 unk_174;
    /* 0x178 */ u8 unk_178[0x10];
    /* 0x188 */ u8 *unk_188;
    /* 0x18C */ u8 *unk_18C;
    /* 0x190 */ u8 unk_190[0xA0];
    /* 0x230 */ u8 unk_230[0x80];
    /* 0x2B0 */ u8 unk_2B0[0xA0];
    /* 0x350 */ s32 unk_350;
    /* 0x354 */ u8 unk_354[4];
    /* 0x358 */ s32 unk_358[14];
    /* 0x390 */ u8 unk_390[0x10];
    /* 0x3A0 */ s32 unk_3A0;
    /* 0x3A4 */ f32 height;
    /* 0x3A8 */ s32 unk_3A8;
    /* 0x3AC */ u8 unk_3AC[4];
    /* 0x3B0 */ s32 unk_3B0;
    /* 0x3B4 */ s32 unk_3B4;
    /* 0x3B8 */ u8 unk_3B8[4];
    /* 0x3BC */ f32 unk_3BC;
    /* 0x3C0 */ vu0_v4 unk_3C0;
    /* 0x3D0 */ vu0_v4 unk_3D0;
} GadgebotInitVars;

struct GalacticRangerOrderMoby {
    /* 0x00 */ u8 pad[0x20];
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 unk_21[0x47];
    /* 0x68 */ void *owner_vars;
    /* 0x6C */ u8 unk_6C[0x4C];
    /* 0xB8 */ struct GalacticRangerOrderMoby *parent;
    /* 0xBC */ u8 unk_BC;
};

typedef struct {
    /* 0x00 */ u8 pad0[16];
    /* 0x10 */ s32 collision;
} GatlingMobyClass;

typedef struct {
    unsigned long nloop : 15;
    unsigned long eop : 1;
    unsigned long p0 : 16;
    unsigned long id : 14;
    unsigned long pre : 1;
    unsigned long prim : 11;
    unsigned long flg : 2;
    unsigned long nreg : 4;
    unsigned long regs0 : 4;
    unsigned long regs : 60;
} GifTagBitsMp;

typedef struct {
    /* 0x000 */ u8 pad0[0x170];
    /* 0x170 */ u8 *unk_170;
} Glob;

typedef struct {
    /* 0x00 */ u8 pad0[0x34];
    /* 0x34 */ u8 unk_34;
    /* 0x35 */ u8 unk_35[0x43];
    /* 0x78 */ s32 color;
} GlowItemMoby;

typedef struct {
    /* 0x00 */ u8 pad0[0x46];
    /* 0x46 */ u8 type;
} GravityTurnsCheckClass;

typedef struct {
    /* 0x00 */ f32 phase[4];
    /* 0x10 */ f32 step[4];
    /* 0x20 */ s32 timer[4];
    /* 0x30 */ f32 size[4];
} GravityTurnsCheckGlowSpritesVars;

typedef struct {
    /* 0x000 */ u8 unk_00[0xDA4];
    /* 0xDA4 */ u16 active;
} GravityTurnsCheckHelp;

typedef struct {
    /* 0x00 */ short unk_00;
    /* 0x02 */ short unk_02;
    /* 0x04 */ short unk_04;
    /* 0x06 */ short unk_06;
    /* 0x08 */ short unk_08;
    /* 0x0A */ char unk_0A[2];
    /* 0x0C */ int unk_0C;
    /* 0x10 */ int unk_10;
    /* 0x14 */ int unk_14;
    /* 0x18 */ int unk_18;
    /* 0x1C */ int unk_1C;
    /* 0x20 */ char pad20[0x10];
} GroupEntry;

typedef struct {
    /* 0x00 */ s32 v[16];
} GuiseTalkNoteArray;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ u8 unk_10;
} GuiseTalkerSequence;

typedef struct {
    /* 0x00 */ u8 pad0[0x48];
    /* 0x48 */ GuiseTalkerSequence *unk_48;
    /* 0x4C */ u8 unk_4C[8];
    /* 0x54 */ GuiseTalkerSequence *unk_54;
    /* 0x58 */ GuiseTalkerSequence *unk_58;
} GuiseTalkerClass;

typedef struct {
    /* 0x000 */ u8 pad0[0x2AC];
    /* 0x2AC */ u16 unk_2AC;
    /* 0x2AE */ u8 unk_2AE[6];
    /* 0x2B4 */ s32 unk_2B4;
} GuiseTalkerHelpSlots;

typedef struct {
    /* 0x000 */ s32 entries[64];
    /* 0x100 */ s32 count;
} HazardCuboidTable;

typedef struct {
    /* 0x0000 */ char unk_00[0x30C];
    /* 0x030C */ u16 unk_30C;
    /* 0x030E */ char p1[0xA];
    /* 0x0318 */ u16 unk_318;
    /* 0x031A */ char p2[4];
    /* 0x031E */ u16 h31E_;
    /* 0x0320 */ char p3[4];
    /* 0x0324 */ u16 unk_324;
    /* 0x0326 */ char p4[0x226];
    /* 0x054C */ u16 unk_54C;
    /* 0x054E */ char unk_54E[0xAD2];
    /* 0x1020 */ u16 unk_1020;
} HelpMessageShownCounts;

typedef struct {
    /* 0x000 */ u8 pad0[0x30];
    /* 0x030 */ u16 unk_30;
    /* 0x032 */ u8 unk_32[0x16];
    /* 0x048 */ u16 unk_48;
    /* 0x04A */ u8 unk_4A[0xA];
    /* 0x054 */ u16 unk_54;
    /* 0x056 */ u8 unk_56[0xA];
    /* 0x060 */ u16 unk_60;
    /* 0x062 */ u8 unk_62[0x2E];
    /* 0x090 */ u16 unk_90;
    /* 0x092 */ u8 unk_92[0xA];
    /* 0x09C */ u16 unk_9C;
    /* 0x09E */ u8 unk_9E[0xA];
    /* 0x0A8 */ u16 unk_A8;
    /* 0x0AA */ u8 unk_AA[0x156];
    /* 0x200 */ u32 unk_200;
    /* 0x204 */ u8 unk_204[0x630];
    /* 0x834 */ u16 unk_834;
} HelpSlotCounts;

typedef struct {
    /* 0x000 */ u8 unk_00[0xBF4];
    /* 0xBF4 */ u16 unk_BF4;
    /* 0xBF6 */ u8 unk_BF6[0x16];
    /* 0xC0C */ u16 unk_C0C;
    /* 0xC0E */ u8 unk_C0E[0xA];
    /* 0xC18 */ u16 unk_C18;
    /* 0xC1A */ u8 unk_C1A[0xA];
    /* 0xC24 */ u16 unk_C24;
    /* 0xC26 */ u8 unk_C26[0xFA];
    /* 0xD20 */ u16 unk_D20;
} HelpSlotShownCounts;

typedef struct {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u16 unk_02;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
} MarcadiaHelpDirectorUpdateHelpSlot;

typedef struct {
    /* 0x0000 */ MarcadiaHelpDirectorUpdateHelpSlot s[0x1800];
} HelpSlotTable;

typedef struct {
    /* 0x000 */ u8 unk_00[0x7D4];
    /* 0x7D4 */ u16 unk_7D4;
    /* 0x7D6 */ u8 p1[2];
    /* 0x7D8 */ u32 unk_7D8;
    /* 0x7DC */ u32 unk_7DC;
} HelpSlotsThran;

typedef struct {
    /* 0x0000 */ u8 pad0[0x450];
    /* 0x0450 */ GlowItemMoby *obj;
    /* 0x0454 */ u8 unk_454[0x1C];
    /* 0x0470 */ s32 unk_470;
    /* 0x0474 */ u8 unk_474[4];
    /* 0x0478 */ s32 item_in_hand;
    /* 0x047C */ f32 unk_47C;
    /* 0x0480 */ u8 unk_480[0x1564];
    /* 0x19E4 */ u8 state;
    /* 0x19E5 */ u8 unk_19E5[0x22];
    /* 0x1A07 */ u8 firing;
} HeroItemGlowView;

typedef struct {
    /* 0x00 */ void *buf_a;
    /* 0x04 */ void *buf_b;
    /* 0x08 */ void *buf_c;
    /* 0x0C */ s32 count;
} HmacKeyBuffers;

typedef struct {
    /* 0x00 */ vu0_v4 momentum;
    /* 0x10 */ struct Moby *attacker;
    /* 0x14 */ s32 flags;
    /* 0x18 */ u8 type;
    /* 0x19 */ u8 mode;
    /* 0x1A */ u16 attacker_class;
    /* 0x1C */ f32 damage;
    /* 0x20 */ s32 pushed;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 extra;
} HoloDrainDamage;

typedef struct {
    /* 0x00 */ u8 beam[0x20];
    /* 0x20 */ Vec4f position;
    /* 0x30 */ u8 unk_30[0x70];
    /* 0xA0 */ struct Moby *shield;
    /* 0xA4 */ struct Moby *moby;
    /* 0xA8 */ u8 unk_A8[0x8];
} HoloDrainLink;

typedef struct {
    /* 0x000 */ u8 unk_00[0x20];
    /* 0x020 */ s32 heal_timer;
    /* 0x024 */ u8 unk_24[0x2];
    /* 0x026 */ s16 hits;
    /* 0x028 */ u8 unk_28[0x2C];
    /* 0x054 */ s32 heal;
    /* 0x058 */ u8 unk_58[0xC];
    /* 0x064 */ s32 drain_timer;
    /* 0x068 */ u8 unk_68[0x28];
    /* 0x090 */ HoloDrainLink links[12];
} HoloShieldVars;

typedef struct {
    /* 0x00 */ vu0_v4 position;
    /* 0x10 */ u8 pad10[8];
    /* 0x18 */ u8 kind;
    /* 0x19 */ u8 pad19;
    /* 0x1A */ u16 cls;
    /* 0x1C */ s32 pad1C;
    /* 0x20 */ u32 flags;
    /* 0x24 */ u8 unk_24[12];
} HomingShotDamage;

typedef struct {
    /* 0x000 */ u8 pad0[0x70];
    /* 0x070 */ f32 half_width;
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ u8 unk_78[0x98];
    /* 0x110 */ vu0_v4 unk_110;
    /* 0x120 */ u8 unk_120[0x130];
    /* 0x250 */ s32 frames_left;
    /* 0x254 */ u8 unk_254[4];
    /* 0x258 */ s32 counter;
    /* 0x25C */ u8 unk_25C[0x58];
    /* 0x2B4 */ s32 unk_2B4;
    /* 0x2B8 */ u8 unk_2B8[0x18];
    /* 0x2D0 */ vu0_v4 position;
    /* 0x2E0 */ vu0_v4 position2;
    /* 0x2F0 */ u8 unk_2F0[0x80];
    /* 0x370 */ vu0_v4 rotation;
    /* 0x380 */ vu0_v4 unk_380;
} HopBotVars;

typedef struct {
    /* 0x00 */ u8 b[16];
} HopMessageQuadword;

typedef struct {
    /* 0x000 */ u8 pad0[0x160];
    /* 0x160 */ f32 unk_160;
    /* 0x164 */ f32 unk_164;
} HoverEnemyTargetPvarsUs;

typedef struct {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 pad[238];
} HydraChargeWeaponRow;

typedef struct {
    /* 0x00 */ vu0_q dir;
    /* 0x10 */ void *owner;
    /* 0x14 */ s32 flags;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 oclass;
    /* 0x1C */ f32 damage;
    /* 0x20 */ s32 unk_20;
} HydraDirectDamage;

typedef struct {
    /* 0x00 */ f32 vector[4];
    /* 0x10 */ u8 *owner;
    /* 0x14 */ u32 flags;
    /* 0x18 */ u8 kind;
    /* 0x19 */ u8 subtype;
    /* 0x1A */ u16 class_id;
    /* 0x1C */ f32 damage;
    /* 0x20 */ s32 enabled;
} HydraSpitDamage;

typedef struct {
    /* 0x000 */ vu0_v4 position;
    /* 0x010 */ u8 pad[0x450];
} HydraSpitStrikeCamera;

typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 b;
} HydraTargetFilter;

typedef struct {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 level;
    /* 0x02 */ u8 unk_02[0x6A];
    /* 0x6C */ f32 damage;
} HydraWeaponRow;

typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s32 (*unk_20)(void);
} Iface2;

typedef struct {
    /* 0x00 */ vu0_v4 from;
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ vu0_v4 vel;
    /* 0x30 */ u8 *owner;
    /* 0x34 */ Vec3f *ext;
    /* 0x38 */ s32 n;
    /* 0x3C */ f32 radius;
    /* 0x40 */ f32 bounce;
    /* 0x44 */ f32 factor;
    /* 0x48 */ s32 i78;
    /* 0x4C */ s32 i7C;
    /* 0x50 */ s32 i80;
    /* 0x54 */ s32 result;
    /* 0x58 */ s32 i88;
    /* 0x5C */ f32 f8C;
} InfectorBlobSweep;

typedef struct {
    /* 0x000 */ u8 pad0[0x694];
    /* 0x694 */ s32 base;
    /* 0x698 */ u8 unk_698[0x5B8];
    /* 0xC50 */ DiscFileEntry t0[6];
    /* 0xC80 */ DiscFileEntry t1[13];
} InfoSlideshowUpdateDiscToc;

typedef union {
    u8 b[8];
    u32 w[2];
} ItemGlowScrambleBuf;

typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s32 unk_04;
} ItemL05PickupUpdateView;

typedef struct {
    /* 0x00 */ u8 pad0[0xDC];
    /* 0xDC */ s32 unk_DC;
} ItemMachineProducedVars;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
} ItemPickupSceneFlags;

typedef struct {
    /* 0x00 */ vu0_q pos;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 pad14[0x8];
    /* 0x1C */ s16 timer;
    /* 0x1E */ u8 item;
    /* 0x1F */ u8 unk_1F;
} ItemPickupUpdateItemPickupVars;

typedef struct {
    /* 0x00 */ u8 pad0[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 unk_0C[0x4];
    /* 0x10 */ f32 rotation_z;
    /* 0x14 */ s16 unk_14;
} ItemScenePickupVars;

typedef struct {
    /* 0x00 */ vu0_v4 r[4];
} JobaRingMatrixUs;

typedef struct {
    /* 0x00 */ vu0_v4 v[4];
    /* 0x40 */ s32 c[4];
    /* 0x50 */ u8 unk_50[0x40];
} JobaRingQuadUs;

typedef struct {
    /* 0x00 */ vu0_v4 r[3];
} JobaRingStepMatrixUs;

typedef struct {
    /* 0x00 */ u8 unk_00[0x2C];
    /* 0x2C */ f32 unk_2C;
} KerwanBreakableHit;

typedef struct {
    /* 0x00 */ f32 scale;
    /* 0x04 */ u8 unk_04[8];
    /* 0x0C */ f32 pitch;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 speed;
    /* 0x18 */ s32 bolts;
} Kind;

typedef struct {
    /* 0x000 */ int first;
    /* 0x004 */ int count;
    /* 0x008 */ char pad[8];
    /* 0x010 */ vu0_v4 v[200];
} KorosBreakableConeBuildUpdateKorosConePointTable;

typedef struct {
    /* 0x00 */ u8 b[4];
} KorosVentMobyUpdateView;

typedef struct {
    /* 0x00 */ vu0_v4 v[4];
    /* 0x40 */ u32 color[4];
    /* 0x50 */ f32 uv[4][2];
    /* 0x70 */ unsigned long zero;
    /* 0x78 */ unsigned long texture;
    /* 0x80 */ unsigned long tag;
    /* 0x88 */ unsigned long prim;
} LandingMarkerQuad;

typedef struct {
    /* 0x00 */ vu0_v4 a;
    /* 0x10 */ vu0_v4 b;
    /* 0x20 */ vu0_v4 position;
    /* 0x30 */ vu0_v4 attached;
    /* 0x40 */ f32 angle[3];
    /* 0x4C */ f32 rate[3];
    /* 0x58 */ f32 size[3];
    /* 0x64 */ f32 angle2[3];
    /* 0x70 */ f32 rate2[3];
    /* 0x7C */ f32 size2[3];
    /* 0x88 */ s32 kind;
    /* 0x8C */ u8 *owner;
    /* 0x90 */ u8 *attachment;
    /* 0x94 */ s32 timer;
    /* 0x98 */ s32 duration;
    /* 0x9C */ s32 finished;
} LavaPoolsUpdateCoilArc;

typedef struct {
    /* 0x00 */ s32 stage;
    /* 0x04 */ s32 busy;
    /* 0x08 */ s32 archive0;
    /* 0x0C */ s32 archive1;
} LevelArchiveLoadState;

typedef struct {
    /* 0x00 */ int offset;
    /* 0x04 */ int size;
} LevelBlobEntry;

typedef struct {
    /* 0x00 */ float unk_00;
    /* 0x04 */ float unk_04;
    /* 0x08 */ float unk_08;
    /* 0x0C */ int unk_0C;
    /* 0x10 */ float unk_10;
    /* 0x14 */ float unk_14;
    /* 0x18 */ float unk_18;
    /* 0x1C */ int heap;
} LevelCameraRecord;

typedef struct {
    /* 0x00 */ int key;
    /* 0x04 */ int off;
} LevelGatedIdRow;

typedef union {
    vu0_q q;
    float f[4];
    int i[4];
} LevelVec4;

typedef struct {
    /* 0x00 */ LevelVec4 row[4];
} LevelMatrix;

typedef struct {
    /* 0x00 */ char unk_00[0x24];
    /* 0x24 */ float unk_24;
    /* 0x28 */ char unk_28[0x1C];
    /* 0x44 */ unsigned short unk_44;
} LevelMobyClass;

typedef struct {
    /* 0x00 */ CollisionLoadView head;
    /* 0x10 */ char *data;
    /* 0x14 */ int unk_14;
    /* 0x18 */ char unk_18[8];
} LevelRail;

typedef struct {
    /* 0x00 */ char unk_00[8];
    /* 0x08 */ int unk_08;
    /* 0x0C */ char unk_0C[0x84];
} LevelSoundInstance;

typedef struct {
    /* 0x00 */ vu0_v4 direction;
    /* 0x10 */ u8 *source;
    /* 0x14 */ u32 flags;
    /* 0x18 */ u8 kind;
    /* 0x19 */ u8 subtype;
    /* 0x1A */ u16 class_id;
    /* 0x1C */ f32 damage;
    /* 0x20 */ s32 enabled;
} LightningBoltHit;

typedef struct {
    /* 0x00 */ s32 words[13];
} LoadLocalBlock;

typedef struct {
    /* 0x00 */ char unk_00[0x1];
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ char unk_02[0x6];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ char _pC[0x4];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ char unk_18[0x4];
    /* 0x1C */ u8 unk_1C;
    /* 0x1D */ char _p1D[0x33];
    /* 0x50 */ s32 unk_50;
} LoginLobby;

typedef struct {
    /* 0x00 */ u8 unk_00[2];
    /* 0x02 */ s16 n;
    /* 0x04 */ u8 unk_04[0xC];
    /* 0x10 */ s32 *list;
    /* 0x14 */ u8 unk_14[0x1C];
} MapArea;

typedef struct {
    /* 0x00 */ u8 unk_00[12];
    /* 0x0C */ void (*f12)(void *);
} MissionScreenGetView;

typedef struct {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ MissionScreenGetView *vt;
} MapScreenStartView;

typedef struct {
    /* 0x00 */ vu0_v4 dir;
    /* 0x10 */ u8 pad10[8];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 pad19;
    /* 0x1A */ u16 oclass;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ s32 flags;
    /* 0x24 */ u8 unk_24[0xC];
} MegabotShellDamage;

typedef struct {
    /* 0x00 */ vu0_v4 dir;
    /* 0x10 */ u8 pad10[8];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 oclass;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ s32 flags;
    /* 0x24 */ u8 unk_24[0xC];
} MegabotShotDamage;

typedef struct {
    /* 0x000 */ u8 pad[0x100];
    /* 0x100 */ s32 slot[16];
} MegaturretList;

typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ u8 unk_04[8];
    /* 0x0C */ s32 val;
    /* 0x10 */ u8 unk_10[0x90];
} MemoryCardSlot;

typedef struct {
    /* 0x00 */ u8 pad0[0x54];
    /* 0x54 */ u16 ammo;
    /* 0x56 */ u8 unk_56[0x9A];
} MiniturretAmmoRow;

typedef struct {
    /* 0x00 */ void (*unk_00)(void *);
    /* 0x04 */ void (*unk_04)(void *, void *);
    /* 0x08 */ void (*unk_08)(void *, void *);
    /* 0x0C */ void (*unk_0C)(void *, void *);
    /* 0x10 */ void (*unk_10)(void *, s32);
    /* 0x14 */ u8 unk_14[0x1C];
    /* 0x30 */ void (*unk_30)(void *);
    /* 0x34 */ s32 (*unk_34)(void *);
    /* 0x38 */ void (*unk_38)(void *, void *, f32);
    /* 0x3C */ u8 unk_3C[0x14];
    /* 0x50 */ s32 (*unk_50)(void);
    /* 0x54 */ s32 (*unk_54)(void *);
    /* 0x58 */ void (*unk_58)(void *);
} MissionLinkedVtable;

typedef struct {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ void (*unk_18)(void);
} MissionResultUpdateView;

typedef struct {
    /* 0x000 */ u8 pad0[132];
    /* 0x084 */ s32 w132;
    /* 0x088 */ s32 w136;
    /* 0x08C */ s32 w140;
    /* 0x090 */ s32 arr144[16];
    /* 0x0D0 */ s32 arr208[16];
} MissionVoiceQueue;

typedef struct {
    /* 0x00 */ u8 unk_00[0x6C];
    /* 0x6C */ u8 reset;
    /* 0x6D */ u8 unk_6D[0x43];
    /* 0xB0 */ s32 ids[4];
    /* 0xC0 */ s32 times[4];
    /* 0xD0 */ s32 flags[4];
    /* 0xE0 */ s32 mobys[4];
} MissionVoiceTriggerVars;

typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ vu0_q pos;
    /* 0x20 */ u8 rest[0xE0];
} MobyArrayEntry;

typedef struct {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ f32 scale;
} MobyClassScaleView;

typedef struct {
    /* 0x00 */ s32 cap;
    /* 0x04 */ s32 size;
    /* 0x08 */ unsigned long *data;
} MontgomerySquareBigNum;

typedef struct {
    /* 0x0000 */ u8 unk_00[0xA0];
    /* 0x00A0 */ vu0_v4 posA0;
    /* 0x00B0 */ u8 unk_B0[0x2474];
    /* 0x2524 */ s32 unk_2524;
} MorphedCritterOwner;

typedef struct {
    /* 0x000 */ u8 unk_00[0xB0];
    /* 0x0B0 */ s32 unk_B0;
    /* 0x0B4 */ u8 unk_B4[0xB4];
    /* 0x168 */ u8 unk_168[0x18];
    /* 0x180 */ s32 unk_180;
    /* 0x184 */ u8 unk_184[8];
    /* 0x18C */ MorphedCritterOwner *owner;
} MorphedCritterUpdateMorphedCritterVars;

typedef struct {
    /* 0x00 */ vu0_v4 v;
    /* 0x10 */ u8 *owner;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ s16 oclass;
    /* 0x1C */ f32 speed;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ f32 speed2;
    /* 0x28 */ u8 unk_28[8];
} MortarShellDamage;

typedef struct {
    /* 0x00 */ char *a;
    /* 0x04 */ char *b;
    /* 0x08 */ char *c;
} MpEntryAltView;

typedef struct {
    /* 0x00 */ u8 pad0[0x40];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u8 unk_44[0x68];
    /* 0xAC */ s32 group;
    /* 0xB0 */ s32 group2;
    /* 0xB4 */ s32 unk_B4;
    /* 0xB8 */ s32 unk_B8;
    /* 0xBC */ s32 unk_BC;
} MpNodeSendVars;

typedef struct {
    /* 0x00 */ int unk_00;
    /* 0x04 */ int unk_04;
    /* 0x08 */ int unk_08;
    /* 0x0C */ unsigned c;
    /* 0x10 */ int kind;
    /* 0x14 */ unsigned char flag;
} MuseumUnlockEntryUs;

typedef struct {
    /* 0x00 */ int key;
    /* 0x04 */ int off;
} MuseumUnlockLevelUs;

typedef struct {
    /* 0x00 */ vu0_q data;
    /* 0x10 */ s32 gun;
    /* 0x14 */ u8 pad[4];
    /* 0x18 */ u8 kind;
    /* 0x19 */ u8 flag;
    /* 0x1A */ u16 cls;
    /* 0x1C */ u8 tail[0x14];
} N60DamageInfo;

typedef struct {
    /* 0x00 */ s32 index;
    /* 0x04 */ u8 unk_04[0xC];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 slot;
    /* 0x18 */ s32 class_id;
    /* 0x1C */ u8 *target;
    /* 0x20 */ vu0_v4 vel;
    /* 0x30 */ s32 shadow;
    /* 0x34 */ s32 ticks;
    /* 0x38 */ f32 inv_ticks;
    /* 0x3C */ s32 hits;
    /* 0x40 */ f32 unk_40;
} N90BulletUpdateN90BulletVars;

typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s32 unk_04;
} NanopakPickupUpdateView;

typedef struct {
    /* 0x00 */ u8 *w4;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 y8;
    /* 0x0C */ f32 angle;
    /* 0x10 */ f32 orb_position_x;
    /* 0x14 */ f32 y14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ s16 life;
    /* 0x1E */ s16 life2;
} NanotechOrbFlight;

typedef struct {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09[3];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 y14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ NanotechOrbFlight s;
} NanotechOrbParticle;

typedef struct {
    /* 0x00 */ u8 *w4;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 y8;
    /* 0x0C */ f32 angle;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 y14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ s16 flight_ticks;
    /* 0x1E */ s16 flight_ticks2;
} NanotechPickupFlight;

typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 angle;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ s32 platform;
    /* 0x10 */ vu0_v4 point;
    /* 0x20 */ f32 unk_20[3];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ NanotechOrbParticle *ptr[3];
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s16 boost_ticks;
    /* 0x46 */ u8 unk_46;
    /* 0x47 */ u8 unk_47;
    /* 0x48 */ u16 unk_48[4];
    /* 0x50 */ f32 unk_50[4];
    /* 0x60 */ u8 unk_60[0x10];
    /* 0x70 */ s32 unk_70;
} NanotechPickupVars;

typedef struct {
    /* 0x00 */ GatlingVec4 unk_00;
    /* 0x10 */ GatlingVec4 pos;
    /* 0x20 */ GatlingVec4 v32;
    /* 0x30 */ u8 unk_30[32];
    /* 0x50 */ s32 w80;
    /* 0x54 */ u8 unk_54[20];
    /* 0x68 */ u8 *pvars;
} NavFindWaypointMoby;

typedef struct {
    /* 0x00 */ s32 links[8];
    /* 0x20 */ u8 pad20[0xC];
    /* 0x2C */ s32 active;
    /* 0x30 */ s32 target;
    /* 0x34 */ u8 unk_34[8];
    /* 0x3C */ s32 src;
} NodeColourVars;

typedef struct {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ s16 unk_04;
} NodeDamageRecord;

typedef struct {
    /* 0x00 */ u8 pad[0xA8];
    /* 0xA8 */ s32 a[1];
} NodeOwnerTable;

typedef struct {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ s32 w;
} __attribute__((aligned(16))) NodeTurretAimView;

typedef struct {
    /* 0x000 */ u8 pad0[0x220];
    /* 0x220 */ void *moby;
    /* 0x224 */ u8 unk_224[4];
    /* 0x228 */ s32 unk_228;
    /* 0x22C */ s32 unk_22C;
    /* 0x230 */ s32 unk_230;
    /* 0x234 */ s32 damage;
    /* 0x238 */ s32 unk_238;
    /* 0x23C */ f32 unk_23C;
    /* 0x240 */ f32 blast_radius;
    /* 0x244 */ s32 unk_244;
    /* 0x248 */ s32 unk_248;
    /* 0x24C */ u8 unk_24C[4];
    /* 0x250 */ f32 unk_250;
    /* 0x254 */ u8 unk_254[8];
    /* 0x25C */ f32 unk_25C;
} NodeTurretUpdateView;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ s32 unk_14;
} ObaniBlastHazardVars;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 collision;
    /* 0x14 */ u8 pad14[0x10];
    /* 0x24 */ f32 scale;
    /* 0x28 */ u8 unk_28[0x1C];
    /* 0x44 */ u16 unk_44;
} ObaniBossClass;

typedef struct {
    /* 0x000 */ u8 pad0[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[0xE];
    /* 0x044 */ u8 unk_44;
    /* 0x045 */ u8 damage;
    /* 0x046 */ u8 damage2;
    /* 0x047 */ u8 unk_47[0x69];
    /* 0x0B0 */ vu0_v4 unk_B0;
    /* 0x0C0 */ s32 target;
    /* 0x0C4 */ s16 unk_C4;
    /* 0x0C6 */ u8 unk_C6[0xA];
    /* 0x0D0 */ vu0_v4 hit_block;
    /* 0x0E0 */ u8 padE0;
    /* 0x0E1 */ u8 unk_E1;
    /* 0x0E2 */ u8 unk_E2;
    /* 0x0E3 */ u8 unk_E3[0x25];
    /* 0x108 */ s16 unk_108;
    /* 0x10A */ u8 unk_10A[0x9A];
    /* 0x1A4 */ f32 unk_1A4;
    /* 0x1A8 */ f32 unk_1A8;
    /* 0x1AC */ f32 unk_1AC;
    /* 0x1B0 */ u8 unk_1B0[0x18];
    /* 0x1C8 */ s32 unk_1C8;
    /* 0x1CC */ u8 unk_1CC[0x64];
    /* 0x230 */ vu0_v4 unk_230;
    /* 0x240 */ s32 unk_240;
    /* 0x244 */ f32 goal[4];
    /* 0x254 */ u8 unk_254[0xAC];
    /* 0x300 */ s8 unk_300;
    /* 0x301 */ s8 unk_301;
    /* 0x302 */ u8 unk_302[4];
    /* 0x306 */ s16 unk_306;
    /* 0x308 */ f32 unk_308;
    /* 0x30C */ s16 unk_30C;
    /* 0x30E */ u8 unk_30E[0xA];
    /* 0x318 */ f32 moby;
} ObaniBossUpdateObaniBossVars;

typedef struct {
    /* 0x000 */ u8 pad0[0x44];
    /* 0x044 */ s16 count;
    /* 0x046 */ u8 unk_46[0x15A];
    /* 0x1A0 */ u8 *mobys[1];
} ObaniCutsceneScene;

typedef struct {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ u8 *follow;
    /* 0x74 */ u8 unk_74[0x10];
    /* 0x84 */ s16 record_index;
    /* 0x86 */ s16 cls;
    /* 0x88 */ u8 unk_88[0xC];
    /* 0x94 */ s32 player;
} ObaniGravityCameraObject;

typedef union {
    ConeWaveDamage hit;
    vu0_v4 v[4];
} ObaniShockwaveScratch;

typedef struct {
    /* 0x00 */ vu0_v4 m[4];
    /* 0x40 */ s32 col[4];
    /* 0x50 */ f32 uv[8];
    /* 0x70 */ long unk_70;
    /* 0x78 */ long tex0;
    /* 0x80 */ long unk_80;
    /* 0x88 */ long unk_88;
} __attribute__((aligned(16))) ObaniShockwaveSpawnView;

typedef struct {
    /* 0x00 */ int key;
    /* 0x04 */ int off;
} ObaniUnlockLevelEntry;

typedef struct {
    /* 0x00 */ void (*unk_00)(void);
    /* 0x04 */ u8 unk_04[0x24];
    /* 0x28 */ void (*unk_28)(u8 *, s32, s32);
    /* 0x2C */ void (*unk_2C)(u8 *);
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ u8 unk_40[0xc];
    /* 0x4C */ s32 (*unk_4C)(u8 *);
} ObjectiveClassInterface;

typedef struct {
    /* 0x000 */ u8 pad[0x6BC];
    /* 0x6BC */ s32 unk_6BC;
} ObjectiveLinkedMobyVars;

typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 b;
    /* 0x08 */ s32 c;
} OptionsRowValue;

typedef struct {
    /* 0x00 */ u8 unk_00[0x64];
    /* 0x64 */ void (*update)(void *);
    /* 0x68 */ u8 unk_68[0x42];
    /* 0xAA */ s16 oclass;
    /* 0xAC */ u8 unk_AC[0x54];
} OverlayUpdateOverlayMoby;

typedef struct {
    /* 0x00 */ vu0_v4 r[4];
} OverlayViewBasis;

typedef struct {
    /* 0x00 */ vu0_v4 a;
    /* 0x10 */ vu0_v4 b;
} OverlayViewPair;

typedef struct {
    /* 0x00 */ char unk_00[0x20];
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ char unk_21[0x47];
    /* 0x68 */ void *owner_pvars;
    /* 0x6C */ char _p6C[0x3E];
    /* 0xAA */ s16 unk_AA;
    /* 0xAC */ char _pAC[0x44];
    /* 0xF0 */ vu0_q rotation;
} OwnerAxisEffectOwner;

typedef struct {
    /* 0x00 */ OwnerAxisEffectOwner *owner;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ f32 unk_0C;
} OwnerAxisEffectVars;

typedef struct {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ f32 position[4];
    /* 0x20 */ char unk_20[0x3];
    /* 0x23 */ u8 opacity;
    /* 0x24 */ char unk_24[0x8];
    /* 0x2C */ f32 scale;
    /* 0x30 */ char unk_30[0x38];
    /* 0x68 */ OwnerAxisEffectVars *pvars;
    /* 0x6C */ char _p6C[0x84];
    /* 0xF0 */ vu0_q rotation;
} OwnerAxisEffectMoby;

typedef struct {
    /* 0x000 */ u8 unk_00[8];
    /* 0x008 */ MemoryCardSlot pad[2];
    /* 0x148 */ u8 unk_148[0x14];
    /* 0x15C */ s32 unk_15C;
    /* 0x160 */ u8 unk_160[4];
    /* 0x164 */ s32 unk_164;
    /* 0x168 */ s32 unk_168;
} Pads;

typedef struct {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 w;
} __attribute__((aligned(16))) PathMeasureLengthsView;

typedef struct {
    /* 0x000 */ u8 pad0[0x140];
    /* 0x140 */ s32 idx;
} PatrollerInitView;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 pos[4];
    /* 0x20 */ u8 unk_20[0x11];
    /* 0x31 */ u8 on;
    /* 0x32 */ u8 unk_32[0x35];
    /* 0x68 */ PatrollerInitView *pvars;
    /* 0x6C */ u8 pad3[0x8c];
    /* 0xF8 */ f32 slew;
} PatrollerCarryPassengerView;

typedef struct {
    /* 0x000 */ u8 pad0[0xB4];
    /* 0x0B4 */ struct Moby *unk_B4;
    /* 0x0B8 */ u8 unk_B8[0x68];
    /* 0x120 */ vu0_v4 point;
    /* 0x130 */ vu0_v4 unk_130;
    /* 0x140 */ s32 moby_index;
    /* 0x144 */ u8 unk_144[4];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ s32 map_path_index;
    /* 0x150 */ u8 unk_150[8];
    /* 0x158 */ s32 unk_158;
    /* 0x15C */ s16 unk_15C;
    /* 0x15E */ s16 unk_15E;
    /* 0x160 */ u8 unk_160[0x14];
    /* 0x174 */ struct Moby *unk_174;
    /* 0x178 */ u8 pad178;
    /* 0x179 */ u8 unk_179;
    /* 0x17A */ s16 unk_17A;
} PatrollerInitPatrollerVars;

typedef struct {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 pad20[0x24];
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ u8 unk_54[0x10];
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ u16 counter;
} PhoenixAreaHelpUpdateView;

typedef struct {
    /* 0x00 */ u8 pad0[0x8A];
    /* 0x8A */ u16 max;
    /* 0x8C */ u8 unk_8C[0x64];
} __attribute__((aligned(16))) PhoenixFlythroughStationUpdateView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[0xF];
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u8 unk_32[2];
    /* 0x34 */ u8 unk_34;
    /* 0x35 */ u8 unk_35[0xE];
    /* 0x43 */ u8 unk_43;
    /* 0x44 */ u8 unk_44[0x23];
    /* 0x67 */ u8 unk_67;
    /* 0x68 */ u8 unk_68[4];
    /* 0x6C */ u8 unk_6C;
    /* 0x6D */ u8 unk_6D[2];
    /* 0x6F */ u8 unk_6F;
    /* 0x70 */ u8 unk_70[0x38];
    /* 0xA8 */ u8 unk_A8;
} PhoenixFollowerEventMoby;

typedef struct {
    /* 0x000 */ u8 p[0x310];
    /* 0x310 */ s32 cuboid_index;
    /* 0x314 */ u8 unk_314[4];
    /* 0x318 */ s32 unk_318;
} PhoenixFollowerEventPvars;

typedef struct {
    /* 0x00 */ u8 pad0[0x58];
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ u8 pad5C[0x74];
    /* 0xD0 */ vu0_v4 unk_D0;
} PhoenixFollowerIdlePvars;

struct PhoenixFollowerPvars {
    /* 0x000 */ u8 unk_00[0x120];
    /* 0x120 */ u8 goal[0x80];
    /* 0x1A0 */ u8 look[0x174];
    /* 0x314 */ s32 unk_314;
    /* 0x318 */ u8 unk_318[4];
    /* 0x31C */ s32 zone;
    /* 0x320 */ u8 unk_320[0x10];
    /* 0x330 */ f32 unk_330;
    /* 0x334 */ f32 unk_334;
    /* 0x338 */ s16 unk_338;
    /* 0x33A */ s16 unk_33A;
    /* 0x33C */ s16 unk_33C;
    /* 0x33E */ s16 unk_33E;
    /* 0x340 */ s32 unk_340;
};

typedef struct {
    /* 0x00 */ u8 pad[8];
    /* 0x08 */ f32 vel[2];
    /* 0x10 */ f32 pos[2];
    /* 0x18 */ s32 tm[2];
} PhoenixGlintVars;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 c;
    /* 0x0D */ u8 d;
    /* 0x0E */ u8 e;
    /* 0x0F */ u8 pad0F;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ s32 pad18;
    /* 0x1C */ s16 unk_1C;
    /* 0x1E */ u8 unk_1E;
    /* 0x1F */ u8 unk_1F;
    /* 0x20 */ u8 pad20[4];
    /* 0x24 */ s32 unk_24;
} PhoenixHelpControllerVars;

typedef struct {
    /* 0x00 */ u8 pad[0x20];
    /* 0x20 */ struct Moby *q;
} PhoenixHingedCoverHit;

typedef struct {
    /* 0x000 */ char p[0x11C];
    /* 0x11C */ s32 a;
    /* 0x120 */ char b[1];
} PhoenixIdleCharacterVars;

typedef struct {
    /* 0x00 */ s32 list[4];
    /* 0x10 */ s32 timer;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18[4];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
} PhoenixStationVars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34[0x40];
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ u8 unk_78[8];
    /* 0x80 */ s32 item_byte;
} PickupEventVars;

typedef struct {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ u32 unk_08;
} PickupGiveToPlayerView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 unk_28[4];
    /* 0x2C */ f32 unk_2C;
} PickupHitRecord;

typedef struct {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ u8 unk_78[0xC];
    /* 0x84 */ s32 unk_84;
} PickupPollVars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 unk_21[0x47];
    /* 0x68 */ PickupPollVars *pvar;
    /* 0x6C */ u8 unk_6C[0x3C];
    /* 0xA8 */ u8 unk_A8;
} PickupPollStateSelf;

typedef union {
    u8 b[8];
    u32 w[2];
    u16 h[4];
    f32 f[4];
    vu0_q q;
} PickupScrambleBuf;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 collision;
    /* 0x14 */ u8 pad14[0x30];
    /* 0x44 */ u16 unk_44;
} PickupUpdateView;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0x18];
    /* 0x1C */ f32 unk_1C;
} PlasmaStormAimState;

typedef struct {
    /* 0x00 */ s32 bolts;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 max_health;
    /* 0x0C */ s32 unk_0C;
} PlayerBoltsAndHealth;

typedef struct {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ f32 unk_24;
} ProximityHazardClass;

typedef struct {
    union {
        vu0_q q;
        f32 f[4];
    } v;
    void *owner;
    s32 flags;
    u8 unk_18;
    u8 unk_19;
    u16 oclass;
    f32 unk_1C;
    s32 unk_20;
} Query;

typedef struct {
    /* 0x00 */ vu0_v4 direction;
    /* 0x10 */ u8 unk_10[8];
    /* 0x18 */ u8 kind;
    /* 0x19 */ u8 mode;
    /* 0x1A */ u16 cls;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 flags;
    /* 0x24 */ u8 unk_24[12];
} QwackDuckV5ExplodeDamage;

typedef struct {
    /* 0x00 */ vu0_v4 pos[4];
    /* 0x40 */ u32 col[4];
    /* 0x50 */ f32 uv[4][2];
    /* 0x70 */ long a;
    /* 0x78 */ long tex;
    /* 0x80 */ long c;
    /* 0x88 */ long d;
} QwackTubeQuad;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[0x10];
} RangerBotCheckPlayersNearView;

typedef struct {
    /* 0x00 */ u8 pad0[0x70];
    /* 0x70 */ s32 out_uids[5];
    /* 0x84 */ u8 pad84_[0x0];
    /* 0x84 */ s32 unk_84;
    /* 0x88 */ u8 unk_88[0x8];
    /* 0x90 */ s32 unk_90;
    /* 0x94 */ u8 unk_94[0x4];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 unk_9C[0x4];
    /* 0xA0 */ s32 unk_A0;
    /* 0xA4 */ s32 unk_A4[5];
    /* 0xB8 */ u8 unk_B8[0x4];
    /* 0xBC */ s32 unk_BC;
} RangerBotSpawnerVars;

typedef struct {
    /* 0x00 */ u8 pad[0x1C];
    /* 0x1C */ s32 (*same_team)(u8 *g, s32 team);
} RangerGuberVtable;

typedef struct {
    /* 0x00 */ u8 pad[0x88];
    /* 0x88 */ s32 unk_88[1];
} RangerLegsUpdateTeamCodeTable;

typedef struct {
    /* 0x00 */ u8 pad0[0x88];
    /* 0x88 */ s32 unk_88[1];
} RangerLegsUpdateView;

typedef union {
    u8 b[8];
    u32 w[2];
    f32 f[4];
} RechargeStationUpdateView;

typedef struct {
    /* 0x00 */ f32 v[4][4];
    /* 0x40 */ u8 pad40[0x10];
    /* 0x50 */ f32 w[4][2];
    /* 0x70 */ unsigned long unk_70;
    /* 0x78 */ u8 unk_78[8];
    /* 0x80 */ unsigned long unk_80;
} RibbonQuad;

typedef struct {
    /* 0x00 */ u8 pad0[3];
    /* 0x03 */ u8 alpha;
    /* 0x04 */ s32 col0;
    /* 0x08 */ u8 pad8[2];
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s32 col1;
    /* 0x10 */ f32 p0[4];
    /* 0x20 */ f32 p1[4];
} RidePlatformStreak;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[0x74];
    /* 0x95 */ u8 unk_95;
    /* 0x96 */ u8 unk_96[0x2A];
    /* 0xC0 */ vu0_v4 unk_C0[3];
    /* 0xF0 */ u8 unk_F0[8];
    /* 0xF8 */ f32 angle;
} RigAimBody;

typedef struct {
    /* 0x00 */ s32 joint;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[0x10];
} RigAimJoint;

typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s32 n;
    /* 0x0C */ RigAimJoint *e;
    /* 0x10 */ u8 unk_10[0xC];
    /* 0x1C */ f32 angle;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
} RigAimSettings;

typedef struct {
    /* 0x000 */ u8 unk_00[0x44];
    /* 0x044 */ s16 unk_44;
    /* 0x046 */ u8 unk_46[0x1E];
    /* 0x064 */ void *moby;
    /* 0x068 */ RigAimSettings *cfg;
    /* 0x06C */ u8 unk_6C[4];
    /* 0x070 */ vu0_v4 unk_70;
    /* 0x080 */ u8 unk_80[0x20];
    /* 0x0A0 */ u8 ent[0xBC0];
    /* 0xC60 */ s32 unk_C60;
    /* 0xC64 */ u8 unk_C64[0x7C];
    /* 0xCE0 */ s32 unk_CE0;
    /* 0xCE4 */ u8 unk_CE4[8];
    /* 0xCEC */ s32 unk_CEC;
    /* 0xCF0 */ u8 unk_CF0[0xA0];
    /* 0xD90 */ vu0_v4 unk_D90[3];
} RigAimVars;

typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 angle;
    /* 0x08 */ u8 pad08[8];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ f32 unk_30[4];
} RisingGlowsUpdateRisingGlowsVars;

typedef struct {
    /* 0x00 */ f32 link_length;
    /* 0x04 */ f32 accel_z;
    /* 0x08 */ f32 velocity_scale;
    /* 0x0C */ f32 floor_offset;
    /* 0x10 */ f32 anchor_radius;
    /* 0x14 */ u8 constraint_passes;
    /* 0x15 */ u8 fixed_count;
    /* 0x16 */ u8 anchor_start;
    /* 0x17 */ u8 max_span;
    /* 0x18 */ u8 unk_18[8];
} RopeParams;

typedef struct {
    /* 0x000 */ vu0_v4 link[8];
    /* 0x080 */ vu0_v4 prev[8];
    /* 0x100 */ vu0_v4 anchor;
    /* 0x110 */ RopeParams *params_from;
    /* 0x114 */ RopeParams *params_to;
    /* 0x118 */ s32 joint;
    /* 0x11C */ u8 unk_11C[12];
    /* 0x128 */ f32 floor_z;
} RopeState;

typedef struct {
    /* 0x00 */ vu0_v4 pos;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 spin;
    /* 0x2C */ s32 spin2;
    /* 0x30 */ u8 pad30[0x80];
} RotatingLaserBeam;

typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 unk_20[0x90];
} RotatingLaserDrawBeam;

typedef struct {
    /* 0x000 */ u8 pad[4];
    /* 0x004 */ s32 colour;
    /* 0x008 */ s32 unk_08;
    /* 0x00C */ u8 unk_0C[0x34];
    /* 0x040 */ RotatingLaserDrawBeam e[4];
    /* 0x300 */ u8 pad3[0x0];
    /* 0x300 */ u8 unk_300[4];
} RotatingLaserDrawVars;

typedef struct {
    /* 0x000 */ f32 unk_00;
    /* 0x004 */ s32 spin;
    /* 0x008 */ s32 unk_08;
    /* 0x00C */ u8 unk_0C[4];
    /* 0x010 */ s32 unk_10;
    /* 0x014 */ s32 unk_14;
    /* 0x018 */ s32 unk_18;
    /* 0x01C */ s32 unk_1C;
    /* 0x020 */ s32 sound;
    /* 0x024 */ s32 unk_24;
    /* 0x028 */ u8 unk_28[0x18];
    /* 0x040 */ RotatingLaserBeam e[4];
    /* 0x300 */ s32 unk_300;
} RotatingLaserUpdateRotatingLaserVars;

typedef struct {
    /* 0x00 */ vu0_q velocity;
    /* 0x10 */ u8 pad[0x10];
    /* 0x20 */ s32 flags;
    /* 0x24 */ u8 rest[0xC];
} RynoSunUpdateDamage;

typedef struct {
    /* 0x0000 */ u8 unk_00[0x80];
    /* 0x0080 */ vu0_v4 position;
    /* 0x0090 */ u8 unk_90[0x50];
    /* 0x00E0 */ vu0_v4 unk_E0;
    /* 0x00F0 */ u8 unk_F0[0x600];
    /* 0x06F0 */ vu0_v4 unk_6F0;
    /* 0x0700 */ u8 unk_700[0x4D8];
    /* 0x0BD8 */ u8 *unk_BD8;
    /* 0x0BDC */ u8 unk_BDC[0x634];
    /* 0x1210 */ u32 buttons;
    /* 0x1214 */ u8 unk_1214[0xC];
    /* 0x1220 */ s32 unk_1220;
    /* 0x1224 */ u8 unk_1224[0x20C];
    /* 0x1430 */ u8 *unk_1430;
    /* 0x1434 */ u8 unk_1434[0x27C];
    /* 0x16B0 */ s32 mode;
    /* 0x16B4 */ u8 unk_16B4[0xF0C];
    /* 0x25C0 */ u8 *moby;
    /* 0x25C4 */ s32 state;
    /* 0x25C8 */ u8 unk_25C8[0x21];
    /* 0x25E9 */ u8 unk_25E9;
    /* 0x25EA */ u8 unk_25EA[0x3];
    /* 0x25ED */ u8 unk_25ED;
    /* 0x25EE */ u8 unk_25EE[0x286];
    /* 0x2874 */ s16 unk_2874;
    /* 0x2876 */ u8 unk_2876[0x46];
    /* 0x28BC */ s32 wait;
} RynoUpdateHero;

typedef struct {
    /* 0x00 */ f32 rate;
    /* 0x04 */ u8 unk_04[0xC];
    /* 0x10 */ u8 *target;
    /* 0x14 */ u8 unk_14[0x8];
    /* 0x1C */ s16 light;
    /* 0x1E */ s16 glow;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 sound;
    /* 0x28 */ f32 spin;
} RynoUpdateRynoVars;

typedef struct {
    /* 0x000 */ u8 unk_00[0x60];
    /* 0x060 */ u16 unk_60;
    /* 0x062 */ u8 unk_62[0x15E];
    /* 0x1C0 */ s32 unk_1C0;
} S7C10;

typedef struct {
    /* 0x00 */ void (*fn)(void *);
    /* 0x04 */ void *arg;
} SceneEndCallback;

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ u8 timer;
    /* 0x0D */ u8 unk_0D[0x3B];
    /* 0x48 */ s32 unk_48[1];
} SceneEndMobyClass;

typedef struct {
    /* 0x00 */ s16 life;
    /* 0x02 */ s16 pad2;
    /* 0x04 */ f32 w;
    /* 0x08 */ f32 h;
    /* 0x0C */ f32 spin;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 rgba;
    /* 0x18 */ s32 end_rgba;
    /* 0x1C */ s32 n;
} SceneExhaustParams;

typedef struct {
    /* 0x00 */ vu0_v4 m[4];
    /* 0x40 */ s32 col[4];
    /* 0x50 */ f32 uv[8];
    /* 0x70 */ long unk_70;
    /* 0x78 */ long tex0;
    /* 0x80 */ long unk_80;
    /* 0x88 */ long unk_88;
} __attribute__((aligned(16))) ScoutbotZapView;

typedef union {
    u8 b[8];
    u16 h[4];
    u32 w[2];
} ScrambleScratch;

typedef union {
    u8 b[8];
    u32 w[2];
} ScrambledHeroValue;

typedef struct {
    /* 0x00 */ char unk_00[0x30];
    /* 0x30 */ s32 count;
    /* 0x34 */ s32 capacity;
    /* 0x38 */ unsigned long *stack;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ unsigned long regs[16];
} ScriptVmPopState;

typedef struct {
    /* 0x000 */ u8 pad0[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[3];
    /* 0x039 */ u8 unk_39;
    /* 0x03A */ u8 unk_3A[4];
    /* 0x03E */ u8 unk_3E;
    /* 0x03F */ u8 pad3F;
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 unk_44[0x14];
    /* 0x058 */ u8 unk_58;
    /* 0x059 */ u8 pad59;
    /* 0x05A */ u8 unk_5A;
    /* 0x05B */ u8 unk_5B[0x15];
    /* 0x070 */ f32 unk_70;
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ f32 unk_7C;
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ u8 unk_84[0x18];
    /* 0x09C */ s32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ u8 unk_A4[0xCC];
    /* 0x170 */ u8 unk_170;
    /* 0x171 */ u8 unk_171[0x1F];
    /* 0x190 */ f32 unk_190;
    /* 0x194 */ f32 unk_194;
    /* 0x198 */ u8 unk_198[4];
    /* 0x19C */ f32 unk_19C;
    /* 0x1A0 */ u8 unk_1A0[8];
    /* 0x1A8 */ u8 unk_1A8;
    /* 0x1A9 */ u8 unk_1A9[0x2E];
    /* 0x1D7 */ u8 unk_1D7;
    /* 0x1D8 */ u8 unk_1D8;
    /* 0x1D9 */ u8 unk_1D9;
    /* 0x1DA */ u8 unk_1DA;
    /* 0x1DB */ u8 unk_1DB;
    /* 0x1DC */ u8 unk_1DC[0x64];
    /* 0x240 */ s32 unk_240;
    /* 0x244 */ u8 unk_244[4];
    /* 0x248 */ s32 unk_248;
    /* 0x24C */ s32 unk_24C;
    /* 0x250 */ s32 unk_250;
    /* 0x254 */ s32 unk_254;
    /* 0x258 */ u8 unk_258[0xC];
    /* 0x264 */ s32 unk_264;
    /* 0x268 */ s32 unk_268;
    /* 0x26C */ s32 unk_26C;
    /* 0x270 */ u8 unk_270[4];
    /* 0x274 */ s32 unk_274;
    /* 0x278 */ s32 unk_278;
    /* 0x27C */ s32 unk_27C;
    /* 0x280 */ u8 unk_280[0x10];
    /* 0x290 */ vu0_q unk_290;
    /* 0x2A0 */ u8 layer[0x10];
} SearchlightInitVars;

typedef union {
    unsigned char b[0x400];
    short h[0x200];
    unsigned short uh[0x200];
    int i[0x100];
    char *p[0x100];
    unsigned long d[0x80];
    vu0_q q[0x40];
} ServiceLevelArchiveLoadView;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s8 *unk_04;
    /* 0x08 */ s8 *header2;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s8 *unk_10;
    /* 0x14 */ s8 *unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s8 *header;
    /* 0x20 */ s8 *unk_20;
    /* 0x24 */ s8 *unk_24;
    /* 0x28 */ s8 *unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s8 *unk_30;
    /* 0x34 */ s8 *unk_34;
    /* 0x38 */ s8 *unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u8 unk_44[0x4];
    /* 0x48 */ s8 *unk_48;
    /* 0x4C */ u8 unk_4C[0x1C];
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ u8 unk_6C[0x394];
} ServiceLevelArchiveLoadRecord;

typedef struct {
    /* 0x00 */ char unk_00[0x1];
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ char unk_02[0x6];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ char _pC[0x4];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ char unk_18[0x4];
    /* 0x1C */ u8 unk_1C;
} SetFilterState;

typedef struct {
    /* 0x00 */ u8 unk_00[2];
    /* 0x02 */ s16 cnt;
    /* 0x04 */ u8 unk_04[0xC];
    /* 0x10 */ s32 *list;
    /* 0x14 */ u8 unk_14[0x1C];
} ShapeGroup;

typedef struct {
    /* 0x00 */ u8 pad[0x1a];
    /* 0x1A */ u16 kind;
    /* 0x1C */ u8 rest[0x14];
} SharpshooterBoltDamage;

typedef struct {
    /* 0x00 */ vu0_v4 origin;
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ vu0_v4 dir;
    /* 0x30 */ u8 pad30[4];
    /* 0x34 */ float distance;
    /* 0x38 */ float age;
    /* 0x3C */ float damage;
} SharpshooterBoltVars;

typedef struct {
    /* 0x00 */ void (*unk_00)(void *);
    /* 0x04 */ void (*unk_04)(void *);
} ShieldL12RemoveClass19E1Interface;

typedef struct {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ struct Moby *owner;
    /* 0x08 */ u8 pad8[8];
    /* 0x10 */ f32 x;
    /* 0x14 */ f32 y;
    /* 0x18 */ f32 z;
} ShieldSparkleFollowMp;

typedef struct {
    /* 0x00 */ u8 pad0[2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 pad3;
    /* 0x04 */ s32 color;
    /* 0x08 */ u8 pad8[4];
    /* 0x0C */ f32 size;
    /* 0x10 */ f32 x;
    /* 0x14 */ f32 y;
    /* 0x18 */ f32 z;
    /* 0x1C */ f32 w;
    /* 0x20 */ ShieldSparkleFollowMp sub;
} ShieldSparkleMp;

typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ s32 pad4[2];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s16 unk_18[4];
    /* 0x20 */ s32 unk_20[4];
    /* 0x30 */ s32 pad30[4];
    /* 0x40 */ u8 *player;
} ShieldSpawnVarsMp;

typedef struct {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ u8 pad30[4];
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 pad40[4];
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ f32 unk_4C;
} ShieldStillActiveBoltVars;

typedef struct {
    /* 0x00 */ u8 pad0[0x46];
    /* 0x46 */ u8 kind;
} ShieldTargetClassMp;

typedef struct {
    /* 0x00 */ f32 shield_points;
    /* 0x04 */ s16 timer;
    /* 0x06 */ s16 pad6;
    /* 0x08 */ s32 color;
    /* 0x0C */ s32 handle;
    /* 0x10 */ f32 hitTimer;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s16 unk_18[4];
    /* 0x20 */ s32 unk_20[4];
    /* 0x30 */ u8 pad30[0x10];
    /* 0x40 */ struct MpHero *ship;
} ShieldVarsMp;

typedef struct {
    /* 0x00 */ vu0_v4 dir;
    /* 0x10 */ struct Moby *src;
    /* 0x14 */ s32 flags;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ s16 oclass;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
} ShieldZapHitMp;

typedef struct {
    /* 0x00 */ char pad0[0x1A];
    /* 0x1A */ s16 slot;
} ShockArcsUpdateVars;

typedef struct {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ f32 unk_20;
    /* 0x024 */ u8 unk_24[0x4];
    /* 0x028 */ s32 unk_28;
    /* 0x02C */ s32 unk_2C;
    /* 0x030 */ u8 pad30[0x430];
} ShotgunCamera;

typedef struct {
    /* 0x00 */ u8 pad0[0x34];
    /* 0x34 */ void (*unk_34)(struct ShotgunPlayer *, s32, s32, s32, s32);
} ShotgunPlayerVtable;

struct ShotgunPlayer {
    /* 0x0000 */ u8 pad0[0x14];
    /* 0x0014 */ ShotgunPlayerVtable *vt;
    /* 0x0018 */ u8 unk_18[0x88];
    /* 0x00A0 */ u8 unk_A0[0x2E0];
    /* 0x0380 */ vu0_q cam;
    /* 0x0390 */ vu0_q attach_anchor_alt_pos;
    /* 0x03A0 */ vu0_v4 unk_3A0;
    /* 0x03B0 */ vu0_q cam2;
    /* 0x03C0 */ u8 unk_3C0[0x20];
    /* 0x03E0 */ s32 unk_3E0;
    /* 0x03E4 */ u8 unk_3E4[0xC94];
    /* 0x1078 */ s32 unk_1078;
    /* 0x107C */ u8 unk_107C[0x1B0];
    /* 0x122C */ s32 unk_122C;
    /* 0x1230 */ u8 unk_1230[0x20];
    /* 0x1250 */ f32 unk_1250;
    /* 0x1254 */ u8 unk_1254[0xE4];
    /* 0x1338 */ f32 unk_1338;
    /* 0x133C */ s32 unk_133C;
    /* 0x1340 */ u8 unk_1340[0x6A4];
    /* 0x19E4 */ u8 unk_19E4;
    /* 0x19E5 */ u8 unk_19E5;
    /* 0x19E6 */ u8 unk_19E6;
    /* 0x19E7 */ u8 unk_19E7[0x20];
    /* 0x1A07 */ u8 unk_1A07;
    /* 0x1A08 */ u8 unk_1A08;
    /* 0x1A09 */ u8 unk_1A09[0x4];
    /* 0x1A0D */ u8 unk_1A0D;
    /* 0x1A0E */ u8 unk_1A0E[0x6];
    /* 0x1A14 */ u8 unk_1A14;
    /* 0x1A15 */ u8 unk_1A15[0x2B];
    /* 0x1A40 */ u8 unk_1A40[0xA89];
    /* 0x24C9 */ u8 mp_game_camera_index;
    /* 0x24CA */ u8 unk_24CA[0x5A];
    /* 0x2524 */ struct Moby *unk_2524;
    /* 0x2528 */ u8 unk_2528[0xC];
    /* 0x2534 */ void *unk_2534;
    /* 0x2538 */ u8 unk_2538[0xC];
    /* 0x2544 */ s32 unk_2544;
    /* 0x2548 */ s32 team;
};

typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ f32 angle;
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 angle2;
    /* 0x2C */ f32 angle3;
    /* 0x30 */ vu0_q cam;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ struct ShotgunPlayer *player_out;
    /* 0x54 */ Vec3f unk_54;
} ShotgunPvars;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[0x21];
    /* 0x42 */ u8 unk_42;
    /* 0x43 */ u8 unk_43;
    /* 0x44 */ u8 unk_44[0x1C];
    /* 0x60 */ u8 unk_60;
    /* 0x61 */ u8 unk_61[0x7];
    /* 0x68 */ ShotgunPvars *pvars;
    /* 0x6C */ u8 unk_6C[0x3E];
    /* 0xAA */ u16 unk_AA;
    /* 0xAC */ u8 unk_AC[0x14];
    /* 0xC0 */ vu0_v4 unk_C0;
    /* 0xD0 */ vu0_v4 unk_D0;
    /* 0xE0 */ vu0_v4 unk_E0;
} ShotgunMoby;

typedef struct {
    /* 0x00 */ vu0_v4 v;
    /* 0x10 */ ShotgunMoby *a;
    /* 0x14 */ u32 w74;
    /* 0x18 */ u8 b78;
    /* 0x19 */ u8 b79;
    /* 0x1A */ u16 h7A;
    /* 0x1C */ f32 f7C;
    /* 0x20 */ s32 w80;
    /* 0x24 */ s32 w84;
    /* 0x28 */ s32 w88;
} ShotgunDamageRecord;

typedef union {
    u8 b[8];
    u32 w[2];
} ShotgunDecodeBuf;

typedef struct {
    /* 0x00 */ u8 pad0[0x3C];
    /* 0x3C */ f32 x;
    /* 0x40 */ f32 y;
    /* 0x44 */ f32 z;
    /* 0x48 */ u8 unk_48[0x8];
} ShotgunFireInput;

typedef struct {
    /* 0x00 */ u8 pad0[0x98];
    /* 0x98 */ s32 unk_98;
} ShotgunUpdateView;

typedef struct {
    /* 0x00 */ CollisionLoadView bounds;
    /* 0x10 */ float unk_10;
    /* 0x14 */ char pad14[3];
    /* 0x17 */ unsigned char unk_17;
    /* 0x18 */ short unk_18;
    /* 0x1A */ unsigned char unk_1A;
    /* 0x1B */ unsigned char unk_1B;
    /* 0x1C */ unsigned short unk_1C;
    /* 0x1E */ unsigned short unk_1E;
} ShrubBounds;

typedef struct {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ float unk_0C;
    /* 0x10 */ char pad10[6];
    /* 0x16 */ unsigned short counter;
    /* 0x18 */ ShrubBounds *first;
    /* 0x1C */ float *unk_1C;
    /* 0x20 */ float unk_20;
} ShrubClass;

typedef struct {
    /* 0x000 */ u8 pad0[0x90];
    /* 0x090 */ s32 unk_90[4];
    /* 0x0A0 */ u8 unk_A0[0xBC];
    /* 0x15C */ s32 unk_15C;
    /* 0x160 */ s32 spline_index;
    /* 0x164 */ f32 unk_164;
    /* 0x168 */ f32 distance;
    /* 0x16C */ u8 unk_16C[4];
    /* 0x170 */ f32 goal_x;
    /* 0x174 */ f32 goal2_x;
    /* 0x178 */ f32 goal3_x;
    /* 0x17C */ u8 unk_17C[4];
    /* 0x180 */ vu0_v4 unk_180;
    /* 0x190 */ vu0_v4 unk_190;
} ShuttleFlightVars;

typedef struct {
    /* 0x00 */ s32 step;
    /* 0x04 */ s32 timer;
} SideFighterMoveInput;

typedef struct {
    /* 0x000 */ u8 pad[0x1A0];
    /* 0x1A0 */ u32 held;
    /* 0x1A4 */ u32 pressed;
} __attribute__((aligned(16))) SideFighterUpdateView;

typedef struct {
    /* 0x000 */ u8 unk_00[0x68];
    /* 0x068 */ s32 unk_68;
    /* 0x06C */ u8 unk_6C[0x708];
    /* 0x774 */ s32 unk_774;
} SlidingDoorUpdateView;

typedef struct {
    /* 0x00 */ vu0_v4 forward;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 pos;
    /* 0x40 */ vu0_v4 forward2;
    /* 0x50 */ vu0_v4 unk_50;
    /* 0x60 */ vu0_v4 unk_60;
    /* 0x70 */ vu0_v4 pos2;
} SoldierBotJointMatrices;

typedef union SoldierBotL20UpdateView {
    u8 b[0x100];
    s8 c[0x100];
    s16 h[0x80];
    u16 uh[0x80];
    s32 i[0x40];
    u32 u[0x40];
    f32 f[0x40];
    void *p[0x40];
    SoldierBotL20AlertGroupView *pv[0x40];
    union SoldierBotL20UpdateView *mp[0x40];
    vu0_q q[0x10];
} SoldierBotL20UpdateView;

union SoldierBotL20AlertGroupView {
    u8 b[0x400];
    s8 c[0x400];
    s16 h[0x200];
    u16 uh[0x200];
    s32 i[0x100];
    u32 u[0x100];
    f32 f[0x100];
    void *p[0x100];
    SoldierBotL20UpdateView *mp[0x100];
    vu0_q q[0x40];
};

typedef struct {
    /* 0x00 */ f32 v[4];
} __attribute__((aligned(16))) SoldierBotL20InitView;

typedef struct {
    /* 0x00 */ u8 hdr[0x30];
    /* 0x30 */ ShapeGroup e[1];
} SoldierBotL20UpdateShapeGroupTable;

typedef struct {
    /* 0x00 */ unsigned char prefix_00[0x40];
    /* 0x40 */ unsigned char selector_40;
    /* 0x41 */ unsigned char axis_41;
    /* 0x42 */ unsigned char mode_42;
    /* 0x43 */ unsigned char dirty_43;
    /* 0x44 */ unsigned char pad_44[0x6C];
    /* 0xB0 */ unsigned int value_B0;
    /* 0xB4 */ int value_B4;
} SoundStateReverb;

typedef struct {
    /* 0x00 */ char unk_00[0xB8];
    /* 0xB8 */ int count;
    /* 0xBC */ LevelSoundRecord *table;
} SoundSystem;

typedef struct {
    /* 0x00 */ short off;
    /* 0x02 */ short count;
} Span;

typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s32 owner;
    /* 0x24 */ u8 unk_24[0x2C];
} Spark;

typedef struct {
    /* 0x00 */ s32 i;
    /* 0x04 */ u8 unk_04[2];
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ u8 unk_07[0x19];
} SpawnReadyMessage;

typedef struct {
    /* 0x000 */ s32 count;
    /* 0x004 */ s32 end;
    /* 0x008 */ s32 start;
    /* 0x00C */ s32 vidcomic4_path_index;
    /* 0x010 */ f32 a[32];
    /* 0x090 */ f32 b[32];
    /* 0x110 */ f32 c[32];
    /* 0x190 */ f32 d[32];
} SpawnerWave;

typedef struct {
    /* 0x000 */ u8 pad0[0x50];
    /* 0x050 */ vu0_v4 motion;
    /* 0x060 */ u8 unk_60[0x20];
    /* 0x080 */ SpawnerWave e[4];
    /* 0x8C0 */ s32 slot[4];
    /* 0x8D0 */ s32 unk_8D0;
    /* 0x8D4 */ s32 unk_8D4;
    /* 0x8D8 */ f32 unk_8D8;
    /* 0x8DC */ f32 unk_8DC;
    /* 0x8E0 */ f32 unk_8E0;
    /* 0x8E4 */ f32 unk_8E4;
    /* 0x8E8 */ s32 unk_8E8;
    /* 0x8EC */ f32 unk_8EC;
} SpawnerPathVars;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 collision;
    /* 0x14 */ u8 pad14[0x30];
    /* 0x44 */ u16 unk_44;
} SpitterClassRef;

typedef struct {
    /* 0x00 */ u8 obj[0x10];
    /* 0x10 */ s32 val;
} SpitterEmitter;

typedef struct {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 unk_0C[4];
} SpitterGravity;

typedef struct {
    /* 0x000 */ u8 pad0[0x88];
    /* 0x088 */ u8 *unk_88;
    /* 0x08C */ u8 unk_8C[0x118];
    /* 0x1A4 */ u8 *unk_1A4;
} SpitterSpriteTable;

typedef struct {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ u8 pad8[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B[0x51];
    /* 0x5C */ s32 color;
} SplashFlameParams;

typedef struct {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[3];
    /* 0x039 */ u8 unk_39;
    /* 0x03A */ u8 unk_3A[4];
    /* 0x03E */ u8 unk_3E;
    /* 0x03F */ u8 unk_3F;
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 unk_44[0x14];
    /* 0x058 */ u8 unk_58;
    /* 0x059 */ u8 unk_59;
    /* 0x05A */ u8 unk_5A;
    /* 0x05B */ u8 unk_5B[0x15];
    /* 0x070 */ f32 unk_70;
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ f32 unk_7C;
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ u8 unk_84[0x18];
    /* 0x09C */ f32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ u8 unk_A4[0xCC];
    /* 0x170 */ u8 unk_170;
    /* 0x171 */ u8 unk_171[0x1F];
    /* 0x190 */ f32 unk_190;
    /* 0x194 */ f32 unk_194;
    /* 0x198 */ u8 unk_198[4];
    /* 0x19C */ f32 unk_19C;
    /* 0x1A0 */ u8 unk_1A0[8];
    /* 0x1A8 */ u8 unk_1A8;
    /* 0x1A9 */ u8 unk_1A9[0x2E];
    /* 0x1D7 */ u8 unk_1D7;
    /* 0x1D8 */ u8 unk_1D8;
    /* 0x1D9 */ u8 unk_1D9;
    /* 0x1DA */ u8 unk_1DA;
    /* 0x1DB */ u8 unk_1DB;
    /* 0x1DC */ u8 unk_1DC[0x34];
    /* 0x210 */ f32 unk_210;
    /* 0x214 */ u8 unk_214[0xCC];
    /* 0x2E0 */ vu0_v4 position;
    /* 0x2F0 */ u8 unk_2F0[0x10];
    /* 0x300 */ s32 unk_300;
    /* 0x304 */ u8 unk_304[4];
    /* 0x308 */ s32 unk_308;
    /* 0x30C */ u8 unk_30C[8];
    /* 0x314 */ s32 unk_314;
    /* 0x318 */ u8 unk_318[4];
    /* 0x31C */ f32 angle;
} SplitterLargeUpkeepSplitterLargeVars;

typedef struct {
    /* 0x000 */ u8 pad0[0x29C];
    /* 0x29C */ s32 unk_29C;
    /* 0x2A0 */ u8 unk_2A0[0x5C];
    /* 0x2FC */ s32 count;
    /* 0x300 */ s32 unk_300;
    /* 0x304 */ s32 unk_304;
    /* 0x308 */ u8 unk_308[8];
    /* 0x310 */ struct Moby *items[1];
} SquadBotDieEffectsVars;

typedef struct {
    /* 0x00 */ void *x;
    /* 0x04 */ u8 unk_04[0x14];
    /* 0x18 */ s32 team;
} SquadBotUpdateView;

typedef struct {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 w;
    /* 0x10 */ s32 a2;
    /* 0x14 */ s32 uid;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 a5;
    /* 0x24 */ s32 a6;
    /* 0x28 */ s32 index;
} SquadCreateMessageBody;

typedef struct {
    /* 0x000 */ u8 pad0[0x254];
    /* 0x254 */ u16 state;
    /* 0x256 */ u8 unk_256[0x8A];
    /* 0x2E0 */ vu0_v4 tgt;
    /* 0x2F0 */ u8 unk_2F0[0x60];
    /* 0x350 */ f32 heading;
    /* 0x354 */ s32 valid;
    /* 0x358 */ u8 unk_358[0x48];
    /* 0x3A0 */ vu0_v4 aim;
} SquadLeaderBotVars;

typedef struct {
    /* 0x000 */ u8 pad0[0x264];
    /* 0x264 */ u16 state;
    /* 0x266 */ u8 unk_266[0x6D];
    /* 0x2D3 */ u8 flag;
    /* 0x2D4 */ u8 unk_2D4[0x10];
    /* 0x2E4 */ f32 heading;
    /* 0x2E8 */ u8 unk_2E8[4];
    /* 0x2EC */ s32 valid;
    /* 0x2F0 */ u8 unk_2F0[0x20];
    /* 0x310 */ vu0_v4 tgt;
    /* 0x320 */ u8 unk_320[0x30];
    /* 0x350 */ vu0_v4 home;
    /* 0x360 */ u8 unk_360[0x14];
    /* 0x374 */ s32 init;
    /* 0x378 */ u8 unk_378[0x28];
    /* 0x3A0 */ u8 unk_3A0[0x10];
} SquadRangerBotVars;

typedef struct {
    /* 0x00 */ vu0_v4 first;
    /* 0x10 */ vu0_v4 second;
    /* 0x20 */ vu0_v4 start;
    /* 0x30 */ vu0_v4 end;
    /* 0x40 */ f32 phase[3];
    /* 0x4C */ f32 rate[3];
    /* 0x58 */ f32 scale[3];
    /* 0x64 */ f32 phase2[3];
    /* 0x70 */ f32 rate2[3];
    /* 0x7C */ f32 scale2[3];
    /* 0x88 */ s32 delay;
    /* 0x8C */ u8 *owner;
    /* 0x90 */ u8 *target;
    /* 0x94 */ s32 timer;
    /* 0x98 */ s32 duration;
    /* 0x9C */ s32 done;
} StormArc;

typedef struct {
    /* 0x00 */ vu0_v4 a;
    /* 0x10 */ vu0_v4 b;
    /* 0x20 */ vu0_v4 start;
    /* 0x30 */ vu0_v4 end;
    /* 0x40 */ vu0_v4 rotation;
    /* 0x50 */ f32 phase0[3];
    /* 0x5C */ f32 step0[3];
    /* 0x68 */ f32 size0[3];
    /* 0x74 */ f32 phase1[3];
    /* 0x80 */ f32 step1[3];
    /* 0x8C */ f32 size1[3];
    /* 0x98 */ s32 timer;
    /* 0x9C */ s32 pad9c;
    /* 0xA0 */ u8 *owner;
    /* 0xA4 */ u8 unk_A4[12];
} StormBolt;

typedef struct {
    /* 0x00 */ u8 pad0[0x40];
    /* 0x40 */ vu0_v4 direction;
    /* 0x50 */ f32 phase0;
    /* 0x54 */ u8 unk_54[0x4];
    /* 0x58 */ f32 angle;
    /* 0x5C */ f32 step0;
    /* 0x60 */ u8 unk_60[0x4];
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ u8 unk_68[0xC];
    /* 0x74 */ f32 angle2;
    /* 0x78 */ f32 phase1;
    /* 0x7C */ u8 unk_7C[0x4];
    /* 0x80 */ f32 step1;
    /* 0x84 */ u8 unk_84[0x1C];
    /* 0xA0 */ s32 a;
    /* 0xA4 */ u8 unk_A4[12];
} StormBoltOwnerView;

typedef struct {
    /* 0x00 */ vu0_v4 other;
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ vu0_v4 normal;
} StormCollisionContact;

typedef struct {
    /* 0x00 */ u8 b[0x100];
} StrandPointRow;

typedef struct {
    /* 0x00 */ s16 start;
    /* 0x02 */ s16 end;
    /* 0x04 */ s16 text[7];
} SubtitleRecord;

typedef struct {
    /* 0x00 */ char pad0[0x6C];
    /* 0x6C */ int unk_6C;
    /* 0x70 */ float unk_70;
    /* 0x74 */ int unk_74;
    /* 0x78 */ short unk_78;
    /* 0x7A */ short unk_7A;
    /* 0x7C */ short unk_7C;
    /* 0x7E */ short unk_7E;
    /* 0x80 */ float unk_80;
    /* 0x84 */ float unk_84;
    /* 0x88 */ float unk_88;
    /* 0x8C */ float unk_8C;
} SwampMonsterSpitUpdateTippingPlatformVars;

typedef struct {
    /* 0x00 */ vu0_v4 a;
    /* 0x10 */ vu0_v4 b;
    /* 0x20 */ vu0_v4 c;
} SwampMonsterSpitUpdateView;

typedef struct {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ u8 unk_34[0x10];
    /* 0x044 */ u8 damage;
    /* 0x045 */ u8 damage2;
    /* 0x046 */ u8 unk_46[0x11A];
    /* 0x160 */ u8 hit_block[0xC0];
    /* 0x220 */ f32 point_x;
    /* 0x224 */ f32 unk_224;
    /* 0x228 */ u8 unk_228[0xC];
    /* 0x234 */ s16 unk_234;
    /* 0x236 */ u8 unk_236[0x9A];
    /* 0x2D0 */ s32 unk_2D0;
    /* 0x2D4 */ u8 unk_2D4[2];
    /* 0x2D6 */ s16 unk_2D6;
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ s32 unk_2DC;
} SwampMonsterUpdateSwampMonsterVars;

typedef struct {
    /* 0x00 */ s32 zone;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ float unk_08;
    /* 0x0C */ float unk_0C;
    /* 0x10 */ float layer[4];
    /* 0x20 */ u8 pad20[0x54];
    /* 0x74 */ float damping;
    /* 0x78 */ u8 unk_78[0x18];
    /* 0x90 */ s32 unk_90;
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ s32 cuboid_index;
    /* 0xA0 */ s32 record_index;
    /* 0xA4 */ s32 unk_A4;
} SwingingStructureVars;

typedef struct {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ float unk_18;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 unk_21[0x47];
    /* 0x68 */ SwingingStructureVars *pvars;
    /* 0x6C */ u8 unk_6C[0x44];
    /* 0xB0 */ u8 unk_B0;
    /* 0xB1 */ u8 unk_B1[0x43];
    /* 0xF4 */ float unk_F4;
} SwingingStructure;

typedef union {
    u8 b[8];
    u32 w[2];
} SwingshotAnchorUpdateDecodeBuffer;

typedef struct {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ struct Moby *unk_14;
    /* 0x18 */ u8 unk_18[0xC];
    /* 0x24 */ s32 unk_24;
} SwingshotClawOwnerVars;

typedef struct {
    /* 0x00 */ struct Moby *unk_00;
} SwingshotClawUpdateSwingshotClawVars;

typedef struct {
    /* 0x00 */ u8 v[1];
} TeamColourByte;

typedef struct {
    /* 0x00 */ char pad[0x10];
    /* 0x10 */ unsigned int kind;
} TeleporterPadL02UpdateView;

typedef struct {
    /* 0x00 */ char pad[0x68];
    /* 0x68 */ TeleporterPadL02UpdateView *b;
} TeleporterShowPromptView;

typedef struct {
    /* 0x00 */ vu0_v4 v[4];
    /* 0x40 */ u32 col[4];
    /* 0x50 */ f32 uv[4][2];
    /* 0x70 */ unsigned long tag[4];
} TetherBeamQuad;

typedef struct {
    /* 0x00 */ int offset;
    /* 0x04 */ unsigned short kind;
    /* 0x06 */ unsigned short pad6;
    /* 0x08 */ int pad8[2];
} TexRef;

typedef struct {
    /* 0x00 */ char unk_00[0x36];
    /* 0x36 */ unsigned short unk_36;
    /* 0x38 */ char unk_38[2];
    /* 0x3A */ unsigned short unk_3A;
    /* 0x3C */ char pad3C;
    /* 0x3D */ unsigned char unk_3D;
    /* 0x3E */ char unk_3E[2];
} Tfrag;

typedef struct {
    /* 0x0000 */ u8 pad0[0x1B8];
    /* 0x01B8 */ s32 frame;
    /* 0x01BC */ u8 unk_1BC[0x1B2];
    /* 0x036E */ s16 unk_36E;
    /* 0x0370 */ u8 unk_370[0xFE];
    /* 0x046E */ u8 disabled;
    /* 0x046F */ u8 unk_46F[0x7A9];
    /* 0x0C18 */ f32 anim;
    /* 0x0C1C */ u8 unk_C1C[0x6D4];
    /* 0x12F0 */ void *backpack;
    /* 0x12F4 */ void *clank;
    /* 0x12F8 */ u8 unk_12F8[0x20];
    /* 0x1318 */ s32 item;
    /* 0x131C */ u8 unk_131C[0x12A4];
    /* 0x25C0 */ u8 *moby;
    /* 0x25C4 */ s32 state;
    /* 0x25C8 */ u8 unk_25C8[0x2BC];
    /* 0x2884 */ s16 suppressed;
} ThrusterHeroView;

typedef struct {
    /* 0x00 */ CollisionLoadView bounds;
    /* 0x10 */ unsigned short occl;
    /* 0x12 */ short unk_12;
    /* 0x14 */ unsigned short unk_14;
    /* 0x16 */ short unk_16;
    /* 0x18 */ short unk_18;
    /* 0x1A */ unsigned short unk_1A;
    /* 0x1C */ unsigned char draw;
    /* 0x1D */ unsigned char unk_1D;
    /* 0x1E */ unsigned char unk_1E;
    /* 0x1F */ unsigned char unk_1F;
} TieBounds;

typedef struct {
    /* 0x00 */ char unk_00[0x20];
    /* 0x20 */ int first;
    /* 0x24 */ char unk_24[0xC];
    /* 0x30 */ char *table;
    /* 0x34 */ char unk_34[4];
    /* 0x38 */ short unk_38;
    /* 0x3A */ char unk_3A[4];
    /* 0x3E */ unsigned short counter;
    /* 0x40 */ float unk_40;
    /* 0x44 */ char unk_44[0xC];
    /* 0x50 */ CollisionLoadView sphere;
} TieClass;

typedef struct {
    /* 0x00 */ char pad0[0x10];
    /* 0x10 */ float unk_10;
    /* 0x14 */ float unk_14;
    /* 0x18 */ float unk_18;
    /* 0x1C */ float unk_1C;
    /* 0x20 */ unsigned char state;
    /* 0x21 */ char unk_21[0x47];
    /* 0x68 */ SwampMonsterSpitUpdateTippingPlatformVars *pvars;
    /* 0x6C */ char unk_6C[0x84];
    /* 0xF0 */ float unk_F0;
} TippingPlatform;

typedef struct {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 unk_1C[0x44];
    /* 0x60 */ f32 angle;
    /* 0x64 */ f32 angle2;
    /* 0x68 */ f32 angle3;
} TitaniumBoltSpinVars;

typedef struct {
    /* 0x00 */ s32 free_mem;
    /* 0x04 */ s32 unk_04;
} TransitionSceneLoadView;

typedef struct {
    /* 0x00 */ s32 type_id;
    /* 0x04 */ void (*unk_04)(s32, s32);
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ void (*unk_10)(void);
    /* 0x14 */ void (*unk_14)(void);
} TransitionType;

typedef struct {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ u8 position[0x8];
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ u8 unk_3C[0x34];
    /* 0x70 */ u8 unk_70[0x8];
    /* 0x78 */ f32 yaw;
} TravelCuboid;

typedef struct {
    u8 pad0[0x30];
    u8 unk_30[0x40];
    vu0_q position;
    union {
        vu0_q q;
        f32 f[4];
    } unk_80;
    s32 unk_90;
    s32 unk_94;
    s32 unk_98;
    s32 sound;
    s32 unk_A0;
} TriggeredRiserUpdateView;

typedef struct {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ f32 unk_24;
} TriggeredRiserMobyClass;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_q position;
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 group;
    /* 0x22 */ u8 unk_22[2];
    /* 0x24 */ TriggeredRiserMobyClass *pclass;
    /* 0x28 */ u8 unk_28[4];
    /* 0x2C */ f32 scale;
    /* 0x30 */ u8 pad30[0x38];
    /* 0x68 */ TriggeredRiserUpdateView *pvars;
    /* 0x6C */ u8 unk_6C[0x84];
    /* 0xF0 */ u8 rot[1];
} TriggeredRiserMoby;

typedef struct {
    /* 0x00 */ s32 cur;
    /* 0x04 */ s32 header;
    /* 0x08 */ s32 header2;
    /* 0x0C */ int count;
    /* 0x10 */ int unk_10;
    /* 0x14 */ unsigned short *bits;
    /* 0x18 */ int unk_18;
    /* 0x1C */ int unk_1C;
    /* 0x20 */ float pos[2][4];
    /* 0x40 */ float dir[2][4];
} Tutorial;

typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 b;
} TyhrranosisObjectiveUpdateView;

typedef struct {
    /* 0x00 */ u8 b[16];
} UnalignedBlock16;

typedef struct {
    /* 0x00 */ s32 active;
    /* 0x04 */ s32 pad4;
    /* 0x08 */ s32 pad8;
    /* 0x0C */ u32 *list;
    /* 0x10 */ u32 type;
    /* 0x14 */ u8 flag;
    /* 0x15 */ u8 unk_15[3];
} UnlockEntryAny;

typedef struct {
    /* 0x000 */ u8 pad0[0x150];
    /* 0x150 */ u16 unk_150;
    /* 0x152 */ u8 unk_152[0x4F6];
    /* 0x648 */ u16 unk_648;
} UpdatePad;

typedef struct {
    u8 pad0[0x514];
    struct {
        s32 f;
        u8 pad[0x52C];
    } rows[25];
} UpdateTab;

typedef struct {
    /* 0x000 */ u8 unk_00[0x140];
    /* 0x140 */ f32 position[4];
    /* 0x150 */ f32 rotation[4];
    /* 0x160 */ f32 forward[4];
} UpgradeCameraPose;

typedef struct {
    /* 0x000 */ u8 pad0[0x1BC];
    /* 0x1BC */ u16 counter;
    /* 0x1BE */ u8 unk_1BE[2];
    /* 0x1C0 */ u32 unk_1C0;
    /* 0x1C4 */ u32 unk_1C4;
} UsageRecord;

typedef struct {
    /* 0x00 */ u8 unk_00[0x5F];
    /* 0x5F */ u8 unk_5F;
} VeldinExplosiveBreakableUpdateView;

typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 b;
    /* 0x08 */ s32 id;
    /* 0x0C */ s32 d;
} VendorButtonItemRow;

typedef struct {
    /* 0x00 */ s32 item_id;
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05[13];
    /* 0x12 */ u8 b18;
    /* 0x13 */ u8 b19;
} VendorButtonRow;

typedef struct {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01[0x37];
    /* 0x38 */ u16 sprite;
    /* 0x3A */ u8 unk_3A[0x4A];
    /* 0x84 */ u16 unk_84;
    /* 0x86 */ u8 unk_86[4];
    /* 0x8A */ u16 max_ammo;
    /* 0x8C */ u8 unk_8C[0x64];
} VendorButtonWeaponInfo;

typedef struct {
    /* 0x000 */ u8 unk_00[8];
    /* 0x008 */ MemoryCardSlot pad[2];
    /* 0x148 */ u8 unk_148[0x14];
    /* 0x15C */ s32 unk_15C;
    /* 0x160 */ u8 unk_160[4];
    /* 0x164 */ s32 unk_164;
} VendorDiscountMessagesMemoryCardState;

typedef struct {
    /* 0x00 */ s32 item_weapon_row_index;
    /* 0x04 */ u8 kind;
    /* 0x05 */ u8 unk_05[12];
    /* 0x11 */ u8 unk_11;
    /* 0x12 */ u8 buy_all;
    /* 0x13 */ u8 unk_13;
} VendorEntry;

typedef struct {
    /* 0x000 */ u8 unk_00[4];
    /* 0x004 */ s32 timer;
    /* 0x008 */ u8 unk_08[0x48];
    /* 0x050 */ s32 unk_50;
    /* 0x054 */ u8 unk_54[8];
    /* 0x05C */ s32 unk_5C;
    /* 0x060 */ u8 unk_60[0x20];
    /* 0x080 */ s32 sel;
    /* 0x084 */ u8 unk_84[0xBC];
    /* 0x140 */ VendorEntry e[77];
    /* 0x744 */ s32 unk_744;
    /* 0x748 */ u8 unk_748[0xC];
    /* 0x754 */ s32 total;
} VendorDiscountMessagesVendorScreen;

typedef struct {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 level;
    /* 0x02 */ u8 unk_02[2];
    /* 0x04 */ s32 name;
    /* 0x08 */ u8 unk_08[0x30];
    /* 0x38 */ u16 icon;
    /* 0x3A */ u8 unk_3A[4];
    /* 0x3E */ s16 desc;
    /* 0x40 */ u8 unk_40[0x44];
    /* 0x84 */ u16 round_price;
    /* 0x86 */ u16 unk_86;
    /* 0x88 */ u8 unk_88[2];
    /* 0x8A */ u16 max_ammo;
    /* 0x8C */ u8 unk_8C[0x48];
    /* 0xD4 */ s16 unk_D4;
    /* 0xD6 */ s16 unk_D6;
    /* 0xD8 */ u8 unk_D8[0x18];
} VendorDiscountMessagesWeaponRow;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 pad20[3];
    /* 0x23 */ u8 alpha;
    /* 0x24 */ u8 *info;
    /* 0x28 */ u8 unk_28[4];
    /* 0x2C */ f32 scale;
    /* 0x30 */ u8 pad30[0x7A];
    /* 0xAA */ s16 kind;
    /* 0xAC */ u8 unk_AC[0x44];
    /* 0xF0 */ f32 rx;
    /* 0xF4 */ f32 ry;
    /* 0xF8 */ f32 rz;
    /* 0xFC */ u8 unk_FC[4];
} VendorPreviewMoby;

typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ s32 timer;
    /* 0x08 */ s32 pending;
    /* 0x0C */ u8 unk_0C[0x1C];
    /* 0x28 */ u8 *anchor;
    /* 0x2C */ VendorPreviewMoby *objs;
    /* 0x30 */ u8 pad30[4];
    /* 0x34 */ s32 nobjs;
    /* 0x38 */ u8 unk_38[0x18];
    /* 0x50 */ s32 mode;
    /* 0x54 */ u8 unk_54[0xC];
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ u8 unk_64[0x8];
    /* 0x6C */ s32 scroll;
    /* 0x70 */ u8 unk_70[0x14];
    /* 0x84 */ s32 active;
    /* 0x88 */ u8 shown;
    /* 0x89 */ u8 locked;
    /* 0x8A */ u8 unk_8A[2];
    /* 0x8C */ s32 fade;
    /* 0x90 */ s32 alpha;
    /* 0x94 */ f32 spin;
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ s32 choice;
    /* 0xA0 */ s32 idle;
    /* 0xA4 */ f32 goalx;
    /* 0xA8 */ f32 goaly;
    /* 0xAC */ f32 goalz;
    /* 0xB0 */ f32 rotx;
    /* 0xB4 */ f32 roty;
    /* 0xB8 */ f32 rotz;
    /* 0xBC */ u8 unk_BC[4];
    /* 0xC0 */ u8 matrix[0x10];
    /* 0xD0 */ u8 position[0x10];
    /* 0xE0 */ u8 angles[0x10];
} VendorFrameScreen;

typedef struct {
    u8 unk_00[0x28];
    s32 unk_28;
    u8 unk_2C[0x24];
    s32 unk_50;
    u8 unk_54[8];
    s32 unk_5C;
    u8 unk_60[0xC];
    s32 unk_6C;
    u8 unk_70[8];
    s32 unk_78;
    u8 unk_7C[4];
    s32 cur;
    s32 unk_84;
    u8 unk_88;
    u8 unk_89[3];
    s32 unk_8C;
    u8 unk_90[0xB0];
    union {
        VendorButtonRow e[1];
        VendorButtonItemRow i[1];
    } u;
    u8 unk_154[0x5EC];
    s32 count;
    u8 unk_744[0x10];
    s32 cost;
    u8 unk_758;
    u8 unk_759[3];
    s32 unk_75C;
    s32 unk_760;
} VendorListButtonsView;

typedef struct {
    /* 0x00 */ u8 pad0[0x43];
    /* 0x43 */ u8 current_sequence;
} VidcomicAimBody;

typedef struct {
    /* 0x00 */ vu0_v4 v;
    /* 0x10 */ u8 unk_10[8];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 oclass;
    /* 0x1C */ u8 unk_1C[0x14];
} VidcomicBeamDamage;

typedef struct {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ f32 unk_24;
} VidcomicBossClass;

typedef struct {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ f32 distance;
    /* 0x08 */ f32 x_value;
    /* 0x0C */ f32 z_value;
    /* 0x10 */ s32 x_mode;
    /* 0x14 */ s32 z_mode;
    /* 0x18 */ s32 cuboid;
} VidcomicCameraZoneL31;

typedef struct {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 fraction;
    /* 0x0C */ f32 fraction2;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
} VidcomicCameraZoneL35;

typedef struct {
    /* 0x000 */ s32 count;
    /* 0x004 */ s32 end;
    /* 0x008 */ s32 start;
    /* 0x00C */ s32 id;
    /* 0x010 */ u8 pad[0x200];
} VidcomicSpawnWave;

typedef struct {
    /* 0x000 */ u8 pad0[0x80];
    /* 0x080 */ VidcomicSpawnWave e[4];
    /* 0x8C0 */ s32 slot[4];
    /* 0x8D0 */ s32 unk_8D0;
    /* 0x8D4 */ s32 unk_8D4;
    /* 0x8D8 */ f32 unk_8D8;
    /* 0x8DC */ f32 unk_8DC;
    /* 0x8E0 */ f32 unk_8E0;
    /* 0x8E4 */ f32 unk_8E4;
    /* 0x8E8 */ s32 unk_8E8;
    /* 0x8EC */ f32 unk_8EC;
    /* 0x8F0 */ f32 unk_8F0;
} VidcomicEnemySpawnerUpdateVidcomicSpawnerVars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 x;
    /* 0x14 */ f32 y;
    /* 0x18 */ f32 z;
    /* 0x1C */ u8 p1c[0x7];
    /* 0x23 */ u8 alpha;
    /* 0x24 */ u8 *cls;
    /* 0x28 */ u8 unk_28[4];
    /* 0x2C */ f32 scale;
    /* 0x30 */ u8 unk_30[4];
    /* 0x34 */ u16 flags;
    /* 0x36 */ u8 unk_36[0x12];
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ u8 p4c[0x1C];
    /* 0x68 */ s32 *pvars;
} VidcomicExitChildMoby;

typedef struct {
    /* 0x00 */ GatlingVec4 a;
    /* 0x10 */ GatlingVec4 b;
} VidcomicExplodeShape;

typedef struct {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ s32 flags;
    /* 0x18 */ u8 unk_18[0x18];
} VidcomicFallingPieceHit;

typedef struct {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 unk_24[4];
    /* 0x28 */ f32 unk_28;
} VidcomicFallingPiecePvarsUs;

typedef struct {
    /* 0x00 */ u8 unk_00[0x60];
    /* 0x60 */ s32 unk_60[4];
    /* 0x70 */ s16 unk_70;
    /* 0x72 */ s16 unk_72;
    /* 0x74 */ u8 unk_74;
    /* 0x75 */ u8 unk_75;
    /* 0x76 */ u8 unk_76;
    /* 0x77 */ u8 unk_77;
} VidcomicFinishProgress;

typedef struct {
    /* 0x00 */ u8 pad[0xAA];
    /* 0xAA */ s16 unk_AA;
} VidcomicFlamethrowerEmitView;

typedef struct {
    /* 0x00 */ u8 pad[0xE0];
    /* 0xE0 */ vu0_v4 unk_E0;
} VidcomicFlamethrowerFirePuffView;

typedef struct {
    /* 0x00 */ u8 pad[0x18];
    /* 0x18 */ u8 kind;
    /* 0x19 */ u8 count;
    /* 0x1A */ u16 oclass;
    /* 0x1C */ u8 tail[0x14];
} VidcomicHoloShieldDamage;

typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ u8 unk_06[0x7E];
    /* 0x84 */ s32 unk_84[2];
} VidcomicL36BossBodyVars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x60];
    /* 0x60 */ vu0_v4 unk_60;
    /* 0x70 */ u8 unk_70[0x8];
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ s32 unk_7C;
} VidcomicL36BossPartnerVars;

typedef struct {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[0x4C];
    /* 0x5C */ s32 unk_5C;
} VidcomicL36BossUpdateVidcomicBodyPieceVars;

typedef struct {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 unk_10[0x10];
} VidcomicL36BossUpdateView;

typedef struct {
    /* 0x000 */ u8 unk_00[0x34];
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[0x7A];
    /* 0x0B0 */ vu0_v4 unk_B0;
    /* 0x0C0 */ vu0_v4 velocity;
    /* 0x0D0 */ s32 unk_D0;
    /* 0x0D4 */ s32 unk_D4;
    /* 0x0D8 */ s32 state;
    /* 0x0DC */ s32 state2;
    /* 0x0E0 */ u8 unk_E0[4];
    /* 0x0E4 */ s32 counter;
    /* 0x0E8 */ u8 unk_E8[4];
    /* 0x0EC */ s32 unk_EC;
    /* 0x0F0 */ s32 cuboid_index;
    /* 0x0F4 */ u8 unk_F4[4];
    /* 0x0F8 */ s32 unk_F8;
    /* 0x0FC */ u8 unk_FC[4];
    /* 0x100 */ u8 *unk_100;
    /* 0x104 */ s32 unk_104;
    /* 0x108 */ s32 unk_108;
    /* 0x10C */ u8 unk_10C[4];
    /* 0x110 */ u8 *unk_110;
    /* 0x114 */ f32 unk_114;
    /* 0x118 */ f32 unk_118;
    /* 0x11C */ f32 unk_11C;
    /* 0x120 */ f32 unk_120;
    /* 0x124 */ u8 unk_124[4];
    /* 0x128 */ u8 *moby;
    /* 0x12C */ u8 unk_12C[4];
    /* 0x130 */ u8 *moby2;
    /* 0x134 */ u8 *unk_134[4];
    /* 0x144 */ s32 unk_144[4];
    /* 0x154 */ s32 unk_154[4];
} VidcomicL36BossVars;

typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 b;
} VidcomicLauncherBurst;

typedef struct {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 edge_point;
    /* 0x20 */ u8 pad20[0x4];
    /* 0x24 */ f32 angle;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u8 unk_2C[0x8];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ void *moby;
} VidcomicLedge;

typedef struct {
    /* 0x00 */ u8 b[5];
} VidcomicMenuIssueItems;

typedef struct {
    /* 0x00 */ void (*unk_00)(s32);
    /* 0x04 */ s32 (*f1)(s32);
    /* 0x08 */ void (*f2)(s32);
} VidcomicMenuMethods;

typedef struct {
    /* 0x00 */ u8 pad[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 pad10[0x20];
    /* 0x30 */ u8 unk_30[1];
} VidcomicMissileTrailVidcomicMissileVars;

typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[0x13];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x32];
    /* 0x68 */ VidcomicMissileTrailVidcomicMissileVars *unk_68;
    /* 0x6C */ u8 unk_6C[0x2C];
    /* 0x98 */ s32 unk_98;
} VidcomicMissile;

typedef struct {
    /* 0x00 */ f32 v[4];
} VidcomicMuzzlePoint;

typedef struct {
    /* 0x00 */ u8 pad0[0x70];
    /* 0x70 */ s16 unk_70;
    /* 0x72 */ u8 unk_72[4];
    /* 0x76 */ s16 unk_76;
    /* 0x78 */ u8 unk_78[0x20];
    /* 0x98 */ s16 unk_98;
    /* 0x9A */ u8 unk_9A[4];
    /* 0x9E */ s16 unk_9E;
} VidcomicNarratorUpdateL34View;

typedef struct {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
} VidcomicParticleHeader;

typedef struct {
    /* 0x000 */ u8 pad0[0xD4];
    /* 0x0D4 */ u8 *unk_D4;
    /* 0x0D8 */ u8 unk_D8[0x94];
    /* 0x16C */ u8 *unk_16C;
} VidcomicParticleTextureTable;

typedef struct {
    /* 0x00 */ f32 r;
    /* 0x04 */ f32 g;
    /* 0x08 */ f32 b;
    /* 0x0C */ f32 zero;
    /* 0x10 */ vu0_v4 pos;
} VidcomicPointLight;

typedef struct {
    /* 0x00 */ u8 pad[0x1C];
    /* 0x1C */ s32 mode;
} VidcomicShooterAttackAimedView;

typedef struct {
    /* 0x000 */ u8 pad[0x100];
    /* 0x100 */ VidcomicShooterAttackAimedView rows[4];
} VidcomicShooterAttackAimedState;

typedef struct {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 unk_0C[4];
} VidcomicSpitterUpdateView;

typedef struct {
    /* 0x000 */ char pad[0xCC];
    /* 0x0CC */ s32 unk_CC;
    /* 0x0D0 */ char unk_D0[4];
    /* 0x0D4 */ s32 unk_D4;
    /* 0x0D8 */ char unk_D8[0x14];
    /* 0x0EC */ s32 unk_EC;
    /* 0x0F0 */ u8 unk_F0;
    /* 0x0F1 */ u8 course_index;
    /* 0x0F2 */ u16 unk_F2;
    /* 0x0F4 */ u8 unk_F4;
    /* 0x0F5 */ char unk_F5[3];
    /* 0x0F8 */ s32 unk_F8;
    /* 0x0FC */ char unk_FC[0x10];
    /* 0x10C */ u16 unk_10C;
} VrCourseReturnToStartView;

typedef struct {
    /* 0x000 */ u8 pad0[0x18];
    /* 0x018 */ f32 unk_18;
    /* 0x01C */ u8 unk_1C[0x44];
    /* 0x060 */ s32 unk_60[8];
    /* 0x080 */ u8 unk_80[0x4C];
    /* 0x0CC */ s32 unk_CC;
    /* 0x0D0 */ u8 pad3[0xC];
    /* 0x0DC */ s32 moby_index;
    /* 0x0E0 */ u8 unk_E0[0xC];
    /* 0x0EC */ u8 unk_EC[4];
    /* 0x0F0 */ u8 unk_F0;
    /* 0x0F1 */ u8 challenge;
    /* 0x0F2 */ u16 unk_F2;
    /* 0x0F4 */ u8 unk_F4;
    /* 0x0F5 */ u8 pad5;
    /* 0x0F6 */ u8 unk_F6;
    /* 0x0F7 */ u8 pad6;
    /* 0x0F8 */ s32 unk_F8;
    /* 0x0FC */ u8 unk_FC[0x8];
    /* 0x104 */ s32 slot;
} VrCourseUpdateVars;

typedef struct {
    /* 0x00 */ char pad0[0x58];
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
    /* 0x5A */ u8 a5a;
    /* 0x5B */ char p5b[0x15];
    /* 0x70 */ s32 path;
    /* 0x74 */ s32 instant;
    /* 0x78 */ s32 index;
    /* 0x7C */ s32 timer;
    /* 0x80 */ f32 rate;
    /* 0x84 */ f32 base_z;
    /* 0x88 */ f32 speed;
    /* 0x8C */ s32 wait;
    /* 0x90 */ f32 start_z;
    /* 0x94 */ s32 pad94;
    /* 0x98 */ void *area;
    /* 0x9C */ s32 short_wait;
    /* 0xA0 */ s32 long_wait;
} WaterAmbusherVars;

typedef struct {
    /* 0x000 */ vu0_v4 m[3];
    /* 0x030 */ vu0_v4 direction;
    /* 0x040 */ vu0_v4 unk_40;
    /* 0x050 */ vu0_v4 origin;
    /* 0x060 */ vu0_v4 unk_60;
    /* 0x070 */ vu0_v4 plane_normal;
    /* 0x080 */ vu0_v4 unk_80;
    /* 0x090 */ vu0_v4 axis_u;
    /* 0x0A0 */ vu0_v4 unk_A0;
    /* 0x0B0 */ vu0_v4 unk_B0;
    /* 0x0C0 */ vu0_v4 unk_C0;
    /* 0x0D0 */ vu0_v4 origin2;
    /* 0x0E0 */ vu0_v4 unk_E0;
    /* 0x0F0 */ vu0_v4 unk_F0;
    /* 0x100 */ vu0_v4 unk_100;
    /* 0x110 */ vu0_v4 direction2;
} WaterDrawScratch;

typedef struct {
    /* 0x000 */ u8 pad[0x164];
    /* 0x164 */ u8 *color;
} WaterTileFindInfo;

typedef struct {
    /* 0x00 */ s16 state;
    /* 0x02 */ s16 timer;
    /* 0x04 */ f32 step;
    /* 0x08 */ s16 item;
    /* 0x0A */ s16 item2;
    /* 0x0C */ u8 flag0C;
    /* 0x0D */ u8 flag0D;
    /* 0x0E */ s16 flag0E;
    /* 0x10 */ vu0_q position;
    /* 0x20 */ vu0_q rotation;
    /* 0x30 */ u8 *moby;
    /* 0x34 */ u8 flag34;
    /* 0x35 */ u8 flag35;
    /* 0x36 */ s16 fade;
} WaterTileFindWeaponUpgradeState;

typedef struct {
    /* 0x000 */ u8 pad[0x16C];
    /* 0x16C */ u8 *tbl;
} WhipEmberTextureTable;

typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 scale;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15;
    /* 0x16 */ u8 unk_16;
    /* 0x17 */ u8 unk_17;
} WhipShape;

typedef union WrenchBladeMoby {
    u8 b[0x100];
    s16 h[0x80];
    u16 uh[0x80];
    s32 i[0x40];
    f32 f[0x40];
    union WrenchBladeMoby *ptr[0x40];
    vu0_q q[0x10];
} WrenchBladeMoby;

typedef union {
    u8 b[0x2A00];
    s32 i[0xA80];
    WrenchBladeMoby *ptr[0xA80];
} WrenchBladeHeroView;

typedef struct {
    /* 0x00 */ s32 num;
    /* 0x04 */ void **data;
} X509NameStack;

typedef struct {
    /* 0x000 */ u8 pad0[0x30];
    /* 0x030 */ s32 mode;
    /* 0x034 */ s32 timer;
    /* 0x038 */ u8 unk_38[0xC];
    /* 0x044 */ s16 count;
    /* 0x046 */ u8 unk_46[0x15A];
    /* 0x1A0 */ u8 *mobys[1];
} ZeldrinSceneUpdatePlayingScene;

typedef struct {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ MapArea a[1];
} Zones;

typedef struct {
    /* 0x00 */ u8 unk_00[0x7C];
    /* 0x7C */ void *unk_7C;
    /* 0x80 */ void *unk_80;
    /* 0x84 */ void *unk_84;
} ActorScriptUpdateClassTable;

typedef struct {
    /* 0x00 */ u8 unk_00[0x98];
    /* 0x98 */ u8 unk_98;
} ActorScriptUpdateVars;

typedef struct {
    /* 0x00 */ u8 unk_00[0xF8];
    /* 0xF8 */ f32 unk_F8;
} AimConeTargetSearchL26Data;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 *unk_10;
} AimConeTargetSearchL26Pvars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
} AimConeTargetSearchL26SkippedUnk24;

typedef struct {
    /* 0x00 */ u8 unk_00[0x38];
    /* 0x38 */ f32 target;
} AmoeboidVarsFirstCuboid;

typedef struct {
    /* 0x00 */ u8 unk_00[0x94];
    /* 0x94 */ s32 unk_94;
} AquatosPodUpdateData;

typedef struct {
    /* 0x00 */ u8 unk_00[0x9C];
    /* 0x9C */ s32 unk_9C;
} ArcBurstUpdateData;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
} ArcBurstUpdateDataView;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0x3C];
} AreaDeathEntry;

typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ u8 unk_02[0xE];
} ArenaChallengeTableEntry;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 *unk_10;
} AutoAimFindTargetPvars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ f32 unk_18;
} BoltCrankUpdateData;

typedef struct {
    /* 0x0000 */ u8 unk_00[0x8A84];
    /* 0x8A84 */ u16 unk_8A84;
} BoltCrankUpdateDataView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
} BreakableWreckSwapRecordUnk24;

typedef struct {
    /* 0x00 */ u8 unk_00[0x60];
    /* 0x60 */ s32 unk_60;
} ChallengeHudUpdateVars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x60];
    /* 0x60 */ s32 unk_60;
} ChallengeRoundSucceededTerminalVars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ f32 unk_24;
} ClassL08_003b1f50RecordUnk24;

typedef struct {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ f32 unk_18;
} CollapsingL09PlatformUpdateData;

typedef struct {
    /* 0x00 */ u8 unk_00[0xB2];
    /* 0xB2 */ u16 unk_B2;
} CollectableVarsSource;

typedef struct {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ f32 unk_04;
} CrankMobyRefUnk68;

typedef struct {
    /* 0x0000 */ u8 unk_00[0xF048];
    /* 0xF048 */ u16 unk_F048;
} CrateDropData;

typedef struct {
    /* 0x00 */ u8 unk_00[0x3C];
    /* 0x3C */ s32 unk_3C;
} CrateStackUpdatePlatform;

typedef struct {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
} CrateUpdateHit;

typedef struct {
    /* 0x00 */ u8 unk_00[0xD0];
    /* 0xD0 */ u8 *moby;
} CrateUpdateMemberVars;

typedef struct {
    /* 0x00 */ u8 unk_00[0xD0];
    /* 0xD0 */ u8 *unk_D0;
} CrateUpdatePvar;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_q unk_10;
    /* 0x20 */ u8 unk_20[0x14];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x50];
    /* 0x86 */ s16 unk_86;
    /* 0x88 */ u8 unk_88[0x2A];
    /* 0xB2 */ u16 unk_B2;
} DataView;

typedef struct {
    /* 0x000 */ u8 unk_00[0x190];
    /* 0x190 */ vu0_q unk_190;
    /* 0x1A0 */ vu0_q unk_1A0;
} DataView2;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_q unk_10;
    /* 0x20 */ u8 unk_20[0xD0];
    /* 0xF0 */ vu0_q unk_F0;
} DataView2View2;

typedef struct {
    /* 0x00 */ u8 unk_00[0x54];
    /* 0x54 */ u8 *parent;
} DebrisMobySpawnVars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x1A];
    /* 0x1A */ u16 oclass;
} Deployable10a9SpawnView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ f32 unk_24;
} DestructibleBurstMobyClassdata;

typedef struct {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ s32 unk_0C;
} DestructibleL09UpdateVars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x6C];
    /* 0x6C */ s32 unk_6C;
} DropAheadCheckFl2;

typedef struct {
    /* 0x00 */ u8 unk_00[0x6C];
    /* 0x6C */ s32 unk_6C;
} DropAheadCheckGlobalFlags;

typedef struct {
    /* 0x00 */ u8 unk_00[0xD4];
    /* 0xD4 */ u8 *unk_D4;
} EnergyBallUpdateEffects;

typedef struct {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ s32 unk_18;
} EnergyBoltUpdateCollResult;

typedef struct {
    /* 0x00 */ u8 unk_00[0x38];
    /* 0x38 */ unsigned long light;
} EnergyL04BoltSpawnSource;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 *unk_10;
} FloranaAimAssistFindTargetPvars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
} FloranaAimAssistFindTargetSkippedUnk24;

typedef struct {
    /* 0x00 */ u8 unk_00[0x88];
    /* 0x88 */ f32 unk_88;
} GalacticRangerUpdateL04RecordUnk68;

typedef struct {
    /* 0x00 */ u8 unk_00[0x74];
    /* 0x74 */ f32 unk_74;
} GalacticRangerUpdateWalkerVars;

typedef struct {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 w;
} __attribute__((aligned(16))) GroupRandomMobyNearbyView;

typedef struct {
    /* 0x000 */ u8 unk_00[0x130];
    /* 0x130 */ s32 unk_130;
} GuiseTalkerUpdateMobyArray;

typedef struct {
    /* 0x0000 */ u8 unk_00[0x24F4];
    /* 0x24F4 */ s32 unk_24F4;
} HeroBeamTargetBlockData;

typedef struct {
    /* 0x00 */ u8 unk_00[0x58];
    /* 0x58 */ s32 unk_58;
} ItemAmmoData;

typedef struct {
    /* 0x00 */ u8 unk_00[0x76];
    /* 0x76 */ s16 unk_76;
    /* 0x78 */ u8 unk_78[0x26];
    /* 0x9E */ s16 unk_9E;
} ItemPresentationPickupUpdateBusy;

typedef struct {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ float unk_04;
    /* 0x08 */ u8 unk_08[0x8];
    /* 0x10 */ vu0_q unk_10;
    /* 0x20 */ vu0_q unk_20;
    /* 0x30 */ vu0_q unk_30;
    /* 0x40 */ vu0_q unk_40;
} LevelDataLoadDataView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ int unk_10;
} LevelDataLoadLang;

typedef struct {
    /* 0x00 */ u8 unk_00[0x48];
    /* 0x48 */ f32 anim_speed;
} MegabotWalkVarsPart;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} MegaturretMissileFireVarsDamage;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0x10];
} MissionScreenRowEntry;

typedef struct {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ f32 unk_24;
} MobySprayGlaresMobyBytesUnk24;

typedef struct {
    /* 0x00 */ u8 unk_00[0x38];
    /* 0x38 */ s16 unk_38;
    /* 0x3A */ s16 unk_3A;
} MortarShellUpdatePvars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_q unk_10;
    /* 0x20 */ u8 unk_20[0xD0];
    /* 0xF0 */ vu0_q unk_F0;
} MuseumTeleporterVars2LinkedMoby;

typedef struct {
    /* 0x00 */ u8 unk_00[0x2C];
    /* 0x2C */ s32 unk_2C;
} NodeOwnerArmUpdateSda;

typedef struct {
    /* 0x00 */ u8 unk_00[0x68];
    /* 0x68 */ u8 *unk_68;
} NodeOwnerArmUpdateSdaView2;

typedef struct {
    /* 0x00 */ u8 unk_00[0x50];
    /* 0x50 */ u8 *camera_obj;
} ObaniGravityCameraApplyCamera;

typedef struct {
    /* 0x00 */ u8 unk_00[0x50];
    /* 0x50 */ void *follow_camera;
} ObaniGravityCameraApplyGc2;

typedef struct {
    /* 0x000 */ u8 unk_00[0x270];
    /* 0x270 */ s32 unk_270;
} ObaniGravityCameraObjectFollow;

typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ u8 *unk_20;
} ObaniTriggeredMobyUpdateDamage;

typedef struct {
    /* 0x0000 */ u8 unk_00[0xC540];
    /* 0xC540 */ u16 unk_C540;
} PhoenixCollectibleB2UpdateHelpEntries;

typedef struct {
    /* 0x0000 */ u8 unk_00[0xC540];
    /* 0xC540 */ u16 unk_C540;
} PhoenixCollectibleB3UpdateHelpEntries;

typedef struct {
    /* 0x0000 */ u8 unk_00[0xC540];
    /* 0xC540 */ u16 unk_C540;
} PhoenixCollectibleB4UpdateHelpEntries;

typedef struct {
    /* 0x0000 */ u8 unk_00[0xC540];
    /* 0xC540 */ u16 unk_C540;
} PhoenixCollectibleB5UpdateHelpEntries;

typedef struct {
    /* 0x0000 */ u8 unk_00[0xC540];
    /* 0xC540 */ u16 unk_C540;
} PhoenixCollectibleB7UpdateHelpEntries;

typedef struct {
    /* 0x0000 */ u8 unk_00[0xC540];
    /* 0xC540 */ u16 unk_C540;
} PhoenixCollectibleB8UpdateHelpEntries;

typedef struct {
    /* 0x0000 */ u8 unk_00[0xC540];
    /* 0xC540 */ u16 unk_C540;
} PhoenixCollectibleUpdateHelpEntries;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
} QwackBeamHitsUnk24;

typedef struct {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ u8 *unk_04;
} RangerBotNetPlayerUnk2558;

typedef struct {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ s32 team;
} RangerBotNetPlayerUnk2558Unk04;

typedef struct {
    /* 0x000 */ u8 unk_00[0x180];
    /* 0x180 */ vu0_v4 scratch_pos;
} RangerBotNetThinkDataView;

typedef struct {
    /* 0x000 */ u8 unk_00[0x2FC];
    /* 0x2FC */ s16 unk_2FC;
} RangerBotNetThinkRide;

typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s32 unk_20;
} ShockArcsArcUnkCC;

typedef struct {
    /* 0x00 */ u8 unk_00[0x1C];
    /* 0x1C */ int unk_1C;
    /* 0x20 */ u8 unk_20[0x20];
} ShrubMatriceEntry;

typedef struct {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ s32 unk_0C;
} SlidingSegmentsSwitchUpdateVars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
} SquadBotUpdateDamageRecord;

typedef struct {
    /* 0x0000 */ u8 unk_00[0x2524];
    /* 0x2524 */ void *unk_2524;
} SquadControllerVarsPlayer;

typedef struct {
    /* 0x00 */ u8 unk_00[0x1A];
    /* 0x1A */ u16 oclass;
} SwampMonsterSpitUpdateHit;

typedef struct {
    /* 0x00 */ u8 unk_00[0x1A];
    /* 0x1A */ u16 oclass;
} SwampMonsterSpitUpdateInfo;

typedef struct {
    /* 0x000 */ u8 unk_00[0x184];
    /* 0x184 */ s32 shrub_group;
} SwayingSpinnerUpdatePvars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x1A];
    /* 0x1A */ s16 unk_1A;
} SwingshotAnchorVarsCameraVolume;

typedef struct {
    /* 0x000 */ u8 unk_00[0x164];
    /* 0x164 */ u8 *unk_164;
} TeleporterPadL02UpdateFxTable;

typedef struct {
    /* 0x00 */ u8 unk_00[0xD4];
    /* 0xD4 */ u8 *unk_D4;
} TeleporterShowPromptFxTable;

typedef struct {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ f32 unk_14;
} TeleporterShowPromptPvars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 attacker_point;
} ThranSkillPointBreakableUpdateState;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
} ThrowerProjectileUpdateData;

typedef struct {
    /* 0x00 */ u8 unk_00[0x1A];
    /* 0x1A */ u16 oclass;
} ThrowerProjectileUpdateHit;

typedef struct {
    /* 0x000 */ u8 unk_00[0x920];
    /* 0x920 */ s32 unk_920;
} ThrowerProjectileUpdateOwnerPvars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} ThrowerProjectileVarsMoby;

typedef struct {
    /* 0x00 */ u8 unk_00[0x78];
    /* 0x78 */ f32 yaw;
} TyhrranosisObjectiveUpdateData;

typedef struct {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ vu0_q unk_70;
} TyhrranosisObjectiveUpdateDataView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ f32 unk_24;
} UpdateObjectClassData;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
} VendorFrameScreenAnchor;

typedef struct {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ f32 unk_24;
} VendorPreviewMobyInfo;

typedef struct {
    /* 0x00 */ u8 unk_00[0xC0];
    /* 0xC0 */ vu0_v4 unk_C0;
} VidcomicCameraPositionVarsView;

typedef struct {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 fraction;
    /* 0x0C */ f32 fraction2;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
} VidcomicCameraZoneL36;

typedef struct {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ f32 unk_24;
} VidcomicEnemyClass;

typedef struct {
    /* 0x00 */ u8 unk_00[0x88];
    /* 0x88 */ s32 unk_88;
} VidcomicEnemySpawnerUpdateVars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x1E];
    /* 0x1E */ u16 unk_1E;
} VidcomicFindLedgeData;

typedef struct {
    /* 0x00 */ u8 unk_00[0x3C];
    /* 0x3C */ s32 unk_3C;
} VidcomicFindLedgeDataView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x38];
    /* 0x38 */ unsigned long light;
} VidcomicL31ShotSpawnSource;

typedef struct {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ u8 *carrier_motion;
} VidcomicL31ShotUpdateVars;

typedef struct {
    /* 0x00 */ u8 unk_00[0xA0];
    /* 0xA0 */ s32 unk_A0;
} VidcomicL36BossUpdateVars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x68];
    /* 0x68 */ void *unk_68;
} VidcomicL36BossVarsMoby;

typedef struct {
    /* 0x00 */ u8 unk_00[0x68];
    /* 0x68 */ void *unk_68;
} VidcomicL36BossVarsMoby2;

typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ u8 *unk_20;
} VidcomicThrownBombUpdateAirHit;

typedef struct {
    /* 0x00 */ u8 unk_00[0xA];
    /* 0x0A */ short unk_0A;
} WaterAmbusherSplashSpawnEffect;

typedef struct {
    /* 0x000 */ u8 unk_00[0x140];
    /* 0x140 */ vu0_v4 pos;
    /* 0x150 */ u8 unk_150[4];
    /* 0x154 */ f32 pitch;
    /* 0x158 */ f32 yaw;
} WeatherCameraView;

#endif
