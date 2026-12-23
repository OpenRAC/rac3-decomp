#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"

typedef struct { float f[4]; } BurstVector __attribute__((aligned(16)));
typedef struct { int values[6]; } BurstPalette;
typedef struct {
    float offset[4];
    unsigned char colors[16];
    float radius[3], intensity, falloff;
    int value34, value38;
    unsigned char options[4];
    unsigned short timers[4];
    unsigned char flags48, flags49;
} BurstFlashTemplate;

/* localdecomp:start func_L13_0042C630 */
#include "vu0.h"

extern BurstPalette fireball_burst_first_colours[], fireball_burst_second_colours[];
extern BurstFlashTemplate fireball_burst_light_template[] __attribute__((aligned(16)));
extern void func_00282C88(void *);
extern float rand_range(float, float);
extern int rand_below(int);
extern int colour_swap_channels(unsigned int, int);
extern int rand_int(int, int);
extern char *particle_spawn_fireball(void *, void *, int, int, float, int, int, int, int, float);
extern void swap_color_channel_words(int *, int *, int *, int);
extern char *explosion_dome_spawn(char *, char *, char *, float, int,
                          unsigned char, unsigned char, unsigned char, unsigned char);
extern char *light_moby_spawn(char *, void *, int, void *);

/* Explosion effect at position: three fireballs in random orange shades, two explosion domes
   when a parent is given, and a flash of light when flash is non-zero (its radius, or 13 if
   negative). */
void explosion_l13_fireball_burst(char *parent, char *position, float scale, float flash)
{
    BurstVector zero_velocity;
    BurstPalette inner_palette, outer_palette;
    int rgb[3];
    int i;
    float speed, size, glow;
    qzero(&zero_velocity);
    for (i = 2; i >= 0; i--) {
        int inner_color, outer_color, life, fade_life;
        speed = rand_range(8.0f, 10.0f) * 0.020000001f;
        size = scale * 500000.0f;
        inner_palette = fireball_burst_first_colours[0];
        outer_palette = fireball_burst_second_colours[0];
        inner_color = colour_swap_channels(inner_palette.values[rand_below(6)], 1);
        outer_color = colour_swap_channels(outer_palette.values[rand_below(6)], 1);
        life = rand_int(12, 17);
        fade_life = rand_int(21, 25);
        particle_spawn_fireball(position, &zero_velocity, inner_color, outer_color,
                      size, life, fade_life, 0, 0, speed * scale);
    }
    if (parent) {
        rgb[0] = 127; rgb[1] = 64; rgb[2] = 0;
        swap_color_channel_words(rgb, rgb + 1, rgb + 2, 1);
        glow = scale * 4.0f;
        explosion_dome_spawn(parent, position, (char *)&zero_velocity, glow, 17,
                      *(unsigned char *)&rgb[0], *(unsigned char *)&rgb[1],
                      *(unsigned char *)&rgb[2], 48);
        rgb[0] = 96; rgb[1] = 32; rgb[2] = 0;
        swap_color_channel_words(rgb, rgb + 1, rgb + 2, 1);
        glow = scale * 3.0f;
        explosion_dome_spawn(parent, position, (char *)&zero_velocity, glow, 24,
                      *(unsigned char *)&rgb[0], *(unsigned char *)&rgb[1],
                      *(unsigned char *)&rgb[2], 32);
    }
    if (flash != 0.0f) {
        if (flash > 0.0f) {
            fireball_burst_light_template[0].radius[1] = flash;
            fireball_burst_light_template[0].radius[2] = flash;
            fireball_burst_light_template[0].radius[0] = flash;
        } else {
            fireball_burst_light_template[0].radius[1] = 13.0f;
            fireball_burst_light_template[0].radius[2] = 13.0f;
            fireball_burst_light_template[0].radius[0] = 13.0f;
        }
        light_moby_spawn((char *)fireball_burst_light_template, position, 0, 0);
    }
}
/* localdecomp:end func_L13_0042C630 */
