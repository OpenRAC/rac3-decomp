#include "common.h"

/* declared by functions of L39_005DC4C0.c, which this file was cut from */
extern u8 *D_L39_0024BF5C;
extern void func_L01_00451388(u8 *, s32 *, s32 *);
extern void func_L01_004512E8(u8 *, s32 *, s32 *);
typedef struct {
    u8 pad[136];
    s32 f88[2];
} S_005DD258;
extern S_005DD258 *D_L39_00352B4C[];
typedef struct {
    u8 pad40[0x40];
    s32 f40[8];
    s32 f60[8];
    u8 pad80[0x28];
    s32 fA8[8];
} S_005DD290_e;
typedef struct {
    u8 pad[0x20C];
    S_005DD290_e *f20C;
} S_005DD290_t;
typedef struct {
    u8 pad[0xC60];
    s32 fC60;
    s32 fC64;
} S_005DD290_g;
extern S_005DD290_t D_L39_00352940;
extern long func_L39_005DD258(u8 *);

/* localdecomp:start func_L39_005DD3C0 */
#include "vu0.h"

typedef struct V4_005DD3C0 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_005DD3C0;

__asm__(".extern D_L39_0024C400, 16");
extern s32 D_L39_0024C400[2];
extern s32 func_L06_004F7AC8_005DD3C0(s32);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038D0C8(f32);
extern f32 func_L01_0040E548(void *, void *);
extern void func_0038CF68(void *, void *, f32);

/* Moves the hero's map selection with the direction buttons: picks the team-owned node, or the
   team's base, that lies best in the pressed direction, scoring by distance weighted with the
   angle off that direction. */
void func_L39_005DD3C0(u8 *hero)
{
    V4_005DD3C0 input_dir;
    V4_005DD3C0 selected_pos;
    V4_005DD3C0 candidate_pos;
    V4_005DD3C0 to_candidate;
    s32 has_input;
    s32 i;
    s32 best_node;
    s32 best_base;
    f32 best_score;
    u32 buttons;

    qzero(&input_dir);
    buttons = *(u32 *)(*(u8 **)(hero + 0x2534) + 0x1C4);
    if (buttons & 0x4000) {
        input_dir.y = 1.0f;
    } else if (buttons & 0x1000) {
        input_dir.y = -1.0f;
    }
    buttons = *(u32 *)(*(u8 **)(hero + 0x2534) + 0x1C4);
    if (buttons & 0x8000) {
        input_dir.x = -1.0f;
    } else if (buttons & 0x2000) {
        input_dir.x = 1.0f;
    }
    has_input = 0;
    if (input_dir.x != 0.0f || input_dir.y != 0.0f) {
        has_input = 1;
    }
    qzero(&selected_pos);
    func_L39_005DD290(hero, (s32 *)&selected_pos.x, (s32 *)&selected_pos.y);
    if (has_input) {
        D_L39_0024C400[hero[0x24C9]] = 10;
    }
    if (!has_input && func_L06_004F7AC8_005DD3C0((*(S_005DD290_g **)(hero + 0x2558))->fC64) == 0) {
        return;
    }
    if (has_input) {
        func_0038CF68(&input_dir, &input_dir, 1.0f);
    }
    best_score = 100000.0f;
    best_node = -1;
    best_base = -1;
    for (i = 0; i < 8; i++) {
        S_005DD290_e *nodes;
        s32 moby_index;
        u8 *moby;
        if (i == (*(S_005DD290_g **)(hero + 0x2558))->fC64) {
            continue;
        }
        nodes = D_L39_00352940.f20C;
        moby_index = nodes->f60[i];
        if (moby_index < 0) {
            continue;
        }
        if (nodes->fA8[i] != *(s32 *)(hero + 0x2548)) {
            continue;
        }
        moby = D_L39_0024BF5C + (moby_index << 8);
        if (func_L06_004F7AC8_005DD3C0(i) != 0) {
            continue;
        }
        qzero(&candidate_pos);
        func_L01_004512E8(moby, (s32 *)&candidate_pos.x, (s32 *)&candidate_pos.y);
        vec_sub_ab(&to_candidate, &candidate_pos, &selected_pos);
        func_0038CF68(&to_candidate, &to_candidate, 1.0f);
        {
            f32 dot = func_0038CE68(&input_dir, &to_candidate);
            if (dot > 0.0f || !has_input) {
                f32 angle = fabs_asm(1.5707964f - func_0038D0C8(dot));
                f32 dist = func_L01_0040E548(&selected_pos, &candidate_pos);
                f32 score;
                dist *= 100.0f;
                angle *= 100.0f;
                score = dist + dist * angle;
                if (best_node == -1 || score < best_score) {
                    best_score = score;
                    best_node = i;
                }
            }
        }
    }
    if ((*(S_005DD290_g **)(hero + 0x2558))->fC60 == -1) {
        s32 base = ((s32 (*)(u8 *))func_L39_005DD258)(hero);
        u8 *moby = D_L39_0024BF5C + (((S_005DD290_e *)D_L39_00352B4C[0])->f40[base] << 8);
        qzero(&candidate_pos);
        func_L01_004512E8(moby, (s32 *)&candidate_pos.x, (s32 *)&candidate_pos.y);
        vec_sub_ab(&to_candidate, &candidate_pos, &selected_pos);
        func_0038CF68(&to_candidate, &to_candidate, 1.0f);
        {
            f32 dot = func_0038CE68(&input_dir, &to_candidate);
            if (dot > 0.0f) {
                f32 angle = fabs_asm(1.5707964f - func_0038D0C8(dot));
                f32 dist = func_L01_0040E548(&selected_pos, &candidate_pos);
                f32 score;
                dist *= 100.0f;
                angle *= 100.0f;
                score = dist + dist * angle;
                if (best_node == -1 || score < best_score) {
                    best_base = base;
                    best_node = -1;
                }
            }
        }
    }
    if (func_L06_004F7AC8_005DD3C0((*(S_005DD290_g **)(hero + 0x2558))->fC64) != 0) {
        (*(S_005DD290_g **)(hero + 0x2558))->fC64 = -1;
        (*(S_005DD290_g **)(hero + 0x2558))->fC60 = best_base;
    }
    if (best_node != -1) {
        (*(S_005DD290_g **)(hero + 0x2558))->fC64 = best_node;
        (*(S_005DD290_g **)(hero + 0x2558))->fC60 = -1;
    } else if (best_base != best_node) {
        (*(S_005DD290_g **)(hero + 0x2558))->fC64 = best_node;
        (*(S_005DD290_g **)(hero + 0x2558))->fC60 = best_base;
    }
}
/* localdecomp:end func_L39_005DD3C0 */

/* localdecomp:start func_L39_005DD810 */
typedef union {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} Buf_005DD810;

typedef struct {
    u8 pad0[0xC60];
    s32 fC60;
    s32 fC64;
} G_005DD810;

typedef struct {
    u8 pad0[0xAA];
    s16 fAA;
    u8 padAC[0x10];
    u8 fBC;
} M_005DD810;

typedef struct P_005DD810 {
    u8 pad0[0x2D0];
    M_005DD810 *f2D0;
    u8 pad2D4[4];
    struct P_005DD810 *f2D8;
    struct P_005DD810 *f2DC;
    u8 pad2E0[0x31C - 0x2E0];
    u8 b31C;
    u8 pad31D[0x19E4 - 0x31D];
    u8 b19E4;
    u8 pad19E5;
    u8 b19E6;
    u8 pad19E7[0x2524 - 0x19E7];
    u8 *f2524;
    struct P_005DD810 *f2528;
    u8 pad252C[0x2548 - 0x252C];
    s32 f2548;
    u8 pad254C[0x2558 - 0x254C];
    G_005DD810 *f2558;
} P_005DD810;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8[4];
} Q_005DD810;

typedef struct {
    u8 pad0[8];
    u8 *vt;
    u8 pad0C[0x2F];
    u8 f3B;
} Obj_005DD810;

extern u8 D_L39_004997E0[];
__asm__(".extern D_001D81C8_sda, 4");
__asm__(".extern D_001D81D8_sda, 1");
extern s32 D_001D81C8_sda[] __attribute__((section(".sdata")));
extern u8 D_001D81D8_sda[] __attribute__((section(".sdata")));
extern s32 D_001DA5F0_sda;
extern s32 D_001D5A1C_sda;
__asm__(".extern D_L39_0024C3F8, 16");
extern u8 D_L39_0024C3F8[8];
__asm__(".extern D_L39_0024C420, 16");
__asm__(".extern D_L39_0024C430, 16");
extern u32 D_L39_0024C420[2];
extern u32 D_L39_0024C430[2];
extern Q_005DD810 D_L39_0024CD50;
__asm__(".extern D_L39_00241120, 16");
extern s32 *D_L39_00241120;
extern u8 D_L39_0049A000[];
extern u8 D_L39_0049A008[];
extern u8 D_L39_0049A010[];
extern u8 D_L39_00499FF0[];
extern u8 D_L39_00499FF8[];
extern u8 D_L39_002B58B0[];
extern u8 D_L39_002438F8[];
extern u8 *D_L39_0024BF5C;
__asm__(".extern D_L39_0024CE20, 32");
extern P_005DD810 *D_L39_0024CE20[] __attribute__((section(".sdata")));

extern void func_L39_005DD3C0(u8 *);
extern s32 func_L01_00517688(void);
extern void func_L39_005DBF90(s32);
extern s32 func_L01_0047C368(s32);
extern s32 func_L39_00610490(void *);
extern P_005DD810 *func_L39_0061BF38(s32);
extern f32 func_L39_005DD370(void *);
extern s32 func_L39_005DC4C0(s32, s32 *, s32 *);
extern s32 func_0038CAD0(void *);
extern void *func_003E6C08(void *);
extern s32 func_003E6DE8(void *);
extern s32 func_003E6378(s32, s32);
extern s32 func_L01_00516AA0(s32, s32, s32);
extern s32 func_L01_00516FD8(s32, s32);
extern s32 func_L01_00517538(s32, f32, f32);
extern s32 func_L01_00516470(s32, f32, f32);
extern s32 func_L01_005170B8(s32, s32);
extern s32 func_L01_005168F0(s32, f32);
extern s32 func_L01_00517190(s32, s32);
extern s32 func_00381FF0(s32);
extern s32 func_001321C8(f32);
extern s32 func_00120048(u8 *, u8 *, ...);
extern s32 func_L39_005DC508(void *, s32, s32);
extern P_005DD810 *func_L39_00666F88(s32);
extern s32 func_L01_004D5DE8(void);
extern s32 func_L06_004F7AC8_005DD810(s32);


/* Decodes the obfuscated value held in the 8 bytes around the given address, using the shared
   key table. Returns 0 when the byte at the address is 0. */
static __inline__ u32 Dec_005DD810(u8 *encoded) {
    Buf_005DD810 buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*encoded == 0) {
        return 0;
    }
    n = *encoded;
    k = ((u32)encoded - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)encoded;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

/* Decodes an obfuscated 16-bit value at the given address, using the shared key table. Returns 0
   when the byte at the address is 0. */
static __inline__ s16 Dec16_005DD810(u8 *encoded) {
    Buf_005DD810 buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*encoded == 0) {
        return 0;
    }
    n = *encoded;
    k = ((u32)encoded - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 24; i += 3) {
        *d++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)encoded;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.h[2];
}

/* Returns the GUI element with the given id if its type check accepts it, else 0. */
static __inline__ Obj_005DD810 *Find_005DD810(s32 id) {
    Q_005DD810 *manager;
    Obj_005DD810 *element;
    s32 *base;

    manager = &D_L39_0024CD50;
    if (manager->f4 != 0) {
        base = (s32 *)manager;
    } else {
        base = (s32 *)func_003E6C08(manager);
    }
    element = (Obj_005DD810 *)func_003E6378(func_003E6DE8(base), id);
    return (element != 0 && (*(s32 (**)(void *, s32))(element->vt + 0x10))(element, D_001DA5F0_sda) != 0) ? element : 0;
}

/* Places the element just off the given map position, shows it and sets its size. */
static __inline__ void Mark_005DD810(s32 id, f32 x, f32 y) {
    func_L01_00516470(id, x + 0.002f, y + 0.001f);
    func_L01_00516AA0(id, 1, 1);
    func_L01_00517538(id, 0.075f, 0.093f);
}

/* Sets the element's size, smaller the more local players there are. */
static __inline__ void Size_005DD810(s32 id) {
    s32 player_count;

    player_count = *D_L39_00241120;
    if (player_count >= 3) {
        func_L01_00517538(id, 0.6f, 0.6f);
    } else if (player_count >= 2) {
        func_L01_00517538(id, 0.8f, 0.8f);
    } else {
        func_L01_00517538(id, 1.0f, 1.0f);
    }
}

/* Update callback of the multiplayer map screen: runs its visibility timer and selection input,
   shows the respawn countdown or prompt, pulses the cursor and own marker, and places and colors
   the node, player and vehicle icons. */
void func_L39_005DD810(void) {
    s32 context;
    P_005DD810 *g;
    P_005DD810 *self;
    P_005DD810 *e;
    P_005DD810 *occupant;
    P_005DD810 *vehicle;
    s32 id;
    s32 occupant_team;
    s32 selected_base;
    s32 selected_node;
    s32 my_team;
    f32 rotation;
    f32 node_x, node_y, base_x, base_y, icon_x, icon_y, self_x, self_y, player_x, player_y, vehicle_x, vehicle_y;

    context = func_L01_00517688();
    if (D_001D81C8_sda[context] != 0) {
        D_001D81C8_sda[context]--;
    } else {
        func_L39_005DBF90(-1);
        D_001D81D8_sda[context] = 1;
    }
    if (D_001D81D8_sda[context] != 0) {
        return;
    }
    if (func_L39_00610490((void *)func_L01_0047C368(context)) != 1) {
        return;
    }
    g = func_L39_0061BF38(context);
    if (*(long *)&g->f2558->fC60 == -1) {
        g->f2558->fC60 = ((s32 (*)(u8 *))func_L39_005DD258)((u8 *)g);
    }
    if (D_L39_0024C3F8[context] != 0) {
        func_0038CAD0(&D_L39_0024C400[context]);
        if (D_L39_0024C400[context] == 0) {
            func_L39_005DD3C0((u8 *)g);
        }
        if ((Dec_005DD810(&g->b19E4) ^ 0x90) == 0) {
            func_L01_00516AA0(0x50023, 1, 1);
            /* A positive value is a count of frames at 50 per second, shown as seconds. */
            if (Dec16_005DD810(&g->b31C) <= 0) {
                func_L01_00516FD8(0x50023, func_00381FF0(0x12A5));
                Size_005DD810(0x50023);
            } else {
                s16 y = Dec16_005DD810(&g->b31C);
                u8 *buf = D_L39_002B58B0 + (context << 6);
                s32 v = func_001321C8((f32)y / 50.0f);
                func_00120048(buf, D_L39_002438F8, v, func_00381FF0(0x12BD));
                func_L01_00516FD8(0x50023, (s32)buf);
                Size_005DD810(0x50023);
            }
        } else {
            func_L01_00516AA0(0x50023, 1, 0);
        }
        {
        Obj_005DD810 *o = Find_005DD810(0x50007);
        if (o != 0) {
            u32 b = o->f3B;
            if (b == 0) {
                D_L39_0024C420[context] = 7;
            } else if (b >= 0x80) {
                D_L39_0024C420[context] = -7;
            }
            b += D_L39_0024C420[context];
            func_L01_005170B8(0x50007, (b << 24) | (D_L39_0049A008[2] << 16) |
                                           (D_L39_0049A008[1] << 8) | D_L39_0049A008[0]);
        }
        }
        selected_node = g->f2558->fC64;
        if (selected_node != -1) {
            func_L01_004512E8(D_L39_0024BF5C + (D_L39_00352940.f20C->f60[selected_node] << 8), (s32 *)&node_x, (s32 *)&node_y);
            Mark_005DD810(0x50007, node_x, node_y);
        } else {
            selected_base = g->f2558->fC60;
            if (selected_base != -1) {
                func_L01_004512E8(D_L39_0024BF5C + (D_L39_00352940.f20C->f40[selected_base] << 8), (s32 *)&base_x, (s32 *)&base_y);
                Mark_005DD810(0x50007, base_x, base_y);
            }
        }
    } else {
        func_L01_00516AA0(0x50023, 1, 0);
        func_L01_00516AA0(0x50007, 1, 0);
    }
    {
    Obj_005DD810 *o = Find_005DD810(0x50008);
    if (o != 0) {
        u32 b = o->f3B;
        if (b == 0) {
            D_L39_0024C430[context] = 7;
        } else if (b >= 0x80) {
            D_L39_0024C430[context] = -7;
        }
        b += D_L39_0024C430[context];
        func_L01_005170B8(0x50008, (b << 24) | (D_L39_0049A010[2] << 16) |
                                       (D_L39_0049A010[1] << 8) | D_L39_0049A010[0]);
    }
    }
    for (id = 0x5000B; id <= 0x50012; id++) {
        s32 j = id - 0x5000B;
        u32 colour;

        if (func_L39_005DC4C0(D_L39_00352940.f20C->f60[j], (s32 *)&icon_x, (s32 *)&icon_y)) {
            colour = 0x60000000 | (D_L39_0049A000[2] << 16) | (D_L39_0049A000[1] << 8) | D_L39_0049A000[0];
            if (func_L06_004F7AC8_005DD810(j)) {
                if (D_001D5A1C_sda & 0x10) {
                    colour = 0x60000000 | (D_L39_00499FF0[2] << 16) | (D_L39_00499FF0[1] << 8) | D_L39_00499FF0[0];
                } else {
                    colour = 0x60000000 | (D_L39_00499FF8[2] << 16) | (D_L39_00499FF8[1] << 8) | D_L39_00499FF8[0];
                }
            } else if (D_L39_00352940.f20C->fA8[j] == 0) {
                colour = 0x60000000 | (D_L39_00499FF0[2] << 16) | (D_L39_00499FF0[1] << 8) | D_L39_00499FF0[0];
            } else if (D_L39_00352940.f20C->fA8[j] == 1) {
                colour = 0x60000000 | (D_L39_00499FF8[2] << 16) | (D_L39_00499FF8[1] << 8) | D_L39_00499FF8[0];
            }
            func_L01_00516470(id, icon_x, icon_y);
            func_L01_00516AA0(id, 1, 1);
            func_L01_00517538(id, 0.05f, 0.062000003f);
            func_L01_005170B8(id, colour);
        } else {
            func_L01_00516AA0(id, 1, 0);
        }
    }
    self = func_L39_0061BF38(context);
    if (self->f2528 == 0) {
        func_L01_004512E8(self->f2524, (s32 *)&self_x, (s32 *)&self_y);
    } else {
        func_L01_004512E8((u8 *)self->f2528->f2D0, (s32 *)&self_x, (s32 *)&self_y);
    }
    func_L01_00516470(0x50008, self_x + 0.0035f, self_y + 0.002f);
    func_L01_00516AA0(0x50008, 1, 1);
    func_L01_00517538(0x50008, 0.05f, 0.062000003f);
    my_team = self->f2548;
    for (id = 0x50013; id <= 0x5001A; id++) {
        s32 j = id - 0x50013;
        s32 visible = 0;
        u32 colour;

        e = D_L39_0024CE20[j];
        if (e != 0 && e->f2528 == 0) {
            visible = func_L39_005DC508((u8 *)e + 0xA0, e->f2548, my_team);
            if (D_L39_0024CE20[j]->f2548 != self->f2548) {
                if (Dec_005DD810(&D_L39_0024CE20[j]->b19E6) == 3) {
                    visible = 0;
                }
            }
            if (visible != 0) {
                u32 alpha = 0x70000000;
                if (D_L39_0024CE20[j]->f2548 == 0) {
                    colour = (D_L39_00499FF0[2] << 16) | (alpha | (D_L39_00499FF0[1] << 8)) | D_L39_00499FF0[0];
                } else {
                    u8 g = D_L39_00499FF8[1]; u8 b = D_L39_00499FF8[2]; colour = (b << 16) | (alpha | (g << 8)) | D_L39_00499FF8[0];
                }
                func_L01_004512E8(D_L39_0024CE20[j]->f2524, (s32 *)&player_x, (s32 *)&player_y);
                func_L01_00516470(id, player_x, player_y);
                func_L01_00517538(id, 0.035f, 0.0434f);
                func_L01_005170B8(id, colour);
                rotation = func_L39_005DD370(D_L39_0024CE20[j]->f2524);
                if ((Dec_005DD810(&D_L39_0024CE20[j]->b19E6) ^ 0x14) == 0) {
                    func_L01_00517190(id, 0xED3B);
                    func_L01_005168F0(id, 0.0f);
                } else {
                    func_L01_00517190(id, 0xED35);
                    func_L01_005168F0(id, rotation);
                }
            }
        }
        func_L01_00516AA0(id, 1, visible);
    }
    for (id = 0x5001B; id <= 0x50022; id++) {
        s32 j = id - 0x5001B;
        s32 visible = 0;
        u32 colour;

        if (j < func_L01_004D5DE8()) {
            e = func_L39_00666F88(j);
            vehicle = e;
            if (vehicle != 0 && vehicle->f2D0->fBC != 8 && vehicle->f2D0->fBC != 7) {
                occupant_team = -1;
                occupant = vehicle->f2D8;
                if (occupant == 0) {
                    occupant = vehicle->f2DC;
                }
                if (occupant != 0) {
                    occupant_team = occupant->f2548;
                }
                visible = func_L39_005DC508((u8 *)vehicle->f2D0 + 0x10, occupant_team, my_team);
                if (visible != 0) {
                    colour = 0x70000000 | (D_L39_0049A000[2] << 16) | (D_L39_0049A000[1] << 8) | D_L39_0049A000[0];
                    if (occupant_team == 0) {
                        colour = 0x70000000 | (D_L39_00499FF0[2] << 16) | (D_L39_00499FF0[1] << 8) | D_L39_00499FF0[0];
                    } else if (occupant_team == 1) {
                        colour = 0x70000000 | (D_L39_00499FF8[2] << 16) | (D_L39_00499FF8[1] << 8) | D_L39_00499FF8[0];
                    }
                    func_L01_004512E8((u8 *)vehicle->f2D0, (s32 *)&vehicle_x, (s32 *)&vehicle_y);
                    func_L01_00516470(id, vehicle_x, vehicle_y);
                    func_L01_00517538(id, 0.05f, 0.062000003f);
                    func_L01_005170B8(id, colour);
                    rotation = func_L39_005DD370(vehicle->f2D0);
                    func_L01_005168F0(id, rotation);
                    switch (vehicle->f2D0->fAA) {
                    case 0x107C:
                        func_L01_00517190(id, 0xED36);
                        break;
                    case 0x107E:
                        func_L01_00517190(id, 0xED37);
                        break;
                    case 0x10C2:
                        func_L01_00517190(id, 0xED4B);
                        break;
                    }
                }
            }
        }
        func_L01_00516AA0(id, 1, visible);
    }
}
/* localdecomp:end func_L39_005DD810 */
