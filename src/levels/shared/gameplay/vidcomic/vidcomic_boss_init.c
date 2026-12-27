#include "common.h"
#include "names/levels/data_31.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "structs/moby.h"


/* localdecomp:start func_L31_0034CB80 */
#include "vu0.h"


typedef struct {
    u8 pad0[0xC8];
    s32 c8;
    s32 cc;
    s32 d0;
    s32 d4;
    s32 d8;
    struct Moby *dc;
    u8 padE0[0xFC - 0xE0];
    s32 fc;
    u8 unk_100[0x10];
    s32 unk_110;
    s32 unk_114;
    u8 pad118[4];
    s32 unk_11C;
    u8 unk_120[0x10];
    s32 unk_130;
    f32 unk_134;
    s32 unk_138;
    u8 pad13C[0x150 - 0x13C];
    s32 unk_150;
    u8 pad154[0x15C - 0x154];
    s32 unk_15C;
} VidcomicBossVars;


extern struct Moby *moby_list_first __attribute__((section(".data")));
extern vu0_q vidcomic_boss_center[];

/* Initializes the boss: resets its timers, sound slot and path state, finds the arena moby
   (class 0x1B55) and records its own position as the body's center. */
void vidcomic_boss_init(struct Moby *moby) {
    VidcomicBossVars *vars;
    struct Moby *other;

    moby->update_dist = 0xFF;
    moby->mode_flags |= 0x104;
    vars = *(VidcomicBossVars **)&moby->pvar;
    qzero(vars->unk_100);
    vars->c8 = -1;
    vars->cc = -1;
    vars->d0 = 0;
    vars->d4 = 0;
    vars->d8 = 0;
    vars->unk_110 = 0;
    vars->unk_114 = 0;
    vars->unk_11C = 0;
    vars->unk_15C = 0;
    for (other = moby_list_first; other != 0; other = other->next) {
        if (other->oclass == 0x1B55) {
            vars->dc = other;
        }
    }
    vars->fc = -1;
    qzero(vars->unk_120);
    vars->unk_134 = 1.0f;
    vars->unk_138 = 0;
    vars->unk_150 = 0;
    vars->unk_130 = 0;
    vidcomic_boss_center[0] = *(vu0_q *)&moby->position;
}
/* localdecomp:end func_L31_0034CB80 */
