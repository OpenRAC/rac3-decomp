#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"

typedef struct FloorSwitchLinks {
    s32 f0;
    s32 f4;
    f32 f8;
    u8 fC;
} FloorSwitchLinks;

/* localdecomp:start func_L07_003C0458 */
typedef struct { FloorSwitchLinks base; s32 color,timer; } FloorSwitchVars;
typedef struct {u8 pad0[0x18];f32 z;u8 pad1c[4];u8 state;u8 pad21[0x13];u16 flags;u8 pad36[0x32];FloorSwitchLinks *p;u8 pad6c[0xc];u32 color;} FloorSwitchMoby;
typedef struct {u8 pad0[0x35c];FloorSwitchMoby *owner;s32 active;} HeroGroundView;
extern s32 floor_switch_idle_color;
extern u8 *annihilation_moby_base;
extern HeroGroundView hero;
extern s32 D_001DE53C_sda;
extern f32 D_001DE540_sda;
__asm__(".extern D_L07_001DE538, 4");
__asm__(".extern D_001DE53C_sda, 4");
__asm__(".extern D_001DE540_sda, 4");
/* Update of a floor switch that the hero stands on: standing on it sinks it and changes its
   color, then it plays a sound and sets bit 0x04 of byte 0xBE in up to two linked mobys. Its
   color pulses on a 50-frame cycle. */
void floor_switch_update(u8 *moby_bytes) {
 extern void moby_set_state(u8 *,s32,s32);
 extern void class_sound_play(s32,s32,void *,s32);
 extern s32 timer_tick(s32 *);
 extern f32 fast_sin(f32);
 extern u32 color_modulate(s32,u32);
 extern u32 colour_lerp(u32,u32,f32);
 FloorSwitchMoby *moby=(FloorSwitchMoby *)moby_bytes;
 FloorSwitchVars *vars=(FloorSwitchVars *)moby->p;
 u8 *linked;
 f32 blend;
 u32 bright_color,dim_color;
 if(moby->state==0) {
  vars->base.f8=moby->z;
  moby->flags|=0x10;
  moby_set_state(moby_bytes,1,-1);
 }
 switch(moby->state) {
 case 1: vars->color=floor_switch_idle_color; break;
 case 2:
  if(hero.active && hero.owner==moby) {
   vars->color=D_001DE53C_sda;
   moby->z=vars->base.f8-D_001DE540_sda;
   moby_set_state(moby_bytes,3,-1);
  }
  break;
 case 3:
  class_sound_play(0,0,moby,0x1acf);
  linked=annihilation_moby_base+(vars->base.f0<<8); linked[0xbe]|=4;
  if(vars->base.f4!=-1) {linked=annihilation_moby_base+(vars->base.f4<<8);linked[0xbe]|=4;}
  moby_set_state(moby_bytes,4,-1);
  break;
 }
 if(timer_tick(&vars->timer)) vars->timer=50;
 blend=fast_sin((f32)vars->timer*6.283185482025146484375f/50.0f)*0.5f+0.5f;
 bright_color=color_modulate(vars->color,0x80b0b0b0);
 dim_color=color_modulate(vars->color,0x80505050);
 moby->color=colour_lerp(bright_color,dim_color,blend);
}
/* localdecomp:end func_L07_003C0458 */

/* localdecomp:start func_L07_003C0638 */
/* Ps2EeAs only uses $gp for these if it knows they are small before the use. */
__asm__(".extern D_L07_001DE538, 4");
extern s32 floor_switch_idle_color;
extern u8 *annihilation_moby_base;
extern void selector_wheel_start(u8 *, s32);
extern void moby_set_state(u8 *, s32, s32);

/* Re-arms the floor switch: restores its height and idle color, clears bit 0x04 of the linked
   mobys and passes param to `selector_wheel_start` for each of them. */
void floor_switch_reset(u8 *moby, s32 param) {
    u8 b;
    FloorSwitchLinks *vars;
    u8 *linked;
    u8 *mobys;

    b = param;
    vars = *(FloorSwitchLinks **)(moby + 0x68);
    vars->fC = b;
    mobys = annihilation_moby_base;
    *(s32 *)((u8 *)vars + 0x10) = floor_switch_idle_color;
    *(f32 *)(moby + 0x18) = vars->f8;
    linked = mobys + (vars->f0 << 8);
    linked[0xBE] &= 0xFB;
    selector_wheel_start(linked, b);
    if (vars->f4 != -1) {
        linked = annihilation_moby_base + (vars->f4 << 8);
        linked[0xBE] &= 0xFB;
        selector_wheel_start(linked, b);
    }
    moby_set_state(moby, 2, -1);
}
/* localdecomp:end func_L07_003C0638 */
