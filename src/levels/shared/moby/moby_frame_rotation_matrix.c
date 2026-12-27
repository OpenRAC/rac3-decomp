#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L02_003FBE40 */
extern void anim_joint_key_unpack(char *, char *);
extern void front_mat3_from_quat(char *, void *);
/*
 * Writes to out a rotation matrix made from the data of the moby's current animation frame:
 * `anim_joint_key_unpack` unpacks it and `front_mat3_from_quat` builds the matrix; probably the
 * root joint's orientation.
 */
void moby_frame_rotation_matrix(struct Moby *moby, void *out_matrix)
{
    char buf[48];
    anim_joint_key_unpack((s8 *)moby->prev_keyframe + 16, buf);
    front_mat3_from_quat(buf, out_matrix);
}
/* localdecomp:end func_L02_003FBE40 */
