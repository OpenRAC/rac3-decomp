#include "common.h"

/* localdecomp:start func_L04_004CA0B0 */
typedef struct { u8 p0[0x38]; long d38; } O_004C61D8;
typedef struct {
    u8 p0[0x44];
    s16 h44;
    u8 p46[0x1A0 - 0x46];
    O_004C61D8 *arr[8];
} G_004C61D8;

extern G_004C61D8 D_L04_001E6B80[];
extern void func_L01_0043B260(O_004C61D8 *);

/* Applies environment lighting to the first moby of a group and copies its lights word to the
   others. */
void func_L04_004CA0B0(void) {
    G_004C61D8 *group = D_L04_001E6B80;
    O_004C61D8 *first = group->arr[0];
    s32 i;
    func_L01_0043B260(first);
    for (i = 1; i < D_L04_001E6B80[0].h44; i++) {
        group->arr[i]->d38 = first->d38;
    }
}
/* localdecomp:end func_L04_004CA0B0 */
