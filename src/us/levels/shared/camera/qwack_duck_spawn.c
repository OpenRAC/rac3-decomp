#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_camera.h"
#include "structs/shared_camera_records.h"

#include "vu0.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_003D2480 */
#include "vu0.h"
#include "structs/hero.h"
extern struct Hero hero_us;
extern s32 D_L01_001D6740_003D2480;
__asm__(".extern D_L01_001D6740_003D2480, 16");
extern s32 D_L01_001D673C_003D2480;
__asm__(".extern D_L01_001D673C_003D2480, 16");
extern vu0_v4 D_L01_001E2A40_003D2480;
extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");
extern s32 D_L01_001D67B0_003D2480;
__asm__(".extern D_L01_001D67B0_003D2480, 16");
/* Turns an enemy into a duck: spawns class 0x1BC3 at its place, sets up the duck's walker and
   timers, registers it in the duck list, gives the kill credit and removes the enemy. Returns the
   duck, or 0 when no moby is free. */
u8 *qwack_duck_spawn_us(struct Moby *src) {
    extern u8 *moby_spawn_us(s32,s32);
    extern f32 rand_range_us(f32,f32);
    extern s32 rand_int_us(s32,s32);
    extern f32 rand_angle_us(void);
    extern void mat4_from_mat3_us(void *,void *);
    extern void matrix_to_angles_us(void *,void *);
    extern s32 collision_hit_material_us(void);
    extern void vec_set_length_us(vu0_v4 *,vu0_v4 *,f32);
    extern void vec3_cross_us(void *,void *,void *);
    extern void walker_set_params(void *,f32,f32,f32,f32);
    extern void duck_list_add(s32 *);
    extern u8 *moby_damage_record_us(void *);
    extern void skill_point_award(s32);
    extern void moby_killed_us(void *,s32,s32);
    extern void moby_remove_us(struct QwackDuckEnemy *);
    extern void moby_update_bounds_us(void *);
    union {f32 matrix[16];vu0_v4 row[4];} work;
    f32 matrix2[16];
    struct Moby *m=(struct Moby *)moby_spawn_us(0x1BC3,0x200);
    struct QwackDuckVars *p;
    u8 *link;
    if(m) {
        m->update_dist=127;
        m->draw_dist=127;
        m->in_view=1;
        p=m->pvar;
        m->anim_speed=rand_range_us(0.85f,1.15f);
        m->scale=((struct QwackDuckSpawnRecord *)m->pclass)->unk_24*0.9f;
        m->mode_flags|=0x20;
        *(vu0_q *)&m->position=*(vu0_q *)&src->position;
        if(D_L01_001D6740_003D2480 || D_L01_001D673C_003D2480) {
            mat4_from_mat3_us(work.matrix,&src->matrix[0]);
            matrix_to_angles_us(work.matrix,(u8 *)m+0xF0);
        } else if(collision_hit_material_us()==2 || hero_us.gravity_boots_on) {
            u8 *rot=(u8 *)m+0xF0;
            work.row[0]=src->matrix[2];
            vec_set_length_us(&work.row[0],&work.row[0],-1.0f);
            vec_sub_ba(&work.row[1],&D_L01_001E2A40_003D2480,&src->position);
            vec_set_length_us(&work.row[1],&work.row[1],1.0f);
            vec3_cross_us(&work.row[1],&work.row[1],&work.row[0]);
            vec3_cross_us(&work.row[2],&work.row[1],&work.row[0]);
            m->matrix[0]=work.row[2];
            m->matrix[1]=work.row[1];
            m->matrix[2]=work.row[0];
            m->rotation=src->position;
            mat4_from_mat3_us(matrix2,(u8 *)m+0xC0);
            matrix_to_angles_us(matrix2,rot);
        } else {
            qzero((u8 *)m+0xF0);
            m->rotation.z=rand_angle_us();
        }
        p->unk_166=0;
        p->unk_164=rand_int_us(120,300);
        p->unk_180=600;
        p->unk_184=30;
        p->unk_188=450;
        p->unk_16C=0;
        if(hero_us.gravity_boots_on) m->state=7;
        else if(D_L01_001D673C_003D2480) {
            m->state=9;
            p->unk_188=1300;
        } else {
            p->unk_188=1400;
            m->state=4;
        }
        p->unk_00=&p->unk_68[184];
        p->unk_129=1;
        p->unk_1C=&p->unk_30;
        p->unk_64=0.5f;
        p->unk_34=0.25f;
        p->unk_30=0.45f;
        p->unk_60=DEG_TO_RAD(120.0f);
        p->unk_5C=0.0027222223579883575f;
        p->unk_38=0.75f;
        p->unk_3C=1.0f;
        p->unk_40=DEG_TO_RAD(90.0f);
        walker_set_params(m,0.0005555555690079927f,0.01250000111758709f,DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME,DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        duck_list_add((s32 *)m);
        m->collision=((struct QwackDuckSpawnRecord *)m->pclass)->collision;
        p->unk_178=4.0f;
        p->unk_170=-1;
        link=moby_damage_record_us(src);
        if(link)link[0x17]=143;
        if(level_current_us==5 && src->oclass==0x19DB) {
            s32 n=D_L01_001D67B0_003D2480+1;
            D_L01_001D67B0_003D2480=n;
            if(n>=15)skill_point_award(7);
        }
        if(m->mode_flags&0x1000)moby_killed_us(src,0,3);
        if(link && link[0xE]==1)link[0xE]=2;
        else moby_remove_us(src);
        moby_update_bounds_us(m);
    }
    return (u8 *)m;
}
/* localdecomp:end func_L01_003D2480 */
