#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/hero_types.h"
#include "structs/render_types.h"

extern void moby_remove_us(u8 *);

/* localdecomp:start func_L01_00300820 */
typedef struct {
    f32 unk_00, unk_04, unk_08;
    union {
        s32 w;
        f32 f;
    } c;
    u8 unk_10[0xC];
    u8 class_byte;
    u8 unk_1D[3];
    u8 *par;
    u8 unk_24, unk_25, unk_26, lower, unk_28, unk_29, unk_2A, unk_2B, lower2, unk_2D, unk_2E, unk_2F, unk_30, lower3, unk_32, unk_33;
    f32 unk_34, unk_38, unk_3C, unk_40, unk_44;
    union {
        unsigned long q;
        struct {
            s32 w48;
            s32 w4C;
        } s;
    } u;
    s32 light_slot;
    f32 red, green, blue, unk_60;
    s32 parent_index;
    u8 unk_68, unk_69, unk_6A, unk_6B;
    u16 unk_6C, unk_6E, unk_70, unk_72, unk_74, unk_76, unk_78, unk_7A;
    u8 unk_7C, unk_7D, unk_7E, unk_7F;
} E00300890;

extern u8 *moby_array_base_veldin_us;
extern struct LightSlots light_slots_us[];
extern s32 timer_tick_us(s32 *);
extern s32 timer_tick_short_us(void *);
extern s32 timer_tick_byte(void *);
extern f32 rand_range_us(f32, f32);
extern s32 sphere_frustum_classify_us(GatlingVec4 *, f32);
extern void vec_scale_us(void *, void *, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void light_remove(s32);
extern s32 light_add_floats(void *, f32, f32, f32, f32, f32);


/* Update of a light moby: after its start delay it places itself (on its parent, or offset from
   it), animates radius, red, green and blue between their limits (ramping, pausing, jumping or
   flickering as the flag bits say) and keeps a light in a light slot. The light is released while
   out of view and when the moby's lifetime ends. */
void light_moby_update_us(struct Moby *self) {
    E00300890 *b;
    s32 fl;
    s32 fl2 = 0;
    s32 fl3 = 0;
    s32 fl4 = 0;
    s32 idx;
    GatlingVec4 p;
    GatlingVec4 v;
    struct Moby *par;

    if (self == 0) {
        return;
    }
    b = self->pvar;
    fl = 0;
    if (b == 0) {
        return;
    }
    if (self->state == 0) {
        self->update_dist = 0xFF;
        self->class_byte = b->class_byte;
        *(vu0_q *)b->unk_10 = *(vu0_q *)&self->position;
        b->class_byte = self->class_byte;
        b->c.w = b->u.s.w4C;
        b->unk_74 = b->unk_6C;
        b->unk_76 = b->unk_6E;
        b->unk_78 = b->unk_70;
        b->unk_7A = b->unk_72;
        b->red = (f32)b->unk_25 / 100.0f;
        b->green = (f32)b->unk_2A / 100.0f;
        b->blue = (f32)b->unk_2F / 100.0f;
        b->unk_60 = b->unk_34;
        b->light_slot = -1;
        if (b->parent_index != -1) {
            b->par = moby_array_base_veldin_us + (b->parent_index << 8);
        }
        if (b->unk_40 < 0.0f) {
            b->unk_40 = -b->unk_40;
        }
        if (b->unk_44 < 0.0f) {
            b->unk_44 = -b->unk_44;
        }
        self->state = 1;
    }
    if (self->class_byte != 0) {
        self->class_byte--;
        return;
    }
    if (b->u.s.w48 != -1 && timer_tick_us(&b->u.s.w48)) {
        if (b->light_slot != -1) {
            light_remove(b->light_slot);
            b->light_slot = -1;
        }
        moby_remove_us((u8 *)self);
        return;
    }
    p.q = *(vu0_q *)&self->position;
    p.f[3] = b->unk_60;
    idx = sphere_frustum_classify_us(&p, 255.0f);
    if (idx != -1) {
    par = b->par;
    if (par != 0) {
        v.q = *(vu0_q *)&par->position;
    } else {
        v.q = *(vu0_q *)b->unk_10;
    }
    if (!(b->u.s.w4C & 0x800000)) {
        GatlingVec4 o;
        if (b->u.s.w4C & 0x100000) {
            if (b->u.s.w4C & 0x200000) {
                o.f[0] = rand_range_us(-b->unk_00, b->unk_00);
                o.f[1] = rand_range_us(-b->unk_04, b->unk_04);
                o.f[2] = rand_range_us(-b->unk_08, b->unk_08);
            } else {
                s32 w = b->c.w;
                GatlingVec4 *pv = &o;
                f32 r;
                b->c.w = 0;
                r = rand_range_us(b->c.f, 1.0f);
                vec_scale_us(pv, b, r);
                b->c.w = w;
            }
        } else {
            s32 w = b->c.w;
            b->c.w = 0;
            o.q = *(vu0_q *)b;
            b->c.w = w;
        }
        if ((b->u.s.w4C & 0x400000) && b->par != 0) {
            vec_rotate_by_matrix_us(&o, &o, b->par + 0xC0);
        }
        vec_add_ab(&self->position, &v, &o);
    } else {
        *(vu0_q *)&self->position = v.q;
    }

    /* channel f60 */
    if (b->unk_72 != 0) {
        if (timer_tick_short_us(&b->unk_7A)) {
            b->unk_7A = b->unk_72;
            if (b->u.s.w4C & 4) {
                b->unk_60 = b->unk_3C;
                b->u.s.w4C &= ~8U;
                fl = 1;
            }
        }
    }
    if (!(b->u.s.w4C & 0x80000)) {
        if ((b->u.q & 0x300000000UL) == 0x200000000UL) {
            b->u.s.w4C ^= 2;
        }
        if (!(b->u.s.w4C & 2)) {
            if (b->u.s.w4C & 8) {
                b->unk_60 = b->unk_60 - b->unk_44;
                if (b->unk_60 <= b->unk_3C) {
                    b->unk_60 = b->unk_3C;
                    if (b->u.s.w4C & 4) {
                        if (b->unk_72 == 0) {
                            b->u.s.w4C ^= 8;
                        }
                    }
                }
            } else {
                b->unk_60 = b->unk_60 + b->unk_40;
                if (b->unk_38 <= b->unk_60) {
                    b->unk_60 = b->unk_38;
                    if (!(b->u.s.w4C & 1)) {
                        b->u.s.w4C ^= 8;
                    } else {
                        b->u.s.w4C = (b->u.s.w4C | 2) ^ 8;
                        b->unk_7F = b->unk_6B;
                    }
                }
            }
        } else {
            if (b->unk_6B != 0 && timer_tick_byte(&b->unk_7F)) {
                b->u.s.w4C ^= 2;
            }
        }
    } else if (b->unk_72 == 0 || fl == 1) {
        b->unk_60 = rand_range_us(b->unk_3C, b->unk_38);
    }

    /* channel f54 */
    if (b->unk_6C != 0) {
        if (timer_tick_short_us(&b->unk_74)) {
            f32 lower = b->lower;
            b->unk_74 = b->unk_6C;
            b->red = lower;
            b->u.s.w4C &= ~0x80U;
        }
    }
    if (!(b->u.s.w4C & 0x10000)) {
        if ((b->u.q & 0x3000000000UL) == 0x2000000000UL) {
            b->u.s.w4C ^= 0x20;
        }
        if (!(b->u.s.w4C & 0x20)) {
            if (b->u.s.w4C & 0x80) {
                b->red = b->red - ((f32)b->unk_29 / 100.0f);
                if (b->red <= (f32)b->lower / 100.0f) {
                    b->red = (f32)b->lower / 100.0f;
                    if (b->u.s.w4C & 0x40) {
                        if (b->unk_6C == 0) {
                            b->u.s.w4C ^= 0x80;
                        }
                    }
                }
            } else {
                b->red = b->red + ((f32)b->unk_28 / 100.0f);
                if ((f32)b->unk_26 / 100.0f <= b->red) {
                    b->red = (f32)b->unk_26 / 100.0f;
                    if (!(b->u.s.w4C & 0x10)) {
                        b->u.s.w4C ^= 0x80;
                    } else {
                        b->unk_7C = b->unk_68;
                        b->u.s.w4C = (b->u.s.w4C | 0x20) ^ 0x80;
                    }
                }
            }
        } else {
            if (b->unk_68 != 0 && timer_tick_byte(&b->unk_7C)) {
                b->u.s.w4C ^= 0x20;
            }
        }
    } else if (b->unk_6C == 0 || fl2 == 1) {
        b->red = rand_range_us((f32)b->lower / 100.0f, (f32)b->unk_26 / 100.0f);
    }

    /* channel f58 */
    if (b->unk_6E != 0) {
        if (timer_tick_short_us(&b->unk_76)) {
            f32 lower = b->lower2;
            b->unk_76 = b->unk_6E;
            b->green = lower;
            b->u.s.w4C &= ~0x800U;
        }
    }
    if (!(b->u.s.w4C & 0x20000)) {
        if ((b->u.q & 0x30000000000UL) == 0x20000000000UL) {
            b->u.s.w4C ^= 0x200;
        }
        if (!(b->u.s.w4C & 0x200)) {
            if (b->u.s.w4C & 0x800) {
                b->green = b->green - ((f32)b->unk_2E / 100.0f);
                if (b->green <= (f32)b->lower2 / 100.0f) {
                    b->green = (f32)b->lower2 / 100.0f;
                    if (b->u.s.w4C & 0x400) {
                        if (b->unk_6E == 0) {
                            b->u.s.w4C ^= 0x800;
                        }
                    }
                }
            } else {
                b->green = b->green + ((f32)b->unk_2D / 100.0f);
                if ((f32)b->unk_2B / 100.0f <= b->green) {
                    b->green = (f32)b->unk_2B / 100.0f;
                    if (!(b->u.s.w4C & 0x100)) {
                        b->u.s.w4C ^= 0x800;
                    } else {
                        b->unk_7D = b->unk_69;
                        b->u.s.w4C = (b->u.s.w4C | 0x200) ^ 0x800;
                    }
                }
            }
        } else {
            if (b->unk_69 != 0 && timer_tick_byte(&b->unk_7D)) {
                b->u.s.w4C ^= 0x200;
            }
        }
    } else if (b->unk_6E == 0 || fl3 == 1) {
        b->green = rand_range_us((f32)b->lower2 / 100.0f, (f32)b->unk_2B / 100.0f);
    }

    /* channel f5C */
    if (b->unk_70 != 0) {
        if (timer_tick_short_us(&b->unk_78)) {
            f32 lower = b->lower3;
            b->unk_78 = b->unk_70;
            b->blue = lower;
            b->u.s.w4C &= ~0x8000U;
        }
    }
    if (!(b->u.s.w4C & 0x40000)) {
        if ((b->u.q & 0x300000000000UL) == 0x200000000000UL) {
            b->u.s.w4C ^= 0x2000;
        }
        if (!(b->u.s.w4C & 0x2000)) {
            if (b->u.s.w4C & 0x8000) {
                b->blue = b->blue - ((f32)b->unk_33 / 100.0f);
                if (b->blue <= (f32)b->lower3 / 100.0f) {
                    b->blue = (f32)b->lower3 / 100.0f;
                    if (b->u.s.w4C & 0x4000) {
                        if (b->unk_70 == 0) {
                            b->u.s.w4C ^= 0x8000;
                        }
                    }
                }
            } else {
                b->blue = b->blue + ((f32)b->unk_32 / 100.0f);
                if ((f32)b->unk_30 / 100.0f <= b->blue) {
                    b->blue = (f32)b->unk_30 / 100.0f;
                    if (!(b->u.s.w4C & 0x1000)) {
                        b->u.s.w4C ^= 0x8000;
                    } else {
                        b->unk_7E = b->unk_6A;
                        b->u.s.w4C = (b->u.s.w4C | 0x2000) ^ 0x8000;
                    }
                }
            }
        } else {
            if (b->unk_6A != 0 && timer_tick_byte(&b->unk_7E)) {
                b->u.s.w4C ^= 0x2000;
            }
        }
    } else if (b->unk_70 == 0 || fl4 == 1) {
        b->blue = rand_range_us((f32)b->lower3 / 100.0f, (f32)b->unk_30 / 100.0f);
    }

    if (b->light_slot == -1) {
        b->light_slot = light_add_floats(&self->position, b->unk_60 * 0.8f, (f32)b->unk_24 / 100.0f, b->red, b->green, b->blue);
    } else {
        struct LightSlots *t = &light_slots_us[b->light_slot];
        *(vu0_q *)&t->pos = *(vu0_q *)&self->position;
        t->w = b->unk_60 * 0.8f;
        t->red = b->red;
        t->green = b->green;
        t->blue = b->blue;
        *(f32 *)&t->x = (f32)b->unk_24 / 100.0f;
    }
    } else if (b->light_slot != -1) {
        light_remove(b->light_slot);
        b->light_slot = -1;
    }
}
/* localdecomp:end func_L01_00300820 */
