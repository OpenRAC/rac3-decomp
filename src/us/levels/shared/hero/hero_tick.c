/* NTSC-U counterpart of func_L01_004E20E8 (src/levels/shared/L01_004DF428.c). */
#include "common.h"
typedef struct {
    u8 pad0[4688];
    s32 f1250;
    u8 pad1254[36];
    s32 f1278;
    u8 pad127C[4932];
    s32 f25C0;
} G_4DD4B0;
#include "vu0.h"
extern G_4DD4B0 D_001A4BE0;
extern s32 D_001D545C;
#include "vu0.h"
#include "vu0.h"
extern G_4DD4B0 D_001A4BE0;
#include "vu0.h"
extern G_4DD4B0 D_001A4BE0;
extern G_4DD4B0 D_001A4BE0;
extern G_4DD4B0 D_001A4BE0;
extern G_4DD4B0 D_001A4BE0;

/* localdecomp:start func_L01_004DE348 */
#include "vu0.h"
extern s32 D_L01_001D673C;
extern s32 D_L01_001D6694;
extern u8 D_00142CAB[];
typedef struct { u8 pad0[0x50]; u8 *object; u8 pad54[0x2A0-0x54]; s16 counter; } State_004E20E8;
extern State_004E20E8 D_L01_001E2AC0;
typedef struct {
    u8 p0[0x80];
    vu0_v4 f80;
    vu0_v4 f90;
    u8 pA0[0x70];
    vu0_v4 f110;
    u8 p120[0x58];
    f32 f178;
    u8 p17C[0x18C];
    f32 f308;
    u8 p30C[0x2C];
    f32 f338;
    f32 f33C;
    u8 p340[0x1C0];
    vu0_v4 f500;
    u8 p510[0x518];
    s32 fA28;
    u8 pA2C[0x32];
    s16 fA5E;
    u8 pA60[0x64];
    s32 fAC4;
    u8 pAC8[0x760];
    s32 f1228;
    u8 p122C[0x24A];
    u8 f1476;
    u8 f1477;
    u8 f1478;
    u8 p1479[0x4];
    u8 f147D;
    u8 f147E;
    u8 p147F[0xF51];
    s16 f23D0;
    s16 f23D2;
    u8 p23D4[0x1EC];
    s32 f25C0;
    s32 f25C4;
    u8 p25C8[0x1C];
    u8 f25E4;
    u8 f25E5;
    u8 p25E6[0x1];
    u8 f25E7;
    u8 f25E8;
    u8 p25E9[0x7];
    u8 f25F0;
    u8 p25F1[0x21B];
    s32 f280C;
} H_4E20E8;
void func_L01_004DE348(void) {
    extern void func_003886E8(void *,void *,f32);
    extern f32 func_00388800(void *,void *);
    extern f32 func_00388A28(f32,f32);
    extern f32 func_00389468(f32,f32);
    extern int func_003CE740(char *,char *,int,int,int);
    extern void func_L01_0042D288(void *);
    extern void func_L01_004405F4(s32);
    extern s32 func_L01_0045D358(s32,s32,s32,s32);
    extern void func_L01_004DC790(void);
    extern void func_L01_004DC908(void);
    extern void func_L01_004DCC10(void);
    extern void func_L01_004DD508(void);
    extern void func_L01_004DD690_004DE348(void);
    extern void func_L01_004DD928(void);
    extern void func_L01_004DE160(s32);
    extern void func_L01_004DE348(void);
    extern s32 func_L01_004DE900(void);
    extern void func_L01_004DEE80(void);
    extern void func_L01_004DF108(void);
    extern void func_L01_004DF380(void);
    extern void func_L01_004E0800(void);
    extern void func_L01_004E0B00(void);
    extern void func_L01_004E1518();
    extern void func_L01_004E26F8(void);
    extern void func_L01_004E2A30(void);
    extern void func_L01_004E2F48_004DE348(void);
    extern void func_L01_004E2F50(void);
    extern void func_L01_004E3570(void);
    extern void func_L01_004E3EF0_004DE348(void);
    extern void func_L01_004E4550(void *,void *,void *);
    extern void func_L01_004E5118(void);
    extern void func_L01_004E5300(void);
    extern void func_L01_004E5688(void);
    extern void func_L01_004E7118(void);
    extern void func_L01_004E9558(void);
    extern void func_L01_004EA708_004DE348(void);
    extern void func_L01_004EEC00(void);
    extern void func_L01_004F1208(void);
    extern void func_L01_004FB8C8(void);
    extern void func_L01_004FBB58(void);
    extern void func_L01_004FBE48(void);
    extern s32 func_L01_004FC0A0(void);
    extern void func_L01_00503B68_004DE348(void);
    extern void func_L01_0050BF58(void);
    extern void func_L01_0050C8E8(s32);
    extern void func_L01_0050CAF8(void);
    extern void func_L01_0050E9D0(s32);
    extern void func_L01_0050EE90(void);
    extern void func_L01_0050F920(void);
    extern s32 func_L01_0050FF18(void);
    vu0_v4 point,top,bottom;
    s32 allow;
    s32 eligible;
    (*(H_4E20E8 *)&D_001A4BE0).f23D2=0;
    (*(H_4E20E8 *)&D_001A4BE0).f23D0=0;
    if ((*(H_4E20E8 *)&D_001A4BE0).f25E4) {
        func_L01_004DD690_004DE348();
        func_L01_004DE160(0);
        if ((*(H_4E20E8 *)&D_001A4BE0).f25E4==5) func_L01_004DD928();
        return;
    }
    allow=0;
    func_L01_0050BF58();
    func_L01_004EA708_004DE348();
    func_L01_004E3EF0_004DE348();
    func_L01_004E4550(&(*(H_4E20E8 *)&D_001A4BE0).f80,&(*(H_4E20E8 *)&D_001A4BE0).f90,&(*(H_4E20E8 *)&D_001A4BE0).f500);
    func_L01_004E5118();
    func_L01_004E5300();
    if ((*(H_4E20E8 *)&D_001A4BE0).f338==0.0f || (*(H_4E20E8 *)&D_001A4BE0).f308-(*(H_4E20E8 *)&D_001A4BE0).f338>2.0f || (*(H_4E20E8 *)&D_001A4BE0).f147D || (*(H_4E20E8 *)&D_001A4BE0).f1476 || (*(H_4E20E8 *)&D_001A4BE0).f147E || (*(H_4E20E8 *)&D_001A4BE0).f1477 || (*(H_4E20E8 *)&D_001A4BE0).f1478) allow=1;
    if (func_L01_0045D358(0x20,0x14,0,0)) {
        if ((*(H_4E20E8 *)&D_001A4BE0).f33C>0.7f && (*(H_4E20E8 *)&D_001A4BE0).f178>0.0833333358f) {
            func_003886E8(&point,&(*(H_4E20E8 *)&D_001A4BE0).f110,20.0f);
            point.z=0.0f;
            {
                vu0_q a, b;
                __asm__("lqc2 %0, %1" : "=j"(a) : "m"((*(H_4E20E8 *)&D_001A4BE0).f80));
                __asm__("lqc2 %0, %1" : "=j"(b) : "m"(point));
                __asm__("vadd.xyz %0, %1, %2" : "=j"(b) : "j"(b), "j"(a));
                __asm__("sqc2 %1, %0" : "=m"(point) : "j"(b));
            }
            *(vu0_q *)&top=*(vu0_q *)&point;
            *(vu0_q *)&bottom=*(vu0_q *)&point;
            top.z+=1.0f;
            bottom.z-=1.5f;
            if (!func_003CE740((char *)&top,(char *)&bottom,2,0,0)) allow=1;
        }
    }
    if (D_L01_001D673C) allow=0;
    if (func_L01_0045D358(0x20,5,0,0)) {
        if ((*(H_4E20E8 *)&D_001A4BE0).f1228==11) goto update;
        eligible=D_001D545C==5;
        if (D_001D545C==17) {
            *(vu0_q *)&point=0;
            point.x=424.5f;
            point.y=455.70001220703125f;
            point.z=120.2699966430664f;
            if (func_00388800(&(*(H_4E20E8 *)&D_001A4BE0).f80,&point)<11.5f) {
                f32 angle=func_00388A28(point.x-(*(H_4E20E8 *)&D_001A4BE0).f80.x,point.y-(*(H_4E20E8 *)&D_001A4BE0).f80.y);
                if (func_00389468((*(H_4E20E8 *)&D_001A4BE0).f90.z,angle)<30.0f) eligible=1;
            }
        }
        if (eligible) {
            func_L01_004FC0A0();
            if ((*(H_4E20E8 *)&D_001A4BE0).fAC4) allow=1;
        }
    }
    if ((*(H_4E20E8 *)&D_001A4BE0).f1228==11 || allow) {
update:
        func_L01_004FB8C8();
        func_L01_004FBB58();
        func_L01_004FBE48();
        func_L01_004FC0A0();
        if (((*(H_4E20E8 *)&D_001A4BE0).fA28 || (*(H_4E20E8 *)&D_001A4BE0).fA5E || (*(H_4E20E8 *)&D_001A4BE0).fAC4) && allow && (*(H_4E20E8 *)&D_001A4BE0).f25E8==0 && (*(H_4E20E8 *)&D_001A4BE0).f25F0==0 && D_00142CAB[0]) (*(H_4E20E8 *)&D_001A4BE0).f25E7=1;
    }
    func_L01_00503B68_004DE348();
    if (D_L01_001D6694==2 || D_L01_001D6694==6) {
        if ((*(H_4E20E8 *)&D_001A4BE0).f25E5) func_L01_0050C8E8(0);
        else func_L01_0050CAF8();
        func_L01_004DE160(0);
        return;
    }
    func_L01_0050E9D0((*(H_4E20E8 *)&D_001A4BE0).f25C0);
    func_L01_004E5688();
    if ((*(H_4E20E8 *)&D_001A4BE0).f25E4) {
        func_L01_004DE160(0);
        return;
    }
    func_L01_004F1208();
    func_L01_004E3570();
    func_L01_004E26F8();
    func_L01_004E2A30();
    func_L01_004E2F50();
    func_L01_004E2F48_004DE348();
    func_L01_004DC908();
    func_L01_004DCC10();
    func_L01_004EEC00();
    func_L01_004DC790();
    func_L01_004E0800();
    func_L01_004E1518(0);
    func_L01_004E9558();
    func_L01_004E7118();
    if ((*(H_4E20E8 *)&D_001A4BE0).f25E5 || func_L01_0050FF18()==2) {
        if (func_L01_0050FF18()==2 && (D_L01_001E2AC0.counter || (D_L01_001E2AC0.object && *(s16 *)(D_L01_001E2AC0.object+0x86)==0))) func_L01_0050CAF8();
        else func_L01_0050C8E8(0);
    } else func_L01_0050CAF8();
    func_L01_004DF380();
    func_L01_004DF108();
    func_L01_004DD928();
    func_L01_0050F920();
    func_L01_004DD508();
    func_L01_0050EE90();
    if ((*(H_4E20E8 *)&D_001A4BE0).f25C4!=0x31 || func_L01_004DE900()) func_L01_0042D288(&(*(H_4E20E8 *)&D_001A4BE0).f80);
    func_L01_004405F4((*(H_4E20E8 *)&D_001A4BE0).f25C0);
    func_L01_004DEE80();
    func_L01_004E0B00();
    if (func_L01_0050FF18() && (*(H_4E20E8 *)&D_001A4BE0).f280C!=4 && (*(H_4E20E8 *)&D_001A4BE0).f280C!=0x51) (*(H_4E20E8 *)&D_001A4BE0).f280C=0x20;
    func_L01_004DE160(0);
}
/* localdecomp:end func_L01_004DE348 */
