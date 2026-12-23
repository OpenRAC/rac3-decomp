#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005D73C8 */
typedef union {
    u8 b[8];
    u32 w[2];
    f32 f[2];
} HeroValueDecodeBuffer;

typedef struct HealthReadoutHero {
    u8 pad0[0x2476];
    u8 health_key;
    u8 pad2477[0x2528 - 0x2477];
    u8 *vehicle;
    u8 pad252C[0x2554 - 0x252C];
    u8 max_health_key;
} HealthReadoutHero;

__asm__(".extern D_L39_002435E8, 8");
__asm__(".extern D_L39_00243600, 8");
extern s32 mp_health_readout_timers[2];
extern HealthReadoutHero *mp_health_readout_heroes[2];
extern s32 *mp_local_player_count;
extern u8 hero_value_decode_table[];
extern s32 gui_context_index(void);
extern void gui_element_set_flags(s32, s32, s32);
extern void gui_element_set_size(s32, f32, f32);
extern void mp_health_readout_update(void);

/* Decodes a scrambled float: the key byte selects eight bytes from the table `hero_value_decode_table`,
   which are unmasked with the key's address. Returns 0 when the key is 0. */
static inline f32 DecF_005D73C8(u8 *key) {
    HeroValueDecodeBuffer buf;
    u32 a;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dest;

    if (*key == 0) {
        return 0.0f;
    }
    n = *key;
    k = ((u32)key - n) & 7;
    m = n + 1;
    dest = buf.b;
    for (i = 0; i < 40; i += 5) {
        *dest++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)key;
    buf.w[0] = a;
    buf.w[1] ^= a;
    return buf.f[1];
}

/* Per-frame update of the health readout: while its timer runs, sets the bar width from the
   health fraction of the hero's attached object (+0x2528, probably a vehicle) or else of the
   hero, showing the digits only in the latter case; then hides the panel. */
void mp_health_readout_frame(void) {
    s32 player;
    f32 ratio;

    player = gui_context_index();
    if (mp_health_readout_timers[player] != 0) {
        mp_health_readout_timers[player]--;
        if (mp_health_readout_heroes[player]->vehicle != 0) {
            u8 *p = mp_health_readout_heroes[player]->vehicle;
            ratio = *(f32 *)(p + 0x308) / *(f32 *)(p + 0x30C);
            gui_element_set_flags(0x90003, 1, 0);
            gui_element_set_flags(0x90004, 1, 0);
            gui_element_set_flags(0x90005, 1, 0);
        } else {
            f32 a = DecF_005D73C8(&mp_health_readout_heroes[player]->health_key) * 100.0f;
            f32 b = DecF_005D73C8(&mp_health_readout_heroes[player]->max_health_key);
            ratio = a / b / 100.0f;
            gui_element_set_flags(0x90003, 1, 1);
            gui_element_set_flags(0x90004, 1, 1);
            gui_element_set_flags(0x90005, 1, 1);
            mp_health_readout_update();
        }
        if (*mp_local_player_count == 2) {
            gui_element_set_size(0x90006, ratio * 0.28f, 0.07f);
        } else {
            gui_element_set_size(0x90006, ratio * 0.28f, 0.048f);
        }
    } else {
        gui_element_set_flags(0x90000, 1, 0);
    }
}
/* localdecomp:end func_L39_005D73C8 */
