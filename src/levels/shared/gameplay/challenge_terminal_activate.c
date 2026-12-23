#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001df950.h"
#include "names/levels/single/d_l01_001e001c.h"

typedef struct {
    u8 pad[0x34];
    u16 h34;
    u8 pad36[0x32];
    s32 *w68;
} MissionResultMoby;
typedef struct {
    u8 pad0[0x10];
    s32 w10;
    u8 pad14[0x1C - 0x14];
    s32 w1C;
    u8 pad20[0x30 - 0x20];
    s32 w30;
} EnemySpawnerCounts;
typedef struct {
    u8 pad0[0x68];
    EnemySpawnerCounts *p68;
} EnemySpawnerMoby;
typedef int u128_3B5048 __attribute__((mode(TI)));
typedef struct { u8 p0[0x10]; s32 w10; u8 p14[0x30]; u16 h44; } PoolMobyClass;
typedef struct { u8 p0[0x81]; u8 b81; u16 h82; } PoolMobySourceVars;
typedef struct {
    u8 p0[0x10]; u128_3B5048 pos; u8 b20; u8 b21; u8 p22[2]; PoolMobyClass *w24; u8 p28[8];
    u8 b30; u8 b31; u16 h32; u16 h34; u8 p36[0x32]; PoolMobySourceVars *w68; u8 p6C[0x13]; u8 b7F; u8 p80[0x15]; u8 b95;
    u8 p96[2]; s32 w98; u8 p9C[0x24]; u8 vC0[0x30]; u128_3B5048 vF0;
} PoolMoby;
typedef struct { f32 f0; s16 h4; } PoolMobyHealth;
typedef struct { s16 h0; s16 h2; u8 b4; u8 b5; u8 b6; u8 p7[0x13]; u8 b1A; u8 p1B[0x1D]; s16 h38; } PoolMobyTint;
typedef struct { u8 p0[8]; void *w8; } PoolMobyOwnerLink;
typedef struct UpdatableMoby {
    u8 pad[0x24];
    s32 w24;
    u8 pad28[0x3C];
    void (*fn64)(struct UpdatableMoby *);
} UpdatableMoby;
typedef void (*Fn_003B52B0)(u8 *, s32);

/* declared by functions of L01_003B2688.c, which this file was cut from */
extern u8 *moby_array;
extern void moby_set_state(s32, s32, s32);

/* localdecomp:start func_L01_003B2728 */
extern u8 *moby_array;
extern f32 screen_fade_level;
extern s32 hero_health[];
extern s32 hero_max_health[];
extern void moby_set_state(s32, s32, s32);
extern void func_L01_003B2DC8_003B2728(void);
extern s32 func_L01_00327408(void);
extern void moby_set_triggered(void *, s32);
extern void challenge_start(void *, void *);

typedef struct {
    u8 pad0[0x30];
    s32 (*fn30)(s32);
    s32 (*fn34)(void);
    u8 pad38[4];
    s32 (*fn3C)(s32);
} ChallengePromptInterface;
extern ChallengePromptInterface *class_vtable_get_kind0(s32, s32);

typedef struct {
    u8 pad0[0x30];
    s32 w30;
    s32 w34;
    u8 pad38[4];
    s32 w3C;
    u8 pad40[0x50 - 0x40];
    u8 b50;
    u8 pad51[0x64 - 0x51];
    s32 w64;
} ChallengeActivateVars;
typedef struct {
    u8 pad0[0x30];
    u8 b30;
    u8 pad31[3];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    ChallengeActivateVars *w68;
} ChallengeActivateMoby;

/* Activates a terminal: depending on the class 0x19E1 interface and the controller flag, goes to
   the prompt, loading or linked-moby states, or starts the challenge at once. */
void challenge_terminal_activate(u8 *moby) {
    ChallengeActivateMoby *terminal = (ChallengeActivateMoby *)moby;
    ChallengeActivateVars *vars = terminal->w68;
    ChallengePromptInterface *iface = class_vtable_get_kind0(0x19E1, 0x6C);
    s32 scene_id;
    ChallengeActivateMoby *linked_moby;

    func_L01_003B2DC8_003B2728();
    if (vars->w30 == 0) {
        hero_health[0] = hero_max_health[0];
    }
    terminal->h34 &= ~2;
    scene_id = vars->w30 == 0 ? -2 : vars->b50 != 0 ? -3 : vars->w34;
    if (iface->fn30(scene_id) == 0 && func_L01_00327408() == 0 && iface->fn34() != 0) {
        screen_fade_level = 2.0f;
        vars->w64 = 0x11;
        moby_set_state((s32)terminal, 2, -1);
        return;
    }
    if (vars->w3C != -1) {
        linked_moby = (ChallengeActivateMoby *)(moby_array + (vars->w3C << 8));
        linked_moby->b30 = 0xFF;
        linked_moby->h34 &= ~2;
        moby_set_triggered(linked_moby, 1);
        moby_set_state((s32)terminal, 4, -1);
        screen_fade_level = 2.0f;
        return;
    }
    if (scene_id != -3 && iface->fn30(scene_id) == 0) {
        if (iface->fn3C(scene_id) != 0) {
            screen_fade_level = 2.0f;
            vars->w64 = 0x11;
            moby_set_state((s32)terminal, 3, -1);
            return;
        }
    }
    challenge_start(terminal, vars);
}
/* localdecomp:end func_L01_003B2728 */
