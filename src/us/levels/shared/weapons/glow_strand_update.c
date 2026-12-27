#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"
#include "structs/particle.h"

/*
 * NTSC-U version of `glow_strand_update` in src/levels/shared/weapons/eruptor_blast_update.c.
 * Constants changed from PAL to NTSC-U: 4 -> 5.
 */
#include "vu0.h"

/* localdecomp:start func_L01_0038D640 */
#include "vu0.h"
extern s32 glow_strand_burst_timer_us[];
extern u8 D_L01_0038D7F8[];

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 unk_0C;
} GlowStrandUpdateData;

/* Updates a glow-strand effect moby: sets up its strands on the first frame, throws 10 fire
   streaks a frame from its position while a 5-frame timer runs and the word at +8 of its vars is
   0, and adds its draw callback. */
void glow_strand_update_us(struct Moby *obj) {
    extern void glow_strands_init_us(struct Moby *);
    extern s32 timer_tick_us(s32 *);
    extern f32 rand_range_us(f32, f32);
    extern struct Particle *particle_spawn_fire_streak(void *, void *);
    extern void vec_set_length_us(void *, void *, f32);
    extern void func_L01_004026A0_0038D640(void *, void *);
    vu0_v4 v;
    struct Particle *p;
    struct GlowVars *vars = obj->pvar;
    s32 i;
    if (!obj->state) {
        glow_strands_init_us(obj);
        obj->state = 1;
        glow_strand_burst_timer_us[0] = 5;
        vars->unk_04 = 0.5f;
    }
    if (!timer_tick_us(glow_strand_burst_timer_us) && !vars->unk_08) {
        u8 *pos = &obj->position;
        for (i = 9; i >= 0; i--) {
            v.x = rand_range_us(-0.3f, 0.3f) * vars->unk_04;
            v.y = rand_range_us(-0.3f, 0.3f) * vars->unk_04;
            v.z = rand_range_us(-0.3f, 0.3f) * vars->unk_04;
            v.w = 0.0f;
            p = particle_spawn_fire_streak(pos, &v);
            if (p) {
                GlowStrandUpdateData *q = &p->data.fire_streak.velocity;
                vec_set_length_us(&v, &v, 1.0f);
                __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                    : "=m"(p->position)
                    : "m"(obj->position), "m"(v) : "vf1", "vf2");
                p->data.fire_streak.tail = obj->position;
                q->unk_0C = 1.0f;
                p->position.w = 0.05f;
                p->data.fire_streak.tail.w = 0.25f;
            }
        }
    }
    func_L01_004026A0_0038D640(D_L01_0038D7F8, obj);
}
/* localdecomp:end func_L01_0038D640 */
