#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "vu0.h"
#include "structs/pad.h"
#include "structs/globals_weapons.h"
#include "structs/weapon.h"
#include "structs/moby.h"


/* localdecomp:start func_L01_003717A8 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    s32 timer;                 /* 0x20: frames to the next phase */
    s32 has_landing;                   /* 0x24 */
    s32 unk_28;                   /* 0x28: 1 once the glove is ready */
} HoloGloveVars;

extern struct Hero hero_us;
extern struct Pad *hero_pad_us;
extern u8 holo_glove_weapon_row_index_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern f32 game_camera_us[];
extern struct ParticleTypeTextures particle_type_textures_us;
extern f32 D_L01_002F4DBC[];

extern void lob_velocity(void *out, void *in, s32 a, s32 b, f32 c, f32 d, f32 e, f32 f);
extern s32 timer_tick_us(s32 *);
extern f32 vec_length_us(void *);
extern void vec_set_length_us(void *dst, void *src, f32 s);
extern s32 func_L01_0037B618_003717A8(void);
extern s32 ammo_use(s32, s32);
extern void moby_play_sound_us(s32, s32, void *);
extern void hero_fire_anim_us(s32);
extern void holo_shield_spawn_us(f32, void *, void *, void *);
extern void hero_fire_stop(void);
extern s32 throw_landing_find_us(f32 h, void *a, void *b, void *c, void *d, void *e, s32 f, s32 g);
extern f32 fast_atan2_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern f32 angle_add_us(f32 a, f32 b);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern s32 rand_int_us(s32, s32);
extern u8 *particle_spawn_sprite_us(void *a, void *b, s32 life, s32 colour, s32 c, s32 d, s32 e, f32 g, f32 h, f32 i, s32 f);
extern void holo_glove_marker_draw(u8 *moby);
extern void draw_callback_add(void *, u8 *);

/*
 * The Holo Shield Glove's update: phase 2 to throw, 1 for no ammo, 3 with none left; each frame it
 * also puffs sparks round the hand.
 */
void holo_glove_update_us(struct Moby *glove)
{
    HoloGloveVars *vars = *(HoloGloveVars **)&glove->pvar;
    f32 v[20];
    f32 *pos;
    s32 can_throw;
    u8 kind;
    struct WeaponRow *row;
    s32 i;
    s32 life;
    f32 yaw;
    f32 speed;

    moby_point_position_us(glove, 0, &v[0]);
    pos = &v[4];
    speed = 5.0f;
    if (hero_us.state == 0x1D)
        speed = 8.0f;
    lob_velocity(pos, &v[0], 0, 0, 1.5f, speed, 0.25f, 0.00305555575f);
    if (glove->in_view)
        D_L01_002F4DBC[0] = 0.10000000149011612f;
    can_throw = 1;
    if (hero_us.state == 0x1D) {
        if (timer_tick_us(&hero_us.aim_fire_delay) == 0)
            can_throw = 0;
    } else {
        hero_us.aim_fire_delay = 40;
    }
    row = weapon_table_l01_us + holo_glove_weapon_row_index_us[0];
    kind = row->level;
    if (kind == 3)
        *(s16 *)&glove->bangles = 7;
    if (kind == 2)
        *(s16 *)&glove->bangles = 3;
    else if (kind == 1)
        *(s16 *)&glove->bangles = kind;
    switch (glove->state) {
    case 0:
        glove->state = 1;
        vars->unk_28 = 1;
        vars->has_landing = 0;
    case 1:
        if ((hero_pad_us->pressed & hero_us.item_slots[0].fire_button) ||
            ((hero_pad_us->pressed & 8) && hero_us.state == 0x1D)) {
            if (hero_us.no_firing == 0 && can_throw) {
                if (func_L01_0037B618_003717A8() || vars->unk_28 == 0) {
                    moby_play_sound_us(3, 0, glove);
                } else if (ammo_use(-1, 1)) {
                    moby_play_sound_us(2, 0, glove);
                    hero_fire_anim_us(-1);
                    glove->state = 2;
                    vars->timer = 20;
                } else {
                    moby_play_sound_us(1, 0, glove);
                }
            }
        }
        break;
    case 2:
        if (timer_tick_us(&vars->timer)) {
            if (vec_length_us(pos) > 0.333333343f)
                vec_set_length_us(pos, pos, 0.333333343f);
            holo_shield_spawn_us(1.0f, glove, &v[0], pos);
            hero_fire_stop();
            glove->state = 3;
            vars->timer = 60;
        }
        break;
    case 3:
        if (timer_tick_us(&vars->timer))
            glove->state = 1;
        break;
    }
    if (glove->state == 3)
        return;
    if (func_L01_0037B618_003717A8())
        return;
    vars->has_landing = throw_landing_find_us(0.00305555575f, &v[0], pos, vars, &vars->unk_10, 0, 0, 0);
    moby_point_position_us(glove, 1, &v[8]);
    for (i = 3; i >= 0; i--) {
        yaw = fast_atan2_us(hero_us.pos.x - game_camera_us[0x50], hero_us.pos.y - game_camera_us[0x51]);
        rand_range_signed_us(1.0f, 2.0f);
        v[12] = v[8] + rand_range_us(-0.15f, 0.15f);
        v[13] = v[9] + rand_range_us(-0.15f, 0.15f);
        v[14] = v[10] + rand_range_us(-0.15f, 0.15f);
        yaw = angle_add_us(yaw, rand_range_signed_us(0.0f, -6.2831854820251465f));
        v[16] = fast_cos_us(yaw) * 0.0125000011f;
        v[17] = fast_sin_us(yaw) * 0.0125000011f;
        v[18] = 0.0f;
        life = rand_int_us(10, 30);
        {
            /* BUG: the limits are the wrong way round, so this is always -2. */
            u8 *spark = particle_spawn_sprite_us(&v[12], &v[16], life, 0x804020, rand_int_us(-2, -4), 0x7F, 0,
                                         46200.0f, 16800.0f, 0.000555555569f, 0);
            if (spark)
                spark[2] = particle_type_textures_us.id[0];
        }
    }
    draw_callback_add(holo_glove_marker_draw, (u8 *)glove);
}
/* localdecomp:end func_L01_003717A8 */
