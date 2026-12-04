/* NTSC-U counterpart of func_L01_00309708 (src/levels/shared/L01_003068B8.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
extern u8 D_001425D0 __attribute__((section(".data")));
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
typedef struct { s32 a,b,c; } Filter_00309708;
typedef struct { u8 pad0[0x6C]; f32 f6C; u8 pad70[0xF0-0x70]; } Weapon_00309708;
extern Filter_00309708 D_L01_001DC678;
extern Weapon_00309708 D_L01_002C5640[];
extern s32 D_L01_001DC670;
__asm__(".extern D_L01_001DC670, 4");
void func_L01_00309480(u8 *obj) {
    extern u8 *func_L01_00309AA0(u8 *);
    extern void func_00388830(void *, void *, f32);
    extern void func_L01_00443628(void *, void *, s32, f32, void *);
    extern void func_L01_00443840(void *, void *);
    extern void func_L01_0031AC38(void *, s32, s32);
    extern u8 *func_L01_0044CF68(void *, void *, f32, f32, f32, f32, void *, void *, s32, void *, f32, s32, void *, s32, s32, s32);
    extern s32 func_L01_004C46A8(u8 *,u8 *);
    extern void func_L01_004C4640(u8 *,u8 *,s32);
    extern void func_L01_0030A148(u8 *,u8 *,s32);
    extern s32 func_00388398(void *);
    extern f32 func_0037E250(f32,f32);
    extern u8 *func_L01_00467DA8(void *,s32,f32,f32,u32,s32,s32,void *,f32,s32);
    extern void func_L01_004C41E8(void *,void *);
    extern void func_L01_0030BC80(f32 *,f32 *,s32,u32);
    extern void func_L01_004C4AB8(s32);
    extern void func_L01_004C49E8(u8 *);
    extern void func_L01_00421FE0(s32);
    extern void func_003BD360(void *);
    extern void func_L01_0030A3D0(u8 *);
    extern void func_L01_0030B3D0(u8 *);
    extern void func_L01_00309EF8(u8 *);
    extern void func_L01_004026A0(void *, void *);
    Filter_00309708 filter=D_L01_001DC678;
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
        target=func_L01_00309AA0(obj);
        if(target) {
            *(vu0_q *)&direction=*(vu0_q *)state;
            func_00388830(&direction,&direction,0.0333333351f);
            func_L01_00443628(&query,obj,0x410000,((Weapon_00309708 *)((s32)D_L01_002C5640+D_001425D0*0xF0))->f6C,&direction);
            query.b18=1;query.b19=3;
            query.h1A=*(u16 *)(obj+0xAA);
            func_L01_00443840(target,&query);
            func_L01_0031AC38(target,0xA0,*(s32 *)(obj+0xB8));
        }
        hit=targets;
        func_L01_0044CF68(obj+0x10,obj+0xC0,6.283185482f,6.283185482f,15.0f,0.0f,&hit_count,hit,15,0,0.0f,0,&filter,1,-1,0);
        for(i=0;i<hit_count;i++,hit++) {
            if(*(s32 *)(state+0x54)<15 && func_L01_004C46A8(obj,*hit)) {
                func_L01_004C4640(obj,*hit,120);
                func_L01_0030A148(obj,*hit,10);
                func_0039FE80(0,0,obj);
            }
        }
        if(func_00388398(state+0x34)) { obj[0x20]=2; *(s32 *)(state+0x34)=40; }
        break;
    case 2:
        func_L01_00309AA0(obj);
        *(f32 *)(state+0x4C)=((f32)*(s32 *)(state+0x34)/40.0f)*0.59000003338f+0.01f;
        *(f32 *)(obj+0x10)+=func_0037E250(-0.1f,0.1f);
        *(f32 *)(obj+0x14)+=func_0037E250(-0.1f,0.1f);
        *(f32 *)(obj+0x18)+=func_0037E250(-0.1f,0.1f);
        qzero(&direction);
        func_L01_00467DA8(obj+0x10,60,0.15f,1.5f,0x4FFF0000,0,2,&direction,0.00138888892f,1);
        func_L01_00467DA8(obj+0x10,60,0.125f,1.25f,0x7FFFFFFF,0,2,&direction,0.00138888892f,1);
        if(func_00388398(state+0x34)) obj[0x20]=3;
        break;
    case 3:
        if(*(s32 *)(state+0x54)==0 && *(s32 *)(state+0x58)==0) {
            func_L01_004C41E8(obj+0x10,&query);
            func_L01_0030BC80((f32 *)(obj+0x10),(f32 *)&query,6,0x72FF);
            func_L01_0030BC80((f32 *)(obj+0x10),(f32 *)&query,6,0xFF0000);
            func_L01_004C4AB8(*(s32 *)(state+0x50));
            func_L01_004C49E8(obj);
            { s32 light=*(s32 *)(state+0x5C);
            D_L01_001DC670--;
            if(light!=-1) func_L01_00421FE0(light); }
            func_003BD360(obj);
            return;
        }
        break;
    }
    func_L01_0030A3D0(obj);
    func_L01_0030B3D0(obj);
    func_L01_004026A0(func_L01_00309EF8,obj);
}
/* localdecomp:end func_L01_00309480 */
