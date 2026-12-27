#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_network.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x74];
    /* 0x74 */ s8 unk_74;
} MpGameSettingsSetFilterSettings;


/* localdecomp:start func_L39_006CC8F0 */
typedef struct {
    /* 0x00 */ s8 enabled;
    /* 0x04 */ s32 comparison;
    /* 0x08 */ s32 value;
} SetFilterCondition;
typedef struct {
    /* 0x00 */ u8 pad[0x74];
    /* 0x74 */ SetFilterCondition filters[1];
} SetFilterSettings;
/* Enable an option filter and record its comparison and operand. */
void mp_game_settings_set_filter(SetFilterSettings *settings, s32 option, s32 comparison, s32 value) {
    settings->filters[option].enabled = 1;
    settings->filters[option].comparison = comparison;
    settings->filters[option].value = value;
}
/* localdecomp:end func_L39_006CC8F0 */

/* localdecomp:start func_L39_006CC918 */
/* Disable a filter without overwriting its saved comparison or operand. */
void mp_game_settings_clear_filter(s32 settings, s32 option) {
    ((MpGameSettingsSetFilterSettings *)((option * 0xC) + settings))->unk_74 = 0;
}
/* localdecomp:end func_L39_006CC918 */

/* localdecomp:start func_L39_006CC930 */
typedef struct {
    /* 0x00 */ u8 enabled;
    /* 0x04 */ s32 comparison;
    /* 0x08 */ s32 value;
} ApplyFiltersCondition;
typedef struct {
    /* 0x00 */ u8 pad[0x74];
    /* 0x74 */ ApplyFiltersCondition filters[1];
} ApplyFiltersSettings;
extern struct MpGameOptionDescriptors mp_game_option_descriptors[];
extern s32 mp_game_list_remove_filter(s32, s32);
extern s32 mp_game_list_add_filter(s32, s32, s32, s32);
extern void mp_game_settings_insert_option(s32, s32, s32);
__asm__(".extern D_L39_0024D760, 16");
extern struct MpNewsChatReplyMpLobbyContext *mp_lobby_context;

/*
 * Remove unused server filters before installing active comparisons. Return 0 on the first
 * failure, otherwise 1.
 */
s32 mp_game_settings_apply_filters(void *settings) {
    ApplyFiltersSettings *options = settings;
    s32 filters = (s32)(mp_lobby_context)->games;
    s32 success = 1;
    s32 i;
    s32 packedValue;

    for (i = 0; i < 29 && success; i++) {
        s32 id = mp_game_option_descriptors[i].option;
        if (mp_game_option_descriptors[i].server_filter && !options->filters[id].enabled) {
            success = mp_game_list_remove_filter(filters, mp_game_option_descriptors[id].state);
        }
    }
    {
        /* Only options marked by the descriptor can be sent to the server. */
        s32 j;
        for (j = 0; j < 29 && success; j++) {
            s32 option = mp_game_option_descriptors[j].option;
            if (mp_game_option_descriptors[j].server_filter && options->filters[option].enabled) {
                packedValue = 0;
                mp_game_settings_insert_option(option, (s32)&packedValue, options->filters[option].value);
                success = mp_game_list_add_filter(filters, mp_game_option_descriptors[j].state, options->filters[option].comparison, packedValue);
            }
        }
    }
    return success;
}
/* localdecomp:end func_L39_006CC930 */

/* localdecomp:start func_L39_006CCA88 */
typedef struct {
    /* 0x00 */ u8 pad[0x20];
    /* 0x20 */ u16 playerCount;
    /* 0x22 */ u16 minPlayers;
    /* 0x24 */ u16 maxPlayers;
    /* 0x26 */ u16 pad26;
    /* 0x28 */ s32 gameLevel;
    /* 0x2C */ s32 skill;
    /* 0x30 */ s32 rulesSet;
    /* 0x34 */ s32 generic1;
    /* 0x38 */ s32 generic2;
    /* 0x3C */ s32 generic3;
} MatchesListing;

/*
 * Return 1 if the listing passes every active comparison, otherwise 0. Field 5 can also require a
 * particular nonzero value.
 */
s32 mp_game_settings_matches(ApplyFiltersSettings *settings, MatchesListing *listing, s32 requiredField) {
    s32 matches = 1;
    s32 i;

    for (i = 0; i < 29 && matches; i++) {
        struct MpGameOptionDescriptors *descriptor = &mp_game_option_descriptors[i];
        ApplyFiltersCondition *filter = &settings->filters[descriptor->option];
        s32 checkRequired = 0;
        if (filter->enabled) {
            s32 value = 0;
            s32 shift;
            s32 bit;
            s32 mask;
            switch (descriptor->state) {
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
/* Mark the account id invalid and clear the location and pending flags. Return the account. */
struct MpAccount *mp_account_initialize(struct MpAccount *account) {
    account->unk_28 = 0;
    (account->account) = -1;
    account->unk_2C = 0;
    account->unk_2D = 0;
    account->unk_2E = 0;
    account->unk_2F = 0;
    account->unk_30 = 0;
    account->unk_31 = 0;
    return account;
}
/* localdecomp:end func_L39_006CCC58 */

/* localdecomp:start func_L39_006CCC88 */
void mp_memset(void *, s32, s32);

/*
 * Invalidate the account and clear its flags, name and cached profile buffers for the next login.
 */
void mp_account_reset(struct MpAccountResetRecord *account) {
    account->unk_28 = 0;
    account->unk_2C = 0;
    account->unk_2D = 0;
    account->unk_2E = 0;
    account->unk_2F = 0;
    account->unk_30 = 0;
    account->unk_31 = 0;
    (account->unk_00) = -1;
    mp_memset((void *)account + 0x34, 0, 0x20);
    mp_memset((void *)account + 0x54, 0, 0xC4);
    mp_memset((void *)account + 0x118, 0, 0x1C);
}
/* localdecomp:end func_L39_006CCC88 */
