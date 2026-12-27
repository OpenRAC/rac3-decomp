#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"
#include "structs/globals_effects.h"
#include "structs/effects_types.h"


/* localdecomp:start func_L13_00429058 */
#include "vu0.h"

extern BurstPalette D_L13_001D7AB8_00429058[], D_L13_001D7AD0_00429058[];
extern struct FireballBurstLightTemplate fireball_burst_light_template_us[] __attribute__((aligned(16)));
extern float rand_range_us(float, float);
extern int rand_below_us(int);
extern int colour_swap_channels(unsigned int, int);
extern int rand_int_us(int, int);
extern char *particle_spawn_fireball(void *, void *, int, int, float, int, int, int, int, float);
extern void swap_color_channel_words(int *, int *, int *, int);
extern char *explosion_dome_spawn_us(char *, char *, char *, float, int,
                          unsigned char, unsigned char, unsigned char, unsigned char);
extern char *light_moby_spawn(char *, void *, int, void *);

/* Explosion effect at position: three fireballs in random orange shades, two explosion domes when
   a parent is given, and a flash of light when flash is non-zero (its radius, or 13 if negative).
   */
void explosion_l13_fireball_burst_us(char *parent, char *position, float scale, float flash)
{
    BurstVector zero;
    BurstPalette first, second;
    int rgb[3];
    int i;
    float speed, size, glow;
    qzero(&zero);
    for (i = 2; i >= 0; i--) {
        int firstColor, secondColor, life, fadeLife;
        speed = rand_range_us(8.0f, 10.0f) * 0.0166666675f;
        size = scale * 500000.0f;
        first = D_L13_001D7AB8_00429058[0];
        second = D_L13_001D7AD0_00429058[0];
        firstColor = colour_swap_channels(first.values[rand_below_us(6)], 1);
        secondColor = colour_swap_channels(second.values[rand_below_us(6)], 1);
        life = rand_int_us(15, 20);
        fadeLife = rand_int_us(25, 30);
        particle_spawn_fireball(position, &zero, firstColor, secondColor,
                      size, life, fadeLife, 0, 0, speed * scale);
    }
    if (parent) {
        rgb[0] = 127; rgb[1] = 64; rgb[2] = 0;
        swap_color_channel_words(rgb, rgb + 1, rgb + 2, 1);
        glow = scale * 4.0f;
        explosion_dome_spawn_us(parent, position, (char *)&zero, glow, 20,
                      *(unsigned char *)&rgb[0], *(unsigned char *)&rgb[1],
                      *(unsigned char *)&rgb[2], 48);
        rgb[0] = 96; rgb[1] = 32; rgb[2] = 0;
        swap_color_channel_words(rgb, rgb + 1, rgb + 2, 1);
        glow = scale * 3.0f;
        explosion_dome_spawn_us(parent, position, (char *)&zero, glow, 29,
                      *(unsigned char *)&rgb[0], *(unsigned char *)&rgb[1],
                      *(unsigned char *)&rgb[2], 32);
    }
    if (flash != 0.0f) {
        if (flash > 0.0f) {
            fireball_burst_light_template_us[0].unk_24 = flash;
            fireball_burst_light_template_us[0].unk_28 = flash;
            fireball_burst_light_template_us[0].unk_20 = flash;
        } else {
            fireball_burst_light_template_us[0].unk_24 = 13.0f;
            fireball_burst_light_template_us[0].unk_28 = 13.0f;
            fireball_burst_light_template_us[0].unk_20 = 13.0f;
        }
        light_moby_spawn((char *)fireball_burst_light_template_us, position, 0, 0);
    }
}
/* localdecomp:end func_L13_00429058 */
