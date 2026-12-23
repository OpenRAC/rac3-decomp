#include "common.h"

/* localdecomp:start func_L07_003B9A90 */
typedef struct {
    u8 pad0[0x24];
    f32 f24;
} S_003B9A90_B;

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    s32 f10;
    s32 f14;
    f32 f18;
    f32 f1C;
    s16 f20;
    s16 f22;
    u8 f24;
    u8 pad25[3];
} S_003B9A90_P;

typedef struct {
    u8 pad0[0x23];
    u8 f23;
    S_003B9A90_B *f24;
    u8 pad28[4];
    f32 f2C;
    u8 pad30[0x38];
    S_003B9A90_P *f68;
    u8 pad6C[0x74];
} S_003B9A90;

extern s32 func_0038CB00(void *);
extern void func_003C2880(s32);
extern f32 func_0038D098(f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_L01_0044E820(void *, s32);
extern f32 func_003C4088(f32, f32, f32);
extern void func_0038CF68(s32, s32, f32);

/* Update of a short-lived effect moby: fades its color, scales it and optionally stretches its
   height over its lifetime, fades it out at the end and removes it when the timer runs out. */
void func_L07_003B9A90(S_003B9A90 *moby) {
    S_003B9A90_P *vars = moby->f68;
    if (func_0038CB00(&vars->f20) != 0) {
        func_003C2880((s32)moby);
        return;
    }
    if ((vars->f24 & 7) != 7) {
        f32 progress = 1.0f - (f32)vars->f20 * vars->f18;
        f32 eased = (1.0f - func_0038D098(progress * 3.1415927f)) * 0.5f;
        f32 scale;
        if ((vars->f24 ^ 1) & 1) {
            func_L01_0044E820(moby, func_0038DBD8(vars->f10, vars->f14, eased));
        }
        if (!(vars->f24 & 2)) {
            scale = func_003C4088(vars->f0, vars->f4, progress);
            moby->f2C = moby->f24->f24 * scale;
        } else {
            scale = vars->f0;
        }
        if (!(vars->f24 & 4)) {
            f32 height_ratio = func_003C4088(vars->f8, vars->fC, eased) / scale;
            func_0038CF68((s32)moby + 0xE0, (s32)moby + 0xE0, height_ratio);
        }
    }
    if (vars->f20 < vars->f22) {
        moby->f23 = (u8)(s32)(vars->f1C * (f32)vars->f20 * 128.0f);
    }
}
/* localdecomp:end func_L07_003B9A90 */

/* localdecomp:start func_L07_003B9C28 */
#include "vu0.h"
typedef struct { f32 base, speed, low, high; s32 from,to; f32 inv_total, inv_part; s16 total,part; u8 flags; } State_003B9C28;
typedef struct { u8 pad0[0x10]; vu0_q pos; u8 pad20[4]; u8 *model; u8 pad28[4]; f32 scale; u8 opacity,kind; s16 mode; u16 flags; u8 pad36[0x32]; State_003B9C28 *state; u8 pad6C[0x84]; union { vu0_q zero; struct { u8 pad[8]; f32 phase; } f; } motion; } Obj_003B9C28;
/* Spawns a class 0x1A64 effect moby at pos that lives delay + duration frames and fades out over
   the last duration frames, going from color from to color to. A negative speed keeps the scale
   fixed and a negative low or high skips the height change. Returns the moby, or 0. */
Obj_003B9C28 *func_L07_003B9C28(vu0_q *pos, s16 delay, s16 duration, s32 start_color, s32 end_color, f32 start_scale, f32 end_scale, f32 start_height, f32 end_height) {
    extern Obj_003B9C28 *func_003C24B0(s32,s32);
    extern void func_L01_0044A7D0(void *);
    extern f32 func_00382538(void);
    extern void func_L01_0044E820(void *,s32);
    extern void func_003C7C38(void *);
    Obj_003B9C28 *moby=func_003C24B0(0x1A64,0x80);
    State_003B9C28 *vars;
    if(moby!=0) {
        moby->kind=1;
        moby->opacity=255;
        moby->mode=64;
        func_L01_0044A7D0(moby);
        moby->pos=*pos;
        qzero(&moby->motion.zero);
        moby->motion.f.phase=func_00382538();
        vars=moby->state;
        vars->total=delay+duration;
        vars->part=duration;
        vars->from=start_color;
        vars->to=end_color;
        vars->inv_part=1.0f/(f32)duration;
        vars->inv_total=1.0f/(f32)vars->total;
        if(start_color==end_color) {
            func_L01_0044E820(moby,start_color);
            vars->flags|=1;
        }
        vars->base=start_scale;
        vars->speed=end_scale;
        if(end_scale<0.0f) {
            moby->scale=*(f32 *)(moby->model+0x24)*start_scale;
            vars->flags|=2;
        }
        vars->low=start_height;
        vars->high=end_height;
        if(start_height<0.0f || end_height<0.0f) vars->flags|=4;
        func_003C7C38(moby);
        moby->flags|=0x100;
    }
    return moby;
}
/* localdecomp:end func_L07_003B9C28 */

/* localdecomp:start func_L07_003B9DF8 */
typedef struct { u8 pad[0x6C]; s32 flags,index,other; u8 toggle,delay; s16 timer; u8 pad7C[0x14]; vu0_q saved; vu0_v4 motion; } State_003B9DF8;
typedef struct { u8 pad[0x35C]; u8 *object; s32 mode; } Hero_003B9DF8;
extern Hero_003B9DF8 D_001A4BE0;
/* Update of a collapsing platform: once placed, it waits for the hero to stand on it, shakes for
   a set time, then falls and returns to its original place. Its controller's cuboid flag must be
   set for it to run. */
void func_L07_003B9DF8(u8 *moby) {
    extern s32 func_L07_003BAC00(s32,s32);
    extern void func_L01_004450F0(u8 *,s32,s32);
    extern void func_003A52A0(s32,s32,u8 *);
    extern s32 func_L01_004561B8(u8 *);
    extern void func_L01_00443B88(void *,f32,f32);
    extern void func_L07_003BA098(u8 *);
    State_003B9DF8 *vars=*(State_003B9DF8 **)(moby+0x68);
    vu0_v4 shake;
    if (moby[0x20]!=0 && vars->other!=0) {
        if (!func_L07_003BAC00(vars->other,vars->index)) return;
    }
    switch(moby[0x20]) {
    case 0:
        moby[0x30]=255;
        *(s16 *)(moby+0x32)=64;
        moby[0x31]=0;
        vars->other=0;
        vars->index=-1;
        func_L01_004450F0(moby,1,-1);
        break;
    case 1:
        if(vars->index!=-1) func_L01_004450F0(moby,2,-1);
        break;
    case 2:
        if(D_001A4BE0.object==moby && D_001A4BE0.mode>=2) {
            func_003A52A0(0,0,moby);
            func_L01_004450F0(moby,3,-1);
        }
        break;
    case 3:
        if(func_L01_004561B8(moby)) vars->timer=vars->delay;
        if(func_0038CB00(&vars->timer)) {
            func_L01_004450F0(moby,4,-1);
        } else if(vars->toggle) {
            vars->saved=*(vu0_q *)(moby+0x10);
            func_L01_00443B88(&shake,0.0f,0.1f);
            __asm__("lqc2 $vf1,%1\n\tlqc2 $vf2,%2\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "=m"(*(vu0_v4 *)(moby+0x10)) : "m"(*(vu0_v4 *)(moby+0x10)),"m"(shake) : "vf1","vf2");
            vars->toggle=0;
        } else {
            *(vu0_q *)(moby+0x10)=vars->saved;
            vars->toggle=1;
        }
        break;
    case 4:
        if(func_L01_004561B8(moby)) {
            vars->flags&=~1;
            *(vu0_q *)(moby+0x10)=vars->saved;
            vars->toggle=1;
        }
        vars->motion.z+=0.004f;
        *(f32 *)(moby+0x18)-=vars->motion.z;
        if(*(f32 *)(moby+0x18)<200.0f) func_L07_003BA098(moby);
        break;
    case 5:
        break;
    }
}
/* localdecomp:end func_L07_003B9DF8 */

/* localdecomp:start func_L07_003BA000 */
typedef int Q_003BA000 __attribute__((mode(TI)));
extern u8 D_L07_001D66B0[] __attribute__((section(".sdata")));
/* Places a free platform at a position for a challenge, saving where it was; shake_frames is how
   long it shakes before falling and key selects the controller's cuboid flag. Returns 0 if it is
   already in use. */
s32 func_L07_003BA000(u8 *moby, u8 *position, u8 shake_frames, s32 controller, s32 key) {
    u8 *vars = *(u8 **)(moby + 0x68);
    if (*(s32 *)(vars + 0x70) != -1) {
        return 0;
    }
    moby[0x30] = 0x40;
    *(u16 *)(moby + 0x32) = 0x40;
    moby[0x31] = 1;
    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    *(u16 *)(moby + 0x34) |= 0x40;
    *(Q_003BA000 *)(vars + 0x80) = *(Q_003BA000 *)(moby + 0x10);
    *(Q_003BA000 *)(moby + 0x10) = *(Q_003BA000 *)position;
    *(Q_003BA000 *)(vars + 0xA0) = *(Q_003BA000 *)D_L07_001D66B0;
    *(s32 *)(vars + 0x6C) |= 1;
    vars[0x79] = shake_frames;
    vars[0x78] = 1;
    *(s32 *)(vars + 0x74) = controller;
    *(s32 *)(vars + 0x70) = key;
    return 1;
}
/* localdecomp:end func_L07_003BA000 */

/* localdecomp:start func_L07_003BA098 */
typedef int Q_003BA098 __attribute__((mode(TI)));
extern u8 D_L07_001D66B0[] __attribute__((section(".sdata")));
extern void func_L01_004450F0(u8 *, s32, s32);
/* If the platform is in use, puts it back where it was, frees it and returns it to state 0. */
void func_L07_003BA098(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    if (*(s32 *)(vars + 0x70) != -1) {
        *(Q_003BA098 *)(moby + 0x10) = *(Q_003BA098 *)(vars + 0x80);
        *(Q_003BA098 *)(vars + 0x80) = *(Q_003BA098 *)D_L07_001D66B0;
        *(s32 *)(vars + 0x70) = -1;
        func_L01_004450F0(moby, 0, -1);
    }
}
/* localdecomp:end func_L07_003BA098 */

/* localdecomp:start func_L07_003BA0E8 */
extern u8 *D_L07_001DE508;
__asm__(".extern D_L07_001DE508, 4");
extern f32 D_L07_001DED50;
extern f32 D_001DED50_sda;
__asm__(".extern D_001DED50_sda, 4");
extern s32 D_L07_001F2140 __attribute__((section(".data")));
extern s32 D_001D545C;
extern u32 D_001A8018 __attribute__((section(".data")));
extern u32 D_001A8060 __attribute__((section(".data")));
extern u32 D_001A7F4C __attribute__((section(".data")));
extern u16 D_001A7D00 __attribute__((section(".data")));
extern u16 D_001A7DA8 __attribute__((section(".data")));
extern u8 D_001A4C60[];
extern s32 D_001D4C38, D_L07_001D7B20, D_L07_001DF518;
extern s32 D_001A7430 __attribute__((section(".data")));
extern f32 D_L07_001E0540 __attribute__((section(".sdata")));
__asm__(".extern D_L07_001E0540, 16");
/* Update of the arena challenge controller: waits for a fade to finish before starting the
   challenge, then tracks which cuboids the hero is in, runs the announcer, shows help messages
   and resets the challenge when the hero enters cuboid 7 or 15 of the announcer's list, probably
   the finish. */
void func_L07_003BA0E8(u8 *moby) {
    extern void func_L01_004450F0(u8 *, s32, s32);
    extern void func_L01_005003D0(s32, s32);
    extern void func_L01_0045F1E8(s32, s32);
    extern void func_L01_00479280(void);
    extern void func_L01_0047B420(void);
    extern void func_L01_0047B990(void);
    extern s32 func_L01_004561B8(u8 *);
    extern void func_003A52A0(s32, s32, u8 *);
    extern void func_L07_003BB360(u8 *);
    extern void func_L07_003BB410(u8 *);
    extern void func_L01_0041A5B0(s32, s32);
    extern s32 func_L01_00513EF0(void);
    extern s32 func_00382380(void *, s32, s32);
    extern s32 func_00382468(s32);
    extern s32 func_00382498(s32, s32);
    extern s32 func_L07_003A2380(s32, u8 *, s32, s32);
    extern void func_L07_003BA970(u8 *);
    u8 *vars=*(u8 **)(moby+0x68);
    s32 i;
    s32 *slot;
    f32 health;
    switch(moby[0x20]) {
    case 0:
        D_L07_001DE508=moby;
        moby[0x30]=255;
        vars[0xAE]=255;
        vars[0xAF]=0;
        *(u16 *)(moby+0x34)|=1;
        func_L01_004450F0(moby,1,-1);
        break;
    case 1:
        break;
    case 2:
        if(D_L07_001DED50<=0.0f) {
            D_L07_001DED50=0.0f;
            func_L01_005003D0(0,1);
            vars[0xB0]=1;
            func_L01_0045F1E8(*(s32 *)(vars+0x90),-1);
            func_L01_00479280();
            func_L01_0047B420();
            func_L01_0047B990();
            func_L01_004450F0(moby,3,-1);
        } else D_001DED50_sda=D_L07_001DED50-0.0960000008f;
        break;
    case 3:
        if(!D_L07_001F2140 && func_L01_004561B8(moby)) {
            func_003A52A0(0,4,moby);
            func_003A52A0(1,4,moby);
        }
        func_L07_003BB360(moby);
        func_L07_003BB410(moby);
        if(++*(u16 *)(moby+0x96)>900) {
            if(!(D_001A8018&((u32)1<<D_001D545C)) && !D_001A7D00) func_L01_0041A5B0(0xB87,0x2A);
        }
        if(!func_L01_00513EF0()) {
            if(func_00382380(D_001A4C60,*(s32 *)(vars+0x48),0) && !D_001A7DA8 && !(D_001A8060&((u32)1<<D_001D545C))) func_L01_0041A5B0(0xB8D,0x30);
        }
        D_L07_001D7B20=vars[0xAE]+0x21;
        D_L07_001DF518=D_001D4C38;
        /* Bit i of +0xAF is set while the hero is inside cuboid i; objects ask for it by the key
           paired with that cuboid. */
        for(i=0;i<8;i++) {
            slot=(s32 *)(vars+i*4);
            if(slot[0]!=-1 && slot[8]!=-1) {
                if(func_00382380(D_001A4C60,slot[0],0)) vars[0xAF]|=1<<i;
                else vars[0xAF]&=~(1<<i);
            }
        }
        if(vars[0xB0]==1) {
            health=(f32)D_001A7430+D_L07_001E0540;
            if(*(f32 *)(vars+0x9C)<health) *(f32 *)(vars+0x9C)=health;
            else if(health<*(f32 *)(vars+0x9C)) vars[0xB0]=0;
        }
        if(!func_L01_00513EF0()) {
            if(*(s32 *)(vars+0xBC)!=-1 && func_00382380(D_001A4C60,*(s32 *)(vars+0xBC),0) && !(D_001A7F4C&((u32)1<<D_001D545C))) func_L01_0041A5B0(0xB76,0x19);
        }
        if(*(s16 *)(vars+0xA0)&0x8080) {
            switch(func_00382468(4)) {
            case 0: func_L07_003A2380(0x4F,moby,0,100); break;
            case 1: func_L07_003A2380(0x50,moby,0,100); break;
            default: func_L07_003A2380(func_00382498(0x67,0x69)&255,moby,0,100); break;
            }
            func_L07_003BA970(moby);
        }
        break;
    }
}
/* localdecomp:end func_L07_003BA0E8 */

/* localdecomp:start func_L07_003BA500 */
typedef struct { u8 pad[0x2850]; s32 health; } Hero_003BA500;
extern s16 *D_L07_0021C020[];
extern u8 *D_L07_001DF41C;
extern u8 *D_L07_001DF420;
extern s32 D_L07_001DF458;
extern s32 D_00142660[];
/* Starts a challenge: passes its index to two moby groups and to every object class that takes
   part, clears the controller's counters, sets the hero to full health and enters state 2. */
void func_L07_003BA500(u8 *moby, s32 challenge) {
    extern void func_L07_003C0638(u8 *, s32);
    extern void func_L07_003B2870(u8 *);
    extern void func_L07_003A8D58(u8 *, s32, u8 *);
    extern void func_L07_003B91C8(u8 *, s32, u8 *);
    extern void func_L07_003BCCD0(u8 *, s32, u8 *);
    extern void func_L07_003C8608(u8 *, s32, u8 *);
    extern void func_L07_003BE2A0(u8 *, s32, u8 *);
    extern void func_L07_003B04C8(u8 *, s32, u8 *);
    extern void func_L07_003510B8(u8 *, s32, u8 *);
    extern void func_L07_003CCD40(u8 *, s32, u8 *);
    extern void func_L07_003D2B98(u8 *, s32, u8 *);
    extern void func_L07_003B9948(u8 *, s32);
    extern void func_L07_003E3458(u8 *, s32);
    extern s32 func_00382468(s32);
    extern void func_L07_003BB768(u8 *);
    extern void func_L01_004450F0(u8 *, s32, s32);
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *other;
    s32 group = *(s32 *)(vars + 0x40);
    s16 *entry;
    vars[0xAE] = challenge;
    entry = D_L07_0021C020[group];
    while ((*(s32 *)(vars + 0x40) & 0xFF) != 0xFF &&
           *(s32 *)(vars + 0x40) <= D_L07_001DF458 &&
           entry != 0 &&
           (entry[-1] >= 0 || entry == D_L07_0021C020[*(s32 *)(vars + 0x40)])) {
        other = D_L07_001DF41C + ((entry[0] & 0x7FFF) << 8);
        if (other == 0) break;
        func_L07_003C0638(other, vars[0xAE]);
        entry++;
    }
    { s16 *second_entry = D_L07_0021C020[*(s32 *)(vars + 0x44)];
    while ((*(s32 *)(vars + 0x44) & 0xFF) != 0xFF &&
           *(s32 *)(vars + 0x44) <= D_L07_001DF458 &&
           second_entry != 0 &&
           (second_entry[-1] >= 0 || second_entry == D_L07_0021C020[*(s32 *)(vars + 0x44)])) {
        other = D_L07_001DF41C + ((second_entry[0] & 0x7FFF) << 8);
        if (other == 0) break;
        func_L07_003B2870(other);
        second_entry++;
    }
    }
    for (other = D_L07_001DF41C; other < D_L07_001DF420; other += 0x100) {
        if (other[0xB0] == *(s32 *)(vars + 0x4C)) continue;
        switch (*(s16 *)(other + 0xAA)) {
        case 0x1982: func_L07_003A8D58(other, vars[0xAE], moby); break;
        case 0x1A4A: func_L07_003B91C8(other, vars[0xAE], moby); break;
        case 0x19D2:
        case 0x1A85:
        case 0x1D88: func_L07_003BCCD0(other, vars[0xAE], moby); break;
        case 0x19BD:
        case 0x1ADB:
        case 0x1D8A: func_L07_003C8608(other, vars[0xAE], moby); break;
        case 0x19BE:
        case 0x1A9B:
        case 0x1D89: func_L07_003BE2A0(other, vars[0xAE], moby); break;
        case 0x19DA: func_L07_003B04C8(other, vars[0xAE], moby); break;
        case 0x161E: func_L07_003510B8(other, vars[0xAE], moby); break;
        case 0x1769:
        case 0x1B36:
        case 0x1D8B: func_L07_003CCD40(other, vars[0xAE], moby); break;
        case 0x1C34: func_L07_003D2B98(other, vars[0xAE], moby); break;
        case 0x1A58: func_L07_003B9948(other, vars[0xAE]); break;
        case 0x1E26: func_L07_003E3458(other, vars[0xAE]); break;
        }
    }
    *(s16 *)(vars + 0xA0) = 0;
    *(s16 *)(vars + 0xA2) = 0;
    *(s16 *)(vars + 0xA4) = 0;
    *(s32 *)(vars + 0x94) = 0;
    *(s32 *)(vars + 0x98) = 0;
    *(s16 *)(vars + 0xA6) = 0;
    *(s16 *)(vars + 0xAA) = 0;
    *(s16 *)(vars + 0xA8) = func_00382468(50) + 100;
    *(s16 *)(vars + 0xAC) = 0;
    (*(Hero_003BA500 *)&D_001A4BE0).health = D_00142660[2];
    func_L07_003BB768(moby);
    func_L01_004450F0(moby, 2, -1);
}
/* localdecomp:end func_L07_003BA500 */

/* localdecomp:start func_L07_003BA970 */
extern void func_L07_003A8D70(u8 *);
extern void func_L07_003B94E0(u8 *);
extern void func_L07_003BCD80(u8 *);
extern void func_L07_003C86D0(u8 *);
extern void func_L07_003BE368(u8 *);
extern void func_L07_003B0530(u8 *);
extern void func_L07_00351148(u8 *);
extern void func_L07_003CCDF8(u8 *);
extern void func_L07_003D2BE0(u8 *);
extern void func_L07_003B98E0(u8 *);
extern void func_L07_003E34D8(u8 *);
extern void func_L01_00459C50(s32);
extern void func_L01_004AA760(s32, u8 *);
/* Ends the challenge: resets every object that takes part, stops the controller's sounds and
   returns it to state 0. */
void func_L07_003BA970(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *other;
    vars[0xAE] = 0;
    for (other = D_L07_001DF41C; other < D_L07_001DF420; other += 0x100) {
        if (other[0xB0] == *(s32 *)(vars + 0x4C)) continue;
        switch (*(s16 *)(other + 0xAA)) {
        case 0x1982: func_L07_003A8D70(other); break;
        case 0x1A4A: func_L07_003B94E0(other); break;
        case 0x19D2:
        case 0x1A85:
        case 0x1D88: func_L07_003BCD80(other); break;
        case 0x19BD:
        case 0x1ADB:
        case 0x1D8A: func_L07_003C86D0(other); break;
        case 0x19BE:
        case 0x1A9B:
        case 0x1D89: func_L07_003BE368(other); break;
        case 0x19DA: func_L07_003B0530(other); break;
        case 0x161E: func_L07_00351148(other); break;
        case 0x1769:
        case 0x1B36:
        case 0x1D8B: func_L07_003CCDF8(other); break;
        case 0x1C34: func_L07_003D2BE0(other); break;
        case 0x1A58: func_L07_003B98E0(other); break;
        case 0x1E26: func_L07_003E34D8(other); break;
        }
    }
    if (vars[0xB0]) {
        func_L01_00459C50(10);
    }
    func_L01_004AA760(0, moby);
    func_L01_004AA760(1, moby);
    func_L01_004450F0(moby, 0, -1);
}
/* localdecomp:end func_L07_003BA970 */
