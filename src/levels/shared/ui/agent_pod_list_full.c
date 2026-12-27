#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/ui_types.h"


/* localdecomp:start func_L01_0035E418 */
extern AgentPodListFullAgentPodList agent_pod_list;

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
