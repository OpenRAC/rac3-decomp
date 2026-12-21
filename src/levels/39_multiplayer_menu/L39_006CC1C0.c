#include "common.h"

typedef struct MaskShiftCreateRequest {
    u8 pad_000[0x164];
    s32 maxPlayers;
    s32 minPlayers;
    s32 gameLevel;
    s32 skill;
    s32 rulesSet;
    s32 generic1;
    s32 generic2;
    s32 generic3;
} MaskShiftCreateRequest;
typedef struct MaskShiftDescriptor {
    s32 option;
    s32 field;
    s32 mask;
    s32 serverFilter;
} MaskShiftDescriptor;

/* localdecomp:start func_L39_006CC1C0 */
extern MaskShiftDescriptor D_L39_0047F0C0[];

/* mp_game_settings_mask_shift: (row, maskOut, shiftOut) Look up an option's mask and find the
 * lowest set bit. Leave the shift at -1 for an empty mask. */
void func_L39_006CC1C0(s32 row, s32 *maskOut, s32 *shiftOut) {
    s32 i;
    s32 mask;

    i = 0;
    mask = D_L39_0047F0C0[row].mask;
    *maskOut = mask;
    *shiftOut = -1;
    if (!(mask & 1)) goto next;
    *shiftOut = 0;
    return;
    for (;;) {
next:
        i++;
        if (i >= 32) return;
        if (!(((long)(u32)D_L39_0047F0C0[row].mask >> i) & 1)) continue;
        *shiftOut = i;
        return;
    }
}
/* localdecomp:end func_L39_006CC1C0 */

/* localdecomp:start func_L39_006CC238 */
/* from rac2-decomp's func_002B0A18, renamed */
/* mp_game_settings_extract_option: (option, word) Map an option to its descriptor and call the
 * bit extractor. Callers use its result even though this definition is void. */
void func_L39_006CC238(int option, int word)
{
    extern int func_L01_004DFE80(int);
    extern void func_L39_006CC268(int, int);
    func_L39_006CC268(func_L01_004DFE80(option), word);
}
/* localdecomp:end func_L39_006CC238 */

/* localdecomp:start func_L39_006CC268 */
extern void func_L39_006CC1C0(s32 arg0, s32 *arg1, s32 *arg2);

/* from rac4-decomp's func_L00_0070C490, renamed */
/* mp_game_settings_extract_bits: (row, word) Return the selected bits of a packed game word
 * shifted down to bit zero. */
s32 func_L39_006CC268(s32 row, s32 word) {
    s32 maskAndShift[2];
    func_L39_006CC1C0(row, &maskAndShift[0], &maskAndShift[1]);
    return (word & maskAndShift[0]) >> maskAndShift[1];
}
/* localdecomp:end func_L39_006CC268 */

/* localdecomp:start func_L39_006CC2A8 */
extern s32 func_L01_004DFE80(s32);
extern s32 func_L39_006CC2E8(s32, s32, s32);

/* mp_game_settings_insert_option: (option, destination, value) Look up the descriptor and
 * forward the insertion helper's result. The helper updates the word in place. */
s32 func_L39_006CC2A8(s32 option, s32 destination, s32 value)
{
    s32 row = func_L01_004DFE80(option);
    return func_L39_006CC2E8(row, destination, value);
}
/* localdecomp:end func_L39_006CC2A8 */

/* localdecomp:start func_L39_006CC2E8 */
/* mp_game_settings_insert_bits: (row, destination, value) Clear the masked bits and insert the
 * shifted value. This matched definition has no explicit return. */
s32 func_L39_006CC2E8(s32 row, s32 destination, s32 value)
{
    s32 maskAndShift[2];
    s32 *word = (s32 *)destination;
    func_L39_006CC1C0(row, &maskAndShift[0], &maskAndShift[1]);
    *word = (*word & ~maskAndShift[0]) | (value << maskAndShift[1]);
}
/* localdecomp:end func_L39_006CC2E8 */

/* localdecomp:start func_L39_006CC340 */
/* from rac4-decomp's func_L00_0070C528, renamed */
/* mp_game_settings_set: (settings, index, value) Store one unpacked option by index. */
void func_L39_006CC340(s32 *settings, s32 index, s32 value) {
    settings += index;
    *settings = value;
}
/* localdecomp:end func_L39_006CC340 */

/* localdecomp:start func_L39_006CC350 */
/* from rac4-decomp's func_L00_0070C538, renamed */
/* mp_game_settings_get: (settings, index) Return the unpacked option at the supplied index. */
s32 func_L39_006CC350(s32 *settings, s32 index) {
    settings += index;
    return *settings;
}
/* localdecomp:end func_L39_006CC350 */

/* localdecomp:start func_L39_006CC360 */
extern s32 func_L39_006CC2E8(s32, s32, s32);
extern MaskShiftDescriptor D_L39_0047F0C0[];

/* mp_game_settings_pack: (settings, request) Pack 29 options into the game creation fields.
 * Skip field 1, which has no destination in this record. */
void func_L39_006CC360(s32 *settings, MaskShiftCreateRequest *request) {
    s32 i;
    s32 *word;
    s32 option;

    for (i = 0; i < 0x1D; i++) {
        option = D_L39_0047F0C0[i].option;
        word = 0;
        switch (D_L39_0047F0C0[i].field) {
        case 1: break;
        case 2: word = &request->minPlayers; break;
        case 3: word = &request->maxPlayers; break;
        case 4: word = &request->gameLevel; break;
        case 5: word = &request->skill; break;
        case 6: word = &request->rulesSet; break;
        case 7: word = &request->generic1; break;
        case 8: word = &request->generic2; break;
        case 9: word = &request->generic3; break;
        }
        if (word != 0) {
            func_L39_006CC2E8(i, (s32)word, *(s32 *)((u8 *)settings + (option << 2)));
        }
    }
}
/* localdecomp:end func_L39_006CC360 */

/* localdecomp:start func_L39_006CC458 */
extern MaskShiftDescriptor D_L39_0047F0C0[];

/* mp_game_settings_extract_request: (option, request) Select the corresponding creation word
 * and pass it to the option extractor. Field 1 uses zero. */
void func_L39_006CC458(int option, MaskShiftCreateRequest *request)
{
    s32 word = 0;

    switch (D_L39_0047F0C0[option].field) {
    case 1: break;
    case 2: word = request->minPlayers; break;
    case 3: word = request->maxPlayers; break;
    case 4: word = request->gameLevel; break;
    case 5: word = request->skill; break;
    case 6: word = request->rulesSet; break;
    case 7: word = request->generic1; break;
    case 8: word = request->generic2; break;
    case 9: word = request->generic3; break;
    }
    func_L39_006CC238(option, word);
}
/* localdecomp:end func_L39_006CC458 */

/* localdecomp:start func_L39_006CC4F8 */
typedef struct UnpackGameDetails {
    u8 pad_000[0x20];
    s32 minPlayers;
    s32 maxPlayers;
    s32 gameLevel;
    s32 skill;
    s32 playerCount;
    u8 pad_034[0x174 - 0x34];
    s32 rulesSet;
    s32 generic1;
    s32 generic2;
    s32 generic3;
} UnpackGameDetails;

/* mp_game_settings_unpack: (settings, record) Unpack a game details record using the descriptor
 * table. Store zero for the missing word sentinel. */
void func_L39_006CC4F8(s32 *settings, UnpackGameDetails *record) {
    s32 i;
    s32 word;
    s32 mask;
    s32 shift;
    s32 bit;
    s32 option;

    for (i = 0; i < 29; i++) {
        option = D_L39_0047F0C0[i].option;
        /* The sentinel means no packed word was selected. */
        word = 0xFFFFFF;
        switch (D_L39_0047F0C0[i].field) {
        case 2: word = record->minPlayers; break;
        case 3: word = record->maxPlayers; break;
        case 4: word = record->gameLevel; break;
        case 5: word = record->skill; break;
        case 6: word = record->rulesSet; break;
        case 7: word = record->generic1; break;
        case 8: word = record->generic2; break;
        case 9: word = record->generic3; break;
        case 1: word = record->playerCount; break;
        }
        if (word != 0xFFFFFF) {
            mask = D_L39_0047F0C0[i].mask;
            shift = -1;
            for (bit = 0; bit < 32; bit++) {
                if (((((long)(u32)D_L39_0047F0C0[i].mask) >> bit) & 1) == 1) {
                    shift = bit;
                    break;
                }
            }
            if (shift >= 0) {
                *(s32 *)((u8 *)settings + (option << 2)) = (u32)(word & mask) >> shift;
            }
        } else {
            *(s32 *)((u8 *)settings + (option << 2)) = 0;
        }
    }
}
/* localdecomp:end func_L39_006CC4F8 */

/* localdecomp:start func_L39_006CC648 */
extern MaskShiftDescriptor D_L39_0047F0C0[];

/* mp_game_settings_unpack_listing: (settings, listing) Extract options from the compact game
 * list format with three leading halfwords. */
void func_L39_006CC648(s32 *settings, u8 *listing) {
    s32 i;
    s32 bit;
    s32 shift;
    s32 mask;
    s32 option;
    s32 word;

    for (i = 0; i < 0x1D; i++) {
        option = D_L39_0047F0C0[i].option;
        word = 0xFFFFFF;
        switch (D_L39_0047F0C0[i].field) {
        case 2: word = *(u16 *)(listing + 0x22); break;
        case 3: word = *(u16 *)(listing + 0x24); break;
        case 4: word = *(s32 *)(listing + 0x28); break;
        case 5: word = *(s32 *)(listing + 0x2C); break;
        case 6: word = *(s32 *)(listing + 0x30); break;
        case 7: word = *(s32 *)(listing + 0x34); break;
        case 8: word = *(s32 *)(listing + 0x38); break;
        case 9: word = *(s32 *)(listing + 0x3C); break;
        case 1: word = *(u16 *)(listing + 0x20); break;
        }
        if (word != 0xFFFFFF) {
            mask = D_L39_0047F0C0[i].mask;
            shift = -1;
            for (bit = 0; bit < 32; bit++) {
                if (!(((long)(u32)D_L39_0047F0C0[i].mask >> bit) & 1)) continue;
                shift = bit;
                break;
            }
            if (shift >= 0) {
                *(s32 *)((u8 *)settings + (option << 2)) = (u32)(word & mask) >> shift;
            }
        } else {
            *(s32 *)((u8 *)settings + (option << 2)) = 0;
        }
    }
}
/* localdecomp:end func_L39_006CC648 */

/* localdecomp:start func_L39_006CC798 */
typedef struct {
    u8 pad0[0x18];
    s32 playerCount;
    u8 pad1C[0x15C - 0x1C];
    s32 packedFields[8];
} UnpackWordsGameRecord;
/* ge_shift: (row) Return the first set bit of the settings mask or -1 for an empty mask. */
static __inline__ s32 ge_shift(s32 row) {
    s32 bit;
    s32 result = -1;
    for (bit = 0; bit < 32; bit++) {
        if (!(((long)(u32)D_L39_0047F0C0[row].mask >> bit) & 1)) continue;
        result = bit;
        break;
    }
    return result;
}
/* mp_game_settings_unpack_words: (settings, record) Decode the format with eight consecutive
 * packed words and a separate field at offset 0x18. */
void func_L39_006CC798(s32 *settings, UnpackWordsGameRecord *record) {
    s32 i;
    s32 shift;
    s32 word;
    s32 mask;
    s32 kind;
    s32 option;

    for (i = 0; i < 29; i++) {
        kind = D_L39_0047F0C0[i].field;
        option = D_L39_0047F0C0[i].option;
        word = 0xFFFFFF;
        switch (kind) {
        case 2: word = record->packedFields[0]; break;
        case 3: word = record->packedFields[1]; break;
        case 4: word = record->packedFields[2]; break;
        case 5: word = record->packedFields[3]; break;
        case 6: word = record->packedFields[4]; break;
        case 7: word = record->packedFields[5]; break;
        case 8: word = record->packedFields[6]; break;
        case 9: word = record->packedFields[7]; break;
        case 1: word = record->playerCount; break;
        }
        if (word != 0xFFFFFF) {
            mask = D_L39_0047F0C0[i].mask;
            shift = ge_shift(i);
            if (shift >= 0) {
                *(s32 *)((s32)settings + (option << 2)) = (u32)(word & mask) >> shift;
            }
        } else {
            *(s32 *)((s32)settings + (option << 2)) = 0;
        }
    }
}
/* localdecomp:end func_L39_006CC798 */
