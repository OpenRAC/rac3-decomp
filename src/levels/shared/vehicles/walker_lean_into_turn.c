#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"


/* localdecomp:start func_L01_0045BB60 */
typedef struct {
    /* 0x00 */ char pad[0x68];
    /* 0x68 */ float angle;
} WalkerLeanJoint;
typedef struct {
    char pad0[0x38];
    unsigned int flags;                  
    char pad1[0x48 - 0x3C];
    WalkerLeanJoint *left;                 
    WalkerLeanJoint *right;                
} LeanWalker;
extern float angle_sub(float, float);
extern float angle_add(float, float);

/* from rac2-decomp's func_002B5EF8 */
/* Leans the walker's two linked angles into a turn: the yaw still to turn, limited to 90 degrees
   and shared between those present, is added to each and each is limited again. */
void walker_lean_into_turn(struct Moby *moby, LeanWalker *walker, float yaw)
{
    float half_pi, left_weight, right_weight, scale, turn;
    if (walker->left == 0 && walker->right == 0)
        return;
    if (walker->flags & 0x10)
        return;
    left_weight = 0.0f;
    if (walker->left != 0)
        left_weight = 1.0f;
    right_weight = 0.0f;
    if (walker->right != 0)
        right_weight = 1.0f;
    scale = 1.0f / (left_weight + right_weight);
    left_weight *= scale;
    right_weight *= scale;
    half_pi = DEG_TO_RAD(90.0f);
    turn = angle_sub(yaw, moby->rotation.z);
    if (half_pi < turn)
        turn = half_pi;
    else if (turn < -half_pi)
        turn = -half_pi;
    if (moby->mode_flags & 0x8000)
        turn = -turn;
    if (walker->left != 0) {
        walker->left->angle = angle_add(turn * left_weight, walker->left->angle);
        if (half_pi < walker->left->angle)
            walker->left->angle = half_pi;
        else if (walker->left->angle < -half_pi)
            walker->left->angle = -half_pi;
    }
    if (walker->right != 0) {
        walker->right->angle = angle_add(turn * right_weight, walker->right->angle);
        if (half_pi < walker->right->angle)
            walker->right->angle = half_pi;
        else if (walker->right->angle < -half_pi)
            walker->right->angle = -half_pi;
    }
}
/* localdecomp:end func_L01_0045BB60 */
