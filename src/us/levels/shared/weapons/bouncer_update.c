#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "common.h"
extern s32 timer_tick_us(s32);
#include "vu0.h"
#define CHK(m) ((m) != 0 && ((struct Moby *)(m))->pclass != 0 && ((struct Moby *)(m))->pclass->kind == 18)
#include "vu0.h"
#include "structs/pad.h"
#include "structs/weapon.h"
#include "structs/weapons_types.h"


/* localdecomp:start func_L01_0031C890 */
extern struct Hero hero_us;
extern u8 item_weapon_rows_us[],item_flags_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern s32 D_L01_001E1810;
extern s32 game_mode_current_us;
extern struct Pad *hero_pad_us;
extern u8 bouncer_fire_rumble_us[];
/*
 * The Bouncer's update; `moby_play_sound_us` entry 0 fires, 1 is no ammo, 3 the timer ending with
 * ammo.
 */
void bouncer_update_us(struct Moby *object) {
    extern s32 timer_tick_us(s32);
    extern void func_L01_004FC518_0031C890(s32,s32);
    extern void moby_anim_blend_flags(struct Moby *,s32,s32,s32,s32);
    extern void bouncer_muzzle_position(struct Moby *,void *);
    extern f32 *moby_damage_record_us(void *);
    extern void lob_velocity(void *,void *,void *,s32,f32,f32,f32,f32);
    extern s32 throw_landing_find_us(void *,void *,void *,void *,void *,void *,void *,f32);
    extern void timer_tick_seconds(void *);
    extern s32 ammo_get(s32);
    extern s32 moby_play_sound_us(s32,s32,struct Moby *);
    extern void hero_fire_stop(void);
    extern void ammo_use(s32,s32);
    extern void bouncer_muzzle_us(struct Moby *,u8 *,u8 *);
    extern void bouncer_canister_launch(struct Moby *,s32,s32);
    extern void hero_fire_anim_us(s32);
    extern s32 rumble_start(void *,s32);
    extern void rumble_stop(s32,s32);
    extern void draw_callback_add(void *,struct Moby *);
    extern void bouncer_marker_draw(u8 *);
    f32 position[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    struct BouncerVars *s=object->pvar;
    u8 *target;
    f32 *health;
    s32 allowed;
    s32 hadTimer;
    if(!object->state) {
        object->state=1;
        s->unk_28=-1;
        *(s32 *)&s->timer=0;
        s->unk_2C=0;
        D_L01_001E1810=20;
    }
    if(hero_us.state==1) func_L01_004FC518_0031C890(29,1);
    if(((BouncerWeaponRow *)weapon_table_l01_us)[item_weapon_rows_us[0x13]].level>=2) item_flags_us[0x13]|=0x20;
    if(object->prev_seq==object->cur_seq && (object->anim_flags&2)) moby_anim_blend_flags(object,1,0,2,0);
    bouncer_muzzle_position(object,position);
    target=0;
    if((u8 *)hero_us.lockon_target && ((u8 *)hero_us.lockon_target)[0x20]!=0xFE && ((u8 *)hero_us.lockon_target)[0x20]!=0xFD) {
        health=moby_damage_record_us(hero_us.lockon_target);
        if(health && *health>0.0f) target=hero_us.lockon_target;
    }
    allowed=1;
    if(hero_us.state==29) {
        if(!timer_tick_us((s32)&hero_us.aim_fire_delay)) allowed=0;
    } else hero_us.aim_fire_delay=40;
    lob_velocity(velocity,position,target,0,1.6f,10.0f,0.25f,0.00405555591f);
    s->unk_24=throw_landing_find_us(position,velocity,s,s->out_direction,object,0,0,0.00405555591f);
    hadTimer=1;
    if (!(s->timer<=0.0f)) {
    } else {
        hadTimer=0;
    }
    timer_tick_seconds(&s->timer);
    if(hadTimer && s->timer<=0.0f) {
        if(ammo_get(-1)) moby_play_sound_us(3,0,object);
    }
    if(s->unk_2C && timer_tick_us((s32)(&s->unk_2C))) hero_fire_stop();
    if((hero_pad_us->pressed & hero_us.item_slots[0].fire_button) && !ammo_get(-1)) {
        moby_play_sound_us(1,0,object);
        D_L01_001E1810=20;
    }
    if(!game_mode_current_us && s->timer==0.0f && !hero_us.no_firing && object->prev_seq<2 &&
       (hero_pad_us->held&hero_us.item_slots[0].fire_button) && hero_us.item_slots[0].ticks>=23 && allowed) {
        if(ammo_get(-1)) {
            moby_play_sound_us(0,0,object);
            ammo_use(-1,1);
            bouncer_muzzle_us(object,(u8 *)position,(u8 *)velocity);
            moby_anim_blend_flags(object,2,0,2,0);
            bouncer_canister_launch(object,(s32)position,(s32)velocity);
            hero_fire_anim_us(-1);
            s->unk_2C=16;
            s->unk_28=rumble_start(bouncer_fire_rumble_us,0);
        }
        if(!(hero_pad_us->held&hero_us.item_slots[0].fire_button) || !ammo_get(-1) || !hero_us.firing) {
            if(s->unk_28>=0) {
                rumble_stop(s->unk_28,0);
                s->unk_28=-1;
            }
        }
        s->timer=1.0f / ((BouncerWeaponRow *)weapon_table_l01_us)[item_weapon_rows_us[0x13]].cooldown;
    }
    draw_callback_add(bouncer_marker_draw,object);
}
/* localdecomp:end func_L01_0031C890 */
