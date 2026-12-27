#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_enemies_records.h"
/* localdecomp:start func_L04_003601F8 */
typedef struct {
    u8 pad000[0x30];
    f32 unk_30;
    s16 unk_34;
    u8 pad036[0x2];
    u8 unk_38;
    u8 unk_39;
    u8 pad03A[0x4];
    u8 unk_3E;
    u8 unk_3F;
    f32 unk_40;
    u8 pad044[0x14];
    u8 unk_58;
    u8 pad059[0x1];
    u8 unk_5A;
    u8 pad05B[0x3];
    u8 unk_5E;
    u8 unk_5F;
    u8 pad060[0x10];
    f32 unk_70;
    f32 unk_74;
    f32 unk_78;
    f32 unk_7C;
    f32 unk_80;
    u8 pad084[0x18];
    f32 unk_9C;
    f32 unk_A0;
    u8 pad0A4[0x4];
    s32 unk_A8;
    u8 pad0AC[0x10];
    void *basis;
    u8 pad0C0[0xB0];
    u8 unk_170;
    u8 unk_171;
    u8 unk_172;
    u8 pad173[0x3];
    u8 unk_176;
    u8 pad177[0x5];
    f32 unk_17C;
    f32 unk_180;
    f32 unk_184;
    f32 unk_188;
    f32 unk_18C;
    f32 unk_190;
    f32 unk_194;
    u8 pad198[0x4];
    f32 unk_19C;
    f32 unk_1A0;
    u8 pad1A4[0x4];
    u8 unk_1A8;
    u8 unk_1A9;
    s16 unk_1AA;
    u8 pad1AC[0x20];
    u8 unk_1CC;
    u8 unk_1CD;
    u8 unk_1CE;
    u8 unk_1CF;
    u8 pad1D0[0x7];
    u8 unk_1D7;
    u8 unk_1D8;
    u8 unk_1D9;
    u8 unk_1DA;
    u8 unk_1DB;
    s32 unk_1DC;
    u8 pad1E0[0x30];
    f32 unk_210;
    u8 pad214[0x2C];
    u8 *owner2;
    u8 pad244[0xC];
    s32 unk_250;
    u8 pad254[0xA];
    u8 unk_25E;
    u8 unk_25F;
    u8 pad260[0x90];
    s32 unk_2F0;
    s16 unk_2F4;
    u8 pad2F6[0x2];
    s32 unk_2F8;
    u8 *owner;
    s32 unk_300;
    s32 unk_304;
    u8 pad308[0x4];
    s32 unk_30C;
    long unk_310;
    s32 unk_318;
    u8 pad31C[0x4];
    vu0_q unk_320;
    vu0_q unk_330;
    u8 pad340[0x20];
    s32 unk_360;
    s32 unk_364;
    u8 pad368[0x4];
    f32 rotation_z;
    u8 pad370[0x4];
    s32 unk_374;
    u8 pad378[0x8];
    s32 unk_380;
    u8 pad384[0xC];
    vu0_q basis2;
    u8 pad3A0[0xF0];
    vu0_q unk_490;
    s32 unk_4A0;
    s32 unk_4A4;
    u8 pad4A8[0x8];
    u8 *objects[8];
    u8 pad4D0[0x8];
    s32 unk_4D8;
    s32 unk_4DC;
    s32 unk_4E0;
    s32 unk_4E4;
    u8 pad4E8[0x8];
    s32 unk_4F0;
    u8 pad4F4[0x18];
    s32 unk_50C;
} State;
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
    s32 count=0;
    State *p=m->pvar;
    struct TyhrranoidThreeEyedRecord3 *q; u8 *r;
    void **iface;
    s32 i;
    vu0_q *basis;
    u8 **objects;
    D_001DD708_sda=0;
    p->unk_50C=0;
    if(p->unk_4E4) p->unk_4A4=1;
    p->unk_4D8=0;
    objects=p->objects;
    p->unk_3F=0;
    basis=&p->basis2;
    i=7;
    while(i>=0) objects[i--]=0;
    if(m->oclass==0x1BA2) {
        p->unk_364=0x1BA2;moby_class_change(m,0x1BA2,0x16E5);
    } else p->unk_364=0x16E5;
    for(q=(struct TyhrranoidThreeEyedRecord3 *)moby_array_base_marcadia_us;(u8 *)q<moby_array_end_marcadia_us;q = (struct TyhrranoidThreeEyedRecord3 *)((u8 *)q + 256)) {
        if(q->unk_AA==0x1BAF) {
            objects[count]=(u8 *)q;
            q->unk_98=0;
            *(u16 *)&q->unk_30.y=(*(u16 *)&q->unk_30.y|0x41)&0xEFFF;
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
        p->unk_320=*(vu0_q *)&q->unk_30;
        vec_set_length_us((u8 *)p+0x330,(u8 *)q+0x10,1);
        p->rotation_z=q->rotation_z;
    } else {
        p->unk_320=*(vu0_q *)&m->position;
        p->unk_330=*(vu0_q *)&m->matrix[1];
        p->rotation_z=m->rotation.z;
    }
    if(p->unk_30C!=-1) p->unk_318=1;
    if(p->unk_4E4) p->unk_318=1;
    p->unk_170=25;p->unk_1A8=5;p->unk_171=15;p->unk_1D8=0;p->unk_1DB=20;p->unk_172=17;p->unk_1CE=6;p->unk_1CF=12;p->unk_176=18;
    p->unk_1CC=0;p->unk_1CD=0;p->unk_1D9=0;p->unk_1DA=0;p->unk_1D7=1;p->unk_1A9=1;
    p->unk_17C=0.25f;p->unk_180=0.0166666675f;p->unk_184=0.0069444445f;
    p->unk_188=0.00972222257406f;p->unk_18C=0.000555555569f;p->unk_190=2.5f;
    p->unk_194=0.75f;p->unk_19C=0.35f;
    if(level_current_us==12) p->unk_1AA=0x280B;
    p->unk_1A0=m->position.z-10;
    if(p->unk_250) p->unk_210=1;
    if(level_current_us==12) p->unk_210=0.5f;
    p->unk_1DC=p->unk_4DC;
    if(level_current_us==13) p->unk_1A0=m->position.z-30;
    p->basis=basis;
    p->unk_70=0.7f;p->unk_74=0.3f;p->unk_78=1;p->unk_7C=2;
    p->unk_80=1.48352980614f;p->unk_A0=0.349065840244f;p->unk_9C=0.00555555569f;
    walker_set_params(m,0.00444444455f,0.100000009f,0.00698131741956f,0.209439530969f);
    p->unk_58=20;p->unk_5A=14;
    if(p->unk_4E4) {
        p->unk_78=0.7f;p->unk_7C=0.7f;p->unk_A8|=4;
        m->mode_flags|=0x100;p->unk_80=12.566371f;
        p->unk_318=1;p->unk_A8|=1;
    }
    if(!p->unk_34) {p->unk_34=20;p->unk_30=20;}
    p->unk_40=1.2f;p->unk_38=1;p->unk_39=1;
    if(!p->unk_4E0) {
        u8 *q=moby_spawn_us(0x194E,128);p->owner=q;
        if(q) {
            moby_follow_parent(q,m);
            ((struct TyhrranoidThreeEyedRecord2 *)p->owner)->draw_dist=(u16)m->draw_dist;
            p->owner2=p->owner;
        }
    }
    p->unk_3E=1;p->unk_5E=0;p->unk_5F=0;p->unk_2F0=0;p->unk_2F4=0;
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
        if(p->unk_380) p->unk_320=*(vu0_q *)&m->position;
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
        if(p->unk_300!=-1) moby_set_state(m,2,-1);
        else if(!p->unk_318) moby_set_state(m,4,-1);
    }
    if(level_current_us==16 && p->unk_4E4) {
        vec_set_length_us(&a,&m->matrix[2],2);vec_set_length_us(&a,&m->matrix[2],-1);
        if(coll_line_us(&a,&b,0,m,0)) *(vu0_q *)&m->position=D_L04_001E9620;
    }
    return 1;
}
/* localdecomp:end func_L04_003601F8 */
