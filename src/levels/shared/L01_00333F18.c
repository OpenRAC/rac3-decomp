#include "common.h"

typedef int s128 __attribute__((mode(TI)));
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad[148];
    u8 *(*fn)(u8 *);
} Vt00335B98;
typedef void (*Fn_335C70)(u8 *);
typedef struct {
    u8 pad[0x1E];
    u16 flags;
} Obj_003378A0;

/* localdecomp:start func_L01_00333F18 */
extern u8 *D_L01_001E001C;
extern u128_t D_L01_001D66B0;
/* Switches the controller to its pending order (state = vars +0x5C plus 5), after first passing
   through state 16 if the new orders' +0x8F asks for it. Loads the orders' settings into the
   controller and its actor, and by chance queues the previous or the new orders' voice line
   (probably). */
void func_L01_00333F18(u8 *controller)
{
    extern Vt00335B98 *func_L01_0043B568(s32, s32, s32);
    extern void func_L01_004450F0(u8 *, s32, s32);
    extern void func_L01_00334188(u8 *, u8 *);
    extern void func_L01_00456230(u8 *, s32);
    extern s32 func_00382468(s32);
    extern int func_L01_00335EC0(u8 *, int);
    u8 *vars=*(u8 **)(controller+0x68);
    u8 *orders=*(u8 **)(*(u8 **)(controller+0xB8)+0x68);
    Vt00335B98 *actor_vtable=func_L01_0043B568(*(s32 *)(vars+0x40),4,0x9C);
    u8 *actor_data=actor_vtable->fn(D_L01_001E001C+(*(s32 *)(vars+0x50)<<8));
    if(orders[0x8F]!=0 && controller[0x20]!=16 && (s8)vars[0x5C]+5!=16) {
        func_L01_004450F0(controller,16,-1);
        return;
    }
    func_L01_004450F0(controller,(s8)vars[0x5C]+5,-1);
    vars[0x5D]=vars[0x5E]=0;
    *(s8 *)(vars+0x5C)=-1;
    func_L01_00334188(orders,actor_data);
    if(orders[0x95]!=0) func_L01_00456230(controller,1);
    if(*(s32 *)(orders+0x6C)!=-1 && orders[0x99]!=0)
        *(s32 *)(actor_data+0x1CC)=*(s32 *)(orders+0x6C);
    else
        *(s32 *)(actor_data+0x1CC)=-1;
    *(s32 *)(vars+0x7C)=*(s32 *)(orders+0x7C);
    if(orders[0x98]!=0) {
        *(s32 *)(actor_data+0x244)=0;
        *(s32 *)(actor_data+0x240)=0;
        *(u128_t *)(actor_data+0x230)=D_L01_001D66B0;
    }
    if(*(s32 *)(vars+0x4C)!=-1) {
        u8 *previous_orders=*(u8 **)((*(s32 *)(vars+0x4C)<<8)+(s32)D_L01_001E001C+0x68);
        if(previous_orders[0x9A]!=0 && *(s32 *)(previous_orders+0x78)!=-1 && orders[0x1A]==0) {
            if(previous_orders[0x9B]>=100 || func_00382468(100)<previous_orders[0x9B])
                func_L01_00335EC0(controller,*(s32 *)(previous_orders+0x78));
        } else if(orders[0x9A]==0 && *(s32 *)(orders+0x78)!=-1 && orders[0x1A]==0) {
            if(orders[0x9B]>=100 || func_00382468(100)<orders[0x9B])
                func_L01_00335EC0(controller,*(s32 *)(orders+0x78));
        }
        if(previous_orders[0x90]!=0)
            ((Fn_335C70 *)actor_vtable)[0x88/4](D_L01_001E001C+(*(s32 *)(vars+0x50)<<8));
        else if(previous_orders[0x91]!=0)
            ((Fn_335C70 *)actor_vtable)[0x8C/4](D_L01_001E001C+(*(s32 *)(vars+0x50)<<8));
    }
}
/* localdecomp:end func_L01_00333F18 */
