#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001d6740.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/levels/single/d_l01_0021de20.h"
#include "names/variants/levels/shared/weapons/beam_effect_spawn.h"

typedef struct {
    u8 pad[104];
    s32 f68;
} Moby_0031BEF0;
typedef struct {
    u8 pad0[0x24];
    u8 *class_data;
    u8 pad28[0xC];
    u16 flags;
} ShotHitMoby;
typedef struct {
    u8 pad0[0x18];
    u8 b18;
    u8 b19;
    s16 h1A;
    u8 pad1C[0x14];
} H_31DB28;
typedef struct {
    u8 pad0[0x6C];
    f32 damage;
    u8 pad70[0x80];
} G_31DB28;
typedef struct {
    u8 pad0[0x18];
    ShotHitMoby *x18;
} ShotCollResult;
typedef struct { u8 b[320]; } E320_321CB8;
typedef struct { u8 b[160]; } E160_321CB8;
typedef struct { u8 x0; u8 x1; u8 pad[238]; } E240_321CB8;
typedef struct { u8 pad[80]; s32 idx; } HydraSoundVars;
typedef struct { u8 pad[104]; HydraSoundVars *sub; } HydraSoundMoby;

/* localdecomp:start func_L01_0031C1D0 */
typedef int Q_0031C1D0 __attribute__((mode(TI)));
typedef struct {
    s32 life;
    f32 reciprocal;
    s32 elapsed;
    s32 unused;
    f32 x, y, z, w;
    s32 a, b, c, d;
    f32 velocity[3];
    s32 e;
} P_0031C1D0;
typedef struct {
    u8 pad0[0x10];
    Q_0031C1D0 pos;
    u8 state;
    u8 pad21[0xF];
    u8 opacity;
    u8 enabled;
    u16 alpha;
    u16 flags;
    u8 pad36[0x32];
    P_0031C1D0 *p;
} BeamEffectMoby;
static __inline__ void copy_0031C1D0(f32 *d, f32 *s) {
    d[0] = s[0]; d[1] = s[1]; d[2] = s[2];
}
/* Spawns a beam effect (class 0xDC1) running from pos to the far end given by the second
   argument, lasting life frames, with four ABGR-style colors plus one for the far tip and four
   half-widths along its length. Returns the moby, or 0 if none could be made. */
u8 *beam_effect_spawn(Q_0031C1D0 *pos, f32 *end, s32 life,
                      s32 color_near, s32 color_mid, s32 color_far, s32 color_glow, s32 color_tip,
                      f32 width_start, f32 width_mid, f32 glow_width_start, f32 glow_width_end) {
    extern u8 *moby_spawn(s32, s32);
    extern void (draw_callback_add_0031C1D0)(void *, void *);
    extern void beam_l01_effect_draw();
    u8 *moby = moby_spawn(0xDC1, 128);
    P_0031C1D0 *vars;
    BeamEffectMoby *beam = (BeamEffectMoby *)moby;
    if (moby != 0) {
        beam->opacity = 255;
        beam->alpha = 255;
        beam->enabled = 1;
        beam->flags |= 0x41;
        beam->state = 0;
        vars = beam->p;
        beam->pos = *pos;
        copy_0031C1D0(vars->velocity, end);
        vars->w = glow_width_end;
        vars->reciprocal = 1.0f / life;
        vars->a = color_near;
        vars->b = color_mid;
        vars->c = color_far;
        vars->d = color_glow;
        vars->e = color_tip;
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
extern void moby_remove(Moby_0031BEF0 *);
extern void draw_callback_add_0031C348(void *, Moby_0031BEF0 *);
extern void beam_l01_effect_draw();

/* Update of the beam effect: counts down its lifetime and removes it when that ends, otherwise
   queues its draw callback. */
void beam_effect_update(Moby_0031BEF0 *moby) {
    if (timer_tick(moby->f68)) {
        moby_remove(moby);
    } else {
        draw_callback_add_0031C348(beam_l01_effect_draw, moby);
    }
}
/* localdecomp:end func_L01_0031C348 */

/* localdecomp:start func_L01_0031C398 */
#include "vu0.h"
typedef struct { s32 ticks; float rate,scroll,pad; float scale[4]; u32 colors[4]; float start[3]; u32 endcolor; } BeamEffectVars;
extern vu0_v4 camera_position;
/* Draw callback of the beam effect: two camera-facing segments from the moby to the middle and
   on to the far end, then a second textured glow over the whole length. Brightness follows a
   sine over the lifetime and the texture scrolls. */
void beam_l01_effect_draw(u8 *moby) {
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
    BeamEffectVars *vars = *(BeamEffectVars **)(moby + 0x68);
    float fade;
    u32 alpha, color;
    float *end_point=vars->start;
    int i;
    end[0] = end_point[0];
    end[1] = end_point[1];
    end[2] = end_point[2];
    end[3] = 0;
    *(vu0_q *)&pos = *(vu0_q *)(moby + 0x10);
    fade = (float)vars->ticks * vars->rate;
    fade = fast_sin(fade * 3.1415927f);
    fx_quad_setup(&quad, 23, 0, 128);
    alpha = (int)(fade * 128.0f) << 24;
    quad.color[0]=quad.color[1]=quad.color[2]=quad.color[3]=vars->colors[0] | alpha;
    quad.color[2]=quad.color[3]=vars->colors[1] | alpha;
    quad.uv[0]=0; quad.uv[1]=0; quad.uv[2]=0; quad.uv[3]=1;
    quad.uv[4]=1; quad.uv[5]=0; quad.uv[6]=1; quad.uv[7]=1;
    for (i=0;i<4;i++) {
        quad.uv[i*2] -= vars->scroll;
        if (quad.uv[i*2] <= 7.0f) quad.uv[i*2] += 7.0f;
    }
    vars->scroll -= 0.1f;
    if (vars->scroll <= 4.0f) vars->scroll += 4.0f;
    vec_sub_ab((vu0_v4 *)(&from_camera), (vu0_v4 *)(&pos), (vu0_v4 *)(&camera_position));
    vec_sub_ba((vu0_v4 *)(&half_span), (vu0_v4 *)(end), (vu0_v4 *)(&pos));
    vec_scale(&half_span,&half_span,0.5f);
    vec_add_ba((vu0_v4 *)(&midpoint), (vu0_v4 *)(&pos), (vu0_v4 *)(&half_span));
    vec3_cross((float *)&side,(float *)&from_camera,(float *)&half_span);
    vec_set_length((float *)&side,(s32)&side,vars->scale[0]);
    vec_add_ba((vu0_v4 *)(&quad.v[0]), (vu0_v4 *)(&pos), (vu0_v4 *)(&side));
    vec_sub_ba((vu0_v4 *)(&quad.v[1]), (vu0_v4 *)(&pos), (vu0_v4 *)(&side));
    vec_set_length((float *)&side,(s32)&side,vars->scale[1]);
    vec_add_ba((vu0_v4 *)(&quad.v[2]), (vu0_v4 *)(&midpoint), (vu0_v4 *)(&side));
    vec_sub_ba((vu0_v4 *)(&quad.v[3]), (vu0_v4 *)(&midpoint), (vu0_v4 *)(&side));
    fx_quad_draw(&quad,0,0);
    quad.color[0]=quad.color[2]; quad.color[1]=quad.color[3];
    quad.color[2]=quad.color[3]=vars->colors[2];
    *(vu0_q *)&quad.v[0]=*(vu0_q *)&quad.v[2];
    *(vu0_q *)&quad.v[1]=*(vu0_q *)&quad.v[3];
    vec_add_ba((vu0_v4 *)(&quad.v[2]), (vu0_v4 *)(&quad.v[2]), (vu0_v4 *)(&half_span));
    vec_add_ab((vu0_v4 *)(&quad.v[3]), (vu0_v4 *)(&quad.v[3]), (vu0_v4 *)(&half_span));
    fx_quad_draw(&quad,0,0);
    fx_quad_setup(&quad,14,1,128);
    color=vars->colors[3] | ((int)(fade*64.0f)<<24);
    quad.color[0]=quad.color[1]=quad.color[2]=quad.color[3]=color;
    quad.uv[0]=0; quad.uv[1]=0; quad.uv[2]=0; quad.uv[3]=1;
    quad.uv[4]=1; quad.uv[5]=0; quad.uv[6]=1; quad.uv[7]=1;
    quad.color[2]=quad.color[3]=vars->endcolor;
    vec_set_length((float *)&side,(s32)&side,vars->scale[2]);
    vec_add_ba((vu0_v4 *)(&quad.v[0]), (vu0_v4 *)(&pos), (vu0_v4 *)(&side));
    vec_sub_ba((vu0_v4 *)(&quad.v[1]), (vu0_v4 *)(&pos), (vu0_v4 *)(&side));
    vec_add_ab((vu0_v4 *)(&midpoint), (vu0_v4 *)(&pos), (vu0_v4 *)(&half_span));
    vec_add_ba((vu0_v4 *)(&midpoint), (vu0_v4 *)(&midpoint), (vu0_v4 *)(&half_span));
    vec_set_length((float *)&side,(s32)&side,vars->scale[3]);
    vec_add_ba((vu0_v4 *)(&quad.v[2]), (vu0_v4 *)(&midpoint), (vu0_v4 *)(&side));
    vec_sub_ab((vu0_v4 *)(&quad.v[3]), (vu0_v4 *)(&midpoint), (vu0_v4 *)(&side));
    fx_quad_draw(&quad,0,0);
}
/* localdecomp:end func_L01_0031C398 */

/* localdecomp:start func_L01_0031C770 */
void switch_target_apply(u8 *a0, u8 *a1, s8 *a2, s32 a3);

#define CHK(m) ((m) != 0 && *(u8 **)((m) + 36) != 0 && (*(u8 **)((m) + 36))[70] == 18)

/* Applies a switch's settings to one moby: the signed bytes at settings+0x78 to +0x7C choose
   whether to change flag bits 2 and 1 (+0x34), byte +0x31, the collision pointer (+0x98) and a
   flag on the switch itself. on selects the effect or its opposite. Also applies to the moby
   linked from class 0x1625. */
void switch_target_apply(u8 *source, u8 *target, s8 *settings, s32 on) {
    if (target == 0) {
        return;
    }
    if (*(s16 *)(target + 170) == 5669 && *(u8 **)(target + 104) != 0 && *(u8 **)(*(u8 **)(target + 104) + 1004) != 0) {
        switch_target_apply(source, *(u8 **)(*(u8 **)(target + 104) + 1004), settings, on);
    }
    if (on != 0) {
        if (settings[120] > 0) {
            *(u16 *)(target + 52) &= ~2;
        } else if (settings[120] < 0) {
            *(u16 *)(target + 52) |= 2;
        }
        if (settings[121] > 0 && !CHK(target)) {
            target[49] = 1;
            *(u16 *)(target + 52) &= ~1;
        } else if (settings[121] < 0 && !CHK(target)) {
            target[49] = 0;
            *(u16 *)(target + 52) |= 1;
        }
        if (settings[123] > 0 && *(u8 **)(target + 36) != 0) {
            *(s32 *)(target + 152) = *(s32 *)(*(u8 **)(target + 36) + 16);
        } else if (settings[123] < 0 && *(u8 **)(target + 36) != 0) {
            *(s32 *)(target + 152) = 0;
        }
        if (settings[124] != 0) {
            *(u16 *)(source + 52) |= 2;
        }
    } else {
        if (settings[120] > 0 && !CHK(target)) {
            *(u16 *)(target + 52) |= 2;
        } else if (settings[120] < 0 && !CHK(target)) {
            *(u16 *)(target + 52) &= ~2;
        }
        if (settings[121] > 0 && !CHK(target)) {
            target[49] = 0;
            *(u16 *)(target + 52) |= 1;
        } else if (settings[121] < 0 && !CHK(target)) {
            target[49] = 1;
            *(u16 *)(target + 52) &= ~1;
        }
        if (settings[123] > 0) {
            *(s32 *)(target + 152) = 0;
        } else if (settings[123] < 0) {
            *(s32 *)(target + 152) = *(s32 *)(*(u8 **)(target + 36) + 16);
        }
    }
}
/* localdecomp:end func_L01_0031C770 */

/* localdecomp:start func_L01_0031CA18 */
extern void switch_target_apply(u8 *a0, u8 *a1, s8 *a2, s32 a3);
extern short *moby_groups[];
extern int moby_array;

/* Applies switch_target_apply to every moby in moby group group_index. The group list holds moby
   indices and ends at the entry with the top bit set. */
void switch_group_apply(void *source, void *settings, int group_index, void *on) {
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
void area_switch_update(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    vu0_v4 position;
    s32 on;
    s32 i;
    s32 *list;

    moby[0x30] = 0xFF;
    on = 0;
    if (((s8 *)vars)[0x7A] != 0) {
        position = camera_position;
    } else {
        position = hero_position;
    }
    if (moby[0x95] == 0) {
        for (i = 0; i < 4; i++) {
            if (((s32 *)vars)[i] != -1 && point_in_shape_group(&position, ((s32 *)vars)[i])) break;
        }
        if (i < 4) goto found;
    } else if (moby[0x95] == 1) {
found:
        on = 1;
    } else {
        on = 0;
    }
    if (on) {
        if (moby[0xBC] == 0) goto doit;
    } else {
        if (moby[0xBC] != 0) goto doit;
    }
    if (moby[0x20] != 0) return;
doit:
    if (on) {
        moby[0xBC] = 1;
    } else {
        moby[0xBC] = 0;
    }
    moby[0x20] = moby[0xBC] + 1;
    for (i = 0; i < 13; i++) {
        list = (s32 *)(vars + 0x10);
        if (list[i] != -1) {
            switch_group_apply(moby, vars, list[i], (void *)on);
        }
    }
    list = (s32 *)(vars + 0x44);
    for (i = 0; i < 13; i++, list++) {
        if (*list != -1) {
            switch_target_apply(moby, (u8 *)(moby_array + (*list << 8)), (s8 *)vars, on);
        }
    }
}
/* localdecomp:end func_L01_0031CAA8 */

/* localdecomp:start func_L01_0031CC48 */
extern void moby_remove(Moby_0031BEF0 *);
extern s32 func_L01_003F7EE8(u8 *a0);
extern void moby_set_state(u8 *a0, s32 a1, s32 a2);
/* Update of a moby that drops until it lands (state 0), then fades out by 2 a frame and removes
   itself (state 1). */
void drop_and_fade_update(u8 *moby) {
    switch (moby[32]) {
    case 0:
        if (func_L01_003F7EE8(moby)) {
            moby_set_state(moby, 1, -1);
            *(u16 *)(moby + 52) |= 0x2000;
        }
        break;
    case 1:
        func_L01_003F7EE8(moby);
        if (moby[35] < 2) {
            ((void (*)(u8 *moby))moby_remove)(moby);
        } else {
            moby[35] -= 2;
        }
        break;
    }
}
/* localdecomp:end func_L01_0031CC48 */

LINKER_REMNANT("asm/levels", func_L01_0031CCE0);

/* localdecomp:start func_L01_0031CCE8 */
typedef struct {
 u8 pad0[0xBD8]; u8 *lockTarget;
 u8 padBDC[0x1210-0xBDC]; s32 fireButton;
 u8 pad1214[0x1220-0x1214]; s32 handTicks;
 u8 pad1224[0x1430-0x1224]; u8 *target;
 u8 pad1434[0x16B0-0x1434]; s32 f16B0;
 u8 pad16B4[0x16D4-0x16B4]; s32 f16D4; s32 f16D8;
 u8 pad16DC[0x25C0-0x16DC]; u8 *moby; s32 state;
 u8 pad25C8[0x25E9-0x25C8]; u8 firing;
 u8 pad25EA[3]; u8 noFiring;
 u8 pad25EE[0x28BC-0x25EE]; s32 aimingWait;
} N90HeroView;
typedef struct {
 u8 pad0; u8 level; u8 pad2[0x50-2]; f32 cooldown; u8 pad54[0xF0-0x54];
} BouncerWeaponRow;
extern N90HeroView hero;
extern u8 item_weapon_rows[],item_flags[];
extern G_31DB28 weapon_table_l01[];
extern s32 D_L01_001E1790;
extern s32 game_mode_current;
extern u8 *hero_pad;
extern u8 bouncer_fire_rumble[];
/* bouncer_update: the Bouncer's update; `moby_play_sound` entry 0 fires, 1 is no ammo, 3 the timer ending with ammo */
void bouncer_update(u8 *object) {
    extern s32 timer_tick(s32);
    extern void hero_change_state(s32,s32);
    extern void moby_anim_blend_flags(u8 *,s32,s32,s32,s32);
    extern void bouncer_muzzle_position(u8 *,void *);
    extern f32 *moby_damage_record(void *);
    extern void lob_velocity(void *,void *,void *,s32,f32,f32,f32,f32);
    extern s32 throw_landing_find(void *,void *,void *,void *,void *,void *,void *,f32);
    extern void timer_tick_seconds(void *);
    extern s32 ammo_get(s32);
    extern s32 moby_play_sound(s32,s32,u8 *);
    extern void hero_fire_stop(void);
    extern void ammo_use(s32,s32);
    extern void bouncer_muzzle(u8 *,u8 *,u8 *);
    extern void bouncer_canister_launch(u8 *,s32,s32);
    extern void hero_fire_anim(s32);
    extern s32 rumble_start(void *,s32);
    extern void rumble_stop(s32,s32);
    extern void draw_callback_add_0031CCE8(void *,u8 *);
    extern void bouncer_marker_draw(u8 *);
    f32 position[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    u8 *vars=*(u8 **)(object+0x68);
    u8 *target;
    f32 *health;
    s32 can_fire;
    s32 was_cooling;
    if(!object[0x20]) {
        object[0x20]=1;
        *(s32 *)(vars+0x28)=-1;
        *(s32 *)(vars+0x20)=0;
        *(s32 *)(vars+0x2C)=0;
        D_L01_001E1790=17;
    }
    if(hero.state==1) hero_change_state(29,1);
    if(((BouncerWeaponRow *)weapon_table_l01)[item_weapon_rows[0x13]].level>=2) item_flags[0x13]|=0x20;
    if(object[0x42]==object[0x43] && (object[0x60]&2)) moby_anim_blend_flags(object,1,0,2,0);
    bouncer_muzzle_position(object,position);
    target=0;
    if(hero.target && (hero.target)[0x20]!=0xFE && (hero.target)[0x20]!=0xFD) {
        health=moby_damage_record(hero.target);
        if(health && *health>0.0f) target=hero.target;
    }
    can_fire=1;
    if(hero.state==29) {
        if(!timer_tick((s32)&hero.aimingWait)) can_fire=0;
    } else hero.aimingWait=33;
    lob_velocity(velocity,position,target,0,1.6f,10.0f,0.3f,0.0058400002f);
    *(s32 *)(vars+0x24)=throw_landing_find(position,velocity,vars,vars+0x10,object,0,0,0.0058400002f);
    was_cooling=1;
    if(*(f32 *)(vars+0x20)<=0.0f) was_cooling=0;
    timer_tick_seconds(vars+0x20);
    if(was_cooling && *(f32 *)(vars+0x20)<=0.0f) {
        if(ammo_get(-1)) moby_play_sound(3,0,object);
    }
    if(*(s32 *)(vars+0x2C) && timer_tick((s32)(vars+0x2C))) hero_fire_stop();
    if((*(s32 *)(hero_pad+0x1A4) & hero.fireButton) && !ammo_get(-1)) {
        moby_play_sound(1,0,object);
        D_L01_001E1790=17;
    }
    if(!game_mode_current && *(f32 *)(vars+0x20)==0.0f && !hero.noFiring && object[0x42]<2 &&
       (*(s32 *)(hero_pad+0x1A0)&hero.fireButton) && hero.handTicks>=19 && can_fire) {
        if(ammo_get(-1)) {
            moby_play_sound(0,0,object);
            ammo_use(-1,1);
            bouncer_muzzle(object,(u8 *)position,(u8 *)velocity);
            moby_anim_blend_flags(object,2,0,2,0);
            bouncer_canister_launch(object,(s32)position,(s32)velocity);
            hero_fire_anim(-1);
            *(s32 *)(vars+0x2C)=13;
            *(s32 *)(vars+0x28)=rumble_start(bouncer_fire_rumble,0);
        }
        if(!(*(s32 *)(hero_pad+0x1A0)&hero.fireButton) || !ammo_get(-1) || !hero.firing) {
            if(*(s32 *)(vars+0x28)>=0) {
                rumble_stop(*(s32 *)(vars+0x28),0);
                *(s32 *)(vars+0x28)=-1;
            }
        }
        *(f32 *)(vars+0x20)=1.0f / ((BouncerWeaponRow *)weapon_table_l01)[item_weapon_rows[0x13]].cooldown;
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
extern u8 *bouncer_canister_spawn(s32, s32, s32);

/* Launches a Bouncer canister from position with velocity, heavy when the gun is class 0xE9E,
   and records the gun as its owner. */
void bouncer_canister_launch(u8 *gun, s32 position, s32 velocity) {
    u8 *canister = bouncer_canister_spawn(position, velocity, *(s16 *)(gun + 170) == 0xE9E);
    if (canister != 0) {
        *(u8 **)(canister + 184) = gun;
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
            u8 *smoke_vars = smoke + 32;

            *(s16 *)(smoke + 10) = 100;
            *(s32 *)(smoke_vars + 4) = 2;
            *(u8 *)(smoke_vars + 10) = 127;
            *(u8 *)(smoke_vars + 11) = *(u8 *)(smoke + 10);
        }
    }
    vec_set_length((f32 *)bouncer_muzzle_light_template, (s32)velocity, 1.5f);
    light_moby_spawn(bouncer_muzzle_light_template, muzzle, 0, 0);
}
/* localdecomp:end func_L01_0031D218 */

/* localdecomp:start func_L01_0031D398 */
extern void landing_marker_draw(u8 *, u8 *, s32, s32, float);
/* Draw callback that shows the Bouncer's landing marker while pvars+0x24 is set. */
void bouncer_marker_draw(u8 *gun) {
    u8 *vars = *(u8 **)(gun + 104);
    if (*(s32 *)(vars + 36) != 0) {
        landing_marker_draw(vars, vars + 16, 0, 1, 1.0f);
    }
}
/* localdecomp:end func_L01_0031D398 */

/* localdecomp:start func_L01_0031D3D0 */
typedef int Q_0031D3D0 __attribute__((mode(TI)));
__asm__(".extern D_L01_001DC888, 4");
__asm__(".extern D_L01_001DC87C, 4");
extern f32 bouncer_canister_heavy_model_scale;
extern f32 bouncer_canister_model_scale;
/* Spawns a Bouncer canister (class 0xE64) at pos with the given velocity, a random orientation
   and spin, and a trail. heavy picks the other scale factor. Returns the moby or 0. */
u8 *bouncer_canister_spawn(s32 pos, s32 velocity, s32 heavy)
{
    extern u8 *moby_spawn(s32, s32);
    extern f32 rand_angle(void);
    extern void mat3_from_euler_vu0(u8 *, u8 *);
    extern f32 rand_range(f32, f32);
    extern void quaternion_from_axis_angle(f32 *, u8 *, f32);
    extern s32 projectile_curve_acquire(u8 *, s32, f32, f32, f32);
    extern void moby_update_bounds(u8 *);
    u8 *canister = moby_spawn(0xE64, 0x80);
    u8 *vars;
    f32 spin_angle;
    if (canister != 0) {
        canister[0x30] = *(u16 *)(canister + 0x32) = 0xFF;
        *(u16 *)(canister + 0x34) |= 0x100;
        canister[0x20] = 0;
        vars = *(u8 **)(canister + 0x68);
        *(Q_0031D3D0 *)(canister + 0x10) = *(Q_0031D3D0 *)pos;
        *(Q_0031D3D0 *)vars = *(Q_0031D3D0 *)velocity;
        *(s32 *)(vars + 0x2C) = heavy;
        *(s32 *)(vars + 0x24) = 0;
        *(s32 *)(vars + 0x28) = 12;
        *(f32 *)(canister + 0xF0) = rand_angle();
        *(f32 *)(canister + 0xF4) = rand_angle();
        *(f32 *)(canister + 0xF8) = rand_angle();
        mat3_from_euler_vu0(canister + 0xC0, canister + 0xF0);
        spin_angle = rand_range(0.062831856f, 0.12566371f);
        quaternion_from_axis_angle((f32 *)(vars + 0x10), canister + 0xD0, spin_angle);
        if (heavy) *(f32 *)(canister + 0x2C) *= bouncer_canister_heavy_model_scale;
        else *(f32 *)(canister + 0x2C) *= bouncer_canister_model_scale;
        *(s32 *)(vars + 0x30) = projectile_curve_acquire(canister, 0, 1.0f, 1.0f, 1.0f);
        moby_update_bounds(canister);
    }
    return canister;
}
/* localdecomp:end func_L01_0031D3D0 */

/* localdecomp:start func_L01_0031D510 */
#include "vu0.h"
typedef int Q_0031D510 __attribute__((mode(TI)));
typedef struct { u8 b[8]; } Opt_0031D510;
typedef struct {
    Q_0031D510 start, end, velocity;
    u8 *moby;
    Opt_0031D510 *options;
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
extern Opt_0031D510 bouncer_canister_sweep_options[];
extern u8 item_weapon_rows[];
extern G_31DB28 weapon_table_l01[];
extern Q_0031D510 coll_resolved_position[];
extern ShotHitMoby *hero_moby[];
extern u8 zero_vector[8];
extern s32 level_custom_gravity[] __attribute__((section(".sdata")));
extern s32 gravity_cylinder_mode[] __attribute__((section(".sdata")));
extern f32 bouncer_canister_bounce_keep, bouncer_canister_radius, bouncer_canister_hit_radius, bouncer_canister_heavy_radius_scale, bouncer_canister_heavy_hit_radius, bouncer_canister_roll_damping;
extern s32 bouncer_canister_roll_time;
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
void bouncer_canister_update(u8 *canister) {
    extern void gravity_direction(u8 *, f32 *, s32);
    extern u8 *particle_spawn_smoke_0031D510(void *, f32, f32, f32, f32, s32, void *, u32, s32);
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(u8 *, u8 *);
    extern void projectile_curve_update(s32, u8 *, s32);
    extern void projectile_gravity(u8 *, u8 *, f32);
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
    extern s32 moby_play_sound(s32, s32, u8 *);
    extern void moby_gravity_up(u8 *, f32 *, s32);
    extern f32 vec3_dot(void *, void *);
    extern void vec_scale(void *, void *, f32);
    extern void bouncer_canister_burst(u8 *);
    extern void moby_remove(Moby_0031BEF0 *);
    extern void blob_shadow_add(u8 *, f32);
    f32 normal[4] __attribute__((aligned(16)));
    f32 old_position[4] __attribute__((aligned(16)));
    f32 b[4] __attribute__((aligned(16)));
    f32 c[4] __attribute__((aligned(16)));
    CanisterSweepRequest move;
    CanisterDamageRecord damage;
    f32 axis[4] __attribute__((aligned(16)));
    f32 along[4] __attribute__((aligned(16)));
    u8 *vars = *(u8 **)(canister + 0x68);
    f32 scale;

    gravity_direction(canister + 0x10, normal, 1);
    if (hero_ground_carry_check()) {
        vec_copy_unless_flag(canister + 0x10, canister + 0x10);
    }
    switch (canister[0x20]) {
    case 0: {
        s32 hit_result;
        f32 radius;
        f32 factor;
        u8 *pos;
        *(Q_0031D510 *)old_position = *(Q_0031D510 *)(canister + 0x10);
        vec_add_ab(canister + 0x10, canister + 0x10, vars);
        projectile_curve_update(*(s32 *)(vars + 0x30), vars, 0);
        projectile_gravity(canister + 0x10, vars, 0.0058400002f);
        timer_tick((s32)(vars + 0x28));
        if (*(s32 *)(vars + 0x28) != 0) {
            s32 i;
            for (i = 0; i < 3; i++) {
                s32 life;
                f32 size;
                s32 sign;
                u8 *p;
                *(Q_0031D510 *)c = *(Q_0031D510 *)(canister + 0x10);
                math_lerp_vec4(b, old_position, c, (f32)i * 0.3333f);
                life = rand_below(6);
                sign = rand_below(2);
                size = (f32)*(s32 *)(vars + 0x28) / 42.0f * 65000.0f;
                p = particle_spawn_smoke_0031D510((u8 *)b, 0.025f, 1.0f, 1.0f, size + 10000.0f,
                    sign ? -life : life, (f32 *)zero_vector, 0x80808080, 1);
                if (p != 0) {
                    u8 *q = p + 0x20;
                    *(s16 *)(p + 0xA) = 42;
                    *(s32 *)(q + 4) = 2;
                    q[0xA] = 0x7F;
                    q[0xB] = p[0xA];
                }
            }
        }
        {
            *(Opt_0031D510 *)b = bouncer_canister_sweep_options[0];
            factor = 1.5f;
            if ((f32)*(s32 *)(vars + 0x24) == 3.0f) {
                factor = 0.0f;
            }
            radius = bouncer_canister_hit_radius;
            if (*(s32 *)(vars + 0x2C) != 0) {
                radius = bouncer_canister_heavy_hit_radius;
            }
            move.start = *(Q_0031D510 *)old_position;
            move.end = *(Q_0031D510 *)(canister + 0x10);
            move.velocity = *(Q_0031D510 *)vars;
            move.moby = canister;
            move.options = (Opt_0031D510 *)b;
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
                    moby_remove((Moby_0031BEF0 *)canister);
                    return;
                }
            }
            pos = canister + 0x10;
            *(Q_0031D510 *)pos = move.end;
            *(Q_0031D510 *)vars = move.velocity;
            quat_rotate_vec(canister + 0xC0, canister + 0xC0, vars + 0x10);
            quat_rotate_vec(canister + 0xD0, canister + 0xD0, vars + 0x10);
            quat_rotate_vec(canister + 0xE0, canister + 0xE0, vars + 0x10);
            damage.kind = 0x01030000;
            damage.owner = canister;
            damage.enabled = 1;
            damage.damage = (weapon_table_l01 + item_weapon_rows[0x13])->damage;
            *(Q_0031D510 *)damage.dir = *(Q_0031D510 *)vars;
            vec_set_length(damage.dir, (s32)damage.dir, 1.0f);
            damage.dir[3] = 5627.9248046875f;
            damage.type = 3;
            damage.klass = *(u16 *)(canister + 0xAA);
            damage.flag = 1;
            if (ball_damage(pos, 1, hero_moby[0], &damage, radius + 0.5f)) {
                bouncer_canister_burst(canister);
                moby_remove((Moby_0031BEF0 *)canister);
                return;
            }
            if (hit_result > 0) {
                *(Q_0031D510 *)c = *(Q_0031D510 *)vars;
                c[2] = 0.0f;
                vec3_cross(c, c, normal);
                vec_set_length(c, (s32)c, 1.0f);
                quaternion_from_axis_angle((f32 *)(vars + 0x10), (u8 *)c, rand_range(0.06283185631036758f, 0.12566371262073517f));
                moby_play_sound(1, 0, canister);
                *(s32 *)(vars + 0x24) += 1;
                if (*(s32 *)(vars + 0x24) >= 4) {
                    f32 roll_speed;
                    f32 dot;
                    *(Q_0031D510 *)(canister + 0x10) = coll_resolved_position[0];
                    canister[0x20] = 1;
                    roll_speed = bouncer_canister_radius * 0.06283185631036758f;
                    *(s32 *)(vars + 0x20) = (bouncer_canister_roll_time * 5 + 2) / 6;
                    if (*(s32 *)(vars + 0x2C) != 0) {
                        roll_speed *= bouncer_canister_heavy_radius_scale;
                    }
                    moby_gravity_up(canister, axis, 1);
                    dot = vec3_dot(axis, vars);
                    vec_scale(along, axis, dot);
                    vec_sub_ab(vars, vars, along);
                    vec_set_length((f32 *)vars, (s32)vars, roll_speed);
                    *(Q_0031D510 *)(vars + 0x10) = *(Q_0031D510 *)c;
                    *(f32 *)(vars + 0x1C) = 0.06283185631036758f;
                }
            }
        }
        break;
    }
    case 1: {
        f32 drag;
        vec_add_ba(canister + 0x10, canister + 0x10, vars);
        quaternion_from_axis_angle(old_position, vars + 0x10, *(f32 *)(vars + 0x1C));
        quat_rotate_vec(canister + 0xC0, canister + 0xC0, old_position);
        quat_rotate_vec(canister + 0xD0, canister + 0xD0, old_position);
        quat_rotate_vec(canister + 0xE0, canister + 0xE0, old_position);
        drag = (bouncer_canister_roll_damping - 1.0f) * 1.2f + 1.0f;
        *(f32 *)(vars + 0x1C) *= drag;
        vec_scale(vars, vars, drag);
        if (timer_tick((s32)(vars + 0x20))) {
            bouncer_canister_burst(canister);
            moby_remove((Moby_0031BEF0 *)canister);
            return;
        }
        break;
    }
    case 2:
        moby_remove((Moby_0031BEF0 *)canister);
        return;
    }
    scale = bouncer_canister_radius;
    if (*(s32 *)(vars + 0x2C) != 0) {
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
void bouncer_canister_discard(u8 *canister) {
    canister[32] = 2;
}
/* localdecomp:end func_L01_0031DB60 */

/* localdecomp:start func_L01_0031DB70 */
extern s32 moby_play_sound(s32, s32, u8 *);
extern void explosion_spawn(float, u8 *,
                              s32, s32, s32, s32, s32, s32, s32,
                              s32, s32, s32, s32, s32, s32, s32,
                              s32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                              float, float, float);
extern void gravity_up(u8 *, float *);
extern void vec_set_length(f32 *, s32, f32);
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
void bouncer_canister_burst(u8 *canister) {
    int i;
    float up_basis[3][4];
    float perpendicular[4];
    float direction[4];
    u8 *vars = *(u8 **)(canister + 0x68);
    u8 *bomblet;
    float strength;
    float heading;
    float elevation;
    float speed;
    int j;

    moby_play_sound(0, 0, canister);
    strength = 0.7f;
    for (j = 0; j < 2; j++) {
        explosion_spawn(strength, canister + 0x10, 1, 14, 10, 15, 10, 20, 0,
                          1, 0, 1, 0, 0, 0, 0, carry_platform, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                          0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0.0f, 0.0f, 0.0f);
        strength += 0.3f;
    }
    gravity_up(canister + 0x10,up_basis[2]);
    perpendicular[0] = up_basis[2][2];
    perpendicular[1] = up_basis[2][2];
    perpendicular[2] = -(up_basis[2][0] + up_basis[2][1]);
    vec_set_length(up_basis[0], (s32)perpendicular, 1.0f);
    vec3_cross(up_basis[1], up_basis[0], up_basis[2]);
    up_basis[0][3] = up_basis[1][3] = up_basis[2][3] = 0.0f;
    for (i = 0; i < bouncer_bomblet_count; i++) {
        heading = rand_angle();
        if (*(s32 *)(vars + 0x2C) != 0) {
            elevation = rand_range(0.69813168f, 1.30899692f);
            speed = rand_range(4.0f, 12.0f) * 0.020000001f;
        } else {
            elevation = rand_range(0.87266463f, 1.57079637f);
            speed = rand_range(4.0f, 9.0f) * 0.020000001f;
        }
        dir_from_angles(direction, speed, heading, elevation);
        direction[3] = 0.0f;
        vec_rotate_by_matrix(direction, direction, up_basis[0]);
        bomblet = bouncer_bomblet_spawn(canister + 0x10,direction, i, *(s32 *)(vars + 0x2C), 0);
        if (bomblet != 0) *(s32 *)(bomblet + 0xB8) = *(s32 *)(canister + 0xB8);
    }
    projectile_curve_release(*(s32 *)(vars + 0x30));
}
/* localdecomp:end func_L01_0031DB70 */

/* localdecomp:start func_L01_0031DE80 */
typedef int Q_0031DE80 __attribute__((mode(TI)));
typedef union { Q_0031DE80 q; f32 f[4]; } V_0031DE80;
/* Update of a small flying shot: moves it under gravity, checks for a hit and queues its draw
   callback. It is removed as soon as it leaves the view, after a hit, or when its timer ends. */
void arcing_shot_update(u8 *shot) {
    extern f32 rand_range(f32, f32);
    extern void projectile_gravity(u8 *, u8 *, f32);
    extern void vec_copy_unless_flag(u8 *, u8 *);
    extern void projectile_curve_update(s32, u8 *, s32);
    extern void arcing_shot_hit_test(u8 *, void *);
    extern s32 sphere_frustum_classify(void *, f32);
    extern s32 timer_tick(s32);
    extern void projectile_curve_release(s32);
    extern void moby_remove(Moby_0031BEF0 *);
    extern void draw_callback_add_0031DE80(void *, u8 *);
    extern void arcing_shot_draw(u8 *);
    V_0031DE80 old_position, bounds;
    u8 *vars = *(u8 **)(shot + 0x68);
    switch (shot[0x20]) {
    case 0:
        shot[0x20] = 1;
    case 1:
        old_position.q = *(Q_0031DE80 *)(shot + 0x10);
        {
            Q_0031DE80 a, b, r;
            __asm__("lqc2 %0, %1" : "=j"(a) : "m"(*(Q_0031DE80 *)(shot + 0x10)));
            __asm__("lqc2 %0, %1" : "=j"(b) : "m"(*(Q_0031DE80 *)vars));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(b), "j"(a));
            __asm__("sqc2 %1, %0" : "=m"(*(Q_0031DE80 *)(shot + 0x10)) : "j"(r));
        }
        projectile_gravity(shot + 0x10, vars, rand_range(4.0f, 7.0f) * 0.00040000002f);
        vec_copy_unless_flag(shot + 0x10, shot + 0x10);
        projectile_curve_update(*(s32 *)(vars + 0x1C), vars, 0);
        arcing_shot_hit_test(shot, &old_position);
        bounds.q = *(Q_0031DE80 *)(shot + 0x10);
        bounds.f[3] = 0.1f;
        if (sphere_frustum_classify(&bounds, 96.0f) > 0) {
            if (timer_tick((s32)(vars + 0x10))) shot[0x20] = 2;
            break;
        }
    case 2:
        projectile_curve_release(*(s32 *)(vars + 0x1C));
        moby_remove((Moby_0031BEF0 *)shot);
        return;
    }
    draw_callback_add_0031DE80(arcing_shot_draw, shot);
}
/* localdecomp:end func_L01_0031DE80 */

/* localdecomp:start func_L01_0031DFD8 */

extern ShotCollResult coll_result[];
extern ShotHitMoby *hero_moby[];
extern u8 arcing_shot_weapon_row[];
extern G_31DB28 weapon_table_l01[];
extern s32 coll_line(void *, void *, s32, u8 *, s32);
extern void vec_set_length(f32 *, s32, f32);
extern void damage_info_fill(H_31DB28 *, u8 *, s32, f32, f32 *);
extern void damage_queue(ShotHitMoby *, H_31DB28 *);
extern void arcing_shot_impact_burst(u8 *, s32, s32, u8 *);

/* Collision test of a flying shot from a1 to its current position. On a hit it damages an enemy
   (or a moby with flag 0x4000) with a tenth of the weapon's damage, throws an impact burst and
   marks the shot for removal. */
void arcing_shot_hit_test(u8 *shot, void *old_position) {
    f32 v[4];
    H_31DB28 damage;
    s32 velocity = *(s32 *)(shot + 104);
    ShotHitMoby *victim;

    if (coll_line(old_position, shot + 16, 0, shot, 0) == 0) {
        return;
    }
    victim = coll_result[0].x18;
    if (victim != 0) {
        if (victim != hero_moby[0] && (victim->class_data[70] == 5 || (victim->flags & 0x4000))) {
            vec_set_length(v, velocity, 1.0f);
            damage_info_fill(&damage, shot, 0x410000, (weapon_table_l01 + arcing_shot_weapon_row[0])->damage * 0.1f, v);
            damage.b18 = 5;
            damage.b19 = 3;
            damage.h1A = *(u16 *)(shot + 170);
            damage_queue(coll_result[0].x18, &damage);
            arcing_shot_impact_burst(shot + 16, 10, 1, shot);
        }
        if (coll_result[0].x18 != 0) {
            shot[32] = 2;
            return;
        }
    }
    arcing_shot_impact_burst(shot + 16, 15, 0, shot);
    shot[32] = 2;
}
/* localdecomp:end func_L01_0031DFD8 */

/* localdecomp:start func_L01_0031E148 */
typedef int Q_0031E148 __attribute__((mode(TI)));
typedef union { Q_0031E148 q; f32 f[4]; } V_0031E148;
typedef struct { u8 pad0[0x14]; f32 scroll, distance; } ArcingShotDrawVars;
extern u8 arcing_shot_weapon_row[];
extern G_31DB28 weapon_table_l01[];
/* Draw callback of the flying shot: three glowing billboards, plus streaks once it has traveled
   1.5 units. Weapon level 4 and up shifts the color. */
void arcing_shot_draw(u8 *shot) {
    extern f32 vec_length(void *);
    extern float rand_angle(void);
    extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);
    extern void fx_moby_quad(u8 *, f32 *, s32, u32, u32, f32, f32, f32, s32);
    V_0031E148 zero;
    ArcingShotDrawVars *vars = *(ArcingShotDrawVars **)(shot + 0x68);
    u32 color, start, end;
    zero.q = 0;
    zero.f[3] = 1.0f;
    vars->scroll -= 0.1f;
    if (vars->scroll <= -8.0f) vars->scroll += 8.0f;
    vars->distance += vec_length(vars);
    color = 0x40801010;
    start = 0x7F801010;
    end = 0x00801010;
    {
    s32 level = ((E240_321CB8 *)weapon_table_l01)[arcing_shot_weapon_row[0]].x1;
    if (level >= 4) {
        color = 0x40801030;
        start = 0x7F801030;
        end = 0x00801030;
    }
    }
    fx_billboard(shot + 0x10, 0x31, color, 1, 0.35f, 0.0f, rand_angle());
    fx_billboard(shot + 0x10, 0x31, 0x707F7F7F, 1, 0.25f, 0.0f, rand_angle());
    fx_billboard(shot + 0x10, 0x2F, 0x407F7F7F, 1, 0.11f, 0.0f, rand_angle());
    if (vars->distance > 1.5f) {
        fx_moby_quad(shot, zero.f, 1, 0x7F804040, 0x00804040, 0.05f, 1.8f, vars->scroll, 0x17);
        fx_moby_quad(shot, zero.f, 1, start, end, 0.22f, 1.8f, vars->scroll, 0x17);
        fx_moby_quad(shot, zero.f, 1, start, end, 0.22f, 1.8f, vars->scroll, 0x17);
    }
}
/* localdecomp:end func_L01_0031E148 */
