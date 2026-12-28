#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "vu0.h"
extern s32 random_next_us(void);
extern s32 rand_int_us(s32, s32);
extern void vec_scale_us(f32 *, f32 *, f32);
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_weapons.h"
#include "structs/weapon.h"
#include "structs/effects_types.h"
extern struct WeaponRow weapon_table_l01_us[];
extern void annihilator_missile_trail_us();
extern f32 rand_range_signed_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern u8 annihilator_weapon_row_us[];


/* localdecomp:start func_L01_00398688 */
extern struct ParticleTypeTextures particle_type_textures_us;
extern f32 hero_gravity_down_us[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ f32 length;
} AnnihilatorMissileTrailVars;

/* Lays the Annihilator missile's exhaust trail: spawns an ember every 0.15 units between the
   previous position and the current one, tinted blue on upgraded weapons. */
void annihilator_missile_trail_us(struct Moby *obj, vu0_q *position) {
    extern void vec_set_length_us(Vec4 *, Vec4 *, f32);
    extern f32 rand_range_signed_us(f32, f32);
    extern f32 rand_range_us(f32, f32);
    extern s32 rand_int_us(s32, s32);
    extern s32 random_next_us(void);
    extern u8 *particle_spawn_ember_us(void *, void *, s32, s32, u32, s32, f32, f32, f32, f32, f32);
    vu0_v4 origin, velocity, current, step;
    s32 count, kind, i;
    s32 life, texture, mode;
    u32 color;
    f32 speed;
    f32 drift;
    u8 *particle;
    u32 blue;
    f32 length;
    origin = *(vu0_v4 *)position;
    length = ((AnnihilatorMissileTrailVars *)obj->pvar)->length;
    current = origin;
    count = (s32)(length / 0.15f);
    vec_sub_ab(&step, (u8 *)obj+0x10, &origin);
    vec_set_length_us((Vec4 *)&step, (Vec4 *)&step, length / count);
    kind = weapon_table_l01_us[annihilator_weapon_row_us[0]].level;
    for (i=0; i<count; i++) {
        mode = (s32)rand_range_signed_us(1.0f,3.0f);
        drift = rand_range_us(0.2f,1.0f);
        vec_scale_us((f32 *)&velocity,hero_gravity_down_us,-(drift*NTSC_FRAME_TIME));
        life = rand_int_us(30,55);
        speed = rand_range_us(200.0f,1000.0f);
        if (random_next_us() & 2) {
            texture=64;
            color=0;
            speed+=speed;
        } else {
            blue = 0x104080;
            texture=80;
            color=0x7F7F7F;
            if (kind) color=blue;
        }
        particle=particle_spawn_ember_us(&current,&velocity,(life),texture,color,mode,31500.002f,speed,1.0f,0.0f,0.0f);
        vec_add_ab(&current,&current,&step);
        if (particle) {
            particle[2]=*particle_type_textures_us.id;
            particle[3]=texture==80?0x48:0x44;
        }
    }
}
/* localdecomp:end func_L01_00398688 */
