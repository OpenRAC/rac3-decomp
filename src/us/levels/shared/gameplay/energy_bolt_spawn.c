#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L39_00541A58 */
extern struct Moby *moby_spawn_us(s32, s32);
extern f32 vec_length_us(void *);
extern f32 vec_length_xy_us(void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern void mat3_from_euler_vu0_us(void *, void *);
extern f32 rand_range_mp_us(f32, f32);
extern u8 *particle_spawn_sparkle(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind, s32 spin, void *velocity, f32 unk, s32 delay);
extern void moby_play_sound_mp(s32, s32, s32);
extern u8 zero_vector_mp_us[8];
__asm__(".extern D_L39_0024AF9C, 4");
__asm__(".extern D_L39_0024AFA0, 4");
__asm__(".extern D_L39_0024AFA4, 4");
__asm__(".extern D_L39_0024AFA8, 4");
extern s32 D_L39_0024AF9C;
extern s32 shotgun_upgraded_fire_delay;
extern s32 shotgun_flash_ticks;
extern s32 shotgun_upgraded_flash_ticks;

typedef struct {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ unsigned long unk_38;
} EnergyBoltSpawnData;


/* Fires an energy bolt (class 0xEA7) from a position with a velocity, turned to face along it,
   with two sparkles and the class's sound 0; returns the moby, or 0. color_set 1 picks the second
   pair of trail colors. */
struct Moby *energy_bolt_spawn_us(EnergyBoltSpawnData *a0, f32 f, f32 *v, vu0_q *a2, s32 a3, s32 a4, s32 a5, s32 a6) {
    struct Moby *o;
    struct EnergyBoltVars *r;
    f32 g;
    f32 h;
    s32 n;
    f32 z;
    unsigned long t;

    n = 10;
    o = moby_spawn_us(0xEA7, 0x80);
    if (o != 0) {
        o->update_dist = 0xFF;
        o->draw_dist = 0xFF;
        o->in_view = 1;
        o->state = 0;
        r = o->pvar;
        t = a0->unk_38;
        o->light = t;
        *(vu0_q *)&o->position = *a2;
        *(vu0_q *)&r->push = *(vu0_q *)v;
        *(u8 * *)&r->source = a0;
        r->damage = f;
        r->unk_20 = 0.15f;
        o->mode_flags |= 0x208;
        r->damage_flags = a3;
        r->skip_source = a4;
        r->unk_34 = a5;
        h = vec_length_us(v) * 0.8f;
        r->phase_step = h;
        r->unk_38 = -h;
        o->rotation.z = angle_add_us(fast_atan2_us(v[0], v[1]), DEG_TO_RAD(90.0f));
        o->rotation.x = -fast_atan2_us(vec_length_xy_us(v), v[2]);
        mat3_from_euler_vu0_us(o->matrix, &o->rotation);
        o->mode_flags |= 0x100;
        o->opacity = 0x80;
        o->scale = 0.0725f;
        r->counter = 0;
        g = rand_range_mp_us(1.5f, 3.0f);
        switch (a6) {
        case 1: {
            s32 x = shotgun_flash_ticks;
            s32 y = shotgun_upgraded_flash_ticks;
            r->unk_40 = x;
            r->unk_44 = y;
            r->spin = x;
            break;
        }
        case 0:
        default: {
            s32 c0 = D_L39_0024AF9C;
            s32 c1 = shotgun_upgraded_fire_delay;
            r->unk_40 = c0;
            r->unk_44 = c1;
            r->spin = 0x80803010;
            break;
        }
        }
        r->extra = a6;
        z = 0.0f;
        particle_spawn_sparkle(&o->position, 15, g * 0.3f, g, r->spin, 0, n, zero_vector_mp_us, z, 0);
        particle_spawn_sparkle(&o->position, 15, g * 0.04f, g * 0.4f, -1, 1, -n, zero_vector_mp_us, z, 0);
        moby_play_sound_mp(0, 0, (s32)o);
    }
    return o;
}
/* localdecomp:end func_L39_00541A58 */
