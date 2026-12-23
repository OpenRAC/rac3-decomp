#include "common.h"

typedef struct {
    u8 pad0[32];
    u8 state;
    u8 pad21[16];
    u8 unk31;
    u8 pad32[2];
    u16 unk34;
} CutsceneHiddenMoby;
typedef struct Moby Moby;
typedef struct {
    char pad0[0x550];
    Moby *child;
} Vars;
struct Moby {
    char pad0[0x42];
    unsigned char anim;
    char pad43[0x48 - 0x43];
    float animSpeed;
    char pad4C[0x68 - 0x4C];
    Vars *vars;
};
typedef int u128_3C9E88 __attribute__((mode(TI)));
typedef struct { u8 pad[0x10]; u128_3C9E88 pos; u8 pad20[0xE0]; } GalacticRangerTargetMoby;
typedef struct { u8 pad[0x30]; u128_3C9E88 x30; u8 pad40[0x40]; } GalacticRangerTargetCuboid;
typedef struct { u8 pad[0x60]; s32 x60; s32 x64; } GalacticRangerThrowSettings;
typedef struct { u8 pad[0x47C]; s32 x47C; u8 pad480[0x10]; u8 x490; u8 x491; u8 pad492[0x4A0 - 0x492]; u128_3C9E88 x4A0; } GalacticRangerOrderVars;
typedef struct GalacticRangerOrderMoby GalacticRangerOrderMoby;
struct GalacticRangerOrderMoby { u8 pad[0x20]; u8 x20; u8 pad21[0x68 - 0x21]; void *x68; u8 pad6C[0xB8 - 0x6C]; GalacticRangerOrderMoby *xB8; u8 xBC; };
typedef struct ShotTargetMoby ShotTargetMoby;
typedef struct {
    u8 pad0[0xB0];
    u8 bB0[0xC4 - 0xB0];
    ShotTargetMoby *tgt;
    u8 padC8[0xD4 - 0xC8];
    f32 fD4;
} V_3CC220;
struct ShotTargetMoby {
    u8 pad0[0x10];
    u8 pos[0x10];
    u8 b20;
    u8 pad21[0x34 - 0x21];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    V_3CC220 *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
};
typedef struct {
    u8 pad0[0x18];
    u8 b18;
    u8 b19;
    u16 h1A;
    u8 pad1C[0x30 - 0x1C];
} ShotDamageRecord;
typedef struct {
    u8 pad0[0x18];
    ShotTargetMoby *m18;
} ShotCollResult;
typedef struct {
    u8 pad0[44];
    s32 w2C;
    u8 pad1[64 - 48];
    s32 w40;
} RideActivateVars;
typedef struct {
    u8 pad0[32];
    u8 b20;
    u8 pad1[170 - 33];
    s16 hAA;
} RideActivateMember;
typedef struct {
    void (*f0)(RideActivateMember *);
    s32 pad;
    s32 (*f8)(RideActivateMember *);
} RideActivateIface;
typedef int s128 __attribute__((mode(TI)));
typedef struct S_3CF0C0o {
    u8 pad0[0x10];
    s128 x10;
    u8 x20;
    u8 pad21[0xAA - 0x21];
    s16 xAA;
    u8 padac[0xF8 - 0xAC];
    f32 xF8;
    u8 padfc[4];
} S_3CF0C0o;
typedef struct RideSlotIface {
    u8 pad0[8];
    s32 (*x8)(S_3CF0C0o *);
    u8 padc[8];
    void (*x14)(S_3CF0C0o *, s32, s128 *, f32 *);
} RideSlotIface;
typedef struct S_3CF0C0p {
    u8 pad0[0x28];
    s32 x28;
    s32 x2C;
    u8 pad30[0x10];
    s32 x40;
    u8 pad44[0xE8 - 0x44];
    s32 xE8;
    s32 xEC;
} S_3CF0C0p;

typedef struct {
    u8 pad0[0xF8];
    f32 xF8;
} RideLaunchMoby;
typedef struct {
    u8 pad0[0x2C];
    s32 w2C;
    u8 pad30[0x40 - 0x30];
    s32 w40;
    u8 pad44[0xBC - 0x44];
    s32 xBC[4];
    u8 padCC[0x130 - 0xCC];
    f32 x130;
} RideLaunchVars;
typedef struct {
    u8 pad0[32];
    u8 b20;
    u8 pad1[170 - 33];
    s16 hAA;
} RideLaunchMember;
typedef struct {
    void (*f0)(RideLaunchMember *);
    void (*f4)(RideLaunchMember *, f32, f32, f32);
    s32 (*f8)(RideLaunchMember *);
} RideLaunchIface;

typedef struct {
    u8 pad0[0x68];
    u8 *vars;
} GalacticRangerTeleportMoby;
typedef struct {
    u8 pad0[0x491];
    u8 x491;
    u8 pad492[0x550 - 0x492];
    u8 *child;
} GalacticRangerTeleportVars;


/* localdecomp:start func_L01_003CFAE8 */
extern s32 D_L01_001DF328[2];

/* For kind 0, writes 4 to *count and returns the table at D_L01_001DF328; returns 0 for any
   other kind. The first argument is unused. */
s32 *func_L01_003CFAE8(s32 unused, s32 kind, s32 *count) {
    if (kind == 0) {
        *count = 4;
        return D_L01_001DF328;
    }
    return 0;
}
/* localdecomp:end func_L01_003CFAE8 */
