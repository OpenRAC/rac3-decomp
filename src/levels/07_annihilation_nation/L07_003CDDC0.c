#include "common.h"

typedef struct {
    f32 f0;
    s32 f4;
} S_003CD938;

/* declared by functions of L07_003CC2B0.c, which this file was cut from */
void func_L07_003CD2E8(void *, s32);
extern void func_L07_003CD2E8(void *, s32);
extern void func_L07_003CD2E8(void *, int);

/* localdecomp:start func_L07_003CDDC0 */
void func_L07_003CDC48(void *);
void func_L07_003CD2E8(void *, s32);

/* When a leaping move's animation ends, taunts if a hit was landed, otherwise returns to state
   6. */
void func_L07_003CDDC0(void *moby) {
    void *vars;

    vars = *(void **)((u8 *)moby + 0x68);
    if (*(u8 *)((u8 *)moby + 0x60) & 0x2) {
        if (*(u8 *)((u8 *)vars + 0x406) != 0) {
            func_L07_003CDC48(moby);
            *(u8 *)((u8 *)vars + 0x406) = 0;
        } else {
            func_L07_003CD2E8(moby, 0x6);
        }
    }
}
/* localdecomp:end func_L07_003CDDC0 */

/* localdecomp:start func_L07_003CDE10 */
extern void func_L07_003CD2E8(void *, int);
/* When the animation ends, turns the blade trail off and returns to state 6. */
void func_L07_003CDE10(char *moby)
{
    char *vars = *(char **)(moby + 0x68);
    if (moby[0x60] & 2) {
        vars[0x407] = 0;
        func_L07_003CD2E8(moby, 6);
    }
}
/* localdecomp:end func_L07_003CDE10 */
