#include "common.h"

/* localdecomp:start func_L39_0061E330 */
typedef struct S_61BBB8 S_61BBB8;

typedef struct {
    u8 pad[16];
    void (*fn)(S_61BBB8 *);
} V_61BBB8;

struct S_61BBB8 {
    u8 pad[4];
    S_61BBB8 *next;
    u8 pad2[4];
    V_61BBB8 *vt;
};

extern S_61BBB8 *D_L39_0024CEA0[];

/* Calls the per-frame function of every owned record in use, of all 8 types. */
void func_L39_0061E330(void) {
    s32 i;
    S_61BBB8 *record;
    S_61BBB8 *current;

    for (i = 0; i < 8; i++) {
        record = D_L39_0024CEA0[i];
        while (record != 0) {
            current = record;
            record = record->next;
            current->vt->fn(current);
        }
    }
}
/* localdecomp:end func_L39_0061E330 */
