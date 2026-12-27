#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "structs/starship_phoenix_records.h"

#include "vu0.h"
#include "structs/gameplay_types.h"
extern void challenge_spawner_release_us(void *);
extern s32 rand_int_us(s32, s32);
extern f32 angle_add_us(f32, f32);
extern f32 fast_sin_us(f32);
extern f32 fast_cos_us(f32);

/* localdecomp:start func_L03_00398208 */
#include "vu0.h"
extern u16 *moby_group_member_lists_us[];
extern u8 *moby_array_us;
__asm__(".extern D_L03_001DFA1C, 16");
extern s32 moby_group_last_index_us;
extern ChallengeEnemyRecord *challenge_enemy_record(void *);
extern void challenge_run_enemy_callback(s32, void *);

/* Places the loaded enemies on the spawner in growing rings and activates them. */
void challenge_spawner_release_us(void *arg) {
    ChallengeSpawnerReleaseView *a = arg;
    FadeOutOnTriggerUpdateView *s = a->pvars;
    int i;
    int n = 0;
    int k = 1;
    f32 r = 0.0f;
    f32 step = 1.0f;
    f32 ang = r;
    for (i = 0; i < 3; i++) {
        s16 *cur;
        if (s->cnt[i] == 0) continue;
        cur = moby_group_member_lists_us[s->idx[i]];
        while ((s->idx[i] & 0xFF) != 0xFF && moby_group_last_index_us >= s->idx[i] && cur != 0 &&
               (cur[-1] >= 0 || cur == (s16 *)moby_group_member_lists_us[s->idx[i]])) {
            struct ChallengeSpawnerReleaseRecord *e = moby_array_us + ((*(u16 *)cur & 0x7FFF) << 8);
            if (e == 0) break;
            if (e->state == 1) {
                ChallengeEnemyRecord *t = challenge_enemy_record(e);
                f32 off[4];
                t->unk_18 = rand_int_us(-30, 30) + 120;
                t->type = i;
                e->opacity = 0;
                qzero(off);
                if (r != 0.0f) {
                    off[0] = r * fast_sin_us(ang);
                    off[1] = r * fast_cos_us(ang);
                }
                vec_add_ab(&e->unk_10, &a->pos, off);
                n++;
                challenge_run_enemy_callback(t->spawn_callback, e);
                e->rotation_z = a->rotation_z;
                if (n >= k) {
                    k += 3;
                    step = 1.0f / (f32)k;
                    n = 0;
                    r = r + 1.05f;
                } else {
                    ang = angle_add_us(ang, step * 6.2831855f);
                }
                s->cnt[i]--;
            }
            if (s->cnt[i] == 0) break;
            cur++;
        }
    }
    s->unk_70 = r + 0.6f;
    if (n == 0) s->unk_70 = s->unk_70 - 1.05f;
}
/* localdecomp:end func_L03_00398208 */
