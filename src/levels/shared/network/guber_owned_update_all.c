#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0061E330 */
typedef struct OwnedGuberUpdateNode OwnedGuberUpdateNode;

typedef struct {
    u8 pad[16];
    void (*fn)(OwnedGuberUpdateNode *);
} OwnedGuberUpdateVtable;

struct OwnedGuberUpdateNode {
    u8 pad[4];
    OwnedGuberUpdateNode *next;
    u8 pad2[4];
    OwnedGuberUpdateVtable *vt;
};

extern OwnedGuberUpdateNode *guber_owned_used_lists[];

/* Calls the per-frame function of every owned record in use, of all 8 types. */
void guber_owned_update_all(void) {
    s32 i;
    OwnedGuberUpdateNode *record;
    OwnedGuberUpdateNode *current;

    for (i = 0; i < 8; i++) {
        record = guber_owned_used_lists[i];
        while (record != 0) {
            current = record;
            record = record->next;
            current->vt->fn(current);
        }
    }
}
/* localdecomp:end func_L39_0061E330 */
