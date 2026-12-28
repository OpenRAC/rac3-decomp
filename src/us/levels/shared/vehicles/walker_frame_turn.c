#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `walker_frame_turn` in src/levels/shared/vehicles/walker_frame_step.c: other
 * turn-rate constants (0.0034906587f, 0.29786953f).
 */
/* localdecomp:start func_L01_0045AD08 */
#include "vu0.h"

extern float moby_relative_yaw(void*,void*,int);
extern float angle_approach(void*,void*,int,float,float,float,float);
extern void mat3_from_euler_vu0_us(void*,void*);
extern void matrix_multiply_us(void*,void*,void*);

typedef struct {
    /* 0x00 */ u8 pad_00[0xB4];
    /* 0xB4 */ float unk_B4;
} WalkerFrameTurnState;

/* Turns the moby about its up axis towards a direction with fixed turn limits, and returns how
   much of the turn is left over. */
float walker_frame_turn_us(char *m,char *state,vu0_v4 *input,int mode) {
 vu0_v4 v; float matrix[12] __attribute__((aligned(16)));int zero;float angle;
 v=*input;
 angle=moby_relative_yaw(m,&v,mode);
 zero=0;
 angle_approach(&zero,state+0xb4,0,angle,DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME,DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME,DEG_TO_RAD(1024.0f) * NTSC_FRAME_TIME);
 qzero(&v);
 v.z=((WalkerFrameTurnState *)state)->unk_B4;
 mat3_from_euler_vu0_us(matrix,&v);
 matrix_multiply_us(m+0xc0,m+0xc0,matrix);
 return fabs_asm(angle)-fabs_asm(((WalkerFrameTurnState *)state)->unk_B4);
}
/* localdecomp:end func_L01_0045AD08 */
