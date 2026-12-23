#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

typedef int s128 __attribute__((mode(TI)));
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) S_38C110v;

typedef struct {
    s32 a[12];
} AgentPodList;

extern void projectile_curve_release(int);
extern void moby_remove(void *);


/* localdecomp:start func_L01_0035E418 */
extern AgentPodList agent_pod_list;

/* Returns 1 when all 12 slots of the live agent pod list are taken, 0 otherwise. */
s32 agent_pod_list_full(void)
{
    s32 i;

    for (i = 0; i < 12; i++) {
        if (agent_pod_list.a[i] == 0) {
            return 0;
        }
    }
    return 1;
}
/* localdecomp:end func_L01_0035E418 */
