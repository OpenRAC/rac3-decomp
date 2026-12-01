/* NTSC-U counterpart of func_L01_0039B6B8 (src/levels/shared/L01_00396B78.c). */
#include "common.h"
#include "vu0.h"
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4;
#include "vu0.h"
#include "vu0.h"
extern vu0_q D_L01_001EAAA0;
extern s32 func_L01_004C7670(void);
extern void func_L01_004C6EC8(void *, void *);
extern void func_L01_00443840(void *, void *);
extern void func_L01_004C41E8(void *, void *);
extern u8 D_L01_001EEB00[];
#include "vu0.h"
#include "vu0.h"
extern u8 D_00142637[];
extern f32 D_L01_001E20E4;

/* localdecomp:start func_L01_0039A1D8 */
typedef struct { f32 v[4]; } __attribute__((aligned(16))) Vec4_0039B6B8;
#include "vu0.h"
extern f32 D_L01_001E20E4;
extern s32 D_L01_001DE130;
__asm__(".extern D_L01_001DE130, 4");
extern u8 D_00142637[];
typedef struct { u8 pad[0x25C0]; u8 *moby; } Hero_0039B6B8;
extern Hero_0039B6B8 D_001A4BE0;
typedef struct { u8 pad[0x77]; u8 weapon; } Game_0039B6B8;
extern Game_0039B6B8 D_001425C0;
typedef struct { vu0_q vec; u8 rest[0x20]; } Damage_0039B6B8;
typedef struct { u8 pad[0x6C]; f32 damage; u8 tail[0x80]; } Weapon_0039B6B8;
extern Weapon_0039B6B8 D_L01_002C5640;
typedef struct { u8 pad[0x9C]; s32 owner; u8 tail[0x10]; } Effect_0039B6B8;
extern Effect_0039B6B8 D_L01_002A1EF0;
extern u8 D_L01_001EEB00[];
extern u8 D_L01_002A1E70[];
extern vu0_q D_L01_001EAAA0;
void func_L01_0039A1D8(u8 *self)
{
    extern s32 func_L01_004C7670(void);
    extern void func_L01_004C6EC8(void *,void *);
    extern s32 func_00388398(s32 *);
    extern s32 func_003CF790(void *,s32,void *,s32,f32);
    extern u8 *func_0037E0B8(void *);
    extern void func_L01_004C41E8(void *,void *);
    extern void func_00388830(Vec4_0039B6B8 *,Vec4_0039B6B8 *,f32);
    extern void func_L01_0039AA18(u8 *,void *,s32);
    extern void func_L01_00443628(void *,void *,s32,void *,f32);
    extern void func_L01_00443840(void *,void *);
    extern f32 func_0037E2A8(void);
    extern void func_0037E4B8(void *,f32,f32,f32);
    extern s32 func_003CE740(Vec4 *,s32 *,s32,s32,s32);
    extern void func_L01_0039ACB0(u8 *);
    extern void func_L01_0039A510(u8 *);
    extern void func_L01_004026A0(void (*)(u8 *),u8 *);
    extern void func_003BD360(void *);
    struct { vu0_q pos,offset,delta; Damage_0039B6B8 hit; } work;
    u8 *state=*(u8 **)(self+0x68);
    s32 count;
    u8 **objects;
    f32 x,y;
    s32 active;
    s32 n;
    if(func_L01_004C7670()) func_L01_004C6EC8(self+0x10,self+0x10);
    active=func_00388398((s32 *)state);
    n=D_L01_001DE130;
    if (!active) {
        count=func_003CF790(self+0x10,1,self,0,D_L01_001E20E4);
        if(count && (&D_L01_002C5640)[D_001425C0.weapon].pad[1]>=2) {
            if(count>0) {
            s32 remaining=count;
            objects=(u8 **)D_L01_001EEB00;
            do {
                u8 *other=func_0037E0B8(*objects);
                if(other && (*(u16 *)(*objects+0x34)&0x4000) && *objects!=D_001A4BE0.moby
                   && *objects && *(u8 **)(*objects+0x24) && (*(u8 **)(*objects+0x24))[0x46]==5) {
                    func_L01_004C41E8(self+0x10,&work.offset);
                    func_00388830((Vec4_0039B6B8 *)&work.offset,(Vec4_0039B6B8 *)&work.offset,*(f32 *)(other+0x10));
                    vec_add_ba(&work.pos,*objects+0x10,&work.offset);
                    func_L01_0039AA18(self,&work.pos,5);
                    vec_sub_ba(&work.delta,*objects+0x10,self+0x10);
                    func_00388830((Vec4_0039B6B8 *)&work.delta,(Vec4_0039B6B8 *)&work.delta,1.5f);
                    func_00388830((Vec4_0039B6B8 *)((u8 *)&work.hit),(Vec4_0039B6B8 *)((u8 *)&work.hit),2.0f);
                    { Weapon_0039B6B8 *w=&(&D_L01_002C5640)[D_001425C0.weapon]; func_L01_00443628(((u8 *)&work.hit),self,0x110000,&work.delta,w->damage*0.001f); }
                    *(vu0_q *)((u8 *)&work.hit)=work.delta;
                    *(s32 *)(((u8 *)&work.hit)+0x20)=1;
                    *(f32 *)(((u8 *)&work.hit)+0xC)=5627.9248046875f;
                    ((u8 *)&work.hit)[0x18]=5;
                    ((u8 *)&work.hit)[0x19]=3;
                    *(u16 *)(((u8 *)&work.hit)+0x1A)=*(u16 *)(*objects+0xAA);
                    func_L01_00443840(*objects,((u8 *)&work.hit));
                }
            } while(--remaining,objects++,remaining!=0);
            }
        }
        x=func_0037E2A8();
        y=func_0037E2A8();
        func_0037E4B8(&work.pos,D_L01_001E20E4,x,y);
        vec_add_ab(&work.pos,&work.pos,self+0x10);
        if(func_003CE740((Vec4 *)(self+0x10),(s32 *)&work.pos,0,(s32)self,0)) work.pos=D_L01_001EAAA0;
        func_L01_0039AA18(self,&work.pos,5);
        func_L01_0039ACB0(self);
        func_L01_004026A0(func_L01_0039A510,self);
    } else {

        s32 i;
        for(i=0;i<n;i++) (&D_L01_002A1EF0)[i].owner=0;
        func_003BD360(self);
    }
}
/* localdecomp:end func_L01_0039A1D8 */
