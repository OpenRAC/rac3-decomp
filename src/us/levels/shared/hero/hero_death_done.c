#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_004EDE10 (src/levels/shared/L01_004E7338.c): 750 -> 900; 1500 -> 1800; 13 -> 16 */
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 pad21[0x64 - 0x21];
    void (*fn64)(void);
} S_4E8698o;
extern u8 hero_us[];
extern u8 hero_us[];
extern u8 hero_us[];
extern u8 hero_us[];
extern u8 hero_us[];
extern u8 hero_us[];
extern u8 hero_us[];
extern u8 hero_us[];
extern u8 hero_us[];
extern u8 hero_us[];
extern u8 hero_us[];
extern u8 hero_us[];
extern u8 hero_us[];
extern u8 player_bolts_us[];
extern s32 D_L01_001DFBC0_004EA040;
extern void func_003C2880(S_4E8698o *a0);
extern u8 hero_us[];
extern void func_003C2880(S_4E8698o *a0);
extern u8 hero_us[];
extern u8 hero_us[];
extern u8 hero_us[];
extern u8 hero_us[];
extern u8 hero_us[];
extern s32 level_current_us;
extern void func_003C2880(S_4E8698o *a0);
extern u8 hero_us[];

/* localdecomp:start func_L01_004EA040 */
typedef struct {
    u8 pad0[0x234];
    s32 f234;
    u8 pad238[0x25C4 - 0x238];
    s32 state;
    u8 pad25C8[0x25F2 - 0x25C8];
    u8 respawn;
    u8 pad25F3[0x25F7 - 0x25F3];
    u8 area; /* 0xFF for none */
    u8 pad25F8[0x28C9 - 0x25F8];
    u8 f28C9;
    u8 pad28CA[0x28CC - 0x28CA];
    S_4E8698o *f28CC;
} HeroDeathState;
typedef struct {
    u8 pad0[0x40];
    u16 h40;
    u8 pad42[0x5A - 0x42];
    u8 b5A;
    u8 b5B;
    u8 pad5C[0x78 - 0x5C];
    u16 h78;
} Stats_4EDE10;
extern u8 hero_us[];
extern s32 level_death_counts_us[];
extern s32 hero_death_count_us;
extern s32 level_current_us;
extern s32 D_L01_001DFBC0_004EA040;        /* a sized extern with no hint: Ps2EeAs reads it with `lui` */
extern u8 progress_flags_us[][16];
extern s32 area_deaths_us[][16];
extern s32 area_death_counts_us[] __attribute__((section(".sdata"))); /* deaths per area: small data to the compiler (one `la`) */
extern u8 player_bolts_us[];
extern void help_records_clear_high_bit(void);
extern void func_0038A238(s32);
extern void hero_mesh_swap(s32 restore);
extern void func_003C2880(S_4E8698o *a0);
extern s32 challenge_mode_active(void);

/* hero_death_done: counts the death in the stats and asks the level to bring him back */
void hero_death_done_us(void) {
    s32 from;
    u8 area;

    level_death_counts_us[level_current_us]++;
    hero_death_count_us++;
    help_records_clear_high_bit();
    if (((HeroDeathState *)hero_us)->area != 0xFF) {
        if (((HeroDeathState *)hero_us)->state == 0x79 || ((HeroDeathState *)hero_us)->state == 0x7E) {
            from = 1800;
        } else {
            from = 900;
        }
        if (D_L01_001DFBC0_004EA040 >= from) {
            area = ((HeroDeathState *)hero_us)->area;
            if (!(progress_flags_us[level_current_us][area] & 0x80)) {
                area_deaths_us[level_current_us][area & 0xF]++;
            }
        }
        area_death_counts_us[((HeroDeathState *)hero_us)->area & 0xF]++;
    }
    func_0038A238(16);
    if (((HeroDeathState *)hero_us)->f234 != 0) {
        ((Stats_4EDE10 *)player_bolts_us)->h40 = ((Stats_4EDE10 *)player_bolts_us)->h78;
        hero_mesh_swap(0);
        ((HeroDeathState *)hero_us)->f28C9 = 0;
        if (((HeroDeathState *)hero_us)->f28CC != 0) {
            func_003C2880(((HeroDeathState *)hero_us)->f28CC);
            ((HeroDeathState *)hero_us)->f28CC = 0;
        }
    }
    if (challenge_mode_active() != 0) {
        ((Stats_4EDE10 *)player_bolts_us)->b5A = 0;
        ((Stats_4EDE10 *)player_bolts_us)->b5B = 0;
    }
    ((HeroDeathState *)hero_us)->respawn = 1;
}
/* localdecomp:end func_L01_004EA040 */
