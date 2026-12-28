#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/particle.h"

#include "vu0.h"
extern f32 rand_range_mp_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
typedef struct ProjectileGlowPvars {
    u8 pad0[0x10];
    f32 unk_10;
    u8 pad14[0xC];
    s32 unk_20;
    f32 unk_24;
} ProjectileGlowPvars;
extern f32 vec_length_us(ProjectileGlowPvars *);
#include "vu0.h"
#include "structs/shared_weapons_records.h"
extern void vec_scale_us(void *, void *, f32);
extern void vec_jitter_us(void *, f32);
extern s32 mp_rand_us(void);
extern f32 rand_range_signed_mp_us(f32, f32);
extern s32 rand_int_mp_us(s32, s32);
extern s32 rand_below_mp_us(s32);
extern struct Particle *particle_spawn_fire_smoke_us(void *, void *, u32, s32, s32, s32, s32, s32, f32, s32);
extern u8 particle_texture_table_mp_us[];
extern u8 *sparkle_textures_mp_us[];

/* localdecomp:start func_L39_005341F0 */
#include "vu0.h"
extern struct Particle *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x184];
    /* 0x184 */ u8 *unk_184;
} ProjectileEmberTrailData;


/* The other spark trail of the same projectile, used when its pvars word +0x20 is set (probably
   the upgraded shot): ember particles spaced about 0.1 apart from the previous position
   (prev_pos) to the current one (cur_pos), then one shrinking particle. Does nothing for a
   removed moby. */
void projectile_ember_trail_us(void *moby, void *damage_info, void *prev_pos) {
    struct Moby *o = moby;
    vu0_v4 a = *(vu0_v4 *)damage_info;
    vu0_v4 b = *(vu0_v4 *)prev_pos;
    vu0_v4 vel;
    vu0_v4 pos;
    vu0_v4 step;
    vu0_v4 v;
    struct ProjectileEmberTrailVars *m;
    u8 *p;
    ProjectileEmberTrailData *g;
    struct Particle *r;
    struct Particle *q;
    f32 len;
    f32 speed;
    s32 n;
    s32 i;
    s32 spin;
    s32 life;
    s32 alpha;
    s32 rgb;
    u32 col;

    if (o == 0 || o->state == 0xFE || o->state == 0xFD) {
        return;
    }
    m = o->pvar;
    p = m->player;
    len = vec_length_us((ProjectileGlowPvars *)m);
    n = (s32)(len / 0.1f);
    pos = b;
    vec_sub_ab(&step, &a, &b);
    vec_set_length_us(&step, &step, len / (f32)n);
    for (i = 0; i < n; i++) {
        g = particle_texture_table_mp_us;
        spin = (s32)rand_range_signed_mp_us(1.0f, 3.0f);
        speed = rand_range_mp_us(0.1f, 0.3f) * NTSC_FRAME_TIME;
        vec_scale_us(&vel, p + 0x250, -speed);
        life = rand_int_mp_us(3, 6);
        if (mp_rand_us() & 2) {
            alpha = 0x40;
            rgb = 0x407FFF;
        } else {
            alpha = 0x60;
            rgb = 0x4040FF;
        }
        r = particle_spawn_ember_us(&pos, &vel, life, alpha, rgb, spin, 42000.0f, 1000.0f, 1.0f, 0.0f, 0.0f);
        vec_add_ab(&pos, &pos, &step);
        if (r != 0) {
            if (rand_below_mp_us(2)) {
                r->texture = (g->unk_184)[4];
            } else {
                r->texture = (g->unk_184)[5];
            }
            r->blend = alpha == 0x40 ? 0x48 : 0x44;
        }
    }
    vec_scale_us(&v, m, -0.033333335f);
    vec_jitter_us(&v, 0.10000000894069672f);
    v.z += 0.05000000447034836f;
    col = rand_below_mp_us(2) ? 0x7F407FFF : 0x7F80DFFF;
    q = particle_spawn_fire_smoke_us(&o->position, &v, col, 0xFF, rand_int_mp_us(10, 0x14), 0, -1, -1, 94500.0f, 0);
    if (q != 0) {
        q->data.fire_puff.velocity.w = 0.0016666667070239782f;
        q->texture = *sparkle_textures_mp_us[0];
    }
}
/* localdecomp:end func_L39_005341F0 */
