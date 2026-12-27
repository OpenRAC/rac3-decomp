#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/vidcomic/vidcomic_crawler_effects.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/particle.h"

/* declared by functions of L30_003468C8.c, which this file was cut from */
extern void vidcomic_ball_damage(struct Moby *, void *, int, int, int, int, f32, f32);

/* localdecomp:start func_L30_003477C8 */
#include "vu0.h"
extern s32 level_current;
extern vu0_v4 hero_position;
extern s32 vidcomic_point_in_view(void *, f32);
extern void vidcomic_crawler_spawn_flames(struct Moby *);
extern void vidcomic_crawler_spawn_debris(struct Moby *);
extern void moby_set_state(void *, s32, s32);
/* Common crawler step: in view it emits effects chosen by level (flame on levels 30 and 34,
   debris on 35), damages what it touches while searching or crawling, and switches to state 0x42
   once it leaves the view if flag bit 0 at pvars+0x68 is set. */
void vidcomic_crawler_effects(struct Moby *moby) {
    struct VidcomicCrawlerVars *pvars;
    vu0_v4 push;
    s32 level;

    pvars = moby->pvar;
    if (moby->state != 0x42 && vidcomic_point_in_view(&moby->position, 1.4f)) {
        level = level_current;
        if (level == 0x22 || level == 0x1E) {
            vidcomic_crawler_spawn_flames(moby);
            level = level_current;
        }
        if (level == 0x23) {
            vidcomic_crawler_spawn_debris(moby);
        }
    }
    if ((u8)(moby->state - 1) < 2) {
        vec_sub_ba(&push, &hero_position, &moby->position);
        vidcomic_ball_damage(moby, &push, 1, -1, (int)(&moby->position), 1, 20.0f, pvars->radius);
    }
    if (vidcomic_point_in_view(&moby->position, 1.5f) == 0 && moby->state == 2) {
        if (pvars->unk_68 & 1) {
            moby_set_state(moby, 0x42, -1);
        }
    }
}
/* localdecomp:end func_L30_003477C8 */

/* localdecomp:start func_L30_003478F0 */
#include "vu0.h"

extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 angle_wrap_front(f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 colour_lerp(f32, s32, s32);
extern f32 lerp(f32, f32, f32);
extern f32 cycle_phase_curve(s32, s32, s32, f32, f32, f32);
extern void vec_jitter_disc_xz(void *, f32);
extern void particle_emitter_update(void *, void *);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);

extern f32 crawler_phase_steps[] __attribute__((section(".sdata"))); __asm__(".extern D_L30_001DD150, 8");
extern s32 crawler_burst_count; __asm__(".extern D_L30_001DD0A0, 4");
extern s32 crawler_pulse_period; __asm__(".extern D_L30_001DD12C, 4");
extern s32 D_L30_001DD120; __asm__(".extern D_L30_001DD120, 4");
extern f32 crawler_burst_radius_max; __asm__(".extern D_L30_001DD0A4, 4");
extern f32 crawler_burst_radius_min; __asm__(".extern D_L30_001DD0A8, 4");
extern s32 crawler_burst_life_max; __asm__(".extern D_L30_001DD094, 4");
extern s32 crawler_burst_life_min; __asm__(".extern D_L30_001DD098, 4");
extern s32 crawler_burst_spin_range; __asm__(".extern D_L30_001DD09C, 4");
extern f32 crawler_burst_size_max; __asm__(".extern D_L30_001DD0AC, 4");
extern f32 crawler_burst_size_min; __asm__(".extern D_L30_001DD0B0, 4");
extern f32 D_L30_001DD088; __asm__(".extern D_L30_001DD088, 4");
extern f32 D_L30_001DD08C; __asm__(".extern D_L30_001DD08C, 4");
extern f32 crawler_burst_speed_max; __asm__(".extern D_L30_001DD0B8, 4");
extern f32 crawler_burst_speed_min; __asm__(".extern D_L30_001DD0BC, 4");
extern s32 crawler_burst_color_from; __asm__(".extern D_L30_001DD080, 4");
extern s32 crawler_burst_color_to; __asm__(".extern D_L30_001DD084, 4");
extern f32 crawler_burst_size_divisor; __asm__(".extern D_L30_001DD0B4, 4");
extern s32 D_L30_001DD07C; __asm__(".extern D_L30_001DD07C, 4");
extern s32 crawler_burst_blend_odds; __asm__(".extern D_L30_001DD184, 4");
/* a texture pick: which table and which byte in it */
typedef struct {
    /* 0x00 */ s32 idx;
    /* 0x04 */ s32 off;
} ParticleTexturePick;
extern ParticleTexturePick crawler_burst_texture_a;
extern ParticleTexturePick crawler_burst_texture_b;
extern s32 frame_counter;
__asm__(".extern D_L30_001DF2C0, 16");
extern u8 *crawler_particle_texture_table[];
extern u8 crawler_spray_emitter_003478F0[] __attribute__((section(".sdata")));

/* Advances three wrapping phases, then spawns a burst of spinning sprite particles around the
   crawler, thrown sideways relative to its heading with random texture and blend, and runs its
   particle emitter. */
void vidcomic_crawler_spawn_debris(struct Moby *moby) {
    struct VidcomicCrawlerVars *pvars;
    f32 *phase;
    f32 *phase_step;
    s32 i;
    s32 n;
    s32 life;
    s32 spin;
    s32 color;
    f32 t;
    f32 radius;
    f32 f;
    f32 g;
    f32 h;
    struct Particle *particle;
    vu0_v4 position __attribute__((aligned(16)));
    vu0_v4 velocity __attribute__((aligned(16)));

    pvars = moby->pvar;
    phase = (f32 *)pvars->phase;
    phase_step = crawler_phase_steps;
    for (i = 2; i >= 0; i--) {
        t = *phase + *phase_step++;
        *phase++ = t - cvtsw_asm(cvtws_asm(t));
    }
    for (n = 0; n < crawler_burst_count; n++) {
        qzero(&position);
        radius = lerp(crawler_burst_radius_min, crawler_burst_radius_max,
                          cycle_phase_curve(1, 0, 5, frame_counter + crawler_pulse_period + pvars->unk_54 - D_L30_001DD120,
                                            crawler_pulse_period, 1.0f));
        vec_jitter_disc_xz(&position, radius);
        f = radius * radius - position.x * position.x - position.z * position.z;
        f = sqrt_asm(f);
        position.y -= f;
        vec_add_ba(&position, &position, &moby->position);
        life = rand_int(crawler_burst_life_min, crawler_burst_life_max);
        spin = rand_int(-crawler_burst_spin_range, crawler_burst_spin_range);
        g = rand_range(crawler_burst_size_min, crawler_burst_size_max);
        h = rand_range(D_L30_001DD08C, D_L30_001DD088);
        f = rand_range(crawler_burst_speed_min, crawler_burst_speed_max) * pvars->speed;
        velocity.x = fast_cos(angle_wrap_front(pvars->angle + (pvars->unk_4C ? 1.5707963705062866f : -1.5707963705062866f))) * f;
        velocity.z = fast_sin(angle_wrap_front(pvars->angle + (pvars->unk_4C ? 1.5707963705062866f : -1.5707963705062866f))) * f;
        velocity.y = 0;
        color = colour_lerp(rand_range(velocity.y, 1.0f), crawler_burst_color_from, crawler_burst_color_to);
        particle = particle_spawn_spinning_sprite(&position, &velocity, life, spin, color, D_L30_001DD07C, g, g / crawler_burst_size_divisor, h, 0);
        if (particle != 0) {
            if (rand_int(0, 2) == 0) {
                particle->texture = crawler_particle_texture_table[crawler_burst_texture_a.idx][crawler_burst_texture_a.off];
            } else {
                particle->texture = crawler_particle_texture_table[crawler_burst_texture_b.idx][crawler_burst_texture_b.off];
            }
            if (rand_int(0, crawler_burst_blend_odds) == 0) {
                particle->blend = 0x44;
            } else {
                particle->blend = 0x48;
            }
        }
    }
    particle_emitter_update(crawler_spray_emitter_003478F0, moby);
}
/* localdecomp:end func_L30_003478F0 */

/* localdecomp:start func_L30_00347C20 */
#include "vu0.h"
/* `crawler_spray_scatter_radius` is read as an array element: a scalar at a fixed address would not conflict with the
 * position copy before it and its load would be scheduled above the sq. */
extern f32 crawler_spray_scatter_radius[1]; __asm__(".extern D_L30_001DD048, 4");
extern f32 crawler_spray_side_speed_min; __asm__(".extern D_L30_001DD078, 4");
extern f32 crawler_spray_side_speed_max; __asm__(".extern D_L30_001DD074, 4");
extern f32 crawler_spray_outward_speed_max; __asm__(".extern D_L30_001DD054, 4");
extern f32 crawler_spray_outward_speed_min; __asm__(".extern D_L30_001DD058, 4");
extern f32 crawler_spray_accel_min; __asm__(".extern D_L30_001DD044, 4");
extern f32 crawler_spray_accel_max; __asm__(".extern D_L30_001DD040, 4");
extern f32 crawler_spray_size_min; __asm__(".extern D_L30_001DD064, 4");
extern f32 crawler_spray_size_max; __asm__(".extern D_L30_001DD060, 4");
extern f32 crawler_spray_alpha; __asm__(".extern D_L30_001DD03C, 4");
extern f32 D_L30_001DD05C; __asm__(".extern D_L30_001DD05C, 4");
extern f32 crawler_spray_end_size_scale; __asm__(".extern D_L30_001DD068, 4");
extern f32 progress_ease_in(s32, s32, f32);

typedef struct {
    struct Moby *owner;
    void *system;
    s16 life;
    u16 flags;
    s16 threshold;
    u16 color;
    f32 speedX, speedY, speedZ, scale;
} CrawlerSprayParams;
typedef struct {
    u8 pad00[3];
    u8 kind;
    u32 color;
    u8 alpha;
    u8 pad09;
    s16 age;
    f32 size;
    vu0_v4 pos;
} CrawlerSprayParticle;

/* Update for the crawler's spray particles: on the first frame it is placed near the crawler
   with a sideways and outward velocity; after that it falls along its own acceleration while
   fading and resizing with age. */
void vidcomic_crawler_particle_update(u8 *arg0, u8 *arg1) {
    CrawlerSprayParticle *particle = (CrawlerSprayParticle *)arg0;
    CrawlerSprayParams *params = (CrawlerSprayParams *)arg1;
    struct Moby *owner;
    struct VidcomicCrawlerVars *pvars;
    void *system;
    vu0_v4 velocity, outward;
    f32 s, k, age_fraction, lo, x;

    if (params != 0) {
        owner = params->owner;
        system = params->system;
        pvars = *(u8 **)&owner->pvar;
        if (owner != 0) {
            if (pvars != 0 && system != 0) {
                if (params->flags & 1) {
                    particle->pos = owner->position;
                    vec_jitter_disc_xz(&particle->pos, crawler_spray_scatter_radius[0]);
                    s = rand_range(crawler_spray_side_speed_min, crawler_spray_side_speed_max) * pvars->speed;
                    velocity.x = fast_cos(angle_wrap_front(pvars->angle + (pvars->unk_4C ? 1.5707964f : -1.5707964f))) * s;
                    velocity.z = fast_sin(angle_wrap_front(pvars->angle + (pvars->unk_4C ? 1.5707964f : -1.5707964f))) * s;
                    velocity.y = 0;
                    k = rand_range(crawler_spray_outward_speed_min, crawler_spray_outward_speed_max);
                    outward.x = fast_cos(pvars->angle) * k;
                    outward.z = fast_sin(pvars->angle) * k;
                    outward.y = 0;
                    vec_add_ab(&velocity, &velocity, &outward);
                    params->speedX = velocity.x;
                    params->speedY = velocity.z;
                    params->speedZ = rand_range(crawler_spray_accel_min, crawler_spray_accel_max);
                    particle->kind = 0x49;
                    particle->color = 0x80000000;
                    params->scale = rand_range(crawler_spray_size_min, crawler_spray_size_max);
                }
                age_fraction = cycle_phase_curve(1, 0, 0, particle->age, params->life, 1.0f);
                params->speedY = params->speedY + params->speedZ;
                particle->pos.x = particle->pos.x + params->speedX;
                particle->pos.z = particle->pos.z + params->speedY;
                particle->color = (s32)(crawler_spray_alpha * (1.0f - age_fraction)) << 24;
                lo = (f32)(params->color & 0xFF);
                x = lo + (lo + D_L30_001DD05C * (f32)params->life * (f32)(params->color >> 8) * 0.00390625f);
                particle->alpha = (s32)lerp(lo, x, progress_ease_in(particle->age, params->life, 0.0f)) % 256;
                particle->size = params->scale * lerp(1.0f, crawler_spray_end_size_scale, age_fraction);
            }
        }
    }
}
/* localdecomp:end func_L30_00347C20 */

/* localdecomp:start func_L30_00347EF0 */
__asm__(".extern D_L30_001DD004, 4");
__asm__(".extern D_L30_001DD008, 4");
__asm__(".extern D_L30_001DD00C, 4");
__asm__(".extern D_L30_001DD04C, 4");
__asm__(".extern D_L30_001DD050, 4");
__asm__(".extern D_L30_001DD06C, 4");
__asm__(".extern D_L30_001DD070, 4");
__asm__(".extern D_L30_001DD12C, 4");
extern f32 crawler_base_radius;
extern f32 D_L30_001DD008;
extern s32 crawler_emitter_ready;
extern s32 D_L30_001DD04C;
extern s32 D_L30_001DD050;
extern f32 D_L30_001DD06C;
extern s32 D_L30_001DD070;
extern s32 crawler_pulse_period;
/* the record `particle_emitter_init` fills (its S_34B218) */
typedef struct {
    s16 unk_00;
    s16 unk_02;
    f32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    void *unk_14;
} CrawlerEmitterRecord;
extern CrawlerEmitterRecord crawler_spray_emitter __attribute__((section(".sdata")));
extern void moby_sounds_stop(void *, s32);
extern void particle_emitter_init(u8 *, s32, s32, f32, s32, void *);
extern void vidcomic_crawler_particle_update(u8 *, u8 *);

/* Initialises a crawler: scales its radius and speed by the moby's scale, gives it a random
   phase, turns its collision off and sets up its particle emitter once. */
void vidcomic_crawler_init(struct Moby *moby) {
    struct VidcomicCrawlerVars *pvars = moby->pvar;
    s32 t = crawler_pulse_period;
    f32 scale = moby->scale / moby->pclass->scale;
    f32 radius = crawler_base_radius * scale;
    f32 margin = D_L30_001DD008 * scale;
    f32 speed = pvars->speed * scale;
    pvars->radius = radius;
    pvars->speed = speed;
    pvars->margin = margin;
    pvars->unk_54 = rand_int(0, t);
    pvars->unk_64 = -1;
    moby->collision = 0;
    moby->mode_flags = (moby->mode_flags | 0x41) & ~0x1000;
    moby_sounds_stop(moby, 1);
    if (crawler_emitter_ready == 0) {
        crawler_emitter_ready = 1;
        particle_emitter_init((u8 *)&crawler_spray_emitter, D_L30_001DD04C, D_L30_001DD050, D_L30_001DD06C, D_L30_001DD070, vidcomic_crawler_particle_update);
    }
}
/* localdecomp:end func_L30_00347EF0 */

/* localdecomp:start func_L30_00347FC8 */
#include "vu0.h"


extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 vec_distance(void *, void *);
extern vu0_v4 crawler_coll_hit_point;

/* Moves the crawler along the surface: travels at right angles to its heading, and if a wall is
   ahead stops short of it and turns its heading by 90 degrees. */
void vidcomic_crawler_crawl(struct Moby *moby) {
    struct VidcomicCrawlerVars *pvars = moby->pvar;
    vu0_v4 ahead;
    vu0_v4 step;
    vu0_v4 c;
    vu0_v4 d;

    ahead.x = fast_cos(angle_wrap_front(pvars->angle + (pvars->unk_4C ? 1.5707964f : -1.5707964f))) * pvars->radius;
    ahead.z = fast_sin(angle_wrap_front(pvars->angle + (pvars->unk_4C ? 1.5707964f : -1.5707964f))) * pvars->radius;
    ahead.y = 0.0f;
    c = ahead;
    vec_set_length(&ahead, &ahead, pvars->radius);
    vec_set_length(&step, &ahead, pvars->speed);
    vec_set_length(&d, &ahead, pvars->radius + pvars->radius);
    vec_add_ba(&c, &ahead, &step);
    vec_add_ab(&ahead, &moby->position, &ahead);
    vec_add_ab(&c, &moby->position, &c);
    vec_add_ab(&d, &moby->position, &d);
    if (coll_line(&ahead, &c, 0x12, moby, 0)) {
        vec_set_length(&step, &step, vec_distance(&ahead, &crawler_coll_hit_point));
        pvars->angle = pvars->angle + (pvars->unk_4C ? 1.5707964f : -1.5707964f);
    }
    vec_add_ab(&moby->position, &moby->position, &step);
}
/* localdecomp:end func_L30_00347FC8 */
