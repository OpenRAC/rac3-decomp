#include "common.h"

/* localdecomp:start func_L39_00530DE0 */
typedef int Q_00530798 __attribute__((mode(TI)));

extern void func_003C2EC0();

typedef struct {
    char pad[48];
    Q_00530798 q;
} S_00530798;

/* Writes the world position of the moby's joint 14 to a1. */
void func_L39_00530DE0(int moby, Q_00530798 *out_pos) {
    S_00530798 matrix;
    func_003C2EC0(moby, 14, &matrix);
    *out_pos = matrix.q;
}
/* localdecomp:end func_L39_00530DE0 */
