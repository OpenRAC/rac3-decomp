#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_00669D48 */

typedef struct {
    s32 reserved0;
    s32 reserved4;
    struct MpNetworkState command;
} State;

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
void unit_apply_ownership_us(State *state) {
    NetOwnedUnit *entry;
    struct MpNetworkState *command;
    s32 value;
    command = &state->command;
    if (command->unk_00 != 6) {
        return;
    }
    value = command->local_count;
    entry = guber_find_unit(command->connection);
    if (entry == 0) {
        return;
    }
    if (entry->value40 < command->client) {
        entry->value3C = value;
    } else {
        if (entry->value40 != command->client) {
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
    entry->value40 = command->client;
}
/* localdecomp:end func_L39_00669D48 */
