#ifndef STRUCTS_UI_TYPES_H
#define STRUCTS_UI_TYPES_H

/* Types that several ui files use. */

#include "common.h"
#include "structs/shared_types.h"
#include "vu0.h"
#include "structs/text_types.h"

struct GuiElementMethods;
struct Moby;

typedef struct {
    /* 0x0000 */ u8 pad0[0x4954];
    /* 0x4954 */ s32 unk_4954;
    /* 0x4958 */ u8 unk_4958[0x25D8];
    /* 0x6F30 */ u8 unk_6F30[1];
} DiscTocPreviewImages;

typedef struct {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ u8 *texts;
    /* 0x1C */ u8 unk_1C[0x5C];
    /* 0x78 */ s32 unk_78;
} FrontEndBuffers;

typedef struct {
    /* 0x000 */ u8 unk_00[0x160];
    /* 0x160 */ s16 unk_160;
    /* 0x162 */ s16 unk_162;
    /* 0x164 */ s16 psm;
    /* 0x166 */ s16 fbp;
    /* 0x168 */ u8 unk_168[4];
    /* 0x16C */ u16 unk_16C;
    /* 0x16E */ s16 unk_16E;
} GfxDrawEnvView;

typedef struct {
    unsigned long dx : 12;
    unsigned long dy : 11;
    unsigned long magh : 4;
    unsigned long magv : 2;
    unsigned long p0 : 3;
    unsigned long dw : 12;
    unsigned long dh : 11;
    unsigned long p1 : 9;
} GsDisplayBits;

typedef struct {
    unsigned long v : 9;
    unsigned long r : 55;
} GsFrameBaseBits;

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
} GsGiftagBits;

typedef struct {
    /* 0x00 */ s32 *e[16];
    /* 0x40 */ s32 pad[2];
    /* 0x48 */ s32 n;
} GuiContainerChildList;

typedef struct {
    /* 0x00 */ u8 unk_00[0x2C];
    /* 0x2C */ GuiContainerChildList *unk_2C;
} GuiContainerChildView;

typedef struct {
    /* 0x00 */ u8 b[16];
} GuiContextHeader;

typedef struct {
    /* 0x00 */ s32 (*unk_00)();
    /* 0x04 */ s32 (*unk_04)();
    /* 0x08 */ s32 (*unk_08)();
} GuiHeapAllocVtable;

typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 b;
    /* 0x08 */ struct GuiElementMethods *vt;
    /* 0x0C */ u8 pad[0x34];
    /* 0x40 */ s32 c;
    /* 0x44 */ s32 d;
} GuiModelElementView;

typedef struct {
    /* 0x00 */ u8 b[16];
} GuiSpriteBoundsCopy;

typedef struct {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u16 unk_02;
    /* 0x04 */ u16 frame;
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ u8 unk_07;
} HudAnimDef;

typedef struct {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ s32 a[8];
    /* 0x34 */ s32 b[16];
    /* 0x74 */ s32 c[1];
} HudBankTable;

typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[0x44];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ u8 unk_60[0xC];
    /* 0x6C */ s32 frame;
    /* 0x70 */ u8 unk_70[4];
    /* 0x74 */ s32 unk_74;
} HudBarWidget;

typedef struct {
    /* 0x00 */ u8 pad[0x20];
    /* 0x20 */ u8 unk_20;
} HudHealthItemFlags;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ s32 color;
    /* 0x18 */ s32 texture_id;
    /* 0x1C */ f32 angle;
    /* 0x20 */ u8 unk_20[6];
    /* 0x26 */ s16 unk_26;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ s32 state;
    /* 0x30 */ u8 unk_30[8];
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
} HudSprite;

typedef struct {
    /* 0x00 */ u8 b[16];
} HudWeaponScreens;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 cell_buffer;
    /* 0x08 */ s32 parent_id;
    /* 0x0C */ s32 row_count;
    /* 0x10 */ s32 visible_rows;
    /* 0x14 */ s32 column_count;
    /* 0x18 */ f32 text_scale;
    /* 0x1C */ f32 list_width;
    /* 0x20 */ f32 row_spacing;
    /* 0x24 */ f32 unk_24[4];
    /* 0x34 */ f32 unk_34[4];
    /* 0x44 */ f32 unk_44[4];
} ListWidgetDesc;

typedef struct {
    /* 0x0000 */ u8 pad0[0x4954];
    /* 0x4954 */ s32 unk_4954;
    /* 0x4958 */ u8 unk_4958[0x25D8];
    /* 0x6F30 */ u8 unk_6F30[1];
} MissionDiscTableView;

typedef struct {
    /* 0x00 */ u8 pad0[0x60];
    /* 0x60 */ s32 active;
    /* 0x64 */ u8 flag64;
    /* 0x65 */ u8 unk_65[3];
    /* 0x68 */ s32 mode68;
    /* 0x6C */ u8 flag6C;
} MovieQueueState;

typedef struct {
    /* 0x00 */ u8 pad0[0x48];
    /* 0x48 */ s32 unk_48;
} MpButtonItem;

typedef struct {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ s32 state;
} MpDialogElement;

typedef struct {
    /* 0x000 */ u8 pad0[0x2B1];
    /* 0x2B1 */ u8 unk_2B1;
    /* 0x2B2 */ u8 unk_2B2[6];
    /* 0x2B8 */ s32 unk_2B8;
    /* 0x2BC */ s32 unk_2BC[576];
    /* 0xBBC */ s32 unk_BBC[1];
} MpInviteBuddyView;

typedef struct {
    /* 0x0000 */ u8 pad0[0xCBC];
    /* 0x0CBC */ u8 unk_CBC;
    /* 0x0CBD */ u8 unk_CBD[7];
    /* 0x0CC4 */ s32 unk_CC4;
    /* 0x0CC8 */ s32 unk_CC8[1];
    /* 0x0CCC */ u8 unk_CCC[0x8FC];
    /* 0x15C8 */ s32 unk_15C8[1];
} MpInviteClanView;

typedef struct {
    /* 0x0000 */ u8 pad0[0x16CC];
    /* 0x16CC */ s32 unk_16CC;
    /* 0x16D0 */ s32 unk_16D0[11];
    /* 0x16FC */ s32 unk_16FC[1];
} MpInviteRecentView;

typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ u8 unk_02[0x13];
    /* 0x15 */ u8 unk_15[0x13];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 account_id;
    /* 0x30 */ u8 unk_30[0x40];
} MpPrivateMessageRequest;

typedef struct {
    /* 0x0000 */ u8 pad0[0x18A0];
    /* 0x18A0 */ u8 arr[4][0xB50];
} MpQuickSelectMenus;

typedef struct {
    /* 0x00 */ u8 b[0x40];
} NibbleWeightTable;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 row_count;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24[4];
    /* 0x34 */ f32 unk_34[4];
    /* 0x44 */ f32 unk_44[4];
} OptionListLayout;

typedef struct {
    /* 0x00 */ u8 unk_00[12];
    /* 0x0C */ void (*f12)(void *);
} OptionsImageLoaderVtable;

typedef struct {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ OptionsImageLoaderVtable *vt;
} OptionsImageLoader;

typedef struct {
    /* 0x00 */ u8 reserved[0x2C];
    /* 0x2C */ u8 *state;
} Owner;

typedef struct {
    /* 0x0000 */ u8 pad0[0x4954];
    /* 0x4954 */ s32 unk_4954;
    /* 0x4958 */ u8 unk_4958[0x2568];
    /* 0x6EC0 */ u8 fX[1];
} PauseImageToc;

typedef struct {
    /* 0x00 */ u8 b[16];
} PauseOptionsScreenTable;

typedef struct {
    /* 0x00 */ u8 pad[0x38];
    /* 0x38 */ u16 unk_38;
    /* 0x3A */ u8 unk_3A[0xB6];
} QuickSelectIconRow;

typedef struct {
    /* 0x00 */ u8 pad[0x48];
    /* 0x48 */ s16 unk_48;
    /* 0x4A */ s16 unk_4A;
    /* 0x4C */ u8 p2[0xC];
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ u8 p3[0x10];
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 unk_78;
} QuickSelectRingSetup;

typedef struct {
    /* 0x00 */ s32 icon;
    /* 0x04 */ u8 pad[0x14];
    /* 0x18 */ s32 unk_18;
} QuickSelectSlotEntry;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad8[0x82];
    /* 0x8A */ u16 unk_8A;
    /* 0x8C */ u8 unk_8C[0x64];
} QuickSelectWeaponRow;

typedef struct {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[0x60];
    /* 0x6C */ s32 tbl[1];
} SceneSetHeader;

typedef struct {
    /* 0x00 */ s32 pad0[0xC];
} SpriteInitBlockMp;

typedef struct {
    /* 0x00 */ f32 part;
    /* 0x04 */ s16 total;
    /* 0x06 */ u8 unk_06[0xA];
    /* 0x10 */ f32 zoom;
} TargetHealth;

typedef struct {
    /* 0x00 */ s32 pad0[0x10];
} TextWidgetInitBlockMp;

typedef struct {
    /* 0x00 */ s32 pad0[0x22];
} TweenInitBlockMp;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 pad[3];
} UnlockEntry;

typedef struct {
    /* 0x00 */ int unk_00;
    /* 0x04 */ int unk_04;
    /* 0x08 */ int unk_08;
    /* 0x0C */ unsigned c;
    /* 0x10 */ int kind;
    /* 0x14 */ unsigned char flag;
} UnlockListEntry;

typedef struct {
    /* 0x00 */ int unk_00;
    /* 0x04 */ int unk_04;
    /* 0x08 */ int unk_08;
    /* 0x0C */ unsigned c;
    /* 0x10 */ int kind;
    /* 0x14 */ unsigned char flag;
} UnlockMenuEntryVidcomic;

typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ s16 unk_04;
} VehicleHealthRecord;

typedef struct {
    /* 0x00 */ u8 pad[56];
    /* 0x38 */ u16 unk_38;
    /* 0x3A */ u8 unk_3A[182];
} VendorPricedRow;

typedef struct {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ s32 vram_alloc;
    /* 0x10 */ u8 unk_10[0x14];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
} VramLayout;

typedef struct {
    /* 0x00 */ s32 pad0[0xE];
    /* 0x38 */ u8 unk_38[2];
    /* 0x3A */ u8 flag3A;
    /* 0x3B */ u8 pad3B;
} Widget3dInitBlockMp;

typedef struct {
    /* 0x00 */ u8 b[16];
} WidgetRectCopy;

struct GalaxyMapTravelView;
struct HudUpdateHudWidget;
struct HudWidgetStart;
struct ImageLoaderObject;
struct Menu19e1ScreenStartImageLoader;
struct Menu19e1ScreenStartView;
struct Menu1c4SlideToPreviousImageLoader;
struct MissionImageLoader;
struct MpDialogWidget;
struct PauseListMenuExitActionView;
struct PlayerRow;
struct StarportMoby;
struct WeaponMenuStartView;

typedef struct DetailScreenDescriptionLayoutView DetailScreenDescriptionLayoutView;
typedef struct WeaponMenuStartObjVt WeaponMenuStartObjVt;

typedef struct {
    /* 0x00 */ u8 pad[20];
    /* 0x14 */ f32 *owner;
    /* 0x18 */ u8 unk_18[8];
} Acid;

typedef struct {
    /* 0x00 */ u8 c[8];
} AcidDripColors;

typedef struct {
    /* 0x00 */ s32 a[12];
} AgentPodListFullAgentPodList;

typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03[9];
    /* 0x0C */ s32 unk_0C;
} AnimationState;

typedef struct {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ f32 *size;
    /* 0x08 */ u8 unk_08[0x28];
    /* 0x30 */ u32 full_width;
    /* 0x34 */ u32 max_value;
} BarWidget;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08[4];
} CardScreenRecheckGuiManager;

typedef struct {
    /* 0x00 */ s32 words[0x23];
} CityWordsRef;

typedef struct {
    /* 0x00 */ vu0_v4 a;
    /* 0x10 */ vu0_v4 b;
} CollisionShapeEntry;

typedef struct {
    /* 0x00 */ u8 unk_00[8];
    s32 (**vt)();
} ContainerLayout;

typedef struct {
    /* 0x00 */ s32 *e[1];
    /* 0x04 */ u8 p0[0x40];
    /* 0x44 */ ContainerLayout *unk_44;
    /* 0x48 */ s32 n;
    /* 0x4C */ s32 p1;
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
} ContainerData;

typedef struct {
    /* 0x00 */ u8 unk_00[0x2C];
    /* 0x2C */ ContainerData *children;
} ContainerWidget;

typedef struct {
    /* 0x00 */ s32 *e[1];
    /* 0x04 */ u8 p0[0x44];
    /* 0x48 */ s32 n;
    /* 0x4C */ s32 p1;
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
} ContainerWidgetSetFlagView;

typedef struct {
    /* 0x00 */ s32 counter;
} CounterContext;

typedef struct {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ s32 limit;
    /* 0x0C */ s32 *value;
    /* 0x10 */ u8 pad10[0x30];
    /* 0x40 */ AnimationState animation;
    /* 0x50 */ u8 unk_50[0x1C];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ u8 anim[4];
    /* 0x74 */ s32 current;
    /* 0x78 */ s32 target;
    /* 0x7C */ s32 timer;
} CounterState;

typedef struct {
    /* 0x000 */ u8 pad[0x1E0];
} CreateSettings;

typedef struct {
    /* 0x00 */ f32 pos[4];
    /* 0x10 */ u8 pad10[8];
    /* 0x18 */ u8 kind;
    /* 0x19 */ u8 flag;
    /* 0x1A */ u16 target;
    /* 0x1C */ s32 pad1C;
    /* 0x20 */ s32 active;
    /* 0x24 */ u8 unk_24[12];
} __attribute__((aligned(16))) Damage;

typedef struct {
    /* 0x00 */ s32 first;
    /* 0x04 */ s32 second;
} DeathColorPair;

typedef struct {
    /* 0x00 */ u8 pad0[0x19];
    /* 0x19 */ u8 unk_19;
} DeathShapeInfo;

typedef union {
    u32 w[2];
    u16 h[4];
    u8 b[8];
} DecodeBuffer;

struct Menu19e1ScreenStartView {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ DetailScreenDescriptionLayoutView *vt;
};

struct DetailScreenDescriptionLayoutView {
    /* 0x00 */ u8 pad[0xC];
    /* 0x0C */ void (*unk_0C)(struct Menu19e1ScreenStartView *);
};

typedef struct {
    u8 mode[4];
} __attribute__((packed)) DiscReadMenuDiscReadMode;

typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ void *b;
    /* 0x08 */ s32 c;
    /* 0x0C */ void *mp_dnas_work_area;
    /* 0x10 */ s32 e;
} DnasInitConfig;

typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 b;
} DnasInitTimeout;

typedef struct {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ s16 source_class;
    /* 0x1C */ u8 unk_1C[0x14];
} EnemyBulletDamageInfo;

typedef struct {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ f32 unk_24;
} FloorButtonClass;

typedef struct {
    /* 0x000 */ u8 unk_00[0x64C];
    /* 0x64C */ s32 unk_64C;
    /* 0x650 */ u8 unk_650[0x38];
    /* 0x688 */ s32 unk_688;
    /* 0x68C */ s32 count;
} FrontendRunBootDiscToc;

typedef struct {
    /* 0x00 */ f32 m[16];
    /* 0x40 */ s32 c[4];
    /* 0x50 */ u8 unk_50[0x20];
    /* 0x70 */ long unk_70;
    /* 0x78 */ long tex0;
    /* 0x80 */ long unk_80;
    /* 0x88 */ long unk_88;
} FxSpriteQuad;

typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ f32 value;
    /* 0x14 */ u8 rest[0x10];
} GalaxyMapMenuBuildView;

typedef struct {
    /* 0x00 */ u8 pad[12];
    /* 0x0C */ void (*fn)(struct GalaxyMapTravelView *);
} QuickSelectPageCursorMoveView;

struct GalaxyMapTravelView {
    /* 0x00 */ u8 pad[4];
    /* 0x04 */ QuickSelectPageCursorMoveView *vt;
};

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
} GuiAllocSizeSetBootView;

typedef struct {
    /* 0x00 */ u8 pad[0x84];
    /* 0x84 */ s32 unk_84;
} GuiBufferOwner;

typedef struct {
    /* 0x00 */ s32 *arr[16];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
} GuiContainerBlock;

typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ void *unk_08;
    /* 0x0C */ u8 p1[0x20];
    /* 0x2C */ GuiContainerBlock *unk_2C;
} GuiContainerConstructView;

typedef struct {
    /* 0x00 */ s32 a[0x12];
    /* 0x48 */ s32 unk_48;
} GuiContainerReleaseChildrenView;

typedef struct {
    /* 0x00 */ u8 p[0x2C];
    /* 0x2C */ GuiContainerReleaseChildrenView *unk_2C;
} GuiContainerDestroyView;

typedef struct {
    /* 0x00 */ s32 *arr[16];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
} GuiContainerTeardownBlock;

typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ void *unk_08;
    /* 0x0C */ u8 p1[0x20];
    /* 0x2C */ GuiContainerTeardownBlock *unk_2C;
} GuiContainerReleaseChildrenGuiContainerDestroyView;

typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ s32 a[16];
} GuiContextWordTable;

typedef struct {
    /* 0x00 */ s32 element_id;
    /* 0x04 */ s32 parent_id;
    /* 0x08 */ s32 type;
    /* 0x0C */ s32 colour;
    /* 0x10 */ f32 x;
    /* 0x14 */ f32 y;
    /* 0x18 */ f32 width;
    /* 0x1C */ f32 height;
    /* 0x20 */ s32 align;
    /* 0x24 */ s32 content;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ s32 flags;
} GuiCreateEntry;

typedef struct {
    /* 0x00 */ u8 pad[0x64];
    /* 0x64 */ void (*fn[4])(void);
    /* 0x74 */ s32 count;
} GuiDeferredCalls;

typedef struct {
    /* 0x00 */ u8 pad[0x50];
    /* 0x50 */ void (*fn[4])(void);
    /* 0x60 */ s32 count;
} GuiDeferredCalls2;

typedef struct {
    struct {
        s32 pad[3];
        void (*fn)(void *, void *);
    } *vt;
} GuiElementSweepBucketBootView;

typedef struct {
    /* 0x00 */ u32 key;
    /* 0x04 */ void *val;
} GuiElementTableEntry;

typedef struct {
    /* 0x0000 */ s32 unk_00;
    /* 0x0004 */ s32 n;
    /* 0x0008 */ GuiElementTableEntry e[0x400];
} GuiElementTable;

typedef struct {
    /* 0x00 */ u32 key;
    /* 0x04 */ void *val;
} GuiElementTableFindView;

typedef struct {
    /* 0x0000 */ s32 unk_00;
    /* 0x0004 */ s32 timer;
    /* 0x0008 */ GuiElementTableFindView e[0x400];
} GuiElementTableFindBootView;

typedef struct {
    /* 0x00 */ unsigned char padding[0x10];
    /* 0x10 */ void (*callback)(void *);
} GuiImageSourceVtable;

typedef struct {
    /* 0x00 */ unsigned char padding[4];
    /* 0x04 */ GuiImageSourceVtable *vtable;
} GuiImageSource;

typedef struct {
    /* 0x00 */ unsigned char padding[0x20];
    /* 0x20 */ GuiImageSource *slots[12];
} GuiManagerData;

typedef struct {
    /* 0x00 */ unsigned char padding[4];
    /* 0x04 */ GuiManagerData *container;
} GuiElementTableFindGuiManager;

typedef struct {
    /* 0x00 */ s32 (*unk_00)();
    /* 0x04 */ s32 (*unk_04)();
    /* 0x08 */ s32 (*unk_08)();
    /* 0x0C */ s32 (*unk_0C)();
} GuiHeapFreeVtable;

typedef struct {
    /* 0x0000 */ u8 pad[0x5100];
    /* 0x5100 */ s32 corner_models[4];
    /* 0x5110 */ s32 edge_models[4];
} GuiHud;

typedef struct {
    /* 0x00 */ u8 pad[0x18];
    /* 0x18 */ s32 arr[1];
} GuiManagerPoolGuiManagerData;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 (*unk_10)(s32, u32);
} GuiManagerPoolView;

typedef struct {
    /* 0x000 */ s32 *unk_00;
    /* 0x004 */ s32 *visibility;
    /* 0x008 */ u8 *fill_color;
    /* 0x00C */ s32 *text_color;
    /* 0x010 */ u8 unk_10[0x3C];
    /* 0x04C */ u8 unk_4C[0x13C];
    /* 0x188 */ s32 half_width;
    /* 0x18C */ s32 half_height;
    /* 0x190 */ s32 line_count;
    /* 0x194 */ u8 unk_194[4];
    /* 0x198 */ s32 show_frames;
    /* 0x19C */ s32 unk_19C;
    /* 0x1A0 */ s32 unk_1A0;
    /* 0x1A4 */ s32 style;
    /* 0x1A8 */ f32 unk_1A8;
    /* 0x1AC */ u8 unk_1AC[4];
    /* 0x1B0 */ f32 unk_1B0;
    /* 0x1B4 */ s32 text_width;
} GuiMessageBoxFade;

typedef struct {
    /* 0x00 */ void *arr[5];
    /* 0x14 */ s32 idx;
} GuiPageList;

typedef struct {
    s32 unk_00;
    s32 unk_04;
    struct {
        s32 pad[2];
        void (*fn)(void *, s32);
    } *vt;
} GuiPageReleaseRootView;

typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 b;
    /* 0x08 */ s32 c;
    /* 0x0C */ s32 d;
} GuiRect;

typedef struct {
    /* 0x00 */ u8 p[0x1C];
} GuiStaticPool;

typedef struct {
    /* 0x00 */ u32 i;
    /* 0x04 */ u32 max;
    /* 0x08 */ u32 wrap;
    /* 0x0C */ s32 c;
    /* 0x10 */ s32 (*fn)(s32, u32);
} GuiSweep;

typedef struct {
    u8 pad0[4];
    s32 count;
    struct {
        u32 key;
        void *value;
    } entries[3];
} GuiTextboxSetScrollTable;

typedef struct {
    /* 0x00 */ s32 index;
    /* 0x04 */ u8 pad04;
    /* 0x05 */ u8 flag;
    /* 0x06 */ u8 unk_06[10];
} HelpBoxOpenView;

typedef struct {
    /* 0x00 */ u8 pad0[0x12];
    /* 0x12 */ u16 flags;
    /* 0x14 */ u8 pad14[4];
    /* 0x18 */ s16 unk_18;
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ u8 unk_1C[4];
} HelpTextBoxMp;

typedef struct {
    /* 0x000 */ u8 pad[0x1BC];
    /* 0x1BC */ u16 count;
    /* 0x1BE */ u16 pad1;
    /* 0x1C0 */ u32 time;
    /* 0x1C4 */ u32 flags;
} HelpThrottleRecord;

typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ u8 state;
    /* 0x03 */ u8 pad_03;
    /* 0x04 */ s32 frame;
    /* 0x08 */ u8 unk_08[0x4];
    /* 0x0C */ s32 unk_0C;
} HudAnimFrameHudIconAnim;

typedef struct {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u16 unk_02;
    /* 0x04 */ u16 frame;
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ u8 unk_07;
} HudAnimFrameView;

typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 *unk_0C;
    /* 0x10 */ u8 unk_10[0x30];
    /* 0x40 */ u8 unk_40[0x2C];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ u8 fade[4];
    /* 0x74 */ s32 shown;
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ s32 unk_7C;
} HudCounterInitHudCounterWidget;

typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s32 limit;
    /* 0x0C */ s32 *unk_0C;
    /* 0x10 */ u8 p1[0x48];
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 height;
    /* 0x60 */ s32 flags;
    /* 0x64 */ u8 p2[0x10];
    /* 0x74 */ s32 limit3;
    /* 0x78 */ s32 limit2;
} HudCounterInitView;

typedef struct {
    /* 0x00 */ u8 b[8];
} HudGuiConstructView;

typedef struct {
    /* 0x000 */ u8 pad0[0x1A0];
    /* 0x1A0 */ s32 unk_1A0;
    /* 0x1A4 */ s32 unk_1A4;
    /* 0x1A8 */ s32 unk_1A8;
    /* 0x1AC */ s32 unk_1AC;
    /* 0x1B0 */ s32 unk_1B0;
    /* 0x1B4 */ s32 unk_1B4;
    /* 0x1B8 */ s32 unk_1B8;
    /* 0x1BC */ s32 unk_1BC;
    /* 0x1C0 */ s32 unk_1C0;
    /* 0x1C4 */ s32 unk_1C4;
    /* 0x1C8 */ s32 unk_1C8;
    /* 0x1CC */ s32 unk_1CC;
} HudGuiCreatePadViewMp;

typedef struct {
    /* 0x00 */ u8 pad[0xAA];
    /* 0xAA */ s16 unk_AA;
} HudHealthDrawView;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
} HudHealthShowGuiManager;

typedef struct {
    /* 0x000 */ u8 unk_00[0x1A0];
    /* 0x1A0 */ f32 unk_1A0;
    /* 0x1A4 */ f32 unk_1A4;
    /* 0x1A8 */ u8 unk_1A8[0x78];
    /* 0x220 */ f32 unk_220;
} HudSpritesDrawView;

struct HudTexPage {
    /* 0x00 */ u32 source_address;
    /* 0x04 */ u16 gs_block_offset;
    /* 0x06 */ u8 width_log2;
    /* 0x07 */ u8 height_log2;
};

typedef struct {
    /* 0x00 */ u8 pad[8];
    /* 0x08 */ void (*fn8)(struct HudUpdateHudWidget *);
} HudWidgetMethods;

struct HudUpdateHudWidget {
    /* 0x00 */ u8 pad[36];
    /* 0x24 */ HudWidgetMethods *vt;
    /* 0x28 */ u8 unk_28[20];
};

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 pad[0x3C];
    /* 0x40 */ s16 unk_40;
    /* 0x42 */ u8 unk_42;
    /* 0x43 */ u8 unk_43;
    /* 0x44 */ s32 unk_44;
} HudWidgetAnim;

typedef struct {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ void (*draw)(void *);
    /* 0x1C */ u8 p1c[0x74];
} HudWidgetDraw;

typedef struct {
    /* 0x00 */ u8 unk_00[0x58];
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ u32 unk_60;
    /* 0x64 */ u8 unk_64[0x18];
    /* 0x7C */ s32 unk_7C;
} HudWidgetSlide;

typedef struct HudWidgetStart {
    /* 0x00 */ s32 pad0;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ void (*unk_10)(struct HudWidgetStart *);
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 pad1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ void (*unk_30)(struct HudWidgetStart *);
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 pad3C[11];
    /* 0x68 */ s32 unk_68;
} HudWidgetStart;

typedef struct {
    /* 0x00 */ u8 pad[12];
    /* 0x0C */ void (*fn)(struct ImageLoaderObject *self);
} QuickSelectPageCursorMoveImageLoaderVtable;

struct ImageLoaderObject {
    /* 0x00 */ s32 pad;
    /* 0x04 */ QuickSelectPageCursorMoveImageLoaderVtable *vtbl;
};

typedef struct {
    /* 0x00 */ u8 pad0;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02[6];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18[4];
    /* 0x1C */ u8 unk_1C;
    /* 0x1D */ u8 unk_1D[0x33];
    /* 0x50 */ s32 unk_50;
} JoinLobby;

typedef struct {
    /* 0x000 */ u8 pad[0x110];
    /* 0x110 */ void *items[0x40];
} KeyboardData;

typedef struct {
    /* 0x0000 */ u8 pad0[0x19E0];
    /* 0x19E0 */ HudHealthDrawView *vehicle_moby;
    /* 0x19E4 */ u8 unk_19E4[0xBE0];
    /* 0x25C4 */ s32 state;
    /* 0x25C8 */ u8 unk_25C8[0x1C];
    /* 0x25E4 */ u8 body_kind;
    /* 0x25E5 */ u8 unk_25E5[0x26B];
    /* 0x2850 */ s32 health;
} LevelFrameCountHudHealthHero;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
} LevelFrameCountView;

typedef struct {
    /* 0x00 */ vu0_v4 first;
    /* 0x10 */ vu0_v4 second;
    /* 0x20 */ vu0_v4 origin;
    /* 0x30 */ vu0_v4 current;
    /* 0x40 */ vu0_v4 end;
    /* 0x50 */ f32 phase[3];
    /* 0x5C */ f32 rate[3];
    /* 0x68 */ f32 scale[3];
    /* 0x74 */ f32 phase2[3];
    /* 0x80 */ f32 rate2[3];
    /* 0x8C */ f32 scale2[3];
    /* 0x98 */ s32 delay;
    /* 0x9C */ void *owner;
    /* 0xA0 */ s32 timer;
    /* 0xA4 */ s32 duration;
    /* 0xA8 */ s32 finished;
    /* 0xAC */ s32 pad;
} LevelUpArc;

typedef struct {
    /* 0x00 */ vu0_q unk_00;
    /* 0x10 */ vu0_q unk_10;
    /* 0x20 */ vu0_q unk_20;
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
    /* 0xA0 */ s32 duration;
    /* 0xA4 */ s32 duration2;
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ u8 unk_AC[4];
} LevelUpArcSpawnView;

typedef struct {
    /* 0x00 */ vu0_q vector;
    /* 0x10 */ u8 pad10[8];
    /* 0x18 */ u8 type;
    /* 0x19 */ u8 mode;
    /* 0x1A */ u16 class_id;
    /* 0x1C */ s32 pad1C;
    /* 0x20 */ s32 flags;
    /* 0x24 */ u8 unk_24[12];
} LevelUpHit;

typedef struct {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ s32 state;
} ListCellColorState;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[0x4C];
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ u8 unk_64[0x10];
    /* 0x74 */ u8 visible;
    /* 0x75 */ u8 unk_75[0x2B];
    /* 0xA0 */ f32 unk_A0;
    /* 0xA4 */ f32 height;
} ListMenuGetView;

typedef struct {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01[3];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 row_count;
    /* 0x10 */ s32 visible_rows;
    /* 0x14 */ s32 column_count;
    /* 0x18 */ s32 parent_id;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ f32 unk_30[4];
    /* 0x40 */ f32 unk_40[4];
    /* 0x50 */ f32 top_y;
    /* 0x54 */ f32 row_spacing;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ u8 unk_5C[0x4C];
    /* 0xA8 */ u8 unk_A8;
    /* 0xA9 */ u8 unk_A9;
    /* 0xAA */ u8 unk_AA[2];
    /* 0xAC */ f32 text_scale;
    /* 0xB0 */ s32 cell_buffer;
} ListWidget;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 slot;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ f32 unk_30[4];
    /* 0x40 */ f32 unk_40[4];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ u8 unk_58[4];
    /* 0x5C */ f32 image;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ u8 unk_64[8];
    /* 0x6C */ f32 frame;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ u8 unk_74[0x28];
    /* 0x9C */ u32 unk_9C;
    /* 0xA0 */ f32 unk_A0;
    /* 0xA4 */ f32 width;
    /* 0xA8 */ u8 unk_A8[4];
    /* 0xAC */ f32 unk_AC;
} ListWidgetBuildView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x8C];
    /* 0x8C */ s32 unk_8C;
    /* 0x90 */ s32 unk_90;
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ s32 unk_98;
} ListWidgetColors;

typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s32 x[4];
    /* 0x30 */ s32 y[4];
    /* 0x40 */ s32 z[4];
} ListWidgetColumns;

typedef struct {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 row;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 rows_left;
    /* 0x14 */ s32 unk_14;
} ListWidgetRefreshView;

typedef struct {
    /* 0x00 */ u8 p[0x10];
    /* 0x10 */ s32 n;
} ListWidgetRowCount;

typedef struct {
    /* 0x00 */ u8 b[0xB4];
} ListWidgetStorage;

typedef struct {
    /* 0x00 */ f32 v[4];
} MapArrowColors;

typedef struct {
    /* 0x00 */ u8 b[0x20];
} MapCalibration;

typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 b;
    /* 0x08 */ s32 c;
    /* 0x0C */ s32 d;
} MapExploredSaveExistsView;

typedef struct {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ u16 flags;
    /* 0x06 */ u16 sprite;
    /* 0x08 */ s16 sub;
    /* 0x0A */ u8 unk_0A[4];
    /* 0x0E */ u16 w;
    /* 0x10 */ s16 label_h;
    /* 0x12 */ s16 label_dx;
    /* 0x14 */ s16 label_dy;
    /* 0x16 */ u8 unk_16[2];
    /* 0x18 */ f32 fx;
    /* 0x1C */ f32 fy;
    /* 0x20 */ f32 ang;
    /* 0x24 */ s32 on;
} MapIcon;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 y0;
    /* 0x08 */ s32 x1;
    /* 0x0C */ s32 y1;
} MapIconRect;

typedef struct {
    /* 0x00 */ s16 label_y;
    /* 0x02 */ s16 y1;
    /* 0x04 */ s16 label_x;
    /* 0x06 */ s16 label_right;
    /* 0x08 */ s16 cx;
    /* 0x0A */ s16 ty;
    /* 0x0C */ s16 padC[2];
    /* 0x10 */ s16 c;
    /* 0x12 */ s16 d;
    /* 0x14 */ s16 pad14[4];
} MapLabelBox;

typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 hud_sprite_texture_index;
} MapSpriteRecord;

typedef struct {
    /* 0x00 */ s32 pad[3];
    /* 0x0C */ void (*fn)(struct Menu19e1ScreenStartImageLoader *);
} Menu19e1ScreenStartImageLoaderVtable;

struct Menu19e1ScreenStartImageLoader {
    /* 0x00 */ s32 pad;
    /* 0x04 */ Menu19e1ScreenStartImageLoaderVtable *vt;
};

typedef struct {
    /* 0x00 */ s32 element_id;
    /* 0x04 */ s32 parent_id;
    /* 0x08 */ s32 type;
    /* 0x0C */ s32 color;
    /* 0x10 */ f32 x;
    /* 0x14 */ f32 y;
    /* 0x18 */ f32 width;
    /* 0x1C */ f32 height;
    /* 0x20 */ s32 align_bits;
    /* 0x24 */ s32 content;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ s32 flags;
} Menu1c3GuiElementSpec;

typedef struct {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ void (*fn)(struct Menu1c4SlideToPreviousImageLoader *);
} Menu1c4SlideToPreviousImageLoaderVtable;

struct Menu1c4SlideToPreviousImageLoader {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ Menu1c4SlideToPreviousImageLoaderVtable *vt;
};

typedef struct {
    /* 0x0000 */ u8 pad0[0x4954];
    /* 0x4954 */ s32 unk_4954;
    /* 0x4958 */ u8 unk_4958[0x238];
    /* 0x4B90 */ u8 unk_4B90[1];
    /* 0x4B91 */ u8 unk_4B91[0x2197];
    /* 0x6D28 */ u8 fX[1];
} MenuDiscTableView;

typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    union {
        u32 bit;
        u32 *list;
    } c;
    s32 mode;
    u8 flag;
    u8 pad[3];
} MenuRowsRefreshUnlockedVidcomic4ForceableView;

typedef struct {
    s32 key;
    s32 unk_04;
    s32 unk_08;
    union {
        u32 bit;
        u32 *list;
    } bits;
    s32 mode;
    u8 unlocked;
    u8 pad[3];
} MenuUnlockRowsRefreshOverrideThranView;

typedef struct {
    /* 0x00 */ void *pad0[3];
    /* 0x0C */ void (*fn)(struct MissionImageLoader *);
} MissionImageLoaderVtable;

struct MissionImageLoader {
    /* 0x00 */ s32 pad0;
    /* 0x04 */ MissionImageLoaderVtable *vtbl;
};

typedef struct {
    /* 0x00 */ char pad[0x18];
    /* 0x18 */ s32 city_id;
} MpCityEntry;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 n;
    /* 0x08 */ MpCityEntry **arr;
} MpCityList;

typedef struct {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ void (*unk_1C)(struct MpDialogWidget *, s32, s32);
    /* 0x20 */ u8 pad20[4];
    /* 0x24 */ void (*unk_24)(struct MpDialogWidget *, void *);
} MpDialogWidgetMethods;

struct MpDialogWidget {
    /* 0x00 */ u8 pad0[0x60];
    /* 0x60 */ MpDialogWidgetMethods *vt;
};

typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ s32 code;
    /* 0x08 */ s32 c;
    /* 0x0C */ s32 d;
} MpDnasScreenUpdateMpDnasStatus;

typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ u16 b;
} MpEntryBootPrefixData;

typedef struct {
    /* 0x000 */ u8 pad0[0x110];
    /* 0x110 */ struct MpDialogWidget *unk_110;
    /* 0x114 */ struct MpDialogWidget *unk_114;
    /* 0x118 */ u8 unk_118[4];
    /* 0x11C */ MpDialogElement *unk_11C;
    /* 0x120 */ u8 unk_120[4];
    /* 0x124 */ MpDialogElement *unk_124;
    /* 0x128 */ MpDialogElement *unk_128;
} MpErrorDialogWidgets;

typedef struct {
    /* 0x000 */ u8 pad0[0x1A4];
    /* 0x1A4 */ s32 pressed;
    /* 0x1A8 */ u8 unk_1A8[0x18];
    /* 0x1C0 */ s32 menu_held;
    /* 0x1C4 */ s32 menu_pressed;
} MpHudPad;

typedef union {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} MpHudUpdateView;

typedef struct {
    /* 0x00 */ u8 pad0[2];
    /* 0x02 */ u16 count;
    /* 0x04 */ u8 unk_04[0xAC];
} MpKeyboardEventBuffer;

typedef struct {
    /* 0x00 */ char pad[0x28];
    /* 0x28 */ s32 city;
    /* 0x2C */ u8 unk_2C;
} MpLobbyPlayerView;

typedef union {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} MpMapDecodeBuffer;

typedef struct {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ u8 *vt;
    /* 0x0C */ u8 unk_0C[0x2F];
    /* 0x3B */ u8 unk_3B;
} MpMapGuiElement;

typedef struct {
    /* 0x000 */ u8 pad[0xC60];
    /* 0xC60 */ s32 unk_C60;
    /* 0xC64 */ s32 unk_C64;
} MpMapMoveSelectionView;

typedef struct {
    /* 0x00 */ u8 pad40[0x40];
    /* 0x40 */ s32 unk_40[8];
    /* 0x60 */ s32 unk_60[8];
    /* 0x80 */ u8 unk_80[0x28];
    /* 0xA8 */ s32 unk_A8[8];
} MpMapScreenUpdateView;

typedef struct {
    /* 0x000 */ u8 pad0[0xC60];
    /* 0xC60 */ s32 unk_C60;
    /* 0xC64 */ s32 unk_C64;
} MpMapSelection;

typedef struct {
    /* 0x00 */ s32 w[14];
} MpMenuNoticeHandlerView;

typedef struct {
    /* 0x00 */ MpMenuNoticeHandlerView in;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
} MpMenuDisconnectView;

typedef struct {
    /* 0x00 */ u8 pad0[0x34];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ u8 unk_3C[0x8];
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
} MpMenuManagerUpdateView;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 options[0x40];
    /* 0x48 */ u8 unk_48[0x40];
    /* 0x88 */ u8 unk_88[0x40];
} MpNetConfig;

typedef struct {
    /* 0x00 */ char s[8];
    /* 0x08 */ s32 id[11];
} MpNetSetupStrings;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 pad[0x84];
    /* 0x88 */ s32 unk_88;
} MpNetSetupUpdateView;

typedef struct {
    /* 0x00 */ s32 state;
    /* 0x04 */ void (*unk_04)(s32);
    /* 0x08 */ s32 unk_08;
} MpOptionRow;

typedef struct {
    /* 0x00 */ s32 element_id;
    /* 0x04 */ u8 unk_04[0x2C];
} MpPauseElement;

typedef struct {
    /* 0x00 */ char pad[0xF0];
    /* 0xF0 */ void (*fn)(void *);
} MpProfilesScreenInputView;

typedef struct {
    /* 0x00 */ char pad[0x60];
    /* 0x60 */ MpProfilesScreenInputView *vt;
} MpProfilesLeaveWithConfirmView;

typedef struct {
    /* 0x00 */ u8 pad0[0x50];
    /* 0x50 */ s32 ring_x;
    /* 0x54 */ s32 ring_y;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ u8 pad5C[0x14];
    /* 0x70 */ u8 st[2];
    /* 0x72 */ u8 unk_72[2];
    /* 0x74 */ s32 sel;
    /* 0x78 */ u8 unk_78[0x18];
} MpQuickSelectDrawRing;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
} MpQuickSelectSlot;

typedef union {
    u8 b[8];
    u32 w[2];
} __attribute__((aligned(16))) MpRadarDecodeBuffer;

typedef struct {
    /* 0x00 */ s32 status;
    /* 0x04 */ void (*func)(void);
    /* 0x08 */ void *stack;
    /* 0x0C */ s32 size;
    /* 0x10 */ void *gp;
    /* 0x14 */ s32 prio;
} MpThreadParams;

typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s32 unk_08;
} MpVramLayoutView;

typedef struct {
    /* 0x00 */ u8 pad0[0x60];
    /* 0x60 */ s32 active;
    /* 0x64 */ u8 flag64;
    /* 0x65 */ u8 unk_65[3];
    /* 0x68 */ s32 mode68;
    /* 0x6C */ u8 flag6C;
} Object;

typedef struct {
    /* 0x00 */ s32 buffer_size;
    /* 0x04 */ s32 cell_buffer;
    /* 0x08 */ s32 parent_id;
    /* 0x0C */ s32 row_count;
    /* 0x10 */ s32 visible_rows;
    /* 0x14 */ s32 column_count;
    /* 0x18 */ f32 text_scale;
    /* 0x1C */ f32 top_y;
    /* 0x20 */ f32 row_spacing;
    /* 0x24 */ f32 column_x[4];
    /* 0x34 */ f32 unk_34[4];
    /* 0x44 */ f32 unk_44[4];
} OptionsListDesc;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 row_count;
    /* 0x10 */ s32 visible_rows;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 unk_50;
} OptionsScreenCreateElementsOptionsListDesc;

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 *unk_14;
    /* 0x18 */ SceneSetHeader *header;
} PacketBufferHeader;

typedef struct {
    /* 0x00 */ u8 pad0[12];
    /* 0x0C */ void (*fn)(struct PauseListMenuExitActionView *);
} SkillPointsScreenStartView;

struct PauseListMenuExitActionView {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ SkillPointsScreenStartView *vt;
};

typedef struct {
    /* 0x00 */ s32 element_id;
    /* 0x04 */ s32 parent_id;
    /* 0x08 */ s32 type;
    /* 0x0C */ s32 colour;
    /* 0x10 */ f32 x;
    /* 0x14 */ f32 y;
    /* 0x18 */ f32 width;
    /* 0x1C */ f32 height;
    /* 0x20 */ s32 align;
    /* 0x24 */ s32 content;
    /* 0x28 */ f32 thickness;
    /* 0x2C */ s32 flags;
} PauseMenuElementDef;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05[3];
    /* 0x08 */ void (*fn)(void);
    /* 0x0C */ s32 sprite;
} PauseMenuRow;

typedef struct {
    /* 0x00 */ s32 mode;
    /* 0x04 */ u8 pad[0x18];
    /* 0x1C */ f32 time;
} PlasmaBeamControl;

struct PlayerRow {
    /* 0x00 */ void *text;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ struct PlayerRow *unk_18;
};

typedef struct {
    /* 0x00 */ s32 value;
    /* 0x04 */ s32 extra;
} PopupQueueEntry;

typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 b;
    /* 0x08 */ s32 c;
    /* 0x0C */ s32 d;
    /* 0x10 */ s32 e;
    /* 0x14 */ s32 f;
    /* 0x18 */ s32 dir;
    /* 0x1C */ f32 alpha;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ f32 g;
    /* 0x28 */ s32 state;
    /* 0x2C */ u8 unk_2C[4];
    /* 0x30 */ f32 x;
    /* 0x34 */ f32 y;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
} PopupUpdateVendorPopupBox;

typedef struct {
    /* 0x00 */ u8 bytes[0x20];
} PulseTieBounds;

typedef struct {
    /* 0x00 */ u8 key;
} ScrambledValueKeyMp;

typedef struct {
    /* 0x0000 */ u8 pad[0x478];
    /* 0x0478 */ s32 item_in_hand;
    /* 0x047C */ u8 unk_47C[0x15C5];
    /* 0x1A41 */ ScrambledValueKeyMp unk_1A41;
    /* 0x1A42 */ u8 unk_1A42[0x10];
    /* 0x1A52 */ ScrambledValueKeyMp unk_1A52[0x10];
    /* 0x1A62 */ ScrambledValueKeyMp unk_1A62[0x10];
    /* 0x1A72 */ u8 unk_1A72[0xAD2];
    /* 0x2544 */ s32 idx;
} QuickSelectHeroMp;

typedef struct {
    /* 0x00 */ u8 pad[0x30];
    /* 0x30 */ f32 m[4][4];
    /* 0x70 */ f32 v[4];
} QuickSelectInitView;

typedef struct {
    /* 0x000 */ Widget3dInitBlockMp unk_00;
    /* 0x03C */ Widget3dInitBlockMp unk_3C;
    /* 0x078 */ Widget3dInitBlockMp unk_78;
    /* 0x0B4 */ u8 bufB4[0x18];
    /* 0x0CC */ u8 unk_CC[4];
    /* 0x0D0 */ TextWidgetInitBlockMp unk_D0;
    /* 0x110 */ SpriteInitBlockMp unk_110;
    /* 0x140 */ Widget3dInitBlockMp unk_140;
    /* 0x17C */ Widget3dInitBlockMp unk_17C;
    /* 0x1B8 */ u8 buf1B8[0x18];
    /* 0x1D0 */ TextWidgetInitBlockMp unk_1D0;
    /* 0x210 */ SpriteInitBlockMp unk_210;
    /* 0x240 */ u8 unk_240[4];
    /* 0x244 */ Widget3dInitBlockMp unk_244;
    /* 0x280 */ Widget3dInitBlockMp unk_280;
    /* 0x2BC */ Widget3dInitBlockMp items[8];
    /* 0x49C */ Widget3dInitBlockMp unk_49C;
    /* 0x4D8 */ Widget3dInitBlockMp unk_4D8;
    /* 0x514 */ Widget3dInitBlockMp unk_514;
    /* 0x550 */ Widget3dInitBlockMp unk_550;
    /* 0x58C */ Widget3dInitBlockMp unk_58C;
    /* 0x5C8 */ SpriteInitBlockMp unk_5C8;
    /* 0x5F8 */ SpriteInitBlockMp unk_5F8;
    /* 0x628 */ Widget3dInitBlockMp unk_628;
    /* 0x664 */ SpriteInitBlockMp rings[8];
    /* 0x7E4 */ f32 *visibility;
    /* 0x7E8 */ TweenInitBlockMp fx7E8;
    /* 0x870 */ TweenInitBlockMp fx870;
    /* 0x8F8 */ TweenInitBlockMp fx8F8;
    /* 0x980 */ TweenInitBlockMp fx980;
    /* 0xA08 */ TweenInitBlockMp fxA08;
    /* 0xA90 */ TweenInitBlockMp fxA90;
    /* 0xB18 */ void *unk_B18;
    /* 0xB1C */ void *unk_B1C;
    /* 0xB20 */ u8 unk_B20[8];
    /* 0xB28 */ s32 unk_B28;
    /* 0xB2C */ s32 unk_B2C;
    /* 0xB30 */ s32 unk_B30;
    /* 0xB34 */ s32 unk_B34;
    /* 0xB38 */ s32 unk_B38;
    /* 0xB3C */ s32 unk_B3C;
    /* 0xB40 */ u8 unk_B40;
    /* 0xB41 */ u8 unk_B41[3];
    /* 0xB44 */ s32 unk_B44;
} QuickSelectMenuBuildMp;

typedef struct {
    /* 0x000 */ u8 pad0[0xFC];
    /* 0x0FC */ u16 counter;
    /* 0x0FE */ u8 unk_FE[2];
    /* 0x100 */ u32 unk_100;
    /* 0x104 */ u32 unk_104;
} QuickSelectMenuBuildUsageRecords;

typedef struct {
    /* 0x00 */ u8 d[0x30];
} SpriteWidgetBlockMp;

typedef struct {
    /* 0x00 */ u8 d[0x3C];
} Widget3dBlockMp;

typedef struct {
    /* 0x00 */ u8 d[0x88];
} TweenBlockMp;

typedef struct {
    /* 0x000 */ u8 limit[0xD0];
    /* 0x0D0 */ u8 ammoIcon[0x40];
    /* 0x110 */ u8 selectedIcon[0x134];
    /* 0x244 */ u8 background[0x3C];
    /* 0x280 */ u8 alphaSource[0x3C];
    /* 0x2BC */ Widget3dBlockMp slotColors[8];
    /* 0x49C */ u8 unk_49C[0x12C];
    /* 0x5C8 */ SpriteWidgetBlockMp unk_5C8;
    /* 0x5F8 */ SpriteWidgetBlockMp unk_5F8;
    /* 0x628 */ u8 prompt[0x3C];
    /* 0x664 */ SpriteWidgetBlockMp slots[8];
    /* 0x7E4 */ u8 unk_7E4[4];
    /* 0x7E8 */ TweenBlockMp hide[6];
    /* 0xB18 */ u8 unk_B18[0x20];
    /* 0xB38 */ s32 hideTimer;
    /* 0xB3C */ s32 hidden;
    /* 0xB40 */ u8 selectionMode;
    /* 0xB41 */ u8 unk_B41[3];
    /* 0xB44 */ s32 selected;
} QuickSelectPanelMp;

typedef struct {
    /* 0x00 */ u8 pad0[0x50];
    /* 0x50 */ s32 x;
    /* 0x54 */ s32 y;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ u8 pad5C[0x14];
    /* 0x70 */ u8 fade[2];
    /* 0x72 */ u8 unk_72[2];
    /* 0x74 */ s32 sel;
} QuickSelectRingDrawQuickSelectRing;

typedef struct {
    u8 pad[0x58];
    s32 w;
    s32 h;
    union {
        s32 flags;
        u8 c;
    } u;
} QuickSelectRingDrawView;

typedef struct {
    /* 0x00 */ u8 pad0[0x64];
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ u8 unk_68[4];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ u8 st[4];
    /* 0x74 */ s32 sel;
    /* 0x78 */ s32 timer;
    /* 0x7C */ s32 unk_7C;
} QuickSelectRingUpdateQuickSelectRing;

typedef struct {
    /* 0x00 */ u8 pad0[0xF0];
    /* 0xF0 */ u16 counter;
    /* 0xF2 */ u8 unk_F2[2];
    /* 0xF4 */ u32 unk_F4;
    /* 0xF8 */ u32 unk_F8;
} QuickSelectRingUpdateView;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0x14];
    /* 0x18 */ s32 mp_weapon_index;
} QuickSelectSlotMp;

typedef struct {
    /* 0x00 */ u8 pad0[0xF0];
    /* 0xF0 */ u16 counter;
    /* 0xF2 */ u8 unk_F2[2];
    /* 0xF4 */ u32 unk_F4;
    /* 0xF8 */ u32 unk_F8;
} QuickSelectUseStats;

typedef struct {
    /* 0x00 */ u8 r;
    /* 0x01 */ u8 g;
    /* 0x02 */ u8 b;
    /* 0x03 */ u8 a;
} __attribute__((aligned(4))) RGBA;

typedef struct {
    /* 0x00 */ vu0_v4 r[3];
} RadarAngleMatrix;

typedef struct {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ unsigned long fl30;
    /* 0x38 */ u8 unk_38[0x60];
    /* 0x98 */ s32 unk_98;
} RadarBlipMoby;

typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s32 (*fn8)(void *);
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ s32 (*fn10)(void *);
} RadarClassVtable;

typedef union {
    vu0_v4 v;
    s32 w[4];
} RadarColorQuad;

typedef struct {
    /* 0x00 */ s32 c[4];
    /* 0x10 */ f32 x;
    /* 0x14 */ f32 y;
} RadarDialSprite;

typedef struct {
    /* 0x000 */ u8 unk_00[0x60];
    /* 0x060 */ RadarBlipMoby *moby;
    /* 0x064 */ u8 unk_64[0xFC];
    /* 0x160 */ RadarClassVtable *vt[16];
    /* 0x1A0 */ u8 unk_1A0[0x100];
    /* 0x2A0 */ RadarBlipMoby *head[16];
} RadarEnemyPools;

typedef struct {
    /* 0x00 */ u8 pad[0x60];
    /* 0x60 */ void **methods;
} RecentWidget;

typedef struct {
    /* 0x00 */ u8 n[0x30];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 state;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ f32 angle;
    /* 0x54 */ u8 unk_54[0xC];
    /* 0x60 */ u8 unk_60;
} ResultsPanelFloatView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 state;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ f32 angle;
    /* 0x54 */ u8 unk_54[0xC];
    /* 0x60 */ u8 unk_60;
} ResultsScreenPanel;

typedef struct {
    /* 0x000 */ u8 p[0xD4];
    /* 0x0D4 */ u8 *a;
    /* 0x0D8 */ u8 pad[0x94];
    /* 0x16C */ u8 *b;
} RiftSprayTextureTable;

typedef struct {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 size;
    /* 0x3C */ f32 target;
} RingBlockerDrawVarsUs;

typedef struct {
    /* 0x00 */ u8 pad0[0x7C];
    /* 0x7C */ s16 bangles;
    /* 0x7E */ u8 unk_7E[0x72];
    /* 0xF0 */ f32 angle;
} RingCoverSegmentMobyUs;

typedef struct {
    RingCoverSegmentMobyUs *p[4];
    union {
        s32 w10[4];
        struct {
            f32 f10;
            f32 f14;
            f32 f18;
            f32 f1C;
        } f;
    } u;
} RingCoverUpdateView;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
} RingGameUpdateView;

typedef struct {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ s32 kind;
    /* 0x28 */ u8 unk_28[0x18];
    /* 0x40 */ f32 size;
} RingProjectileParticleVarsUs;

typedef struct {
    /* 0x00 */ vu0_v4 end;
    /* 0x10 */ vu0_v4 start;
    /* 0x20 */ f32 speed;
    /* 0x24 */ s32 kind;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ void *moby;
    /* 0x30 */ s32 joint;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
} RingProjectileSpawnVars;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 pad20[0x4];
    /* 0x24 */ u8 *pclass;
    /* 0x28 */ u8 unk_28[0x4];
    /* 0x2C */ f32 scale;
    /* 0x30 */ u8 update_dist;
    /* 0x31 */ u8 in_view;
    /* 0x32 */ u16 draw_dist;
    /* 0x34 */ u16 mode_flags;
    /* 0x36 */ u8 unk_36[0x32];
    /* 0x68 */ RingProjectileSpawnVars *state;
    /* 0x6C */ u8 unk_6C[0x2C];
    /* 0x98 */ s32 collision;
    /* 0x9C */ u8 unk_9C[0x1C];
    /* 0xB8 */ void *owner;
} RingProjectileSpawnMoby;

typedef struct {
    /* 0x00 */ u8 *moby;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ u16 unk_0A;
    /* 0x0C */ s32 pad0C;
    /* 0x10 */ f32 unk_10[3];
} RingShotParticleSourceUs;

typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 angle;
    /* 0x08 */ s32 state;
} RingTurnState;

typedef struct {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ SceneActorClass *unk_24;
    /* 0x28 */ u8 unk_28[0xA];
    /* 0x32 */ u16 unk_32;
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[2];
    /* 0x38 */ long light;
    /* 0x40 */ u8 unk_40[2];
    /* 0x42 */ u8 unk_42;
    /* 0x43 */ u8 unk_43;
    /* 0x44 */ u8 unk_44[0x1E];
    /* 0x62 */ u8 unk_62;
    /* 0x63 */ u8 unk_63;
    /* 0x64 */ u8 unk_64[4];
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ u8 unk_6C[0x2C];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 unk_9C[0xE];
    /* 0xAA */ s16 unk_AA;
    /* 0xAC */ u8 unk_AC[8];
    /* 0xB4 */ s16 unk_B4;
} SceneActorMobyMp;

typedef struct {
    /* 0x00 */ s32 off;
    /* 0x04 */ s32 sz;
} SceneChunkEntry;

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
    /* 0x2C */ s32 unk_2C;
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
} SceneChunkHeader;

typedef struct {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ SceneChunkHeader *unk_18;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 pad20[0x28];
    /* 0x48 */ u8 *heap_end;
    /* 0x4C */ u8 unk_4C[0x18];
    /* 0x64 */ u8 *heap_end2;
    /* 0x68 */ u8 *heap_end3;
    /* 0x6C */ u8 unk_6C[4];
    /* 0x70 */ u8 *unk_70;
    /* 0x74 */ u8 unk_74[4];
    /* 0x78 */ s32 model;
} SceneMemoryRegions;

typedef struct {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ u8 timer;
    /* 0x0D */ u8 p1[0x3B];
    /* 0x48 */ s32 q[1];
} SceneMobyClass;

typedef struct {
    /* 0x00 */ s32 off;
    /* 0x04 */ s32 oclass;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ u8 remap[0x10];
} SceneMobyClassEntry;

typedef union {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} ScrambleBufferMp;

typedef struct {
    /* 0x00 */ vu0_v4 a;
    /* 0x10 */ vu0_v4 b;
} Scratch;

typedef struct {
    /* 0x00 */ s32 oclass;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
} ScreenChunkLoadSceneMobySpawn;

typedef struct {
    /* 0x00 */ s32 off;
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ u16 unk_06;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
} ScreenChunkLoadSceneTextureEntry;

typedef struct {
    /* 0x0000 */ u8 pad[0x2E0];
    /* 0x02E0 */ s32 unk_2E0;
    /* 0x02E4 */ s32 unk_2E4;
    /* 0x02E8 */ f32 unk_2E8;
    /* 0x02EC */ u8 unk_2EC[0x22D4];
    /* 0x25C0 */ s32 unk_25C0;
} ScreenChunkLoadView;

typedef struct {
    u8 unk_00[4];
    union {
        u8 b;
        u16 h;
    } help;
    u8 unk_06[0x1A];
} Settings;

typedef union {
    vu0_q q;
    f32 position[4];
} ShapeQuadWord;

typedef struct {
    /* 0x00 */ s32 player;
    /* 0x04 */ u8 localIndex;
    /* 0x05 */ u8 flags;
    /* 0x06 */ u8 state;
    /* 0x07 */ char pad[0x11];
} StagingPlayerData;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 frames_left;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 flag;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30[7];
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 unk_50[5];
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ s32 cuboid_index;
    /* 0x70 */ s32 cuboid_index2;
    /* 0x74 */ s32 track;
    /* 0x78 */ s32 track2;
    /* 0x7C */ s32 track3;
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ s32 unk_84;
} StarportCountdownVars;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 collision;
    /* 0x14 */ u8 pad14[0x30];
    /* 0x44 */ u16 unk_44;
} StarportMobyClass;

struct StarportMoby {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_q pos;
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 unk_21[3];
    /* 0x24 */ StarportMobyClass *pclass;
    /* 0x28 */ u8 unk_28[8];
    /* 0x30 */ u8 update_dist;
    /* 0x31 */ u8 in_view;
    /* 0x32 */ u8 unk_32[2];
    /* 0x34 */ u16 mode_flags;
    /* 0x36 */ u8 unk_36[0x2E];
    /* 0x64 */ void (*update)(struct StarportMoby *);
    /* 0x68 */ u8 *pvar;
    /* 0x6C */ u8 unk_6C[0x29];
    /* 0x95 */ u8 behavior;
    /* 0x96 */ u8 unk_96[2];
    /* 0x98 */ s32 collision;
    /* 0x9C */ u8 unk_9C[0xE];
    /* 0xAA */ s16 oclass;
    /* 0xAC */ u8 unk_AC[0x44];
    /* 0xF0 */ vu0_q rot;
};

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 pad4;
    /* 0x08 */ s32 pad8;
    /* 0x0C */ u32 *list;
    /* 0x10 */ u32 type;
    /* 0x14 */ u8 flag;
    /* 0x15 */ u8 unk_15[3];
} StarshipUnlockStateRow;

typedef struct {
    /* 0x00 */ void *text;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 team;
    /* 0x14 */ struct PlayerRow *unk_14;
} TeamRow;

typedef struct {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ u8 *table;
} TextMemory;

typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ u8 unk_04[0x44];
    /* 0x48 */ s32 listMode;
    /* 0x4C */ s32 firstRow;
    /* 0x50 */ u8 *rowText;
    /* 0x54 */ s32 visibleRows;
    /* 0x58 */ s32 rowCount;
    /* 0x5C */ s32 scroll;
    /* 0x60 */ s32 selection;
    /* 0x64 */ s32 rowOffset;
    /* 0x68 */ u8 unk_68[8];
} TipsChoice;

typedef struct {
    /* 0x000 */ s32 type;
    /* 0x004 */ u8 unk_04[0x34];
    /* 0x038 */ s32 x;
    /* 0x03C */ s32 y;
    /* 0x040 */ f32 width;
    /* 0x044 */ f32 height;
    /* 0x048 */ s32 pageId;
    /* 0x04C */ s32 itemCount;
    /* 0x050 */ void *items[0x60];
} TipsPage;

typedef struct {
    /* 0x00 */ u8 pad[4];
    /* 0x04 */ u8 unk_04;
} TravelScreenExitFlag;

typedef struct {
    /* 0x00 */ s32 mode;
    /* 0x04 */ u8 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ f32 e0[4] __attribute__((aligned(16)));
    /* 0x20 */ f32 f0[4];
    /* 0x30 */ u8 unk_30;
} TravelScreenState;

typedef struct {
    /* 0x00 */ f32 a[3];
    /* 0x0C */ f32 b[3];
} TweenTangentPairMp;

struct WeaponMenuStartView {
    /* 0x00 */ s32 pad;
    /* 0x04 */ WeaponMenuStartObjVt *vt;
};

struct WeaponMenuStartObjVt {
    /* 0x00 */ s32 pad[3];
    /* 0x0C */ void (*fn)(struct WeaponMenuStartView *);
};

typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 height;
    /* 0x20 */ f32 shadow_dx;
    /* 0x24 */ f32 shadow_dy;
} WidgetPlacement;

typedef struct {
    /* 0x00 */ char unk_00[0x30];
    /* 0x30 */ float unk_30;
    /* 0x34 */ float unk_34;
    /* 0x38 */ float unk_38;
    /* 0x3C */ char unk_3C[4];
    /* 0x40 */ float unk_40;
    /* 0x44 */ char unk_44[0x3C];
    /* 0x80 */ char blk80[0x0C];
    /* 0x8C */ float unk_8C;
    /* 0x90 */ float unk_90;
    /* 0x94 */ float unk_94;
    /* 0x98 */ float unk_98;
    /* 0x9C */ float unk_9C;
} WorldToScreenLocals;

struct DetailScreenFrameAndContentCreateView;
struct WeaponMenuStartObjVt;

typedef struct {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ void *unk_14;
    /* 0x18 */ u8 unk_18[0x4];
    /* 0x1C */ void *unk_1C;
    /* 0x20 */ void *unk_20;
    /* 0x24 */ void *unk_24;
    /* 0x28 */ void *unk_28;
    /* 0x2C */ u8 unk_2C[0x4];
    /* 0x30 */ void *unk_30;
    /* 0x34 */ void *unk_34;
    /* 0x38 */ void *unk_38;
    /* 0x3C */ u8 unk_3C[0x4];
    /* 0x40 */ void *unk_40;
    /* 0x44 */ u8 unk_44[0x30];
    /* 0x74 */ void *unk_74;
    /* 0x78 */ void *unk_78;
    /* 0x7C */ u8 unk_7C[0x4];
    /* 0x80 */ void *unk_80;
    /* 0x84 */ void *unk_84;
    /* 0x88 */ void *unk_88;
    /* 0x8C */ void *unk_8C;
    /* 0x90 */ void *unk_90;
    /* 0x94 */ void *unk_94;
    /* 0x98 */ u8 unk_98[0x4];
    /* 0x9C */ void *unk_9C;
    /* 0xA0 */ void *unk_A0;
    /* 0xA4 */ u8 unk_A4[0x40];
    /* 0xE4 */ void *unk_E4;
} CityWidgetMethodsView;

typedef struct {
    /* 0x000 */ u8 unk_00[0x180];
    /* 0x180 */ s32 unk_180;
    /* 0x184 */ u8 unk_184[0x100];
    /* 0x284 */ s32 unk_284;
} DataView2View2View2View2;

typedef struct {
    /* 0x00 */ s32 pad[3];
    /* 0x0C */ void (*fn)(struct DetailScreenFrameAndContentCreateView *);
} GuiLayoutChildView;

struct DetailScreenFrameAndContentCreateView {
    /* 0x00 */ s32 pad;
    /* 0x04 */ GuiLayoutChildView *vt;
};

typedef struct {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s16 unk_04;
} FightHudCreateData;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ u32 unk_14;
    /* 0x18 */ u32 unk_18;
    /* 0x1C */ u32 unk_1C;
    /* 0x20 */ unsigned long unk_20;
    /* 0x28 */ u32 unk_28;
    /* 0x2C */ u32 unk_2C;
} FrontDmaCursorData;

typedef struct {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 unk_04;
} FrontGuiInitGlobalManager;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0xC];
} FrontendRunBootTextEntry;

typedef struct {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 unk_04;
} GuiInitManager;

typedef struct {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ f32 angle;
} HitCounterUpdateCamera;

typedef struct {
    /* 0x00 */ u8 unk_00[0x68];
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ u8 unk_6C[0x84];
} HoloShieldUpdateDataEntry;

typedef struct {
    /* 0x00 */ u8 unk_00[0x6C];
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ u8 unk_70[0x80];
} HoloShieldUpdateDataEntry2;

typedef struct {
    /* 0x00 */ u8 unk_00[0x1A];
    /* 0x1A */ u16 oclass;
} HoloShieldUpdateHit;

typedef struct {
    /* 0x00 */ u8 unk_00[0x5C];
    /* 0x5C */ u8 *unk_5C;
} HoloUnfoldSparksTextures;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} HoloVarsMoby;

typedef struct {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ s32 unk_18;
} ImageLoaderViewVt4;

typedef struct {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ s32 team;
} MpCityInputInvite;

typedef struct {
    /* 0x0000 */ u8 unk_00[0x8764];
    /* 0x8764 */ s32 unk_8764;
} MpCityOpenPage;

typedef struct {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ u16 unk_04;
} MpEntryArgBuf;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 unk_10;
} MpLobbyContextBrowser;

typedef struct {
    /* 0x00 */ u8 unk_00[0x38];
    /* 0x38 */ s32 *unk_38;
    /* 0x3C */ u8 unk_3C[0x10];
    /* 0x4C */ s32 *unk_4C;
} MpLobbyContextData;

typedef struct {
    /* 0x00 */ u8 unk_00[0x60];
    /* 0x60 */ void *unk_60;
} MpMainMenuInputItemView;

typedef struct {
    /* 0x000 */ u8 unk_00[0x1C4];
    /* 0x1C4 */ u32 buttons;
} MpMapRatchetUnk2534;

typedef struct {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ s32 unk_24;
} MpMenuNoticeHandlerData;

typedef struct {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ u8 unk_34;
} MpNewsChatReplyMpLobbyContextClan;

typedef struct {
    /* 0x00 */ u8 unk_00[0x4C];
    /* 0x4C */ s16 unk_4C;
    /* 0x4E */ u8 unk_4E[0x2];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ s16 unk_54;
} OwnerState;

typedef struct {
    /* 0x000 */ u8 unk_00[0x1A0];
    /* 0x1A0 */ s32 held;
    /* 0x1A4 */ u8 unk_1A4[0x20];
    /* 0x1C4 */ s32 pressed;
} PadPlayerData;

typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ u8 *unk_20;
    /* 0x24 */ u8 unk_24[0xCC];
    /* 0xF0 */ f32 unk_F0;
} RingCoverUpdateVars;

typedef struct {
    /* 0x00 */ u8 unk_00[0xF0];
    /* 0xF0 */ f32 rotation_x;
} RingCoverUpdateVarsUnk20;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 collision;
} RingProjectileSpawnMobyUnk24;

typedef struct {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ f32 unk_24;
} SceneMobyUnk24;

typedef struct {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 unk_04;
} ScreenChunkLoadData;

typedef struct {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ void *moby;
} StarportMobyPvar;

#endif
