#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/hero_types.h"
#include "structs/globals_gameplay.h"

extern struct Hero hero_us;
extern struct PlayerBolts player_bolts_us[];
extern s32 D_L01_001DFBC0_004EA040;
extern void moby_remove_us(HeroWalkTurnView *a0);
extern s32 level_current_us;

/* localdecomp:start func_L01_004EA040 */
extern s32 level_death_counts_us[];
extern s32 hero_death_count_us;
extern s32 D_L01_001DFBC0_004EA040;        /* a sized extern with no hint: Ps2EeAs reads it with `lui` */
extern u8 progress_flags_us[][16];
extern s32 area_deaths_us[][16];
extern s32 area_death_counts_us[] __attribute__((section(".sdata"))); /* deaths per area: small data to the compiler (one `la`) */
extern void help_records_clear_high_bit(void);
extern void fade_to_black_us(s32);
extern void hero_mesh_swap(s32 restore);
extern s32 challenge_mode_active(void);

/* Counts the death in the stats and asks the level to bring him back. */
void hero_death_done_us(void) {
    s32 from;
    u8 area;

    level_death_counts_us[level_current_us]++;
    hero_death_count_us++;
    help_records_clear_high_bit();
    if (hero_us.area != 0xFF) {
        if (hero_us.state == 0x79 || hero_us.state == 0x7E) {
            from = 1800;
        } else {
            from = 900;
        }
        if (D_L01_001DFBC0_004EA040 >= from) {
            area = hero_us.area;
            if (!(progress_flags_us[level_current_us][area] & 0x80)) {
                area_deaths_us[level_current_us][area & 0xF]++;
            }
        }
        area_death_counts_us[hero_us.area & 0xF]++;
    }
    fade_to_black_us(16);
    if (hero_us.giant_clank != 0) {
        player_bolts_us->worn_armor = player_bolts_us->kept_armor;
        hero_mesh_swap(0);
        hero_us.unk_28C9 = 0;
        if (hero_us.unk_28CC != 0) {
            moby_remove_us((HeroWalkTurnView *)hero_us.unk_28CC);
            hero_us.unk_28CC = 0;
        }
    }
    if (challenge_mode_active() != 0) {
        player_bolts_us->unk_5A = 0;
        player_bolts_us->unk_5B = 0;
    }
    hero_us.fall_fade_pending = 1;
}
/* localdecomp:end func_L01_004EA040 */
