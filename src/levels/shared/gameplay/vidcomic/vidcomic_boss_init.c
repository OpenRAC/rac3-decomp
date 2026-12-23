#include "common.h"
#include "names/levels/data_31.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
} VidcomicArcPath;
typedef struct {
    u8 pad[0x68];
    VidcomicArcPath *w68;
} VidcomicArcPathMoby;

extern f32 vidcomic_target_height_margin;
extern float vidcomic_hazard_damage;
extern float vidcomic_hazard_radius;
extern u8 zero_vector_vidcomic_boss[8];
extern void vidcomic_ball_damage(s32, u8 *, s32, s32, s32, s32, float, float);

/* localdecomp:start func_L31_0034CB80 */
#include "vu0.h"

typedef int u128_0034CB80 __attribute__((mode(TI)));

typedef struct VidcomicBossListMoby {
    u8 pad0[0x28];
    struct VidcomicBossListMoby *next;    /* 0x28 */
    u8 pad2C[0xAA - 0x2C];
    s16 oclass;                 /* 0xAA */
} VidcomicBossListMoby;

typedef struct {
    u8 pad0[0xC8];
    s32 c8;
    s32 cc;
    s32 d0;
    s32 d4;
    s32 d8;
    VidcomicBossListMoby *dc;
    u8 padE0[0xFC - 0xE0];
    s32 fc;
    u8 v100[0x10];
    s32 x110;
    s32 x114;
    u8 pad118[4];
    s32 x11C;
    u8 v120[0x10];
    s32 x130;
    f32 x134;
    s32 x138;
    u8 pad13C[0x150 - 0x13C];
    s32 x150;
    u8 pad154[0x15C - 0x154];
    s32 x15C;
} VidcomicBossVars;

typedef struct {
    u8 pad0[0x10];
    u128_0034CB80 pos;          /* 0x10 */
    u8 pad20[0x30 - 0x20];
    u8 b30;                     /* 0x30 */
    u8 pad31[0x34 - 0x31];
    u16 flags;                  /* 0x34 */
    u8 pad36[0x68 - 0x36];
    VidcomicBossVars *vars;           /* 0x68 */
} VidcomicBossMoby;

extern VidcomicBossListMoby *moby_list_first __attribute__((section(".data")));
extern u128_0034CB80 vidcomic_boss_center[];

/* Initializes the boss: resets its timers, sound slot and path state, finds the arena moby
   (class 0x1B55) and records its own position as the body's center. */
void vidcomic_boss_init(VidcomicBossMoby *moby) {
    VidcomicBossVars *vars;
    VidcomicBossListMoby *other;

    moby->b30 = 0xFF;
    moby->flags |= 0x104;
    vars = moby->vars;
    qzero(vars->v100);
    vars->c8 = -1;
    vars->cc = -1;
    vars->d0 = 0;
    vars->d4 = 0;
    vars->d8 = 0;
    vars->x110 = 0;
    vars->x114 = 0;
    vars->x11C = 0;
    vars->x15C = 0;
    for (other = moby_list_first; other != 0; other = other->next) {
        if (other->oclass == 0x1B55) {
            vars->dc = other;
        }
    }
    vars->fc = -1;
    qzero(vars->v120);
    vars->x134 = 1.0f;
    vars->x138 = 0;
    vars->x150 = 0;
    vars->x130 = 0;
    vidcomic_boss_center[0] = moby->pos;
}
/* localdecomp:end func_L31_0034CB80 */
