#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef int s128 __attribute__((mode(TI)));

/* declared by functions of L01_003002A8.c, which this file was cut from */
extern u8 *moby_spawn(s32, s32);
extern f32 rand_angle(void);
extern void moby_update_bounds(u8 *);
extern void moby_set_colour(u8 *, s32, s32, s32);
extern void moby_remove(u8 *);

/* localdecomp:start func_L01_00300890 */
typedef struct {
    f32 f0, f4, f8;
    union {
        s32 w;
        f32 f;
    } c;
    u8 p10[0xC];
    u8 start_delay;
    u8 p1D[3];
    u8 *parent;
    u8 b24, b25, b26, b27, b28, b29, b2A, b2B, b2C, b2D, b2E, b2F, b30, b31, b32, b33;
    f32 start_radius, max_radius, min_radius, radius_rise, radius_fall;
    union {
        unsigned long q;
        struct {
            s32 w48;
            s32 w4C;
        } s;
    } u;
    s32 light_slot;
    f32 red, green, blue, radius;
    s32 parent_index;
    u8 red_pause, green_pause, blue_pause, radius_pause;
    u16 red_period, green_period, blue_period, radius_period, red_timer, green_timer, blue_timer, radius_timer;
    u8 red_pause_timer, green_pause_timer, blue_pause_timer, radius_pause_timer;
} E00300890;
typedef struct {
    u8 p00[0x20];
    u8 state;
    u8 p21[0xF];
    u8 b30;
    u8 p31[0x37];
    E00300890 *pvars;
    u8 p6C[0x50];
    u8 bBC;
} LightMoby;
typedef struct {
    f32 red, green, blue, fC;
    u8 p10[0xC];
    f32 radius;
} PointLight;

extern u8 *moby_array;
extern PointLight light_slots[];
extern s32 timer_tick(s32 *);
extern s32 timer_tick_short(void *);
extern s32 fast_subtract_rotations_cf(void *);
extern f32 rand_range(f32, f32);
extern s32 sphere_frustum_classify(Vec4 *, f32);
extern void vec_scale(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void light_remove(s32);
extern s32 light_add_floats(void *, f32, f32, f32, f32, f32);

/* Update of a light moby: after its start delay it places itself (on its parent, or offset from
   it), animates radius, red, green and blue between their limits (ramping, pausing, jumping or
   flickering as the flag bits say) and keeps a light in a light slot. The light is released
   while out of view and when the moby's lifetime ends. */
void light_moby_update(LightMoby *self) {
    E00300890 *pvars;
    s32 radius_jumped;
    s32 red_jumped = 0;
    s32 green_jumped = 0;
    s32 blue_jumped = 0;
    s32 visibility;
    Vec4 sphere;
    Vec4 base_position;
    u8 *parent;

    if (self == 0) {
        return;
    }
    pvars = self->pvars;
    radius_jumped = 0;
    if (pvars == 0) {
        return;
    }
    if (self->state == 0) {
        self->b30 = 0xFF;
        self->bBC = pvars->start_delay;
        *(s128 *)((u8 *)pvars + 0x10) = *(s128 *)((u8 *)self + 0x10);
        pvars->start_delay = self->bBC;
        pvars->c.w = pvars->u.s.w4C;
        pvars->red_timer = pvars->red_period;
        pvars->green_timer = pvars->green_period;
        pvars->blue_timer = pvars->blue_period;
        pvars->radius_timer = pvars->radius_period;
        pvars->red = (f32)pvars->b25 / 100.0f;
        pvars->green = (f32)pvars->b2A / 100.0f;
        pvars->blue = (f32)pvars->b2F / 100.0f;
        pvars->radius = pvars->start_radius;
        pvars->light_slot = -1;
        if (pvars->parent_index != -1) {
            pvars->parent = moby_array + (pvars->parent_index << 8);
        }
        if (pvars->radius_rise < 0.0f) {
            pvars->radius_rise = -pvars->radius_rise;
        }
        if (pvars->radius_fall < 0.0f) {
            pvars->radius_fall = -pvars->radius_fall;
        }
        self->state = 1;
    }
    if (self->bBC != 0) {
        self->bBC--;
        return;
    }
    if (pvars->u.s.w48 != -1 && timer_tick(&pvars->u.s.w48)) {
        if (pvars->light_slot != -1) {
            light_remove(pvars->light_slot);
            pvars->light_slot = -1;
        }
        moby_remove((u8 *)self);
        return;
    }
    sphere.q = *(s128 *)((u8 *)self + 0x10);
    sphere.f[3] = pvars->radius;
    visibility = sphere_frustum_classify(&sphere, 255.0f);
    if (visibility != -1) {
    parent = pvars->parent;
    if (parent != 0) {
        base_position.q = *(s128 *)(parent + 0x10);
    } else {
        base_position.q = *(s128 *)((u8 *)pvars + 0x10);
    }
    if (!(pvars->u.s.w4C & 0x800000)) {
        Vec4 offset;
        if (pvars->u.s.w4C & 0x100000) {
            if (pvars->u.s.w4C & 0x200000) {
                offset.f[0] = rand_range(-pvars->f0, pvars->f0);
                offset.f[1] = rand_range(-pvars->f4, pvars->f4);
                offset.f[2] = rand_range(-pvars->f8, pvars->f8);
            } else {
                s32 w = pvars->c.w;
                Vec4 *pv = &offset;
                f32 r;
                pvars->c.w = 0;
                r = rand_range(pvars->c.f, 1.0f);
                vec_scale(pv, pvars, r);
                pvars->c.w = w;
            }
        } else {
            s32 w = pvars->c.w;
            pvars->c.w = 0;
            offset.q = *(s128 *)pvars;
            pvars->c.w = w;
        }
        if ((pvars->u.s.w4C & 0x400000) && pvars->parent != 0) {
            vec_rotate_by_matrix(&offset, &offset, pvars->parent + 0xC0);
        }
        vec_add_ab((u8 *)self + 0x10, &base_position, &offset);
    } else {
        *(s128 *)((u8 *)self + 0x10) = base_position.q;
    }

    /* channel f60 */
    /* f60 is the radius. Flag bits for it: 1 pause at the top, 2 paused, 4 restart from the
       minimum each period, 8 falling, 0x80000 flicker. */
    if (pvars->radius_period != 0) {
        if (timer_tick_short(&pvars->radius_timer)) {
            pvars->radius_timer = (pvars->radius_period * 5 + 2) / 6;
            if (pvars->u.s.w4C & 4) {
                pvars->radius = pvars->min_radius;
                pvars->u.s.w4C &= ~8U;
                radius_jumped = 1;
            }
        }
    }
    if (!(pvars->u.s.w4C & 0x80000)) {
        if ((pvars->u.q & 0x300000000UL) == 0x200000000UL) {
            pvars->u.s.w4C ^= 2;
        }
        if (!(pvars->u.s.w4C & 2)) {
            if (pvars->u.s.w4C & 8) {
                pvars->radius = pvars->radius - pvars->radius_fall * 1.2f;
                if (pvars->radius <= pvars->min_radius) {
                    pvars->radius = pvars->min_radius;
                    if (pvars->u.s.w4C & 4) {
                        if ((pvars->radius_period * 5 + 2) / 6 == 0) {
                            pvars->u.s.w4C ^= 8;
                        }
                    }
                }
            } else {
                pvars->radius = pvars->radius + pvars->radius_rise * 1.2f;
                if (pvars->max_radius <= pvars->radius) {
                    pvars->radius = pvars->max_radius;
                    if (!(pvars->u.s.w4C & 1)) {
                        pvars->u.s.w4C ^= 8;
                    } else {
                        pvars->u.s.w4C = (pvars->u.s.w4C | 2) ^ 8;
                        pvars->radius_pause_timer = (pvars->radius_pause * 5 + 2) / 6;
                    }
                }
            }
        } else {
            if (pvars->radius_pause != 0 && fast_subtract_rotations_cf(&pvars->radius_pause_timer)) {
                pvars->u.s.w4C ^= 2;
            }
        }
    } else if (pvars->radius_period == 0 || radius_jumped == 1) {
        pvars->radius = rand_range(pvars->min_radius, pvars->max_radius);
    }

    /* channel f54 */
    /* f54, f58 and f5C are red, green and blue; their four flag bits start at 0x10, 0x100 and
       0x1000. */
    if (pvars->red_period != 0) {
        if (timer_tick_short(&pvars->red_timer)) {
            pvars->red = (f32)pvars->b27;
            pvars->u.s.w4C &= ~0x80U;
            pvars->red_timer = (pvars->red_period * 5 + 2) / 6;
        }
    }
    if (!(pvars->u.s.w4C & 0x10000)) {
        if ((pvars->u.q & 0x3000000000UL) == 0x2000000000UL) {
            pvars->u.s.w4C ^= 0x20;
        }
        if (!(pvars->u.s.w4C & 0x20)) {
            if (pvars->u.s.w4C & 0x80) {
                pvars->red = pvars->red - ((f32)pvars->b29 / 100.0f) * 1.2f;
                if (pvars->red <= (f32)pvars->b27 / 100.0f) {
                    pvars->red = (f32)pvars->b27 / 100.0f;
                    if (pvars->u.s.w4C & 0x40) {
                        if (pvars->red_period == 0) {
                            pvars->u.s.w4C ^= 0x80;
                        }
                    }
                }
            } else {
                pvars->red = pvars->red + ((f32)pvars->b28 / 100.0f) * 1.2f;
                if ((f32)pvars->b26 / 100.0f <= pvars->red) {
                    pvars->red = (f32)pvars->b26 / 100.0f;
                    if (!(pvars->u.s.w4C & 0x10)) {
                        pvars->u.s.w4C ^= 0x80;
                    } else {
                        pvars->u.s.w4C = (pvars->u.s.w4C | 0x20) ^ 0x80;
                        pvars->red_pause_timer = (pvars->red_pause * 5 + 2) / 6;
                    }
                }
            }
        } else {
            if (pvars->red_pause != 0 && fast_subtract_rotations_cf(&pvars->red_pause_timer)) {
                pvars->u.s.w4C ^= 0x20;
            }
        }
    } else if (pvars->red_period == 0 || red_jumped == 1) {
        pvars->red = rand_range((f32)pvars->b27 / 100.0f, (f32)pvars->b26 / 100.0f);
    }

    /* channel f58 */
    if (pvars->green_period != 0) {
        if (timer_tick_short(&pvars->green_timer)) {
            pvars->green = (f32)pvars->b2C;
            pvars->u.s.w4C &= ~0x800U;
            pvars->green_timer = (pvars->green_period * 5 + 2) / 6;
        }
    }
    if (!(pvars->u.s.w4C & 0x20000)) {
        if ((pvars->u.q & 0x30000000000UL) == 0x20000000000UL) {
            pvars->u.s.w4C ^= 0x200;
        }
        if (!(pvars->u.s.w4C & 0x200)) {
            if (pvars->u.s.w4C & 0x800) {
                pvars->green = pvars->green - ((f32)pvars->b2E / 100.0f) * 1.2f;
                if (pvars->green <= (f32)pvars->b2C / 100.0f) {
                    pvars->green = (f32)pvars->b2C / 100.0f;
                    if (pvars->u.s.w4C & 0x400) {
                        if (pvars->green_period == 0) {
                            pvars->u.s.w4C ^= 0x800;
                        }
                    }
                }
            } else {
                pvars->green = pvars->green + ((f32)pvars->b2D / 100.0f) * 1.2f;
                if ((f32)pvars->b2B / 100.0f <= pvars->green) {
                    pvars->green = (f32)pvars->b2B / 100.0f;
                    if (!(pvars->u.s.w4C & 0x100)) {
                        pvars->u.s.w4C ^= 0x800;
                    } else {
                        pvars->u.s.w4C = (pvars->u.s.w4C | 0x200) ^ 0x800;
                        pvars->green_pause_timer = (pvars->green_pause * 5 + 2) / 6;
                    }
                }
            }
        } else {
            if (pvars->green_pause != 0 && fast_subtract_rotations_cf(&pvars->green_pause_timer)) {
                pvars->u.s.w4C ^= 0x200;
            }
        }
    } else if (pvars->green_period == 0 || green_jumped == 1) {
        pvars->green = rand_range((f32)pvars->b2C / 100.0f, (f32)pvars->b2B / 100.0f);
    }

    /* channel f5C */
    if (pvars->blue_period != 0) {
        if (timer_tick_short(&pvars->blue_timer)) {
            pvars->blue = (f32)pvars->b31;
            pvars->u.s.w4C &= ~0x8000U;
            pvars->blue_timer = (pvars->blue_period * 5 + 2) / 6;
        }
    }
    if (!(pvars->u.s.w4C & 0x40000)) {
        if ((pvars->u.q & 0x300000000000UL) == 0x200000000000UL) {
            pvars->u.s.w4C ^= 0x2000;
        }
        if (!(pvars->u.s.w4C & 0x2000)) {
            if (pvars->u.s.w4C & 0x8000) {
                pvars->blue = pvars->blue - ((f32)pvars->b33 / 100.0f) * 1.2f;
                if (pvars->blue <= (f32)pvars->b31 / 100.0f) {
                    pvars->blue = (f32)pvars->b31 / 100.0f;
                    if (pvars->u.s.w4C & 0x4000) {
                        if (pvars->blue_period == 0) {
                            pvars->u.s.w4C ^= 0x8000;
                        }
                    }
                }
            } else {
                pvars->blue = pvars->blue + ((f32)pvars->b32 / 100.0f) * 1.2f;
                if ((f32)pvars->b30 / 100.0f <= pvars->blue) {
                    pvars->blue = (f32)pvars->b30 / 100.0f;
                    if (!(pvars->u.s.w4C & 0x1000)) {
                        pvars->u.s.w4C ^= 0x8000;
                    } else {
                        pvars->u.s.w4C = (pvars->u.s.w4C | 0x2000) ^ 0x8000;
                        pvars->blue_pause_timer = (pvars->blue_pause * 5 + 2) / 6;
                    }
                }
            }
        } else {
            if (pvars->blue_pause != 0 && fast_subtract_rotations_cf(&pvars->blue_pause_timer)) {
                pvars->u.s.w4C ^= 0x2000;
            }
        }
    } else if (pvars->blue_period == 0 || blue_jumped == 1) {
        pvars->blue = rand_range((f32)pvars->b31 / 100.0f, (f32)pvars->b30 / 100.0f);
    }

    if (pvars->light_slot == -1) {
        pvars->light_slot = light_add_floats((u8 *)self + 0x10, pvars->radius * 0.8f, (f32)pvars->b24 / 100.0f, pvars->red, pvars->green, pvars->blue);
    } else {
        PointLight *light = &light_slots[pvars->light_slot];
        *(s128 *)((u8 *)light + 0x10) = *(s128 *)((u8 *)self + 0x10);
        light->radius = pvars->radius * 0.8f;
        light->red = pvars->red;
        light->green = pvars->green;
        light->blue = pvars->blue;
        light->fC = (f32)pvars->b24 / 100.0f;
    }
    } else if (pvars->light_slot != -1) {
        light_remove(pvars->light_slot);
        pvars->light_slot = -1;
    }
}
/* localdecomp:end func_L01_00300890 */
