#include "common.h"

typedef int Quad_4708C8 __attribute__((mode(TI)));
typedef struct {
    Quad_4708C8 velocity;
    int color, end_color;
    short life, sheds_sparks;
    float size;
} Sub_4708C8;
typedef struct {
    u8 b0, b1, b2, b3;
    int type;
    u8 random, flags;
    short count;
    float duration;
    Quad_4708C8 position;
    Sub_4708C8 sub;
} Effect_4708C8;
extern Effect_4708C8 *func_L01_004618E0(int);
extern int func_0013D3E0(void);
extern u8 *D_L01_00221204[];
__asm__(".extern D_L01_00221204, 16");

/* localdecomp:start func_L01_004708C8 */
/* Spawns a glow (particle type 0x5B) that goes from color to end_color over life frames, flying
   with velocity under gravity; with sheds_sparks set it throws off fire puffs. color -1 for
   blend means 0x48, and texture index -1 the first entry. Returns the particle, or 0 (also when
   life is 0). */
Effect_4708C8 *func_L01_004708C8(Quad_4708C8 *pos, Quad_4708C8 *velocity, int start_color, int end_color,
                                 int life, int sheds_sparks, int texture_index, int blend, int carry,
                                 float size, float gravity_scale)
{
    Effect_4708C8 *particle;
    Sub_4708C8 *data;

    if (!life) {
        return 0;
    }
    particle = func_L01_004618E0(0x5b);
    if (particle) {
        particle->position = *pos;
        *(float *)((char *)&particle->position + 12) = (float)carry;
        particle->type = start_color;
        particle->flags = 0xa4;
        if (blend != -1) {
            particle->b3 = blend;
        } else {
            particle->b3 = 0x48;
        }
        particle->b1 = 0;
        particle->duration = size;
        particle->random = func_0013D3E0();
        if (texture_index == -1) {
            particle->b2 = D_L01_00221204[0][0];
        } else {
            particle->b2 = D_L01_00221204[0][texture_index];
        }
        particle->count = life;
        data = &particle->sub;
        data->life = life;
        data->size = size;
        data->color = start_color;
        data->end_color = end_color;
        data->sheds_sparks = sheds_sparks;
        data->velocity = *velocity;
        *(float *)((char *)&data->velocity + 12) = gravity_scale * 0.00040000001899898052f;
    }
    return particle;
}
/* localdecomp:end func_L01_004708C8 */
