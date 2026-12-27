#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "pvars/starship_phoenix.h"
#include "structs/moby.h"

extern void phoenix_follower_init_us();
extern void phoenix_follower_idle_start_us();

/* localdecomp:start func_L03_0039B908 */
extern f32 rand_range_us(f32, f32);
extern void phoenix_follower_path_start_us(struct Moby *, struct PhoenixFollowerVars *);
extern void phoenix_follower_idle_start_us(void *, void *);
extern void nav_goal_set_moby(struct Moby *, u8 *, u8 *);
extern u8 story_flag_08_us[];
extern u8 *hero_moby[];

/* On first call (byte 0x20 is 0) fills the moby's vars with tuning floats and a random 300 to 600
 * value, then runs `phoenix_follower_path_start_us` or sets up with `nav_goal_set_moby` and `phoenix_follower_idle_start_us`
 * depending on a global flag. */
void phoenix_follower_init_us(struct Moby *a0) {
    struct PhoenixFollowerVars *p;
    f32 r;
    if (a0->state == 0) {
        p = a0->pvar;
        r = rand_range_us(300.0f, 600.0f);
        p->unk_30 = 1.0f;
        p->unk_38 = 1.0f;
        p->unk_50 = 0.00698131742f;
        p->unk_34 = 0.2f;
        p->unk_3C = 1.0f;
        p->unk_40 = 1.4835298f;
        p->unk_340 = (s32)r;
        p->unk_60 = 0.34906584f;
        p->unk_5C = 0.00272222236f;
        p->unk_64 = 0.01f;
        p->unk_4C = 0.418879062f;
        p->unk_54 = 0.00698131742f;
        if (story_flag_08_us[0] != 0) {
            phoenix_follower_path_start_us(a0, p);
        } else {
            a0->update_dist = 0xFF;
            nav_goal_set_moby(a0, hero_moby[0], p->goal);
            phoenix_follower_idle_start_us(a0, p);
        }
    }
}
/* localdecomp:end func_L03_0039B908 */
