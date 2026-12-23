#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L02_003FBE40 */
extern void anim_joint_key_unpack(char *, char *);
extern void front_mat3_from_quat(char *, void *);
/* Writes to out a rotation matrix made from the data at +0x10 of the moby's current animation
   frame (+0x58): `anim_joint_key_unpack` unpacks it and `front_mat3_from_quat` builds the matrix; probably the root
   joint's orientation. */
void moby_frame_rotation_matrix(char *moby, void *out_matrix)
{
    char buf[48];
    anim_joint_key_unpack(*(char **)(moby + 88) + 16, buf);
    front_mat3_from_quat(buf, out_matrix);
}
/* localdecomp:end func_L02_003FBE40 */
