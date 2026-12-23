#include "common.h"
#include "names/levels/shared.h"

typedef struct { u8 p0[0x20]; u8 b20; u8 p21[0x47]; void *w68; } M_3D5548;
typedef struct {
    void (*fn0)(void *);
} Iface;
typedef struct {
    char pad0[0x30];
    int timer;
    char pad34[0x3E - 0x34];
    unsigned char b62;
    char pad3F[0x40 - 0x3F];
    float f64;
} Vars;
typedef struct {
    char pad0[0x30];
    unsigned char b48;
    char pad31[0x32 - 0x31];
    short h50;
} Obj;

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L12_003D4B18.c, which this file was cut from */
extern void moby_set_state(Obj *, int, int);

/* localdecomp:start func_L12_003D72E8 */
extern void light_beam_init(Obj *obj, Vars *v);
extern void light_beam_draw(void);
extern void draw_callback2_add(void (*)(void), M_3D5548 *);

/* Update of a beam object: initializes it in state 0 and queues its draw callback every frame. */
void light_beam_update(M_3D5548 *moby) {
    void *pvars = moby->w68;
    if (moby->b20 == 0) {
        ((void (*)(M_3D5548 *, void *))light_beam_init)(moby, pvars);
    }
    draw_callback2_add(light_beam_draw, moby);
}
/* localdecomp:end func_L12_003D72E8 */

/* localdecomp:start func_L12_003D7330 */



extern Iface *class_vtable_get_kind0(int, int);
extern void moby_set_state(Obj *, int, int);

/* Initializes the beam object. If the timer at pvars +0x30 is positive the moby is handed to
   class 0x19E1's handler; otherwise it enters state 1. */
void light_beam_init(Obj *moby, Vars *pvars) {
    Iface *handler;

    moby->b48 = 255;
    moby->h50 = 511;
    pvars->f64 = 1.0f;
    if (pvars->timer > 0) {
        handler = class_vtable_get_kind0(6625, 108);
        pvars->timer = -1;
        pvars->b62 = 2;
        handler->fn0(moby);
    } else {
        moby_set_state(moby, 1, -1);
    }
}
/* localdecomp:end func_L12_003D7330 */
