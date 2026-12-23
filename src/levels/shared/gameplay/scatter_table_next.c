#include "common.h"
#include "names/levels/level_12.h"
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

/* localdecomp:start func_L12_003D5A20 */
extern int scatter_table_index;
extern float scatter_table[];
/* Returns the next value from a table of 44 numbers, stepping and wrapping the index; used to
   scatter the explosion particles. */
float scatter_table_next(void) {
    scatter_table_index = (scatter_table_index + 1) % 44;
    return scatter_table[scatter_table_index];
}
/* localdecomp:end func_L12_003D5A20 */
