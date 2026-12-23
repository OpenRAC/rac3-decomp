#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_10.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L10_003BABB8 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3BABB8;
typedef struct {
    s32 period;
    f32 strength;
    s32 chance;
    s32 timer;
    s32 count;
    s32 dist;
} EscapeExplosionVars;
extern u8 story_flags[];
extern u8 escape_explosion_view_plane[];
extern void mat3_from_euler_vu0(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern s32 timer_tick(void *);
extern s32 rand_int(s32, s32);
extern s32 point_in_front_of_plane(void *, void *, void *);
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern void explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_random_direction_length(void *, f32, f32);
extern s32 colour_lerp(s32, s32, f32);
extern s32 particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);

/* While the escape is under way, sets off effects around the moby at random intervals when it
   passes a view or range check: sometimes an explosion, always a spray of falling colored
   sparks. */
void escape_explosions_update(u8 *moby) {
    EscapeExplosionVars *pvars = *(EscapeExplosionVars **)(moby + 0x68);
    V4_3BABB8 spark_velocity;
    V4_3BABB8 spark_accel;
    V4_3BABB8 offset;
    s32 i;
    s16 a;
    s16 b;
    s16 c;
    f32 size;
    s32 color;

    if (story_flags[2] == 0 || story_flags[0x7A] != 0) {
        return;
    }
    switch (moby[0x20]) {
    case 0:
        mat3_from_euler_vu0(moby + 0xC0, moby + 0xF0);
        moby_set_state(moby, 1, -1);
    case 1:
        if (timer_tick(&pvars->timer) == 0) {
            return;
        }
        pvars->timer = (rand_int(pvars->period >> 1, pvars->period << 1) * 5 + 2) / 6;
        if (point_in_front_of_plane(moby + 0x10, escape_explosion_view_plane, escape_explosion_view_plane + 0x20) == 0) {
            return;
        }
        if (rand_below(pvars->chance - 1) == 0) {
            size = pvars->strength * rand_range(0.5f, 2.0f);
            a = rand_below(2);
            b = rand_below(2);
            c = rand_below(2);
            explosion_spawn(moby + 0x10, 1, 5, 5, 5, 5, 0x14, 1, size, 0.0f, 0.0f, 0.0f,
                              0, a, b, c, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby_play_sound(1, 0, moby);
        } else {
            moby_play_sound(0, 0, moby);
        }
        for (i = 0; i < pvars->count; i++) {
            vec_set_length(&spark_velocity, moby + 0xC0, -((f32)pvars->dist * 0.020000001f));
            vec_random_direction_length(&offset, 0.0f, (f32)pvars->dist * 0.65f * 0.020000001f);
            vec_add_ab(&spark_velocity, &spark_velocity, &offset);
            spark_velocity.w = pvars->strength * rand_range(0.1f, 0.4f);
            qzero(&spark_accel);
            spark_accel.z = -(rand_range(9.8f, 19.6f) * 0.00040000002f) * 150.0f;
            vec_add_ab(&spark_accel, &spark_accel, &spark_velocity);
            color = colour_lerp(0x804080FF, 0x80F02050, rand_range(0.0f, 1.0f));
            particle_spawn_three_phase(moby + 0x10, &spark_velocity, &spark_accel, color, color & 0xFFFFFF, 5, 0x64, 0x32, 0x1003C);
        }
        break;
    }
}
/* localdecomp:end func_L10_003BABB8 */
