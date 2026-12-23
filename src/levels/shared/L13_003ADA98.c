#include "common.h"

typedef struct {
    void (*f0)(void *);
    void (*f4)(void *);
} S_3AC810;

/* localdecomp:start func_L13_003ADA98 */
extern void func_L13_003AE698(u8 *a);

/* Chooses flying (byte +0x95 = 0, when pvars +0x3AB is set) or on foot (1), clears the
   has-retreated flag at pvars +0x3AF and enters the starting state. */
void func_L13_003ADA98(u8 *moby, u8 *pvars) {
    if (pvars[939] != 0) {
        moby[149] = 0;
    } else {
        moby[149] = 1;
    }
    pvars[943] = 0;
    func_L13_003AE698(moby);
}
/* localdecomp:end func_L13_003ADA98 */
