#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"
#include "vu0.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L01_0044BB30 */
extern SmallBlastColors small_blast_start_colors;
extern SmallBlastColors small_blast_end_colors;
extern BlastPiecesSpawnSmallBlastLight small_blast_light;
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern void particle_spawn_fireball(struct SmallBlastPos *, vu0_v4 *, s32, s32, f32, s32, s32, s32, s32, f32);
extern void explosion_dome_spawn(struct Moby *, struct SmallBlastPos *, vu0_v4 *, s32, s32, s32, s32, s32, f32);
extern s8 moby_play_sound(s32, s32, s32);
extern void light_moby_spawn(u8 *, struct SmallBlastPos *, s32, s32);

/* Spawns a small explosion at pos: three fireballs, and with a moby two domes and its sound; a
   non-zero light_radius also spawns a light (13 if negative). */
void small_blast_spawn(struct Moby *moby, struct SmallBlastPos *pos, s32 sound, f32 scale, f32 light_radius) {
    vu0_v4 velocity;
    SmallBlastColors start_colours;
    SmallBlastColors end_colours;
    s32 i;
    f32 size;
    f32 speed;
    s32 *pa;
    s32 *pb;
    s32 x;

    qzero(&velocity);
    for (i = 0; i < 3; i++) {
        speed = rand_range(8.0f, 10.0f) * 0.0200000014f;
        size = scale * 400000.0f;
        start_colours = small_blast_start_colors;
        end_colours = small_blast_end_colors;
        pa = &start_colours.v[rand_below(6)];
        pb = &end_colours.v[rand_below(6)];
        x = rand_int(12, 17);
        particle_spawn_fireball(pos, &velocity, *pa, *pb, size, x, rand_int(21, 25), 0, 0, speed * scale);
    }
    if (moby != 0) {
        explosion_dome_spawn(moby, pos, &velocity, 17, 0x7F, 0x40, 0, 0x30, scale * 4.0f);
        explosion_dome_spawn(moby, pos, &velocity, 24, 0x60, 0x20, 0, 0x20, scale * 3.0f);
        if (moby->state != 0xFE) {
            if (moby->state != 0xFD) {
                if (sound != -1) {
                    moby_play_sound(sound, 0, (s32)moby);
                }
            }
        }
    }
    if (light_radius != 0.0f) {
        if (0.0f < light_radius) {
            small_blast_light.g = light_radius;
            small_blast_light.b = light_radius;
            small_blast_light.r = light_radius;
        } else {
            small_blast_light.g = 13.0f;
            small_blast_light.b = 13.0f;
            small_blast_light.r = 13.0f;
        }
        light_moby_spawn((u8 *)&small_blast_light, pos, 0, 0);
    }
}
/* localdecomp:end func_L01_0044BB30 */

LINKER_REMNANT("asm/levels", func_L01_0044BDF0);
