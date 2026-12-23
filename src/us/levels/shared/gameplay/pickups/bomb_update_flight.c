#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_002F9B08 (src/levels/shared/L01_002F7800.c). */
#include "common.h"
#include "vu0.h"
extern u8 coll_result_us[];
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern u8 *hero_moby[];

/* localdecomp:start func_L01_002F9B30 */
#include "vu0.h"
typedef struct { vu0_v4 vector; u8 *object; u32 flags; u8 mode,active; u16 oclass; f32 scale; s32 enabled; } BombDamageRecord;
typedef struct { u8 pad[0x18]; u8 *object; s32 count; vu0_v4 position; u8 pad30[0x10]; vu0_v4 normal; } BombFlightCollResult;
extern s32 water_tiles_us;
__asm__(".extern D_L01_001E1110, 4");
extern s32 water_tile_count_us;
extern f32 D_L01_001EAAA8[];
extern u8 coll_result_us[];
extern u8 *hero_moby[];
extern s32 D_L01_001D9EA0;
void bomb_update_flight_us(u8 *m) {
    extern void projectile_curve_update(s32,void *,s32);
    extern void vec_copy_unless_flag(void *,void *);
    extern void carry_vector_if_platform(void *,void *);
    extern void projectile_gravity(void *,void *,f32);
    extern void bomb_spawn_trail_us(u8 *);
    extern void func_00388880(void *,void *,f32);
    extern s32 func_003CE740(void *,void *,s32,void *,void *);
    extern s32 func_003D00C0(void);
    extern void water_grid_disturb(s32,s32,s32,f32,f32,f32,f32);
    extern u8 *fx_ring_spawn_level(void *,s32,f32,f32);
    extern f32 func_0037E2A8(void);
    extern f32 func_0037E250(f32,f32);
    extern f32 func_00388960(f32);
    extern f32 func_00388978(f32);
    extern s32 func_0037E208(s32,s32);
    extern s32 func_0037E1D8(s32);
    extern void particle_spawn_falling_us(void *,void *,s32,s32);
    extern void vec_reflect(void *,void *,void *);
    extern void func_00388830(void *,void *,f32);
    extern s32 func_00388398(s32 *);
    extern void projectile_curve_release(s32);
    extern void bomb_explode_us(u8 *,void *,void *);
    vu0_v4 old,shock,normal;
    BombDamageRecord packet;
    vu0_v4 position,velocity;
    u8 *d=*(u8 **)(m+0x68);
    *(vu0_q *)&shock=0;
    *(vu0_q *)&normal=0;
    shock.z=0.0333333351f;
    *(vu0_q *)&old=*(vu0_q *)(m+0x10);
    normal.z=1.0f;
    vec_add_ba(m+0x10,d,m+0x10);
    projectile_curve_update(*(s32 *)(d+0x1C),d,0);
    vec_copy_unless_flag(m+0x10,m+0x10);
    carry_vector_if_platform(d,d);
    projectile_gravity(m+0x10,d,0.00305555575f);
    bomb_spawn_trail_us(m);
    packet.object=m;
    packet.flags=0x1030000;
    if (*(s32 *)(d+0x18)<290) packet.flags=0x1030001;
    packet.scale=1.0f;
    packet.enabled=1;
    *(vu0_q *)&packet.vector=*(vu0_q *)d;
    func_00388880(&packet.vector,&packet.vector,1.0f);
    packet.vector.z=1.0f;
    packet.vector.w=5627.9248046875f;
    packet.mode=2;
    packet.oclass=*(u16 *)(m+0xAA);
    packet.active=1;
    if (func_003CE740(&old,m+0x10,0x10,m,&packet)) {
        if (func_003D00C0()==0 && *(f32 *)(d+8)<0.0f) {
            u8 *r;
            s32 i;
            water_grid_disturb(water_tiles_us,water_tile_count_us,1,*(f32 *)(m+0x10),*(f32 *)(m+0x14),0.5f,-0.35f);
            qzero(d);
            *(s32 *)(d+0x14)=1;
            *(f32 *)(d+8)=-0.0250000022f;
            position.x=*(f32 *)(m+0x10);
            position.y=*(f32 *)(m+0x14);
            position.z=D_L01_001EAAA8[0];
            r=fx_ring_spawn_level(&position,3,2.0f,1.025f);
            if (r) r[0x23]=0x70;
            { vu0_v4 *pv=&velocity;
            i=15;
            do {
                f32 angle=func_0037E2A8();
                f32 speed=func_0037E250(0.0f,0.0500000045f);
                s32 life;
                velocity.x=func_00388960(angle)*speed;
                velocity.y=func_00388978(angle)*speed;
                velocity.z=func_0037E250(0.0500000045f,0.108333342f);
                life=func_0037E208(90,120);
                particle_spawn_falling_us(&position,pv,func_0037E1D8(2),life);
            } while (--i>=0);
            }
        } else {
            if (((BombFlightCollResult *)coll_result_us)->object) {
                if (((BombFlightCollResult *)coll_result_us)->object==hero_moby[0] || *(s16 *)(((BombFlightCollResult *)coll_result_us)->object+0xAA)==0xC0) {
                    if (*(s32 *)(d+0x18)>=290) goto done;
                }
                if (*(u8 **)(((BombFlightCollResult *)coll_result_us)->object+0x64)==(u8 *)D_L01_001D9EA0 && *(s16 *)(((BombFlightCollResult *)coll_result_us)->object+0xAA)!=0x336) goto done;
                m[0xBC]=1;
                *(vu0_q *)(m+0x10)=*(vu0_q *)&((BombFlightCollResult *)coll_result_us)->position;
                vec_reflect(&shock,d,&((BombFlightCollResult *)coll_result_us)->normal);
                func_00388830(&shock,&shock,0.0333333351f);
                func_00388830(&normal,&((BombFlightCollResult *)coll_result_us)->normal,1.0f);
            } else if (((BombFlightCollResult *)coll_result_us)->count>0) {
                m[0xBC]=1;
                *(vu0_q *)(m+0x10)=*(vu0_q *)&((BombFlightCollResult *)coll_result_us)->position;
                vec_reflect(&shock,d,&((BombFlightCollResult *)coll_result_us)->normal);
                func_00388830(&shock,&shock,0.0333333351f);
                func_00388830(&normal,&((BombFlightCollResult *)coll_result_us)->normal,1.0f);
            }
        }
    } else if (func_00388398((s32 *)(d+0x18))) {
        m[0xBC]=1;
        vec_add_ab(&shock,&shock,d);
    }
done:
    if (m[0xBC]) {
        projectile_curve_release(*(s32 *)(d+0x1C));
        bomb_explode_us(m,&shock,&normal);
    }
}
/* localdecomp:end func_L01_002F9B30 */
