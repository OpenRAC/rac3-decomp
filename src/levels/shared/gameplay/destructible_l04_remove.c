#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L04_003E6308 */
typedef struct {
    void (*unk_00)(void *);
    void (*unk_04)(void *);
} DestructibleRemoveHandlers;

extern DestructibleRemoveHandlers *class_vtable_get_kind0(s32, s32);
extern void moby_remove(void *);

typedef struct {
    /* 0x000 */ u8 pad_00[0x150];
    /* 0x150 */ s32 unk_150;
} DestructibleL04RemoveVars;


/* Removes a destroyed object: if pvar +0x150 is nonzero, hands it to class 0x19E1's handlers
   (the second only when b is set), otherwise deletes the moby. */
void destructible_l04_remove(struct Moby *moby, s32 mark) {
    if (((DestructibleL04RemoveVars *)moby->pvar)->unk_150 != 0) {
        DestructibleRemoveHandlers *handlers = class_vtable_get_kind0(6625, 108);
        handlers->unk_00(moby);
        if (mark) {
            handlers->unk_04(moby);
        }
    } else {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L04_003E6308 */
