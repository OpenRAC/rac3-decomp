#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_local_profile_reapply.h"

LINKER_REMNANT("asm/levels", func_L39_0059A5F8);

/* localdecomp:start func_L39_0059A638 */
/*
 * mp_local_profile_reapply: Gives the local player slot arg0 the profile that is current (index
 * `mp_current_profile_index`) by calling mp_local_profile_assign (`mp_local_profile_assign`). Called for each of
 * the 8 slots by the menu's setup (`mp_staging_start_match`).
 */
extern s32 mp_current_profile_index;
__asm__(".extern D_L39_00241444, 16");
void mp_local_profile_assign(s32, s32);

void mp_local_profile_reapply(s32 slot) {
    mp_local_profile_assign(mp_current_profile_index, slot);
}
/* localdecomp:end func_L39_0059A638 */

/* localdecomp:start func_L39_0059A660 */
/*
 * mp_local_profile_assign: Gives local player slot k the profile idx. Copies the profile record
 * `mp_player_profiles`[idx] into the shared tables of `mp_player_settings` at column k: the three control mappings
 * (a, b and c, three entries each; a is inverted for the 2nd and 3rd entries), a flag pair set
 * when the profile's +0x4F byte is 0, the +0x172 value and the +0x171 byte. Also records idx in
 * `mp_local_profile_indices`[k] and the profile's first word in `mp_assigned_profile_skin`[0]. This is where a player's
 * camera and control settings take effect for a match.
 */
typedef struct { u8 a; u8 b; u8 pad2[2]; s32 c; } MpProfileControls;
typedef struct {
    s32 first_word;
    MpProfileControls s[3];
    u8 pad1C[0x4F - 0x1C];
    u8 flag_4F;
    u8 pad50[0x171 - 0x50];
    u8 byte_171;
    s16 value_172;
    u8 pad174[0x1F0 - 0x174];
} MpProfileRecord;
typedef struct {
    u8 pad0[4];
    u8 f4;
    u8 f5;
    u8 pad6[6];
    s32 fC;
    u8 pad10[4];
    s32 b[3][4];
    s32 a[3][4];
    s32 c[3][4];
    u8 padA4[0xAE - 0xA4];
    u8 fAE[4];
} MpPlayerSettings;
extern MpProfileRecord mp_player_profiles[];
extern s32 mp_local_profile_indices[] __attribute__((section(".sdata")));
extern s32 mp_assigned_profile_skin[];
/* the $at macro store of retail: a scalar the assembler is told is large */
extern s32 mp_current_profile_index_0059A660;
__asm__(".extern D_L39_00241444_0059A660, 16");
extern MpPlayerSettings mp_player_settings;

void mp_local_profile_assign(s32 profile_index, s32 slot)
{
    MpProfileRecord *profile;
    s32 row;

    profile = &mp_player_profiles[profile_index];
    mp_local_profile_indices[slot] = profile_index;
    mp_assigned_profile_skin[0] = profile->first_word;
    mp_current_profile_index_0059A660 = profile_index;
    for (row = 0; row < 3; row++) {
        mp_player_settings.a[row][slot] = (row == 0) ? profile->s[0].a : profile->s[row].a ^ 1;
        mp_player_settings.b[row][slot] = profile->s[row].b;
        mp_player_settings.c[row][slot] = profile->s[row].c;
    }
    mp_player_settings.f5 = profile->flag_4F == 0;
    mp_player_settings.f4 = profile->flag_4F == 0;
    mp_player_settings.fC = profile->value_172;
    mp_player_settings.fAE[slot] = profile->byte_171;
}
/* localdecomp:end func_L39_0059A660 */
