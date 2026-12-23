#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_00669D48 */
typedef struct {
    s32 kind;
    s32 id;
    s32 limit;
    s32 value;
} NetHeirState;

typedef struct {
    s32 reserved0;
    s32 reserved4;
    NetHeirState command;
} State_L39_00669D48;

typedef struct {
    u8 reserved0[0x30];
    u8 active;
    u8 reserved31[11];
    s32 value3C;
    s32 value40;
} NetOwnedUnit;

extern NetOwnedUnit *guber_find_unit(s32);
extern s32 net_client_index_us[];

/* For a state whose command kind is 6, looks up its entry by id and updates the entry's value and
 * limit (lowering the value on an equal limit), marking it active when the value equals
 * `net_client_index_us`[0]. */
void unit_apply_ownership_us(State_L39_00669D48 *state) {
    NetOwnedUnit *entry;
    NetHeirState *command;
    s32 value;
    command = &state->command;
    if (command->kind != 6) {
        return;
    }
    value = command->value;
    entry = guber_find_unit(command->id);
    if (entry == 0) {
        return;
    }
    if (entry->value40 < command->limit) {
        entry->value3C = value;
    } else {
        if (entry->value40 != command->limit) {
            return;
        }
        if (entry->value3C == value) {
            return;
        }
        if (entry->value3C < value) {
            return;
        }
        entry->value3C = value;
    }
    if (value == net_client_index_us[0]) {
        entry->active = 1;
    }
    entry->value40 = command->limit;
}
/* localdecomp:end func_L39_00669D48 */
