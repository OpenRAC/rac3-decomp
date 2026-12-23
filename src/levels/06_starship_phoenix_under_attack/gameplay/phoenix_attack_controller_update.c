#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_06.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L06_0032DF80 */
typedef struct {
    char pad_00[0xC];
    short field_0C;
    char pad_0E;
    unsigned char field_0F;
    int progress_index;
    float timer;
    unsigned char sound_ready;
} PhoenixAttackControllerPvars;

typedef struct {
    char pad_00[0x20];
    unsigned char mode;
    char pad_21[0x47];
    PhoenixAttackControllerPvars *state;
} PhoenixAttackControllerMoby;

extern unsigned char story_flag_14[];
extern unsigned char D_L06_001DE7E4;
extern unsigned char D_L06_001DE7E5;
extern unsigned char D_L06_001DE7E6;
extern float D_001DCD98_sda;
extern float D_001DCD9C_sda;
extern int level_current;
extern unsigned char progress_flags[];

__asm__(".extern D_001426F4, 16");
__asm__(".extern D_001DCD98_sda, 4");
__asm__(".extern D_001DCD9C_sda, 4");

extern void phoenix_attack_armor_skill_point(void);
extern void phoenix_attack_position_voice_update(PhoenixAttackControllerMoby *);
extern void phoenix_attack_group_remove(PhoenixAttackControllerMoby *);
extern void moby_set_state(PhoenixAttackControllerMoby *, int, int);
extern void class_sounds_stop(int, PhoenixAttackControllerMoby *);
extern void moby_play_sound(int, int, PhoenixAttackControllerMoby *);
extern void objectives_refresh_all(void);
extern int game_mode_in_cutscene(void);
extern int moby_state_entered(PhoenixAttackControllerMoby *);

/* Update of a level controller moby: until its progress flag is set it runs a repeating timer
   that plays a sound once per cycle outside cutscenes. After that it removes its group of mobys.
   Also runs the hero-position voice lines every frame. */
void phoenix_attack_controller_update(PhoenixAttackControllerMoby *moby) {
    PhoenixAttackControllerPvars *pvars = moby->state;
    int mode;

    phoenix_attack_armor_skill_point();
    mode = moby->mode;
    switch (mode) {
    case 0:
        if (story_flag_14[0]) {
            moby_set_state(moby, 2, -1);
        } else {
            pvars->timer = 0;
            moby_set_state(moby, 1, -1);
        }
        pvars->sound_ready = 1;
        pvars->field_0F = 255;
        pvars->field_0C = 0;
        break;
    case 1:
        pvars->timer += D_001DCD98_sda * 1.2f;
        if (pvars->timer >= D_001DCD9C_sda + 1.0f) {
            pvars->timer -= D_001DCD9C_sda + 1.0f;
            class_sounds_stop(0, moby);
            pvars->sound_ready = mode;
        }
        if (pvars->timer > D_001DCD9C_sda && !game_mode_in_cutscene()) {
            if (pvars->sound_ready) {
                moby_play_sound(0, 0x35, moby);
                pvars->sound_ready = 0;
            }
        }
        if (progress_flags[pvars->progress_index + level_current * 16] & 0x80) {
            story_flag_14[0] = 1;
            objectives_refresh_all();
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby)) {
            phoenix_attack_group_remove(moby);
            D_L06_001DE7E4 = 0;
            D_L06_001DE7E5 = 0;
            D_L06_001DE7E6 = 0;
        }
    }
    phoenix_attack_position_voice_update(moby);
}
/* localdecomp:end func_L06_0032DF80 */
