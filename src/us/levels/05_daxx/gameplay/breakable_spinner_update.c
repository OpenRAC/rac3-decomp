#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "pvars/daxx.h"
#include "structs/daxx_records.h"
#include "structs/moby.h"

#include "vu0.h"

/* localdecomp:start func_L05_0035E150 */
typedef struct {
    /* 0x00 */ u8 pad[0x90];
    /* 0x90 */ f32 ang[4];
    /* 0xA0 */ s32 lo[4];
    /* 0xB0 */ s32 hi[4];
} BreakableSpinnerVars;
extern u8 *D_001DFC1C_sda;
__asm__(".extern D_001DFC1C_sda, 4");
extern s32 timer_tick_short_us(void *);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern s32 random_next_us(void);
extern void moby_set_state(void *, s32, s32);
extern s32 damage_queue_get(void *, s32, s32);
extern f32 moby_hit_damage_us(void *, s32);
extern void func_003BF4F8(void *, void *);
extern void vec_jitter_us(f32 *, f32);
extern void small_blast_spawn_us(void *, void *, s32, f32, f32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void crate_debris_spawn_us(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void moby_remove_us(void *);
extern void moby_colour_pulse_update_us(void *, void *);

/* Steps a thrown or orbiting moby that follows a parent moby: picks random turning and timers,
 * copies the parent's heading, and when the parent is gone or hit it spawns a small blast, debris
 * and a sound, then removes itself. */
void breakable_spinner_update_us(struct Moby *p) {
    struct BreakableSpinnerVars *q;
    struct BreakableSpinnerOther *e;
    BreakableSpinnerVars *qq;
    s32 k;
    s32 m;
    s32 h;
    s32 flag;
    s32 idx;
    s32 o;
    s32 r;
    f32 f0;
    f32 f21;
    f32 loc[4];
    f32 *lp;

    q = p->pvar;
    qq = (BreakableSpinnerVars *)q;
    if (p->state == 0) {
        k = q->link_id;
        if (k != -1) {
            e = D_001DFC1C_sda + (k << 8);
            if (e == 0 || e->unk_20 == 0xFE || e->unk_20 == 0xFD || e->unk_7C == 0 || q->unk_8E == 0) {
                q->link_id = -1;
            }
        }
        p->bangles = p->bangles | 1;
    }

    m = q->leader_id;
    if (m == -1 || (e = (struct BreakableSpinnerOther *)((m << 8) + (s32)D_001DFC1C_sda), e->unk_20 == 0xFE) || e->unk_20 == 0xFD) {
        q->leader_id = -1;
        if (p->state == 0 || timer_tick_short_us(&q->timer) != 0) {
            idx = rand_int_us(0, 3);
            o = idx << 2;
            f0 = qq->ang[idx] * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
            q->angle = f0;
            if (random_next_us() & 1) {
                q->angle = -q->angle;
            }
            r = rand_int_us(qq->lo[idx], qq->hi[idx]);
            q->timer = r;
            moby_set_state(p, 1, -1);
        }
        p->rotation.x = angle_add_us(p->rotation.x, q->angle);
    } else {
        p->rotation.x = e->rotation_x;
    }

    moby_set_state(p, 1, -1);
    flag = 0;
    h = damage_queue_get(p, -1, 0);
    f21 = moby_hit_damage_us(p, h);
    if (h != 0 && f21 != 0.0f) {
        p->rotation.y = rand_range_us(-DEG_TO_RAD(3.0f), DEG_TO_RAD(3.0f));
        func_003BF4F8(p, &q->pulse);
        f0 = q->damage.health - f21;
        q->damage.health = f0;
        if (f0 <= 0.0f) {
            q->damage.health = 0.0f;
            flag = 1;
        }
    }

    k = q->link_id;
    if (k != -1) {
        e = D_001DFC1C_sda + (k << 8);
        if (e == 0 || e->unk_20 == 0xFE || e->unk_20 == 0xFD || (e->unk_7C & q->unk_8E) == 0) {
            flag = 1;
            q->link_id = -1;
        }
    }

    if (flag != 0) {
        lp = loc;
        qzero(lp);
        vec_jitter_us(lp, 0.033333335f);
        small_blast_spawn_us(p, &p->position, -1, 0.5f, 13.0f);
        moby_play_sound_us(0, 0, p);
        crate_debris_spawn_us(p, 1, lp, 255, 180, 0, 0, 35, 0, 3, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        moby_remove_us(p);
    } else {
        moby_colour_pulse_update_us(p, &q->pulse);
        p->hit = 0xFF;
    }
}
/* localdecomp:end func_L05_0035E150 */
