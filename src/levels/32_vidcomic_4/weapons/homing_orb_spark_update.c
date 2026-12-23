#include "common.h"

/* declared by functions of L32_003C4E00.c, which this file was cut from */
void func_L01_004450F0(void *, s32, s32);
void func_L32_003C5280(void *);
extern s32 D_L32_001E25F8;
extern f32 D_L32_001DF3A4;
extern s32 func_L01_004561B8(u8 *);
extern s32 func_0038CAD0(void *);
extern u8 D_001A30B0[];

/* localdecomp:start func_L32_003C5280 */
extern s32 func_L01_004561B8(u8 *);
extern void func_L30_0034C8A8(void *, void *);
extern f32 func_L03_0034B440(s32, s32, s32, f32, f32, f32);
extern f32 func_003C4088(f32, f32, f32);
extern s32 func_L01_004AAC98(s32, s32, s32, s32);
extern f32 func_0038DAB8(f32, f32);
extern s32 func_0038CAD0(void *);
extern void func_L30_0034CF28(void *, void *, s32, f32, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern u8 D_001A30B0[];
extern s32 D_L32_001E25F8;
__asm__(".extern D_L32_001E25F8, 16");
extern s32 D_L32_001DF9C0;
__asm__(".extern D_L32_001DF9C0, 16");
extern s32 D_L32_001DF3B8;
__asm__(".extern D_L32_001DF3B8, 4");
extern s32 D_L32_001DF3AC;
__asm__(".extern D_L32_001DF3AC, 4");
extern f32 D_L32_001DF3A8;
__asm__(".extern D_L32_001DF3A8, 4");
extern f32 D_L32_001DF3A4;
__asm__(".extern D_L32_001DF3A4, 4");
extern f32 D_L32_001DF398;
__asm__(".extern D_L32_001DF398, 4");
extern s32 D_L32_001DF3E8;
__asm__(".extern D_L32_001DF3E8, 4");
extern f32 D_L32_001DF428;
__asm__(".extern D_L32_001DF428, 4");

/* State 3 of the orb, its launch: on entry sets a timer and emits particles, pulses the size,
   keeps its sound and light, and starts the chase when the timer ends. */
void func_L32_003C5280(void *moby_ptr) {
    u8 *moby = moby_ptr;
    u8 *pvars;
    u8 *sound_slot;
    s32 slot;

    pvars = *(u8 **)(moby + 0x68);
    if (func_L01_004561B8(moby) != 0) {
        *(s32 *)(pvars + 0x18) = D_L32_001DF3B8;
        func_L30_0034C8A8(&D_L32_001E25F8, moby);
    }
    *(f32 *)(pvars + 0x10) = func_003C4088(D_L32_001DF3A8, D_L32_001DF3A4,
        func_L03_0034B440(1, 0, 5, (f32)D_L32_001DF9C0, (f32)D_L32_001DF3AC, 1.0f));

    slot = *(s32 *)(pvars + 0x20);
    if (slot == -1) {
        *(s32 *)(pvars + 0x20) = func_L01_004AAC98(10, 4, (s32)moby, 0x19D1);
    } else {
        sound_slot = D_001A30B0 + (slot << 7);
        if (*(s32 *)(sound_slot + 0xDC) != (s32)moby || *(u8 *)(sound_slot + 0xD0) == 0) {
            *(s32 *)(pvars + 0x20) = func_L01_004AAC98(10, 4, (s32)moby, 0x19D1);
        }
    }
    func_L30_0034CF28(moby + 0x10, pvars + 0x14, D_L32_001DF3E8, D_L32_001DF398, D_L32_001DF398);
    *(f32 *)(pvars + 0x1C) = func_0038DAB8(*(f32 *)(pvars + 0x1C), D_L32_001DF428);
    if (func_0038CAD0(pvars + 0x18) != 0) {
        func_L01_004450F0(moby, 2, -1);
    }
}
/* localdecomp:end func_L32_003C5280 */

/* localdecomp:start func_L32_003C53A0 */
#include "vu0.h"
typedef struct Vec_003C53A0 { f32 x,y,z,w; } __attribute__((aligned(16))) Vec_003C53A0;
extern f32 D_L32_001DF404, D_L32_001DF400;
extern u8 D_L32_001DF3F8;
extern s32 D_L32_001DF410[2];
extern u8 *D_L32_0021FAEC[];
extern s32 D_L32_001DF3FC,D_L32_001DF3D4,D_L32_001DF3D0;
extern f32 D_L32_001DF3CC,D_L32_001DF3C8,D_L32_001DF3C4,D_L32_001DF3C0,D_L32_001DF3F4;
extern s32 D_L32_001DF420,D_L32_001DF3D8,D_L32_001DF3DC,D_L32_001DF3E0,D_L32_001DF3E4;
extern Vec_003C53A0 D_001A4C60;
extern s32 D_L32_001DF9C0;
__asm__(".extern D_L32_001DF9C0, 16");
extern s32 D_L32_001DF3B8;
__asm__(".extern D_L32_001DF3B8, 4");
extern s32 D_L32_001DF3E8;
__asm__(".extern D_L32_001DF3E8, 4");
extern f32 func_003C4088(f32, f32, f32);
__asm__(".extern D_L32_001DF404, 4");
__asm__(".extern D_L32_001DF400, 4");
__asm__(".extern D_L32_001DF3F8, 1");
__asm__(".extern D_L32_001DF410, 8");
__asm__(".extern D_L32_001DF3FC, 4");
__asm__(".extern D_L32_001DF3D4, 4");
__asm__(".extern D_L32_001DF3D0, 4");
__asm__(".extern D_L32_001DF3CC, 4");
__asm__(".extern D_L32_001DF3C8, 4");
__asm__(".extern D_L32_001DF3C4, 4");
__asm__(".extern D_L32_001DF3C0, 4");
__asm__(".extern D_L32_001DF3F4, 4");
__asm__(".extern D_L32_001DF420, 4");
__asm__(".extern D_L32_001DF3D8, 4");
__asm__(".extern D_L32_001DF3DC, 4");
__asm__(".extern D_L32_001DF3E0, 4");
__asm__(".extern D_L32_001DF3E4, 4");
typedef struct S_003C53A0 {
    u8 *owner;
    s32 w;
    s16 f8;
    u16 fA;
    s16 fC;
    s16 fE;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
} S_003C53A0;
typedef struct M_003C53A0 {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    s32 f4;
    u8 f8;
    u8 f9;
    u16 fA;
    f32 fC;
    Vec_003C53A0 pos;
} M_003C53A0;
/* Particle update for the sparks swirling around the homing orb. Each one wanders within the
   orb's radius and is drawn toward the hero's side while the orb launches or chases, falls
   inward as it explodes, and cycles between colors. */
void func_L32_003C53A0(M_003C53A0 *particle,S_003C53A0 *info) {
    extern void func_00382580(void *,f32,f32);
    extern s32 func_00382498(s32,s32);
    extern f32 func_003824E0(f32,f32);
    extern s32 func_0038CB00(void *);
    extern f32 func_0038DB48(f32);
    extern void func_L32_00347C30(void *,void *,f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern f32 func_0038CEA8(void *);
    extern void func_0038CF68(void *,void *,f32);
    extern void func_0038D890(void *,void *,void *,f32);
    extern f32 func_0038CF00(void *,void *);
    extern s32 func_0038DBD8(s32,s32,f32);
    u8 *owner,*pvars;
    s32 emitter;
    Vec_003C53A0 offset,turned,to_hero,step;
    f32 length,phase,weight;
    s32 c1,c2,color;
    if (!info) return;
    owner=info->owner;
    emitter=info->w;
    pvars=*(u8 **)(owner+0x68);
    if (!owner || !pvars || !emitter) return;
    if (info->fA&1) {
        func_00382580(&particle->pos,0.0f,*(f32 *)(pvars+0x10));
        vec_add_ba(&particle->pos, &particle->pos, owner+0x10);
        particle->f4=D_L32_001DF3E8;
        info->fC=0;
        info->f18=*(f32 *)(owner+0x10);
        info->f1C=*(f32 *)(owner+0x18);
        particle->f8=func_00382498(0,255);
        particle->fC=func_003824E0(D_L32_001DF404,D_L32_001DF400);
        particle->f3=D_L32_001DF3F8;
        { s32 i=D_L32_001DF410[func_00382498(0,2)]; particle->f2=D_L32_0021FAEC[0][i]; }
    }
    { s32 k=D_L32_001DF3FC; particle->f8=(particle->f8+(info->fE%(k*2)-k))%256; }
    if (func_0038CB00(&info->fC)) {
        if (owner[0x20]==2 || owner[0x20]==3) {
            info->fC=func_00382498(D_L32_001DF3D4,D_L32_001DF3D0);
            info->f10=func_0038DB48(func_003824E0(0.0f,6.2831855f));
            info->f14=func_003824E0(D_L32_001DF3CC,D_L32_001DF3C8);
        }
    }
    if (owner[0x20]==2 || owner[0x20]==3) {
        particle->fA+=1;
    }
    if (owner[0x20]==2 || owner[0x20]==3) {
        {
            func_L32_00347C30(&particle->pos,&info->f18,*(f32 *)(owner+0x10));
            func_L32_00347C30(&particle->pos.z,&info->f1C,*(f32 *)(owner+0x18));
            step.x=func_0038D098(info->f10)*info->f14;
            step.z=func_0038D0B0(info->f10)*info->f14;
            step.y=0;
            vec_add_ab(&particle->pos, &particle->pos, &step);
            vec_sub_ba(&offset, &particle->pos, owner+0x10);
            if (func_0038CEA8(&offset)<*(f32 *)(pvars+0x10)) length=func_0038CEA8(&offset);
            else length=*(f32 *)(pvars+0x10);
            func_0038CF68(&offset,&offset,length);
            vec_add_ba(&particle->pos, owner+0x10, &offset);
            vec_sub_ab(&to_hero, &D_001A4C60, owner+0x10);
            func_0038CF68(&to_hero,&to_hero,1.0f);
            vec_sub_ba(&offset, &particle->pos, owner+0x10);
            func_0038D890(&turned,&offset,&to_hero,func_003C4088(D_L32_001DF3C4,D_L32_001DF3C0,func_0038CEA8(&offset)/ *(f32 *)(pvars+0x10)));
            vec_add_ab(&particle->pos, owner+0x10, &turned);
        }
    } else if (owner[0x20]==1) {
        {
            vec_sub_ba(&offset, &particle->pos, owner+0x10);
            func_0038CF68(&offset,&offset,D_L32_001DF3F4);
            vec_add_ab(&particle->pos, &particle->pos, &offset);
        }
    }
    weight=(f32)(u8)info->fE*0.00390625f;
    phase=(f32)(D_L32_001DF9C0%D_L32_001DF420)/(f32)D_L32_001DF420+func_0038CF00(&particle->pos,owner+0x10)/ *(f32 *)(pvars+0x10);
    phase-=cvtsw_asm(cvtws_asm(phase));
    c1=func_0038DBD8(D_L32_001DF3D8,D_L32_001DF3DC,weight);
    c2=func_0038DBD8(D_L32_001DF3E0,D_L32_001DF3E4,weight);
    color=func_0038DBD8(c2,c1,func_0038D0B0(func_0038DB48(phase*6.2831855f))*0.5f+0.5f);
    if (owner[0x20]==3) {
        s32 c3=func_0038DBD8(color,D_L32_001DF3E8,(f32)*(s32 *)(pvars+0x18)/(f32)D_L32_001DF3B8);
        particle->f4=c3;
        particle->f4=(c3&0xffffff)|((s32)((f32)(D_L32_001DF3B8-*(s32 *)(pvars+0x18))*128.0f/(f32)D_L32_001DF3B8)<<24);
    } else if (owner[0x20]==2) {
        particle->f4=(color&0xffffff)|0x80000000;
    } else if (owner[0x20]==1) {
        particle->f4=color;
        particle->f4=(color&0xffffff)|((s32)((f32)(s16)particle->fA*128.0f/(f32)info->f8)<<24);
    }
}
/* localdecomp:end func_L32_003C53A0 */
