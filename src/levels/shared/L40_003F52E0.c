#include "common.h"

/* declared by functions of L40_003F4638.c, which this file was cut from */
extern u8 D_L40_00249FC0[];

/* localdecomp:start func_L40_003F52E0 */
#include "vu0.h"
extern f32 func_0038CEA8(void *v);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D0B0(f32);
extern s32 func_L01_003FB640(void *, s32, u8 *, f32);
extern s32 func_L40_003F5248(f32 *v);
extern vu0_v4 D_L40_0025B9B0;

/* shock_droid_hover_step: one frame of the Shock Droid's hover movement: slows its velocity (pVar +0x2B0) by 0.0024 (at most 0.16 a frame), moves it, bobs the height with a sine of the phase +0x234
 * (amplitude +0x238, plus +0x230 over rough ground), stores the clamped (+-0.06) vertical speed in +0x2B8, and pushes it out of a blocking wall found with a probe at 0.8 above.
 * @param moby the droid */
void func_L40_003F52E0(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    vu0_v4 probe;
    f32 speed;
    f32 vertical_step;

    speed = func_0038CEA8(vars + 0x2B0) - 0.0024f;
    if (speed > 0.160000011f) {
        speed = 0.160000011f;
    } else if (speed < 0.0f) {
        speed = 0.0f;
    }
    func_0038CF68(vars + 0x2B0, vars + 0x2B0, speed);
    vec_add_ba(moby + 0x10, moby + 0x10, vars + 0x2B0);
    *(f32 *)(vars + 0x234) = func_0038DAB8(*(f32 *)(vars + 0x234), *(f32 *)(vars + 0x23C));
    vertical_step = *(f32 *)(vars + 0x1F8) + *(f32 *)(vars + 0x238) * func_0038D0B0(*(f32 *)(vars + 0x234));
    if (*(s16 *)(vars + 0x246) != 0) {
        vertical_step += *(f32 *)(vars + 0x230);
    }
    vertical_step -= *(f32 *)(moby + 0x18);
    if (vertical_step > 0.0600000024f) {
        vertical_step = 0.0600000024f;
    } else if (vertical_step < -0.0600000024f) {
        vertical_step = -0.0600000024f;
    }
    *(f32 *)(vars + 0x2B8) = vertical_step;
    probe = *(vu0_v4 *)(moby + 0x10);
    probe.z += 0.8f;
    if (func_L01_003FB640(&probe, 0, moby, 0.8f) != 0) {
        vec_sub_ba(&probe, &D_L40_0025B9B0, moby + 0x10);
        if (func_L40_003F5248(&probe.x) != 0) {
            if (probe.z > 0.0600000024f) {
                probe.z = 0.0600000024f;
            } else if (probe.z < -0.0600000024f) {
                probe.z = -0.0600000024f;
            }
            vec_add_ab(moby + 0x10, moby + 0x10, &probe);
        }
    }
}
/* localdecomp:end func_L40_003F52E0 */

/* localdecomp:start func_L40_003F54B8 */
#include "vu0.h"
extern void func_L01_0044ABD0(void *);
extern void func_L39_0066C470(void *);
extern u8 *func_L01_00447490(void *, int, int);
extern int func_0038CB00(void *);
extern u8 *func_L39_005C1018(void *);
extern void func_003C4A40(void *, void *);
extern float func_L01_004474E8(void *,void *);
extern int func_L40_0053F018(void *);
extern void func_003C3A10(void *,int,int,int);
extern void func_L01_00455E18(void *,void *,void *);
extern u8 *D_L40_0024845C __attribute__((section(".sdata")));
extern int D_L40_0024112C;
/* unit_take_damage: applies the hits queued on a unit moby (damage_queue_get, mask 0x10000, or 1 with any_hit): a same-team shooter is ignored (guber interface slot 0x1C), the damage taken
 * (func_L01_004474E8) is taken off the health at pVar[0] and the hit flash is set (+0x137). A unit at 0 health for 200 frames, or killed (its guber kind set and state not the dying one),
 * is destroyed (net_msg_send_destroy with uid). Plays the hurt animation (3 or 4) when a big hit lands. Records the attacker's moby index at params +0x70.
 * @param moby the unit
 * @param params class parameter block
 * @param uid the unit's UID
 * @param any_hit non-zero to take every kind of hit
 * @return 0 */
int func_L40_003F54B8(u8 *moby,u8 *params,void *uid,int unused,int any_hit) {
 u8 *vars=*(u8 **)(moby+0x68), *guber=*(u8 **)(moby+0x90), *health=*(u8 **)vars, *hit_block=*(u8 **)(vars+0x20), *hit;
 float damage;
 func_L01_0044ABD0(moby);
 if (*(float *)(vars+0x30)<=0.0f) (*(int *)(vars+0x2e4))++;
 if (*(int *)(vars+0x2e4)>200) func_L39_0066C470(uid);
 if(any_hit) hit=func_L01_00447490(moby,1,0); else hit=func_L01_00447490(moby,65536,0);
 if(!func_0038CB00(health+6)) hit=0;
 if(hit) {
  u8 *attacker=*(u8 **)(hit+0x20);
  if(attacker && guber) {
   u8 *root=attacker, *attacker_guber;
   while(*(u8 **)(root+0xb8)) root=*(u8 **)(root+0xb8);
   attacker_guber=((u8 *(*)(void *))*(void **)(func_L39_005C1018(root)+4))(root);
   if(attacker_guber && ((int (*)(void *,int))*(void **)(*(u8 **)(attacker_guber+0x14)+0x1c))(attacker_guber,*(int *)(guber+0x18))) {hit=0; moby[0xa8]=255;}
  }
  if(hit) {
   vars[0x137]=128; func_003C4A40(moby,vars+0x130);
   { float hit_damage=*(float *)(hit+0x2c);
   if(*(float *)(params+0xa8)!=0.0f) {
    if(*(u8 **)(hit+0x20) && *(short *)(moby+0xaa)==*(short *)(*(u8 **)(hit+0x20)+0xaa)) *(float *)(hit+0x2c)=hit_damage**(float *)(params+0xa8);
   }
   }
  }
 }
 damage=func_L01_004474E8(moby,hit); moby[0xa8]=255;
 *(float *)health-=damage;
 if(*(float *)(vars+0x30)<=0.0f && func_L40_0053F018(moby) && moby[0x20]!=params[0x10]) func_L39_0066C470(uid);
 else if(hit && *(float *)(vars+0x30)*0.01f<damage && moby[0x43]!=4) func_003C3A10(moby,4,0,8);
 if(hit_block) func_L01_00455E18(moby,hit_block,health);
 if(damage==0.0f) {
  if((moby[0x42]==4 || moby[0x43]==4) && (moby[0x60]&2)) {
   if(moby[0x20]==4) {if(moby[0x43]!=3) {func_003C3A10(moby,3,0,8);}}
   else if(moby[0x43]!=2) {func_003C3A10(moby,2,0,8);}
  }
  return 0;
 }
 {
  int timeout;
  *(short *)(params+0x70)=-1;
  if(hit && *(u8 **)(hit+0x20)) *(short *)(params+0x70)=(*(u8 **)(hit+0x20)-D_L40_0024845C)>>8;
  timeout=300;
  if(*(short *)(health+4)**(float *)(params+0x58)<=0.0f) timeout=90;
  if(params[0x77] || abs_asm(D_L40_0024112C-*(int *)(params+0x44))>(timeout*5+2)/6) return 0;
 }
 return 0;
}
/* localdecomp:end func_L40_003F54B8 */

/* localdecomp:start func_L40_003F5880 */
#include "vu0.h"
typedef struct {
    vu0_v4 m[4];
    s32 c40, c44, c48, c4C;
    f32 uv[4][2];
    long x70, x78, x80, x88;
} S_003F5880;
__asm__(".extern D_L40_00241118, 16");
extern s32 D_L40_00241118;
extern u8 D_L40_00249FC0[];
__asm__(".extern D_L40_00246F14, 4");
__asm__(".extern D_L40_00246F18, 4");
__asm__(".extern D_L40_00246F20, 8");
extern f32 D_L40_00246F14;
extern f32 D_L40_00246F18;
extern vu0_v4 D_L40_00246F20[4] __attribute__((section(".sdata")));
extern long func_L39_00589890(s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D028(void *, void *, void *);
extern void func_003D2DA0(void *, void *, s32);

/* shock_droid_draw_sprite: draw callback for the Shock Droid's glow: builds a camera-facing quad (texture 0xB) at the droid's light point (pVar +0x250) pushed towards the local camera and drawn with the moby's colour (+0x78, alpha 0x40).
 * @param moby the droid */
void func_L40_003F5880(u8 *moby) {
    S_003F5880 quad;
    vu0_v4 up;
    vu0_v4 basis[4];
    vu0_v4 toward_camera;
    u8 *vars;
    s32 i;
    s32 color;

    *(vu0_q *)&up = 0;
    vars = *(u8 **)(moby + 0x68);
    up.z = 1.0f;
    up.w = 1.0f;
    quad.x78 = func_L39_00589890(0xB);
    quad.x88 = 0x8000000048L;
    quad.x80 = 0xFF9000000260L;
    quad.x70 = 5;
    quad.uv[0][0] = 0.0f;
    quad.uv[0][1] = 0.0f;
    quad.uv[1][0] = 0.0f;
    quad.uv[1][1] = 1.0f;
    quad.uv[2][0] = 1.0f;
    quad.uv[2][1] = 0.0f;
    quad.uv[3][0] = 1.0f;
    quad.uv[3][1] = 1.0f;
    basis[3] = *(vu0_v4 *)(vars + 0x250);
    vec_sub_ba(&basis[0], D_L40_00249FC0 + D_L40_00241118 * 0x460, &basis[3]);
    func_0038CF68(&basis[0], &basis[0], 1.0f);
    func_0038CE90(&basis[1], &basis[0], &up);
    func_0038CF68(&basis[1], &basis[1], 1.0f);
    func_0038CE90(&basis[2], &basis[1], &basis[0]);
    func_0038CE20(&toward_camera, &basis[0], D_L40_00246F14);
    color = (*(u32 *)(moby + 0x78) & 0xFFFFFF) | 0x40000000;
    vec_add_ab(&basis[3], &basis[3], &toward_camera);
    quad.c4C = color;
    quad.c48 = color;
    quad.c44 = color;
    quad.c40 = color;
    for (i = 0; i < 4; i++) {
        func_0038CE20(&quad.m[i], &D_L40_00246F20[i], D_L40_00246F18);
        func_0038D028(&quad.m[i], &quad.m[i], basis);
    }
    func_003D2DA0(&quad, 0, 0);
}
/* localdecomp:end func_L40_003F5880 */
