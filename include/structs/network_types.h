#ifndef STRUCTS_NETWORK_TYPES_H
#define STRUCTS_NETWORK_TYPES_H

/* Types that several network files use. */

#include "common.h"
#include "structs/globals_ui.h"
#include "vu0.h"

typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 b;
    /* 0x08 */ s32 c;
    /* 0x0C */ s32 d;
    /* 0x10 */ s32 e;
    /* 0x14 */ s32 f;
} GuiTextOffset;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 reserve_qwords;
    /* 0x08 */ s32 tag;
    /* 0x0C */ s32 unk_0C;
} IopUploadRecord;

typedef struct {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ s32 unk_08;
} MobyClassGuberInfo;

typedef struct {
    /* 0x000 */ u8 pad0[0x1A4];
    /* 0x1A4 */ s32 pressed;
    /* 0x1A8 */ u8 unk_1A8[0x2C];
    /* 0x1D4 */ s32 hands_off_stick;
} MorphCreaturePad;

struct GuberEvent;
struct GuberEventsSendView;
struct Moby;
struct MorphCreatureAttacker;
struct MpClanHeaderWidget;
struct MpClanInputWidget;
struct MpClanLobbyTextWidget;
struct MpMessageBoxButton;
struct NetMessage;

typedef struct {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ u8 addPending;
    /* 0x15 */ u8 unk_15[3];
    /* 0x18 */ s32 addStatus;
} AddState;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ void *collision;
} AimTargetClass;

typedef struct {
    /* 0x00 */ s32 header;
    /* 0x04 */ s32 count;
    /* 0x08 */ u8 **items;
} ClanInvitesHeaderData;

typedef struct {
    /* 0x00 */ s32 pad[2];
    /* 0x08 */ s32 unk_08;
} ControlGrantNetState;

typedef struct {
    /* 0x00 */ u8 pad0[0x34];
    /* 0x34 */ void (*fn34)(void *, s32, s32, s32, s32);
} CrankNetEventView;

typedef struct {
    /* 0x00 */ u32 a;
    /* 0x04 */ u32 b;
    /* 0x08 */ u32 c;
    /* 0x0C */ u32 d;
} DmaTag;

typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ u16 flags;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ s16 unk_18;
    /* 0x1A */ s16 unk_1A;
} DrawFramedMessageTextPrintArea;

typedef struct {
    /* 0x00 */ u8 pad[0x88];
    /* 0x88 */ s32 a[1];
} DroidSpawnerTeamTable;

typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ u8 unk_02[0x13];
    /* 0x15 */ u8 unk_15[0x11];
    /* 0x26 */ u8 unk_26[0x2];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 account_id;
    /* 0x30 */ u8 pad30[0x20];
} FindByIdRequest;

typedef struct {
    /* 0x000 */ u8 data[0x1E0];
} GameInfoSCtx;

typedef struct GuberEvent {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[0x40];
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ u8 pad_54;
    /* 0x55 */ u8 unk_55;
    /* 0x56 */ u8 p1x;
    /* 0x58 */ struct GuberEvent *next;
} GuberEvent;

typedef struct {
    /* 0x000 */ u8 pad0[4];
    /* 0x004 */ s32 connection;
    /* 0x008 */ u8 pad8[0x120];
    /* 0x128 */ s32 unk_128;
    /* 0x12C */ u8 unk_12C[0x44];
    /* 0x170 */ s32 unk_170;
    /* 0x174 */ u8 unk_174[0x660];
    /* 0x7D4 */ u8 unk_7D4;
} GuberEventFindView;

typedef struct GuberEventsSendView {
    /* 0x00 */ u8 pad0[0x4C];
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 target;
    /* 0x54 */ u8 pad54;
    /* 0x55 */ u8 unk_55;
    /* 0x56 */ u8 unk_56[2];
    /* 0x58 */ struct GuberEventsSendView *next;
} GuberEventsSendView;

typedef struct {
    char pad0[0x44];
    union {
        u8 b;
        s32 w;
    } team;
    char pad48[0x8];
    u8 sequence;
} GuberType7GainControlView;

typedef struct {
    /* 0x000 */ f32 *pos;
    /* 0x004 */ u8 unk_04[4];
    /* 0x008 */ u32 *color;
    /* 0x00C */ u32 *font;
    /* 0x010 */ u8 bracket[0x3C];
    /* 0x04C */ u8 top_piece[0x13C];
    /* 0x188 */ s32 w;
    /* 0x18C */ s32 h;
    /* 0x190 */ s32 line_count;
    /* 0x194 */ u8 unk_194[8];
    /* 0x19C */ s32 xoff;
    /* 0x1A0 */ u8 unk_1A0[4];
    /* 0x1A4 */ s32 style;
    /* 0x1A8 */ u8 unk_1A8[8];
    /* 0x1B0 */ f32 unk_1B0;
    /* 0x1B4 */ u8 unk_1B4[4];
    /* 0x1B8 */ s32 text[1];
} GuiMessageBoxDraw;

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
    /* 0x50 */ void *unk_50;
} LogoutLobby;

typedef struct {
    /* 0x000 */ s32 *unk_00;
    /* 0x004 */ s32 *unk_04;
    /* 0x008 */ u8 *unk_08;
    /* 0x00C */ s32 *unk_0C;
    /* 0x010 */ u8 unk_10[0x3C];
    /* 0x04C */ u8 unk_4C[0x13C];
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ s32 unk_18C;
    /* 0x190 */ s32 unk_190;
    /* 0x194 */ u8 unk_194[4];
    /* 0x198 */ s32 unk_198;
    /* 0x19C */ s32 unk_19C;
    /* 0x1A0 */ s32 unk_1A0;
    /* 0x1A4 */ s32 state;
    /* 0x1A8 */ f32 unk_1A8;
    /* 0x1AC */ u8 unk_1AC[4];
    /* 0x1B0 */ f32 unk_1B0;
    /* 0x1B4 */ s32 unk_1B4;
} MessageBoxUs;

typedef struct {
    /* 0x000 */ vu0_v4 unk_00;
    /* 0x010 */ vu0_v4 v[4];
    /* 0x050 */ u32 col[4];
    /* 0x060 */ u8 pk[0x20];
    /* 0x080 */ unsigned long g[4];
    /* 0x0A0 */ vu0_v4 a0;
    /* 0x0B0 */ vu0_v4 b0;
    /* 0x0C0 */ vu0_v4 c0;
    /* 0x0D0 */ vu0_v4 d0;
    /* 0x0E0 */ vu0_v4 e0;
    /* 0x0F0 */ vu0_v4 f0;
    /* 0x100 */ vu0_v4 o100;
    /* 0x110 */ vu0_v4 unk_110;
    /* 0x120 */ vu0_v4 unk_120;
    /* 0x130 */ vu0_v4 unk_130;
    /* 0x140 */ vu0_v4 unk_140;
} MessageQuadDraw;

typedef struct {
    u8 unk_00[0x24];
    struct {
        u8 p[0x24];
        f32 f24;
    } *unk_24;
    u8 unk_28[4];
    f32 unk_2C;
    u8 unk_30[0x32];
    u8 unk_62;
    u8 unk_63[0x32];
    u8 unk_95;
    u8 unk_96[0x14];
    s16 unk_AA;
} MessageScreenSceneUpdateView;

typedef struct {
    /* 0x00 */ vu0_v4 r[4];
} MorphAimMatrix;

typedef struct {
    /* 0x00 */ vu0_v4 pos[4];
    /* 0x40 */ u32 col[4];
    /* 0x50 */ f32 uv[4][2];
    /* 0x70 */ long a;
    /* 0x78 */ long tex;
    /* 0x80 */ long c;
    /* 0x88 */ long d;
} MorphBeamQuad;

typedef struct {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ s32 (*unk_1C)(struct MorphCreatureAttacker *, s32);
} MorphCreatureAttackerVtbl;

struct MorphCreatureAttacker {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u8 unk_04[0x10];
    /* 0x14 */ MorphCreatureAttackerVtbl *vt;
};

typedef struct {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ struct Moby *moby;
} MorphCreatureHit;

typedef struct {
    /* 0x00 */ u8 pad0[0x7C];
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ s32 unk_84;
    /* 0x88 */ u8 unk_88[0x8];
    /* 0x90 */ s32 unk_90;
    /* 0x94 */ u8 unk_94[0x8];
    /* 0x9C */ s32 mp_player_object_index;
} MpMorphCreatureUpdateMorphCreatureVars;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 unk_21[0x10];
    /* 0x31 */ u8 in_view;
    /* 0x32 */ u8 unk_32[0x11];
    /* 0x43 */ u8 cur_seq;
    /* 0x44 */ u8 unk_44[0x4];
    /* 0x48 */ f32 anim_speed;
    /* 0x4C */ u8 unk_4C[0x14];
    /* 0x60 */ u8 anim_flags;
    /* 0x61 */ u8 unk_61[0x7];
    /* 0x68 */ MpMorphCreatureUpdateMorphCreatureVars *pvars;
    /* 0x6C */ u8 unk_6C[0x3];
    /* 0x6F */ u8 shadow_range;
    /* 0x70 */ u8 unk_70[0x38];
    /* 0xA8 */ u8 hit;
    /* 0xA9 */ u8 unk_A9[0x47];
    /* 0xF0 */ vu0_v4 rotation;
} MorphCreatureMoby;

typedef struct {
    /* 0x00 */ vu0_v4 a;
    /* 0x10 */ vu0_v4 b;
} MorphCreatureMove;

typedef struct {
    /* 0x0000 */ u8 unk_00[0xA0];
    /* 0x00A0 */ vu0_v4 posA0;
    /* 0x00B0 */ u8 unk_B0[0x2474];
    /* 0x2524 */ void *unk_2524;
} MorphCreatureOwner;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_v4 pos;
} MorphCreaturePosView;

typedef struct {
    /* 0x00 */ u8 pad0[0x74];
    /* 0x74 */ s16 unk_74;
    /* 0x76 */ s16 unk_76;
    /* 0x78 */ u8 unk_78[4];
    /* 0x7C */ s32 unk_7C;
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ u8 unk_84[4];
    /* 0x88 */ f32 unk_88;
    /* 0x8C */ u8 unk_8C[4];
    /* 0x90 */ s32 unk_90;
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ s32 player_index;
} MorphCreatureSpawnVars;

typedef struct {
    /* 0x000 */ u8 pad0[0x27B];
    /* 0x27B */ u8 unk_27B;
} MorphPlayerVehicle;

typedef struct {
    /* 0x00 */ u8 pad0[0xD0];
    /* 0xD0 */ u8 unk_D0;
    /* 0xD1 */ u8 unk_D1[0xB];
    /* 0xDC */ void *unk_DC;
    /* 0xE0 */ u8 unk_E0[0x20];
} MorphSoundSlot;

typedef struct {
    /* 0x00 */ s32 c[5];
} MorphSparkColors;

typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ u8 unk_06[0x8];
    /* 0x0E */ u8 unk_0E;
    /* 0x0F */ u8 unk_0F[0x8];
    /* 0x17 */ u8 unk_17;
} MorphTargetRecord;

typedef struct {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ s32 clan_id;
} MpAccountClanInfo;

typedef struct {
    /* 0x00 */ u8 pad0[0x40];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u8 unk_44[4];
    /* 0x48 */ MpAccountClanInfo unk_48;
} MpClanChallengeAccount;

typedef struct {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 target_leader_id;
} MpClanChallengeListEntry;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ MpClanChallengeListEntry **unk_08;
} MpClanChallengePlayerList;

typedef struct {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01[3];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad8[0x20];
    /* 0x28 */ MpClanChallengePlayerList unk_28[1];
} Src1;

typedef struct {
    /* 0x000 */ u8 pad0[0x170];
    /* 0x170 */ s32 unk_170;
    /* 0x174 */ u8 unk_174[4];
    /* 0x178 */ MpClanChallengePlayerList unk_178[1];
} Src2;

typedef struct {
    /* 0x00 */ s32 first_clan;
    /* 0x04 */ u8 title[0x2C];
    /* 0x30 */ char unk_30[4];
} MpClanLobbyScreenRefreshMpClanRecord;

typedef struct {
    /* 0x00 */ u8 pad0[0x34];
    /* 0x34 */ Src1 *unk_34;
    /* 0x38 */ MpClanLobbyScreenRefreshMpClanRecord *unk_38;
    /* 0x3C */ u8 unk_3C[0xC];
    /* 0x48 */ void *unk_48;
    /* 0x4C */ Src2 *channels;
} MpClanChallengeServices;

typedef struct {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ void (*set)(struct MpClanHeaderWidget *, s32, s32);
    /* 0x20 */ u8 unk_20[0x94];
    /* 0xB4 */ void (*clear)(struct MpClanHeaderWidget *);
    /* 0xB8 */ void (*text)(struct MpClanHeaderWidget *, char *);
} MpClanHeaderWidgetVtbl;

struct MpClanHeaderWidget {
    /* 0x00 */ u8 pad[0x60];
    /* 0x60 */ MpClanHeaderWidgetVtbl *vt;
    /* 0x64 */ char *str;
};

typedef struct {
    /* 0x00 */ char pad0[0x1C];
    /* 0x1C */ void (*unk_1C)(struct MpClanInputWidget *, s32, s32);
    /* 0x20 */ char pad20[0x10];
    /* 0x30 */ void (*unk_30)(struct MpClanInputWidget *, f32 *, f32 *);
    /* 0x34 */ char unk_34[0x58];
    /* 0x8C */ s32 (*unk_8C)(struct MpClanInputWidget *);
    /* 0x90 */ char unk_90[0x8];
    /* 0x98 */ s32 (*unk_98)(struct MpClanInputWidget *);
    /* 0x9C */ s32 (*unk_9C)(struct MpClanInputWidget *, f32 *, f32 *);
    /* 0xA0 */ char unk_A0[0x18];
    /* 0xB8 */ void (*unk_B8)(struct MpClanInputWidget *, void *);
} MpClanInputWidgetVtbl;

struct MpClanInputWidget {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ char pad8[0x58];
    /* 0x60 */ MpClanInputWidgetVtbl *unk_60;
};

typedef struct {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ void (*unk_1C)(struct MpClanLobbyTextWidget *, s32, s32);
    /* 0x20 */ u8 pad20[0x94];
    /* 0xB4 */ void (*unk_B4)(struct MpClanLobbyTextWidget *);
    /* 0xB8 */ void (*unk_B8)(struct MpClanLobbyTextWidget *, char *);
    /* 0xBC */ u8 unk_BC[0x28];
    /* 0xE4 */ void (*unk_E4)(struct MpClanLobbyTextWidget *, f32);
} MpClanLobbyTextWidgetVtbl;

struct MpClanLobbyTextWidget {
    /* 0x00 */ u8 pad0[0x60];
    /* 0x60 */ MpClanLobbyTextWidgetVtbl *vtbl;
};

typedef struct {
    /* 0x000 */ u8 pad0[0x124];
    /* 0x124 */ struct MpClanLobbyTextWidget *unk_124;
    /* 0x128 */ struct MpClanLobbyTextWidget *unk_128;
    /* 0x12C */ struct MpClanLobbyTextWidget *unk_12C;
    /* 0x130 */ struct MpClanLobbyTextWidget *unk_130;
    /* 0x134 */ u8 unk_134[0xC];
    /* 0x140 */ struct MpClanLobbyTextWidget *unk_140;
    /* 0x144 */ struct MpClanLobbyTextWidget *unk_144;
    /* 0x148 */ struct MpClanLobbyTextWidget *unk_148;
    /* 0x14C */ u8 unk_14C[0x26C];
    /* 0x3B8 */ s32 unk_3B8;
} MpClanLobbyHeaderScreen;

typedef struct {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ char unk_20[0x20];
    /* 0x40 */ s32 unk_40;
} MpClanLookupRecord;

typedef struct {
    /* 0x000 */ s32 unk_00;
    /* 0x004 */ s32 unk_04;
    /* 0x008 */ s32 unk_08;
    /* 0x00C */ s32 unk_0C;
    /* 0x010 */ u8 pad10[0x180];
} MpClanStats;

typedef struct {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u8 unk_02[0x13];
    /* 0x15 */ char unk_15[0x3B];
} MpDnasReportRequest;

typedef struct {
    /* 0x000 */ u8 unk_00[4];
    /* 0x004 */ s32 unk_04;
    /* 0x008 */ u8 unk_08[0x161];
    /* 0x169 */ u8 unk_169;
    /* 0x16A */ u8 unk_16A[6];
    /* 0x170 */ s32 unk_170;
    /* 0x174 */ u8 unk_174[0x661];
    /* 0x7D5 */ u8 unk_7D5[8];
    /* 0x7DD */ u8 unk_7DD[8][16];
} MpFrameNetState;

typedef struct {
    /* 0x00 */ s32 a[6];
} MpHudAmmoString;

typedef struct {
    /* 0x00 */ u8 unk_00[0x78];
    /* 0x78 */ u8 unk_78[0x18];
    /* 0x90 */ s32 unk_90;
    /* 0x94 */ u8 unk_94[8];
    /* 0x9C */ MorphCreatureOwner *morpher;
} MpIsValidTargetMorphCreatureVars;

typedef struct {
    /* 0x00 */ u8 b[8];
} MpKillFeedAddView;

typedef struct {
    u8 p0[0x14];
    struct {
        u8 p0[0xC];
        void (*fC)(void *);
    } *unk_14;
    u8 unk_18[0x44E8];
} MpL39MatchUpdateView;

typedef struct {
    /* 0x00 */ u8 b[32];
} MpMatchEndBroadcastView;

typedef struct {
    /* 0x00 */ u8 b[16];
} MpMatchStateSendView;

typedef struct {
    /* 0x00 */ u8 reason;
    /* 0x01 */ u8 unk_01[3];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C;
    /* 0x0D */ u8 unk_0D;
    /* 0x0E */ u16 unk_0E;
    /* 0x10 */ u16 unk_10;
    /* 0x12 */ u8 unk_12[10];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ MpMatchEndBroadcastView unk_20;
    /* 0x40 */ MpMatchStateSendView unk_40;
    /* 0x50 */ MpKillFeedAddView unk_50;
    /* 0x58 */ MpKillFeedAddView unk_58;
    /* 0x60 */ MpKillFeedAddView unk_60;
} MpMatchEndMessage;

typedef struct {
    /* 0x000 */ u8 names[8][0x20];
    /* 0x100 */ s32 unk_100[8];
    /* 0x120 */ s32 unk_120[8];
    /* 0x140 */ s16 unk_140[8][2];
    /* 0x160 */ u8 unk_160[8];
    /* 0x168 */ u8 unk_168[8];
    /* 0x170 */ u8 unk_170[8];
    /* 0x178 */ u8 unk_178[8];
    /* 0x180 */ f32 unk_180[8];
    /* 0x1A0 */ f32 unk_1A0;
    /* 0x1A4 */ f32 unk_1A4;
    /* 0x1A8 */ s32 unk_1A8;
    /* 0x1AC */ s32 unk_1AC;
    /* 0x1B0 */ u8 unk_1B0[8];
    /* 0x1B8 */ s16 unk_1B8[8];
    /* 0x1C8 */ u8 unk_1C8[0x120];
    /* 0x2E8 */ struct MpResultsBlockTeams teams[8];
    /* 0x808 */ s32 unk_808;
    /* 0x80C */ s32 unk_80C;
    /* 0x810 */ s32 unk_810;
    /* 0x814 */ s32 unk_814;
    /* 0x818 */ s32 unk_818;
    /* 0x81C */ s32 unk_81C;
    /* 0x820 */ s32 unk_820;
    /* 0x824 */ s32 unk_824;
    /* 0x828 */ s32 unk_828;
} MpMatchResults;

typedef struct {
    /* 0x00 */ u8 b[16];
} MpMatchStateReceiveView;

typedef struct {
    /* 0x00 */ char unk_00[0x1C];
    /* 0x1C */ void (*unk_1C)(struct MpMessageBoxButton *, s32, s32);
    /* 0x20 */ char unk_20[0x8];
    /* 0x28 */ void (*unk_28)(struct MpMessageBoxButton *, f32, f32);
} MpMessageBoxButtonMethods;

struct MpMessageBoxButton {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ char unk_08[0x58];
    /* 0x60 */ MpMessageBoxButtonMethods *unk_60;
};

typedef struct {
    /* 0x00 */ u8 *l[30];
} MpMessageBoxLines;

typedef union {
    vu0_q q;
    struct {
        f32 x, y, z, w;
    } f;
    s32 w[4];
    u8 c[16];
} MpMorphCreatureRemoveView;

typedef struct {
    /* 0x000 */ u8 pad0[0x240];
    /* 0x240 */ MorphCreatureMoby *moby;
    /* 0x244 */ u8 unk_244[0x10];
    /* 0x254 */ s32 unk_254;
    /* 0x258 */ u8 unk_258[0x23];
    /* 0x27B */ u8 unk_27B;
} MpMorphCreatureUpdateView;

typedef struct {
    /* 0x00 */ char pad[0x40];
    /* 0x40 */ s32 member_status;
    /* 0x44 */ s32 world_id;
} MpPlayerPresence;

typedef union {
    u8 b[16];
    u32 w[4];
    u16 h[8];
} MpScrambledValue;

typedef struct {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
} MpTeamScores;

typedef struct NetMessage {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 type;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 time;
    /* 0x14 */ s32 n;
    /* 0x18 */ s32 data[(0x84 - 0x18) / 4];
    /* 0x84 */ struct NetMessage *next;
} NetMessage;

typedef struct {
    /* 0x000 */ u8 pad0[4];
    /* 0x004 */ void *unk_04;
    /* 0x008 */ u8 pad8[0x19C];
    /* 0x1A4 */ s16 unk_1A4;
} NetPlayerBlock;

typedef struct {
    /* 0x000 */ vu0_q unk_00;
    /* 0x010 */ vu0_q unk_10;
    /* 0x020 */ s32 unk_20;
    /* 0x024 */ s32 unk_24;
    /* 0x028 */ s32 unk_28;
    /* 0x02C */ u8 unk_2C[4];
    /* 0x030 */ vu0_q unk_30;
    /* 0x040 */ vu0_q unk_40;
    /* 0x050 */ vu0_q unk_50;
    /* 0x060 */ vu0_q unk_60;
    /* 0x070 */ vu0_q unk_70;
    /* 0x080 */ vu0_q unk_80;
    /* 0x090 */ vu0_q unk_90;
    /* 0x0A0 */ vu0_q velocity;
    /* 0x0B0 */ vu0_q unk_B0;
    /* 0x0C0 */ u8 unk_C0[0x34];
    /* 0x0F4 */ s32 unk_F4;
    /* 0x0F8 */ s32 unk_F8;
    /* 0x0FC */ s32 unk_FC;
    /* 0x100 */ u8 unk_100[0x5C];
    /* 0x15C */ s32 unk_15C;
    /* 0x160 */ vu0_q unk_160;
    /* 0x170 */ vu0_q unk_170;
    /* 0x180 */ vu0_q unk_180;
} NetSmoothExtrapolateView;

typedef struct {
    /* 0x000 */ vu0_v4 q[2];
    /* 0x020 */ s32 t[2];
    /* 0x028 */ s32 idx;
    /* 0x02C */ u8 unk_2C[4];
    /* 0x030 */ vu0_v4 unk_30;
    /* 0x040 */ vu0_v4 unk_40;
    /* 0x050 */ vu0_v4 unk_50;
    /* 0x060 */ vu0_v4 unk_60;
    /* 0x070 */ vu0_v4 unk_70;
    /* 0x080 */ vu0_v4 unk_80;
    /* 0x090 */ vu0_v4 unk_90;
    /* 0x0A0 */ vu0_v4 unk_A0;
    /* 0x0B0 */ vu0_v4 unk_B0;
    /* 0x0C0 */ u8 unk_C0[0x28];
    /* 0x0E8 */ s32 unk_E8;
    /* 0x0EC */ f32 distance;
    /* 0x0F0 */ f32 *unk_F0;
    /* 0x0F4 */ s32 unk_F4;
    /* 0x0F8 */ s32 unk_F8;
    /* 0x0FC */ s32 elapsed;
    /* 0x100 */ u8 unk_100[0x10];
    /* 0x110 */ vu0_v4 unk_110[2];
    /* 0x130 */ s32 pend[2];
    /* 0x138 */ s32 pend_index;
    /* 0x13C */ u8 unk_13C[4];
    /* 0x140 */ s32 unk_140;
    /* 0x144 */ s32 unk_144;
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ u8 unk_14C[0xC];
    /* 0x158 */ s32 unk_158;
    /* 0x15C */ s32 unk_15C;
    /* 0x160 */ vu0_v4 unk_160;
    /* 0x170 */ vu0_v4 unk_170;
    /* 0x180 */ vu0_v4 unk_180;
} NetSmoothTrack;

typedef struct {
    /* 0x00 */ s32 uid;
    /* 0x04 */ u8 unk_04[0x18];
    /* 0x1C */ struct Moby *obj;
    /* 0x20 */ u8 unk_20[8];
    /* 0x28 */ void (*unk_28)(struct Moby *);
    /* 0x2C */ void (*unk_2C)(void);
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u8 unk_32[0x12];
} NetUnit;

typedef struct {
    /* 0x00 */ s32 id;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 (*fn)(s32, s32, NetMessage *);
} NetUnitClassRow;

typedef struct {
    /* 0x000 */ u8 pad0[0x2F8];
    /* 0x2F8 */ u32 unk_2F8;
} P2528;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ char unk_04[0x2C];
    /* 0x30 */ u8 unk_30[4];
    /* 0x34 */ u8 unk_34;
    /* 0x35 */ u8 unk_35;
    /* 0x36 */ char unk_36[0x2];
    /* 0x38 */ s32 account_id;
    /* 0x3C */ char _p3C[0x20];
    /* 0x5C */ u8 unk_5C;
    /* 0x5D */ char _p5D[0x3];
    /* 0x60 */ u32 unk_60;
} RefreshMembership;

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
} RemoveFilterLobby;

typedef struct {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ u8 removePending;
    /* 0x1D */ u8 unk_1D[3];
    /* 0x20 */ s32 removeStatus;
} RemoveState;

typedef struct {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ s32 unk_04;
} SMsg;

typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 b;
    /* 0x08 */ s32 c;
} ShockDroidSpawnPosition;

typedef struct {
    /* 0x00 */ u8 on;
} StatsData;

typedef struct {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ void (*fn14)(struct Moby *, s32);
} Type7ClassInterface;

typedef struct {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 unk_04;
} BaseCoreNetEventEvent;

typedef struct {
    /* 0x00 */ u8 unk_00[0x1C];
    /* 0x1C */ s32 unk_1C;
} ClanInvitesHeaderDataItems;

typedef struct {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ s32 unk_30;
} MpClanInvitesSendStats;

typedef struct {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ u16 unk_34;
} MpHeroUnk424;

typedef struct {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ u16 unk_34;
} MpHeroUnk454;

typedef struct {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ u16 unk_34;
} MpHeroesVisibilitySlotRecUnk450;

typedef struct {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ u16 unk_34;
} MpHeroesVisibilitySlotRecUnk454;

typedef struct {
    /* 0x000 */ u8 unk_00[0x280];
    /* 0x280 */ u8 unk_280;
} MpMenuManagerL39Data;

typedef struct {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ void *unk_08;
} MpPlayerHudStartData;

typedef struct {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ s32 presence;
} MpPlayerLookupSendPrivateRecord;

typedef struct {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u8 unk_02[0x13];
    /* 0x15 */ u8 unk_15[0x13];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 unk_30[0x10];
} RequestInvitationsRequest;

/* The clock at the start of the match state. */
typedef struct MpMatchClock {
    /* 0x00 */ s32 duration;
    /* 0x04 */ s32 start;
    /* 0x08 */ u8 unk_08[0x210];
} MpMatchClock;

#endif
