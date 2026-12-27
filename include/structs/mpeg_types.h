#ifndef STRUCTS_MPEG_TYPES_H
#define STRUCTS_MPEG_TYPES_H

/* Types that several mpeg files use. */

#include "common.h"

typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ s32 pad4;
    /* 0x08 */ long unk_08;
    /* 0x10 */ long unk_10;
} MpegCallbackEvent;

typedef struct {
    /* 0x000 */ u8 pad[0x154];
    /* 0x154 */ s32 unk_154;
    /* 0x158 */ s32 unk_158;
    /* 0x15C */ s32 unk_15C;
} MpegDisplayExtension;

typedef struct {
    /* 0x000 */ u8 pad0[0x14C];
    /* 0x14C */ s32 unk_14C;
    /* 0x150 */ u8 unk_150[0x34];
    /* 0x184 */ s32 unk_184;
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ u8 unk_18C[0x8];
    /* 0x194 */ s32 unk_194;
    /* 0x198 */ u8 unk_198[0x4];
    /* 0x19C */ s32 hoff[3];
    /* 0x1A8 */ s32 voff[3];
} MpegDisplayOffsets;

typedef struct {
    /* 0x000 */ u8 pad[0x878];
    /* 0x878 */ s32 aborted;
} MpegExtensionState;

typedef struct {
    /* 0x00 */ void (*f[11])(MpegExtensionState *);
} MpegExtensionHandlers;

typedef struct {
    /* 0x00 */ long a;
    /* 0x08 */ long b;
    /* 0x10 */ long flags;
} MpegFieldTime;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ MpegFieldTime ts[2];
} MpegFieldOutput;

typedef struct {
    /* 0x000 */ u8 pad0[8];
    /* 0x008 */ int unk_08;
    /* 0x00C */ u8 unk_0C[0x80];
    /* 0x08C */ int unk_8C;
    /* 0x090 */ long unk_90;
    /* 0x098 */ int unk_98;
    /* 0x09C */ int counter;
    /* 0x0A0 */ long field_count;
    /* 0x0A8 */ u8 unk_A8[0x18];
    /* 0x0C0 */ int unk_C0;
    /* 0x0C4 */ int unk_C4;
    /* 0x0C8 */ int unk_C8;
    /* 0x0CC */ int unk_CC;
    /* 0x0D0 */ int unk_D0;
    /* 0x0D4 */ int unk_D4;
    /* 0x0D8 */ int unk_D8;
    /* 0x0DC */ u8 unk_DC[0x4];
    /* 0x0E0 */ int unk_E0;
    /* 0x0E4 */ int unk_E4;
    /* 0x0E8 */ u8 unk_E8[0x8];
    /* 0x0F0 */ int unk_F0;
    /* 0x0F4 */ int unk_F4;
    /* 0x0F8 */ int unk_F8;
    /* 0x0FC */ u8 unk_FC[0x4];
    /* 0x100 */ long unk_100;
    /* 0x108 */ int unk_108;
    /* 0x10C */ u8 unk_10C[0x1C];
    /* 0x128 */ int unk_128;
    /* 0x12C */ u8 unk_12C[0x58];
    /* 0x184 */ int unk_184;
    /* 0x188 */ u8 unk_188[0x6AC];
    /* 0x834 */ int unk_834;
    /* 0x838 */ u8 unk_838[0x30];
    /* 0x868 */ MpegFieldOutput *unk_868;
} MpegFieldState;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 pad14[0x54];
} MpegFrameBuffer;

typedef struct {
    /* 0x000 */ u8 pad0[0x10C];
    /* 0x10C */ u32 unk_10C;
    /* 0x110 */ u32 unk_110;
    /* 0x114 */ u32 unk_114;
    /* 0x118 */ s32 unk_118[3];
    /* 0x124 */ s32 unk_124;
    /* 0x128 */ u8 unk_128[0xC];
    /* 0x134 */ s32 unk_134;
    /* 0x138 */ s32 unk_138;
    /* 0x13C */ s32 unk_13C;
    /* 0x140 */ s32 unk_140;
    /* 0x144 */ u8 unk_144[0x8];
    /* 0x14C */ s32 unk_14C;
    /* 0x150 */ s32 unk_150;
    /* 0x154 */ s32 unk_154;
    /* 0x158 */ u8 unk_158[0x2C];
    /* 0x184 */ s32 unk_184;
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ s32 unk_18C;
    /* 0x190 */ u8 unk_190[0x8];
    /* 0x198 */ s32 unk_198;
    /* 0x19C */ u8 unk_19C[0x5C];
    /* 0x1F8 */ MpegFrameBuffer fb[9];
    /* 0x5A0 */ u8 unk_5A0[0x2B8];
    /* 0x858 */ s32 unk_858;
    /* 0x85C */ u8 unk_85C[0x20];
    /* 0x87C */ s32 unk_87C;
} MpegSequence;

typedef struct {
    /* 0x00 */ s32 w;
    /* 0x04 */ s32 h;
    /* 0x08 */ u8 pad8[0x38];
    /* 0x40 */ MpegSequence *q;
} MpegHandle;

typedef struct {
    /* 0x000 */ u8 pad0[0x160];
    /* 0x160 */ s32 unk_160;
    /* 0x164 */ u8 unk_164[0x6D4];
    /* 0x838 */ long unk_838;
    /* 0x840 */ long unk_840;
    /* 0x848 */ u8 unk_848[0x20];
    /* 0x868 */ s32 unk_868;
    /* 0x86C */ u8 unk_86C[0xC];
    /* 0x878 */ s32 unk_878;
} MpegHeaderState;

typedef struct {
    /* 0x000 */ s32 unk_00;
    /* 0x004 */ s32 unk_04;
    /* 0x008 */ u8 pad08[0x20];
    /* 0x028 */ void (*cbA[4])(void *);
    /* 0x038 */ void (*cbB[4])(void *);
    /* 0x048 */ u8 a[4][0x1C];
    /* 0x0B8 */ u8 b[4][0x1C];
    /* 0x128 */ s32 unk_128;
    /* 0x12C */ s32 unk_12C;
    /* 0x130 */ s32 unk_130;
    /* 0x134 */ s32 unk_134;
    /* 0x138 */ s32 unk_138;
    /* 0x13C */ s32 unk_13C;
} MpegMacroblock;

typedef struct {
    /* 0x00 */ u64 buf;
    /* 0x08 */ u64 pos;
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ u8 *ptr;
    /* 0x18 */ s32 bits;
    /* 0x1C */ u8 *start;
    /* 0x20 */ u8 *end;
} MpegPackBits;

typedef struct {
    /* 0x00 */ u32 ext;
    /* 0x04 */ u32 scr;
    /* 0x08 */ u32 scr_hi;
    /* 0x0C */ u32 sys;
} MpegPackHeader;

typedef struct {
    /* 0x00 */ u8 pad[0x28];
    /* 0x28 */ s32 unk_28;
} MpegReference;

typedef struct {
    /* 0x000 */ u8 pad[0x130];
    /* 0x130 */ s32 unk_130;
    /* 0x134 */ u8 unk_134[0x50];
    /* 0x184 */ s32 state;
    /* 0x188 */ u8 unk_188[0x48];
    /* 0x1D0 */ MpegReference *picture;
    /* 0x1D4 */ u8 unk_1D4[0xC];
    /* 0x1E0 */ MpegReference *picture2;
    /* 0x1E4 */ u8 unk_1E4[0xC];
    /* 0x1F0 */ MpegReference *picture3;
} MpegPictureDecoder;

typedef struct {
    /* 0x000 */ u8 pad0[0x160];
    /* 0x160 */ s32 unk_160;
    /* 0x164 */ s32 unk_164;
    /* 0x168 */ s32 unk_168;
    /* 0x16C */ s32 unk_16C;
    /* 0x170 */ s32 unk_170;
    /* 0x174 */ u8 unk_174[0x48];
    /* 0x1BC */ s32 unk_1BC;
    /* 0x1C0 */ u8 unk_1C0[0x69C];
    /* 0x85C */ s32 unk_85C;
    /* 0x860 */ s32 unk_860;
    /* 0x864 */ s32 unk_864;
} MpegPictureHeader;

typedef struct {
    /* 0x000 */ u8 pad[0x184];
    /* 0x184 */ s32 unk_184;
} MpegPictureMode;

typedef struct {
    /* 0x000 */ s32 unk_00;
    /* 0x004 */ s32 unk_04;
    /* 0x008 */ s32 unk_08;
    /* 0x00C */ u8 unk_0C[0x8C];
    /* 0x098 */ s32 unk_98;
    /* 0x09C */ u8 unk_9C[0x24];
    /* 0x0C0 */ s32 unk_C0;
    /* 0x0C4 */ u8 unk_C4[0x64];
    /* 0x128 */ s32 unk_128;
    /* 0x12C */ u8 unk_12C[0x72C];
    /* 0x858 */ s32 unk_858;
    /* 0x85C */ u8 unk_85C[0x1C];
    /* 0x878 */ s32 unk_878;
} MpegPlayback;

typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[0x34];
    /* 0x40 */ MpegPlayback *unk_40;
} MpegPlaybackHandle;

typedef struct {
    /* 0x00 */ u8 pad[0x40];
    /* 0x40 */ MpegPictureMode *unk_40;
} MpegProcessHandle;

typedef struct {
    /* 0x000 */ u8 pad0[0x828];
    /* 0x828 */ s32 unk_828;
    /* 0x82C */ u32 unk_82C;
    /* 0x830 */ u8 unk_830[0x20];
    /* 0x850 */ u32 unk_850;
    /* 0x854 */ u32 unk_854;
} MpegQuantizers;

typedef struct {
    /* 0x000 */ u8 pad[0x1C8];
    /* 0x1C8 */ MpegReference *a0;
    /* 0x1CC */ MpegReference *b0;
    /* 0x1D0 */ u8 p1[8];
    /* 0x1D8 */ MpegReference *a1;
    /* 0x1DC */ MpegReference *b1;
    /* 0x1E0 */ u8 p2[8];
    /* 0x1E8 */ MpegReference *a2;
    /* 0x1EC */ MpegReference *b2;
} MpegReferences;

typedef struct {
    /* 0x00 */ u8 pad[0x40];
    /* 0x40 */ MpegReferences *unk_40;
} MpegReferenceHandle;

typedef struct {
    /* 0x000 */ u8 pad0[0x134];
    /* 0x134 */ u32 unk_134;
    /* 0x138 */ u32 unk_138;
    /* 0x13C */ u8 unk_13C[0x8];
    /* 0x144 */ int unk_144;
    /* 0x148 */ int unk_148;
    /* 0x14C */ int unk_14C;
    /* 0x150 */ int unk_150;
    /* 0x154 */ u8 unk_154[0x704];
    /* 0x858 */ int unk_858;
} MpegSequenceExtension;

typedef struct {
    /* 0x000 */ u8 pad0[0x12C];
    /* 0x12C */ int unk_12C;
    /* 0x130 */ u8 unk_130[0xC];
    /* 0x13C */ int unk_13C;
    /* 0x140 */ u8 unk_140[0x80];
    /* 0x1C0 */ int unk_1C0;
    /* 0x1C4 */ int unk_1C4;
    /* 0x1C8 */ u8 unk_1C8[0x6B0];
    /* 0x878 */ int unk_878;
} MpegSlice;

typedef struct {
    /* 0x00 */ u64 key;
    /* 0x08 */ u64 mask;
} CallbackDescriptor;

typedef struct {
    /* 0x00 */ u64 key;
    /* 0x08 */ u64 mask;
    /* 0x10 */ s32 handler;
    /* 0x14 */ s32 argument;
    /* 0x18 */ void *gp;
    /* 0x1C */ u32 pad;
} CallbackRecord;

typedef struct {
    /* 0x00 */ u8 pad[0x60];
    /* 0x60 */ CallbackRecord *records;
    /* 0x64 */ s32 count;
} CallbackState;

typedef struct {
    /* 0x00 */ u8 pad[0x40];
    /* 0x40 */ CallbackState *state;
} CallbackOwner;

typedef struct {
    /* 0x000 */ u8 pad0[0x12C];
    /* 0x12C */ s32 unk_12C;
    /* 0x130 */ u8 unk_130[0x6F8];
    /* 0x828 */ s32 unk_828;
    /* 0x82C */ u32 unk_82C;
    /* 0x830 */ u8 unk_830[0x18];
    /* 0x848 */ s32 unk_848;
    /* 0x84C */ s32 unk_84C;
} DoMcView;

typedef struct {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ int width;
    /* 0x08 */ int height;
    /* 0x0C */ int mb_width;
    /* 0x10 */ int mb_height;
    /* 0x14 */ u8 pad14[4];
    /* 0x18 */ long pts;
    /* 0x20 */ long dts;
    /* 0x28 */ int unk_28;
    /* 0x2C */ int unk_2C;
    /* 0x30 */ int unk_30;
    /* 0x34 */ int unk_34;
    /* 0x38 */ int unk_38;
    /* 0x3C */ int unk_3C;
    /* 0x40 */ int unk_40;
    /* 0x44 */ int unk_44;
    /* 0x48 */ int unk_48;
    /* 0x4C */ int unk_4C;
    /* 0x50 */ int unk_50;
    /* 0x54 */ int unk_54;
    /* 0x58 */ int unk_58;
    /* 0x5C */ int unk_5C;
    /* 0x60 */ int unk_60;
} MpegDecodedPicture;

typedef struct {
    /* 0x00 */ int unk_00;
    /* 0x04 */ u8 unk_04[0xC];
    /* 0x10 */ int unk_10;
} MpegIpuSyncView;

typedef struct {
    /* 0x00 */ unsigned long id;
    /* 0x08 */ u32 len;
    /* 0x0C */ u32 scrambling;
    /* 0x10 */ unsigned long pts;
    /* 0x18 */ unsigned long dts;
    /* 0x20 */ u32 datapos;
    /* 0x24 */ s32 datalen;
    /* 0x28 */ u32 pktpos;
} MpegPacket;

typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ s32 pad4;
    /* 0x08 */ long pts;
    /* 0x10 */ long dts;
} MpegReadHeadersUntilPictureMpegCallbackEvent;

typedef struct {
    /* 0x000 */ int unk_00;
    /* 0x004 */ int pad4;
    /* 0x008 */ int unk_08;
    /* 0x00C */ int unk_0C;
    /* 0x010 */ int unk_10;
    /* 0x014 */ u8 pad14[0x12C];
} MpegSetupPredictionView;

typedef struct {
    /* 0x000 */ u8 pad0[0x12C];
    /* 0x12C */ s32 unk_12C;
    /* 0x130 */ u8 unk_130[0x6F8];
    /* 0x828 */ s32 unk_828;
    /* 0x82C */ s32 unk_82C;
    /* 0x830 */ u8 unk_830[0x18];
    /* 0x848 */ s32 unk_848;
    /* 0x84C */ s32 unk_84C;
    /* 0x850 */ u8 unk_850[0x8];
    /* 0x858 */ s32 unk_858;
} MpegStartReferenceFetchView;

typedef struct {
    /* 0x00 */ u64 id;
    /* 0x08 */ u64 mask;
    /* 0x10 */ s32 (*func)(void *mp, void *cbstr, s32 data);
    /* 0x14 */ s32 data;
    /* 0x18 */ void *fallback_gp;
    /* 0x1C */ u32 pad;
} MpegStreamHandler;

typedef struct {
    /* 0x000 */ u8 pad0[0x12C];
    /* 0x12C */ int unk_12C;
    /* 0x130 */ u8 unk_130[0xC];
    /* 0x13C */ int unk_13C;
    /* 0x140 */ u8 unk_140[0x44];
    /* 0x184 */ int unk_184;
    /* 0x188 */ u8 unk_188[0x48];
    /* 0x1D0 */ MpegIpuSyncView *unk_1D0;
    /* 0x1D4 */ u8 unk_1D4[0xC];
    /* 0x1E0 */ MpegIpuSyncView *unk_1E0;
    /* 0x1E4 */ u8 unk_1E4[0xC];
    /* 0x1F0 */ MpegIpuSyncView *unk_1F0;
    /* 0x1F4 */ u8 unk_1F4[0x4D4];
    /* 0x6C8 */ MpegSetupPredictionView blk[1];
    /* 0x808 */ u8 unk_808[0x18];
    /* 0x820 */ int unk_820;
} SkipMb0View;

#endif
