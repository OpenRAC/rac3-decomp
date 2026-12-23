#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_006CC8F0 */
typedef struct { s8 enabled; s32 comparison; s32 value; } SetFilterCondition;
typedef struct { u8 pad[0x74]; SetFilterCondition filters[1]; } SetFilterSettings;
/* mp_game_settings_set_filter: (settings, option, comparison, value) Enable an option filter
 * and record its comparison and operand. */
void mp_game_settings_set_filter(SetFilterSettings *settings, s32 option, s32 comparison, s32 value) {
    settings->filters[option].enabled = 1;
    settings->filters[option].comparison = comparison;
    settings->filters[option].value = value;
}
/* localdecomp:end func_L39_006CC8F0 */

/* localdecomp:start func_L39_006CC918 */
/* mp_game_settings_clear_filter: (settings, option) Disable a filter without overwriting its
 * saved comparison or operand. */
void mp_game_settings_clear_filter(s32 settings, s32 option) {
    *(s8 *)((u8 *)(((option * 0xC) + settings)) + 0x74) = 0;
}
/* localdecomp:end func_L39_006CC918 */

/* localdecomp:start func_L39_006CC930 */
typedef struct { s32 id; s32 field; s32 mask; u8 serverFilter; } ApplyFiltersDescriptor;
typedef struct { u8 enabled; s32 comparison; s32 value; } ApplyFiltersCondition;
typedef struct { u8 pad[0x74]; ApplyFiltersCondition filters[1]; } ApplyFiltersSettings;
extern ApplyFiltersDescriptor mp_game_option_descriptors[];
extern s32 mp_game_list_remove_filter(s32, s32);
extern s32 mp_game_list_add_filter(s32, s32, s32, s32);
extern void mp_game_settings_insert_option(s32, s32, s32);
__asm__(".extern D_L39_0024D760, 16");
extern u8 *mp_lobby_context;

/* mp_game_settings_apply_filters: (settings) Remove unused server filters before installing
 * active comparisons. Return 0 on the first failure, otherwise 1. */
s32 mp_game_settings_apply_filters(void *settings) {
    ApplyFiltersSettings *options = settings;
    s32 filters = *(s32 *)(mp_lobby_context + 0x70);
    s32 success = 1;
    s32 i;
    s32 packedValue;

    for (i = 0; i < 29 && success; i++) {
        s32 id = mp_game_option_descriptors[i].id;
        if (mp_game_option_descriptors[i].serverFilter && !options->filters[id].enabled) {
            success = mp_game_list_remove_filter(filters, mp_game_option_descriptors[id].field);
        }
    }
    {
        /* Only options marked by the descriptor can be sent to the server. */
        s32 j;
        for (j = 0; j < 29 && success; j++) {
            s32 option = mp_game_option_descriptors[j].id;
            if (mp_game_option_descriptors[j].serverFilter && options->filters[option].enabled) {
                packedValue = 0;
                mp_game_settings_insert_option(option, (s32)&packedValue, options->filters[option].value);
                success = mp_game_list_add_filter(filters, mp_game_option_descriptors[j].field, options->filters[option].comparison, packedValue);
            }
        }
    }
    return success;
}
/* localdecomp:end func_L39_006CC930 */

/* localdecomp:start func_L39_006CCA88 */
typedef struct {
    u8 pad[0x20];
    u16 playerCount; u16 minPlayers; u16 maxPlayers; u16 pad26;
    s32 gameLevel; s32 skill; s32 rulesSet; s32 generic1; s32 generic2; s32 generic3;
} MatchesListing;

/* mp_game_settings_matches: (settings, listing, requiredField) Return 1 if the listing passes
 * every active comparison, otherwise 0. Field 5 can also require a particular nonzero value. */
s32 mp_game_settings_matches(ApplyFiltersSettings *settings, MatchesListing *listing, s32 requiredField) {
    s32 matches = 1;
    s32 i;

    for (i = 0; i < 29 && matches; i++) {
        ApplyFiltersDescriptor *descriptor = &mp_game_option_descriptors[i];
        ApplyFiltersCondition *filter = &settings->filters[descriptor->id];
        s32 checkRequired = 0;
        if (filter->enabled) {
            s32 value = 0;
            s32 shift;
            s32 bit;
            s32 mask;
            switch (descriptor->field) {
            case 2: value = listing->minPlayers; break;
            case 3: value = listing->maxPlayers; break;
            case 4: value = listing->gameLevel; break;
            case 5: checkRequired = requiredField != 0; value = listing->skill; break;
            case 6: value = listing->rulesSet; break;
            case 7: value = listing->generic1; break;
            case 8: value = listing->generic2; break;
            case 9: value = listing->generic3; break;
            case 1: value = listing->playerCount; break;
            }
            mask = descriptor->mask;
            shift = -1;
            for (bit = 0; bit < 32; bit++) {
                if ((((long)(u32)mask >> bit) & 1) == 1) {
                    shift = bit;
                    break;
                }
            }
            if (shift >= 0) {
                value = (u32)(value & mask) >> shift;
                /* Comparison codes 0 through 5 mean <, <=, ==, >=, > and !=. */
                switch (filter->comparison) {
                case 0: matches = value < filter->value; break;
                case 1: matches = value <= filter->value; break;
                case 2: matches = value == filter->value; break;
                case 3: matches = value >= filter->value; break;
                case 4: matches = value > filter->value; break;
                case 5: matches = value != filter->value; break;
                }
                if (checkRequired && requiredField != value) {
                    matches = 0;
                }
            }
        }
    }
    return matches;
}
/* localdecomp:end func_L39_006CCA88 */

LINKER_REMNANT("asm/levels", func_L39_006CCC48);

/* localdecomp:start func_L39_006CCC58 */
/* mp_account_initialize: (account) Mark the account id invalid and clear the location and
 * pending flags. Return the account. */
void *mp_account_initialize(void *account) {
    *(s32 *)((u8 *)account + 0x28) = 0;
    (*(s32 *)account) = -1;
    *(s8 *)((u8 *)account + 0x2C) = 0;
    *(s8 *)((u8 *)account + 0x2D) = 0;
    *(s8 *)((u8 *)account + 0x2E) = 0;
    *(s8 *)((u8 *)account + 0x2F) = 0;
    *(s8 *)((u8 *)account + 0x30) = 0;
    *(s8 *)((u8 *)account + 0x31) = 0;
    return account;
}
/* localdecomp:end func_L39_006CCC58 */

/* localdecomp:start func_L39_006CCC88 */
void mp_memset(void *, s32, s32);

/* mp_account_reset: (account) Invalidate the account and clear its flags, name and cached
 * profile buffers for the next login. */
void mp_account_reset(void *account) {
    *(s32 *)((u8 *)account + 0x28) = 0;
    *(s8 *)((u8 *)account + 0x2C) = 0;
    *(s8 *)((u8 *)account + 0x2D) = 0;
    *(s8 *)((u8 *)account + 0x2E) = 0;
    *(s8 *)((u8 *)account + 0x2F) = 0;
    *(s8 *)((u8 *)account + 0x30) = 0;
    *(s8 *)((u8 *)account + 0x31) = 0;
    (*(s32 *)account) = -1;
    mp_memset(account + 0x34, 0, 0x20);
    mp_memset(account + 0x54, 0, 0xC4);
    mp_memset(account + 0x118, 0, 0x1C);
}
/* localdecomp:end func_L39_006CCC88 */
