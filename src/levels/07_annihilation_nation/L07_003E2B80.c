#include "common.h"

/* localdecomp:start func_L07_003E2B80 */
typedef int Q_003E2B80 __attribute__((mode(TI)));
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_003E2B80;
extern V_003E2B80 D_001A4C60;
extern f32 D_L07_001E1ED8[];
extern void func_L01_004450F0(u8 *, s32, s32);
/* Update for a hovering drone. It idles facing the hero (state 2), trails the hero at a set
   distance and height while the hero is inside its cuboid (3), and falls when shot (4). */
void func_L07_003E2B80(u8 *moby) {
    void func_L07_003E2DB0(u8 *);
    extern void func_L07_003E2EC8(u8 *);
    extern void func_L07_003E2F48_003E2B80(u8 *, void *);
    extern void func_L07_003E31F8(u8 *);
    s32 func_00382380(void *, s32, s32);
    f32 func_0038DB00(f32, f32);
    f32 func_0038DAB8(f32, f32);
    f32 func_0038D098(f32);
    f32 func_0038D0B0(f32);
    void func_L07_003E3050(u8 *, void *, f32);
    void func_L07_003E3220(u8 *);
    void func_L01_0044E850(u8 *, void *, s32, f32, f32);
    extern void func_L07_003E3388_003E2B80(u8 *, s32);
    u8 *pvars;
    V_003E2B80 offset, offset_build;
    f32 angle;
    if (moby[0x20] == 0) func_L07_003E2DB0(moby);
    func_L07_003E2EC8(moby);
    if (moby[0x31] || (u32)(moby[0x20]-3) < 2) {
        pvars = *(u8 **)(moby+0x68);
        switch (moby[0x20]) {
        case 1: break;
        case 2:
            func_L07_003E2F48_003E2B80(moby,moby+0x10);
            func_L07_003E31F8(moby);
            if (func_00382380(&D_001A4C60,*(s32 *)(pvars+0x258),0)) func_L01_004450F0(moby,3,-1);
            break;
        case 3:
            angle = func_0038DB00(D_L07_001E1ED8[0],*(f32 *)(pvars+0x260)*0.017453292f);
            { f32 delta = angle * *(f32 *)(pvars+0x26C);
            angle = func_0038DAB8(*(f32 *)(pvars+0x260)*0.017453292f,delta); }
            *(Q_003E2B80 *)&offset_build = 0;
            offset_build.x = *(f32 *)(pvars+0x264) * func_0038D098(angle);
            offset_build.y = *(f32 *)(pvars+0x264) * func_0038D0B0(angle);
            offset_build.z = *(f32 *)(pvars+0x268);
            *(Q_003E2B80 *)&offset = *(Q_003E2B80 *)&offset_build;
            { Q_003E2B80 x, y, r;
            __asm__("lqc2 %0, %1" : "=j"(y) : "m"(D_001A4C60));
            __asm__("lqc2 %0, %1" : "=j"(x) : "m"(offset));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(y), "j"(x));
            __asm__("sqc2 %1, %0" : "=m"(*(V_003E2B80 *)(pvars+0x220)) : "j"(r)); }
            func_L07_003E2F48_003E2B80(moby,pvars+0x220);
            func_L07_003E3050(moby,pvars+0xD0,*(f32 *)(pvars+0xE4));
            if (!func_00382380(&D_001A4C60,*(s32 *)(pvars+0x258),0)) func_L01_004450F0(moby,2,-1);
            break;
        case 4:
            func_L07_003E3220(moby);
            break;
        }
        func_L01_0044E850(moby,pvars+0x120,0,0.0432f,0.43200004f);
        func_L01_0044E850(moby,pvars+0x1A0,1,0.0432f,0.43200004f);
        func_L07_003E3388_003E2B80(moby,2);
        func_L07_003E3388_003E2B80(moby,3);
    }
}
/* localdecomp:end func_L07_003E2B80 */

/* localdecomp:start func_L07_003E2DB0 */
typedef s32 Q_003E2DB0 __attribute__((mode(TI)));
typedef struct { f32 f0,f4,f8,fC,f10,f14,f18,f1C,f20,f24,f28,f2C,f30,f34; u32 flags; } S_003E2DB0;
extern s32 D_L07_001E18B8;
__asm__(".extern D_L07_001E18B8, 16");
/* First-frame setup of the drone: records its home position and rotation, randomizes the
   bobbing, sets its movement limits and hides it. */
void func_L07_003E2DB0(u8 *moby) {
    extern f32 func_00382538(void);
    extern f32 func_003824E0(f32, f32);
    extern void func_L07_003E34D8(u8 *);
    u8 *pvars = *(u8 **)(moby+0x68);
    S_003E2DB0 *motion;
    *(Q_003E2DB0 *)(pvars+0x230) = *(Q_003E2DB0 *)(moby+0x10);
    *(Q_003E2DB0 *)(pvars+0x240) = *(Q_003E2DB0 *)(moby+0xF0);
    *(Q_003E2DB0 *)(pvars+0x220) = *(Q_003E2DB0 *)(moby+0x10);
    *(f32 *)(pvars+0x270) = func_00382538();
    *(f32 *)(pvars+0x278) = func_003824E0(0.041887905448675156f,0.08377581089735031f);
    *(f32 *)(pvars+0x27C) = func_003824E0(0.35f,0.65f);
    motion=(S_003E2DB0 *)(pvars+0x30);
    D_L07_001E18B8=0;
    motion->flags |= 0x414;
    motion->f20 = 0.002f;
    motion->f24 = 0.002f;
    motion->f1C = 0.12566371262073517f;
    motion->f14 = 0.0025132743176072836f;
    motion->f28 = 0.20000001788139343f;
    motion->f18 = 0.0025132743176072836f;
    *(f32 *)(pvars+0x30) = 2.2f;
    motion->f4 = -2.2f;
    func_L07_003E34D8(moby);
}
/* localdecomp:end func_L07_003E2DB0 */

/* localdecomp:start func_L07_003E2EC8 */
extern s32 func_L01_00447490(u8 *, s32, s32);
extern void func_L01_004450F0(u8 *, s32, s32);
extern void func_0038CF68(void *, void *, f32);

/* When the drone takes damage, knocks it along the hit direction and starts it falling (state
   4). */
void func_L07_003E2EC8(u8 *moby) {
    u8 *pvars;
    s32 damage_entry;

    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] != 4) {
        damage_entry = func_L01_00447490(moby, -1, 0);
        if (damage_entry != 0) {
            func_0038CF68(pvars + 0x220, (void *)(damage_entry + 0x10), 0.50000006f);
            *(s16 *)(pvars + 0x25C) = 0x2A;
            moby[0x30] = 0xFF;
            func_L01_004450F0(moby, 4, -1);
        }
    }
}
/* localdecomp:end func_L07_003E2EC8 */

/* localdecomp:start func_L07_003E2F48 */
extern void func_L01_0045A898(f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D160(f32, f32);
extern void func_L01_00448890(void *, void *, s32, f32, f32, f32, f32);
extern f32 func_0038CF38(void *, void *);
extern u8 D_001A4BE0[];

/* Bobs the drone up and down, turns it toward the hero and sets the pitch that aims at the hero. */
void func_L07_003E2F48(u8 *moby) {
    u8 *pvars;
    u8 *yaw;
    u8 *hero_pos;
    f32 phase;
    f32 y;
    f32 heading;
    f32 distance;

    pvars = *(u8 **)(moby + 0x68);
    yaw = moby + 0xF8;

    *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) - *(f32 *)(pvars + 0x274);
    func_L01_0045A898(*(f32 *)(moby + 0xF8));
    phase = func_0038DAB8(*(f32 *)(pvars + 0x270), *(f32 *)(pvars + 0x278));
    *(f32 *)(pvars + 0x270) = phase;
    *(f32 *)(pvars + 0x274) = func_0038D0B0(phase) * *(f32 *)(pvars + 0x27C);
    y = *(f32 *)(moby + 0x18) + *(f32 *)(pvars + 0x274);
    *(f32 *)(moby + 0x18) = y;

    hero_pos = D_001A4BE0;
    heading = func_0038D160(*(f32 *)(hero_pos + 0x80) - *(f32 *)(moby + 0x10),
                        *(f32 *)(hero_pos + 0x84) - *(f32 *)(moby + 0x14));
    func_L01_00448890(yaw, pvars + 0xE4, 0, heading, 0.0025132743f, 0.0025132743f,
                  0.12566371f);

    distance = func_0038CF38(moby + 0x10, hero_pos + 0x80);
    *(f32 *)(pvars + 0x184) = -func_0038D160(distance, *(f32 *)(hero_pos + 0x88) - *(f32 *)(moby + 0x18));
}
/* localdecomp:end func_L07_003E2F48 */

/* localdecomp:start func_L07_003E3050 */
/* Tilts the drone as it moves: pitches and rolls it according to how velocity lines up with its
   own axes, smoothed over frames; turn_rate also pitches it. */
void func_L07_003E3050(u8 *moby, void *velocity, f32 turn_rate) {
    extern f32 func_0038CE68(void *,void *);
    u8 *pvars=*(u8 **)(moby+0x68);
    f32 pitch_target,roll_target;
    *(f32 *)(moby+0xf0)-=(turn_rate*6.0f)*0.035999953746795654f;
    if (func_0038CE68(velocity,moby+0xd0)/0.20000001788139343f<1.0f)
        pitch_target=(func_0038CE68(velocity,moby+0xd0)/0.20000001788139343f)*-0.3490658402442932f;
    else pitch_target=-0.3490658402442932f;
    *(f32 *)(moby+0xf0)=*(f32 *)(moby+0xf0)*0.9640000462532043f+pitch_target*0.035999953746795654f;
    if (func_0038CE68(velocity,moby+0xc0)/0.20000001788139343f<1.0f)
        roll_target=(func_0038CE68(velocity,moby+0xc0)/0.20000001788139343f)*0.3490658402442932f;
    else roll_target=0.3490658402442932f;
    *(f32 *)(moby+0xf4)=*(f32 *)(moby+0xf4)*0.9640000462532043f+roll_target*0.035999953746795654f;
    *(f32 *)(pvars+0x204)=roll_target*1.5f;
}
/* localdecomp:end func_L07_003E3050 */

/* localdecomp:start func_L07_003E31F8 */
/* Eases the drone's pitch and roll back toward level. */
void func_L07_003E31F8(u8 *moby) {
    f32 damping = 0.96400005f;
    *(f32 *)(moby + 0xF0) *= damping;
    *(f32 *)(moby + 0xF4) *= damping;
}
/* localdecomp:end func_L07_003E31F8 */

/* localdecomp:start func_L07_003E3220 */
#include "vu0.h"
extern s32 D_L07_001E18B8;
__asm__(".extern D_L07_001E18B8, 4");
/* Moves a shot-down drone under gravity while it spins; when its timer runs out or it hits
   something it explodes, drops bolts and is removed. The fifth such crash probably awards a
   skill point. */
void func_L07_003E3220(u8 *moby) {
    extern f32 func_0038DB48(f32);
    extern s32 func_0038CB00(void *);
    extern s32 func_L01_003FB640(void *, s32, void *, f32);
    extern void func_L01_00459C50(s32);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_L03_0043FC00(void *, s32, void *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
    extern s32 func_003A52A0(s32, s32, void *);
    extern void func_L01_00451E78(void *, s32, f32);
    extern void func_003C2880(void *);
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 debris_velocity;
    vu0_v4 *position = (vu0_v4 *)(moby + 0x10);
    vu0_v4 *velocity = (vu0_v4 *)(pvars + 0x220);
    *(f32 *)(moby + 0xF4) = func_0038DB48(*(f32 *)(moby + 0xF4) - 0.3f);
    *(f32 *)(pvars + 0x228) -= 0.006000000052f;
    __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
        : "=m"(*position) : "m"(*position), "m"(*velocity) : "vf1", "vf2");
    if (func_0038CB00(pvars + 0x25C) || func_L01_003FB640(position, 0, moby, *(f32 *)(pvars + 0x30))) {
        D_L07_001E18B8++;
        if (D_L07_001E18B8 >= 5) func_L01_00459C50(11);
        func_0038CF68(&debris_velocity, velocity, 0.100000009f);
        func_L03_0043FC00(moby, 31, &debris_velocity, 5, 2, 255, 180, 0, 5.0f, 8.0f, 4.0f, 7.0f, -1.0f, -1.0f, 1.0f);
        func_003A52A0(0, 0, moby);
        func_L01_00451E78(moby, 1, 0.0f);
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L07_003E3220 */

/* localdecomp:start func_L07_003E3388 */
typedef int Q_003E3388 __attribute__((mode(TI)));
extern Q_003E3388 D_L07_001DE9C0 __attribute__((section(".sdata")));
__asm__(".extern D_L07_001DE9C0,4");
/* Emits three exhaust particles from joint arg1 of the moby, pointing back along the joint's
   third axis. */
void func_L07_003E3388(void *moby,void *joint) {
    extern void func_003C2EC0(void *,void *,void *);
    extern f32 func_003824E0(f32,f32);
    extern void func_0038CE20(void *,void *,f32);
    extern void func_003C4C18(void *,f32);
    extern void func_L01_0046E078(void *,void *,void *,void *,s32);
    Q_003E3388 matrix[4];
    Q_003E3388 velocity;
    Q_003E3388 position;
    Q_003E3388 *color=&D_L07_001DE9C0;
    s32 i;
    f32 speed;
    func_003C2EC0(moby,joint,matrix);
    speed=func_003824E0(0.18000000715255737f,0.24000000953674316f);
    func_0038CE20(&velocity,&matrix[2],-speed);
    for(i=2;i>=0;i--) {
        position=matrix[3];
        func_003C4C18(&position,0.02500000037252903f);
        func_L01_0046E078(moby,&position,&velocity,color,1);
        color++;
    }
}
/* localdecomp:end func_L07_003E3388 */

/* localdecomp:start func_L07_003E3458 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct { u8 pad0[0x250]; u8 f250[16]; } T_003E3458;
extern void func_L01_004450F0(u8 *, s32, s32);

/* If the pvars byte for arg1 is set, brings the drone back at its home position, visible and
   solid, in state 2. */
void func_L07_003E3458(u8 *moby, s32 slot) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    if (((T_003E3458 *)pvars)->f250[(u8)slot] != 0) {
        u8 *moby_class;
        s32 flags;

        *(u128_t *)(moby + 0x10) = *(u128_t *)(pvars + 0x230);
        flags = *(u16 *)(moby + 0x34);
        moby_class = *(u8 **)(moby + 0x24);
        *(u128_t *)(moby + 0xF0) = *(u128_t *)(pvars + 0x240);
        *(u8 *)(moby + 0x30) = 0x40;
        flags = flags & 0xFFBE;
        *(u16 *)(moby + 0x34) = flags;
        flags = flags | (*(u16 *)(moby_class + 0x44) & 0x1000);
        *(u16 *)(moby + 0x34) = flags;
        flags = flags & 0xFFF9;
        *(s32 *)(moby + 0x98) = *(s32 *)(moby_class + 0x10);
        *(u16 *)(moby + 0x34) = flags;
        func_L01_004450F0(moby, 2, -1);
    }
}
/* localdecomp:end func_L07_003E3458 */

/* localdecomp:start func_L07_003E34D8 */
extern void func_L07_003BB148(void *);
extern void func_L01_004AA7E8(void *, s32);

/* Puts the drone out of play: no collision, hidden, sounds stopped, state 1. */
void func_L07_003E34D8(u8 *moby) {
    func_L07_003BB148(moby);
    *(s32 *)(moby + 0x98) = 0;
    moby[0xA8] = 0xFF;
    *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
    func_L01_004AA7E8(moby, 1);
    *(u16 *)(moby + 0x34) |= 6;
    func_L01_004450F0(moby, 1, -1);
}
/* localdecomp:end func_L07_003E34D8 */
