#include "common.h"

/* localdecomp:start func_L40_00414C40 */
typedef int u128_00414C40 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x10];
    s16 n0;
    s16 n1;
    s16 n2;
    s16 n3;
    u8 pad18[4];
    s32 *l0;
    s32 *l1;
    s32 *l2;
    s32 *l3;
    u8 pad2C[4];
} S_00414C40;

typedef struct {
    u8 pad0[0x20];
    S_00414C40 e[1];
} H_00414C40;

extern H_00414C40 *D_L40_0024814C;
extern s32 *D_L40_0028FD80[];
extern u8 *D_L40_00248500;
extern u8 *D_L40_0024852C;
extern u8 D_L40_00242930[1];
__asm__(".extern D_L40_00247510, 4");
extern f32 D_L40_00247510;

extern void func_L40_0048FDE8(s32 **paths, s32 *counts, s32 n);
extern s32 func_L40_0048FF90(void *p, s32 a1, f32 a, f32 b);
extern void func_L40_00490080(u8 *p);
extern f32 func_0038CEA8(void *v);
extern s32 func_L40_00490E98(u128_00414C40 *a0, f32 f12, f32 f13, f32 f14);
extern s32 func_L40_00490F48(S_00414C40 *e, s32 n0, s32 *l0, s32 n1, s32 *l1, s32 n2, s32 *l2, s32 n3, s32 *l3);
extern void func_L40_004910D0(void);
extern void func_L01_004450F0(u8 *, s32, s32);

typedef struct {
    s32 path_set;
    s32 spawn_set;
    s32 zone_set;
    s32 pad;
    s32 region_sets[8];
} V_00414C40;

/* nav_network_setup_update: Moby update that builds the bots' navigation network from the map's data. In state 0 it feeds the path lists (D_L40_0028FD80) to nav_paths_init, adds a node for each listed spawn (D_L40_00248500),
 * links the nodes that see each other (nav_nodes_link_visible), adds the zones and regions the data names and then goes to state 1; in state 1 it runs the debug draw hook (func_L40_004910D0).
 * pVar +0x0, +0x4 and +0x8 are indices into the data table D_L40_0024814C.
 * @param self the setup moby.
 */
void func_L40_00414C40(u8 *moby) {
    V_00414C40 *pvar = *(V_00414C40 **)(moby + 0x68);
    s32 *paths[64];
    s32 counts[64];

    switch (moby[0x20]) {
    case 0: {
        s32 i;
        s32 n;
        moby[0x30] = 0xFF;
        n = D_L40_0024814C->e[pvar->path_set].n0;
        for (i = 0; i < n; i++) {
            paths[i] = D_L40_0028FD80[(D_L40_0024814C->e + pvar->path_set)->l0[i]] + 4;
            counts[i] = *D_L40_0028FD80[(D_L40_0024814C->e + pvar->path_set)->l0[i]];
        }
        func_L40_0048FDE8(paths, counts, n);
    }
    {
        s32 i;
        s32 n = D_L40_0024814C->e[pvar->spawn_set].n1;
        for (i = 0; i < n; i++) {
            u8 *spawn = D_L40_00248500 + D_L40_0024814C->e[pvar->spawn_set].l1[i] * 128;
            func_L40_0048FF90(spawn + 0x30, 0, *(f32 *)(spawn + 0x28), *(f32 *)(spawn + 0x28));
        }
    }
        func_L40_00490080(D_L40_00242930);
        if (pvar->zone_set >= 0) {
            s32 i;
            s32 n = D_L40_0024814C->e[pvar->zone_set].n3;
            for (i = 0; i < n; i++) {
                f32 length;
                s32 offset = D_L40_0024814C->e[pvar->zone_set].l3[i] * 128;
                length = func_0038CEA8(D_L40_0024852C + offset);
                func_L40_00490E98((u128_00414C40 *)(D_L40_0024852C + offset + 0x30), length * 0.2f, length, D_L40_00247510);
            }
        }
    {
        s32 i;
        for (i = 0; i < 8; i++) {
            if (pvar->region_sets[i] != -1) {
                S_00414C40 *region = &D_L40_0024814C->e[pvar->region_sets[i]];
                func_L40_00490F48(region, region->n0, region->l0, region->n1, region->l1, region->n2, region->l2, region->n3, region->l3);
            }
        }
    }
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        func_L40_004910D0();
        break;
    }
}
/* localdecomp:end func_L40_00414C40 */
