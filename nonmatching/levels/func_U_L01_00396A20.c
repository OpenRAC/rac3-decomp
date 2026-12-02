/* NTSC-U near miss for annihilator missile update, based on func_L01_00397E98
 * in src/levels/shared/L01_00396B78.c.
 *
 * Check using the PAL function name for its source file context and flags.
 * python3 tools/check.py --version us nonmatching/levels/func_U_L01_00396A20.c func_L01_00397E98
 *
 * 9 instructions differ in two exchanged stack spill slots at 0x1CC and
 * 0x1D0. The timer limit and particle lifetime match.
 * The PAL comparison can also print words past the shorter NTSC-U function.
 */
/* localdecomp:start func_L01_00397E98 */
typedef struct {
    f32 target[3];
    s32 owner;
    u8 *moby;
    u8 pad14[4];
    f32 speed;
    u8 pad1C[8];
    s16 timer;
    u8 armed;
    u8 frames;
    u8 pad28[4];
    s32 trail;
    vu0_v4 dir;
    u8 pad40[0x10];
    s32 sound;
} Vars_00397E98;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0x47];
    Vars_00397E98 *vars;
    u8 pad6C[0x3E];
    s16 oclass;
    u8 padAC[0xC];
    s32 bB8;
    u8 kind;
    u8 padBD[3];
    vu0_v4 mat[3];
} Moby_00397E98;
typedef struct {
    vu0_v4 vel;
    Moby_00397E98 *moby;
    u32 flags;
    u8 b18;
    u8 b19;
    u16 oclass;
    f32 f1C;
    s32 i20;
} Hit_00397E98;
typedef struct {
    u8 pad0[0x18];
    Moby_00397E98 *object;
    s32 count;
    vu0_v4 hit;
    u8 pad30[0x10];
    vu0_v4 normal;
} Coll_00397E98;
typedef struct {
    u8 b0;
    u8 level;
    u8 pad2[0x6A];
    f32 f6C;
    u8 pad70[0x80];
} Row_00397E98;
extern Coll_00397E98 D_L01_001EAA00;
extern s32 D_L01_001D673C;
extern Moby_00397E98 *D_001A71A0[];
extern s32 D_001A6290[];
extern u8 D_L01_002A19F0[];
extern u8 D_001425C0_00397E98[];
extern Ent_003985C0 D_L01_002C5600[];
extern Row_00397E98 D_L01_002C5600_00397E98[];
extern u8 D_L01_001E2A40[];
typedef struct { f32 x, y, z, w; u8 pad[0x450]; } Pl_00397E98;
extern Pl_00397E98 D_L01_001E2A40_00397E98[];
extern s32 D_001D52F0;
extern u8 *D_L01_00221098_00397E98[];
extern vu0_v4 D_L01_001E29C0;
extern u8 D_L01_001D66B0[8];
extern u8 D_L01_001E0140[8];
extern u8 D_001A4C60[];
extern void func_003C5180(void *, void *, s32);
extern void func_L01_004471A8(void *, f32);
extern s32 func_L01_004CB2D8(void);
extern void func_L01_004CAB30(void *, void *);
extern f32 *func_00382348_00397E98(void *);
extern void func_0038CE20(f32 *, f32 *, f32);
extern f32 func_0038CEA8(void *);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038D0C8(f32);
extern void func_0038CE90(void *, void *, void *);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D098(f32);
extern void func_0038CF68_00397E98(void *, void *, f32);
extern void func_003C4840(void *, void *, f32);
extern void func_0038D850(void *, void *, void *);
extern f32 func_0038CF00(void *, void *);
extern s32 func_003D3CB0_00397E98(void *, void *, s32, void *, void *);
extern void func_L01_004C8688(s32, void *, s32);
extern void func_L01_00399D78(u8 *a0, u8 *a1);
extern void func_L01_00404A10_00397E98(void *, void *);
extern void func_L01_00399DE8(u8 *a0);
extern void func_L01_00399B18();
extern void func_L01_00446978(void *, void *);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 func_0038D160(f32, f32);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_003824E0(f32, f32);
extern u8 *func_L01_00344A88(void *, void *, u8, u8, u8, u8, u16, f32, f32, f32, f32, void *, s32, s32);
extern f32 func_00382538(void);
extern void func_00382760(void *, f32, f32, f32);
extern s32 func_00382498(s32, s32);
extern void func_L01_003298C8(void *, void *, s32, s32, s32, u32, s32, s32, s32, s32, f32, f32);
extern u8 *func_L01_004713C8_00397E98(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern s32 func_00382468(s32);
extern void func_003A52A0(s32, s32, void *);
extern void func_003C3D30(void *, s32, s32, f32);
extern void func_L01_004C7D98(void *, void *);
extern u8 *func_L01_0046B458(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern void func_L01_00470C78(void *, s32, f32, f32, s32, s32, s32, void *, s32, s32, s32, s32);
extern void func_0038D000(void *, void *, void *);
extern u8 *func_L01_0031E788(u8 *, float *, s32, s32, s32);
extern void func_L01_00399A50();
extern void func_L01_0044BEC8(void *, void *);
extern void func_L01_004C8668(s32);
extern void func_003C2880(void *);
extern s32 func_0038CB00(void *);
extern f32 func_0038CF38(void *, void *);

void func_L01_00397E98(Moby_00397E98 *m) {
    Vars_00397E98 *vars;
    Moby_00397E98 *target;
    vu0_v4 old;
    vu0_v4 up;
    vu0_v4 aim;
    vu0_v4 vel;
    vu0_v4 to_aim;
    vu0_v4 to_me;
    vu0_v4 axis;
    vu0_v4 side;
    vu0_v4 rot;
    Hit_00397E98 hit;
    vu0_v4 v150;
    vu0_v4 v160;
    vu0_v4 mat[3];
    vu0_v4 at;
    vu0_v4 dir;
    Moby_00397E98 *owner;
    s32 found;
    s32 level;
    vu0_v4 *trail;
    f32 *info;
    f32 len_aim, len_me, a, t;
    s32 i;
    s32 j, k;
    u8 *p;
    s32 n;
    f32 heading;

    vars = m->vars;
    target = vars->moby;
    *(vu0_q *)&old = *(vu0_q *)&m->pos;
    owner = 0;
    func_003C5180(&m->pos, &up, 1);
    func_L01_004471A8(m, 0.75f);
    if (func_L01_004CB2D8() != 0) {
        func_L01_004CAB30(&m->pos, &m->pos);
    }
    if (target != 0) {
        info = func_00382348_00397E98(target);
        if (target->state == 0xFE) {
            goto lost;
        } else if (target->state == 0xFD) {
            goto lost;
        } else if (info != 0 && info[0] <= 0.0f) {
        lost:
            vars->moby = 0;
            target = 0;
        } else {
            *(vu0_q *)&aim = *(vu0_q *)&target->pos;
            if (info != 0) {
                func_0038CE20((f32 *)&vel, (f32 *)&target->mat[2], info[4]);
                vec_add_ab(&aim, &aim, &vel);
            }
        }
    }
    found = 0;
    if (target != 0 && vars->timer < 0x127 && (s8)target->state >= 0 && vars->armed != 0) {
        vel.x = vars->target[0];
        vel.y = vars->target[1];
        vel.z = vars->target[2];
        vel.w = 0.0f;
        vec_sub_ba(&to_aim, &aim, &vel);
        len_aim = func_0038CEA8(&to_aim);
        vec_sub_ba(&to_me, &m->pos, &aim);
        len_me = func_0038CEA8(&to_me);
        if (len_me != 0.0f && len_aim != 0.0f) {
            a = 1.5707964f - func_0038D0C8(func_0038CE68(&to_me, &to_aim) / (len_me * len_aim));
            func_0038CE90(&axis, &to_aim, &to_me);
            func_0038CE90(&side, &to_aim, &axis);
            if (func_0038CE68(&to_me, &side) < 0.0f) {
                a = -a;
            }
            t = a;
            a = len_aim / vars->speed;
            a *= func_0038D0B0(t);
            if (100.0f < fabs_asm(a)) {
                a = 0.0f;
            }
            while (1.0f < a) {
                a -= 1.0f;
            }
            while (a < -1.0f) {
                a += 1.0f;
            }
            a = func_0038D0C8(a);
            func_0038CE20((f32 *)&to_me, (f32 *)&to_me, -1.0f);
            func_0038CF68_00397E98(&to_me, &to_me, 1.0f);
            if (1e-05f < fabs_asm(a)) {
                func_0038CF68_00397E98(&rot, &axis, 1.0f);
                func_003C4840(&rot, &rot, a);
                func_0038D850(&m->mat[0], &to_me, &rot);
                func_0038CE90(&m->mat[1], &m->mat[0], &up);
                func_0038CF68_00397E98(&m->mat[1], &m->mat[1], 1.0f);
                func_0038CE90(&m->mat[2], &m->mat[1], &m->mat[0]);
                *(vu0_q *)&vars->dir = *(vu0_q *)&m->mat[0];
            }
            if (func_0038CF00(&aim, &m->pos) <= vars->speed
                && func_003D3CB0_00397E98(&m->pos, &aim, 0x12, D_001A71A0[0], 0) == 0) {
                *(vu0_q *)&D_L01_001EAA00.hit = *(vu0_q *)&aim;
                D_L01_001EAA00.count = -1;
                found = 1;
                D_L01_001EAA00.object = target;
            }
        }
    } else if (D_L01_001D673C == 0 || D_001A6290[0] <= 0) {
        func_L01_004C8688(vars->sound, &vars->dir, 0);
        *(vu0_q *)&m->mat[0] = *(vu0_q *)&vars->dir;
        func_0038CE90(&m->mat[1], &m->mat[0], &up);
        func_0038CF68_00397E98(&m->mat[1], &m->mat[1], 1.0f);
        func_0038CE90(&m->mat[2], &m->mat[1], &m->mat[0]);
    }
    if (target != 0) {
        vars->target[0] = aim.x;
        vars->target[1] = aim.y;
        vars->target[2] = aim.z;
    }
    m->mat[0].w = m->mat[1].w = m->mat[2].w = 0.0f;
    func_0038CE20((f32 *)&vel, (f32 *)&m->mat[0], vars->speed);
    vec_add_ab(&m->pos, &m->pos, &vel);
    if (target != 0 && target->oclass == 0xCEA) {
        vec_sub_ba(&to_aim, &aim, &m->pos);
        if (func_0038CE68(&to_aim, &m->mat[0]) < 0.0f) {
            vars->moby = 0;
            target = 0;
            found = 0;
        }
    }
    if (m->pos.x < 2.0f || 1021.0f < m->pos.x
        || m->pos.y < 2.0f || 1021.0f < m->pos.y
        || m->pos.z < 2.0f || 1021.0f < m->pos.z
        || m->kind == 3) {
        goto kill;
    }
    func_L01_00399D78((u8 *)m, (u8 *)&to_aim);
    trail = (vu0_v4 *)(D_L01_002A19F0 + vars->trail * 64);
    {
        s32 j;
        for (j = 3; j > 0; j--) {
            *(vu0_q *)&trail[j] = *(vu0_q *)&trail[j - 1];
        }
    }
    *(vu0_q *)&trail[0] = *(vu0_q *)&to_aim;
    if (++vars->frames > 3) {
        func_L01_00404A10_00397E98(func_L01_00399DE8, m);
    }
    func_L01_00399B18(m, &old);
    *(vu0_q *)&to_me = *(vu0_q *)&m->pos;
    func_0038CE20((f32 *)&axis, (f32 *)&up, -0.25f);
    vec_add_ab(&axis, &m->pos, &axis);
    if (func_003D3CB0_00397E98(&to_me, &axis, 2, 0, 0) != 0) {
        func_0038CE20((f32 *)&to_me, (f32 *)&up, 0.25f);
        vec_add_ab(&m->pos, &D_L01_001EAA00.hit, &to_me);
    }
    hit.flags = 0x1130000;
    *(vu0_q *)&hit.vel = *(vu0_q *)&vel;
    hit.moby = m;
    hit.f1C = (D_L01_002C5600_00397E98 + D_001425C0_00397E98[0x3F])->f6C;
    hit.i20 = 1;
    func_0038CF68_00397E98(&hit.vel, &hit.vel, 1.5f);
    hit.vel.w = 5627.925f;
    hit.b18 = 3;
    hit.b19 = 1;
    hit.oclass = m->oclass;
    level = (D_L01_002C5600_00397E98 + D_001425C0_00397E98[0x3F])->level;
    if (found == 0) {
        if (func_003D3CB0_00397E98(&old, &m->pos, 0, D_001A71A0[0], &hit) == 0) {
            goto no_hit;
        }
    } else if (target != 0) {
        func_L01_00446978(target, &hit);
    }
    if (D_L01_001EAA00.object != 0) {
        if (D_L01_001EAA00.object != D_001A71A0[0] && D_L01_001EAA00.object != (Moby_00397E98 *)vars->owner) {
            owner = m;
            m->kind = 2;
            *(vu0_q *)&m->pos = *(vu0_q *)&D_L01_001EAA00.hit;
        }
    } else if (D_L01_001EAA00.count > 0) {
        m->kind = 1;
        *(vu0_q *)&m->pos = *(vu0_q *)&D_L01_001EAA00.hit;
    }
    if (level >= 4) {
        func_0038CF68_00397E98(&rot, &D_L01_001EAA00.normal, 1.0f);
        vec_add_ab(&side, &D_L01_001EAA00.hit, &rot);
        func_L01_003303B8(&side, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 1.5f, 0.0f, 0.0f, 2.0f,
                          D_L01_001D673C == 0, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7,
                          0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        heading = func_0038D160((D_L01_001E2A40_00397E98 + D_001D52F0)->x - m->pos.x,
                                (D_L01_001E2A40_00397E98 + D_001D52F0)->y - m->pos.y);
        for (j = 6; j >= 0; j--) {
            f32 a, r, s, u;
            Row_00397E98 *w;
            a = func_0038DAB8(heading, func_L01_00443A18(0.0f, 1.3962634f));
            v150.x = func_0038D098(a) * func_003824E0(0.1f, 0.2f);
            v150.y = func_0038D0B0(a) * func_003824E0(0.1f, 0.2f);
            v150.z = 0.0f;
            v150.z = func_003824E0(-0.5f, 8.0f) * 0.0166666675f;
            side.x += func_003824E0(-0.4f, 0.4f);
            side.y += func_003824E0(-0.4f, 0.4f);
            side.z += func_003824E0(-0.4f, 0.4f);
            r = func_003824E0(1.0f, 3.0f);
            s = func_003824E0(15.0f, 20.0f);
            u = func_003824E0(0.7f, 0.9f);
            w = D_L01_002C5600_00397E98 + D_001425C0_00397E98[0x3F];
            func_L01_00344A88(&side, &v150, 0x32, 0x64, 1, 0, 0x12C, r, s, u, w->f6C * 0.2f, m, 1, 0);
        }
        for (j = 0; j < 2; j++) {
            f32 r, s;
            r = func_003824E0(0.08726646f, 0.5235988f);
            s = func_00382538();
            func_00382760(&v150, func_003824E0(8.0f, 15.0f) * 0.0166666675f, s, r);
            func_L01_003298C8(&m->pos, &v150, func_00382498(100, 130), 2, 1, 0x80404040, 0, 1, 0x32, 0x78, 2.5f, 14.6f);
        }
        for (k = 14; k >= 0; k--) {
            f32 a, u, z;
            s32 n, life;
            n = (s32)func_L01_00443A18(2.0f, 6.0f);
            v150.x = m->pos.x + func_003824E0(-0.2f, 0.2f);
            v150.y = m->pos.y + func_003824E0(-0.2f, 0.2f);
            v150.z = m->pos.z + func_003824E0(-0.2f, 0.2f);
            z = func_003824E0(0.175f, 0.35f);
            u = func_003824E0(7.0f, 10.0f);
            a = func_0038DAB8(heading, func_L01_00443A18(0.0f, 1.3962634f));
            u *= 0.0166666675f;
            v160.x = func_0038D098(a) * u;
            v160.y = func_0038D0B0(a) * u;
            v160.z = 0.0f;
            v160.z = func_003824E0(0.0f, 12.0f) * 0.0166666675f;
            life = func_00382498(0x5A, 0x96);
            p = func_L01_004713C8_00397E98(&v150, &v160, life, 0x273538, n, 0x7F, 0x7F, z * 210000.0f, z * 210000.0f, 0.00405555591f, 1);
            if (p != 0) {
                p[2] = D_L01_00221098_00397E98[97][func_00382468(3) + 10];
                p[3] = 0x44;
            }
        }
    }
no_hit:
    if (m->kind != 0) {
        if ((D_L01_002C5600_00397E98 + D_001425C0_00397E98[0x3F])->level >= 4) {
            func_003A52A0(1, 0, m);
        } else {
            func_003A52A0(0, 0, m);
        }
        func_003C5180(&m->pos, &v150, 1);
        n = 1;
        if (D_L01_001EAA00.object != 0 && D_L01_001EAA00.count <= 0) {
            vec_sub_ab(&v160, &D_L01_001E29C0, &m->pos);
            func_0038CF68_00397E98(&v160, &v160, 1.0f);
        } else {
            func_0038CF68_00397E98(&v160, &D_L01_001EAA00.normal, 1.0f);
            if (0.1f <= fabs_asm(func_0038CE68(&v160, &v150))) {
                n = 0;
            }
        }
        if (n != 0) {
            func_003C3D30(&m->pos, 0, 0, 0.5f);
        }
        func_L01_004C7D98(&m->pos, &mat[2]);
        side.y = side.x = mat[2].z;
        side.z = -(mat[2].x + mat[2].y);
        func_0038CF68_00397E98(&mat[0], &side, 1.0f);
        func_0038CE90(&mat[1], &mat[0], &mat[2]);
        mat[0].w = mat[1].w = mat[2].w = 0.0f;
        if (level == 0) {
            func_L01_003303B8(&m->pos, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 0.6f, 0.0f, 0.0f, 2.0f,
                              0, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7,
                              0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        } else if (level == 1) {
            func_L01_003303B8(&m->pos, 1, 0x19, 0x14, 0x14, 0x14, 0x23, 2, 1.0f, 0.0f, 0.0f, 2.0f,
                              0, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7,
                              0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            vec_sub_ba(&rot, &D_L01_001E2A40, &m->pos);
            func_0038CF68_00397E98(&rot, &rot, 0.5f);
            vec_add_ab(&at, &m->pos, &rot);
            func_L01_0046B458(&at, 0x1C, 10.5f, 0.1f, 0xBFFF4020, 2, 1, D_L01_001D66B0, 0.0f, 1);
            func_L01_0046B458(&at, 0x1C, 7.5f, 0.1f, 0xBFFF8040, 2, -1, D_L01_001D66B0, 0.0f, 1);
            func_L01_0046B458(&at, 0x1C, 5.25f, 0.1f, 0xC0FF8080, 2, 1, D_L01_001D66B0, 0.0f, 1);
            func_L01_0046B458(&at, 0x1C, 3.75f, 0.1f, 0xB0FF8080, 2, -1, D_L01_001D66B0, 0.0f, 1);
            func_L01_00470C78(&at, 40, 3.6f, 1.4f, 0x46787878, 2, 2, D_L01_001D66B0, 0, 2, 6, 1);
            func_L01_00470C78(&at, 40, 6.8f, 1.4f, 0x46787878, 2, -1, D_L01_001D66B0, 1, 2, 6, 1);
            func_L01_00470C78(&at, 40, 8.0f, 3.0f, 0x2D787878, 2, 1, D_L01_001D66B0, 1, 2, 6, 1);
            for (i = 0; i < 4; i++) {
                f32 r, s;
                u8 *q;
                r = func_00382538();
                s = func_003824E0(0.87266463f, 1.5707964f);
                func_00382760(&dir, func_003824E0(4.0f, 9.0f) * 0.0166666675f, r, s);
                dir.w = 0.0f;
                func_0038D000(&dir, &dir, mat);
                q = func_L01_0031E788((u8 *)&m->pos, (f32 *)&dir, i, 0, 1);
                if (q != 0) {
                    *(s32 *)(q + 0xB8) = m->bB8;
                }
            }
        } else if (level == 2) {
            func_L01_003303B8(&m->pos, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1.0f, 0.0f, 0.0f, 2.0f,
                              0, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7,
                              0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            vec_sub_ba(&rot, &D_L01_001E2A40, &m->pos);
            func_0038CF68_00397E98(&rot, &rot, 0.5f);
            vec_add_ab(&at, &m->pos, &rot);
            func_L01_0046B458(&at, 0x1C, 10.5f, 0.1f, 0xBFFF4020, 2, 1, D_L01_001D66B0, 0.0f, 1);
            func_L01_0046B458(&at, 0x1C, 7.5f, 0.1f, 0xBFFF8040, 2, -1, D_L01_001D66B0, 0.0f, 1);
            func_L01_0046B458(&at, 0x1C, 5.25f, 0.1f, 0xC0FF8080, 2, 1, D_L01_001D66B0, 0.0f, 1);
            func_L01_0046B458(&at, 0x1C, 3.75f, 0.1f, 0xB0FF8080, 2, -1, D_L01_001D66B0, 0.0f, 1);
            func_L01_00470C78(&at, 40, 3.6f, 1.4f, 0x46787878, 2, 2, D_L01_001D66B0, 0, 2, 6, 1);
            func_L01_00470C78(&at, 40, 6.8f, 1.4f, 0x46787878, 2, -1, D_L01_001D66B0, 1, 2, 6, 1);
            func_L01_00470C78(&at, 40, 8.0f, 3.0f, 0x2D787878, 2, 1, D_L01_001D66B0, 1, 2, 6, 1);
            for (i = 0; i < 6; i++) {
                f32 r, s;
                u8 *q;
                r = func_00382538();
                s = func_003824E0(0.87266463f, 1.5707964f);
                func_00382760(&dir, func_003824E0(4.0f, 9.0f) * 0.0166666675f, r, s);
                dir.w = 0.0f;
                func_0038D000(&dir, &dir, mat);
                q = func_L01_0031E788((u8 *)&m->pos, (f32 *)&dir, i, 0, 1);
                if (q != 0) {
                    *(s32 *)(q + 0xB8) = m->bB8;
                }
            }
        } else if (level == 3) {
            func_L01_003303B8(&m->pos, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1.0f, 0.0f, 0.0f, 2.0f,
                              0, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7,
                              0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            vec_sub_ba(&rot, &D_L01_001E2A40, &m->pos);
            func_0038CF68_00397E98(&rot, &rot, 0.5f);
            vec_add_ab(&at, &m->pos, &rot);
            func_L01_0046B458(&at, 0x1C, 10.5f, 0.1f, 0xBFFF4020, 2, 1, D_L01_001D66B0, 0.0f, 1);
            func_L01_0046B458(&at, 0x1C, 7.5f, 0.1f, 0xBFFF8040, 2, -1, D_L01_001D66B0, 0.0f, 1);
            func_L01_0046B458(&at, 0x1C, 5.25f, 0.1f, 0xC0FF8080, 2, 1, D_L01_001D66B0, 0.0f, 1);
            func_L01_0046B458(&at, 0x1C, 3.75f, 0.1f, 0xB0FF8080, 2, -1, D_L01_001D66B0, 0.0f, 1);
            func_L01_00470C78(&at, 40, 3.6f, 1.4f, 0x46787878, 2, 2, D_L01_001D66B0, 0, 2, 6, 1);
            func_L01_00470C78(&at, 40, 6.8f, 1.4f, 0x46787878, 2, -1, D_L01_001D66B0, 1, 2, 6, 1);
            func_L01_00470C78(&at, 40, 8.0f, 3.0f, 0x2D787878, 2, 1, D_L01_001D66B0, 1, 2, 6, 1);
            for (i = 0; i < 6; i++) {
                f32 r, s;
                u8 *q;
                r = func_00382538();
                s = func_003824E0(0.6981317f, 1.3089969f);
                func_00382760(&dir, func_003824E0(4.0f, 12.0f) * 0.0166666675f, r, s);
                dir.w = 0.0f;
                func_0038D000(&dir, &dir, mat);
                q = func_L01_0031E788((u8 *)&m->pos, (f32 *)&dir, i, 1, 1);
                if (q != 0) {
                    *(s32 *)(q + 0xB8) = m->bB8;
                }
            }
        }
            func_L01_00399A50(m, &v150, owner);
kill:
            func_L01_0044BEC8(m, D_L01_001E0140);
            func_L01_004C8668(vars->sound);
            func_003C2880(m);
    } else if (func_0038CB00(&vars->timer) != 0 || 75.0f < func_0038CF38(&m->pos, D_001A4C60)) {
        func_L01_0044BEC8(m, D_L01_001E0140);
        func_L01_004C8668(vars->sound);
        func_003C2880(m);
    }
}
/* localdecomp:end func_L01_00397E98 */
