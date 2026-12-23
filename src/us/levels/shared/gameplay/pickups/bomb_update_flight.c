/* NTSC-U counterpart of func_L01_002F9B08 (src/levels/shared/L01_002F7800.c). */
#include "common.h"
#include "vu0.h"
extern u8 D_L01_001EAA80[];
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern u8 *D_001A71A0[];

/* localdecomp:start func_L01_002F9B30 */
#include "vu0.h"
typedef struct { vu0_v4 vector; u8 *object; u32 flags; u8 mode,active; u16 oclass; f32 scale; s32 enabled; } Packet_002F9B08;
typedef struct { u8 pad[0x18]; u8 *object; s32 count; vu0_v4 position; u8 pad30[0x10]; vu0_v4 normal; } Hit_002F9B08;
extern s32 D_L01_001E1110;
__asm__(".extern D_L01_001E1110, 4");
extern s32 D_L01_001E1118;
extern f32 D_L01_001EAAA8[];
extern u8 D_L01_001EAA80[];
extern u8 *D_001A71A0[];
extern s32 D_L01_001D9EA0;
void func_L01_002F9B30(u8 *m) {
    extern void func_L01_004C4AD8(s32,void *,s32);
    extern void func_L01_004C6EC8(void *,void *);
    extern void func_L01_004C6FD8(void *,void *);
    extern void func_L01_004C4190(void *,void *,f32);
    extern void func_L01_002FB318(u8 *);
    extern void func_00388880(void *,void *,f32);
    extern s32 func_003CE740(void *,void *,s32,void *,void *);
    extern s32 func_003D00C0(void);
    extern void func_L01_004C2BF8(s32,s32,s32,f32,f32,f32,f32);
    extern u8 *func_L01_00301508(void *,s32,f32,f32);
    extern f32 func_0037E2A8(void);
    extern f32 func_0037E250(f32,f32);
    extern f32 func_00388960(f32);
    extern f32 func_00388978(f32);
    extern s32 func_0037E208(s32,s32);
    extern s32 func_0037E1D8(s32);
    extern void func_L01_00465410(void *,void *,s32,s32);
    extern void func_L01_0040C260(void *,void *,void *);
    extern void func_00388830(void *,void *,f32);
    extern s32 func_00388398(s32 *);
    extern void func_L01_004C4AB8(s32);
    extern void func_L01_002FA220(u8 *,void *,void *);
    vu0_v4 old,shock,normal;
    Packet_002F9B08 packet;
    vu0_v4 position,velocity;
    u8 *d=*(u8 **)(m+0x68);
    *(vu0_q *)&shock=0;
    *(vu0_q *)&normal=0;
    shock.z=0.0333333351f;
    *(vu0_q *)&old=*(vu0_q *)(m+0x10);
    normal.z=1.0f;
    vec_add_ba(m+0x10,d,m+0x10);
    func_L01_004C4AD8(*(s32 *)(d+0x1C),d,0);
    func_L01_004C6EC8(m+0x10,m+0x10);
    func_L01_004C6FD8(d,d);
    func_L01_004C4190(m+0x10,d,0.00305555575f);
    func_L01_002FB318(m);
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
            func_L01_004C2BF8(D_L01_001E1110,D_L01_001E1118,1,*(f32 *)(m+0x10),*(f32 *)(m+0x14),0.5f,-0.35f);
            qzero(d);
            *(s32 *)(d+0x14)=1;
            *(f32 *)(d+8)=-0.0250000022f;
            position.x=*(f32 *)(m+0x10);
            position.y=*(f32 *)(m+0x14);
            position.z=D_L01_001EAAA8[0];
            r=func_L01_00301508(&position,3,2.0f,1.025f);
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
                func_L01_00465410(&position,pv,func_0037E1D8(2),life);
            } while (--i>=0);
            }
        } else {
            if (((Hit_002F9B08 *)D_L01_001EAA80)->object) {
                if (((Hit_002F9B08 *)D_L01_001EAA80)->object==D_001A71A0[0] || *(s16 *)(((Hit_002F9B08 *)D_L01_001EAA80)->object+0xAA)==0xC0) {
                    if (*(s32 *)(d+0x18)>=290) goto done;
                }
                if (*(u8 **)(((Hit_002F9B08 *)D_L01_001EAA80)->object+0x64)==(u8 *)D_L01_001D9EA0 && *(s16 *)(((Hit_002F9B08 *)D_L01_001EAA80)->object+0xAA)!=0x336) goto done;
                m[0xBC]=1;
                *(vu0_q *)(m+0x10)=*(vu0_q *)&((Hit_002F9B08 *)D_L01_001EAA80)->position;
                func_L01_0040C260(&shock,d,&((Hit_002F9B08 *)D_L01_001EAA80)->normal);
                func_00388830(&shock,&shock,0.0333333351f);
                func_00388830(&normal,&((Hit_002F9B08 *)D_L01_001EAA80)->normal,1.0f);
            } else if (((Hit_002F9B08 *)D_L01_001EAA80)->count>0) {
                m[0xBC]=1;
                *(vu0_q *)(m+0x10)=*(vu0_q *)&((Hit_002F9B08 *)D_L01_001EAA80)->position;
                func_L01_0040C260(&shock,d,&((Hit_002F9B08 *)D_L01_001EAA80)->normal);
                func_00388830(&shock,&shock,0.0333333351f);
                func_00388830(&normal,&((Hit_002F9B08 *)D_L01_001EAA80)->normal,1.0f);
            }
        }
    } else if (func_00388398((s32 *)(d+0x18))) {
        m[0xBC]=1;
        vec_add_ab(&shock,&shock,d);
    }
done:
    if (m[0xBC]) {
        func_L01_004C4AB8(*(s32 *)(d+0x1C));
        func_L01_002FA220(m,&shock,&normal);
    }
}
/* localdecomp:end func_L01_002F9B30 */
