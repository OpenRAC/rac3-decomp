#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_weapons_records.h"

#include "vu0.h"
extern void vec_set_length_us(void *, void *, f32);
#include "vu0.h"
extern u8 zero_vector_mp_us[] __attribute__((section(".sdata")));
#include "vu0.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/globals_weapons.h"

/* localdecomp:start func_L39_0054EBC8 */
#include "vu0.h"


extern struct MpWeaponTable mp_weapon_table_us[];
extern u8 hero_value_decode_table_us[];
extern u8 coll_hit_point_mp_us[];
__asm__(".extern D_L39_00242AB0, 16");
extern s32 point_light_add_rgb_mp(void *, s32, f32, f32);
extern s32 hero_weapon_upgraded_mp_us(u8 *, s32);
extern void ball_damage_pushed(void *, void *, s32, f32, f32, f32, s32, s32, s32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern f32 vec_length_us(void *);
extern u8 *sniper_shot_spawn_mp_us(void *, void *, void *, s32, s32, s32, s32);
extern void moby_point_position_us(void *, s32, void *);
extern void rand_direction_us(void *, f32, f32);
extern s32 rand_int_mp_us(s32, s32);
extern void particle_spawn_moving_ray(void *, void *, s32, f32, f32, f32, f32, s32, s32, s32, s32);
extern u8 *particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern u8 *particle_spawn_burst(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 a3, s32 spin,
                             void *velocity, s32 t2, s32 t3, s16 arg8, s32 arg9);

typedef struct {
    /* 0x00 */ u8 pad_00[0xB8];
    /* 0xB8 */ u8 *unk_B8;
} FluxRifleFireMpData;


/* Fires a Flux Rifle shot from pos: muzzle light, damage around the muzzle, the shot itself
   (ending at a wall that is between gun and muzzle) and, unless the local player is scoped,
   muzzle particles. */
void flux_rifle_fire_mp_us(struct Moby *self, u8 *pos, s32 a2, s32 a3, s32 a4) {
    vu0_v4 dir;
    vu0_v4 tmp;
    struct FluxRifleFireVars *obj;
    u8 *o;
    u8 *p;
    FluxRifleFireMpData *r;
    s32 x;
    s32 i;
    s32 j;

    obj = self->pvar;
    o = obj->ratchet;
    obj->unk_10 = point_light_add_rgb_mp(pos, 0xFF0000FF, 10.0f, 0.0f);
    obj->unk_14 = 0x1E;
    {
        s32 id = 3;
        struct MpWeaponTable *e;

        if (hero_weapon_upgraded_mp_us(o, id)) {
            e = &mp_weapon_table_us[mp_weapon_table_us[id].mp_weapon_index2];
        } else {
            e = &mp_weapon_table_us[id];
        }
        ball_damage_pushed(self, pos, 0x110001, 0.3f, e->damage, 1.0f, 0, 1, 0);
    }
    {
        s32 id = 3;
        struct MpWeaponTable *e;

        if (hero_weapon_upgraded_mp_us(o, id)) {
            e = &mp_weapon_table_us[mp_weapon_table_us[id].mp_weapon_index2];
        } else {
            e = &mp_weapon_table_us[id];
        }
        vec_set_length_us(&dir, &obj->unk_40, e->unk_24 * 0.0166666675f);
    }
    p = o + 0x19E4;
    if (o[0x1A14] != 0 && (({
            u8 *b;
            s32 n;
            s32 m;
            s32 k;
            s32 v;

            if (o[0x19E4] == 0) {
                v = 0;
            } else {
                n = o[0x19E4];
                m = n + 1;
                k = ((s32)p - n) & 7;
                b = (u8 *)&tmp;
                for (i = 0; i < 40; i += 5) {
                    *b++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
                }
                ((u32 *)&tmp)[0] ^= (u32)(o + 0x19E4);
                ((u32 *)&tmp)[1] ^= ((u32 *)&tmp)[0];
                v = ((u32 *)&tmp)[1];
            }
            v;
        }) ^ 0x1D) == 0) {
        r = sniper_shot_spawn_mp_us(pos, &dir, obj->ratchet, a2, 1, a3, 0);
        if (r) {
            r->unk_B8 = self;
        }
    } else {
        if (coll_line_us(&self->position, pos, 0, ((struct MpHero *)obj->ratchet)->unk_424, 0)) {
            a4 = 0;
            vec_sub_ba(&tmp, coll_hit_point_mp_us, &self->position);
            vec_set_length_us(&tmp, &tmp, vec_length_us(&tmp) - 0.05f);
            vec_add_ba(pos, &tmp, &self->position);
        }
        r = sniper_shot_spawn_mp_us(pos, &dir, obj->ratchet, a2, 0, a3, a4);
        if (r) {
            r->unk_B8 = self;
        }
    }
    {
        u8 *b;
        s32 n;
        s32 m;
        s32 k;

        if (o[0x19E4] == 0) {
            x = 0;
        } else {
            n = o[0x19E4];
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)&tmp;
            for (i = 0; i < 40; i += 5) {
                *b++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
            }
            ((u32 *)&tmp)[0] ^= (u32)p;
            ((u32 *)&tmp)[1] ^= ((u32 *)&tmp)[0];
            x = ((u32 *)&tmp)[1];
        }
    }
    if ((x ^ 0x1D) != 0 || o[0x1A14] == 0) {
        vu0_v4 vel;

        moby_point_position_us(self, 0, &tmp);
        for (j = 0; j < 10; j++) {
            rand_direction_us(&vel, 0.0833333358f, 0.166666672f);
            particle_spawn_moving_ray(&tmp, &vel, rand_int_mp_us(10, 25), 0.075f, 0.25f, 0.5f, 0.5f,
                              0x80408020, 0xFF00, 0, 0);
        }
        particle_spawn_sparkle(&tmp, 0xE, 3.5f, 0.1f, 0xBF408020, 2, 1, zero_vector_mp_us, 0.0f, 1);
        particle_spawn_sparkle(&tmp, 0xE, 2.5f, 0.1f, 0xBF406020, 2, -1, zero_vector_mp_us, 0.0f, 1);
        particle_spawn_sparkle(&tmp, 0xE, 1.75f, 0.1f, 0xC0FFFFFF, 2, 1, zero_vector_mp_us, 0.0f, 1);
        particle_spawn_sparkle(&tmp, 0xE, 1.25f, 0.1f, 0xB0FFFFFF, 2, -1, zero_vector_mp_us, 0.0f, 1);
        particle_spawn_burst((u8 *)&tmp, 0x14, 0.71999997f, 0.56f, 0x46787878, 2, 2, zero_vector_mp_us, 0, 2, 6, 1);
        particle_spawn_burst((u8 *)&tmp, 0x14, 1.36f, 0.56f, 0x46787878, 2, -1, zero_vector_mp_us, 1, 2, 6, 1);
        particle_spawn_burst((u8 *)&tmp, 0x14, 1.6f, 1.2f, 0x2D787878, 2, 1, zero_vector_mp_us, 1, 2, 6, 1);
    }
}
/* localdecomp:end func_L39_0054EBC8 */
