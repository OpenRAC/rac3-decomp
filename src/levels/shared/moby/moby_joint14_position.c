#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L39_00530DE0 */

extern void moby_joint_matrix();

typedef struct {
    char pad[48];
    vu0_q q;
} MpJointMatrix;

/* Writes the world position of the moby's joint 14 to a1. */
void moby_joint14_position(int moby, vu0_q *out_pos) {
    MpJointMatrix matrix;
    moby_joint_matrix(moby, 14, &matrix);
    *out_pos = matrix.q;
}
/* localdecomp:end func_L39_00530DE0 */
