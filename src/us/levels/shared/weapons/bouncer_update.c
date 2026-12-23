#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0031CCE8 (src/levels/shared/L01_0031C1D0.c). */
#include "common.h"
typedef struct {
    u8 pad0[0x6C];
    f32 f6C;
    u8 pad70[0x80];
} WeaponDamageRow;
extern s32 func_00388398(s32);
#include "vu0.h"
#define CHK(m) ((m) != 0 && *(u8 **)((m) + 36) != 0 && (*(u8 **)((m) + 36))[70] == 18)
#include "vu0.h"


/* localdecomp:start func_L01_0031C890 */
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
extern N90HeroView hero_us;
extern u8 item_weapon_rows_us[],item_flags_us[];
extern WeaponDamageRow weapon_table_l01_us[];
extern s32 D_L01_001E1810;
extern s32 game_mode_current_us;
extern u8 *hero_pad_us;
extern u8 bouncer_fire_rumble_us[];
/* bouncer_update: the Bouncer's update; func_0039FE80 entry 0 fires, 1 is no ammo, 3 the timer ending with ammo */
void bouncer_update_us(u8 *object) {
    extern s32 func_00388398(s32);
    extern void func_L01_004FC518_0031C890(s32,s32);
    extern void moby_anim_blend_flags(u8 *,s32,s32,s32,s32);
    extern void bouncer_muzzle_position(u8 *,void *);
    extern f32 *func_0037E0B8(void *);
    extern void lob_velocity(void *,void *,void *,s32,f32,f32,f32,f32);
    extern s32 throw_landing_find_us(void *,void *,void *,void *,void *,void *,void *,f32);
    extern void timer_tick_seconds(void *);
    extern s32 ammo_get(s32);
    extern s32 func_0039FE80(s32,s32,u8 *);
    extern void hero_fire_stop(void);
    extern void ammo_use(s32,s32);
    extern void bouncer_muzzle_us(u8 *,u8 *,u8 *);
    extern void bouncer_canister_launch(u8 *,s32,s32);
    extern void hero_fire_anim_us(s32);
    extern s32 rumble_start(void *,s32);
    extern void rumble_stop(s32,s32);
    extern void draw_callback_add(void *,u8 *);
    extern void bouncer_marker_draw(u8 *);
    f32 position[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    u8 *s=*(u8 **)(object+0x68);
    u8 *target;
    f32 *health;
    s32 allowed;
    s32 hadTimer;
    if(!object[0x20]) {
        object[0x20]=1;
        *(s32 *)(s+0x28)=-1;
        *(s32 *)(s+0x20)=0;
        *(s32 *)(s+0x2C)=0;
        D_L01_001E1810=20;
    }
    if(hero_us.state==1) func_L01_004FC518_0031C890(29,1);
    if(((BouncerWeaponRow *)weapon_table_l01_us)[item_weapon_rows_us[0x13]].level>=2) item_flags_us[0x13]|=0x20;
    if(object[0x42]==object[0x43] && (object[0x60]&2)) moby_anim_blend_flags(object,1,0,2,0);
    bouncer_muzzle_position(object,position);
    target=0;
    if(hero_us.target && (hero_us.target)[0x20]!=0xFE && (hero_us.target)[0x20]!=0xFD) {
        health=func_0037E0B8(hero_us.target);
        if(health && *health>0.0f) target=hero_us.target;
    }
    allowed=1;
    if(hero_us.state==29) {
        if(!func_00388398((s32)&hero_us.aimingWait)) allowed=0;
    } else hero_us.aimingWait=40;
    lob_velocity(velocity,position,target,0,1.6f,10.0f,0.25f,0.00405555591f);
    *(s32 *)(s+0x24)=throw_landing_find_us(position,velocity,s,s+0x10,object,0,0,0.00405555591f);
    hadTimer=1;
    if(*(f32 *)(s+0x20)<=0.0f) hadTimer=0;
    timer_tick_seconds(s+0x20);
    if(hadTimer && *(f32 *)(s+0x20)<=0.0f) {
        if(ammo_get(-1)) func_0039FE80(3,0,object);
    }
    if(*(s32 *)(s+0x2C) && func_00388398((s32)(s+0x2C))) hero_fire_stop();
    if((*(s32 *)(hero_pad_us+0x1A4) & hero_us.fireButton) && !ammo_get(-1)) {
        func_0039FE80(1,0,object);
        D_L01_001E1810=20;
    }
    if(!game_mode_current_us && *(f32 *)(s+0x20)==0.0f && !hero_us.noFiring && object[0x42]<2 &&
       (*(s32 *)(hero_pad_us+0x1A0)&hero_us.fireButton) && hero_us.handTicks>=23 && allowed) {
        if(ammo_get(-1)) {
            func_0039FE80(0,0,object);
            ammo_use(-1,1);
            bouncer_muzzle_us(object,(u8 *)position,(u8 *)velocity);
            moby_anim_blend_flags(object,2,0,2,0);
            bouncer_canister_launch(object,(s32)position,(s32)velocity);
            hero_fire_anim_us(-1);
            *(s32 *)(s+0x2C)=16;
            *(s32 *)(s+0x28)=rumble_start(bouncer_fire_rumble_us,0);
        }
        if(!(*(s32 *)(hero_pad_us+0x1A0)&hero_us.fireButton) || !ammo_get(-1) || !hero_us.firing) {
            if(*(s32 *)(s+0x28)>=0) {
                rumble_stop(*(s32 *)(s+0x28),0);
                *(s32 *)(s+0x28)=-1;
            }
        }
        *(f32 *)(s+0x20)=1.0f / ((BouncerWeaponRow *)weapon_table_l01_us)[item_weapon_rows_us[0x13]].cooldown;
    }
    draw_callback_add(bouncer_marker_draw,object);
}
/* localdecomp:end func_L01_0031C890 */
