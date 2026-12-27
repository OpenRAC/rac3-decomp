#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
extern struct CollResult coll_result_us[];
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/gameplay_types.h"
#include "structs/globals_gameplay.h"
extern u8 *hero_moby[];

/* localdecomp:start func_L01_002F9B30 */
#include "vu0.h"
extern s32 water_tiles_us;
__asm__(".extern D_L01_001E1110, 4");
extern s32 water_tile_count_us;
extern f32 D_L01_001EAAA8[];
extern s32 D_L01_001D9EA0;
/* One frame of a bomb in the air: applies gravity, moves it, leaves a trail and tests for a hit.
   Falling into liquid makes a splash and switches it to the underwater behavior; hitting
   something, or the fuse running out, explodes it. */
void bomb_update_flight_us(struct Moby *m) {
    extern void projectile_curve_update(s32,void *,s32);
    extern void vec_copy_unless_flag(void *,void *);
    extern void carry_vector_if_platform(void *,void *);
    extern void projectile_gravity(void *,void *,f32);
    extern void bomb_spawn_trail_us(struct Moby *);
    extern void set_vector_length_xy_us(void *,void *,f32);
    extern s32 coll_line_us(void *,void *,s32,void *,void *);
    extern s32 collision_hit_material_us(void);
    extern void water_grid_disturb(s32,s32,s32,f32,f32,f32,f32);
    extern u8 *fx_ring_spawn_level(void *,s32,f32,f32);
    extern f32 rand_angle_us(void);
    extern f32 rand_range_us(f32,f32);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    extern s32 rand_int_us(s32,s32);
    extern s32 rand_below_us(s32);
    extern void particle_spawn_falling_us(void *,void *,s32,s32);
    extern void vec_reflect(void *,void *,void *);
    extern void vec_set_length_us(void *,void *,f32);
    extern s32 timer_tick_us(s32 *);
    extern void projectile_curve_release(s32);
    extern void bomb_explode_us(struct Moby *,void *,void *);
    vu0_v4 old,shock,normal;
    BombDamageRecord packet;
    vu0_v4 position,velocity;
    struct BombVars *d=m->pvar;
    *(vu0_q *)&shock=0;
    *(vu0_q *)&normal=0;
    shock.z=0.0333333351f;
    old=m->position;
    normal.z=1.0f;
    vec_add_ba(&m->position,d,&m->position);
    projectile_curve_update(d->shadow,d,0);
    vec_copy_unless_flag(&m->position,&m->position);
    carry_vector_if_platform(d,d);
    projectile_gravity(&m->position,d,0.00305555575f);
    bomb_spawn_trail_us(m);
    packet.object=m;
    packet.flags=0x1030000;
    if (d->countdown<290) packet.flags=0x1030001;
    packet.scale=1.0f;
    packet.enabled=1;
    packet.vector=d->velocity;
    set_vector_length_xy_us(&packet.vector,&packet.vector,1.0f);
    packet.vector.z=1.0f;
    packet.vector.w=5627.9248046875f;
    packet.mode=2;
    packet.oclass=m->oclass;
    packet.active=1;
    if (coll_line_us(&old,&m->position,0x10,m,&packet)) {
        if (collision_hit_material_us()==0 && d->velocity.z<0.0f) {
            u8 *r;
            s32 i;
            water_grid_disturb(water_tiles_us,water_tile_count_us,1,m->position.x,m->position.y,0.5f,-0.35f);
            qzero(d);
            d->landed=1;
            d->velocity.z=-0.0250000022f;
            position.x=m->position.x;
            position.y=m->position.y;
            position.z=D_L01_001EAAA8[0];
            r=fx_ring_spawn_level(&position,3,2.0f,1.025f);
            if (r) r[0x23]=0x70;
            { vu0_v4 *pv=&velocity;
            i=15;
            do {
                f32 angle=rand_angle_us();
                f32 speed=rand_range_us(0.0f,0.0500000045f);
                s32 life;
                velocity.x=fast_cos_us(angle)*speed;
                velocity.y=fast_sin_us(angle)*speed;
                velocity.z=rand_range_us(0.0500000045f,0.108333342f);
                life=rand_int_us(90,120);
                particle_spawn_falling_us(&position,pv,rand_below_us(2),life);
            } while (--i>=0);
            }
        } else {
            if (coll_result_us->moby) {
                if (coll_result_us->moby==hero_moby[0] || ((struct Moby *)coll_result_us->moby)->oclass==0xC0) {
                    if (d->countdown>=290) goto done;
                }
                if (((struct Moby *)coll_result_us->moby)->update==(u8 *)D_L01_001D9EA0 && ((struct Moby *)coll_result_us->moby)->oclass!=0x336) goto done;
                m->class_byte=1;
                m->position=coll_result_us->pos;
                vec_reflect(&shock,d,&coll_result_us->normal);
                vec_set_length_us(&shock,&shock,0.0333333351f);
                vec_set_length_us(&normal,&coll_result_us->normal,1.0f);
            } else if (coll_result_us->surface>0) {
                m->class_byte=1;
                m->position=coll_result_us->pos;
                vec_reflect(&shock,d,&coll_result_us->normal);
                vec_set_length_us(&shock,&shock,0.0333333351f);
                vec_set_length_us(&normal,&coll_result_us->normal,1.0f);
            }
        }
    } else if (timer_tick_us(&d->countdown)) {
        m->class_byte=1;
        vec_add_ab(&shock,&shock,d);
    }
done:
    if (m->class_byte) {
        projectile_curve_release(d->shadow);
        bomb_explode_us(m,&shock,&normal);
    }
}
/* localdecomp:end func_L01_002F9B30 */
