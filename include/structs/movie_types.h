#ifndef STRUCTS_MOVIE_TYPES_H
#define STRUCTS_MOVIE_TYPES_H

/* Types that several movie files use. */

#include "common.h"
#include "structs/globals_save.h"
#include "structs/globals_ui.h"
#include "vu0.h"

typedef struct {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ u8 timer;
    /* 0x0D */ u8 unk_0D[0x3B];
    /* 0x48 */ s32 unk_48[1];
} CutsceneActorSequences;

typedef struct {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ CutsceneActorSequences *unk_24;
} CutsceneActorRef;

typedef struct {
    /* 0x00 */ u8 pad[4];
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ u8 unk_06[0x70];
    /* 0x76 */ s16 unk_76;
    /* 0x78 */ u8 unk_78[0x20];
    /* 0x98 */ s16 unk_98;
    /* 0x9A */ u8 unk_9A[4];
    /* 0x9E */ s16 unk_9E;
} CutsceneAudioState;

typedef struct {
    /* 0x00 */ u8 pad[6];
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ u8 unk_07[9];
} CutsceneOptionsView;

typedef struct {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
} CutsceneScreenPictureTiming;

typedef struct {
    /* 0x000 */ u8 pad[8];
    /* 0x008 */ s32 off;
    /* 0x00C */ s32 unk_0C;
    /* 0x010 */ u8 pad10[0x13C];
} CutsceneTocEntry;

typedef struct {
    /* 0x00 */ char pad0[0x24];
    /* 0x24 */ f32 unk_24;
} DaxxWreckMobyClass;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ void *unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ void *unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 pad[3];
} MovieThreadParam;

typedef struct {
    /* 0x00 */ f32 u;
    /* 0x04 */ f32 v;
} ShipGlassUv;

struct CutsceneUpdateTyhrranosisCutsceneMoby;
struct Moby;

typedef struct {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ void *unk_20;
    /* 0x24 */ u8 unk_24[0xC];
    /* 0x30 */ s32 unk_30;
} AnnihilationNationSceneScreenSelectBase;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad8[0x28];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 buffer_size;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ u8 unk_54[4];
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
} AudioDec;

typedef struct {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 unk_10[0x24];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0xA];
    /* 0x40 */ u8 unk_40;
    /* 0x41 */ u8 unk_41;
    /* 0x42 */ u8 unk_42[2];
    /* 0x44 */ f32 scale;
    /* 0x48 */ u8 unk_48[0x19];
    /* 0x61 */ u8 unk_61;
    /* 0x62 */ u8 unk_62;
    /* 0x63 */ u8 unk_63;
    /* 0x64 */ u8 unk_64[4];
    /* 0x68 */ u8 *positions;
    /* 0x6C */ u8 unk_6C[3];
    /* 0x6F */ u8 unk_6F;
    /* 0x70 */ u8 unk_70[0x44];
    /* 0xB4 */ s16 unk_B4;
} CutsceneActor;

typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 pad20[0x20];
    /* 0x40 */ u8 unk_40;
    /* 0x41 */ u8 unk_41;
    /* 0x42 */ u8 unk_42[2];
    /* 0x44 */ f32 scale;
    /* 0x48 */ u8 unk_48[0x19];
    /* 0x61 */ u8 unk_61;
    /* 0x62 */ u8 pad62;
    /* 0x63 */ u8 unk_63;
    /* 0x64 */ u8 unk_64[4];
    /* 0x68 */ u8 *key_positions;
    /* 0x6C */ u8 unk_6C[0x3E];
    /* 0xAA */ s16 class_id;
} CutsceneActorPose;

typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ u8 n;
    /* 0x11 */ u8 unk_11[0xB];
    /* 0x1C */ s32 a[1];
} CutsceneAnimSequence;

typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s32 unk_04;
} CutsceneBigHeadView;

typedef struct {
    /* 0x00 */ vu0_v4 pos;
    /* 0x10 */ vu0_v4 vel;
    /* 0x20 */ s32 life;
    /* 0x24 */ s32 delay;
    /* 0x28 */ s32 pad28[2];
} CutsceneBurstEmitter;

typedef struct {
    /* 0x00 */ u8 pad[0x34];
    /* 0x34 */ s32 state;
} CutsceneBurstEmittersUpdateCutsceneScene;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 pad20[0x8A];
    /* 0xAA */ s16 unk_AA;
    /* 0xAC */ u8 unk_AC[0x14];
    /* 0xC0 */ f32 unk_C0[16];
} CutsceneEffectActor;

typedef struct {
    /* 0x00 */ u8 pad[0x20];
    /* 0x20 */ void *unk_20;
    /* 0x24 */ u8 unk_24[0x1C];
    /* 0x40 */ s32 unk_40;
} InitCutsceneEffectCutsceneEffectRecord;

typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
} CutsceneEffectsUpdateCutsceneSparkSettings;

typedef struct {
    /* 0x000 */ u8 pad0[0x44];
    /* 0x044 */ s16 count;
    /* 0x046 */ u8 unk_46[0x15A];
    /* 0x1A0 */ u8 *mobys[1];
} CutsceneSceneMobys;

typedef struct {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ s32 texture;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ s32 blend;
} CutsceneScreenNoise;

typedef struct {
    /* 0x00 */ vu0_v4 v[4];
    /* 0x40 */ s32 c[4];
    /* 0x50 */ f32 uv[8];
    /* 0x70 */ long unk_70;
    /* 0x78 */ long unk_78;
    /* 0x80 */ long unk_80;
    /* 0x88 */ long unk_88;
} CutsceneScreenNoiseQuad;

typedef struct {
    /* 0x00 */ vu0_v4 dir;
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ vu0_v4 rot;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 size;
    /* 0x38 */ s32 lo;
    /* 0x3C */ s32 hi;
    /* 0x40 */ s32 idx;
    /* 0x44 */ s32 unk_44[4];
} CutsceneScreenQuad;

typedef struct CutsceneUpdateTyhrranosisCutsceneMoby {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 pad20[4];
    /* 0x24 */ struct CutsceneUpdateTyhrranosisCutsceneMoby *unk_24;
    /* 0x28 */ u8 unk_28[0xC];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0xE];
    /* 0x44 */ u16 unk_44;
    /* 0x46 */ u8 unk_46[0x1D];
    /* 0x63 */ u8 unk_63;
    /* 0x64 */ u8 unk_64[4];
    /* 0x68 */ u8 *unk_68;
    /* 0x6C */ u8 unk_6C[0x2C];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 unk_9C[0xE];
    /* 0xAA */ s16 oclass;
    /* 0xAC */ u8 unk_AC[8];
    /* 0xB4 */ s16 unk_B4;
} CutsceneUpdateTyhrranosisCutsceneMoby;

typedef struct {
    /* 0x00 */ s16 a;
    /* 0x02 */ s16 b;
    /* 0x04 */ f32 size_growth;
    /* 0x08 */ f32 base_size;
    /* 0x0C */ f32 range;
    /* 0x10 */ f32 f;
    /* 0x14 */ s32 col1;
    /* 0x18 */ s32 col2;
    /* 0x1C */ s32 count;
} CutsceneUpdateTyhrranosisSparkParams;

typedef struct {
    /* 0x000 */ u8 unk_00[0x15C];
    /* 0x15C */ s32 unk_15C;
    /* 0x160 */ u8 unk_160[4];
    /* 0x164 */ s32 unk_164;
} FrontendRunBootView;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 collision;
    /* 0x14 */ u8 pad14[0x30];
    /* 0x44 */ u16 unk_44;
} GalacticRangerClassData;

typedef struct {
    /* 0x00 */ u8 pad0[0x7A];
    /* 0x7A */ s16 spawn_health;
} GalacticRangerSpawnerVars;

typedef struct {
    /* 0x00 */ s16 life;
    /* 0x02 */ s16 life2;
    /* 0x04 */ f32 w;
    /* 0x08 */ f32 h;
    /* 0x0C */ f32 spin;
    /* 0x10 */ f32 spread;
    /* 0x14 */ s32 start_color;
    /* 0x18 */ s32 end_color;
    /* 0x1C */ s32 n;
} KerwanExhaustParams;

typedef struct {
    /* 0x00 */ vu0_v4 v[2];
} KerwanExhaustPoints;

typedef struct {
    /* 0x00 */ u8 pad[0x90];
    /* 0x90 */ s32 unk_90[6];
} LevelChangeSoundBanks;

typedef struct {
    /* 0x00 */ u8 pad[0x90];
    /* 0x90 */ s32 slot[6];
} LevelEntrySoundSlots;

typedef struct {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ u8 unk_0C[0x10];
    /* 0x1C */ u8 unk_1C;
    /* 0x1D */ u8 unk_1D;
    /* 0x1E */ u8 unk_1E[2];
} Mark;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 base;
    /* 0x08 */ struct DiscTocUnk08 e[1];
} MovieDiscToc;

typedef struct {
    /* 0x00 */ s32 counter;
    /* 0x04 */ u8 unk_04[0x5C];
    /* 0x60 */ s32 active;
    /* 0x64 */ u8 flag64;
    /* 0x65 */ u8 unk_65[3];
} MoviePopupQueue;

typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 b;
} MovieQueueInitView;

typedef struct {
    /* 0x00 */ s32 header;
    /* 0x04 */ s32 base;
    /* 0x08 */ struct MpDiscDirectoryLevelFiles files[1];
} MovieToc;

typedef struct {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ u8 unk_38[0x14];
    /* 0x4C */ s32 subtitle_buffer;
} MpMovieModeUpdateView;

typedef struct {
    /* 0x00 */ char c[4];
} MpegEndCode;

typedef struct {
    /* 0x00 */ unsigned long a;
    /* 0x08 */ unsigned long b;
    /* 0x10 */ unsigned long c;
} MpegTimeStampResult;

typedef struct {
    /* 0x00 */ u8 pad[8];
    /* 0x08 */ void *unk_08;
} SoundSetVolumeView;

typedef struct {
    /* 0x00 */ u8 pad[0x30];
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 pad31;
    /* 0x32 */ s16 unk_32;
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x2D];
    /* 0x63 */ u8 unk_63;
    /* 0x64 */ u8 unk_64[4];
    /* 0x68 */ SoundSetVolumeView *unk_68;
} PacketBuffersSetSizeView;

typedef struct {
    /* 0x00 */ u8 pad[0x48];
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
} ParticleOwnerEntry;

typedef struct {
    /* 0x00 */ u8 pad[8];
    /* 0x08 */ MovieQueueInitView e[10];
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 count;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ u8 unk_6C;
} PopupQueueResetView;

typedef struct {
    /* 0x00 */ u8 pad0[0x2C];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 pad30[0x10];
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ u8 unk_44[4];
    /* 0x48 */ s32 unk_48;
} SceneCameraShake;

typedef struct {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ void *unk_20;
    /* 0x24 */ u8 unk_24[0xC];
    /* 0x30 */ s32 unk_30;
} SceneOptions;

typedef struct {
    /* 0x00 */ s16 i;
    /* 0x02 */ s16 pad;
} ShipGlassIndex;

typedef union {
    vu0_q q;
    vu0_v4 v;
} ShipGlassVertex;

typedef struct {
    /* 0x00 */ ShipGlassVertex v[4];
    /* 0x40 */ s32 col[4];
    /* 0x50 */ f32 uv[4][2];
    /* 0x70 */ long unk_70;
    /* 0x78 */ long tex;
    /* 0x80 */ long unk_80;
    /* 0x88 */ long unk_88;
} ShipGlassQuad;

typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ f32 x;
    /* 0x14 */ f32 y;
} ShipGlassShipView;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 format_arg_a;
    /* 0x18 */ s32 format_arg_b;
    /* 0x1C */ u8 unk_1C[0x2C];
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ u8 unk_50[0xC];
    /* 0x5C */ s32 unk_5C;
} Type1;

typedef struct {
    /* 0x00 */ u8 pad[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18[0x28];
    /* 0x40 */ s32 unk_40;
} VideoDecInputCountView;

typedef struct {
    /* 0x00 */ unsigned long a;
    /* 0x08 */ unsigned long b;
    /* 0x10 */ s32 c;
    /* 0x14 */ s32 d;
} VideoDecStampArgs;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 position;
} AnnihilationPlayingSceneObjs;

typedef struct {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ f32 unk_24;
} CutsceneScreenMobyUnk24;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
} LevelSplinesData;

/* The movie read ring's counters, which follow its data. */
typedef struct {
    /* 0x00 */ s32 put_pos; /* where the next byte from the disc goes */
    /* 0x04 */ s32 count;   /* bytes in the ring */
    /* 0x08 */ s32 size;
} MovieReadRingControl;

/* The ring that holds a movie's bytes between the disc and the demuxer. */
typedef struct {
    /* 0x00000 */ u8 data[0x50000];
    /* 0x50000 */ MovieReadRingControl control;
} MovieReadRing;

#endif
