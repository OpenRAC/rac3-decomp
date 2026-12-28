#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_collision.h"
#include "structs/hero.h"
#include "common.h"
#include "vu0.h"


#include "vu0.h"
#include "structs/moby.h"
#include "structs/weapon.h"
#include "structs/collision_types.h"
struct AgentVarsLocal;
typedef struct AgentVarsLocal {
    u8 pad0[0x30];
    f32 unk_30;
    f32 unk_34;
    f32 unk_38;
    f32 unk_3C;
    f32 unk_40;
    u8 pad44[0x18];
    s32 unk_5C;
    f32 unk_60;
    f32 unk_64;
    s32 unk_68;
    u8 pad6C[0xB4];
    vu0_q unk_120;
    u8 pad130[4];
    u8 unk_134[8];
    s32 unk_13C;
    struct Moby *unk_140;
    s32 unk_144;
    u8 pad148[4];
    f32 unk_14C;
    s32 unk_150;
    u8 pad154[8];
    s16 side_slot;
    u8 pad15E[2];
    AgentQuad unk_160;
    AgentQuad start_position;
    AgentQuad target_position;
    AgentQuad unk_190;
    AgentQuad unk_1A0;
    u8 pad1B0[0x10];
    s32 unk_1C0;
    u8 pad1C4[4];
    f32 unk_1C8;
    f32 unk_1CC;
    struct Moby *unk_1D0;
    f32 unk_1D4;
    u8 pad1D8[0x128];
    struct Moby *unk_300;
    u8 unk_304[4];
    s32 unk_308;
    u8 pad30C[4];
    f32 unk_310;
    f32 unk_314;
    u8 pad318[8];
    AgentQuad unk_320;
    u8 unk_330[0xC];
    s32 unk_33C;
    s32 unk_340;
    s32 unk_344;
} AgentVars;
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern vu0_q hero_side_points_us[] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001E2A40_003C0F78[];
extern s32 agent_shared_ammo_us;
extern void agent_path_find(struct Moby *, f32);
extern void vec3_cross_us(void *, void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern f32 fast_atan2_us(f32, f32);
extern void mat4_from_mat3_us(void *, void *);
extern f32 rand_range_us(f32, f32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(u8 *, s32, s32);
extern void matrix_to_angles_us(void *, void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void gravity_up(u8 *, u8 *);
extern s32 level_custom_gravity_get(void);
extern u8 *target_search_level(void *, s32, f32, f32, f32, f32);


/* localdecomp:start func_L01_003C0F78 */
#include "vu0.h"
extern struct Hero hero_us;
/* Spawns an Agent of Doom at a position and sets it up from the weapon's level: ammunition,
   speeds, and either walking (following the hero or going straight after a nearby target) or
   flying to one of the hero's free slots (V4 and up). Returns the moby, or 0 if none was free. */
u8 *agent_spawn_us(s32 unused, vu0_q *position) {
    extern u8 *moby_spawn_us(s32,s32);
    extern void camera_pointer_list_add(u8 *);
    extern void moby_play_sound_us(s32,s32,u8 *);
    extern f32 rand_range_us(f32,f32);
    extern void agent_list_add(u8 *);
    extern s32 agent_slot_free(void);
    extern s32 AcquireEntitySlot(u8 *,s32,s32 *);
    extern s32 entity_slot_data(s32,s32);
    extern s32 agent_on_gravity_surface(struct Moby *);
    extern s32 level_custom_gravity_get(void);
    extern void gravity_up(u8 *,u8 *);
    extern void vec_set_length_us(void *,void *,f32);
    extern void vec3_cross_us(void *,void *,void *);
    extern void mat4_from_mat3_us(void *,void *);
    extern void matrix_to_angles_us(void *,void *);
    extern f32 fast_atan2_us(f32,f32);
    extern u8 *target_search_level(void *,s32,f32,f32,f32,f32);
    extern void moby_set_state(u8 *,s32,s32);
    extern void agent_path_find(struct Moby *,f32);
    extern s32 agent_slot_claim(s32);
    extern void moby_update_bounds_us(u8 *);
    vu0_v4 basis[3];
    vu0_q matrix[4];
    s32 extra;
    struct Moby *m=(struct Moby *)moby_spawn_us(0x1ADA,0x380);
    struct AgentVars *v;
    s32 level;
    if(m) {
        m->update_dist=127;
        m->draw_dist=127;
        m->in_view=1;
        v=m->pvar;
        *(vu0_q *)&m->position=*position;
        camera_pointer_list_add((u8 *)m);
        moby_play_sound_us(3,0,(u8 *)m);
        v->unk_148=rand_range_us(-50.0f,50.0f)*DEG_TO_RAD(1.0f);
        v->unk_158=27;
        v->settings=&v->scale;
        agent_list_add((u8 *)m);
        if(weapon_table_l01_us[item_weapon_rows_us[0x57]].level>=3) {
            if(agent_slot_free()) v->mode=1;
        } else {
            m->mode_flags&=~0x100;
            v->mode=0;
        }
        v->hero_side_point_index=-1;
        v->unk_64=0.5f;
        v->unk_34=0.25f;
        v->scale=0.45f;
        v->unk_60=DEG_TO_RAD(120.0f);
        v->unk_5C=0.00272222236f;
        v->unk_38=0.75f;
        v->unk_3C=1.0f;
        v->unk_40=DEG_TO_RAD(90.0f);
        v->unk_310=rand_range_us(6.5f,8.0f);
        v->unk_314=rand_range_us(5.5f,6.5f);
        v->unk_6C=-1;
        level=weapon_table_l01_us[item_weapon_rows_us[0x57]].level;
        if(level>0) {
            v->slot=AcquireEntitySlot((u8 *)m,0,&extra);
            v->unk_30C=entity_slot_data(m->oclass,v->slot);
        }
        if(level>=4) m->bangles=5;
        if((u32)(level-1)<3) m->bangles=9;
        else if(level==0) m->bangles=1;
        agent_shared_ammo_us=0;
        v->unk_15E=0;
        if(level==1) v->unk_15E=50;
        else if(level==2) v->unk_15E=50;
        else if(level==3) agent_shared_ammo_us=120;
        else if(level>=4) agent_shared_ammo_us=40;
        if(v->mode==1) v->flags|=4;
        else v->flags|=1;
        walker_set_params(m,0.00194444449f,0.0500000045f,DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME,DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        m->glow_color=0x80808080;
        v->unk_150=rand_range_us(DEG_TO_RAD(75.0f) * NTSC_FRAME_TIME,DEG_TO_RAD(200.0f) * NTSC_FRAME_TIME);
        v->unk_318=-1;
        if(agent_on_gravity_surface(m) || level_custom_gravity_get()) {
            u8 *rotation;
            gravity_up((u8 *)m+0x10,(u8 *)&basis[0]);
            rotation=(u8 *)m+0xF0;
            vec_set_length_us(&basis[0],&basis[0],-1.0f);
            vec_sub_ba(&basis[1],D_L01_001E2A40_003C0F78,(u8 *)m+0x10);
            vec_set_length_us(&basis[1],&basis[1],1.0f);
            vec3_cross_us(&basis[1],&basis[1],&basis[0]);
            vec3_cross_us(&basis[2],&basis[1],&basis[0]);
            m->matrix[0]=basis[2];
            m->matrix[1]=basis[1];
            m->matrix[2]=basis[0];
            m->rotation=m->position;
            mat4_from_mat3_us(matrix,(u8 *)m+0xC0);
            matrix_to_angles_us(matrix,rotation);
        } else {
            struct Moby *target;
            qzero((u8 *)m+0xF0);
            m->rotation.z=fast_atan2_us(hero_us.pos.x-m->position.x,hero_us.pos.y-m->position.y);
            basis[0]=m->position;
            target=(struct Moby *)target_search_level(&basis[0],0,DEG_TO_RAD(20.0f),25.0f,-1.0f,DEG_TO_RAD(5.0f));
            v->target=target;
            if(target && v->mode==0 && !(target->mode_flags&2) && target->state!=254 && target->state!=253 && m->state!=11 && target->oclass!=0x18AD) {
                v->attacked=target;
                moby_set_state((u8 *)m,5,-1);
                v->unk_344=420;
                moby_anim_blend_us(m,3,0,10);
                m->anim_speed=3.0f;
                v->attacked=v->target;
                v->unk_190=((struct Moby *)v->target)->position;
                v->target_position=((struct Moby *)v->target)->position;
                v->unk_1A0=((struct Moby *)v->target)->position;
                agent_path_find(m,12.0f);
                v->start_position=m->position;
                m->rotation.z=fast_atan2_us(v->target_position.x-m->position.x,v->target_position.y-m->position.y);
            }
        }
        v->target=0;
        v->unk_144=0x7D0;
        m->collision=((struct MobyClass *)m->pclass)->collision;
        if(v->mode==1) {
            if(m->cur_seq!=9) moby_anim_blend_us(m,9,0,0);
            m->anim_speed=rand_range_us(0.75f,1.25f);
            v->hero_side_point_index=agent_slot_claim((s32)m);
            moby_set_state((u8 *)m,16,-1);
            v->unk_33C=30;
            m->opacity=0;
            *(vu0_q *)&m->position=hero_side_points_us[v->hero_side_point_index];
        } else {
            moby_set_state((u8 *)m,3,-1);
            if(m->cur_seq!=3) moby_anim_blend_us(m,3,0,0);
        }
        moby_update_bounds_us((u8 *)m);
    }
    return (u8 *)m;
}
/* localdecomp:end func_L01_003C0F78 */
