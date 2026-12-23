#include "common.h"
#include "names/us/levels/level_03.h"

/* NTSC-U counterpart of func_L03_003998E8 (src/levels/03_starship_phoenix/L03_00399278.c) */
#include "vu0.h"
extern void challenge_spawner_release(void *);
extern s32 func_0037E208(s32, s32);
extern f32 func_00389380(f32, f32);
extern f32 func_00388978(f32);
extern f32 func_00388960(f32);

/* localdecomp:start func_L03_00398208 */
#include "vu0.h"
typedef struct { u8 pad0[4]; s32 i4; u8 pad8[0x18 - 8]; s16 h18; u8 pad1A[3]; u8 b1D; } ChallengeEnemyRecord;
typedef struct { u8 pad0[0x64]; s32 idx[3]; f32 f70; u8 pad74[0x7C - 0x74]; u8 cnt[3]; } S_003998E8;
typedef struct { u8 pad0[0x10]; vu0_v4 pos; u8 pad20[0x48]; S_003998E8 *p68; u8 pad6C[0xF8 - 0x6C]; f32 fF8; } A_003998E8;
extern u16 *moby_group_member_lists_us[];
extern u8 *moby_array_us;
__asm__(".extern D_L03_001DFA1C, 16");
extern s32 moby_group_last_index_us;
extern ChallengeEnemyRecord *challenge_enemy_record(void *);
extern void challenge_run_enemy_callback(s32, void *);

void challenge_spawner_release(void *arg) {
    A_003998E8 *a = arg;
    S_003998E8 *s = a->p68;
    int i;
    int n = 0;
    int k = 1;
    f32 r = 0.0f;
    f32 step = 1.0f;
    f32 ang = r;
    for (i = 0; i < 3; i++) {
        s16 *cur;
        if (s->cnt[i] == 0) continue;
        cur = (s16 *)moby_group_member_lists_us[s->idx[i]];
        while ((s->idx[i] & 0xFF) != 0xFF && moby_group_last_index_us >= s->idx[i] && cur != 0 &&
               (cur[-1] >= 0 || cur == (s16 *)moby_group_member_lists_us[s->idx[i]])) {
            u8 *e = moby_array_us + ((*(u16 *)cur & 0x7FFF) << 8);
            if (e == 0) break;
            if (e[0x20] == 1) {
                ChallengeEnemyRecord *t = challenge_enemy_record(e);
                f32 off[4];
                t->h18 = func_0037E208(-30, 30) + 120;
                t->b1D = i;
                e[0x23] = 0;
                qzero(off);
                if (r != 0.0f) {
                    off[0] = r * func_00388978(ang);
                    off[1] = r * func_00388960(ang);
                }
                vec_add_ab(e + 0x10, &a->pos, off);
                n++;
                challenge_run_enemy_callback(t->i4, e);
                *(f32 *)(e + 0xF8) = a->fF8;
                if (n >= k) {
                    k += 3;
                    step = 1.0f / (f32)k;
                    n = 0;
                    r = r + 1.05f;
                } else {
                    ang = func_00389380(ang, step * 6.2831855f);
                }
                s->cnt[i]--;
            }
            if (s->cnt[i] == 0) break;
            cur++;
        }
    }
    s->f70 = r + 0.6f;
    if (n == 0) s->f70 = s->f70 - 1.05f;
}
/* localdecomp:end func_L03_00398208 */
