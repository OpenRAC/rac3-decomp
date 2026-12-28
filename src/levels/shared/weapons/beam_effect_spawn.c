#include "common.h"
#include "version.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/levels/single/d_l01_0021de20.h"
#include "names/variants/levels/shared/weapons/beam_effect_spawn.h"
#include "pvars/shared_weapons.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"
#include "structs/pad.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"
#include "structs/weapons_types.h"
#include "structs/globals_gameplay.h"

typedef struct {
    u8 pad0[0x18];
    u8 unk_18;
    u8 unk_19;
    s16 oclass;
    u8 pad1C[0x14];
} H_31DB28;

/* localdecomp:start func_L01_0031C1D0 */
typedef struct {
    s32 life;
    f32 reciprocal;
    s32 elapsed;
    s32 unused;
    f32 x, y, z, w;
    s32 a, b, color_far, color_glow;
    f32 velocity[3];
    s32 color_tip;
} P_0031C1D0;
static __inline__ void copy_0031C1D0(f32 *d, f32 *s) {
    d[0] = s[0]; d[1] = s[1]; d[2] = s[2];
}
/* Spawns a beam effect (class 0xDC1) running from pos to the far end given by the second
   argument, lasting life frames, with four ABGR-style colors plus one for the far tip and four
   half-widths along its length. Returns the moby, or 0 if none could be made. */
struct Moby *beam_effect_spawn(vu0_q *pos, f32 *end, s32 life,
                      s32 color_near, s32 color_mid, s32 color_far, s32 color_glow, s32 color_tip,
                      f32 width_start, f32 width_mid, f32 glow_width_start, f32 glow_width_end) {
    extern struct Moby *moby_spawn(s32, s32);
    extern void (draw_callback_add_0031C1D0)(void *, void *);
    extern void beam_l01_effect_draw();
    struct Moby *moby = moby_spawn(0xDC1, 128);
    P_0031C1D0 *vars;
    struct Moby *beam = (struct Moby *)moby;
    if (moby != 0) {
        beam->update_dist = 255;
        *(u16 *)&beam->draw_dist = 255;
        beam->in_view = 1;
        beam->mode_flags |= 0x41;
        beam->state = 0;
        vars = *(P_0031C1D0 **)&beam->pvar;
        *(vu0_q *)&beam->position = *pos;
        copy_0031C1D0(vars->velocity, end);
        vars->w = glow_width_end;
        vars->reciprocal = 1.0f / life;
        vars->a = color_near;
        vars->b = color_mid;
        vars->color_far = color_far;
        vars->color_glow = color_glow;
        vars->color_tip = color_tip;
        vars->x = width_start;
        vars->y = width_mid;
        vars->z = glow_width_start;
        vars->life = life;
        vars->elapsed = 0;
        (draw_callback_add_0031C1D0)(beam_l01_effect_draw, moby);
    }
    return moby;
}
/* localdecomp:end func_L01_0031C1D0 */

/* localdecomp:start func_L01_0031C348 */

extern s32 timer_tick(s32);
extern void moby_remove(struct Moby *);
extern void draw_callback_add_0031C348(void *, struct Moby *);
extern void beam_l01_effect_draw();

/* Update of the beam effect: counts down its lifetime and removes it when that ends, otherwise
   queues its draw callback. */
void beam_effect_update(struct Moby *moby) {
    if (timer_tick(moby->pvar)) {
        moby_remove(moby);
    } else {
        draw_callback_add_0031C348(beam_l01_effect_draw, moby);
    }
}
/* localdecomp:end func_L01_0031C348 */

/* localdecomp:start func_L01_0031C398 */
#include "vu0.h"
extern vu0_v4 camera_position;

typedef struct {
    /* 0x000 */ u8 pad_00[0x3EC];
    /* 0x3EC */ u8 *target;
} SwitchTargetApplyVarsView;

/* Draw callback of the beam effect: two camera-facing segments from the moby to the middle and
   on to the far end, then a second textured glow over the whole length. Brightness follows a
   sine over the lifetime and the texture scrolls. */
void beam_l01_effect_draw(struct Moby *moby) {
    extern f32 fast_sin(f32);
    extern void fx_quad_setup(void *, s32, s32, s32);
    extern void vec_scale(void *, void *, f32);
    extern void vec3_cross(float *, float *, float *);
    extern void vec_set_length(f32 *, s32, f32);
    extern void fx_quad_draw(void *, s32, s32);
    float end[4] __attribute__((aligned(16)));
    vu0_v4 pos;
    struct { vu0_v4 v[4]; u32 color[4]; float uv[8]; u8 pad[32]; } quad;
    vu0_v4 from_camera, half_span, midpoint, side;
    struct BeamEffect2Vars *vars = moby->pvar;
    float fade;
    u32 alpha, color;
    float *end_point=vars->unk_30;
    int i;
    end[0] = end_point[0];
    end[1] = end_point[1];
    end[2] = end_point[2];
    end[3] = 0;
    pos = moby->position;
    fade = (float)vars->ticks * vars->rate;
    fade = fast_sin(fade * 3.1415927f);
    fx_quad_setup(&quad, 23, 0, 128);
    alpha = (int)(fade * 128.0f) << 24;
    quad.color[0]=quad.color[1]=quad.color[2]=quad.color[3]=(u32)vars->colors_20 | alpha;
    quad.color[2]=quad.color[3]=vars->colors_24 | alpha;
    quad.uv[0]=0; quad.uv[1]=0; quad.uv[2]=0; quad.uv[3]=1;
    quad.uv[4]=1; quad.uv[5]=0; quad.uv[6]=1; quad.uv[7]=1;
    for (i=0;i<4;i++) {
        quad.uv[i*2] -= vars->scroll;
        if (quad.uv[i*2] <= 7.0f) quad.uv[i*2] += 7.0f;
    }
    vars->scroll -= 0.1f;
    if (vars->scroll <= 4.0f) vars->scroll += 4.0f;
    vec_sub_ab((&from_camera), (&pos), (&camera_position));
    vec_sub_ba((&half_span), (end), (&pos));
    vec_scale(&half_span,&half_span,0.5f);
    vec_add_ba((&midpoint), (&pos), (&half_span));
    vec3_cross((float *)&side,(float *)&from_camera,(float *)&half_span);
    vec_set_length((float *)&side,(s32)&side,vars->scale_10);
    vec_add_ba((vu0_v4 *)&quad.v[0], (vu0_v4 *)&pos, (vu0_v4 *)&side);
    vec_sub_ba((vu0_v4 *)&quad.v[1], (vu0_v4 *)&pos, (vu0_v4 *)&side);
    vec_set_length((float *)&side,(s32)&side,vars->scale_14);
    vec_add_ba((vu0_v4 *)&quad.v[2], (vu0_v4 *)&midpoint, (vu0_v4 *)&side);
    vec_sub_ba((vu0_v4 *)&quad.v[3], (vu0_v4 *)&midpoint, (vu0_v4 *)&side);
    fx_quad_draw(&quad,0,0);
    quad.color[0]=quad.color[2]; quad.color[1]=quad.color[3];
    quad.color[2]=quad.color[3]=vars->colors_28;
    quad.v[0]=quad.v[2];
    quad.v[1]=quad.v[3];
    vec_add_ba((vu0_v4 *)&quad.v[2], (vu0_v4 *)&quad.v[2], (vu0_v4 *)&half_span);
    vec_add_ab((vu0_v4 *)&quad.v[3], (vu0_v4 *)&quad.v[3], (vu0_v4 *)&half_span);
    fx_quad_draw(&quad,0,0);
    fx_quad_setup(&quad,14,1,128);
    color=vars->colors_2C | ((int)(fade*64.0f)<<24);
    quad.color[0]=quad.color[1]=quad.color[2]=quad.color[3]=color;
    quad.uv[0]=0; quad.uv[1]=0; quad.uv[2]=0; quad.uv[3]=1;
    quad.uv[4]=1; quad.uv[5]=0; quad.uv[6]=1; quad.uv[7]=1;
    quad.color[2]=quad.color[3]=vars->endcolor;
    vec_set_length((float *)&side,(s32)&side,vars->scale_18);
    vec_add_ba((vu0_v4 *)&quad.v[0], (vu0_v4 *)&pos, (vu0_v4 *)&side);
    vec_sub_ba((vu0_v4 *)&quad.v[1], (vu0_v4 *)&pos, (vu0_v4 *)&side);
    vec_add_ab((vu0_v4 *)&midpoint, (vu0_v4 *)&pos, (vu0_v4 *)&half_span);
    vec_add_ba((vu0_v4 *)&midpoint, (vu0_v4 *)&midpoint, (vu0_v4 *)&half_span);
    vec_set_length((float *)&side,(s32)&side,vars->scale_1C);
    vec_add_ba((vu0_v4 *)&quad.v[2], (vu0_v4 *)&midpoint, (vu0_v4 *)&side);
    vec_sub_ab((vu0_v4 *)&quad.v[3], (vu0_v4 *)&midpoint, (vu0_v4 *)&side);
    fx_quad_draw(&quad,0,0);
}
/* localdecomp:end func_L01_0031C398 */

/* localdecomp:start func_L01_0031C770 */
void switch_target_apply(struct Moby *a0, u8 *a1, struct SwitchSettings *a2, s32 a3);

#define CHK(m) ((m) != 0 && ((struct Moby *)(m))->pclass != 0 && ((struct Moby *)(m))->pclass->kind == 18)

/*
 * Applies a switch's settings to one moby: the signed bytes at settings+0x78 to +0x7C choose
 * whether to change flag bits 2 and 1, byte +0x31, the collision pointer and a flag on the switch
 * itself. on selects the effect or its opposite. Also applies to the moby linked from class
 * 0x1625.
 */
void switch_target_apply(struct Moby *source, u8 *target, struct SwitchSettings *settings, s32 on) {
    if (target == 0) {
        return;
    }
    if (((struct Moby *)target)->oclass == 5669 && ((struct Moby *)target)->pvar != 0 && ((SwitchTargetApplyVarsView *)((struct Moby *)target)->pvar)->target != 0) {
        switch_target_apply(source, ((SwitchTargetApplyVarsView *)((struct Moby *)target)->pvar)->target, settings, on);
    }
    if (on != 0) {
        if (settings->unk_78 > 0) {
            ((struct Moby *)target)->mode_flags &= ~2;
        } else if (settings->unk_78 < 0) {
            ((struct Moby *)target)->mode_flags |= 2;
        }
        if (settings->unk_79 > 0 && !CHK(target)) {
            ((struct Moby *)target)->in_view = 1;
            ((struct Moby *)target)->mode_flags &= ~1;
        } else if (settings->unk_79 < 0 && !CHK(target)) {
            ((struct Moby *)target)->in_view = 0;
            ((struct Moby *)target)->mode_flags |= 1;
        }
        if (settings->unk_7B > 0 && ((struct Moby *)target)->pclass != 0) {
            ((struct Moby *)target)->collision = ((struct Moby *)target)->pclass->collision;
        } else if (settings->unk_7B < 0 && ((struct Moby *)target)->pclass != 0) {
            ((struct Moby *)target)->collision = 0;
        }
        if (settings->unk_7C != 0) {
            source->mode_flags |= 2;
        }
    } else {
        if (settings->unk_78 > 0 && !CHK(target)) {
            ((struct Moby *)target)->mode_flags |= 2;
        } else if (settings->unk_78 < 0 && !CHK(target)) {
            ((struct Moby *)target)->mode_flags &= ~2;
        }
        if (settings->unk_79 > 0 && !CHK(target)) {
            ((struct Moby *)target)->in_view = 0;
            ((struct Moby *)target)->mode_flags |= 1;
        } else if (settings->unk_79 < 0 && !CHK(target)) {
            ((struct Moby *)target)->in_view = 1;
            ((struct Moby *)target)->mode_flags &= ~1;
        }
        if (settings->unk_7B > 0) {
            ((struct Moby *)target)->collision = 0;
        } else if (settings->unk_7B < 0) {
            ((struct Moby *)target)->collision = ((struct Moby *)target)->pclass->collision;
        }
    }
}
/* localdecomp:end func_L01_0031C770 */

/* localdecomp:start func_L01_0031CA18 */
extern void switch_target_apply(struct Moby *a0, u8 *a1, struct SwitchSettings *a2, s32 a3);
extern short *moby_groups[];
extern int moby_array;

/* Applies switch_target_apply to every moby in moby group group_index. The group list holds moby
   indices and ends at the entry with the top bit set. */
void switch_group_apply(void *source, struct SwitchSettings *settings, int group_index, void *on) {
    short *entry = moby_groups[group_index];

    if (entry != 0) {
        do {
            ((void (*)(void *, int, void *, void *))switch_target_apply)(source, moby_array + ((*entry & 0x7FFF) << 8), settings, on);
        } while (*entry++ >= 0);
    }
}
/* localdecomp:end func_L01_0031CA18 */

/* localdecomp:start func_L01_0031CAA8 */
#include "vu0.h"
extern vu0_v4 hero_position;
extern s32 point_in_shape_group(vu0_v4 *, s32);

/* Update of an area switch: tests whether the hero (or the camera, if pvars+0x7A is set) is
   inside any of up to four shape groups, or is forced on or off by byte +0x95. When the result
   changes, it applies the settings to up to 13 moby groups and 13 single mobys listed in pvars. */
void area_switch_update(struct Moby *moby) {
    struct SwitchVars *vars = moby->pvar;
    vu0_v4 position;
    s32 on;
    s32 i;
    s32 *list;

    moby->update_dist = 0xFF;
    on = 0;
    if (vars->unk_7A != 0) {
        position = camera_position;
    } else {
        position = hero_position;
    }
    if (moby->behavior == 0) {
        for (i = 0; i < 4; i++) {
            if (((s32 *)vars)[i] != -1 && point_in_shape_group(&position, ((s32 *)vars)[i])) break;
        }
        if (i < 4) goto found;
    } else if (moby->behavior == 1) {
found:
        on = 1;
    } else {
        on = 0;
    }
    if (on) {
        if (moby->class_byte == 0) goto doit;
    } else {
        if (moby->class_byte != 0) goto doit;
    }
    if (moby->state != 0) return;
doit:
    if (on) {
        moby->class_byte = 1;
    } else {
        moby->class_byte = 0;
    }
    moby->state = moby->class_byte + 1;
    for (i = 0; i < 13; i++) {
        list = (s32 *)&vars->unk_00[16];
        if (list[i] != -1) {
            switch_group_apply(moby, vars, list[i], (void *)on);
        }
    }
    list = (s32 *)&vars->unk_00[68];
    for (i = 0; i < 13; i++, list++) {
        if (*list != -1) {
            switch_target_apply(moby, (moby_array + (*list << 8)), vars, on);
        }
    }
}
/* localdecomp:end func_L01_0031CAA8 */

/* localdecomp:start func_L01_0031CC48 */
extern s32 debris_moby_physics(struct Moby *a0);
extern void moby_set_state(struct Moby *a0, s32 a1, s32 a2);
/* Update of a moby that drops until it lands (state 0), then fades out by 2 a frame and removes
   itself (state 1). */
void drop_and_fade_update(struct Moby *moby) {
    switch (moby->state) {
    case 0:
        if (debris_moby_physics(moby)) {
            moby_set_state(moby, 1, -1);
            moby->mode_flags |= 0x2000;
        }
        break;
    case 1:
        debris_moby_physics(moby);
        if (moby->opacity < 2) {
            ((void (*)(struct Moby *moby))moby_remove)(moby);
        } else {
            moby->opacity -= 2;
        }
        break;
    }
}
/* localdecomp:end func_L01_0031CC48 */

LINKER_REMNANT("asm/levels", func_L01_0031CCE0);

/* localdecomp:start func_L01_0031CCE8 */
extern struct Hero hero;
extern u8 item_weapon_rows[],item_flags[];
extern struct WeaponRow weapon_table_l01[];
extern s32 D_L01_001E1790;
extern s32 game_mode_current;
extern struct Pad *hero_pad;
extern u8 bouncer_fire_rumble[];
/*
 * The Bouncer's update; `moby_play_sound` entry 0 fires, 1 is no ammo, 3 the timer ending with
 * ammo.
 */
void bouncer_update(struct Moby *object) {
    extern s32 timer_tick(s32);
    extern void hero_change_state(s32,s32);
    extern void moby_anim_blend_flags(struct Moby *,s32,s32,s32,s32);
    extern void bouncer_muzzle_position(struct Moby *,void *);
    extern f32 *moby_damage_record(void *);
    extern void lob_velocity(void *,void *,void *,s32,f32,f32,f32,f32);
    extern s32 throw_landing_find(void *,void *,void *,void *,void *,void *,void *,f32);
    extern void timer_tick_seconds(void *);
    extern s32 ammo_get(s32);
    extern s32 moby_play_sound(s32,s32,struct Moby *);
    extern void hero_fire_stop(void);
    extern void ammo_use(s32,s32);
    extern void bouncer_muzzle(struct Moby *,u8 *,u8 *);
    extern void bouncer_canister_launch(struct Moby *,s32,s32);
    extern void hero_fire_anim(s32);
    extern s32 rumble_start(void *,s32);
    extern void rumble_stop(s32,s32);
    extern void draw_callback_add_0031CCE8(void *,struct Moby *);
    extern void bouncer_marker_draw(struct Moby *);
    f32 position[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    struct BouncerVars *vars=object->pvar;
    u8 *target;
    f32 *health;
    s32 can_fire;
    s32 was_cooling;
    if(!object->state) {
        object->state=1;
        vars->unk_28=-1;
        *(s32 *)&vars->timer=0;
        vars->unk_2C=0;
        D_L01_001E1790=17;
    }
    if(hero.state==1) hero_change_state(29,1);
    if(((BouncerWeaponRow *)weapon_table_l01)[item_weapon_rows[0x13]].level>=2) item_flags[0x13]|=0x20;
    if(object->prev_seq==object->cur_seq && (object->anim_flags&2)) moby_anim_blend_flags(object,1,0,2,0);
    bouncer_muzzle_position(object,position);
    target=0;
    if((u8 *)hero.lockon_target && ((u8 *)hero.lockon_target)[0x20]!=0xFE && ((u8 *)hero.lockon_target)[0x20]!=0xFD) {
        health=moby_damage_record(hero.lockon_target);
        if(health && *health>0.0f) target=hero.lockon_target;
    }
    can_fire=1;
    if(hero.state==29) {
        if(!timer_tick((s32)&hero.aim_fire_delay)) can_fire=0;
    } else hero.aim_fire_delay=33;
    lob_velocity(velocity,position,target,0,1.6f,10.0f,0.3f,0.0058400002f);
    vars->unk_24=throw_landing_find(position,velocity,vars,vars->out_direction,object,0,0,0.0058400002f);
    was_cooling=1;
    if(vars->timer<=0.0f) was_cooling=0;
    timer_tick_seconds(&vars->timer);
    if(was_cooling && vars->timer<=0.0f) {
        if(ammo_get(-1)) moby_play_sound(3,0,object);
    }
    if(vars->unk_2C && timer_tick((s32)&vars->unk_2C)) hero_fire_stop();
    if((hero_pad->pressed & hero.item_slots[0].fire_button) && !ammo_get(-1)) {
        moby_play_sound(1,0,object);
        D_L01_001E1790=17;
    }
    if(!game_mode_current && vars->timer==0.0f && !hero.no_firing && object->prev_seq<2 &&
       (hero_pad->held&hero.item_slots[0].fire_button) && hero.item_slots[0].ticks>=19 && can_fire) {
        if(ammo_get(-1)) {
            moby_play_sound(0,0,object);
            ammo_use(-1,1);
            bouncer_muzzle(object,(u8 *)position,(u8 *)velocity);
            moby_anim_blend_flags(object,2,0,2,0);
            bouncer_canister_launch(object,(s32)position,(s32)velocity);
            hero_fire_anim(-1);
            vars->unk_2C=13;
            vars->unk_28=rumble_start(bouncer_fire_rumble,0);
        }
        if(!(hero_pad->held&hero.item_slots[0].fire_button) || !ammo_get(-1) || !hero.firing) {
            if(vars->unk_28>=0) {
                rumble_stop(vars->unk_28,0);
                vars->unk_28=-1;
            }
        }
        vars->timer=1.0f / ((BouncerWeaponRow *)weapon_table_l01)[item_weapon_rows[0x13]].cooldown;
    }
    draw_callback_add_0031CCE8(bouncer_marker_draw,object);
}
/* localdecomp:end func_L01_0031CCE8 */

/* localdecomp:start func_L01_0031D188 */
#include "vu0.h"
extern u8 bouncer_muzzle_offset[8];
__asm__(".extern D_L01_001DC860, 8");
extern void vec_rotate_by_matrix_0031D188(void *, void *, void *);

/* Writes to dst the Bouncer's muzzle position: a fixed offset rotated by the moby's matrix and
   added to its position. */
void bouncer_muzzle_position(u8 *gun, void *out) {
    vec_rotate_by_matrix_0031D188(out, bouncer_muzzle_offset, gun + 0xC0);
    vec_add_ba(out, out, gun + 0x10);
}
/* localdecomp:end func_L01_0031D188 */

/* localdecomp:start func_L01_0031D1D8 */
extern struct Moby *bouncer_canister_spawn(s32, s32, s32);

/* Launches a Bouncer canister from position with velocity, heavy when the gun is class 0xE9E,
   and records the gun as its owner. */
void bouncer_canister_launch(struct Moby *gun, s32 position, s32 velocity) {
    struct Moby *canister = bouncer_canister_spawn(position, velocity, gun->oclass == 0xE9E);
    if (canister != 0) {
        canister->parent = gun;
    }
}
/* localdecomp:end func_L01_0031D1D8 */

/* localdecomp:start func_L01_0031D218 */
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void vec_random_direction_length(f32 *, f32, f32);
extern u8 *particle_spawn_smoke(f32, f32, f32, f32, u8 *, s32, f32 *, u32, s32);
extern void vec_set_length(f32 *, s32, f32);
extern void light_moby_spawn(u8 *, u8 *, s32, s32);
extern u8 bouncer_muzzle_light_template[];

typedef struct {
    /* 0x00 */ u8 pad_00[0xA];
    /* 0x0A */ s16 unk_0A;
} BeamEffectSpawnSmoke;


/* Muzzle effects of a Bouncer shot: 20 gray smoke puffs at the muzzle and a light moby. */
void bouncer_muzzle(u8 *gun, u8 *muzzle, u8 *velocity)
{
    f32 puff_velocity[4];
    f32 size;
    s32 i;
    u32 color;
    u32 w;
    u32 x;
    u8 *smoke;

    for (i = 19; i >= 0; i--) {
        rand_below(2);
        rand_below(2);
        size = rand_range(70000.0f, 150000.0f);
        color = rand_int(10, 127);
        w = (color << 8) | 0x7f000000U;
        x = (color << 16) | w;
        color = x | color;
        vec_random_direction_length(puff_velocity, 2.0000004e-05f, 0.008f);
        smoke = particle_spawn_smoke(0.3f, 1.0f, 1.01f, size, muzzle, 0, puff_velocity, color, 1);
        if (smoke != 0) {
            struct BouncerMuzzleSmokeVars *smoke_vars = smoke + 32;

            ((BeamEffectSpawnSmoke *)smoke)->unk_0A = 100;
            smoke_vars->unk_04 = 2;
            smoke_vars->unk_0A = 127;
            smoke_vars->unk_0B = *(u8 *)&((BeamEffectSpawnSmoke *)smoke)->unk_0A;
        }
    }
    vec_set_length((f32 *)bouncer_muzzle_light_template, (s32)velocity, 1.5f);
    light_moby_spawn(bouncer_muzzle_light_template, muzzle, 0, 0);
}
/* localdecomp:end func_L01_0031D218 */

/* localdecomp:start func_L01_0031D398 */
extern void landing_marker_draw(struct BouncerVars *, u8 *, s32, s32, float);
/* Draw callback that shows the Bouncer's landing marker while pvars+0x24 is set. */
void bouncer_marker_draw(struct Moby *gun) {
    struct BouncerVars *vars;

    RETURN_IF_REMOVED(gun);
    vars = gun->pvar;
    if (vars->unk_24 != 0) {
        landing_marker_draw(vars, vars->out_direction, 0, 1, 1.0f);
    }
}
/* localdecomp:end func_L01_0031D398 */

/* localdecomp:start func_L01_0031D3D0 */
__asm__(".extern D_L01_001DC888, 4");
__asm__(".extern D_L01_001DC87C, 4");
extern f32 bouncer_canister_heavy_model_scale;
extern f32 bouncer_canister_model_scale;
/* Spawns a Bouncer canister (class 0xE64) at pos with the given velocity, a random orientation
   and spin, and a trail. heavy picks the other scale factor. Returns the moby or 0. */
struct Moby *bouncer_canister_spawn(s32 pos, s32 velocity, s32 heavy)
{
    extern struct Moby *moby_spawn(s32, s32);
    extern f32 rand_angle(void);
    extern void mat3_from_euler_vu0(u8 *, u8 *);
    extern f32 rand_range(f32, f32);
    extern void quaternion_from_axis_angle(f32 *, u8 *, f32);
    extern s32 projectile_curve_acquire(struct Moby *, s32, f32, f32, f32);
    extern void moby_update_bounds(struct Moby *);
    struct Moby *canister = moby_spawn(0xE64, 0x80);
    struct BouncerCanisterVars *vars;
    f32 spin_angle;
    if (canister != 0) {
        canister->update_dist = canister->draw_dist = 0xFF;
        canister->mode_flags |= 0x100;
        canister->state = 0;
        vars = canister->pvar;
        *(vu0_q *)&canister->position = *(vu0_q *)pos;
        *(vu0_q *)&vars->velocity = *(vu0_q *)velocity;
        vars->heavy = heavy;
        vars->counter = 0;
        vars->unk_28 = 12;
        canister->rotation.x = rand_angle();
        canister->rotation.y = rand_angle();
        canister->rotation.z = rand_angle();
        mat3_from_euler_vu0(canister->matrix, &canister->rotation);
        spin_angle = rand_range(0.062831856f, 0.12566371f);
        quaternion_from_axis_angle(&vars->unk_10.x, &canister->matrix[1], spin_angle);
        if (heavy) canister->scale *= bouncer_canister_heavy_model_scale;
        else canister->scale *= bouncer_canister_model_scale;
        vars->curve = projectile_curve_acquire(canister, 0, 1.0f, 1.0f, 1.0f);
        moby_update_bounds(canister);
    }
    return canister;
}
/* localdecomp:end func_L01_0031D3D0 */

/* localdecomp:start func_L01_0031D510 */
#include "vu0.h"
typedef struct {
    vu0_q start, end, velocity;
    u8 *moby;
    BouncerCanisterUpdateView *options;
    s32 mode;
    f32 radius, factor0, factor1;
    s32 flags, unknown;
    s32 out90, out94;
    s32 field98;
    s32 pad9C;
} CanisterSweepRequest;
typedef struct {
    f32 dir[4];
    u8 *owner;
    u32 kind;
    u8 type, flag;
    u16 klass;
    f32 damage;
    s32 enabled;
} CanisterDamageRecord;
extern BouncerCanisterUpdateView bouncer_canister_sweep_options[];
extern u8 item_weapon_rows[];
extern vu0_q coll_resolved_position[];
extern struct Moby *hero_moby[];
extern u8 zero_vector[8];
extern s32 level_custom_gravity[] __attribute__((section(".sdata")));
extern s32 gravity_cylinder_mode[] __attribute__((section(".sdata")));
extern f32 bouncer_canister_bounce_keep, bouncer_canister_radius, bouncer_canister_hit_radius, bouncer_canister_heavy_radius_scale, bouncer_canister_heavy_hit_radius, bouncer_canister_roll_damping;
extern s32 bouncer_canister_roll_time;

typedef struct {
    /* 0x00 */ u8 pad_00[0xA];
    /* 0x0A */ s16 unk_0A;
} BeamEffectSpawnData;

__asm__(".extern D_L01_001DC870, 4");
__asm__(".extern D_L01_001DC878, 4");
__asm__(".extern D_L01_001DC880, 4");
__asm__(".extern D_L01_001DC884, 4");
__asm__(".extern D_L01_001DC88C, 4");
__asm__(".extern D_L01_001DC890, 4");
__asm__(".extern D_L01_001DC894, 4");
/* Update of a Bouncer canister: it flies under gravity, bounces, rolls after its fourth touch
   and bursts when the roll timer ends, or at once when it meets a target or a destroying
   surface. State 2 just removes it. */
void bouncer_canister_update(struct Moby *canister) {
    extern void gravity_direction(u8 *, f32 *, s32);
    extern u8 *particle_spawn_smoke_0031D510(void *, f32, f32, f32, f32, s32, void *, u32, s32);
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(u8 *, u8 *);
    extern void projectile_curve_update(s32, void *, s32);
    extern void projectile_gravity(u8 *, void *, f32);
    extern s32 timer_tick(s32);
    extern void math_lerp_vec4(void *, void *, void *, f32);
    extern s32 shot_bounce_resolve(CanisterSweepRequest *, s32);
    extern s32 material_class(s32);
    extern void quat_rotate_vec(void *, void *, void *);
    extern void vec_set_length(f32 *, s32, f32);
    extern s32 ball_damage(void *, s32, void *, void *, f32);
    extern void vec3_cross(float *, float *, float *);
    extern f32 rand_range(f32, f32);
    extern void quaternion_from_axis_angle(f32 *, u8 *, f32);
    extern s32 moby_play_sound(s32, s32, struct Moby *);
    extern void moby_gravity_up(struct Moby *, f32 *, s32);
    extern f32 vec3_dot(void *, void *);
    extern void vec_scale(void *, void *, f32);
    extern void bouncer_canister_burst(struct Moby *);
    extern void moby_remove(struct Moby *);
    extern void blob_shadow_add(struct Moby *, f32);
    f32 normal[4] __attribute__((aligned(16)));
    f32 old_position[4] __attribute__((aligned(16)));
    f32 b[4] __attribute__((aligned(16)));
    f32 c[4] __attribute__((aligned(16)));
    CanisterSweepRequest move;
    CanisterDamageRecord damage;
    f32 axis[4] __attribute__((aligned(16)));
    f32 along[4] __attribute__((aligned(16)));
    struct BouncerCanisterVars *vars = canister->pvar;
    f32 scale;

    gravity_direction(&canister->position, normal, 1);
    if (hero_ground_carry_check()) {
        vec_copy_unless_flag(&canister->position, &canister->position);
    }
    switch (canister->state) {
    case 0: {
        s32 hit_result;
        f32 radius;
        f32 factor;
        u8 *pos;
        *(vu0_q *)old_position = *(vu0_q *)&canister->position;
        vec_add_ab(&canister->position, &canister->position, vars);
        projectile_curve_update(vars->curve, vars, 0);
        projectile_gravity(&canister->position, vars, 0.0058400002f);
        timer_tick((s32)&vars->unk_28);
        if (vars->unk_28 != 0) {
            s32 i;
            for (i = 0; i < 3; i++) {
                s32 life;
                f32 size;
                s32 sign;
                u8 *p;
                *(vu0_q *)c = *(vu0_q *)&canister->position;
                math_lerp_vec4(b, old_position, c, (f32)i * 0.3333f);
                life = rand_below(6);
                sign = rand_below(2);
                size = (f32)vars->unk_28 / 42.0f * 65000.0f;
                p = particle_spawn_smoke_0031D510(b, 0.025f, 1.0f, 1.0f, size + 10000.0f,
                    sign ? -life : life, zero_vector, 0x80808080, 1);
                if (p != 0) {
                    struct BouncerCanisterRecord *q = p + 0x20;
                    ((BeamEffectSpawnData *)p)->unk_0A = 42;
                    q->unk_04 = 2;
                    q->unk_0A = 0x7F;
                    q->unk_0B = p[0xA];
                }
            }
        }
        {
            *(BouncerCanisterUpdateView *)b = bouncer_canister_sweep_options[0];
            factor = 1.5f;
            if ((f32)vars->counter == 3.0f) {
                factor = 0.0f;
            }
            radius = bouncer_canister_hit_radius;
            if (vars->heavy != 0) {
                radius = bouncer_canister_heavy_hit_radius;
            }
            move.start = *(vu0_q *)old_position;
            move.end = *(vu0_q *)&canister->position;
            move.velocity = *(vu0_q *)&vars->velocity;
            move.moby = canister;
            move.options = (BouncerCanisterUpdateView *)b;
            move.mode = 2;
            move.radius = radius;
            move.factor0 = (bouncer_canister_bounce_keep - 1.0f) * 1.2f + 1.0f;
            move.factor1 = factor;
            move.flags = 0;
            move.unknown = 0;
            move.field98 = 0;
            hit_result = shot_bounce_resolve(&move, -1);
            {
                s32 r = material_class(move.out94);
                if (hit_result > 0 && (r == 1 || r == 2)) {
                    bouncer_canister_burst(canister);
                    moby_remove(canister);
                    return;
                }
            }
            pos = &canister->position;
            *(vu0_q *)pos = move.end;
            *(vu0_q *)&vars->velocity = move.velocity;
            quat_rotate_vec(canister->matrix, canister->matrix, &vars->unk_10);
            quat_rotate_vec(&canister->matrix[1], &canister->matrix[1], &vars->unk_10);
            quat_rotate_vec(&canister->matrix[2], &canister->matrix[2], &vars->unk_10);
            damage.kind = 0x01030000;
            damage.owner = canister;
            damage.enabled = 1;
            damage.damage = (weapon_table_l01 + item_weapon_rows[0x13])->damage;
            *(vu0_q *)damage.dir = *(vu0_q *)&vars->velocity;
            vec_set_length(damage.dir, (s32)damage.dir, 1.0f);
            damage.dir[3] = 5627.9248046875f;
            damage.type = 3;
            damage.klass = canister->oclass;
            damage.flag = 1;
            if (ball_damage(pos, 1, hero_moby[0], &damage, radius + 0.5f)) {
                bouncer_canister_burst(canister);
                moby_remove((struct Moby *)canister);
                return;
            }
            if (hit_result > 0) {
                *(vu0_q *)c = *(vu0_q *)&vars->velocity;
                c[2] = 0.0f;
                vec3_cross(c, c, normal);
                vec_set_length(c, (s32)c, 1.0f);
                quaternion_from_axis_angle(&vars->unk_10.x, (u8 *)c, rand_range(0.06283185631036758f, 0.12566371262073517f));
                moby_play_sound(1, 0, canister);
                vars->counter += 1;
                if (vars->counter >= 4) {
                    f32 roll_speed;
                    f32 dot;
                    *(vu0_q *)&canister->position = coll_resolved_position[0];
                    canister->state = 1;
                    roll_speed = bouncer_canister_radius * 0.06283185631036758f;
                    vars->unk_20 = (bouncer_canister_roll_time * 5 + 2) / 6;
                    if (vars->heavy != 0) {
                        roll_speed *= bouncer_canister_heavy_radius_scale;
                    }
                    moby_gravity_up(canister, axis, 1);
                    dot = vec3_dot(axis, vars);
                    vec_scale(along, axis, dot);
                    vec_sub_ab(vars, vars, along);
                    vec_set_length((f32 *)vars, (s32)vars, roll_speed);
                    *(vu0_q *)&vars->unk_10 = *(vu0_q *)c;
                    vars->unk_10.w = 0.06283185631036758f;
                }
            }
        }
        break;
    }
    case 1: {
        f32 drag;
        vec_add_ba(&canister->position, &canister->position, vars);
        quaternion_from_axis_angle(old_position, &vars->unk_10, vars->unk_10.w);
        quat_rotate_vec(canister->matrix, canister->matrix, old_position);
        quat_rotate_vec(&canister->matrix[1], &canister->matrix[1], old_position);
        quat_rotate_vec(&canister->matrix[2], &canister->matrix[2], old_position);
        drag = (bouncer_canister_roll_damping - 1.0f) * 1.2f + 1.0f;
        vars->unk_10.w *= drag;
        vec_scale(vars, vars, drag);
        if (timer_tick((s32)&vars->unk_20)) {
            bouncer_canister_burst(canister);
            moby_remove((struct Moby *)canister);
            return;
        }
        break;
    }
    case 2:
        moby_remove((struct Moby *)canister);
        return;
    }
    scale = bouncer_canister_radius;
    if (vars->heavy != 0) {
        scale *= bouncer_canister_heavy_radius_scale;
    }
    if (level_custom_gravity[0] == 0 && gravity_cylinder_mode[0] == 0) {
        blob_shadow_add(canister, scale);
    }
    return;
}
/* localdecomp:end func_L01_0031D510 */

/* localdecomp:start func_L01_0031DB60 */
/* Marks a Bouncer canister for removal (state 2). */
void bouncer_canister_discard(struct Moby *canister) {
    canister->state = 2;
}
/* localdecomp:end func_L01_0031DB60 */

/* localdecomp:start func_L01_0031DB70 */
extern s32 moby_play_sound(s32, s32, struct Moby *);
extern void explosion_spawn(float, u8 *,
                              s32, s32, s32, s32, s32, s32, s32,
                              s32, s32, s32, s32, s32, s32, s32,
                              s32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                              float, float, float);
extern void gravity_up(u8 *, float *);
extern void vec3_cross(float *, float *, float *);
extern float rand_angle(void);
extern float rand_range(float, float);
extern void dir_from_angles(float *, float, float, float);
extern void vec_rotate_by_matrix(float *, float *, float *);
extern u8 *bouncer_bomblet_spawn(u8 *, float *, s32, s32, s32);
extern void projectile_curve_release(s32);
extern s32 carry_platform;
__asm__(".extern D_L01_001DC874, 4");
extern s32 bouncer_bomblet_count;

/* Bursts a Bouncer canister: two explosions, then a spray of bomblets in random directions about
   the up vector, each inheriting the canister's owner. Releases the trail. */
void bouncer_canister_burst(struct Moby *canister) {
    int i;
    float up_basis[3][4];
    float perpendicular[4];
    float direction[4];
    struct BouncerCanisterVars *vars = canister->pvar;
    struct Moby *bomblet;
    float strength;
    float heading;
    float elevation;
    float speed;
    int j;

    moby_play_sound(0, 0, canister);
    strength = 0.7f;
    for (j = 0; j < 2; j++) {
        explosion_spawn(strength, &canister->position, 1, 14, 10, 15, 10, 20, 0,
                          1, 0, 1, 0, 0, 0, 0, carry_platform, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                          0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0.0f, 0.0f, 0.0f);
        strength += 0.3f;
    }
    gravity_up(&canister->position,up_basis[2]);
    perpendicular[0] = up_basis[2][2];
    perpendicular[1] = up_basis[2][2];
    perpendicular[2] = -(up_basis[2][0] + up_basis[2][1]);
    vec_set_length(up_basis[0], perpendicular, 1.0f);
    vec3_cross(up_basis[1], up_basis[0], up_basis[2]);
    up_basis[0][3] = up_basis[1][3] = up_basis[2][3] = 0.0f;
    for (i = 0; i < bouncer_bomblet_count; i++) {
        heading = rand_angle();
        if (vars->heavy != 0) {
            elevation = rand_range(0.69813168f, 1.30899692f);
            speed = rand_range(4.0f, 12.0f) * 0.020000001f;
        } else {
            elevation = rand_range(0.87266463f, 1.57079637f);
            speed = rand_range(4.0f, 9.0f) * 0.020000001f;
        }
        dir_from_angles(direction, speed, heading, elevation);
        direction[3] = 0.0f;
        vec_rotate_by_matrix(direction, direction, up_basis[0]);
        bomblet = bouncer_bomblet_spawn(&canister->position,direction, i, vars->heavy, 0);
        if (bomblet != 0) bomblet->parent = canister->parent;
    }
    projectile_curve_release(vars->curve);
}
/* localdecomp:end func_L01_0031DB70 */

/* localdecomp:start func_L01_0031DE80 */
/* Update of a small flying shot: moves it under gravity, checks for a hit and queues its draw
   callback. It is removed as soon as it leaves the view, after a hit, or when its timer ends. */
void arcing_shot_update(struct Moby *shot) {
    extern f32 rand_range(f32, f32);
    extern void projectile_gravity(u8 *, void *, f32);
    extern void vec_copy_unless_flag(u8 *, u8 *);
    extern void projectile_curve_update(s32, void *, s32);
    extern void arcing_shot_hit_test(struct Moby *, void *);
    extern s32 sphere_frustum_classify(void *, f32);
    extern s32 timer_tick(s32);
    extern void projectile_curve_release(s32);
    extern void moby_remove(struct Moby *);
    extern void draw_callback_add_0031DE80(void *, struct Moby *);
    extern void arcing_shot_draw(struct Moby *);
    BeamEffectSpawnView old_position, bounds;
    struct ArcingShot2Vars *vars = shot->pvar;
    switch (shot->state) {
    case 0:
        shot->state = 1;
    case 1:
        old_position.q = *(vu0_q *)&shot->position;
        {
            vu0_q a, b, r;
            __asm__("lqc2 %0, %1" : "=j"(a) : "m"(*(vu0_q *)&shot->position));
            __asm__("lqc2 %0, %1" : "=j"(b) : "m"(*(vu0_q *)&vars->velocity));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(b), "j"(a));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_q *)&shot->position) : "j"(r));
        }
        projectile_gravity(&shot->position, vars, rand_range(4.0f, 7.0f) * 0.00040000002f);
        vec_copy_unless_flag(&shot->position, &shot->position);
        projectile_curve_update(vars->unk_1C, vars, 0);
        arcing_shot_hit_test(shot, &old_position);
        bounds.q = *(vu0_q *)&shot->position;
        bounds.offsets[3] = 0.1f;
        if (sphere_frustum_classify(&bounds, 96.0f) > 0) {
            if (timer_tick((s32)(vars->unk_10))) shot->state = 2;
            break;
        }
    case 2:
        projectile_curve_release(vars->unk_1C);
        moby_remove(shot);
        return;
    }
    draw_callback_add_0031DE80(arcing_shot_draw, shot);
}
/* localdecomp:end func_L01_0031DE80 */

/* localdecomp:start func_L01_0031DFD8 */

extern struct CollResult coll_result[];
extern u8 arcing_shot_weapon_row[];
extern s32 coll_line(void *, void *, s32, struct Moby *, s32);
extern void damage_info_fill(H_31DB28 *, struct Moby *, s32, f32, f32 *);
extern void damage_queue(struct Moby *, H_31DB28 *);
extern void arcing_shot_impact_burst(u8 *, s32, s32, struct Moby *);

/* Collision test of a flying shot from a1 to its current position. On a hit it damages an enemy
   (or a moby with flag 0x4000) with a tenth of the weapon's damage, throws an impact burst and
   marks the shot for removal. */
void arcing_shot_hit_test(struct Moby *shot, void *old_position) {
    f32 v[4];
    H_31DB28 damage;
    s32 velocity = (s32)shot->pvar;
    struct Moby *victim;

    if (coll_line(old_position, &shot->position, 0, shot, 0) == 0) {
        return;
    }
    victim = coll_result[0].moby;
    if (victim != 0) {
        if (victim != hero_moby[0] && (victim->pclass->kind == 5 || (victim->mode_flags & 0x4000))) {
            vec_set_length(v, velocity, 1.0f);
            damage_info_fill(&damage, shot, 0x410000, (weapon_table_l01 + arcing_shot_weapon_row[0])->damage * 0.1f, v);
            damage.unk_18 = 5;
            damage.unk_19 = 3;
            damage.oclass = shot->oclass;
            damage_queue(coll_result[0].moby, &damage);
            arcing_shot_impact_burst(&shot->position, 10, 1, shot);
        }
        if (coll_result[0].moby != 0) {
            shot->state = 2;
            return;
        }
    }
    arcing_shot_impact_burst(&shot->position, 15, 0, shot);
    shot->state = 2;
}
/* localdecomp:end func_L01_0031DFD8 */

/* localdecomp:start func_L01_0031E148 */
/* Draw callback of the flying shot: three glowing billboards, plus streaks once it has traveled
   1.5 units. Weapon level 4 and up shifts the color. */
void arcing_shot_draw(struct Moby *shot) {
    extern f32 vec_length(void *);
    extern float rand_angle(void);
    extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);
    extern void fx_moby_quad(struct Moby *, f32 *, s32, u32, u32, f32, f32, f32, s32);
    BeamEffectSpawnView zero;
    struct ArcingShotVars *vars = shot->pvar;
    u32 color, start, end;
    zero.q = 0;
    zero.offsets[3] = 1.0f;
    vars->scroll -= 0.1f;
    if (vars->scroll <= -8.0f) vars->scroll += 8.0f;
    vars->distance += vec_length(vars);
    color = 0x40801010;
    start = 0x7F801010;
    end = 0x00801010;
    {
    s32 level = ((struct WeaponRow *)weapon_table_l01)[arcing_shot_weapon_row[0]].level;
    if (level >= 4) {
        color = 0x40801030;
        start = 0x7F801030;
        end = 0x00801030;
    }
    }
    fx_billboard(&shot->position, 0x31, color, 1, 0.35f, 0.0f, rand_angle());
    fx_billboard(&shot->position, 0x31, 0x707F7F7F, 1, 0.25f, 0.0f, rand_angle());
    fx_billboard(&shot->position, 0x2F, 0x407F7F7F, 1, 0.11f, 0.0f, rand_angle());
    if (vars->distance > 1.5f) {
        fx_moby_quad(shot, zero.offsets, 1, 0x7F804040, 0x00804040, 0.05f, 1.8f, vars->scroll, 0x17);
        fx_moby_quad(shot, zero.offsets, 1, start, end, 0.22f, 1.8f, vars->scroll, 0x17);
        fx_moby_quad(shot, zero.offsets, 1, start, end, 0.22f, 1.8f, vars->scroll, 0x17);
    }
}
/* localdecomp:end func_L01_0031E148 */
