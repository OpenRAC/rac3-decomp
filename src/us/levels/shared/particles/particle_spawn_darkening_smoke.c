#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00472F58 (src/levels/shared/L01_00472C98.c). */
#include "common.h"
#include "vu0.h"


/* localdecomp:start func_L01_0046F808 */
typedef int Quad_472F58 __attribute__((mode(TI)));
typedef struct {
    Quad_472F58 velocity;          /* 0x20 */
    s32 alpha;                     /* 0x30: the alpha, kept until the colour is made */
} DarkeningSmokeDrift;
typedef struct {
    u8 type;                       /* 0x00 */
    s8 flags;                      /* 0x01 */
    u8 texture;                    /* 0x02 */
    u8 render;                     /* 0x03 */
    u32 rgba;                      /* 0x04 */
    u8 spin;                       /* 0x08 */
    u8 render2;                    /* 0x09 */
    s16 life;                      /* 0x0A */
    f32 size;                      /* 0x0C */
    Quad_472F58 position;          /* 0x10 */
    DarkeningSmokeDrift drift;            /* 0x20 */
} DarkeningSmokeParticle;
typedef struct {
    u8 pad_0[1];
    u8 level;                      /* 0x01: weapon level of the stream */
    u8 pad_2[0xEE];
} LavaSmokeWeaponRow;

extern LavaSmokeWeaponRow weapon_table_l01_us[];
extern u8 lava_gun_weapon_row_us[];
extern u8 *darkening_smoke_textures_us[];
/* a later block of the file declares it u8; the casts here read the full word */
extern u8 func_0037E208(s32, s32);
extern s32 func_0037E1D8(s32);
extern f32 func_0037E250(f32, f32);
extern s32 func_003894A0(s32, s32, f32);
extern DarkeningSmokeParticle *particle_alloc(s32 type);

/* particle_spawn_darkening_smoke: a type 0x6D particle, the Lava Gun stream's smoke: it starts
 * orange (blue-shifted at V5) and darkens, its size scale x 2.5. */
DarkeningSmokeParticle *particle_spawn_darkening_smoke_us(Quad_472F58 *position, Quad_472F58 *velocity, f32 scale, s32 render) {
    DarkeningSmokeParticle *p = particle_alloc(0x6D);
    DarkeningSmokeDrift *d;

    if (p != 0) {
        d = &p->drift;
        p->position = *position;
        p->render = render;
        p->flags = 0;
        p->render2 = 0x44;
        p->spin = func_0037E1D8(0xFF);
        p->life = (((s32 (*)(s32, s32))func_0037E208)(5, 0x32));
        d->velocity = *velocity;
        p->size = scale * 210000.0f * 2.5f;
        if ((weapon_table_l01_us + lava_gun_weapon_row_us[0])->level >= 4) {
            d->alpha = ((s32 (*)(s32, s32))func_0037E208)(0xA0, 0xC0);
            p->texture = *darkening_smoke_textures_us[0];
            p->rgba = func_003894A0(0x803030, 0x7F7F7F, func_0037E250(0.0f, 0.5f)) | (d->alpha << 24);
        } else {
            d->alpha = ((s32 (*)(s32, s32))func_0037E208)(0x40, 0x80);
            p->texture = *darkening_smoke_textures_us[0];
            p->rgba = func_003894A0(0x103080, 0, func_0037E250(0.0f, 0.5f)) | (d->alpha << 24);
        }
    }
    return p;
}
/* localdecomp:end func_L01_0046F808 */
