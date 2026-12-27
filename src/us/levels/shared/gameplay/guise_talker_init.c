#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L22_003B4E48 */
extern s32 rand_below_us(s32);
extern f32 rand_range_signed_us(f32, f32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern u8 *moby_spawn_us(s32, s32);
extern void moby_follow_parent(void *, void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern struct GuiseTalkerSpentRecord D_L22_00236640_003B4E48;
extern u8 moby_kill_counts_us[];
extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");

/* Initializes the talking creature: sets its draw and collision values, fills its pvars (turning,
   movement, damage and conversation settings), marks it already beaten if the level's kill table
   says so, creates the moby it holds when one is asked for, and picks the starting state. Always
   returns 0. */
s32 guise_talker_init_us(struct Moby *m) {
    struct GuiseTalkerVars *p;
    s32 id, b, c;

    m->update_dist = 64;
    m->scale = m->pclass->scale * 1.25f;
    p = m->pvar;
    if (rand_below_us(2)) {
        m->mode_flags |= 0x8000;
    }
    p->unk_4E0 = m->position;
    p->unk_4F0 = m->position;
    p->unk_448 = rand_range_signed_us(0.0f, 20.0f) * 0.017453292f;
    p->unk_170 = 17;
    p->unk_390 = 120;
    p->unk_394 = 200;
    p->unk_35C = 2.7925267f;
    p->unk_358 = -2.7925267f;
    p->unk_354 = 1.5707964f;
    p->unk_1A8 = 4;
    p->unk_190 = 0.5f;
    p->unk_194 = 0.5f;
    p->unk_19C = 0.15f;
    p->unk_1D7 = 1;
    if (rand_below_us(2)) {
        p->unk_176 = 9;
        p->unk_1D3 = 17;
        p->unk_1D2 = 11;
    } else {
        p->unk_1D3 = 19;
        p->unk_176 = 10;
        p->unk_1D2 = 10;
    }
    p->unk_17C = 0.25f;
    p->unk_180 = 0.016666668f;
    p->unk_184 = 0.0069444445f;
    p->unk_188 = 0.0097222226f;
    p->unk_18C = 0.00055555557f;
    p->unk_1DA = 4;
    p->unk_1DB = 255;
    p->unk_1A9 = 1;
    p->unk_1D8 = 0;
    p->unk_1D9 = 0;
    p->unk_1A0 = m->position.z - 10.0f;
    p->unk_7C = 1.0f;
    p->unk_70 = 0.5f;
    p->unk_74 = 0.25f;
    p->unk_78 = 0.65f;
    p->unk_80 = 1.553343f;
    p->unk_A0 = 0.17453292f;
    p->unk_9C = 0.0013888889f;
    p->unk_A4 = 0.3f;
    walker_set_params(m, 0.0022222223f, 0.041666668f, 0.0034906587f, 0.104719765f);
    p->damage.unk_28 = 20;
    p->damage.unk_2A = 14;
    if (p->damage.max_health == 0) {
        p->damage.health = 1.0f;
        p->damage.max_health = 1;
    }
    id = m->uid;
    if (D_L22_00236640_003B4E48.spent[(s16)id] || (b = moby_kill_counts_us[((s16)id >> 1) + (level_current_us << 10)], b = (id & 1) ? (b >> 4) & 7 : b & 7)) {
        p->damage.life_state = 1;
    } else {
        p->damage.life_state = 3;
    }
    p->damage.unk_09 = 1;
    p->damage.aim_height = 0.5f;
    if (level_current_us == 22) {
        p->damage.unk_34 = 0;
        p->damage.unk_0F = 0;
    }
    p->timer_450 = 0;
    p->unk_4AC = -1;
    p->timer_454 = 0;
    p->unk_458 = 0;
    p->unk_45C = 0;
    p->unk_490 = 0;
    p->unk_494 = 0;
    p->unk_498 = 0;
    p->unk_49C = 0;
    p->unk_4A0 = 0;
    p->unk_4A4 = 0;
    p->unk_460 = 0;
    p->unk_480 = 0;
    p->unk_484 = 0;
    p->child = 0;
    p->unk_47C = 0;
    id = m->uid;
    if (D_L22_00236640_003B4E48.spent[(s16)id] || (c = moby_kill_counts_us[((s16)id >> 1) + (level_current_us << 10)], (id & 1) ? (c >> 4) & 7 : c & 7)) {
        (p->unk_4A0)++;
    }
    if (p->unk_488) {
        p->child = moby_spawn_us(0x1A3C, 128);
        if (p->child) {
            moby_follow_parent(p->child, m);
            p->child->update_dist = 0;
            p->child->draw_dist = m->draw_dist;
            p->child->collision = 0;
            p->child->mode_flags |= 2;
        }
    }
    rand_below_us(10);
    if (p->unk_470 != -1) {
        moby_anim_blend_us(m, 0, rand_below_us((*(u8 **)&m->pclass->sequences[0])[0x10]), 0);
        moby_set_state(m, 1, 0);
    } else {
        moby_anim_blend_us(m, 0, rand_below_us((*(u8 **)&m->pclass->sequences[0])[0x10]), 0);
        moby_set_state(m, 4, 1);
    }
    return 0;
}
/* localdecomp:end func_L22_003B4E48 */
