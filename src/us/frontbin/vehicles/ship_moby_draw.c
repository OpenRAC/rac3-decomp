#include "common.h"
#include "names/us/frontbin.h"

typedef int u128_t __attribute__((mode(TI)));



extern s32 scene_pool_pick_random();
extern void scene_for_each_moby();
typedef int Q_3B9098 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B9098;
typedef struct { f32 f0, f4, f8, fC, f10; u8 b14, b15; } Sub_3B9098;
typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 b8;
    u8 pad9;
    u8 hA[2];
    f32 fC;
    V4_3B9098 v10;
    Sub_3B9098 s20;
} ExhaustParticle;
typedef int u128_3B9160 __attribute__((mode(TI)));
typedef struct {
    f32 x, y, z, fC, f10;
    u8 b14, b15;
    u8 pad16[6];
    void *f1C;
} Q_3B9160;
typedef struct {
    u8 b0, b1, b2, b3;
    s32 x4;
    u8 b8, b9;
    s16 hA;
    f32 fC;
    u128_3B9160 v10;
    Q_3B9160 q;
} P_3B9160;
typedef struct { f32 f0, f4, f8, fC, f10; u8 b14, b15; u8 pad16[6]; void *f1C; } ExhaustParticleMotion;
typedef struct {
    u8 b0, b1, b2, b3;
    s32 w4;
    u8 b8, b9;
    u16 hA;
    f32 fC;
    Q_3B9160 q10;
    ExhaustParticleMotion s20;
} S_3B9160;
typedef int Q_3B92B8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B92B8;
typedef struct { u8 b[8]; } ShipFlareJointIds;
typedef struct { u128_t q[4]; } ShipFlareQuadData;
u8 scene_update(void);
typedef struct { u8 p0[0x34]; s32 f34; u8 p38[8]; s16 h40; } S_3B9A08;
extern void screen_mobys_remove();
extern s32 scene_get_finished_count();
extern s32 level_load_past_step_2();
extern void play_queued_cutscene();
extern void screen_sound_banks_unload();
extern s32 scene_pool_pick_random();
extern void scene_switch();
extern void scene_for_each_moby();
extern void func_U_003B8A48();
extern void screen_fade_update();
extern void func_U_003B8A48();
extern void screen_mobys_remove();
extern s32 scene_pool_pick_random(void);
extern void scene_for_each_moby(void *);
typedef struct { u8 pad[0x34]; u16 h34; u8 pad2[0x74]; s16 hAA; } SceneArmorMoby;
typedef int Q_3B9C50 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B9C50;
typedef struct {
    u8 b0, b1, b2, b3;
    s32 w4;
    u8 b8, b9;
    u8 padA[2];
    s32 wC;
    Q_3B9C50 q10;
    V4_3B9C50 v20;
    Q_3B9C50 q30;
} StreakParticle;
typedef struct { u8 pad[4]; u8 b4; } T_3B9C50;
typedef int Q_3B9DA8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B9DA8;
typedef struct {
    u8 pad0[0x10];
    V4_3B9DA8 v10;
    V4_3B9DA8 v20;
    V4_3B9DA8 v30;
} S_3B9DA8;
typedef int Q_3B9E98 __attribute__((mode(TI)));
typedef struct { V4_3B9C50 a; V4_3B9C50 b; } StreakEmitShape;
typedef struct { u8 p0[0x34]; s32 w34; u8 p38[8]; s16 h40; u8 p42[0x15E]; s32 w1A0; } ScenePlayback;
extern void screen_mobys_remove();
extern s32 scene_get_finished_count();
extern s32 level_load_past_step_2();
extern void screen_sound_banks_unload();
extern void play_queued_cutscene();
extern s32 scene_pool_pick_random();
extern void scene_switch();
extern void scene_for_each_moby();
extern void func_U_003B8A48();
extern void screen_fade_update();
extern void func_U_003B8A48();
extern void screen_mobys_remove();
extern s32 D_U_001D8E60;
extern s32 scene_pool_pick_random(void);
extern void scene_for_each_moby(void *);
extern void ship_screen_moby_setup();
typedef struct { u8 pad[0x34]; u16 h34; u8 pad2[0x2E]; void *x64; u8 pad3[0x42]; s16 hAA; } ShipSceneMoby;
typedef int u128_3BA490 __attribute__((mode(TI)));
typedef struct {
    u128_3BA490 a;
    u128_3BA490 b;
    f32 f20, f24, f28;
    s32 x2C, x30, x34, x38, x3C, x40, x44, x48, x4C;
} P_3BA490;
typedef int Q_3BA5B8 __attribute__((mode(TI)));
typedef struct { u8 pad[0x10]; Q_3BA5B8 q10; u8 pad20[0x12]; s16 h32; } GlowParticleMoby;
typedef struct {
    GlowParticleMoby *b;
    s32 w4;
    f32 f8;
    u8 bC, bD, bE, bF;
    union { Q_3BA5B8 q; f32 f[4]; } q10;
} Sub_3BA5B8;
typedef struct {
    u8 b0, b1, b2, b3;
    s32 w4;
    u8 b8, b9;
    u16 hA;
    f32 fC;
    Q_3BA5B8 q10;
    Sub_3BA5B8 s20;
} AttachedGlowParticle;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3BA748;
typedef int Q_3BA748 __attribute__((mode(TI)));
typedef struct { s8 p0[0x20]; s8 b20; } GlowAnchorMoby;
typedef struct { GlowAnchorMoby *obj; s32 f4; u8 p8[5]; u8 b0D; u8 pE[2]; V_3BA748 v10; } GlowParticleAttachment;
typedef struct { u8 p0[4]; s32 f4; u8 b8; u8 p9; s16 h0A; f32 fC; V_3BA748 v10; GlowParticleAttachment b; } GlowParticle;
typedef struct { u8 p[0x1C]; f32 f1C; } ShipEngineState;
typedef int Q_3BA9A0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3BA9A0;
typedef struct { f32 x, y; } ShipExhaustUv;
typedef struct { f32 v[3]; } ShipExhaustVertex;
typedef struct { u8 pad[8]; u8 b8; } ShipExhaustGlow;
typedef int Q_3BAE98 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3BAE98;
/* localdecomp:start func_U_003BB398 */
/* The flag pair at 0x1DA344: retail reaches both bytes with `lui` (the assembler's
   expansion), so the pair is declared sized (gcc leaves the accesses to the assembler as
   macros) with an `.extern X, 16` hint before its first use (docs/wiki/Matching-Patterns.md). The first byte's store stays a literal address: as a plain symbol gcc counts
   it as one instruction and moves it into the following branch's delay slot, where retail
   (and gcc, for a constant address) keeps the two-instruction `lui $at` store before it. */
typedef struct { f32 f0; u8 b[2]; } P_3C08A8;
extern P_3C08A8 D_U_001DA3C0_003C08A8;
__asm__(".extern D_U_001DA3C0_003C08A8, 16");
__asm__(".extern D_U_001DA3B8_003C08A8, 16");
extern s32 D_U_001DA3B8_003C08A8;
typedef struct { u8 p0[0x34]; s32 f34; u8 p38[8]; s16 f40; } SceneFrameState;
extern SceneFrameState D_U_00225780[];
extern void screen_mobys_remove();
extern void play_queued_cutscene();
extern void screen_sound_banks_unload();
extern void scene_switch();
extern void func_U_003B8A48();
extern void free_ship_engine_glows();
extern s32 scene_get_finished_count();
extern s32 level_load_past_step_2();
u8 scene_update(void);
s32 ship_screen_update_us(s32 a) {
    s32 r = 0;
    s32 arg;
    u8 t;
    s32 v;
    v = scene_update();
    D_U_001DA3C0_003C08A8.b[0] = v;
    if ((v & 0xFF) != 0) {
        screen_mobys_remove();
        if (scene_get_finished_count() == 1) play_queued_cutscene();
        if (scene_get_finished_count() > 0 && level_load_past_step_2() != 0) screen_sound_banks_unload();
        t = D_U_001DA3C0_003C08A8.b[1];
        if (a) { if (t != 0) r = 1; }
        if (t == 0) {
            if (scene_get_finished_count() > 0 && a) {
                arg = D_U_001D8E60;
                D_U_001DA3C0_003C08A8.b[1] = 1;
            } else {
                arg = scene_pool_pick_random();
            }
            scene_switch(arg);
            func_U_003B8A48();
            screen_particle_pool_init();
            free_ship_engine_glows();
            scene_for_each_moby(ship_screen_moby_setup);
        }
    }
    screen_fade_update(D_U_00225780[0].f34, D_U_00225780[0].f40, 15, 15);
    D_U_001DA3B8_003C08A8 = D_U_001DA3B8_003C08A8 + 1;
    return r;
}
/* localdecomp:end func_U_003BB398 */
