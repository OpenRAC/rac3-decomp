#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"

#include "vu0.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L01_004488B8 */
extern SmallBlastColors D_L01_001D7BF8_004488B8;
extern SmallBlastColors D_L01_001D7C10_004488B8;
extern BlastPiecesSpawnSmallBlastLight small_blast_light_us;
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern void particle_spawn_fireball(struct SmallBlastPos *, vu0_v4 *, s32, s32, f32, s32, s32, s32, s32, f32);
extern void explosion_dome_spawn_us(struct Moby *, struct SmallBlastPos *, vu0_v4 *, s32, s32, s32, s32, s32, f32);
extern s8 moby_play_sound_us(s32, s32, s32);
extern void light_moby_spawn(u8 *, struct SmallBlastPos *, s32, s32);

/*
 * Spawns a small blast at the given place: three random fireball particles, two
 * explosion_dome_spawn domes and a sound on the given moby, and a light_moby_spawn light when a
 * light value is given.
 */
void small_blast_spawn_us(struct Moby *mob, struct SmallBlastPos *pos, s32 snd, f32 scale, f32 light) {
    vu0_v4 col;
    SmallBlastColors a;
    SmallBlastColors b;
    s32 i;
    f32 size;
    f32 speed;
    s32 *pa;
    s32 *pb;
    s32 x;

    qzero(&col);
    for (i = 0; i < 3; i++) {
        speed = rand_range_us(8.0f, 10.0f) * 0.016666668f;
        size = scale * 400000.0f;
        a = D_L01_001D7BF8_004488B8;
        b = D_L01_001D7C10_004488B8;
        pa = &a.v[rand_below_us(6)];
        pb = &b.v[rand_below_us(6)];
        x = rand_int_us(15, 20);
        particle_spawn_fireball(pos, &col, *pa, *pb, size, x, rand_int_us(25, 30), 0, 0, speed * scale);
    }
    if (mob != 0) {
        explosion_dome_spawn_us(mob, pos, &col, 20, 0x7F, 0x40, 0, 0x30, scale * 4.0f);
        explosion_dome_spawn_us(mob, pos, &col, 29, 0x60, 0x20, 0, 0x20, scale * 3.0f);
        if (mob->state != 0xFE) {
            if (mob->state != 0xFD) {
                if (snd != -1) {
                    moby_play_sound_us(snd, 0, (s32)mob);
                }
            }
        }
    }
    if (light != 0.0f) {
        if (0.0f < light) {
            small_blast_light_us.g = light;
            small_blast_light_us.b = light;
            small_blast_light_us.r = light;
        } else {
            small_blast_light_us.g = 13.0f;
            small_blast_light_us.b = 13.0f;
            small_blast_light_us.r = 13.0f;
        }
        light_moby_spawn((u8 *)&small_blast_light_us, pos, 0, 0);
    }
}
/* localdecomp:end func_L01_004488B8 */
