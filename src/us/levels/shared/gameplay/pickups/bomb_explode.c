#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "common.h"
#include "structs/gameplay_types.h"
#include "structs/globals_camera.h"

/* localdecomp:start func_L01_002FA220 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ s32 c[6];
} BombFireballColors;
extern BombLightTemplate D_L01_002BE860_002FA220;
extern BombFireballColors D_L01_001DC358_002FA220;
extern BombFireballColors bomb_fireball_end_colors_us;
extern struct CameraTransform D_L01_001E2AC0_002FA220;
extern u8 ball_touched_mobys_us[];
/* Explodes a bomb: deals blast damage, puts it in state 1, throws debris, fireballs and shock
   effects around the surface normal, plays its sound and spawns a light. Probably also shakes the
   camera, more strongly the nearer it is. */
void bomb_explode_us(struct Moby *self, f32 *dir, f32 *axis) {
    extern void vec_scale_us(f32 *, f32 *, f32);
    extern f32 vec_length_us(void *);
    extern s32 ball_damage_us(u8 *, f32, s32, struct Moby *, s32);
    extern void blast_damage_apply(struct Moby *, vu0_v4 *, u8 *, s32, s32, s32, f32, s32, s32, s32, f32, f32);
    extern f32 rand_range_us(f32, f32);
    extern f32 vec3_dot_us(f32 *, f32 *);
    extern void vec_set_length_us(void *, void *, f32);
    extern s32 rand_int_us(s32, s32);
    extern s32 rand_below_us(s32);
    extern void clamp_vector_length(f32 *, f32 *, f32);
    extern s32 colour_swap_channels(s32, s32);
    extern void particle_spawn_fireball(u8 *, f32 *, s32, s32, f32, s32, s32, f32, s32, s32);
    extern u8 *explosion_l01_dome_spawn(struct Moby *, u8 *, f32 *, s32, f32, s32, s32, s32, s32);
    extern void swap_color_channel_words(s32 *, s32 *, s32 *, s32);
    extern s32 moby_play_sound_us(s32, s32, void *);
    extern void light_moby_spawn(void *, u8 *, s32, s32);
    extern u8 *debris_piece_spawn_us(vu0_q *, vu0_q *, s32, s32, s32, s32);
    BombLightTemplate params;
    vu0_v4 v60, v70, v80, v90;
    BombFireballColors colsA, colsB;
    s32 r1, g1, b1;
    s32 r2, g2, b2;
    struct BombExplodeVars *vars;
    f32 scale;
    f32 dist, twice, speed, force, dot;
    s32 i, n, hit, count, ca, cb, na;

    params = D_L01_002BE860_002FA220;
    vars = self->pvar;
    scale = 2.0f;
    vec_scale_us(dir, dir, scale);
    vec_sub_ba(&v60, &*(vu0_v4 *)&D_L01_001E2AC0_002FA220.pos, &self->position);
    dist = vec_length_us(&v60);
    hit = ball_damage_us(&self->position, 1.0f, 0x10, self, 0);
    v80 = self->position;
    blast_damage_apply(self, &v80, ball_touched_mobys_us, hit, 0, 0x01030000, 1.0f, 2, 1, -1, 1.0f, 1.0f);
    self->state = 1;
    for (i = 0; i < 10; i++) {
        *(vu0_q *)&v90 = 0;
        v90.x = rand_range_us(-1.0f, 1.0f);
        v90.y = rand_range_us(-1.0f, 1.0f);
        v80 = v90;
        dot = vec3_dot_us((f32 *)&v80, axis);
        vec_set_length_us(&v70, axis, dot);
        vec_sub_ab(&v80, &v80, &v70);
        vec_set_length_us(&v70, axis, rand_range_us(0.0f, 1.0f));
        vec_add_ab(&v80, &v80, &v70);
        vec_set_length_us(&v80, &v80, scale * rand_range_us(3.5f, 6.5f) * 0.016666668f);
        vec_add_ab(&v80, &v80, dir);
        debris_piece_spawn_us(&self->position, (vu0_q *)&v80, rand_int_us(60, 120), 0, 1, 0);
    }
    twice = dist + dist;
    for (n = 0; n < 4; n++) {
        *(vu0_q *)&v90 = 0;
        v90.x = rand_range_us(-1.0f, 1.0f);
        v90.y = rand_range_us(-1.0f, 1.0f);
        v80 = v90;
        dot = vec3_dot_us((f32 *)&v80, axis);
        vec_set_length_us(&v70, axis, dot);
        vec_sub_ab(&v80, &v80, &v70);
        vec_set_length_us(&v70, axis, rand_range_us(0.0f, 1.0f));
        vec_add_ab(&v80, &v80, &v70);
        vec_set_length_us(&v80, &v80, scale * rand_range_us(6.5f, 10.0f) * 0.016666668f);
        vec_add_ab(&v80, &v80, dir);
        debris_piece_spawn_us(&self->position, (vu0_q *)&v80, rand_int_us(60, 90), 1, 1, 0);
    }
    *(vu0_q *)&v90 = 0;
    v90.x = rand_range_us(-1.0f, 1.0f);
    v90.y = rand_range_us(-1.0f, 1.0f);
    v90.z = rand_range_us(-1.0f, 1.0f);
    v60.z = v60.z + dist * 0.5f;
    v80 = v90;
    vec_set_length_us(&v80, &v80, dist / 5.0f * 0.016666668f);
    vec_set_length_us(&v60, &v60, twice * 0.016666668f);
    vec_add_ab(&v80, &v80, &v60);
    clamp_vector_length((f32 *)&v80, (f32 *)&v80, 0.16666667f);
    debris_piece_spawn_us(&self->position, (vu0_q *)&v80, rand_int_us(60, 90), 1, 1, 0);
    if (dist < 6.0f) {
        count = (s32)dist + 1;
    } else {
        count = 4;
    }
    twice = 0.0f;
    if (dist < 7.0f) {
        twice = 7.0f - dist;
    }
    for (i = 0; i < count; i++) {
        force = scale;
        speed = scale * rand_range_us(8.0f, 10.0f);
        speed *= 0.016666668f;
        force *= 400000.0f;
        colsA = D_L01_001DC358_002FA220;
        colsB = bomb_fireball_end_colors_us;
        speed -= twice * 0.016666668f;
        ca = colour_swap_channels(colsA.c[rand_below_us(6)], 1);
        cb = colour_swap_channels(colsB.c[rand_below_us(6)], 1);
        na = rand_int_us(15, 20);
        particle_spawn_fireball(&self->position, dir, ca, cb, force, na, rand_int_us(25, 30), speed, 0, 0);
    }
    if (dist > 9.0f) {
        f32 size = scale * 4.0f;
        explosion_l01_dome_spawn(self, &self->position, dir, 15, size, 0x7F, 0x7F, 0x7F, 0x20);
        r1 = 0x7F;
        g1 = 0x20;
        b1 = 0;
        swap_color_channel_words(&r1, &g1, &b1, 1);
        explosion_l01_dome_spawn(self, &self->position, dir, 24, size, (u8)r1, (u8)g1, (u8)b1, 0x20);
    }
    r2 = 0x7F;
    g2 = 0x3F;
    b2 = 0;
    swap_color_channel_words(&r2, &g2, &b2, 1);
    explosion_l01_dome_spawn(self, &self->position, dir, 20, scale * 4.0f, (u8)r2, (u8)g2, (u8)b2, 0x30);
    r2 = 0x60;
    g2 = 0x10;
    b2 = 0;
    swap_color_channel_words(&r2, &g2, &b2, 1);
    explosion_l01_dome_spawn(self, &self->position, dir, 27, scale * 3.5f, (u8)r2, (u8)g2, (u8)b2, 0x40);
    r2 = 0x20;
    g2 = 0;
    b2 = 0;
    swap_color_channel_words(&r2, &g2, &b2, 1);
    explosion_l01_dome_spawn(self, &self->position, dir, 29, scale * 3.0f, (u8)r2, (u8)g2, (u8)b2, 0x20);
    vars->unk_00 = 0;
    self->class_byte = 0;
    moby_play_sound_us(0, 0, self);
    {
        struct CameraTransform *cam = &D_L01_001E2AC0_002FA220;
        if (dist < 20.0f) {
            cam->shake = 0.4f - dist * 0.0175f;
        } else {
            cam->shake = 0.050000012f;
        }
    }
    D_L01_001E2AC0_002FA220.timer = 25;
    D_L01_001E2AC0_002FA220.timer_2C = 0;
    light_moby_spawn(&params, &self->position, 0, 0);
}
/* localdecomp:end func_L01_002FA220 */
