#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L24_003B7820.c, which this file was cut from */
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* localdecomp:start func_L24_003B8278 */
#include "vu0.h"

typedef struct { s32 a; s32 b; } __attribute__((aligned(8))) V2_003B8278;

extern f32 bomb_game_grid_cell_size;
__asm__(".extern D_L24_001DD578, 16");
extern u8 *particle_texture_sets_museum[];
extern u8 zero_vector_phoenix_attack;
extern f32 vec_distance_xy(void *, void *);
extern void moby_set_colour(void *, s32, s32, s32);
extern s32 damage_queue_get(void *, s32, s32);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 timer_tick(void *);
extern void moby_remove(void *);
extern void vec_scale(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void coll_line_damage_skip_hero(void *, void *, void *, s32, s32, s32, s32, f32, f32);
extern f32 rand_range(f32, f32);
extern void vec3_lerp(void *, void *, void *, f32);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);

/* Bomb update. In state 2 it becomes solid once the owner has moved away, flashes while its fuse
   (+0xBC) runs down, shortened by a hit, then explodes; in state 4 it sends the blast out in
   four directions until its timer ends, then frees the owner's bomb slot and removes itself. */
void bomb_game_bomb_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *owner;
    u8 **slots;
    s32 i;
    u8 fuse;

    switch (moby[0x20]) {
    case 2:
        if (*(u8 **)(moby + 0xB8) != 0) {
            if (vec_distance_xy(moby + 0x10, *(u8 **)(moby + 0xB8) + 0x10) >= bomb_game_grid_cell_size) {
                *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
            }
        }
        if (moby[0xBC] == 0) {
            moby[0xBC] = 0x56;
            *(V2_003B8278 *)pvars = *(V2_003B8278 *)(moby + 0x38);
            ((V2_003B8278 *)pvars)->a = ((V2_003B8278 *)(moby + 0x38))->a;
            ((V2_003B8278 *)pvars)->b = 0x15;
        }
        fuse = moby[0xBC];
        if (fuse % 50 >= 34 || fuse < 12) {
            moby_set_colour(moby, 200, 64, 64);
        } else {
            *(V2_003B8278 *)(moby + 0x38) = *(V2_003B8278 *)pvars;
        }
        if (damage_queue_get(moby, -1, 0) != 0 && moby[0xBC] >= 7) {
            moby[0xBC] = 6;
        }
        if (moby[0xBC] == 1) {
            *(V2_003B8278 *)(moby + 0x38) = *(V2_003B8278 *)pvars;
            explosion_spawn(moby + 0x10, 0, 0x1E, 0x19, 0x19, 0x19, 0x19, 3, 1.0f, 0.0f, 0.0f, 0.0f,
                0, 1, 0, 0, 0, 1, 1, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            *(f32 *)(moby + 0x18) += 0.75f;
            moby[0x31] = 0;
            *(u16 *)(moby + 0x34) |= 1;
            moby_set_state(moby, 4, -1);
        }
        moby[0xA8] = 0xFF;
        moby[0xBC]--;
        break;
    case 4:
        if (timer_tick(pvars + 4) != 0) {
            s32 k;
            owner = *(u8 **)(moby + 0xB8);
            if (*(s16 *)(owner + 0xAA) == 0x1B5B) {
                slots = (u8 **)(*(u8 **)(owner + 0x68) + 0x910);
                for (k = 7; k >= 0; k--, slots++) if (*slots == moby) *slots = 0;
            }
            owner = *(u8 **)(moby + 0xB8);
            if (*(s16 *)(owner + 0xAA) == 0x1B97) {
                slots = (u8 **)(*(u8 **)(owner + 0x68) + 0x940);
                for (k = 7; k >= 0; k--, slots++) if (*slots == moby) *slots = 0;
            }
            owner = *(u8 **)(moby + 0xB8);
            if (*(s16 *)(owner + 0xAA) == 0x1B96) {
                slots = (u8 **)(*(u8 **)(owner + 0x68) + 0x130);
                for (k = 7; k >= 0; k--, slots++) if (*slots == moby) *slots = 0;
            }
            owner = *(u8 **)(moby + 0xB8);
            if (*(s16 *)(owner + 0xAA) == 0x1B9A) {
                slots = (u8 **)(*(u8 **)(owner + 0x68) + 0x170);
                for (k = 7; k >= 0; k--, slots++) if (*slots == moby) *slots = 0;
            }
            moby_remove(moby);
        } else {
            vu0_v4 axis;
            vu0_v4 reach_point;
            vu0_v4 blast_end;
            vu0_v4 spark_pos;
            f32 sign;
            s32 j;
            u8 *particle;

            i = 0;
            do {
                if (i == 0 || i == 1) *(u128_t *)&axis = *(u128_t *)(moby + 0xC0);
                else *(u128_t *)&axis = *(u128_t *)(moby + 0xD0);
                sign = -1.0f;
                if (i & 1) sign = 1.0f;
                vec_scale(&reach_point, &axis, sign);
                {
                s32 n2 = i + 1;
                vec_scale(&axis, &axis, *(f32 *)(pvars + 8) * sign);
                vec_add_ba(&blast_end, moby + 0x10, &axis);
                vec_add_ab(&reach_point, moby + 0x10, &reach_point);
                if (coll_line(moby + 0x10, &reach_point, 2, moby, 0) == 0) {
                    coll_line_damage_skip_hero(moby, moby + 0x10, &blast_end, 0x110000, 0, 1, 0, 10.0f, 2.5f);
                    for (j = 0; j < 30; j++) {
                        s32 n, m;
                        vec3_lerp(&spark_pos, moby + 0x10, &blast_end, rand_range(0.0f, 1.0f));
                        n = (rand_int(5, 10) * 5 + 2) / 6;
                        m = rand_int(-1, -3);
                        particle = particle_spawn_sprite(&spark_pos, &zero_vector_phoenix_attack, n, 0x204080, m, 0x50, 0, 168000.0f,
                            rand_range(1.4f, 1.6f) * 210000.0f, -0.00040000002f, 0);
                        if (particle != 0) particle[2] = particle_texture_sets_museum[0x68][rand_int(0, 3)];
                    }
                }
                i = n2;
                }
            } while (i < 4);
        }
        break;
    }
}
/* localdecomp:end func_L24_003B8278 */
