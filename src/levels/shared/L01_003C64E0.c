#include "common.h"

typedef struct {
    u8 pad0[257];
    u8 hide_squad;
    u8 pad102[1724 - 258];
    s32 stop;
} V3C4E78;
typedef struct {
    u8 pad0[32];
    u8 state;
    u8 pad21[104 - 33];
    V3C4E78 *pVars;
} M3C4E78;

typedef struct {
    u8 pad0[0x700];
    s32 tbl[16];
} T_003C67A0;

/* localdecomp:start func_L01_003C64E0 */
#include "vu0.h"

typedef struct {
    u8 pad0[0xCC];
    s32 cuboid;
    u8 padD0[0xE0 - 0xD0];
    s32 alt_chunk;
    u8 padE4[0x101 - 0xE4];
    u8 x101;
} V_003C64E0;
typedef struct {
    u8 pad0[0x10];
    u8 pos[0x10];
    u8 pad20[0x68 - 0x20];
    V_003C64E0 *v;
    u8 pad6C[0xC0 - 0x6C];
    u8 mtx[0x38];
    f32 xF8;
} M_003C64E0;

extern u8 D_L01_002BB340_003C64E0[][16];
extern u8 D_L01_002BB390_003C64E0[][16];
extern int D_L01_001F3F40_003C64E0[];
extern u8 *D_L01_001E0100_003C64E0;
extern f32 D_L01_001DEE28_003C64E0;
__asm__(".extern D_L01_001DEE28_003C64E0, 4");
extern f32 D_L01_001DEE40_003C64E0;
__asm__(".extern D_L01_001DEE40_003C64E0, 4");
extern void func_0038D000(void *, void *, void *);
extern void func_0038D308(void *, void *);
extern f32 func_0038DAB8(f32, f32);

/* Writes the position and yaw of passenger slot idx of the transport, from one of two offset
   tables, relative to the transport or to its set cuboid in the alternate chunk. */
void func_L01_003C64E0(M_003C64E0 *moby, s32 slot, void *position_out, f32 *yaw_out) {
    V_003C64E0 *vars = moby->v;
    if (vars->x101) {
        func_0038D000(position_out, D_L01_002BB340_003C64E0[slot], moby->mtx);
        vec_add_ab(position_out, position_out, moby->pos);
        *yaw_out = func_0038DAB8(moby->xF8, (&D_L01_001DEE28_003C64E0)[slot]);
    } else if (vars->cuboid != -1 && D_L01_001F3F40_003C64E0[0] == vars->alt_chunk) {
        u8 matrix[0x30];
        u8 *box = D_L01_001E0100_003C64E0 + vars->cuboid * 128;
        func_0038D308(matrix, box + 0x70);
        func_0038D000(position_out, D_L01_002BB390_003C64E0[slot], matrix);
        vec_add_ab(position_out, position_out, box + 0x30);
        *yaw_out = func_0038DAB8(*(f32 *)(box + 0x78), (&D_L01_001DEE40_003C64E0)[slot]);
    } else {
        func_0038D000(position_out, D_L01_002BB390_003C64E0[slot], moby->mtx);
        vec_add_ab(position_out, position_out, moby->pos);
        *yaw_out = func_0038DAB8(moby->xF8, (&D_L01_001DEE40_003C64E0)[slot]);
    }
}
/* localdecomp:end func_L01_003C64E0 */

/* localdecomp:start func_L01_003C6628 */
typedef struct {
    u8 pad0[0x6B0];
    s32 x6B0;
    u8 pad6B4[4];
    s32 x6B8;
    s32 stop;
} V_003C6628;
typedef struct {
    u8 pad0[0x68];
    V_003C6628 *v;
} M_003C6628;

/* Returns 1 when the transport's current stop is its default or alternate starting stop. */
s32 func_L01_003C6628(M_003C6628 *moby) {
    V_003C6628 *vars = moby->v;
    if (vars->stop == vars->x6B0) return 1;
    if (vars->x6B8 != -1 && vars->stop == vars->x6B8) return 1;
    return 0;
}
/* localdecomp:end func_L01_003C6628 */

/* localdecomp:start func_L01_003C6668 */
extern int D_L01_001F3F40[];
/* Returns 1 when the transport has an alternate cuboid and the current level chunk is its
   alternate chunk. */
int func_L01_003C6668(char *moby) {
    moby = *(char **)(moby + 104);
    if (*(int *)(moby + 204) == -1) {
        return 0;
    }
    return D_L01_001F3F40[0] == *(int *)(moby + 224);
}
/* localdecomp:end func_L01_003C6668 */

/* localdecomp:start func_L01_003C6698 */
extern int func_L01_003C5698(char *, char *);
/* Returns the transport's current stop, or -1 when it is at its starting stop. */
int func_L01_003C6698(char *moby)
{
    char *vars = *(char **)(moby + 104);
    int start = func_L01_003C5698(moby, vars);
    int stop = -1;
    if (*(int *)(vars + 1724) != start) {
        stop = *(int *)(vars + 1724);
    }
    return stop;
}
/* localdecomp:end func_L01_003C6698 */

/* localdecomp:start func_L01_003C66D8 */
extern int func_L01_003C5698(char *, char *);
/* Calls func_L01_003C5698, the starting-stop lookup, with the transport's pvars. */
void func_L01_003C66D8(void *moby) {
    ((void (*)(void *, s32))func_L01_003C5698)(moby, *(s32 *)((u8 *)moby + 0x68));
}
/* localdecomp:end func_L01_003C66D8 */

/* localdecomp:start func_L01_003C66F8 */
extern void func_L01_003C6EF0(s32 unused, u8 *s);
extern int func_L01_003C5698(char *, char *);


extern s32 D_L01_001DEE54;
__asm__(".extern D_L01_001DEE54, 4");
extern void func_L01_003C76A0(M3C4E78 *, V3C4E78 *, s32);
extern void func_L01_004450F0(M3C4E78 *, s32, s32);
extern void func_L01_003C5290(M3C4E78 *, V3C4E78 *);

/* Sends the transport to stop id (the starting stop if negative) and, unless it is in state 4 or
   5, resets it to arriving there with the ramp shut. */
void func_L01_003C66F8(M3C4E78 *moby, s32 stop, s32 hide_squad) {
    V3C4E78 *vars = moby->pVars;
    s32 previous_stop;

    if (stop < 0) {
        stop = ((s32 (*)(M3C4E78 *, V3C4E78 *))func_L01_003C5698)(moby, vars);
    }
    previous_stop = vars->stop;
    vars->stop = stop;
    D_L01_001DEE54 = stop;
    vars->hide_squad = hide_squad;
    func_L01_003C76A0(moby, vars, stop != previous_stop);
    if ((u32)(moby->state - 4) >= 2) {
        func_L01_004450F0(moby, 3, -1);
        ((void (*)(M3C4E78 *, V3C4E78 *))func_L01_003C6EF0)(moby, vars);
        func_L01_003C5290(moby, vars);
    }
}
/* localdecomp:end func_L01_003C66F8 */

/* localdecomp:start func_L01_003C67A0 */
extern void func_L01_003C54E8(void *, V3C4E78 *);


/* Dismisses a landed transport (state 4): it goes on to leave if the stop has a departure path,
   else it is put away at once. */
void func_L01_003C67A0(M3C4E78 *moby) {
    V3C4E78 *vars;

    if (moby->state == 4) {
        vars = moby->pVars;
        if (((T_003C67A0 *)vars)->tbl[vars->stop] != -1) {
            func_L01_004450F0(moby, 5, -1);
        } else {
            func_L01_003C54E8(moby, vars);
        }
    }
}
/* localdecomp:end func_L01_003C67A0 */

/* localdecomp:start func_L01_003C6808 */
extern s32 D_001D545C;
extern u8 D_001BBC40[];
extern void func_L01_0043B510(s32);
/* Sets the moby's own progress flag (+0xB0) if it has one that is not yet set. */
void func_L01_003C6808(u8 *moby) {
    if (moby[176] != 255) {
        if (!(D_001BBC40[moby[176] + D_001D545C * 16] & 0x80)) {
            func_L01_0043B510(moby[176]);
        }
    }
}
/* localdecomp:end func_L01_003C6808 */

/* localdecomp:start func_L01_003C6860 */
extern u8 D_001A4BE0[];
extern u8 D_001A4C60[];
extern s32 func_00382380(void *, s32, s32);

/* Returns 1 when the hero stands on one of the transport's six part mobys or is inside its
   boarding cuboid. */
s32 func_L01_003C6860(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 *parts = (s32 *)(vars + 0x40);
    s32 i = 0;
    s32 part;
    s32 cuboid;
    s32 inside;
    u8 *hero = D_001A4BE0;

    while (i < 6) {
        part = *parts;
        i++;
        if (part != 0 && *(s32 *)(hero + 0x35C) == part) {
            return 1;
        }
        parts++;
    }
    cuboid = *(s32 *)(vars + 0xCC);
    if (cuboid != -1) {
        inside = func_00382380(D_001A4C60, cuboid, 0);
        if (inside != 0) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_003C6860 */

/* localdecomp:start func_L01_003C68E8 */
#include "vu0.h"

extern f32 D_L01_001DEE00_003C68E8;
__asm__(".extern D_L01_001DEE00_003C68E8, 4");
extern u8 D_001A4C60[];
extern void func_L01_00511A40_003C68E8(void *, s32, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038D160(f32, f32);
extern void func_L01_005003D0_003C68E8(s32, s32);

/* Walks the hero off the transport to a point the given distance (plus a base) from where he
   stands, along the direction given or the transport's forward axis. Adding 1000 to the distance
   selects walk mode 2; a total of zero or less keeps him where he is. */
void func_L01_003C68E8(u8 *moby, f32 *direction, f32 distance) {
    vu0_v4 goal;
    f32 length = D_L01_001DEE00_003C68E8 + distance;
    u8 *vars = *(u8 **)(moby + 0x68);
    f32 yaw;

    if (length <= 0.0f) {
        func_L01_00511A40_003C68E8(D_001A4C60, 0, *(f32 *)(D_001A4C60 + 0x18));
        return;
    }
    if (distance > 1000.0f) {
        length -= 1000.0f;
        vars[0x100] = 2;
    } else {
        vars[0x100] = 1;
    }
    if (direction != 0) {
        func_0038CF68(&goal, direction, length);
        yaw = func_0038D160(direction[0], direction[1]);
    } else {
        func_0038CE20(&goal, moby + 0xC0, length);
        yaw = *(f32 *)(moby + 0xF8);
    }
    vec_add_ab(&goal, &goal, D_001A4C60);
    func_L01_00511A40_003C68E8(&goal, 1, yaw);
    if (*(s32 *)(D_001A4C60 + 0x2544) == 0x68) {
        func_L01_005003D0_003C68E8(0x66, 2);
    }
}
/* localdecomp:end func_L01_003C68E8 */

/* localdecomp:start func_L01_003C69F8 */
extern u8 *D_L01_001E0100_003C69F8;
extern s32 D_L01_001DF95C_003C69F8;
extern f32 D_L01_001DEC70_003C69F8;
__asm__(".extern D_L01_001DEC70_003C69F8, 4");
extern s32 D_001A71A0[];
extern f32 func_0038CF00(void *, void *);
extern void func_L01_003C5728_003C69F8(void *, void *, void *, void *);
extern void func_L01_003C5A78_003C69F8(M3C4E78 *, V3C4E78 *, s32);
extern void func_L01_003C7810_003C69F8(M3C4E78 *, V3C4E78 *, s32, s32, s32);
extern void func_L01_003C5290_003C69F8(M3C4E78 *, V3C4E78 *);
extern void func_L01_003C6EF0_003C69F8(s32 unused, u8 *s);
extern void func_L01_003EB438_003C69F8(s32, void *, void *, s32, s32, s32);
extern void func_L01_003C5CE8_003C69F8(M3C4E78 *, V3C4E78 *);
extern void func_L01_003C5DF0_003C69F8(M3C4E78 *, V3C4E78 *, s32);
extern void func_L01_0043B260_003C69F8(s32);
extern void func_L01_004450F0_003C69F8(M3C4E78 *, s32, s32);
typedef struct {
    u8 pad0[0xB0];
    s32 wB0;
    u8 padB4[0xC8 - 0xB4];
    s32 wC8;
    u8 padCC[0x6BC - 0xCC];
    s32 stop;
    u8 pad6C0[0x760 - 0x6C0];
    s32 a[4];
    s32 b[4];
    s32 c[4];
    s32 d[4];
} W_003C69F8;

/* Starts a ride away from the current stop: loads its flight chunk, moves the transport to the
   boarding cuboid if it has strayed, starts the departure path and scripted camera, seats the
   hero and enters state 8. Returns 0 if the stop has no departure path. */
s32 func_L01_003C69F8(M3C4E78 *moby) {
    V3C4E78 *vars = moby->pVars;
    W_003C69F8 *stops = (W_003C69F8 *)vars;
    u8 *box;
    u8 *camera_box;

    if (stops->d[stops->stop] == -1) {
        return 0;
    }
    func_L01_003C5A78_003C69F8(moby, vars, stops->stop);
    box = D_L01_001E0100_003C69F8 + (stops->b[stops->stop] << 7);
    if (D_L01_001DEC70_003C69F8 < func_0038CF00((u8 *)moby + 0x10, box + 0x30)) {
        func_L01_003C5728_003C69F8(moby, vars, box + 0x30, box + 0x70);
    }
    func_L01_003C7810_003C69F8(moby, vars, stops->d[stops->stop], -1, 0);
    stops->wC8 = 0;
    func_L01_003C5290_003C69F8(moby, vars);
    if (stops->wB0 != 2) {
        func_L01_003C6EF0_003C69F8((s32)moby, (u8 *)vars);
    }
    camera_box = D_L01_001E0100_003C69F8 + (stops->a[stops->stop] << 7);
    func_L01_003EB438_003C69F8(0, camera_box + 0x30, camera_box + 0x70, 4, 0, 0);
    func_L01_003C5CE8_003C69F8(moby, vars);
    func_L01_003C5DF0_003C69F8(moby, vars, 1);
    func_L01_0043B260_003C69F8(D_001A71A0[0]);
    D_L01_001DF95C_003C69F8 = 1;
    func_L01_004450F0_003C69F8(moby, 8, -1);
    return 1;
}
/* localdecomp:end func_L01_003C69F8 */

/* localdecomp:start func_L01_003C6B98 */
/* Returns 1 unless the transport is in state 8 or 9, flying away with the hero. */
s32 func_L01_003C6B98(u8 *moby) {
    u32 limit = 1;
    return limit < (u8)(moby[32] - 8);
}
/* localdecomp:end func_L01_003C6B98 */

/* localdecomp:start func_L01_003C6BB0 */
extern u8 *D_L01_001E0100_003C6BB0;
extern s32 D_L01_001DF95C_003C6BB0;
extern f32 D_L01_001DEC8C;
__asm__(".extern D_L01_001DEC8C, 4");
extern s32 D_001A71A0[];

extern void func_L01_003C5A78(M3C4E78 *, V3C4E78 *, s32);
extern void func_L01_003C7810(M3C4E78 *, V3C4E78 *, s32, s32, s32);
extern void func_L01_003EB438(s32, void *, void *, s32, s32, s32);
extern void func_L01_003C5CE8(M3C4E78 *, V3C4E78 *);
extern void func_L01_003C5DF0(M3C4E78 *, V3C4E78 *, s32);
extern void func_L01_0043B260(s32);
typedef struct {
    u8 pad0[0xC8];
    f32 fC8;
    u8 padCC[0x104 - 0xCC];
    s32 w104;
    u8 pad108[0x760 - 0x108];
    s32 a[4];
    s32 b[4];
    s32 c[4];
} W_003C6BB0;

/* Starts a ride arriving at stop idx (the starting stop if negative): loads its flight chunk,
   starts the arrival path and scripted camera, seats the hero and enters state 11. Returns 0 if
   the stop has no arrival path. */
s32 func_L01_003C6BB0(M3C4E78 *moby, s32 stop) {
    V3C4E78 *vars = moby->pVars;
    W_003C6BB0 *stops = (W_003C6BB0 *)vars;
    u8 *box;

    if (stop < 0) {
        stop = func_L01_003C5698((char *)moby, (char *)vars);
    }
    if (stops->c[stop] == -1) {
        return 0;
    }
    stops->w104 = stop;
    func_L01_003C5A78(moby, vars, stop);
    func_L01_003C7810(moby, vars, stops->c[stop], stops->b[stop], 1);
    stops->fC8 = D_L01_001DEC8C * 0.020000001f;
    func_L01_003C5290(moby, vars);
    func_L01_003C6EF0((s32)moby, (u8 *)vars);
    box = D_L01_001E0100_003C6BB0 + (stops->a[stop] << 7);
    func_L01_003EB438(0, box + 0x30, box + 0x70, 4, 0, 0);
    func_L01_003C5CE8(moby, vars);
    func_L01_003C5DF0(moby, vars, 1);
    func_L01_0043B260(D_001A71A0[0]);
    D_L01_001DF95C_003C6BB0 = 1;
    func_L01_004450F0(moby, 0xB, -1);
    return 1;
}
/* localdecomp:end func_L01_003C6BB0 */

/* localdecomp:start func_L01_003C6D00 */
/* Returns 1 unless the transport is in state 11, flying in with the hero. */
s32 func_L01_003C6D00(u8 *moby) {
    return moby[32] != 11;
}
/* localdecomp:end func_L01_003C6D00 */

/* localdecomp:start func_L01_003C6D10 */
extern void func_L01_003C55B8(void *, s32);
/* Returns nothing itself: calls func_L01_003C55B8 with the transport's pvars, the check that its
   scenery group is switched on. */
void func_L01_003C6D10(void *moby) {
    func_L01_003C55B8(moby, *(s32 *)((u8 *)moby + 0x68));
}
/* localdecomp:end func_L01_003C6D10 */

/* localdecomp:start func_L01_003C6D30 */
extern f32 D_L01_001DEC54;
__asm__(".extern D_L01_001DEC54, 4");
extern f32 D_L01_001DEC58;
__asm__(".extern D_L01_001DEC58, 4");
extern f32 D_L01_001DEC5C;
__asm__(".extern D_L01_001DEC5C, 4");
extern f32 D_L01_001DEC60;
__asm__(".extern D_L01_001DEC60, 4");
extern f32 D_L01_001DEC64;
__asm__(".extern D_L01_001DEC64, 4");
extern f32 D_L01_001DEC68;
__asm__(".extern D_L01_001DEC68, 4");
extern f32 D_L01_001DEC6C;
__asm__(".extern D_L01_001DEC6C, 4");
extern f32 func_0038D0B0(f32);
extern f32 func_0038D098(f32);

typedef struct {
    u8 pad0[0xB4];
    f32 height_phase;
    f32 xB8;
    f32 xBC;
} S_003C6D30;

/* Advances the transport's three bobbing phases and returns this frame's height offset and two
   tilt angles. */
void func_L01_003C6D30(void *moby, S_003C6D30 *vars, f32 *height_out, f32 *tilt_x_out, f32 *tilt_y_out) {
    vars->height_phase = func_0038DAB8(vars->height_phase, D_L01_001DEC58 * 0.017453292f * 0.020000001f);
    *height_out = func_0038D0B0(vars->height_phase) * D_L01_001DEC54;
    *tilt_x_out = D_L01_001DEC64 * func_0038D0B0(vars->xB8) * func_0038D0B0(vars->xBC) * 1.5f;
    *tilt_y_out = D_L01_001DEC64 * func_0038D0B0(vars->xB8) * func_0038D098(vars->xBC);
    vars->xB8 = func_0038DAB8(vars->xB8, D_L01_001DEC68 * 0.017453292f * 0.020000001f);
    vars->xBC = func_0038DAB8(vars->xBC, D_L01_001DEC6C * 0.017453292f * 0.020000001f);
    *tilt_y_out += func_0038D0B0(vars->height_phase + D_L01_001DEC5C) * D_L01_001DEC60;
}
/* localdecomp:end func_L01_003C6D30 */

/* localdecomp:start func_L01_003C6E78 */
/* Starts lowering the ramp if it is shut or closing. */
void func_L01_003C6E78(void *moby, s32 *vars) {
    switch (vars[0xB0 / 4]) {
    case 0:
        vars[0xB0 / 4] = 1;
        break;
    case 1:
    case 2:
        break;
    case 3:
        vars[0xB0 / 4] = 1;
        break;
    }
}
/* localdecomp:end func_L01_003C6E78 */

/* localdecomp:start func_L01_003C6EC0 */
extern int D_L01_001DFB40;
/* Starts raising the ramp if it is open or opening, noting the frame. */
void func_L01_003C6EC0(int moby, unsigned char *vars) { int ramp_state = *(int *)(vars + 0xB0); if (ramp_state < 3) { if (ramp_state > 0) { int frame = D_L01_001DFB40; *(int *)(vars + 0xB0) = 3; *(int *)(vars + 0xA4) = frame; } } }
/* localdecomp:end func_L01_003C6EC0 */

/* localdecomp:start func_L01_003C6EF0 */
extern u8 D_001A30B0[];
extern void func_003A4F28(s32 a0);
/* Resets the ramp to shut at once and stops its sound. */
void func_L01_003C6EF0(s32 unused, u8 *vars) {
    s32 sound_slot;
    u8 *sound;

    *(s32 *)(vars + 1652) = 0;
    sound_slot = *(s32 *)(vars + 160);
    *(s32 *)(vars + 1684) = 0;
    *(s32 *)(vars + 1704) = 0;
    *(s32 *)(vars + 176) = 0;
    if (sound_slot != -1) {
        sound = D_001A30B0 + sound_slot * 128;
        if (*(s32 *)(sound + 220) == *(s32 *)(vars + 76) && sound[208] != 0) {
            func_003A4F28(sound_slot);
        }
    }
    *(s32 *)(vars + 160) = -1;
}
/* localdecomp:end func_L01_003C6EF0 */

/* localdecomp:start func_L01_003C6F68 */
extern f32 D_L01_001DEC1C;
__asm__(".extern D_L01_001DEC1C, 4");
extern f32 D_L01_001DEC3C;
__asm__(".extern D_L01_001DEC3C, 4");
extern void func_L01_003C7000(void *, void *);

typedef struct {
    u8 pad0[0x4C];
    s32 x4C;
    u8 pad50[0xA0 - 0x50];
    s32 xA0;
    u8 padA4[0xB0 - 0xA4];
    s32 ramp_state;
    u8 padB4[0x674 - 0xB4];
    f32 ramp_angle;
    u8 pad678[0x694 - 0x678];
    f32 x694;
    u8 pad698[0x6A8 - 0x698];
    f32 ramp_extension;
} S_003C6F68;

/* Sets the ramp fully open at once, poses it and stops its sound. */
void func_L01_003C6F68(void *moby, s32 vars_addr) {
    S_003C6F68 *vars = (S_003C6F68 *)vars_addr;
    s32 sound_slot;
    u8 *sound;

    vars->ramp_state = 2;
    vars->ramp_extension = D_L01_001DEC3C;
    vars->ramp_angle = D_L01_001DEC1C * 0.017453292f;
    vars->x694 = D_L01_001DEC1C * 0.017453292f;
    func_L01_003C7000(moby, vars);
    sound_slot = vars->xA0;
    if (sound_slot != -1) {
        sound = D_001A30B0 + sound_slot * 128;
        if (*(s32 *)(sound + 0xDC) == vars->x4C && sound[0xD0] != 0) {
            func_003A4F28(sound_slot);
        }
    }
    vars->xA0 = -1;
}
/* localdecomp:end func_L01_003C6F68 */
