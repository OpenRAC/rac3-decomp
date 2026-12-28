#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "structs/enemy.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_enemies_records.h"
/* localdecomp:start func_L04_003601F8 */
typedef struct {
    /* 0x000 */ u8  pad000[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ f32  walker_radius;
    /* 0x074 */ f32  clearance;
    /* 0x078 */ f32  step_up;
    /* 0x07C */ f32  step_down;
    /* 0x080 */ f32  max_slope;
    /* 0x084 */ u8  pad084[0x18];
    /* 0x09C */ f32  gravity;
    /* 0x0A0 */ f32  turn_limit;
    /* 0x0A4 */ u8  pad0A4[0x4];
    /* 0x0A8 */ s32  walker_flags;
    /* 0x0AC */ u8  pad0AC[0x10];
    /* 0x0BC */ void * basis;
    /* 0x0C0 */ u8  pad0C0[0xB0];
    /* 0x170 */ u8  state;
    /* 0x171 */ u8  light_hit_sequence;
    /* 0x172 */ u8  heavy_hit_sequence;
    /* 0x173 */ u8  pad173[0x3];
    /* 0x176 */ u8  death_sequence;
    /* 0x177 */ u8  pad177[0x5];
    /* 0x17C */ f32  hit_speed;
    /* 0x180 */ f32  hit_up_speed;
    /* 0x184 */ f32  hit_acceleration;
    /* 0x188 */ f32  hit_fall_acceleration;
    /* 0x18C */ f32  damping;
    /* 0x190 */ f32  probe_range;
    /* 0x194 */ f32  probe_offset;
    /* 0x198 */ u8  pad198[0x4];
    /* 0x19C */ f32  repel;
    /* 0x1A0 */ f32  minimum_height;
    /* 0x1A4 */ u8  pad1A4[0x4];
    /* 0x1A8 */ u8  behavior;
    /* 0x1A9 */ u8  checks_ground;
    /* 0x1AA */ s16  lethal_materials;
    /* 0x1AC */ u8  pad1AC[0x20];
    /* 0x1CC */ u8  unk_1CC;
    /* 0x1CD */ u8  unk_1CD;
    /* 0x1CE */ u8  unk_1CE;
    /* 0x1CF */ u8  unk_1CF;
    /* 0x1D0 */ u8  pad1D0[0x7];
    /* 0x1D7 */ u8  no_flinch;
    /* 0x1D8 */ u8  light_hit_key;
    /* 0x1D9 */ u8  heavy_hit_key;
    /* 0x1DA */ u8  death_key;
    /* 0x1DB */ u8  finish_frame;
    /* 0x1DC */ s32  collision_id;
    /* 0x1E0 */ u8  pad1E0[0x30];
    /* 0x210 */ f32  ground_snap;
    /* 0x214 */ u8  pad214[0x2C];
    /* 0x240 */ u8 * owner2;
    /* 0x244 */ u8  pad244[0xC];
    /* 0x250 */ s32  unk_250;
    /* 0x254 */ u8  pad254[0xA];
    /* 0x25E */ u8  unk_25E;
    /* 0x25F */ u8  unk_25F;
    /* 0x260 */ u8  pad260[0x90];
    /* 0x2F0 */ s32  timer;
    /* 0x2F4 */ s16  unk_2F4;
    /* 0x2F6 */ u8  pad2F6[0x2];
    /* 0x2F8 */ s32  unk_2F8;
    /* 0x2FC */ u8 * owner;
    /* 0x300 */ s32  path_index;
    /* 0x304 */ s32  unk_304;
    /* 0x308 */ u8  pad308[0x4];
    /* 0x30C */ s32  unk_30C;
    /* 0x310 */ long  unk_310;
    /* 0x318 */ s32  unk_318;
    /* 0x31C */ u8  pad31C[0x4];
    /* 0x320 */ vu0_q  start_position;
    /* 0x330 */ vu0_q  unk_330;
    /* 0x340 */ u8  pad340[0x20];
    /* 0x360 */ s32  unk_360;
    /* 0x364 */ s32  unk_364;
    /* 0x368 */ u8  pad368[0x4];
    /* 0x36C */ f32  rotation_z;
    /* 0x370 */ u8  pad370[0x4];
    /* 0x374 */ s32  unk_374;
    /* 0x378 */ u8  pad378[0x8];
    /* 0x380 */ s32  unk_380;
    /* 0x384 */ u8  pad384[0xC];
    /* 0x390 */ vu0_q  basis2;
    /* 0x3A0 */ u8  pad3A0[0xF0];
    /* 0x490 */ vu0_q  unk_490;
    /* 0x4A0 */ s32  unk_4A0;
    /* 0x4A4 */ s32  unk_4A4;
    /* 0x4A8 */ u8  pad4A8[0x8];
    /* 0x4B0 */ u8 * objects[8];
    /* 0x4D0 */ u8  pad4D0[0x8];
    /* 0x4D8 */ s32  unk_4D8;
    /* 0x4DC */ s32  unk_4DC;
    /* 0x4E0 */ s32  unk_4E0;
    /* 0x4E4 */ s32  unk_4E4;
    /* 0x4E8 */ u8  pad4E8[0x8];
    /* 0x4F0 */ s32  unk_4F0;
    /* 0x4F4 */ u8  pad4F4[0x18];
    /* 0x50C */ s32  unk_50C;
} State;
extern s32 frame_counter_marcadia_us;
extern s32 D_001DD708_sda,level_current_us,D_001D545C_sda_003601F8;
extern u8 *moby_array_base_marcadia_us,*moby_array_end_marcadia_us,*D_001DFF00_sda;
extern vu0_q D_L04_001E9620;
extern void moby_class_change(void *,s32,s32),moby_sounds_stop(void *,s32);
extern s32 rand_below_us(s32);
extern void vec_set_length_us(void *,void *,f32);
extern void walker_set_params(void *,f32,f32,f32,f32);
extern u8 *moby_spawn_us(s32,s32);
extern void moby_follow_parent(void *,void *);
extern void **class_vtable_get_kind0(s32,s32);
extern void moby_anim_blend_us(void *,s32,s32,s32),moby_remove_us(void *),moby_set_state(void *,s32,s32),tyhrranoid_three_eyed_go_dormant(void *);
extern s32 coll_line_us(void *,void *,s32,void *,void *);
__asm__(".extern D_001DD708_sda, 4");
__asm__(".extern D_001D545C_sda_003601F8, 4");
__asm__(".extern D_001DFF00_sda, 4");

/* Initialises a walking enemy moby's state block: sets default speeds, angles and flags, calls
 * walker_set_params, spawns a class 0x194E companion moby, then picks the starting state; returns
 * 1, or 0 when it hands over to another class (0x19E1). */
s32 tyhrranoid_three_eyed_init_us(struct Moby *m) {
    vu0_q a,b;
    s32 count;
    State *p=m->pvar;
    struct TyhrranoidThreeEyedRecord3 *q; u8 *r;
    void **iface;
    s32 i;
    vu0_q *basis;
    u8 **objects;
#ifdef VERSION_ASIA
    if (frame_counter_marcadia_us == 0) {
        D_001DD708_sda = 0;
    }
    count = 0;
#else
    count=0;
    D_001DD708_sda=0;
#endif
    p->unk_50C=0;
    if(p->unk_4E4) p->unk_4A4=1;
    p->unk_4D8=0;
    objects=p->objects;
    p->damage.suckable=0;
    basis=&p->basis2;
    i=7;
    while(i>=0) objects[i--]=0;
    if(m->oclass==0x1BA2) {
        p->unk_364=0x1BA2;moby_class_change(m,0x1BA2,0x16E5);
    } else p->unk_364=0x16E5;
    for(q=(struct TyhrranoidThreeEyedRecord3 *)moby_array_base_marcadia_us;(u8 *)q<moby_array_end_marcadia_us;q = (struct TyhrranoidThreeEyedRecord3 *)(q->unk_100)) {
        if(q->oclass==0x1BAF) {
            objects[count]=(u8 *)q;
            q->collision=0;
            *(u16 *)&q->update_dist.y=(*(u16 *)&q->update_dist.y|0x41)&0xEFFF;
            count++;moby_sounds_stop(q,1);
            if(count>=8) break;
        }
    }
    if((rand_below_us(2) || p->unk_4F0) && p->unk_4F0!=-1) m->mode_flags|=0x8000;
    m->scale=m->pclass->scale;
    p->unk_490=*(vu0_q *)&m->position;
    if(p->unk_304!=-1) {
        struct TyhrranoidThreeEyedRecord3 *q=(struct TyhrranoidThreeEyedRecord3 *)D_001DFF00_sda;
        q = (struct TyhrranoidThreeEyedRecord3 *)((u8 *)q + (p->unk_304<<7));
        p->start_position=*(vu0_q *)&q->update_dist;
        vec_set_length_us((u8 *)p+0x330,(u8 *)q+0x10,1);
        p->rotation_z=q->rotation_z;
    } else {
        p->start_position=*(vu0_q *)&m->position;
        p->unk_330=*(vu0_q *)&m->matrix[1];
        p->rotation_z=m->rotation.z;
    }
    if(p->unk_30C!=-1) p->unk_318=1;
    if(p->unk_4E4) p->unk_318=1;
    p->state=25;p->behavior=5;p->light_hit_sequence=15;p->light_hit_key=0;p->finish_frame=20;p->heavy_hit_sequence=17;p->unk_1CE=6;p->unk_1CF=12;p->death_sequence=18;
    p->unk_1CC=0;p->unk_1CD=0;p->heavy_hit_key=0;p->death_key=0;p->no_flinch=1;p->checks_ground=1;
    p->hit_speed=0.25f;p->hit_up_speed=NTSC_FRAME_TIME;p->hit_acceleration=0.0069444445f;
    p->hit_fall_acceleration=0.00972222257406f;p->damping=0.000555555569f;p->probe_range=2.5f;
    p->probe_offset=0.75f;p->repel=0.35f;
    if(level_current_us==12) p->lethal_materials=0x280B;
    p->minimum_height=m->position.z-10;
    if(p->unk_250) p->ground_snap=1;
    if(level_current_us==12) p->ground_snap=0.5f;
    p->collision_id=p->unk_4DC;
    if(level_current_us==13) p->minimum_height=m->position.z-30;
    p->basis=basis;
    p->walker_radius=0.7f;p->clearance=0.3f;p->step_up=1;p->step_down=2;
    p->max_slope=DEG_TO_RAD(85.0f);p->turn_limit=DEG_TO_RAD(20.0f);p->gravity=0.00555555569f;
    walker_set_params(m,0.00444444455f,0.100000009f,DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME,DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
    p->damage.look_distance=20;p->damage.look_height=14;
    if(p->unk_4E4) {
        p->step_up=0.7f;p->step_down=0.7f;p->walker_flags|=4;
        m->mode_flags|=0x100;p->max_slope=DEG_TO_RAD(720.0f);
        p->unk_318=1;p->walker_flags|=1;
    }
    if(!p->damage.max_health) {p->damage.max_health=20;p->damage.health=20;}
    p->damage.aim_height=1.2f;p->damage.team=1;p->damage.hit_sound=1;
    if(!p->unk_4E0) {
        u8 *q=moby_spawn_us(0x194E,128);p->owner=q;
        if(q) {
            moby_follow_parent(q,m);
            ((struct TyhrranoidThreeEyedRecord2 *)p->owner)->draw_dist=(u16)m->draw_dist;
            p->owner2=p->owner;
        }
    }
    p->damage.life_state=1;p->damage.swallowed=0;p->damage.infected=0;p->timer=0;p->unk_2F4=0;
    p->unk_2F8=0;p->unk_360=0;
    if(p->unk_250>0) {
        iface=class_vtable_get_kind0(0x19E1,108);p->unk_250=-1;
        if(m->cur_seq) moby_anim_blend_us(m,0,0,0);
        p->unk_25E=28;p->unk_25F=9;((void (*)(void *))iface[0])(m);
        if(p->owner) {
            moby_remove_us(p->owner);p->owner=0;p->owner2=0;
        }
        return 0;
    }
    if(p->unk_374) {
        if(p->unk_380) p->start_position=*(vu0_q *)&m->position;
        moby_set_state(m,26,7);
        m->collision=0;m->mode_flags=(m->mode_flags|0x41)&0xEFFF;
        moby_sounds_stop(m,1);
        if(p->owner) {
            ((struct TyhrranoidThreeEyedRecord2 *)p->owner)->unk_34|=0x41;
            ((struct TyhrranoidThreeEyedRecord2 *)p->owner)->unk_34&=0xEFFF;
            ((struct TyhrranoidThreeEyedRecord2 *)p->owner)->unk_98=0;
            moby_sounds_stop(p->owner,1);
        }
    } else if(p->unk_4E0) tyhrranoid_three_eyed_go_dormant(m);
    else {
        moby_set_state(m,1,1);
        if(m->cur_seq) moby_anim_blend_us(m,0,0,0);
        if(p->unk_4A0 && m->cur_seq!=4) moby_anim_blend_us(m,4,0,0);
        if(p->unk_310!=-1) moby_set_state(m,5,6);
        if(p->path_index!=-1) moby_set_state(m,2,-1);
        else if(!p->unk_318) moby_set_state(m,4,-1);
    }
    if(level_current_us==16 && p->unk_4E4) {
        vec_set_length_us(&a,&m->matrix[2],2);vec_set_length_us(&a,&m->matrix[2],-1);
        if(coll_line_us(&a,&b,0,m,0)) *(vu0_q *)&m->position=D_L04_001E9620;
    }
    return 1;
}
/* localdecomp:end func_L04_003601F8 */
