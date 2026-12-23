#include "common.h"
#include "names/us/levels/level_06.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L06_0032DF80 (src/levels/06_starship_phoenix_under_attack/L06_0032DF80.c) */
/* localdecomp:start func_L06_0032D7B8 */
typedef struct {
    char pad_00[0xC];
    short field_0C;
    char pad_0E;
    unsigned char field_0F;
    int index;
    float time;
    unsigned char active;
} PhoenixAttackControllerPvars;

typedef struct {
    char pad_00[0x20];
    unsigned char mode;
    char pad_21[0x47];
    PhoenixAttackControllerPvars *state;
} PhoenixAttackControllerMoby;

extern unsigned char story_flag_14_us[];
extern unsigned char D_L06_001DE7E4_0032D7B8;
extern unsigned char D_L06_001DE7E5_0032D7B8;
extern unsigned char D_L06_001DE7E6_0032D7B8;
extern float D_001DCDD8_sda;
extern float D_001DCDDC_sda;
extern int level_current_us;
extern unsigned char progress_flags_us[];

__asm__(".extern D_001426F4, 16");
__asm__(".extern D_001DCDD8_sda, 4");
__asm__(".extern D_001DCDDC_sda, 4");

extern void phoenix_attack_armor_skill_point(void);
extern void phoenix_attack_position_voice_update(PhoenixAttackControllerMoby *);
extern void phoenix_attack_group_remove(PhoenixAttackControllerMoby *);
extern void moby_set_state(PhoenixAttackControllerMoby *, int, int);
extern void class_sounds_stop(int, PhoenixAttackControllerMoby *);
extern void func_0039FE80(int, int, PhoenixAttackControllerMoby *);
extern void func_00399F90(void);
extern int game_mode_in_cutscene(void);
extern int moby_state_entered(PhoenixAttackControllerMoby *);

/* Steps a switch-like moby: in state 0 picks state 1 or 2 from a global flag, in state 1 counts a
 * timer, plays sound 0x35 and goes to state 2 when its level flag is set, in state 2 waits for the
 * animation to end and resets. */
void phoenix_attack_controller_update_us(PhoenixAttackControllerMoby *o) {
    PhoenixAttackControllerPvars *s = o->state;
    int mode;

    phoenix_attack_armor_skill_point();
    mode = o->mode;
    switch (mode) {
    case 0:
        if (story_flag_14_us[0]) {
            moby_set_state(o, 2, -1);
        } else {
            s->time = 0;
            moby_set_state(o, 1, -1);
        }
        s->active = 1;
        s->field_0F = 255;
        s->field_0C = 0;
        break;
    case 1:
        s->time += D_001DCDD8_sda;
        if (s->time >= D_001DCDDC_sda + 1.0f) {
            s->time -= D_001DCDDC_sda + 1.0f;
            class_sounds_stop(0, o);
            s->active = mode;
        }
        if (s->time > D_001DCDDC_sda && !game_mode_in_cutscene()) {
            if (s->active) {
                func_0039FE80(0, 0x35, o);
                s->active = 0;
            }
        }
        if (progress_flags_us[s->index + level_current_us * 16] & 0x80) {
            story_flag_14_us[0] = 1;
            func_00399F90();
            moby_set_state(o, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(o)) {
            phoenix_attack_group_remove(o);
            D_L06_001DE7E4_0032D7B8 = 0;
            D_L06_001DE7E5_0032D7B8 = 0;
            D_L06_001DE7E6_0032D7B8 = 0;
        }
    }
    phoenix_attack_position_voice_update(o);
}
/* localdecomp:end func_L06_0032D7B8 */
