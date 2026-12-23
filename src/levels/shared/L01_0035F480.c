#include "common.h"

typedef int s128 __attribute__((mode(TI)));
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) S_38C110v;

/* localdecomp:start func_L01_0035F480 */
/* Matched (w11d): typed structs for the moby, its vars, the hero, the two camera blocks; the gun table
 * read through one inline getter (int-cast form as the file's siblings), so the row address is computed
 * after the multiply and loop.c keeps the damage read in the mob loop; real callee prototypes
 * (func_L01_0046B458 / 00470C78 from the US decomp, 00474390 from its matched definition, 004713C8 as
 * L03); one counter per loop (i, j, k); hero/camera/id-table read as globals inside the case-1 loop. */
#include "vu0.h"
typedef struct {
    f32 x, y, z;
    u8 pad0C[8];
    s32 frames_left;    /* 0x14 */
    f32 implosion_size; /* 0x18 */
    s32 blast_frames;   /* 0x1C */
    s32 dome_alpha;     /* 0x20 */
    u8 pad24[4];
    s32 source;        /* 0x28 */
    u8 pad2C[8];
    f32 implosion_progress; /* 0x34 */
    s32 lethal;             /* 0x38 */
} Vars_0035F480;
typedef struct Moby_0035F480 {
    u8 pad00[0x10];
    S_38C110v pos;
    u8 state;
    u8 pad21[0x13];
    u16 mode;
    u8 pad36[0x32];
    Vars_0035F480 *vars;
    u8 pad6C[0x3E];
    s16 oclass;
} Moby_0035F480;
typedef struct { u8 pad[0x80]; f32 x, y; u8 pad88[0x25C0 - 0x88]; Moby_0035F480 *moby; } Hero_0035F480;
typedef struct { u8 pad[0x140]; f32 x, y; } Cam_0035F480;
typedef struct { S_38C110v pos; u8 pad10[0x10]; f32 shake; u8 pad24[4]; s32 x28; s32 x2c; } Shake_0035F480;
typedef struct { u8 p0; u8 kind; u8 pad2[0x6A]; f32 damage; u8 pad70[0x80]; } Row_0035F480;
typedef struct {
    S_38C110v vec; u8 *attacker; u8 pad14[4]; u8 b18; u8 b19; s16 source_class; s32 pad1C; s32 flag; u8 pad24[0x0C];
} Info_0035F480;
extern u8 D_001A4BE0[];
extern u8 D_001425C0[];
extern Row_0035F480 D_L01_002C5600_0035F480[];
extern u8 *D_L01_00221098[];
extern u8 D_L01_001E2880[];
extern u8 D_L01_001E2A40[];
extern u8 D_L01_001D66B0[8];
extern struct Moby_0035F480 *D_L01_001EEA80[];
__asm__(".extern D_L01_001DD704, 4");
__asm__(".extern D_L01_001DD708, 4");
__asm__(".extern D_L01_001DD70C, 4");
extern f32 D_L01_001DD704;
extern f32 D_L01_001DD708;
extern f32 D_L01_001DD70C;

static inline Row_0035F480 *gun_row_0035F480(void) {
    return ((Row_0035F480 *)(D_001425C0[0x77] * sizeof(Row_0035F480) + (s32)D_L01_002C5600_0035F480));
}

/* Updates a Nitro blast: the implosion while its timer runs, a flash with smoke particles, then
   the detonation (camera shake, rings, bursts and, from V2, sparks), and a damage ball that
   grows each frame until its timer ends and the moby is removed. */
void func_L01_0035F480(Moby_0035F480 *blast) {
    extern s32 func_L01_004CB2D8(void);
    extern void func_L01_004CAB30(void *, void *);
    extern s32 func_0038CAD0(void *);
    extern void func_L01_00404808(void *, void *);
    extern void func_L01_00360A48(u8 *);
    extern void func_L01_00361690(u8 *);
    extern void func_L01_00360A00(void);
    extern void func_L01_003609D0(void *);
    extern void func_L01_00360170(u8 *);
    extern void func_L01_0035FEC8(void *);
    extern f32 func_0038D160(f32, f32);
    extern f32 func_L01_00443A18(f32, f32);
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern s32 func_00382498(s32, s32);
    extern u8 *func_L01_004713C8(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
    extern f32 func_0038CEA8(void *);
    extern void func_L01_0039B478(void *, void *, s32);
    extern void func_00382580(void *, f32, f32);
    extern void func_L01_00474390(void *, void *, f32, s32, s32, s32, s32, s32, f32, f32, f32);
    extern u8 *func_L01_0046B458_0035F480(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
    extern u8 *func_L01_00470C78_0035F480(void *, s32, f32, f32, s32, s32, s32, void *, s32, s32, s16, s32);
    extern s32 func_0038DC20(void *, f32);
    extern void func_0038CF68(void *, void *, f32);
    extern s32 func_003D4D00(void *, s32, void *, void *, f32);
    extern void *func_00382348(void *);
    extern void func_L01_00446760(Info_0035F480 *, void *, s32, f32, void *);
    extern void func_L01_00446978(void *, Info_0035F480 *);
    extern void func_L01_0031B090(void *, s32, s32);
    extern void func_003C2880(void *);
    extern Hero_0035F480 D_001A4BE0_h;
    extern Cam_0035F480 D_L01_001E2880_c;
    extern Shake_0035F480 D_L01_001E2A40_s;
    Vars_0035F480 *vars = blast->vars;
    S_38C110v pos, vel;
    Info_0035F480 info;
    s32 colour, outer_ring_colour, inner_ring_colour, spark_colour, spark_fade_colour;
    s32 i,j,k, hit_count, life;
    u32 gun_level;
    f32 angle, camera_distance, damage;
    u8 *particle;
    

    if (func_L01_004CB2D8()) {
        func_L01_004CAB30(&blast->pos, &blast->pos);
    }
    if (blast->state == 0) {
        func_0038CAD0(&vars->frames_left);
        vars->implosion_size -= 0.13f;
        if (vars->frames_left >= 0x4C) {
            vars->implosion_progress += 0.1f;
            func_L01_00404808(func_L01_00360A48, blast);
        } else {
            func_L01_00404808(func_L01_00361690, blast);
            blast->state = 1;
        }
    } else if (blast->state == 1) {
        func_0038CAD0(&vars->frames_left);
        if (vars->frames_left >= 0x49) {
            func_L01_00404808(func_L01_00361690, blast);
            colour = 0x606060;
            func_L01_00404808(func_L01_00360A00, blast);
            if (gun_row_0035F480()->kind >= 2) {
                colour = 0x406080;
            }
            for (i = 0; i < 50; i++) {
                angle = func_0038D160(D_001A4BE0_h.x - D_L01_001E2880_c.x, D_001A4BE0_h.y - D_L01_001E2880_c.y);
                func_L01_00443A18(1.0f, 2.0f);
                pos.x = vars->x + func_L01_00443A18(0.0f, 0.15f);
                pos.y = vars->y + func_L01_00443A18(0.0f, 0.15f);
                pos.z = vars->z + 0.1f;
                angle = func_0038DAB8(angle, func_L01_00443A18(0.0f, -6.2831855f));
                vel.x = func_0038D098(angle) * 0.20000002f;
                vel.y = func_0038D0B0(angle) * 0.20000002f;
                vel.z = 0.0f;
                life = func_00382498(20, 40);
                particle = func_L01_004713C8(&pos, &vel, (life * 5 + 2) / 6, colour, func_00382498(-2, -4), 0x40, 0,
                                      126000.01f, 231000.0f, 0.0f, 0);
                if (particle != 0) {
                    particle[2] = *D_L01_00221098[0x17];
                }
            }
        } else {
            vec_sub_ba(&pos, &D_L01_001E2A40_s, &blast->pos);
            camera_distance = func_0038CEA8(&pos);
            if (camera_distance < 20.0f) {
                D_L01_001E2A40_s.shake = 0.4f - camera_distance * 0.02f;
            } else {
                D_L01_001E2A40_s.shake = 0.0f;
            }
            D_L01_001E2A40_s.x2c = 0;
            D_L01_001E2A40_s.x28 = 0x15;
            if (gun_row_0035F480()->kind != 0) {
                func_L01_0039B478(&blast->pos, blast, 0);
            }
            outer_ring_colour = 0xBF804020;
            inner_ring_colour = 0xBF604020;
            spark_colour = 0x80FF8040;
            spark_fade_colour = 0xFF8040;
            gun_level = gun_row_0035F480()->kind;
            if (gun_level >= 2) {
                outer_ring_colour = 0xBF204080;
                inner_ring_colour = 0xBF2040A0;
                spark_colour = 0x804080FF;
                spark_fade_colour = 0x4080FF;
            } else if (gun_level >= 3) {
                outer_ring_colour = 0xBF102080;
                inner_ring_colour = 0xBF1020A0;
                spark_colour = 0x801020FF;
                spark_fade_colour = 0x1020FF;
            }
            if (gun_row_0035F480()->kind != 0) {
                for (j = 0; j < 50; j++) {
                    func_00382580(&vel, 0.40000004f, 0.50000006f);
                    life = func_00382498(20, 35);
                    func_L01_00474390(&blast->pos, &vel, 0.16f, (life * 5 + 2) / 6, spark_colour, spark_fade_colour, 0x14, 0,
                                      1.0f, 2.0f, 0.1f);
                }
            }
            func_L01_0046B458_0035F480(&blast->pos, 0x14, 17.5f, 0.1f, outer_ring_colour, 2, 2, D_L01_001D66B0, 0.0f, 1);
            func_L01_0046B458_0035F480(&blast->pos, 0x14, 12.5f, 0.1f, inner_ring_colour, 2, -2, D_L01_001D66B0, 0.0f, 1);
            func_L01_0046B458_0035F480(&blast->pos, 0x14, 8.75f, 0.1f, 0xC0FFFFFF, 2, 2, D_L01_001D66B0, 0.0f, 1);
            func_L01_0046B458_0035F480(&blast->pos, 0x14, 6.25f, 0.1f, 0xB0FFFFFF, 2, -2, D_L01_001D66B0, 0.0f, 1);
            func_L01_00470C78_0035F480(&blast->pos, 0x14, 2.6999998f, 2.0999999f, 0x46787878, 2, 2, D_L01_001D66B0, 0, 2, 6, 1);
            func_L01_00470C78_0035F480(&blast->pos, 0x14, 5.1000004f, 2.0999999f, 0x46787878, 2, -1, D_L01_001D66B0, 1, 2, 6, 1);
            func_L01_00470C78_0035F480(&blast->pos, 0x14, 6.0f, 4.5f, 0x2D787878, 2, 1, D_L01_001D66B0, 1, 2, 6, 1);
            blast->state = 2;
        }
    } else if (blast->state == 2) {
        f32 a = vars->implosion_size + 0.4f;
        f32 b = D_L01_001DD708 + 0.5f;
        f32 c = D_L01_001DD70C + 0.7f;
        vars->implosion_size = a;
        D_L01_001DD708 = b;
        D_L01_001DD70C = c;
        if (1.6f < a) {
            vars->implosion_size = 1.6f;
        }
        if (func_0038CAD0(&vars->blast_frames) == 0) {
            pos = blast->pos;
            pos.w = 2.0f;
            if (func_0038DC20(&pos, 100.0f) != -1) {
                s32 t;
                t = vars->dome_alpha - 4;
                D_L01_001DD704 += 0.8f;
                vars->dome_alpha = t;
                if (t < 0) {
                    vars->dome_alpha = 0;
                }
                func_L01_00404808(func_L01_003609D0, blast);
                func_L01_00404808(func_L01_00361690, blast);
                func_L01_00404808(func_L01_00360170, blast);
            }
            func_L01_0035FEC8(blast);
            if (gun_row_0035F480()->kind >= 3) {
                hit_count = func_003D4D00(&blast->pos, 0, blast, 0, (1.0f - (f32)vars->blast_frames / 17.0f) * 5.0f + 2.0f);
            } else {
                hit_count = func_003D4D00(&blast->pos, 0, blast, 0, (1.0f - (f32)vars->blast_frames / 17.0f) * 4.0f + 2.0f);
            }
            for (k = 0; k < hit_count; k++) {
                if (func_00382348(D_L01_001EEA80[k]) == 0) {
                    if (!(D_L01_001EEA80[k]->mode & 0x4000)) {
                        continue;
                    }
                }
                if (D_L01_001EEA80[k] == D_001A4BE0_h.moby) {
                    if (D_L01_001EEA80[k]->oclass != 0x1865) {
                        continue;
                    }
                }
                if (D_L01_001EEA80[k]->oclass == 0x185A) {
                    continue;
                }
                vec_sub_ab(&vel, &D_L01_001EEA80[k]->pos, &blast->pos);
                func_0038CF68(&vel, &vel, 1.5f);
                func_0038CF68(&info, &info, 1.0f);
                damage = gun_row_0035F480()->damage;
                if (vars->lethal != 0) {
                    damage = 2000.0f;
                }
                func_L01_00446760(&info, blast, 0x1030000, damage, &vel);
                info.vec = vel;
                info.flag = 1;
                info.vec.w = 5627.9248f;
                info.b18 = 5;
                info.b19 = 3;
                info.source_class = D_L01_001EEA80[k]->oclass;
                info.attacker = (u8 *)blast;
                if (vars->lethal != 0) {
                    info.attacker = 0;
                }
                func_L01_00446978(D_L01_001EEA80[k], &info);
                func_L01_0031B090(D_L01_001EEA80[k], 0x77, vars->source);
            }
        } else {
            blast->state = 3;
        }
    } else if (blast->state == 3) {
        func_003C2880(blast);
    }
}
/* localdecomp:end func_L01_0035F480 */

/* localdecomp:start func_L01_0035FEB8 */
/* Sets a Nitro blast's state to 3, so that its next update removes it. */
void func_L01_0035FEB8(u8 *blast) {
    blast[32] = 3;
}
/* localdecomp:end func_L01_0035FEB8 */

/* localdecomp:start func_L01_0035FEC8 */
#include "vu0.h"
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_0035FEC8;
extern u8 D_00142637[];
typedef struct { u8 pad; u8 kind; u8 rest[238]; } Row_0035FEC8;
extern Row_0035FEC8 D_L01_002C5600_0035FEC8[];
extern u8 *D_L01_00221098[];
/* One frame of the Nitro blast's debris effects: three rising smoke puffs tinted by the gun's
   level, and a ray particle in a small random direction. */
void func_L01_0035FEC8(u8 *blast) {
    extern void func_003C5180(void *,void *,s32);
    extern f32 func_003824E0(f32,f32);
    extern f32 func_00382538(void);
    extern void func_00382760(void *,f32,f32,f32);
    extern f32 func_L01_00443A18(f32,f32);
    extern s32 func_00382498(s32,s32);
    extern u8 *func_L01_004708C8(void *, void *, s32, s32, f32, f32, s32, s32, s32, s32, s32);
    extern void func_00382580(void *,f32,f32);
    extern void func_0038CF68(void *,void *,f32);
    extern void *func_L01_004735F0(void *,void *,s32,f32);
    V_0035FEC8 scratch,vel,pos;
    s32 i,gun_level;
    f32 yaw,pitch,size;
    u8 *particle;
    s32 color;
    func_003C5180(blast+16,&scratch,1);
    gun_level=((Row_0035FEC8 *)(D_00142637[0]*sizeof(Row_0035FEC8)+(s32)D_L01_002C5600_0035FEC8))->kind;
    for(i=2;i>=0;i--) {
        pitch=func_003824E0(-0.9599310755729675f,-1.3962633609771729f);
        yaw=func_00382538();
        func_00382760(&vel,func_003824E0(0.0f,0.5f)*0.020000001415610313f,yaw,pitch);
        size=func_003824E0(0.65f,0.85f)*210000.0f;
        pos.x=*(f32 *)(blast+16)+func_L01_00443A18(0.0f,0.3f);
        pos.y=*(f32 *)(blast+20)+func_L01_00443A18(0.0f,0.3f);
        pos.z=*(f32 *)(blast+24)+func_L01_00443A18(0.0f,0.3f);
        color=0x28323232;
        if(gun_level>=2) color=(color&0xFF000000)|0x204080;
        particle=func_L01_004708C8(&pos,&vel,color,0x08101010,size,0.5f,func_00382498(12,21),1,1,-1,1);
        if(particle) {
            particle[2]=D_L01_00221098[0x5b][1];
            if(gun_level==2) particle[2]=D_L01_00221098[0x5b][3];
            if(gun_level==3) particle[2]=D_L01_00221098[0x5b][3];
        }
    }
    func_00382580(&vel,0.0f,0.025f);
    vec_add_ab(&vel,&vel,blast+16);
    vec_sub_ab(&pos,blast+16,&vel);
    func_0038CF68(&pos,&pos,-0.015000000596046448f);
    func_L01_004735F0(&vel,&pos,17,5.0f);
}
/* localdecomp:end func_L01_0035FEC8 */

/* localdecomp:start func_L01_00360170 */
#include "vu0.h"
extern f32 D_L01_001DD710;
__asm__(".extern D_L01_001DD710, 4");
extern u8 D_001A4C60[];
/* Draws the Nitro blast's fire ring: twenty points on a circle facing the hero, joined by a
   glowing ribbon. The ring widens as a shared value counts down. */
void func_L01_00360170(u8 *blast) {
    extern void func_003C5180(void *, void *, s32);
    extern void func_0038CF68(void *, void *, f32);
    extern s32 func_L01_004CB2D8(void);
    extern void func_L01_004CAB30(void *, void *);
    extern void func_L01_004C7D98(void *, void *);
    extern void func_003C4840(void *, void *, f32);
    extern void func_0038D850(void *, void *, void *);
    extern void func_0038CE20(s128 *, s128 *, f32);
    extern void func_003C4C18(void *, f32);
    extern void func_L01_00360398(void *, s32, s32, s32, f32, f32, f32);
    S_38C110v hero_pos;
    S_38C110v angles;
    S_38C110v forward;
    S_38C110v ring_points[20];
    S_38C110v centre;
    S_38C110v offset;
    S_38C110v transformed;
    S_38C110v rim_direction;
    u8 *vars = *(u8 **)(blast + 0x68);
    s32 i;
    f32 shrink, radius, depth, angle_step;
    D_L01_001DD710 -= 0.0275f;
    shrink = D_L01_001DD710;
    if (shrink < 0.0f) shrink = 0.0f;
    *(s128 *)&hero_pos = *(s128 *)D_001A4C60;
    func_003C5180(&hero_pos, &angles, 1);
    angle_step = 0.31415927f;
    func_0038CF68(&forward, *(u8 **)(D_001A4C60 + 0x2540) + 0xc0, 1.0f);
    radius = (1.0f - shrink) * 10.0f + 0.05f;
    depth = (1.0f - shrink) * 0.5f;
    if (func_L01_004CB2D8()) func_L01_004CAB30(vars, vars);
    *(s128 *)&centre = *(s128 *)vars;
    func_L01_004C7D98(blast + 0x10, &offset);
    func_0038CF68(&offset, &offset, 0.75f);
    vec_add_ab(&centre, &offset, &centre);
    for (i = 0; i < 20; i++) {
        func_003C4840(&rim_direction, &angles, i * angle_step);
        func_0038D850(&transformed, &forward, &rim_direction);
        func_0038CE20((s128 *)&transformed, (s128 *)&transformed, radius);
        func_003C4C18(&transformed, depth);
        vec_add_ab(&ring_points[i], &centre, &transformed);
    }
    func_L01_00360398(ring_points, *(s32 *)(vars + 0x1c) * 5, *(s32 *)(vars + 0x1c) * 5, 20, 0.4f, 0.9f, 0.2f);
}
/* localdecomp:end func_L01_00360170 */

/* localdecomp:start func_L01_00360398 */
typedef struct {
    vu0_v4 p[4];
    s32 color[4];
    f32 uv[8];
    long zero, texture, state, mode;
} Packet_00360398;
typedef struct { u8 first; u8 kind; u8 pad[238]; } Weapon_00360398;
extern u8 D_00142637[];
extern Weapon_00360398 D_L01_002C5600_00360398[];
extern u8 D_L01_001E2A40[];
extern f32 D_L01_001DD714_00360398;
__asm__(".extern D_L01_001DD714_00360398, 4");
/* Draws a ribbon through count points, turned to face the camera: a continuous textured core,
   then a glow quad over each segment, stretched past its ends. The glow color follows the gun's
   level; the ends fade out. */
void func_L01_00360398(vu0_v4 *points, s32 core_alpha, s32 glow_alpha, s32 point_count, f32 core_width, f32 glow_width, f32 stretch) {
    extern long func_00389598(s32);
    extern void func_0038CE90(void *, void *, void *);
    extern f32 func_0038CEA8(void *);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_003D2DA0(void *, s32, s32);
    extern void func_003A9440(s32, unsigned long);
    Packet_00360398 core;
    Packet_00360398 glow;
    vu0_v4 side;
    vu0_v4 offset;
    vu0_v4 view;
    vu0_v4 along;
    vu0_v4 segment_start, segment_end;
    vu0_v4 to_start, to_end;
    vu0_v4 toward;
    vu0_v4 extend;
    f32 length;
    f32 length0;
    f32 length1;
    f32 scale;
    s32 core_colour, glow_colour;
    s32 gun_level;
    s32 i;

    core.texture = func_00389598(14);
    core_colour = (core_alpha << 24) | 0x7F7F7F;
    core.mode = 0x8000000048L;
    core.state = 0xFF9000000260L;
    core.zero = 0;
    core.color[3] = core_colour;
    core.color[2] = core_colour;
    core.color[1] = core_colour;
    core.color[0] = core_colour;
    glow.texture = func_00389598(16);
    glow_colour = (glow_alpha << 24) | 0x7F2020;
    gun_level = ((Weapon_00360398 *)(D_00142637[0] * sizeof(Weapon_00360398) + (s32)D_L01_002C5600_00360398))->kind;
    if (gun_level == 2) glow_colour = (glow_alpha << 24) | 0x204080;
    else if (gun_level == 3) glow_colour = (glow_alpha << 24) | 0x10107F;
    glow.mode = core.mode;
    glow.state = core.state;
    glow.zero = core.zero;
    glow.color[3] = glow_colour;
    glow.color[2] = glow_colour;
    glow.color[1] = glow_colour;
    glow.color[0] = glow_colour;
    glow.uv[0] = 0.0f;
    glow.uv[1] = 0.0f;
    glow.uv[2] = 0.0f;
    glow.uv[3] = 1.0f;
    glow.uv[4] = 1.0f;
    glow.uv[5] = 0.0f;
    glow.uv[6] = 1.0f;
    glow.uv[7] = 1.0f;
    core.uv[0] = D_L01_001DD714_00360398 + 0.0f;
    core.uv[1] = 0.0f;
    core.uv[2] = D_L01_001DD714_00360398 + 0.0f;
    core.uv[3] = 1.0f;
    core.uv[4] = D_L01_001DD714_00360398 + 1.0f;
    core.uv[5] = 0.0f;
    core.uv[6] = D_L01_001DD714_00360398 + 1.0f;
    core.uv[7] = 1.0f;
    vec_sub_ab(&view, &points[0], D_L01_001E2A40);
    vec_sub_ab(&along, &points[1], &points[0]);
    func_0038CE90(&side, &along, &view);
    length = func_0038CEA8(&side);
    if (length != 0.0f) length = 1.0f / length;
    func_0038CE20(&side, &side, core_width * length);
    vec_add_ba(&core.p[0], &points[0], &side);
    vec_sub_ab(&core.p[1], &points[0], &side);
    for (i = 1; i < point_count - 1; i++) {
        vec_sub_ab(&view, &points[i], D_L01_001E2A40);
        vec_sub_ab(&along, &points[i + 1], &points[i]);
        func_0038CE90(&side, &along, &view);
        length = func_0038CEA8(&side);
        if (length != 0.0f) length = 1.0f / length;
        func_0038CE20(&side, &side, core_width * length);
        vec_add_ba(&core.p[2], &points[i], &side);
        vec_sub_ab(&core.p[3], &points[i], &side);
        if (i == 1) {
            core.color[1] = 0x7F7F7F;
            core.color[0] = 0x7F7F7F;
        } else if (i == point_count - 2) {
            core.color[3] = 0x7F7F7F;
            core.color[2] = 0x7F7F7F;
        } else if (i == 2) {
            core.color[1] = core_colour;
            core.color[0] = core_colour;
        }
        func_003D2DA0(&core, 0, 0);
        core.p[0] = core.p[2];
        core.p[1] = core.p[3];
    }
    for (i = 0; i < point_count - 1; i++) {
        vec_sub_ab(&to_start, &points[i], D_L01_001E2A40);
        vec_sub_ab(&to_end, &points[i + 1], D_L01_001E2A40);
        length0 = func_0038CEA8(&to_start);
        length1 = func_0038CEA8(&to_end);
        if (length1 < length0) {
            if (length1 == 0.0f) to_end = to_start;
            else func_0038CE20(&to_end, &to_end, length0 / length1);
        } else {
            if (length0 == 0.0f) to_start = to_end;
            else func_0038CE20(&to_start, &to_start, length1 / length0);
        }
        vec_add_ba(&segment_start, D_L01_001E2A40, &to_start);
        vec_add_ab(&segment_end, D_L01_001E2A40, &to_end);
        vec_sub_ba(&along, &segment_end, &segment_start);
        func_0038CE20(&extend, &along, stretch);
        vec_sub_ab(&segment_start, &segment_start, &extend);
        vec_add_ab(&segment_end, &segment_end, &extend);
        vec_sub_ba(&toward, D_L01_001E2A40, &segment_start);
        func_0038CE90(&side, &toward, &along);
        scale = func_0038CEA8(&side);
        if (scale != 0.0f) scale = 1.0f / scale;
        /* the group's loop notes make flow count glow_width at loop depth 3 (4 refs), so global
           alloc gives glow_width $f23 before stretch, as retail; rac2 precedent for the same effect:
           src/game/0034CEA0-menu-g8.c (do { } while (0) so a register's refs count deeper) */
        do {
            func_0038CE20(&offset, &side, glow_width * scale);
            vec_add_ba(&glow.p[0], &segment_start, &offset);
            vec_sub_ab(&glow.p[1], &segment_start, &offset);
            vec_add_ba(&glow.p[2], &segment_end, &offset);
            vec_sub_ab(&glow.p[3], &segment_end, &offset);
        } while (0);
        if (i == 0) {
            glow.color[1] = 0x7F2020;
            glow.color[0] = 0x7F2020;
        } else if (i == point_count - 2) {
            glow.color[3] = 0x7F2020;
            glow.color[2] = 0x7F2020;
        } else if (i == 1) {
            glow.color[1] = glow_colour;
            glow.color[0] = glow_colour;
        }
        func_003D2DA0(&glow, 0, 0);
    }
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L01_00360398 */

/* localdecomp:start func_L01_003609D0 */
extern void func_L01_00361D60_003609D0(void *);
extern void func_L01_003609D0(void *);

extern void func_L01_00361AC0_003609D0();
/* Draw callback for the Nitro blast's dome: draws its wider mesh, then its narrower one. */
void func_L01_003609D0(void *blast) {
    func_L01_00361AC0_003609D0(blast);
    func_L01_00361D60_003609D0(blast);
}
/* localdecomp:end func_L01_003609D0 */

/* localdecomp:start func_L01_00360A00 */
extern void func_003A9440(s32, s32);
extern void func_0038AF30(s32, s32, s32, s32, unsigned long);
extern s16 D_001CFEC0[];

/* Draws the Nitro blast's full-screen flash: grey 0x80 added over the whole frame. */
void func_L01_00360A00(void) {
    func_003A9440(66, 72);
    func_0038AF30(0, D_001CFEC0[0xA9], 0, D_001CFEC0[0xA8], (s32)0x80808080);
}
/* localdecomp:end func_L01_00360A00 */

/* localdecomp:start func_L01_00360A48 */
#include "vu0.h"
typedef struct {
    u8 pad00[0x18];
    f32 size;
    u8 pad1C[0x14];
    f32 turn;
    f32 progress;
} S_00360A48;
typedef struct {
    vu0_v4 p[4];
    s32 c40, c44, c48, c4C;
    f32 uv[4][2];
    long tag0, texture, tag1, tag2;
} Strip_00360A48;
typedef struct { u8 p0; u8 kind; u8 pad[0xEE]; } Gun_00360A48;
extern f32 D_L01_001DD718;
extern f32 D_L01_001DD71C;
extern f32 D_L01_001DD720;
extern f32 D_L01_001DD724;
extern f32 D_L01_001DD728;
extern f32 D_L01_001DD72C;
__asm__(".extern D_L01_001DD718, 4");
__asm__(".extern D_L01_001DD71C, 4");
__asm__(".extern D_L01_001DD720, 4");
__asm__(".extern D_L01_001DD724, 4");
__asm__(".extern D_L01_001DD728, 4");
__asm__(".extern D_L01_001DD72C, 4");
extern u8 D_L01_001E2A40[];
extern u8 D_001A4EC0[];

/* Draws the Nitro blast's implosion: spinning billboards and glows colored by the gun's level
   and, when the camera is more than 6 u away, a fan of 32 triangles that redraws the screen
   behind it with its texture coordinates pulled inwards, then a tint pass. */
void func_L01_00360A48(u8 *blast) {
    extern u8 D_00142637[];
    extern Gun_00360A48 D_L01_002C5600_00360A48[];
    extern f32 func_003824E0(f32, f32);
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern void func_003D9508(void *, s32, s32, s32, f32, f32, f32);
    extern void func_L01_0040AAC8(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, s32);
    extern f32 func_L01_0040E548(void *, void *);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_0038CE90(void *, void *, void *);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_003D93B0(void *, s32, s32, s32);
    extern void func_003D2DA0(void *, s32, s32);
    extern void func_003A9440_00360A48(s32, unsigned long);
    extern void func_00389478(void *, f32 *, f32 *);
    vu0_v4 offset;
    vu0_v4 to_camera;
    vu0_v4 up_axis;
    vu0_v4 side_axis;
    vu0_v4 fan_centre;
    vu0_v4 apex;
    vu0_v4 previous_rim;
    vu0_v4 rim_point;
    vu0_v4 scratch;
    Strip_00360A48 packet;
    S_00360A48 *vars;
    s32 second_colour, dark_colour, glow_colour_a, glow_colour_b, glow_colour_c;
    s32 gun_level;
    f32 camera_dist2, progress, bulge, b, pinch, angle, sine, cosine;
    f32 *px, *py;
    u8 *centre;
    u8 *pp;
    s32 i, j, k;

    dark_colour = 0x7F400505;
    second_colour = 0x7F200505;
    glow_colour_a = 0x35FF0032;
    glow_colour_b = 0x35804020;
    glow_colour_c = 0x357F2020;
    vars = *(S_00360A48 **)(blast + 0x68);
    D_L01_001DD718 = func_0038DAB8(D_L01_001DD718, func_003824E0(-1.0f, -2.0f) * 0.017453292f);
    D_L01_001DD724 = func_0038DAB8(D_L01_001DD724, func_003824E0(-2.0f, -4.0f) * 0.017453292f);
    D_L01_001DD71C = func_0038DAB8(D_L01_001DD71C, func_003824E0(-1.0f, -3.0f) * 0.017453292f);
    D_L01_001DD728 = func_0038DAB8(D_L01_001DD728, func_003824E0(-3.0f, -5.0f) * 0.017453292f);
    D_L01_001DD720 = func_0038DAB8(D_L01_001DD720, func_003824E0(-1.0f, -3.0f) * 0.017453292f);
    D_L01_001DD72C = func_0038DAB8(D_L01_001DD72C, func_003824E0(-1.0f, -4.0f) * 0.017453292f);
    gun_level = ((Gun_00360A48 *)(D_00142637[0] * sizeof(Gun_00360A48) + (s32)D_L01_002C5600_00360A48))->kind;
    if (gun_level == 2) {
        dark_colour = 0x7F050510;
        second_colour = 0x7F050520;
        glow_colour_a = 0x35104080;
        glow_colour_b = 0x35204080;
        glow_colour_c = 0x354080FF;
    } else if (gun_level == 3) {
        dark_colour = 0x7F050540;
        second_colour = 0x7F050520;
        glow_colour_a = 0x3532007F;
        glow_colour_b = 0x35204080;
        glow_colour_c = 0x3520207F;
    }
    centre = blast + 0x10;
    func_003D9508(centre, 0x49, dark_colour, 0, vars->size * 1.2f * 2.0f, 0.01f, D_L01_001DD728);
    func_003D9508(centre, 0x49, second_colour, 0, vars->size * 1.1f * 2.0f, 0.01f, -D_L01_001DD72C);
    func_003D9508(centre, 0x49, dark_colour, 0, vars->size * 0.9f * 2.0f, 0.01f, D_L01_001DD724);
    func_003D9508(centre, 0x49, second_colour, 0, vars->size * 2.0f, 0.01f, -D_L01_001DD724);
    func_003D9508(centre, 0x4A, dark_colour, 0, vars->size * 1.2f * 2.0f, 0.01f, -D_L01_001DD728);
    func_003D9508(centre, 0x4A, second_colour, 0, vars->size * 1.1f * 2.0f, 0.01f, D_L01_001DD72C);
    func_003D9508(centre, 0x4A, dark_colour, 0, vars->size * 0.9f * 2.0f, 0.01f, -D_L01_001DD724);
    func_003D9508(centre, 0x4A, second_colour, 0, vars->size * 2.0f, 0.01f, D_L01_001DD724);
    func_L01_0040AAC8(centre, 0x47, 0x48, glow_colour_a, vars->size * 1.4f * 2.0f, 1.0f, 1.0f, D_L01_001DD718, -D_L01_001DD724, 0.0f, 0);
    func_L01_0040AAC8(centre, 0x47, 0x48, glow_colour_b, vars->size * 1.4f * 2.0f, 1.0f, 1.0f, -D_L01_001DD71C, D_L01_001DD728, 0.05f, 0);
    func_L01_0040AAC8(centre, 0x47, 0x48, glow_colour_c, vars->size * 1.4f * 2.0f, 1.0f, 1.0f, D_L01_001DD720, -D_L01_001DD72C, 0.1f, 0);
    camera_dist2 = func_L01_0040E548(D_L01_001E2A40, centre);
    if (36.0f < camera_dist2) {
        progress = vars->progress;
        if (1.0f < progress) {
            vars->progress = 1.0f;
        } else if (progress < 0.0f) {
            vars->progress = 0.0f;
        }
        bulge = func_0038D098(progress * 3.1415927f);
        vec_sub_ba(&to_camera, D_L01_001E2A40, blast + 0x10);
        pinch = (1.0f - bulge) * 0.5f * 0.6f;
        func_0038CF68(&to_camera, &to_camera, vars->progress + 2.0f);
        func_0038CF68(&side_axis, D_001A4EC0, 1.0f);
        func_0038CE90(&side_axis, &to_camera, &side_axis);
        func_0038CF68(&side_axis, &side_axis, vars->progress + 2.0f);
        func_0038CE90(&up_axis, &side_axis, &to_camera);
        func_0038CF68(&up_axis, &up_axis, vars->progress + 1.0f);
        func_0038CF68(&offset, &side_axis, -0.5f);
        vec_add_ba(&fan_centre, blast + 0x10, &offset);
        vec_add_ba(&apex, &fan_centre, &to_camera);
        func_0038CE20(&offset, &to_camera, 0.5f);
        vec_add_ab(&fan_centre, &fan_centre, &to_camera);
        vars->turn = func_0038DAB8(vars->turn, 0.0558505394f);
        angle = vars->turn;
        i = 0;
        do {
            rim_point = fan_centre;
            sine = func_0038D098(angle);
            cosine = func_0038D0B0(angle);
            if (sine != 0.0f) {
                func_0038CE20(&scratch, &side_axis, sine);
                vec_add_ab(&rim_point, &rim_point, &scratch);
            }
            if (cosine != 0.0f) {
                func_0038CE20(&scratch, &up_axis, cosine);
                vec_add_ab(&rim_point, &rim_point, &scratch);
            }
            if (i != 0) {
                func_003D93B0(&packet, 0x4D, 1, 0x80);
                packet.tag2 = 0x800000004AL;
                packet.p[0] = previous_rim;
                packet.p[1] = rim_point;
                packet.c40 = packet.c44 = packet.c48 = packet.c4C = 0x80808080;
                packet.uv[0][0] = 0.0f;
                packet.uv[0][1] = 0.0f;
                packet.uv[1][0] = 1.0f;
                packet.uv[1][1] = 0.0f;
                packet.uv[2][0] = 0.0f;
                packet.uv[2][1] = 1.0f;
                packet.uv[3][0] = 1.0f;
                packet.uv[3][1] = 1.0f;
                packet.p[2] = apex;
                packet.p[3] = apex;
                func_003A9440_00360A48(0x47, 0x31001);
                func_003D2DA0(&packet, 0, 0);
                for (j = 0; j < 4; j++) {
                    func_00389478(&packet.p[j], &packet.uv[j][0], &packet.uv[j][1]);
                }
                scratch.x = (packet.uv[0][0] + packet.uv[1][0]) * 0.5f;
                scratch.y = (packet.uv[0][1] + packet.uv[1][1]) * 0.5f;
                for (k = 0; k < 2; k++) {
                    packet.uv[2 + k][0] += (scratch.x - packet.uv[2 + k][0]) * pinch;
                    packet.uv[2 + k][1] += (scratch.y - packet.uv[2 + k][1]) * pinch;
                }
                func_003D93B0(&packet, -1, 1, 0x80);
                packet.tag0 = 5;
                packet.tag2 = 0x8000000054L;
                func_003A9440_00360A48(0x47, 0x53001);
                func_003D2DA0(&packet, 0, 0);
                func_003A9440_00360A48(0x47, 0x5360B);
            }
            previous_rim = rim_point;
            angle = func_0038DAB8(angle, 0.19634955f);
            i++;
        } while (i < 33);
    }
}
/* localdecomp:end func_L01_00360A48 */

/* localdecomp:start func_L01_003612E0 */
extern f32 D_L01_0028C6B0[][3];
extern s32 D_L01_0028C8A8[];
extern f32 D_L01_0028C950[];
extern void func_003A9440_003612E0(s32, unsigned long);
extern long func_00389598(s32);
extern void func_0038C750(void);
extern f32 func_0038DB48(f32);
extern f32 func_0038D098(f32);
extern void func_00382760(void *, f32, f32, f32);
extern void func_0038D028(void *, void *, void *);
extern void func_003D3A24(s32, void *, void *, void *, s32);

/* Draws a textured band of a sphere: 20 segments spanning the given sweep of yaw between two
   pitch angles (all in degrees), placed by matrix, in one color, added when blend is set. */
void func_L01_003612E0(s128 *matrix, f32 sweep_degrees, f32 pitch_low, f32 pitch_high, s32 texture, f32 unused, s32 colour, s32 additive)
{
    S_38C110v direction;
    S_38C110v point;
    f32 step, angle, t, u, radians_per_degree, segments;
    s32 i;

    func_003A9440_003612E0(8, 0);
    func_003A9440_003612E0(20, 0xFF9000000260UL);
    func_003A9440_003612E0(71, 0x513F1);
    func_003A9440_003612E0(6, func_00389598(texture));
    if (additive) {
        func_003A9440_003612E0(66, 0x8000000048UL);
    } else {
        func_003A9440_003612E0(66, 0x8000000041UL);
    }
    radians_per_degree = 0.017453292f;
    func_0038C750();
    segments = 20.0f;
    step = sweep_degrees * radians_per_degree / segments;
    for (i = 0; i < 42; i += 2) {
        t = i / 2;
        angle = func_0038DB48(t * step);
        func_0038D098(angle);
        u = t / segments;
        D_L01_0028C8A8[i] = colour;
        D_L01_0028C8A8[i + 1] = colour;
        D_L01_0028C950[i * 2] = u;
        D_L01_0028C950[i * 2 + 1] = 0.0f;
        D_L01_0028C950[i * 2 + 2] = u;
        D_L01_0028C950[i * 2 + 3] = 1.0f;
        func_00382760(&direction, 1.0f, angle, pitch_low * radians_per_degree);
        direction.w = 1.0f;
        func_0038D028(&point, &direction, matrix);
        D_L01_0028C6B0[i][0] = point.x;
        D_L01_0028C6B0[i][1] = point.y;
        D_L01_0028C6B0[i][2] = point.z;
        func_00382760(&direction, 1.0f, angle, pitch_high * radians_per_degree);
        direction.w = 1.0f;
        func_0038D028(&point, &direction, matrix);
        D_L01_0028C6B0[i + 1][0] = point.x;
        D_L01_0028C6B0[i + 1][1] = point.y;
        D_L01_0028C6B0[i + 1][2] = point.z;
    }
    func_003D3A24(42, D_L01_0028C6B0, D_L01_0028C8A8, D_L01_0028C950, 1);
}
/* localdecomp:end func_L01_003612E0 */

/* localdecomp:start func_L01_00361568 */


extern void func_0038D328(s128 *, S_38C110v *);
extern void func_0038D640(s128 *, void *, s128 *);
extern void func_0038CE20(s128 *, s128 *, f32);
extern void func_L01_003612E0(s128 *, f32, f32, f32, s32, f32, s32, s32);

/* Draws a sphere band (func_L01_003612E0) at center, turned by roll about the z axis of the
   given matrix and scaled, added. */
void func_L01_00361568(S_38C110v *centre, void *orientation, s32 texture, f32 roll, f32 scale, f32 pitch_low, f32 pitch_high, f32 unused, s32 colour, f32 sweep_degrees) {
    S_38C110v angles;
    s128 roll_matrix[4];
    s128 matrix[4];

    angles.x = 0.0f;
    angles.y = 0.0f;
    angles.z = roll;
    angles.w = 1.0f;
    func_0038D328(roll_matrix, &angles);
    func_0038D640(matrix, orientation, roll_matrix);
    func_0038CE20(&matrix[0], &matrix[0], scale);
    func_0038CE20(&matrix[1], &matrix[1], scale);
    func_0038CE20(&matrix[2], &matrix[2], scale);
    *(S_38C110v *)&matrix[3] = *centre;
    func_L01_003612E0(matrix, sweep_degrees, pitch_low, pitch_high, texture, unused, colour, 1);
}
/* localdecomp:end func_L01_00361568 */

#include "vu0.h"
/* localdecomp:start func_L01_00361690 */
extern u8 D_00142637[];
typedef struct { u8 pad0; u8 active; u8 pad2[238]; } Row_00361690;
extern Row_00361690 D_L01_002C5600_00361690[];
extern u8 *D_001A71A0[];
__asm__(".extern D_L01_001DD718, 4");
extern f32 D_L01_001DD718;
__asm__(".extern D_L01_001DD724, 4");
extern f32 D_L01_001DD724;
__asm__(".extern D_L01_001DD71C, 4");
extern f32 D_L01_001DD71C;
__asm__(".extern D_L01_001DD728_00361690, 4");
extern f32 D_L01_001DD728_00361690;
__asm__(".extern D_L01_001DD720, 4");
extern f32 D_L01_001DD720;
__asm__(".extern D_L01_001DD72C, 4");
extern f32 D_L01_001DD72C;
__asm__(".extern D_L01_001DD70C, 4");
extern f32 D_L01_001DD70C;
extern f32 D_L01_001E1AA0;
extern f32 D_L01_001E1AA4;
__asm__(".extern D_L01_001E1AA8, 4");
extern f32 D_L01_001E1AA8;
__asm__(".extern D_L01_001E1AAC, 4");
extern f32 D_L01_001E1AAC;
__asm__(".extern D_L01_001E1AB0, 4");
extern f32 D_L01_001E1AB0;
extern f32 D_L01_001E1AB4;
/* Advances the Nitro blast's six billboard spin angles and, from the gun's V2, draws six
   spinning sphere bands round the blast, turned along the line from the hero and fading with the
   blast timer. */
void func_L01_00361690(u8 *blast) {
    extern f32 func_003824E0(f32, f32);
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038CED8(f32 *);
    extern f32 func_0038D160(f32, f32);
    extern void func_L01_00361568(S_38C110v *, void *, s32, f32, f32, f32, f32, f32, s32, f32);
    s128 matrix[4];
    S_38C110v rotation, from_hero;
    u8 *vars=*(u8 **)(blast+0x68);
    s32 colour;
    D_L01_001DD718=func_0038DAB8(D_L01_001DD718,func_003824E0(-1.0f,-2.0f)*0.017453292f);
    D_L01_001DD724=func_0038DAB8(D_L01_001DD724,func_003824E0(-2.0f,-4.0f)*0.017453292f);
    D_L01_001DD71C=func_0038DAB8(D_L01_001DD71C,func_003824E0(-1.0f,-3.0f)*0.017453292f);
    D_L01_001DD728_00361690=func_0038DAB8(D_L01_001DD728_00361690,func_003824E0(-3.0f,-5.0f)*0.017453292f);
    D_L01_001DD720=func_0038DAB8(D_L01_001DD720,func_003824E0(-1.0f,-3.0f)*0.017453292f);
    D_L01_001DD72C=func_0038DAB8(D_L01_001DD72C,func_003824E0(-1.0f,-4.0f)*0.017453292f);
    if (((Row_00361690 *)((u32)D_00142637[0] * 240 + (u32)D_L01_002C5600_00361690))->active) {
        vec_sub_ab(&from_hero, blast + 0x10, D_001A71A0[0] + 0x10);
        blast+=0x10;
        rotation.x=0.0f;
        rotation.y=func_0038D160(func_0038CED8((f32 *)&from_hero),from_hero.z)+-0.34906584f;
        rotation.z=func_0038D160(from_hero.x,from_hero.y);
        rotation.w=1.0f;
        func_0038D328(matrix,&rotation);
        colour=(*(s32 *)(vars+0x1C)*14 << 24)|0x608070;
        D_L01_001E1AA0=func_0038DAB8(D_L01_001E1AA0,0.1221730486f);
        func_L01_00361568((S_38C110v *)blast,matrix,29,D_L01_001E1AA0,D_L01_001DD70C*1.5f*0.2f,25.0f,35.0f,0.0f,colour,180.0f);
        D_L01_001E1AA4=func_0038DAB8(D_L01_001E1AA4,0.2094395161f);
        func_L01_00361568((S_38C110v *)blast,matrix,29,D_L01_001E1AA4,D_L01_001DD70C*1.7f*0.2f,10.0f,20.0f,0.0f,colour,180.0f);
        D_L01_001E1AA8=func_0038DAB8(D_L01_001E1AA8,0.2967059612f);
        func_L01_00361568((S_38C110v *)blast,matrix,29,D_L01_001E1AA8,D_L01_001DD70C*2.0f*0.2f,-2.0f,7.0f,0.0f,colour,180.0f);
        D_L01_001E1AAC=func_0038DAB8(D_L01_001E1AAC,0.3316125572f);
        func_L01_00361568((S_38C110v *)blast,matrix,29,D_L01_001E1AAC,D_L01_001DD70C*1.8f*0.2f,-5.0f,-10.0f,0.0f,colour,180.0f);
        D_L01_001E1AB0=func_0038DAB8(D_L01_001E1AB0,0.2792526782f);
        func_L01_00361568((S_38C110v *)blast,matrix,29,D_L01_001E1AB0,D_L01_001DD70C*1.7f*0.2f,-12.0f,-18.0f,0.0f,colour,180.0f);
        D_L01_001E1AB4=func_0038DAB8(D_L01_001E1AB4,0.2094395161f);
        func_L01_00361568((S_38C110v *)blast,matrix,29,D_L01_001E1AB4,D_L01_001DD70C*1.5f*0.2f,5.0f,15.0f,0.0f,colour,180.0f);
    }
}
/* localdecomp:end func_L01_00361690 */

/* localdecomp:start func_L01_00361AC0 */
#include "vu0.h"
__asm__(".extern D_L01_001DD730, 4");
__asm__(".extern D_L01_001DD734, 4");
__asm__(".extern D_L01_001DD738, 4");
__asm__(".extern D_L01_001DD73C, 4");
__asm__(".extern D_L01_001DD740, 4");
__asm__(".extern D_L01_001DD744, 4");
__asm__(".extern D_L01_001DD748, 4");
__asm__(".extern D_L01_001DD704, 4");
typedef struct {
    S_38C110v p[4];
    s32 c40,c44,c48,c4C;
    f32 uv[4][2];
    unsigned long tag0, texture, tag1, tag2;
} Strip_00361AC0;
extern s32 D_L01_001DD730, D_L01_001DD734, D_L01_001DD738, D_L01_001DD73C, D_L01_001DD740, D_L01_001DD744;
extern s32 D_L01_001DD748;
extern f32 D_L01_001DD704;
extern u8 D_00142637[];
typedef struct { u8 p0; u8 kind; u8 pad[0xEE]; } Gun_00361AC0;
extern Gun_00361AC0 D_L01_002C5600[];
extern s16 D_L01_002B3080[][8];
extern S_38C110v D_L01_002B2B80[];
extern f32 D_L01_002B3480[][2];
extern f32 D_L01_002B3484[][2];
typedef struct { u8 pad[0x25C0]; u8 *moby; } Hero_00361AC0;
extern Hero_00361AC0 D_001A4BE0_00361AC0;
/* Draws the wider of the Nitro blast dome's two meshes: 64 quads from a shared table, scaled to
   twice the radius (a quarter in height), turned by the hero's matrix and placed at the blast.
   It also picks the dome color from the gun's level. */
void func_L01_00361AC0(u8 *blast) {
    extern long func_00389598(s32);
    extern void func_003C5180(void *, void *, s32);
    extern void func_0038CE20(s128 *, s128 *, f32);
    extern void func_0038D000(void *, void *, void *);
    extern void func_003D2DA0(void *, void *, s32);
    Strip_00361AC0 strip;
    S_38C110v basis[3];
    S_38C110v lift;
    s32 i,j;
    f32 *u0,*v0;
    u8 *vars=*(u8 **)(blast+0x68);
    strip.texture=func_00389598(D_L01_001DD744);
    strip.tag1=0xFF9000000260UL;
    strip.tag2=(long)D_L01_001DD730 | ((long)D_L01_001DD734<<2) | ((long)D_L01_001DD738<<4) | ((long)D_L01_001DD73C<<6) | ((long)D_L01_001DD740<<32);
    qzero(&basis[0]); qzero(&basis[1]); qzero(&basis[2]);
    strip.tag0=0;
    basis[0].x=*(f32 *)(vars+0x24)+*(f32 *)(vars+0x24);
    basis[1].y=*(f32 *)(vars+0x24)+*(f32 *)(vars+0x24);
    basis[2].z=*(f32 *)(vars+0x24)*0.25f;
    {
        s32 gun_level=((Gun_00361AC0 *)(D_00142637[0]*sizeof(Gun_00361AC0)+(s32)D_L01_002C5600))->kind;
        if(gun_level==1) D_L01_001DD748=0x300505;
        else if(gun_level==2) D_L01_001DD748=0x204080;
        else if(gun_level==3) D_L01_001DD748=0x204080;
    }
    strip.c40=strip.c44=strip.c48=strip.c4C=D_L01_001DD748+(*(s32 *)(vars+0x20)<<24);
    func_003C5180(vars,&lift,1);
    func_0038CE20((s128 *)&lift,(s128 *)&lift,0.25f);
    u0=&strip.uv[0][0];
    v0=&strip.uv[0][1];
    for(i=0;i<64;) {
        s32 next=i+1;
        s16 *quad=&D_L01_002B3080[i][0];
        S_38C110v *corner=strip.p;
        f32 *v=v0;
        f32 *u=u0;
        for(j=3;j>=0;j--) {
            s32 uv_index=quad[1];
            func_0038CE20((s128 *)corner,(s128 *)&D_L01_002B2B80[quad[0]],D_L01_001DD704);
            *u=D_L01_002B3480[uv_index][0];
            *v=D_L01_002B3484[uv_index][0];
            func_0038D000(corner,corner,basis);
            func_0038D000(corner,corner,D_001A4BE0_00361AC0.moby+0xC0);
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0\n\tlqc2 $vf2, %0\n\tlqc2 $vf1, %3\n\tvadd.xyz $vf2, $vf2, $vf1\n\tsqc2 $vf2, %0"
                : "=m"(*corner) : "m"(*corner),"m"(*(S_38C110v *)vars),"m"(lift) : "vf1", "vf2");
            quad+=2; v+=2; u+=2; corner++;
        }
        func_003D2DA0(&strip,0,0);
        i=next;
    }
}
/* localdecomp:end func_L01_00361AC0 */

/* localdecomp:start func_L01_00361D60 */
#include "vu0.h"
__asm__(".extern D_L01_001DD730, 4");
__asm__(".extern D_L01_001DD734, 4");
__asm__(".extern D_L01_001DD738, 4");
__asm__(".extern D_L01_001DD73C, 4");
__asm__(".extern D_L01_001DD740, 4");
__asm__(".extern D_L01_001DD744, 4");
__asm__(".extern D_L01_001DD748, 4");
__asm__(".extern D_L01_001DD704, 4");
typedef struct {
    S_38C110v p[4];
    s32 c40,c44,c48,c4C;
    f32 uv[4][2];
    unsigned long tag0, texture, tag1, tag2;
} Strip_00361D60;
extern s32 D_L01_001DD730, D_L01_001DD734, D_L01_001DD738, D_L01_001DD73C, D_L01_001DD740, D_L01_001DD744;
extern s32 D_L01_001DD748;
extern f32 D_L01_001DD704;
extern s16 D_L01_002B3080[][8];
extern S_38C110v D_L01_002B2B80[];
extern f32 D_L01_002B3480[][2];
extern f32 D_L01_002B3484[][2];
typedef struct { u8 pad[0x25C0]; u8 *moby; } Hero_00361D60;
extern Hero_00361D60 D_001A4BE0_00361D60;
/* Draws the narrower of the Nitro blast dome's two meshes: the same 64 quads at the radius
   itself (an eighth in height), in the color the wider mesh picked. */
void func_L01_00361D60(u8 *blast) {
    extern long func_00389598(s32);
    extern void func_003C5180(void *, void *, s32);
    extern void func_0038CE20(s128 *, s128 *, f32);
    extern void func_0038D000(void *, void *, void *);
    extern void func_003D2DA0(void *, void *, s32);
    Strip_00361D60 strip;
    S_38C110v basis[3];
    S_38C110v lift;
    s32 i,j;
    f32 *u0,*v0;
    u8 *vars=*(u8 **)(blast+0x68);
    strip.texture=func_00389598(D_L01_001DD744);
    strip.tag1=0xFF9000000260UL;
    strip.tag2=(long)D_L01_001DD730 | ((long)D_L01_001DD734<<2) | ((long)D_L01_001DD738<<4) | ((long)D_L01_001DD73C<<6) | ((long)D_L01_001DD740<<32);
    qzero(&basis[0]); qzero(&basis[1]); qzero(&basis[2]);
    strip.tag0=0;
    basis[0].x=*(f32 *)(vars+0x24);
    basis[1].y=*(f32 *)(vars+0x24);
    basis[2].z=*(f32 *)(vars+0x24)*0.125f;
    strip.c40=strip.c44=strip.c48=strip.c4C=D_L01_001DD748+(*(s32 *)(vars+0x20)<<24);
    func_003C5180(vars,&lift,1);
    func_0038CE20((s128 *)&lift,(s128 *)&lift,0.25f);
    u0=&strip.uv[0][0];
    v0=&strip.uv[0][1];
    for(i=0;i<64;) {
        s32 next=i+1;
        s16 *quad=&D_L01_002B3080[i][0];
        S_38C110v *corner=strip.p;
        f32 *v=v0;
        f32 *u=u0;
        for(j=3;j>=0;j--) {
            s32 uv_index=quad[1];
            func_0038CE20((s128 *)corner,(s128 *)&D_L01_002B2B80[quad[0]],D_L01_001DD704);
            *u=D_L01_002B3480[uv_index][0];
            *v=D_L01_002B3484[uv_index][0];
            func_0038D000(corner,corner,basis);
            func_0038D000(corner,corner,D_001A4BE0_00361D60.moby+0xC0);
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0\n\tlqc2 $vf2, %0\n\tlqc2 $vf1, %3\n\tvadd.xyz $vf2, $vf2, $vf1\n\tsqc2 $vf2, %0"
                : "=m"(*corner) : "m"(*corner),"m"(*(S_38C110v *)vars),"m"(lift) : "vf1", "vf2");
            quad+=2; v+=2; u+=2; corner++;
        }
        func_003D2DA0(&strip,0,0);
        i=next;
    }
}
/* localdecomp:end func_L01_00361D60 */

/* localdecomp:start func_L01_00361FA8 */
typedef struct {
    vu0_v4 velocity;
    u8 p10[0x20];
    vu0_v4 surface_normal;
    u8 p40[4];
    s32 curve_slot;
    s32 timer;
    s32 fuse;
    s32 eruptor;
    s32 w54;
    s32 w58;
} S_00361FA8;
typedef struct { u8 pad[0x25C0]; u8 *moby; } Hero_00361FA8;
extern Hero_00361FA8 D_001A4BE0_00361FA8;
extern u8 *D_L01_001EAA18[];
extern s32 D_001D545C;
extern u8 D_L01_001DAFF0;
extern u8 D_L01_001EAA00_00361FA8[];
extern u8 D_L01_001EAA20[];
extern u8 D_L01_001EAA40[];
extern u8 D_L01_001DD750[8];
__asm__(".extern D_L01_001DD750, 8");
extern s32 D_L01_001E10F8_00361FA8;
__asm__(".extern D_L01_001E10F8_00361FA8, 4");
extern void func_L01_004471A8_00361FA8(void *, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_L01_004C7D98_00361FA8(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D098(f32);
extern void func_0038D810(void *, void *);
extern void func_0038D5F0(void *, void *, void *);
extern void func_L01_004C8688_00361FA8(s32, void *, s32);
extern void func_L01_004C7D40_00361FA8(void *, void *, f32);
extern s32 func_L01_004CB2D8(void);
extern void func_L01_004CAB30(void *, void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_003C4B50();
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_0040E790_00361FA8(void *, void *, void *);
extern s32 func_L01_003FB640_00361FA8(void *, s32, void *, f32);
extern f32 func_L01_0040E570_00361FA8(void *, void *);
extern s32 func_0038CAD0(void *);
extern f32 func_003824E0(f32, f32);
extern void *func_L01_0035F340_00361FA8(s32, void *, void *, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);
extern void *func_L01_0038B9A8_00361FA8(void *, void *, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);
extern void func_003A52A0(s32, s32, s32);
extern void func_003C2880(void *);

/* Updates a Nitro charge. It flies and tumbles, bounces off the world and goes off a few frames
   later, or goes off at once on an enemy; going off spawns the blast (the Eruptor's for a
   charged shot) and removes the charge. */
void func_L01_00361FA8(u8 *charge) {
    S_00361FA8 *vars;
    vu0_v4 previous_position;
    vu0_v4 *previous_ptr;
    vu0_v4 up;
    vu0_v4 charge_up;
    vu0_v4 turn_quat;
    vu0_v4 turn_axis;
    vu0_v4 matrix[4];
    vu0_v4 ground_point;
    u8 *hero;
    u8 *struck;
    u8 *collision;
    f32 turn_angle;
    f32 distance2;
    s32 struck_class;
    s32 idx;

    vars = *(S_00361FA8 **)(charge + 0x68);
    func_L01_004471A8_00361FA8(charge, 0.75f);
    switch (charge[0x20]) {
    case 0:
        *(f32 *)(charge + 0xF0) = func_0038DAB8(*(f32 *)(charge + 0xF0), 0.08377581f);
        *(f32 *)(charge + 0xF4) = func_0038DAB8(*(f32 *)(charge + 0xF4), 0.22689281f);
        func_L01_004C7D98_00361FA8(charge + 0x10, &up);
        func_0038CF68(&charge_up, charge + 0xE0, 1.0f);
        func_0038CE90(&turn_axis, &charge_up, &up);
        turn_angle = func_0038CE68(&charge_up, &up) * 0.5f;
        func_0038CE20((s128 *)&turn_quat, (s128 *)&turn_axis, func_0038D0B0(turn_angle));
        turn_quat.w = func_0038D098(turn_angle);
        func_0038D810(&turn_quat, matrix);
        func_0038D5F0(charge + 0xC0, matrix, charge + 0xC0);
        previous_ptr = &previous_position;
        *previous_ptr = *(vu0_v4 *)(charge + 0x10);
        vec_add_ab(charge + 0x10, charge + 0x10, vars);
        func_L01_004C8688_00361FA8(vars->curve_slot, vars, 0);
        func_L01_004C7D40_00361FA8(charge + 0x10, vars, 0.0048f);
        if (func_L01_004CB2D8() != 0) {
            func_L01_004CAB30(charge + 0x10, charge + 0x10);
        }
        *(s32 *)(D_001A4BE0_00361FA8.moby + 0x98) = 0;
        if (func_003D3CB0(previous_ptr, charge + 0x10, 0, charge, 0) != 0) {
            struck = D_L01_001EAA18[0];
            if (struck == 0) {
                goto l23c;
            }
            struck_class = *(s16 *)(struck + 0xAA);
            if (struck_class == 0x1865 || struck_class == 0 || struck_class == 0x1885) {
                func_L01_004450F0(charge, 0, -1);
            } else {
                if (func_003C4B50(struck) != 0) {
                    goto l23c;
                }
                func_L01_004450F0(charge, 1, -1);
            }
            goto l274;
l23c:
            func_L01_004450F0(charge, 2, -1);
            vars->fuse = 8;
            vars->surface_normal = *(vu0_v4 *)D_L01_001EAA40;
            func_L01_0040E790_00361FA8(vars, vars, &vars->surface_normal);
        }
l274:
        hero = D_001A4BE0_00361FA8.moby;
        *(s32 *)(hero + 0x98) = *(s32 *)(*(u8 **)(hero + 0x24) + 0x10);
        if (func_L01_003FB640_00361FA8(charge + 0x10, 0, D_001A4BE0_00361FA8.moby, 1.5f) != 0) {
            collision = D_L01_001EAA00_00361FA8;
            struck = *(u8 **)(collision + 0x18);
            if (struck != 0 && func_003C4B50(struck) == 0) {
                struck = *(u8 **)(collision + 0x18);
                if (struck != 0 && *(u8 **)(struck + 0x24) != 0 && *(u8 *)(*(u8 **)(struck + 0x24) + 0x46) == 5) {
                    if (*(s16 *)(struck + 0xAA) != 0x1AE6) {
                        func_L01_004450F0(charge, 1, -1);
                    }
                }
            }
        }
        /* On level 5 the charge also goes off at z 32.5 or lower, or more than 20 u from
           D_L01_001DD750. */
        if (D_L01_001DAFF0 != 0) {
            if (D_001D545C == 5) {
                if (*(f32 *)(charge + 0x18) <= 32.5f) {
                    func_L01_004450F0(charge, 1, -1);
                } else {
                    distance2 = func_L01_0040E570_00361FA8(D_L01_001DD750, charge + 0x10);
                    if (400.0f < distance2) {
                        func_L01_004450F0(charge, 1, -1);
                    }
                }
            }
        }
        func_L01_004C7D98_00361FA8(charge + 0x10, &matrix[3]);
        func_0038CF68(&matrix[3], &matrix[3], -1.0f);
        vec_add_ab(&matrix[3], charge + 0x10, &matrix[3]);
        func_0038CAD0(&vars->timer);
        if (vars->timer < 10) {
            if (func_003D3CB0(charge + 0x10, &matrix[3], 0, charge, 0) != 0) {
                func_L01_004450F0(charge, 1, -1);
            }
        }
        break;
    case 2:
        if (func_0038CAD0(&vars->fuse) == 0) {
            vec_add_ab(charge + 0x10, charge + 0x10, vars);
            func_L01_004C8688_00361FA8(vars->curve_slot, vars, 0);
            func_L01_004C7D40_00361FA8(charge + 0x10, vars, 0.0048f);
            func_L01_004CAB30(charge + 0x10, charge + 0x10);
        } else {
            func_L01_004450F0(charge, 1, -1);
        }
        break;
    case 1:
        func_L01_004C7D98_00361FA8(charge + 0x10, &ground_point);
        func_0038CF68(&ground_point, &ground_point, -20.0f);
        vec_add_ba(&ground_point, &ground_point, charge + 0x10);
        if (func_003D3CB0(charge + 0x10, &ground_point, 2, charge, 0) != 0) {
            ground_point = *(vu0_v4 *)D_L01_001EAA20;
        }
        if (vars->eruptor == 0) {
            func_L01_0035F340_00361FA8(vars->w54, charge + 0x10, &ground_point, 0x18, 0x41, 0x1AFF2020, 0x1AFF2020, 0xFF2020, 0xFF2020, 100, vars->w58,
                                       func_003824E0(0.017453294f, 0.03490659f), 0.09f, 5.0f, 1.5f);
        } else {
            func_L01_0038B9A8_00361FA8(charge + 0x10, &ground_point, vars, 0x18, 0x41, 0x1AFF2020, 0x1AFF2020, 0xFF2020, 0xFF2020, 100,
                                       func_003824E0(0.017453294f, 0.03490659f), 0.09f, 5.0f, 1.5f);
        }
        func_003A52A0(0, 0, (s32)charge);
        D_L01_001E10F8_00361FA8 = 0;
        func_003C2880(charge);
        break;
    case 3:
        D_L01_001E10F8_00361FA8 = 0;
        func_003C2880(charge);
        break;
    }
}
/* localdecomp:end func_L01_00361FA8 */

/* localdecomp:start func_L01_00362600 */
/* Sets a Nitro charge's state to 3, so that its next update removes it without going off. */
void func_L01_00362600(u8 *charge) {
    charge[32] = 3;
}
/* localdecomp:end func_L01_00362600 */

/* localdecomp:start func_L01_00362610 */
typedef struct {
    s128 velocity;        /* 0x00 */
    u8 pad_10[0x40 - 0x10];
    s32 ticks;            /* 0x40 */
    u8 pad_44[4];
    s32 timer;            /* 0x48 */
    u8 pad_4C[4];
    s32 eruptor;          /* 0x50: the Nitro Eruptor's charge (1) */
    void *target;         /* 0x54 */
    s32 flag_58;          /* 0x58 */
} NitroVars_362610;

typedef struct {
    u8 pad_0[0x10];
    s128 position;        /* 0x10 */
    u8 state;             /* 0x20 */
    u8 pad_21[0x24 - 0x21];
    u8 *pclass;           /* 0x24 */
    u8 pad_28[0x2C - 0x28];
    f32 scale;            /* 0x2C */
    u8 update_dist;       /* 0x30: names for 0x30-0x32 from Horizon Private Server's libuya */
    u8 drawn;             /* 0x31 */
    s16 draw_dist;        /* 0x32 */
    u8 pad_34[0x68 - 0x34];
    NitroVars_362610 *vars; /* 0x68 */
    u8 pad_6C[0xF0 - 0x6C];
    f32 rotation[4];      /* 0xF0 */
} NitroMoby_362610;

extern NitroMoby_362610 *func_003C24B0(s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_003C7C38(u8 *);
extern NitroMoby_362610 *D_L01_001E10F8;

/* nitro_charge_spawn: spawns a Nitro charge (class 0x185A) at position with its velocity,
 * turned at random, with its timer. */
NitroMoby_362610 *func_L01_00362610(s128 *position, s128 *velocity, void *target,
                                    s32 eruptor, s32 flag_58)
{
    NitroMoby_362610 *moby;
    NitroVars_362610 *vars;

    moby = func_003C24B0(0x185A, 0x80);
    if (moby != 0) {
        moby->update_dist = 0xFF;
        moby->draw_dist = 0x1FF;
        moby->drawn = 1;
        moby->state = 0;
        vars = moby->vars;
        moby->position = *position;
        vars->velocity = *velocity;
        vars->ticks = 0;
        moby->rotation[0] = func_003824E0(-3.1415927f, 3.1415927f);
        moby->rotation[1] = func_003824E0(-3.1415927f, 3.1415927f);
        moby->rotation[2] = func_003824E0(-3.1415927f, 3.1415927f);
        moby->rotation[3] = 0.0f;
        moby->scale = *(f32 *)(moby->pclass + 0x24) * 1.25f;
        vars->flag_58 = flag_58;
        func_003C7C38((u8 *)moby);
        D_L01_001E10F8 = moby;
        vars->timer = 42; /* NTSC-U's 50 frames at 60 Hz */
        vars->eruptor = eruptor;
        vars->target = target;
    }
    return moby;
}
/* localdecomp:end func_L01_00362610 */

/* localdecomp:start func_L01_00362758 */
#include "vu0.h"
typedef struct {
    u8 pad00[4];
    s32 sound_slot;
    u8 pad08[8];
    vu0_v4 muzzle;
    f32 f20;
    u8 pad24[0x10];
    s32 fire_cooldown;
    f32 f38;
    u8 pad3C[4];
    vu0_v4 aim_point;
    s32 w50;
    s32 w54;
    f32 reticle_angle;
} S_00362758;
typedef struct {
    u8 pad0[0x1210];
    s32 fire_mask;
    u8 pad1214[0xC];
    s32 w1220;
    u8 pad1224[0x3A8];
    s32 w15cc;
    u8 pad15d0[0x20];
    f32 f15f0;
    u8 pad15f4[0xBC];
    s32 camera_mode;
    u8 pad16b4[0x20];
    s32 w16d4;
    s32 w16d8;
    u8 pad16dc[0xEE4];
    u8 *moby;
    s32 state;
    u8 pad25c8[0x20];
    unsigned long fl;
} H_00362758;
typedef struct { u8 p0; u8 b1; u8 pad2[0x6A]; f32 f6c; u8 pad70[0x80]; } Row_00362758;
extern H_00362758 D_001A4BE0_00362758;
extern Row_00362758 D_L01_002C5600_00362758[];
extern u8 D_001425C0_00362758[];
extern u8 *D_001D52FC_00362758;
extern s32 D_L01_001D6694_00362758;
extern u8 D_001A30B0_00362758[];
extern vu0_v4 D_L01_0028E3A0_00362758[];
extern s16 D_L01_001E1B12_00362758[4];
__asm__(".extern D_L01_001E1B12_00362758, 16");
extern f32 D_L01_001E1B34_00362758[2];
__asm__(".extern D_L01_001E1B34_00362758, 16");
extern f32 D_L01_001E1AE4_00362758;
extern s32 D_L01_001E1B28_00362758;
extern s32 D_L01_001E1B24_00362758;
extern f32 D_L01_001E29C0_00362758[];
extern f32 D_L01_001E29E0_00362758[];
extern s32 D_L01_001DD790;
extern f32 D_L01_001DD7A4_00362758;
extern s32 D_L01_001DD79C_00362758;
extern s32 D_L01_001DD798;
extern f32 D_L01_001DD7A0;
extern f32 D_L01_001DD7A8;
extern s32 D_L01_001DFB40;
__asm__(".extern D_L01_001DD790, 4");
__asm__(".extern D_L01_001DD798, 4");
__asm__(".extern D_L01_001DD7A0, 4");
__asm__(".extern D_L01_001DD7A8, 4");
__asm__(".extern D_L01_001DFB40, 4");
__asm__(".extern D_001D52FC_00362758, 16");
__asm__(".extern D_L01_001D6694_00362758, 16");
__asm__(".extern D_L01_001E1B28_00362758, 16");
__asm__(".extern D_L01_001E1B24_00362758, 16");
__asm__(".extern D_L01_001E1AE4_00362758, 16");

/* Updates the Suck Cannon. While the fire button is held it sucks (vortex, sound, taking things
   in and reeling them); otherwise it aims, draws the reticle and fires what it holds, 25 frames
   apart. It also sets the capacity from the gun's level and updates the fill meter. */
void func_L01_00362758(u8 *cannon) {
    extern void func_0038CF68(void *, void *, f32);
    extern void func_L01_004450F0(void *, s32, s32);
    extern void func_003C2F58(void *, s32, void *);
    extern void func_003A4F28(s32);
    extern void func_L01_004EAA80(void);
    extern void func_L01_003F6F20(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
    extern void func_L01_00366240(void *);
    extern s32 func_003A52A0_00362758(s32, s32, void *);
    extern s32 func_0038CAD0(void *);
    extern void func_L01_005003D0(s32, s32);
    extern void func_L01_004EA7D8(s32);
    extern s32 func_L01_004CB1F0(f32, f32);
    extern void func_L01_004CB128(void *, void *, s32);
    extern s32 func_L01_004BA800(void);
    extern s32 func_L01_004AA710(void *, s32);
    extern s32 func_L01_00457480(s32, s32);
    extern s32 func_L01_004572B0(void *, s32, void *);
    extern s32 func_L01_00451D38(void *, s32, s32, f32);
    extern u8 *func_L01_00450BB0(void *, void *, f32, f32, f32, f32, f32, s32);
    extern void func_L01_00444F38(void *, s32, s32, s32, s32);
    extern void func_L01_00421988(s32, s32, s32, s32, f32);
    extern void func_L01_003968F8(void *, s32, void *, void *, s32, s32);
    extern void func_L01_003839C8(void *, void *, void *, void *, s32, s32, f32);
    extern void func_L01_00364C20(void *, void *);
    extern s32 func_L01_00363DD0();
    extern s32 func_L01_00363D90();
    extern void func_L01_00363BF0(void *);
    extern void func_L01_00363690(void *);
    extern void func_L01_00363468(void *);
    extern void func_L01_003631C8(void *);
    extern s32 func_L01_00363170(s32 *);
    extern s32 func_L01_00363138();
    extern f32 func_003C4088(f32, f32, f32);
    extern void func_003C3A10(void *, s32, s32, s32);
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038CF00(void *, void *);
    extern f32 func_00382538(void);
    vu0_v4 aim;
    vu0_v4 target_point;
    vu0_v4 shot_start;
    vu0_v4 v30;
    S_00362758 *vars;
    Row_00362758 *row;
    u8 *target;
    u8 *sound_record;
    f32 range_fraction, a;
    s32 gun_level, i, n, held_class, k;

    vars = *(S_00362758 **)(cannon + 0x68);
    if (cannon[0x20] == 0) {
        vars->f20 = 0.6f;
        cannon[0x20] = 1;
        func_003C2F58(cannon, 0, &vars->muzzle);
        D_L01_0028E3A0_00362758[0] = vars->muzzle;
        aim = *(vu0_v4 *)(D_001A4BE0_00362758.moby + 0xC0);
        D_L01_001E1B28_00362758 = 0x11;
        for (i = 0; i < 9; i++) {
            vec_add_ab(&D_L01_0028E3A0_00362758[i + 1], &D_L01_0028E3A0_00362758[i], &aim);
            D_L01_001E1B12_00362758[i] = 0;
            D_L01_001E1AE4_00362758 = 1.0f;
            D_L01_001E1B34_00362758[i] = func_00382538();
        }
        vars->w50 = func_L01_004572B0(cannon, 0, &v30);
        vars->w54 = func_L01_00457480(*(s16 *)(cannon + 0xAA), vars->w50);
    }
    gun_level = D_L01_002C5600_00362758[D_001425C0_00362758[0x87]].b1;
    if (gun_level == 0) {
        D_L01_001DD790 = 10;
    } else if (gun_level == 1) {
        D_L01_001DD790 = 12;
    } else if (gun_level == 2) {
        D_L01_001DD790 = 15;
    } else if (gun_level == 3) {
        D_L01_001DD790 = 20;
    } else if (gun_level > 3) {
        D_L01_001DD790 = 20;
    }
    if (gun_level == 2) {
        *(s16 *)(cannon + 0x7C) = 3;
    } else if (gun_level == 1) {
        *(s16 *)(cannon + 0x7C) = 1;
    } else if (gun_level >= 3) {
        *(s16 *)(cannon + 0x7C) = 0x13;
    }
    if (cannon[0x42] == cannon[0x43]) {
        if (cannon[0x60] & 2) {
            func_L01_00444F38(cannon, 1, 0, 2, 0);
        }
    }
    if ((*(s32 *)(D_001D52FC_00362758 + 0x1A0) & D_001A4BE0_00362758.fire_mask) == 0) {
        if (D_001A4BE0_00362758.state != 0x7D) {
            if (func_L01_00363D90(cannon) != 0 || func_L01_00363DD0(cannon) != 0) {
                func_L01_004450F0(cannon, 1, -1);
            } else {
                n = vars->sound_slot;
                if (n != -1) {
                    sound_record = D_001A30B0_00362758 + (n << 7);
                    if (*(u8 **)(sound_record + 0xDC) == cannon && sound_record[0xD0] != 0) {
                        func_003A4F28(n);
                    }
                }
                vars->sound_slot = -1;
                func_L01_004EAA80();
                func_L01_004450F0(cannon, 2, -1);
            }
        }
    }
    if (D_L01_001D6694_00362758 == 6 || func_L01_004BA800() != 0 || D_001A4BE0_00362758.state == 0x65 ||
        D_001A4BE0_00362758.state == 0x74) {
        n = vars->sound_slot;
        if (n != -1) {
            sound_record = D_001A30B0_00362758 + (n << 7);
            if (*(u8 **)(sound_record + 0xDC) == cannon && sound_record[0xD0] != 0) {
                func_003A4F28(n);
            }
        }
        vars->sound_slot = -1;
    }
    if (cannon[0x20] == 1) {
        if ((*(s32 *)(D_001D52FC_00362758 + 0x1A0) & D_001A4BE0_00362758.fire_mask) == 0) {
            goto l474;
        }
        if (D_L01_001D6694_00362758 != 0) {
            goto l474;
        }
        if (D_001A4BE0_00362758.state == 0x74) {
            goto l474;
        }
        if ((D_001A4BE0_00362758.fl & 0xFF00000000FFUL) != 0) {
            goto l474;
        }
        if (D_001A4BE0_00362758.w1220 < 0xD) {
            goto l474;
        }
        if (D_001A4BE0_00362758.state == 0x7D) {
            goto l474;
        }
        func_003C2F58(cannon, 0, &vars->muzzle);
        if (D_L01_001E1B28_00362758 == 0x13) {
            func_L01_004EA7D8(-1);
        }
        func_L01_00364C20(cannon, &vars->muzzle);
        if (func_L01_004AA710(cannon, vars->sound_slot) == 0 && D_L01_001D6694_00362758 == 0) {
            if (D_001A4BE0_00362758.state != 0x74) {
                vars->sound_slot = func_003A52A0_00362758(0, 4, cannon);
            }
        }
        if (cannon[0x43] != 2) {
            func_003C3A10(cannon, 2, 0, 0);
        }
        if (func_0038CAD0(&D_L01_001E1B28_00362758) != 0) {
            if ((D_L01_001DFB40 & 3) == 0) {
                func_L01_003631C8(cannon);
            }
            func_L01_00363BF0(cannon);
        }
        goto l4cc;
    l474:
        n = vars->sound_slot;
        if (n != -1) {
            sound_record = D_001A30B0_00362758 + (n << 7);
            if (*(u8 **)(sound_record + 0xDC) == cannon && sound_record[0xD0] != 0) {
                func_003A4F28(n);
            }
        }
        vars->sound_slot = -1;
        func_L01_004EAA80();
        D_L01_001E1B28_00362758 = 0x11;
        func_L01_00366240(cannon);
    }
l4cc:
    func_0038CAD0(&vars->fire_cooldown);
    if (cannon[0x20] == 2) {
        if (D_001A4BE0_00362758.state == 1) {
            func_L01_005003D0(0x1D, 1);
        }
        func_L01_00366240(cannon);
        func_003C2F58(cannon, 0, &vars->muzzle);
        func_0038CF68(&aim, D_001A4BE0_00362758.moby + 0xC0, 1.0f);
        target = func_L01_00450BB0(&vars->muzzle, &aim, 0.122173049f, 0.139626339f, 35.0f, 0.785398185f, 0.610865235f, 0);
        if (target != 0) {
            D_L01_001E1B24_00362758 = (s32)target;
            func_L01_004CB128(&target_point, target, 0);
            vec_sub_ba(&aim, &target_point, &vars->muzzle);
            func_0038CF68(&aim, &aim, 20.0f);
            vec_add_ab(&vars->aim_point, &aim, &vars->muzzle);
            if (D_001A4BE0_00362758.state != 0x1D && D_001A4BE0_00362758.camera_mode == 0) {
                range_fraction = func_0038CF00(D_L01_001E29C0_00362758, &target_point) / 150.0f;
                a = func_0038DAB8(vars->reticle_angle, 0.0349065848f);
                vars->reticle_angle = a;
                func_L01_003F6F20(0, cannon, 0x600FFF0F, &target_point, 0x26, -1, 4, fabs_asm(0.9f - range_fraction * 0.65f), -a, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
            }
        } else {
            D_L01_001E1B24_00362758 = 0;
        }
        if (D_001A4BE0_00362758.state == 0x1D || D_001A4BE0_00362758.camera_mode != 0) {
            func_0038CF68(&aim, D_L01_001E29E0_00362758, 20.0f);
            k = func_L01_004CB1F0(0.97f, 150.0f);
            if (0.98f < D_001A4BE0_00362758.f15f0) {
                D_L01_001E1B24_00362758 = D_001A4BE0_00362758.w15cc;
            } else {
                D_L01_001E1B24_00362758 = 0;
            }
            func_L01_003F6F20(0, cannon, k, 0, 0x44, -1, 4, 1.0f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        } else {
            if (target == 0) {
                D_001A4BE0_00362758.w16d4 = 0;
                D_001A4BE0_00362758.w16d8 = 0;
                func_0038CF68(&aim, D_001A4BE0_00362758.moby + 0xC0, 20.0f);
            } else {
                D_001A4BE0_00362758.w16d4 = 0;
                D_001A4BE0_00362758.w16d8 = 0;
            }
        }
        vec_add_ab(&vars->aim_point, &aim, &vars->muzzle);
        if ((*(s32 *)(D_001D52FC_00362758 + 0x1A0) & D_001A4BE0_00362758.fire_mask) != 0 && vars->fire_cooldown <= 0 &&
            (D_001A4BE0_00362758.fl & 0xFF00000000FFUL) == 0) {
            func_0038CF68(&target_point, &aim, 0.5f);
            vec_add_ba(&shot_start, &vars->muzzle, &target_point);
            func_0038CF68(&aim, &aim, 0.800000072f);
            held_class = func_L01_00363170((s32 *)&v30 + 1);
            if (held_class == -1) {
                func_L01_004450F0(cannon, 1, -1);
            } else {
                func_L01_00363468(cannon);
                func_003A52A0_00362758(2, 0, cannon);
                row = (Row_00362758 *)(D_001425C0_00362758[0x87] * sizeof(Row_00362758) + (s32)D_L01_002C5600_00362758);
                if (row->b1 >= 4) {
                    func_L01_003968F8(cannon, vars->w50, &shot_start, &aim, 0, D_L01_001E1B24_00362758);
                    D_L01_001E1B24_00362758 = 0;
                } else {
                    func_L01_003839C8(cannon, &aim, &shot_start, (u8 *)&D_001A4BE0_00362758 + 0x90, held_class, D_L01_001E1B24_00362758, row->f6c);
                    D_L01_001E1B24_00362758 = 0;
                }
            }
            vars->fire_cooldown = 0x19;
        }
    }
    n = func_L01_00363138(cannon);
    D_L01_001DD7A8 = 1.0f - (f32)n / (f32)D_L01_001DD790;
    a = func_003C4088(D_L01_001DD7A0, D_L01_001DD7A4_00362758, D_L01_001DD7A8);
    n = func_L01_00451D38(&vars->f38, D_L01_001DD798, D_L01_001DD79C_00362758, a * 0.017453292f * 0.0200000014f);
    func_L01_00421988(1, n, 0, 0, D_L01_001DD7A8);
    func_L01_00363690(cannon);
}
/* localdecomp:end func_L01_00362758 */

/* localdecomp:start func_L01_00363138 */
__asm__(".extern D_L01_001DD790, 4");
extern s32 D_L01_001DD790;
extern s32 D_L01_0028F160[];
/* Returns how many of the Suck Cannon's held slots are occupied. */
s32 func_L01_00363138(void) {
    s32 count = 0;
    s32 i;
    for (i = 0; i < D_L01_001DD790; i++) {
        if (D_L01_0028F160[i] != 0) count++;
    }
    return count;
}
/* localdecomp:end func_L01_00363138 */

/* localdecomp:start func_L01_00363170 */
__asm__(".extern D_L01_001DD790, 4");
extern s32 D_L01_001DD790;
extern s32 D_L01_0028F0C0[];
extern s32 D_L01_0028F160[];
/* Takes the first held thing out of the Suck Cannon: returns its class, stores its moby entry in
   *out and clears the slot; returns -1 when nothing is held. */
s32 func_L01_00363170(s32 *moby_out) {
    s32 i;
    for (i = 0; i < D_L01_001DD790; i++) {
        s32 held_class = D_L01_0028F160[i];
        if (held_class != 0) {
            D_L01_0028F160[i] = 0;
            *moby_out = D_L01_0028F0C0[i];
            D_L01_0028F0C0[i] = 0;
            return held_class;
        }
    }
    return -1;
}
/* localdecomp:end func_L01_00363170 */

/* localdecomp:start func_L01_003631C8 */
typedef struct {
    u8 pad_0[0x18];
    u8 b18;            /* 0x18 */
    u8 b19;            /* 0x19 */
    s16 source_class;  /* 0x1A: the class of what hit */
    u8 pad_1C[0x30 - 0x1C];
} DamageInfo_3631C8;

typedef struct {
    u8 pad_0[0x4];
    s16 health;        /* 0x04 */
    u8 pad_6[0xF - 0x6];
    u8 takes_hits;     /* 0x0F */
} DamageRecord_3631C8;

typedef struct Moby_3631C8 {
    u8 pad_0[0x24];
    u8 *pclass;        /* 0x24 */
    u8 pad_28[0x68 - 0x28];
    u8 *vars;          /* 0x68 */
    u8 pad_6C[0x98 - 0x6C];
    void *coll_record; /* 0x98 */
    u8 pad_9C[0xAA - 0x9C];
    s16 class_id;      /* 0xAA */
} Moby_3631C8;

typedef struct {
    u8 pad_0[0x18];
    Moby_3631C8 *moby; /* 0x18: the moby the last test met */
} CollHit_3631C8;

typedef struct {
    u8 pos[0x20];      /* every other point of the vortex */
} SuckPoint_3631C8;

extern u8 D_001A4BE0[];
__asm__(".extern D_L01_001DD790, 4");
extern s32 D_L01_001DD790;
extern s32 D_L01_0028F0C0[];
extern s32 D_L01_0028F160[];
extern SuckPoint_3631C8 D_L01_0028E3C0[];
extern CollHit_3631C8 D_L01_001EAA00;
extern u8 D_L01_001D66B0[8];
extern s32 func_L01_003FB640(void *position, s32 mask, u8 *skip, f32 radius);
extern s32 func_003C4B50(Moby_3631C8 *moby);
extern DamageRecord_3631C8 *func_00382348(Moby_3631C8 *moby);
extern void func_L01_00446760(DamageInfo_3631C8 *info, u8 *attacker, s32 flags, f32 damage, void *push);
extern void func_L01_00446978(Moby_3631C8 *moby, DamageInfo_3631C8 *info);
extern s32 func_L01_00363E10(s32 value);

/* suck_crate_grab: as the Suck Cannon sucks, balls of 1.2, 1.4, 1.7 and 1.9 u at every other
 * point of its vortex look for a crate or a damageable moby to take in, into a free slot of
 * the held list (D_L01_0028F160: classes, D_L01_0028F0C0: mobys). */
void func_L01_003631C8(u8 *moby)
{
    DamageInfo_3631C8 info;
    Moby_3631C8 *hit;
    DamageRecord_3631C8 *record;
    u8 *hero = D_001A4BE0;
    s32 class_id;
    s32 i;

    /* not in states 0x35 and 0x36 */
    if ((u32)(*(s32 *)(hero + 0x25C4) - 0x35) < 2) {
        return;
    }
    for (i = 0; i < D_L01_001DD790; i++) {
        u8 *player = D_001A4BE0; /* the hero again: a second pointer, as retail */

        if (D_L01_0028F160[i] != 0) {
            continue;
        }
        /* the hero's moby out of the tests; its class's record is put back after */
        (*(Moby_3631C8 **)(player + 0x25C0))->coll_record = 0;
        if (func_L01_003FB640(&D_L01_0028E3C0[0], 1, moby, 1.2f) ||
            func_L01_003FB640(&D_L01_0028E3C0[1], 1, moby, 1.4f) ||
            func_L01_003FB640(&D_L01_0028E3C0[2], 1, moby, 1.7f) ||
            func_L01_003FB640(&D_L01_0028E3C0[3], 1, moby, 1.9f)) {
            /* what the ball met: an enemy (class category 5) or a crate (func_003C4B50) */
            if (D_L01_001EAA00.moby != 0 && D_L01_001EAA00.moby->class_id != 0 &&
                ((D_L01_001EAA00.moby->pclass != 0 && D_L01_001EAA00.moby->pclass[0x46] == 5) ||
                 func_003C4B50(D_L01_001EAA00.moby))) {
                class_id = D_L01_001EAA00.moby->class_id;
                /* never classes 0x1F8 and 0x1F7 */
                if (class_id != 0x1F8) {
                    if (class_id != 0x1F7) {
                        record = func_00382348(D_L01_001EAA00.moby);
                        /* a 1-damage hit with flag 0x8000000 */
                        func_L01_00446760(&info, moby, 0x8000000, 1.0f, D_L01_001D66B0);
                        info.b19 = 1;
                        info.source_class = *(s16 *)(moby + 0xAA);
                        info.b18 = 0;
                        if (func_003C4B50(D_L01_001EAA00.moby)) {
                            hit = D_L01_001EAA00.moby;
                            if (!func_L01_00363E10((s32)hit)) { /* not held yet */
                                *(s32 *)(hit->vars + 0xDC) |= 0x14;
                                D_L01_0028F0C0[i] = (s32)hit;
                                D_L01_0028F160[i] = hit->class_id;
                            }
                        } else if (record != 0 && record->takes_hits != 0) {
                            if (record->health >= 2) { /* only if it outlives it */
                                func_L01_00446978(D_L01_001EAA00.moby, &info);
                            }
                            if (!func_L01_00363E10((s32)D_L01_001EAA00.moby)) {
                                D_L01_0028F0C0[i] = (s32)D_L01_001EAA00.moby;
                                D_L01_0028F160[i] = D_L01_001EAA00.moby->class_id;
                            }
                        }
                    }
                }
            }
        }
        (*(Moby_3631C8 **)(player + 0x25C0))->coll_record =
            *(void **)((*(Moby_3631C8 **)(player + 0x25C0))->pclass + 0x10);
    }
}
/* localdecomp:end func_L01_003631C8 */

/* localdecomp:start func_L01_00363468 */
extern u8 D_L01_001D66B0[8];
extern u8 *func_L01_0046B458(u8 *position, s32 life, s32 colour, s32 roll_kind, s32 spin, void *velocity,
                             s32 delay, f32 size, f32 start_size, f32 unk);
extern u8 *func_L01_00470C78(u8 *position, s32 life, s32 colour, s32 a3, s32 spin, void *velocity, s32 t2,
                             s32 t3, s16 arg8, s32 arg9, f32 size, f32 start_size);

/* suck_take_in_sparkles: the Suck Cannon taking something in: at the muzzle four orange 0x35
 * sparkles (the Flux's muzzle sparkles) and three 0x5C bursts; D_L01_001D66B0 is a zero vector. */
void func_L01_00363468(u8 *moby)
{
    u8 *muzzle = *(u8 **)(moby + 0x68) + 0x10;

    func_L01_0046B458(muzzle, 14, 0xBF204080, 2, 4, D_L01_001D66B0, 1, 5.25f, 0.1f, 0.0f);
    func_L01_0046B458(muzzle, 14, 0xBF2040A0, 2, -4, D_L01_001D66B0, 1, 3.75f, 0.1f, 0.0f);
    func_L01_0046B458(muzzle, 14, 0xC0FFFFFF, 2, 4, D_L01_001D66B0, 1, 2.625f, 0.1f, 0.0f);
    func_L01_0046B458(muzzle, 14, 0xB0FFFFFF, 2, -4, D_L01_001D66B0, 1, 1.875f, 0.1f, 0.0f);
    func_L01_00470C78(muzzle, 17, 0x46787878, 2, 4, D_L01_001D66B0, 0, 2, 6, 1, 1.08f, 0.84000003f);
    func_L01_00470C78(muzzle, 17, 0x46787878, 2, -2, D_L01_001D66B0, 1, 2, 6, 1, 2.0400002f, 0.84000003f);
    func_L01_00470C78(muzzle, 17, 0x2D787878, 2, 2, D_L01_001D66B0, 1, 2, 6, 1, 2.4f, 1.8000001f);
}
/* localdecomp:end func_L01_00363468 */

/* localdecomp:start func_L01_00363690 */
extern s32 D_L01_001DD790;
__asm__(".extern D_L01_001DD790, 4");
extern s32 D_L01_0028F0C0[];
extern f32 D_L01_0028F110[];
typedef struct { u8 pad[0x21C]; s32 total; } Stats_00363690;
extern Stats_00363690 D_00142DE0;
extern u8 D_001A4BE0[] __attribute__((section(".sdata")));
typedef struct { s32 val; } S_7BE0; extern S_7BE0 D_L01_001D7BE0;
extern s32 D_00142698[];
typedef struct { s32 val; } S_545C; extern S_545C D_001D545C_00363690;
extern s32 D_001D545C;
__asm__(".extern D_001D545C, 4");
extern u8 D_001BBE90[];
extern s32 D_L01_001D60E0, D_L01_001D60D8;
extern u8 D_0014275B[];
extern f32 D_L01_001DAA34;
__asm__(".extern D_L01_001DAA34, 4");
extern f32 D_L01_002F1600[];
static __inline__ u8 *hero_00363690(void) {
    return D_001A4BE0;
}

/* Reels in each moby the Suck Cannon has grabbed: pulls it (and any linked children) towards the
   muzzle, shrinking and spinning it. On arrival, pays the kill's XP to the gun where due, resets
   a crate, plays the sparkles and sound and drops the moby from the list; its class stays held. */
void func_L01_00363690(void *cannon_arg)
{
    u8 *cannon = (u8 *)cannon_arg;
    extern void func_003C2F58(void *, s32, void *);
    extern void func_L01_00448340(void *, void *, void *, f32, f32, f32);
    extern u8 **func_L01_00448FB8(u8 *);
    extern f32 func_0038DAB8(f32, f32);
    extern void func_0038D308(void *, void *);
    extern void func_003C7C38(u8 *);
    extern f32 func_0038CF00(void *, void *);
    extern DamageRecord_3631C8 *func_00382348(Moby_3631C8 *);
    extern s32 func_L01_00444350(void);
    extern s32 func_L01_004006C8(void *, u16, s16);
    extern s32 func_L01_0041A4F0(void);
    extern s32 func_003C4B50(Moby_3631C8 *);
    extern void func_L01_0033D0E8(u8 *);
    extern void func_L01_00363468(u8 *);
    extern s32 func_003A52A0_00363690(s32, s32, void *);
    extern void func_L01_00451FB8(s32, s32, s32, s32);
    u8 *vars = *(u8 **)(cannon + 0x68);
    s32 i;
    for (i = 0; i < D_L01_001DD790;) {
        /* D_L01_0028F0C0 holds the mobys being pulled in; D_L01_0028F160 holds the classes. */
        s32 next = i + 1;
        u8 **slot = (u8 **)&D_L01_0028F0C0[i];

        if (*slot) {
            u8 **linked;
            *(u16 *)(*slot + 0x34) |= 2;
            func_003C2F58(cannon, 0, (vars + 0x10));
            func_L01_00448340(*slot + 0x10, (vars + 0x10), &D_L01_0028F110[i],
                0.014000000432133675f, 0.024000000208616257f, 0.8000000715255737f);
            *(f32 *)(*slot + 0x2C) *= 0.97f;
            linked = func_L01_00448FB8(*slot);
            if (linked) {
                u8 **children = linked;
                s32 j;
                for (j = 0; j < 4; j++, children++) {
                    if (*children) {
                        func_L01_00448340(*children + 0x10, (vars + 0x10), &D_L01_0028F110[i],
                            0.014000000432133675f, 0.024000000208616257f, 0.8000000715255737f);
                        *(f32 *)(*children + 0xF8) = func_0038DAB8(*(f32 *)(*children + 0xF8), 0.3f);
                        *(f32 *)(*children + 0xF0) = func_0038DAB8(*(f32 *)(*children + 0xF0), 0.1f);
                        *(f32 *)(*children + 0xF4) = func_0038DAB8(*(f32 *)(*children + 0xF4), -0.2f);
                        *(f32 *)(*children + 0x2C) *= 0.9519999623298645f;
                        func_0038D308(*children + 0xC0, *children + 0xF0);
                    }
                }
            }
            *(f32 *)(((u8 *)D_L01_0028F0C0[i]) + 0xF8) = func_0038DAB8(*(f32 *)(((u8 *)D_L01_0028F0C0[i]) + 0xF8), 0.3f);
            *(f32 *)(((u8 *)D_L01_0028F0C0[i]) + 0xF0) = func_0038DAB8(*(f32 *)(((u8 *)D_L01_0028F0C0[i]) + 0xF0), 0.1f);
            *(f32 *)(((u8 *)D_L01_0028F0C0[i]) + 0xF4) = func_0038DAB8(*(f32 *)(((u8 *)D_L01_0028F0C0[i]) + 0xF4), -0.2f);
            func_0038D308(((u8 *)D_L01_0028F0C0[i]) + 0xC0, ((u8 *)D_L01_0028F0C0[i]) + 0xF0);
            func_003C7C38(((u8 *)D_L01_0028F0C0[i]));
            if (((u8 *)D_L01_0028F0C0[i]) && (func_0038CF00(((u8 *)D_L01_0028F0C0[i]) + 0x10, (vars + 0x10)) < 0.1f ||
                *(s32 *)(hero_00363690() + 0x25C4) == 0x35 || *(s32 *)(hero_00363690() + 0x25C4) == 0x36)) {
                u8 *record;
                *(u16 *)(((u8 *)D_L01_0028F0C0[i]) + 0x34) &= 0xFFFD;
                record = (u8 *)func_00382348((Moby_3631C8 *)((u8 *)D_L01_0028F0C0[i]));
                if (record) {
                    record[0x2E] = 1;
                    record[0x30] = 1;
                    if ((u32)D_L01_001D7BE0.val < 41) {
                        if (D_L01_001D7BE0.val != 9) D_00142DE0.total += func_L01_00444350();
                    } else if (D_L01_001D7BE0.val != 9) {
                        u32 id = *(u16 *)(((u8 *)D_L01_0028F0C0[i]) + 0xB2);
                        s32 kill_flags = D_001BBE90[((s16)id >> 1) + (D_001D545C_00363690.val << 10)];
                        s32 bonus = (D_00142698[0] + 49) / 50;
                        s32 reward;
                        if (((id & 1) && ((kill_flags >> 4) & 8)) || (!(id & 1) && (kill_flags & 8)))
                            reward = func_L01_004006C8(&D_L01_001D60E0, *(u16 *)(((u8 *)D_L01_0028F0C0[i]) + 0xB6), *(s16 *)(((u8 *)D_L01_0028F0C0[i]) + 0xB2));
                        else
                            reward = func_L01_004006C8(&D_L01_001D60D8, *(u16 *)(((u8 *)D_L01_0028F0C0[i]) + 0xB6), *(s16 *)(((u8 *)D_L01_0028F0C0[i]) + 0xB2));
                        reward <<= hero_00363690()[0x28C8];
                        if (func_L01_0041A4F0()) {
                            f32 value = reward;
                            s32 r = (D_001D545C != 7 || !D_0014275B[0]) ? (s32)(value * D_L01_002F1600[D_001D545C]) : (s32)(value * D_L01_001DAA34);
                            reward = r;
                        }
                        D_00142DE0.total += reward + bonus;
                    }
                }
                if (func_003C4B50((Moby_3631C8 *)((u8 *)D_L01_0028F0C0[i]))) {
                    u8 *m = ((u8 *)D_L01_0028F0C0[i]);
                    u8 *p;
                    qzero(m + 0xF0);
                    m[0xA8] = 255;
                    *(f32 *)(m + 0x2C) = *(f32 *)(*(u8 **)(m + 0x24) + 0x24);
                    p = *(u8 **)(m + 0x68);
                    *(s32 *)(p + 0x12C) = 0;
                    if (*(u8 **)(p + 0xD0)) {
                        u8 *child = *(u8 **)(*(u8 **)(p + 0xD0) + 0x68);
                        *(u32 *)(child + 0xDC) |= 0x14;
                    }
                    func_L01_0033D0E8(m);
                }
                func_L01_00363468(cannon);
                func_003A52A0_00363690(1, 0, cannon);
                { Gun_00361AC0 *g = &D_L01_002C5600[D_001425C0[0x87]]; if (g->kind >= 4) func_L01_00451FB8(0x11F4, 1, -1, 0); else func_L01_00451FB8(0x11F3, 1, -1, 0); }
                D_L01_0028F0C0[i] = 0;
            }
        }
        i = next;
    }
}
/* localdecomp:end func_L01_00363690 */

/* localdecomp:start func_L01_00363BF0 */
extern u8 *D_L01_001E0028_00363BF0;
extern u8 D_L01_0028E430_00363BF0[];
extern f32 func_0038CF00(void *, void *);
extern f32 func_003824E0(f32, f32);
extern void func_L01_002F8D40_00363BF0(u8 *, u8 *, s32, f32, f32);

/* Tests a list of objects against four balls of the Suck Cannon's vortex; each moby of class
   category 0x13 in state 3 that is inside one is passed to func_L01_002F8D40 with small random
   angles. */
void func_L01_00363BF0(u8 *cannon)
{
    u8 *other;
    for (other = D_L01_001E0028_00363BF0; other != 0; other = *(u8 **)(other + 0x28)) {
        if (func_0038CF00(other + 0x10, D_L01_0028E430_00363BF0) < 2.5f ||
            func_0038CF00(other + 0x10, D_L01_0028E430_00363BF0 - 0x30) < 1.7f ||
            func_0038CF00(other + 0x10, D_L01_0028E430_00363BF0 - 0x50) < 1.4f ||
            func_0038CF00(other + 0x10, D_L01_0028E430_00363BF0 - 0x70) < 1.2f) {
            if (other != 0 && *(u8 **)(other + 0x24) != 0 &&
                (*(u8 **)(other + 0x24))[0x46] == 0x13 && other[0x20] - 3 == 0) {
                f32 yaw_jitter = func_003824E0(-5.0f, 5.0f) * 0.017453292f;
                f32 pitch_jitter = func_003824E0(0.0f, 5.0f) * 0.017453292f;
                func_L01_002F8D40_00363BF0(other, cannon, 1, yaw_jitter, pitch_jitter);
            }
        }
    }
}
/* localdecomp:end func_L01_00363BF0 */

/* localdecomp:start func_L01_00363D90 */
__asm__(".extern D_L01_001DD790, 4");
extern s32 D_L01_001DD790;
extern s32 D_L01_0028F160[];

/* Returns 1 when the Suck Cannon holds nothing, 0 otherwise. */
s32 func_L01_00363D90(void) {
    s32 i;
    for (i = 0; i < D_L01_001DD790; i++) {
        if (D_L01_0028F160[i] != 0) return 0;
    }
    return 1;
}
/* localdecomp:end func_L01_00363D90 */

/* localdecomp:start func_L01_00363DD0 */
__asm__(".extern D_L01_001DD790, 4");
extern s32 D_L01_001DD790;
extern s32 D_L01_0028F0C0[];

/* Returns 1 while any moby is still being reeled into the Suck Cannon. */
s32 func_L01_00363DD0(void) {
    s32 i;
    for (i = 0; i < D_L01_001DD790; i++) {
        if (D_L01_0028F0C0[i] != 0) return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00363DD0 */

/* localdecomp:start func_L01_00363E10 */
__asm__(".extern D_L01_001DD790, 4");
extern s32 D_L01_001DD790;
extern s32 D_L01_0028F0C0[];

/* Returns 1 when value, a moby's address, is already in the Suck Cannon's list of grabbed mobys. */
s32 func_L01_00363E10(s32 moby) {
    s32 i;
    for (i = 0; i < D_L01_001DD790; i++) {
        if (D_L01_0028F0C0[i] == moby) return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00363E10 */

LINKER_REMNANT("asm/levels", func_L01_00363E50);
