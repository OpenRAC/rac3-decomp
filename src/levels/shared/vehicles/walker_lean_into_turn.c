#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

typedef struct { u8 pad[0x10]; f32 x; f32 y; } WalkerMoby;
typedef struct {
    u8 pad[0xDC];
    f32 fDC;
    s16 hE0;
    s16 hE2;
    s16 hE4;
} MobyWalker;
typedef struct { u8 pad[16]; u8 sub[248 - 16]; f32 f; } S457;
typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L01_0045BB60 */
typedef struct { char pad[0x68]; float angle; } WalkerLeanJoint;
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
void walker_lean_into_turn(char *moby, LeanWalker *walker, float yaw)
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
    half_pi = 1.5707964f;
    turn = angle_sub(yaw, *(float *)(moby + 0xF8));
    if (half_pi < turn)
        turn = half_pi;
    else if (turn < -half_pi)
        turn = -half_pi;
    if (*(unsigned short *)(moby + 0x34) & 0x8000)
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
