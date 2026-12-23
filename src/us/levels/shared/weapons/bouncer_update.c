/* NTSC-U counterpart of func_L01_0031CCE8 (src/levels/shared/L01_0031C1D0.c). */
#include "common.h"
typedef struct {
    u8 pad0[0x6C];
    f32 f6C;
    u8 pad70[0x80];
} G_31DB28;
extern s32 func_00388398(s32);
#include "vu0.h"
#define CHK(m) ((m) != 0 && *(u8 **)((m) + 36) != 0 && (*(u8 **)((m) + 36))[70] == 18)
#include "vu0.h"


/* localdecomp:start func_L01_0031C890 */
typedef struct {
 u8 pad0[0xBD8]; u8 *lockTarget;
 u8 padBDC[0x1210-0xBDC]; s32 fireButton;
 u8 pad1214[0x1220-0x1214]; s32 handTicks;
 u8 pad1224[0x1430-0x1224]; u8 *target;
 u8 pad1434[0x16B0-0x1434]; s32 f16B0;
 u8 pad16B4[0x16D4-0x16B4]; s32 f16D4; s32 f16D8;
 u8 pad16DC[0x25C0-0x16DC]; u8 *moby; s32 state;
 u8 pad25C8[0x25E9-0x25C8]; u8 firing;
 u8 pad25EA[3]; u8 noFiring;
 u8 pad25EE[0x28BC-0x25EE]; s32 aimingWait;
} Game_0031CCE8;
typedef struct {
 u8 pad0; u8 level; u8 pad2[0x50-2]; f32 cooldown; u8 pad54[0xF0-0x54];
} Weapon_0031CCE8;
extern Game_0031CCE8 D_001A4BE0;
extern u8 D_001425C0[],D_00142A60[];
extern G_31DB28 D_L01_002C5640[];
extern s32 D_L01_001E1810;
extern s32 D_L01_001D6694;
extern u8 *D_001D52FC;
extern u8 D_L01_002AE8C0[];
/* bouncer_update: the Bouncer's update; func_0039FE80 entry 0 fires, 1 is no ammo, 3 the timer ending with ammo */
void func_L01_0031C890(u8 *object) {
    extern s32 func_00388398(s32);
    extern void func_L01_004FC518_0031C890(s32,s32);
    extern void func_L01_00441E00(u8 *,s32,s32,s32,s32);
    extern void func_L01_0031CD28(u8 *,void *);
    extern f32 *func_0037E0B8(void *);
    extern void func_L01_004C3888(void *,void *,void *,s32,f32,f32,f32,f32);
    extern s32 func_L01_004C3E68(void *,void *,void *,void *,void *,void *,void *,f32);
    extern void func_L01_0040BB20(void *);
    extern s32 func_L01_0050DA08(s32);
    extern s32 func_0039FE80(s32,s32,u8 *);
    extern void func_L01_004E6CB0(void);
    extern void func_L01_0050D8F8(s32,s32);
    extern void func_L01_0031CDB8(u8 *,u8 *,u8 *);
    extern void func_L01_0031CD78(u8 *,s32,s32);
    extern void func_L01_004E6A08(s32);
    extern s32 func_L01_003F0118(void *,s32);
    extern void func_L01_003F0338(s32,s32);
    extern void func_L01_004026A0(void *,u8 *);
    extern void func_L01_0031CF38(u8 *);
    f32 position[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    u8 *s=*(u8 **)(object+0x68);
    u8 *target;
    f32 *health;
    s32 allowed;
    s32 hadTimer;
    if(!object[0x20]) {
        object[0x20]=1;
        *(s32 *)(s+0x28)=-1;
        *(s32 *)(s+0x20)=0;
        *(s32 *)(s+0x2C)=0;
        D_L01_001E1810=20;
    }
    if(D_001A4BE0.state==1) func_L01_004FC518_0031C890(29,1);
    if(((Weapon_0031CCE8 *)D_L01_002C5640)[D_001425C0[0x13]].level>=2) D_00142A60[0x13]|=0x20;
    if(object[0x42]==object[0x43] && (object[0x60]&2)) func_L01_00441E00(object,1,0,2,0);
    func_L01_0031CD28(object,position);
    target=0;
    if(D_001A4BE0.target && (D_001A4BE0.target)[0x20]!=0xFE && (D_001A4BE0.target)[0x20]!=0xFD) {
        health=func_0037E0B8(D_001A4BE0.target);
        if(health && *health>0.0f) target=D_001A4BE0.target;
    }
    allowed=1;
    if(D_001A4BE0.state==29) {
        if(!func_00388398((s32)&D_001A4BE0.aimingWait)) allowed=0;
    } else D_001A4BE0.aimingWait=40;
    func_L01_004C3888(velocity,position,target,0,1.6f,10.0f,0.25f,0.00405555591f);
    *(s32 *)(s+0x24)=func_L01_004C3E68(position,velocity,s,s+0x10,object,0,0,0.00405555591f);
    hadTimer=1;
    if(*(f32 *)(s+0x20)<=0.0f) hadTimer=0;
    func_L01_0040BB20(s+0x20);
    if(hadTimer && *(f32 *)(s+0x20)<=0.0f) {
        if(func_L01_0050DA08(-1)) func_0039FE80(3,0,object);
    }
    if(*(s32 *)(s+0x2C) && func_00388398((s32)(s+0x2C))) func_L01_004E6CB0();
    if((*(s32 *)(D_001D52FC+0x1A4) & D_001A4BE0.fireButton) && !func_L01_0050DA08(-1)) {
        func_0039FE80(1,0,object);
        D_L01_001E1810=20;
    }
    if(!D_L01_001D6694 && *(f32 *)(s+0x20)==0.0f && !D_001A4BE0.noFiring && object[0x42]<2 &&
       (*(s32 *)(D_001D52FC+0x1A0)&D_001A4BE0.fireButton) && D_001A4BE0.handTicks>=23 && allowed) {
        if(func_L01_0050DA08(-1)) {
            func_0039FE80(0,0,object);
            func_L01_0050D8F8(-1,1);
            func_L01_0031CDB8(object,(u8 *)position,(u8 *)velocity);
            func_L01_00441E00(object,2,0,2,0);
            func_L01_0031CD78(object,(s32)position,(s32)velocity);
            func_L01_004E6A08(-1);
            *(s32 *)(s+0x2C)=16;
            *(s32 *)(s+0x28)=func_L01_003F0118(D_L01_002AE8C0,0);
        }
        if(!(*(s32 *)(D_001D52FC+0x1A0)&D_001A4BE0.fireButton) || !func_L01_0050DA08(-1) || !D_001A4BE0.firing) {
            if(*(s32 *)(s+0x28)>=0) {
                func_L01_003F0338(*(s32 *)(s+0x28),0);
                *(s32 *)(s+0x28)=-1;
            }
        }
        *(f32 *)(s+0x20)=1.0f / ((Weapon_0031CCE8 *)D_L01_002C5640)[D_001425C0[0x13]].cooldown;
    }
    func_L01_004026A0(func_L01_0031CF38,object);
}
/* localdecomp:end func_L01_0031C890 */
