#ifndef STRUCTS_SAVE_TYPES_H
#define STRUCTS_SAVE_TYPES_H

/* Types that several save files use. */

#include "common.h"
#include "structs/globals_save.h"
#include "vu0.h"

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 *unk_08;
} GadgetReadRequest;

typedef struct {
    /* 0x0000 */ u8 d[0xC800];
} GadgetSlotBuffer;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
} GadgetTocEntry;

typedef struct {
    u32 unk_00:5;
    u32 f5:1;
    u32 b6:7;
    u32 f13:1;
    u32 rest:18;
} SaveCardAnswerBits;

typedef struct {
    /* 0x000 */ u8 unk_00[8];
    /* 0x008 */ s32 unk_08;
    /* 0x00C */ u8 p1[4];
    /* 0x010 */ s32 unk_10;
    /* 0x014 */ u8 p2[0x148];
    /* 0x15C */ s32 unk_15C;
    /* 0x160 */ u8 p3[4];
    /* 0x164 */ s32 unk_164;
    /* 0x168 */ u8 p4[4];
    /* 0x16C */ s32 unk_16C;
    /* 0x170 */ u8 unk_170[0xC];
    /* 0x17C */ s32 unk_17C;
} SaveCardStatusView;

typedef struct {
    /* 0x00 */ u8 b[8];
} SaveClockStamp;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ void *vt;
} SaveGuiObject;

typedef struct {
    u32 unk_00:11;
    u32 f11:1;
    u32 rest:20;
} SaveScreenSearchFlagBits;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
} SifDmaData;

typedef struct {
    u32 unk_00:1, b1:1, b2:1, b3:1, b4:1, b5:1, b6:1, b7:1, b8:1, b9:1, b10:1, rest:21;
} CardDialogFlagBits;

typedef struct {
    /* 0x00 */ u8 *unk_00;
    /* 0x04 */ s32 copy_size;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
} FillSaveSlotInfoSaveSection;

typedef struct {
    s32 unk_00;
    u8 unk_04[0x20];
    struct {
        s32 f24;
        u8 p28[0x9C];
    } c[1];
} FillSaveSlotInfoView;

typedef struct {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ f32 scale;
} HoloShieldMobyClass;

typedef struct {
    /* 0x00 */ vu0_q dir_pos;
    /* 0x10 */ f32 angle;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ f32 width;
    /* 0x1C */ f32 height;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ s16 life;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ f32 size;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34[0x20];
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ void *owner;
    /* 0x5C */ s32 x5c;
    /* 0x60 */ s32 curve;
    /* 0x64 */ s32 unk_64;
} HoloShieldSpawnVars;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_q pos;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[2];
    /* 0x23 */ u8 alpha;
    /* 0x24 */ HoloShieldMobyClass *cls;
    /* 0x28 */ u8 unk_28[4];
    /* 0x2C */ f32 scale;
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 pad31;
    /* 0x32 */ s16 unk_32;
    /* 0x34 */ u16 flags;
    /* 0x36 */ u8 unk_36[0x32];
    /* 0x68 */ HoloShieldSpawnVars *state;
    /* 0x6C */ u8 unk_6C[0x2C];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 unk_9C[0x24];
    /* 0xC0 */ vu0_q rows[4];
} HoloShieldMoby;

typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ s32 size;
    /* 0x08 */ u8 d[0x40];
} MemcardL39UpdateMemcardRecord;

typedef struct {
    /* 0x000 */ u8 unk_00[0x14C];
    /* 0x14C */ s32 unk_14C;
} MemcardRestoreDataView;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ char pad[0x11];
} MpStagingRequestSlotChangeStagingPlayerData;

typedef struct {
    /* 0x00 */ void (*fn)();
    /* 0x04 */ s32 pad;
} NewGameKeepProgressView;

typedef struct {
    u32 unk_00:1, b1:1, b2:1, b3:1, b4:1, b5:1, b6:1, b7:1, b8:1, b9:1, b10:1, b11:1, b12:1, b13:1, b14:1, rest:17;
} SaveCardFlagBits;

typedef struct {
    /* 0x000 */ u8 unk_00[0x148];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ u8 unk_14C[0x10];
    /* 0x15C */ s32 unk_15C;
    /* 0x160 */ u8 unk_160[4];
    /* 0x164 */ s32 unk_164;
    /* 0x168 */ s32 unk_168;
    /* 0x16C */ u8 unk_16C[8];
    /* 0x174 */ s32 unk_174;
    /* 0x178 */ u8 unk_178[4];
    /* 0x17C */ s32 unk_17C;
} SaveCardQueueWriteView;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 bolts;
    /* 0x08 */ s32 count;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ SaveClockStamp unk_10;
    /* 0x18 */ s32 unk_18;
} SaveSlotSummary;

typedef struct {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ SaveSlotSummary e[11];
    /* 0x164 */ u8 p1[0x18];
    /* 0x17C */ s32 unk_17C;
} SaveCardSummaryView;

typedef struct {
    /* 0x00 */ char pad0[8];
    /* 0x08 */ s32 unk_08;
} SaveCardTypeView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ struct MemoryCardStateSlots e[4];
} SaveDataBuildMemcardSaveHeaders;

typedef struct {
    /* 0x00 */ int first;
    /* 0x04 */ int second;
    /* 0x08 */ int third;
    /* 0x0C */ int fourth;
    /* 0x10 */ char stamp[8];
    /* 0x18 */ int invalid;
} SaveInfoEntry;

typedef struct {
    /* 0x00 */ char header[0x30];
    /* 0x30 */ SaveInfoEntry entries[4];
} SaveInfoSlot;

typedef struct {
    /* 0x00 */ s32 a[7];
} SaveScreenBuildRowsView;

typedef struct {
    u32 unk_00:1, b1:1, b2:1, b3:1, b4:1, b5:1, b6:1, b7:1, b8:1, b9:1, b10:1, rest:21;
} SaveScreenFlagBits;

typedef struct {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 score;
    /* 0x08 */ s32 count;
    /* 0x0C */ s32 time;
    /* 0x10 */ u8 pad10[5];
    /* 0x15 */ u8 b[3];
    /* 0x18 */ u8 unk_18[4];
} SaveScreenRefreshSlotsSaveSlotSummary;

typedef struct {
    /* 0x00 */ u8 on;
    /* 0x01 */ u8 pad[7];
} SaveSlotActionsAssignView;

typedef struct {
    /* 0x00 */ u8 pad0[0x30];
    /* 0x30 */ SaveScreenRefreshSlotsSaveSlotSummary slots[4];
} SaveSlotListRecord;

typedef struct {
    /* 0x00 */ s32 w;
    /* 0x04 */ s32 h;
    /* 0x08 */ s32 x;
    /* 0x0C */ s32 y;
} ScreenLayout;

typedef struct {
    /* 0x00 */ u8 pad[0x18];
    /* 0x18 */ u8 a;
    /* 0x19 */ u8 b;
    /* 0x1A */ u16 oclass;
    /* 0x1C */ s32 d[5];
} SlotMachineBlastDamage;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 scale;
    /* 0x14 */ u8 unk_14[0x1b];
    /* 0x2F */ u8 b47;
} TargetDamageRecord;

typedef struct {
    /* 0x000 */ u8 pad0[0xC8];
    /* 0x0C8 */ f32 unk_C8;
    /* 0x0CC */ u8 unk_CC[0x38];
    /* 0x104 */ s32 stop;
    /* 0x108 */ u8 unk_108[0x658];
    /* 0x760 */ s32 a[4];
    /* 0x770 */ s32 b[4];
    /* 0x780 */ s32 c[4];
} TransportArriveStops;

typedef struct {
    /* 0x000 */ u8 unk_00[8];
    /* 0x008 */ s32 unk_08;
    /* 0x00C */ s32 unk_0C;
    /* 0x010 */ s32 unk_10;
    /* 0x014 */ s32 unk_14;
    /* 0x018 */ s16 unk_18;
    /* 0x01A */ u8 unk_1A[0x142];
    /* 0x15C */ s32 unk_15C;
    /* 0x160 */ u8 unk_160[4];
    /* 0x164 */ s32 unk_164;
    /* 0x168 */ s32 unk_168;
} BootMemoryCardState;

typedef struct {
    /* 0x00 */ u8 unk_00[0x68];
    /* 0x68 */ f32 angle;
    /* 0x6C */ u8 unk_6C[0x14];
} SlotMachineUpdatePvarEntry;

#endif
