#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_0045E010 (src/levels/shared/L01_0045D248.c): other turn-rate constants (0.0034906587f, 0.29786953f) */
/* localdecomp:start func_L01_0045AD08 */
#include "vu0.h"

extern float moby_relative_yaw(void*,void*,int);
extern float angle_approach(void*,void*,int,float,float,float,float);
extern void func_00388BD0(void*,void*);
extern void func_00388EB8(void*,void*,void*);
float walker_frame_turn(char *m,char *state,vu0_v4 *input,int mode) {
 vu0_v4 v; float matrix[12] __attribute__((aligned(16)));int zero;float angle;
 v=*input;
 angle=moby_relative_yaw(m,&v,mode);
 zero=0;
 angle_approach(&zero,state+0xb4,0,angle,0.0034906587097793818f,0.0034906587097793818f,0.2978695333003998f);
 qzero(&v);
 v.z=*(float*)(state+0xb4);
 func_00388BD0(matrix,&v);
 func_00388EB8(m+0xc0,m+0xc0,matrix);
 return fabs_asm(angle)-fabs_asm(*(float*)(state+0xb4));
}
/* localdecomp:end func_L01_0045AD08 */
