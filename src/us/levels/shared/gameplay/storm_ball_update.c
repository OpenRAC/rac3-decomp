#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00309708 (src/levels/shared/L01_003068B8.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
extern u8 plasma_coil_weapon_row_us __attribute__((section(".data")));
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
typedef int q128_003090E0 __attribute__((mode(TI)));
typedef struct {
    union {
        q128_003090E0 q;
        f32 f[4];
    } v;
    void *owner;
    s32 flags;
    u8 b18;
    u8 b19;
    u16 h1A;
    f32 f1C;
    s32 w20;
} Query_003090E0;
#include "vu0.h"

/* localdecomp:start func_L01_00309480 */
typedef struct { s32 a,b,c; } StormTargetFilter;
typedef struct { u8 pad0[0x6C]; f32 f6C; u8 pad70[0xF0-0x70]; } StormBallWeaponRow;
extern StormTargetFilter storm_ball_target_filter_us;
extern StormBallWeaponRow weapon_table_l01_us[];
extern s32 storm_ball_count_us;
__asm__(".extern D_L01_001DC670, 4");
void storm_ball_update_us(u8 *obj) {
    extern u8 *storm_ball_move_us(u8 *);
    extern void func_00388830(void *, void *, f32);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern void damage_queue(void *, void *);
    extern void func_L01_0031AC38(void *, s32, s32);
    extern u8 *gun_aim_target(void *, void *, f32, f32, f32, f32, void *, void *, s32, void *, f32, s32, void *, s32, s32, s32);
    extern s32 target_claimed_free(u8 *,u8 *);
    extern void target_claim(u8 *,u8 *,s32);
    extern void coil_arc_add_us(u8 *,u8 *,s32);
    extern s32 func_00388398(void *);
    extern f32 func_0037E250(f32,f32);
    extern u8 *particle_spawn_sparkle(void *,s32,f32,f32,u32,s32,s32,void *,f32,s32);
    extern void gravity_up(void *,void *);
    extern void coil_arc_sparks_us(f32 *,f32 *,s32,u32);
    extern void projectile_curve_release(s32);
    extern void target_claims_release(u8 *);
    extern void light_remove(s32);
    extern void func_003BD360(void *);
    extern void coil_arcs_update_us(u8 *);
    extern void storm_bolts_update(u8 *);
    extern void storm_ball_draw(u8 *);
    extern void draw_callback_add(void *, void *);
    StormTargetFilter filter=storm_ball_target_filter_us;
    u8 *targets[15];
    vu0_v4 direction;
    Query_003090E0 query;
    s32 hit_count;
    u8 *state=*(u8 **)(obj+0x68);
    u8 *target;
    s32 i;
    u8 **hit;
    switch(obj[0x20]) {
    case 0: case 1:
        *(f32 *)(state+0x4C)+=(0.6f-*(f32 *)(state+0x4C))*0.125f;
        target=storm_ball_move_us(obj);
        if(target) {
            *(vu0_q *)&direction=*(vu0_q *)state;
            func_00388830(&direction,&direction,0.0333333351f);
            damage_info_fill(&query,obj,0x410000,((StormBallWeaponRow *)((s32)weapon_table_l01_us+plasma_coil_weapon_row_us*0xF0))->f6C,&direction);
            query.b18=1;query.b19=3;
            query.h1A=*(u16 *)(obj+0xAA);
            damage_queue(target,&query);
            func_L01_0031AC38(target,0xA0,*(s32 *)(obj+0xB8));
        }
        hit=targets;
        gun_aim_target(obj+0x10,obj+0xC0,6.283185482f,6.283185482f,15.0f,0.0f,&hit_count,hit,15,0,0.0f,0,&filter,1,-1,0);
        for(i=0;i<hit_count;i++,hit++) {
            if(*(s32 *)(state+0x54)<15 && target_claimed_free(obj,*hit)) {
                target_claim(obj,*hit,120);
                coil_arc_add_us(obj,*hit,10);
                func_0039FE80(0,0,obj);
            }
        }
        if(func_00388398(state+0x34)) { obj[0x20]=2; *(s32 *)(state+0x34)=40; }
        break;
    case 2:
        storm_ball_move_us(obj);
        *(f32 *)(state+0x4C)=((f32)*(s32 *)(state+0x34)/40.0f)*0.59000003338f+0.01f;
        *(f32 *)(obj+0x10)+=func_0037E250(-0.1f,0.1f);
        *(f32 *)(obj+0x14)+=func_0037E250(-0.1f,0.1f);
        *(f32 *)(obj+0x18)+=func_0037E250(-0.1f,0.1f);
        qzero(&direction);
        particle_spawn_sparkle(obj+0x10,60,0.15f,1.5f,0x4FFF0000,0,2,&direction,0.00138888892f,1);
        particle_spawn_sparkle(obj+0x10,60,0.125f,1.25f,0x7FFFFFFF,0,2,&direction,0.00138888892f,1);
        if(func_00388398(state+0x34)) obj[0x20]=3;
        break;
    case 3:
        if(*(s32 *)(state+0x54)==0 && *(s32 *)(state+0x58)==0) {
            gravity_up(obj+0x10,&query);
            coil_arc_sparks_us((f32 *)(obj+0x10),(f32 *)&query,6,0x72FF);
            coil_arc_sparks_us((f32 *)(obj+0x10),(f32 *)&query,6,0xFF0000);
            projectile_curve_release(*(s32 *)(state+0x50));
            target_claims_release(obj);
            { s32 light=*(s32 *)(state+0x5C);
            storm_ball_count_us--;
            if(light!=-1) light_remove(light); }
            func_003BD360(obj);
            return;
        }
        break;
    }
    coil_arcs_update_us(obj);
    storm_bolts_update(obj);
    draw_callback_add(storm_ball_draw,obj);
}
/* localdecomp:end func_L01_00309480 */
