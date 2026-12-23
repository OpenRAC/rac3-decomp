#include "common.h"

typedef struct Obj_003C0638 {
    s32 f0;
    s32 f4;
    f32 f8;
    u8 fC;
} Obj_003C0638;

/* localdecomp:start func_L07_003C0458 */
typedef struct { Obj_003C0638 base; s32 color,timer; } Vars_003C0458;
typedef struct {u8 pad0[0x18];f32 z;u8 pad1c[4];u8 state;u8 pad21[0x13];u16 flags;u8 pad36[0x32];Obj_003C0638 *p;u8 pad6c[0xc];u32 color;} M_003C0458;
typedef struct {u8 pad0[0x35c];M_003C0458 *owner;s32 active;} Hero_003C0458;
extern s32 D_L07_001DE538;
extern u8 *D_L07_001DF41C;
extern Hero_003C0458 D_001A4BE0;
extern s32 D_001DE53C_sda;
extern f32 D_001DE540_sda;
__asm__(".extern D_L07_001DE538, 4");
__asm__(".extern D_001DE53C_sda, 4");
__asm__(".extern D_001DE540_sda, 4");
/* Update of a floor switch that the hero stands on: standing on it sinks it and changes its
   color, then it plays a sound and sets bit 0x04 of byte 0xBE in up to two linked mobys. Its
   color pulses on a 50-frame cycle. */
void func_L07_003C0458(u8 *moby_bytes) {
 extern void func_L01_004450F0(u8 *,s32,s32);
 extern void func_L01_004AAC98(s32,s32,void *,s32);
 extern s32 func_0038CAD0(s32 *);
 extern f32 func_0038D0B0(f32);
 extern u32 func_L01_0040F598(s32,u32);
 extern u32 func_0038DBD8(u32,u32,f32);
 M_003C0458 *moby=(M_003C0458 *)moby_bytes;
 Vars_003C0458 *vars=(Vars_003C0458 *)moby->p;
 u8 *linked;
 f32 blend;
 u32 bright_color,dim_color;
 if(moby->state==0) {
  vars->base.f8=moby->z;
  moby->flags|=0x10;
  func_L01_004450F0(moby_bytes,1,-1);
 }
 switch(moby->state) {
 case 1: vars->color=D_L07_001DE538; break;
 case 2:
  if(D_001A4BE0.active && D_001A4BE0.owner==moby) {
   vars->color=D_001DE53C_sda;
   moby->z=vars->base.f8-D_001DE540_sda;
   func_L01_004450F0(moby_bytes,3,-1);
  }
  break;
 case 3:
  func_L01_004AAC98(0,0,moby,0x1acf);
  linked=D_L07_001DF41C+(vars->base.f0<<8); linked[0xbe]|=4;
  if(vars->base.f4!=-1) {linked=D_L07_001DF41C+(vars->base.f4<<8);linked[0xbe]|=4;}
  func_L01_004450F0(moby_bytes,4,-1);
  break;
 }
 if(func_0038CAD0(&vars->timer)) vars->timer=50;
 blend=func_0038D0B0((f32)vars->timer*6.283185482025146484375f/50.0f)*0.5f+0.5f;
 bright_color=func_L01_0040F598(vars->color,0x80b0b0b0);
 dim_color=func_L01_0040F598(vars->color,0x80505050);
 moby->color=func_0038DBD8(bright_color,dim_color,blend);
}
/* localdecomp:end func_L07_003C0458 */

/* localdecomp:start func_L07_003C0638 */
/* Ps2EeAs only uses $gp for these if it knows they are small before the use. */
__asm__(".extern D_L07_001DE538, 4");
extern s32 D_L07_001DE538;
extern u8 *D_L07_001DF41C;
extern void func_L07_003DDA38(u8 *, s32);
extern void func_L01_004450F0(u8 *, s32, s32);

/* Re-arms the floor switch: restores its height and idle color, clears bit 0x04 of the linked
   mobys and passes param to func_L07_003DDA38 for each of them. */
void func_L07_003C0638(u8 *moby, s32 param) {
    u8 b;
    Obj_003C0638 *vars;
    u8 *linked;
    u8 *mobys;

    b = param;
    vars = *(Obj_003C0638 **)(moby + 0x68);
    vars->fC = b;
    mobys = D_L07_001DF41C;
    *(s32 *)((u8 *)vars + 0x10) = D_L07_001DE538;
    *(f32 *)(moby + 0x18) = vars->f8;
    linked = mobys + (vars->f0 << 8);
    linked[0xBE] &= 0xFB;
    func_L07_003DDA38(linked, b);
    if (vars->f4 != -1) {
        linked = D_L07_001DF41C + (vars->f4 << 8);
        linked[0xBE] &= 0xFB;
        func_L07_003DDA38(linked, b);
    }
    func_L01_004450F0(moby, 2, -1);
}
/* localdecomp:end func_L07_003C0638 */
