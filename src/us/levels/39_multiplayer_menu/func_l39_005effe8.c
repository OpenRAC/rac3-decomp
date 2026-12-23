#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
/* Regional counterpart using the existing C for func_L01_004A9E58 (src/levels/shared/L01_004A9E58.c). */
#include "common.h"


/* localdecomp:start func_L39_005EFFE8 */
#include "vu0.h"
typedef struct {
    u8 pad00[0x10];
    vu0_v4 v10;
    u8 f20;
    u8 pad21[0x9F];
    u8 mC0[0x40];
} SoundOwnerMoby;
typedef struct {
    u8 pad00[0x18];
    u8 f18;
    u8 f19;
    s16 f1A;
    s32 f1C;
} SoundDef;
typedef struct {
    u32 handle;
    SoundDef *info;
    u8 pad08[4];
    s16 vol;
    u8 pad0E[2];
    u8 state;
    u8 pad11[2];
    u8 f13;
    s32 f14;
    s32 f18;
    SoundOwnerMoby *obj;
    vu0_v4 pos;
    vu0_v4 v30;
    s32 f40;
    u8 pad44[8];
    s32 f4C;
    u8 pad50[8];
    u32 flags;
    u8 pad5C[0x24];
} SoundSlot;
typedef struct {
    s32 vol[6];
    u8 pad18[0x28];
    u8 f40;
    u8 f41;
    u8 f42;
    u8 f43;
    s32 f44;
    u8 pad48[0x48];
    s32 f90[9];
    s32 fB4;
    u8 padB8[8];
    SoundSlot ent[52];
    u8 pad1AC0[0x60];
    s32 f1B20;
} SoundSystemState;
extern u8 mp_sound_state_us[];
extern s32 mp_last_local_player_index_us;
__asm__(".extern D_L39_00242A94, 16");
extern s32 D_L39_0024E3D0[];
extern u8 mp_game_cameras_us[];
extern s32 D_L39_00241268;
__asm__(".extern D_L39_00241268, 16");
extern s32 D_L39_002412A8;
extern s32 func_00193680(void);
extern void func_L39_005EEF00(void);
extern void func_00194CB8(s32, s32, s32, s32, s32);
extern void func_00194D30(s32, s32, s32, s32);
extern void func_00193CA0(s32, s32);
extern void func_00388440(void *, s32, s32);
extern void func_003888C8(void *, void *, void *);
extern s32 func_0039EB38(void *, void *, void *, void *);
extern s32 func_0039EB98(void *, void *);
extern void func_00193E88(s32);
extern void func_00193F70(s32, void *, void *);
extern void func_00193FF8(s32, s32, s32, s32, s32, s32, void *, void *);
extern void func_00193E28(s32, s32, s32, s32, s32, s32, void *, void *);
extern void func_003A0130(s32, long);
extern void func_003A00E8(s32, long);
extern void stream_update_mp_us(void);
extern void func_00194760(void);
extern void func_00194758(void);

static __inline__ void track_004A9E58(vu0_v4 *vel, vu0_v4 *cur, vu0_v4 *prev) {
    vec_sub_ab(vel, cur, prev);
    *prev = *cur;
}

s32 func_L39_005EFFE8(void) {
    s32 *arr[4];
    vu0_v4 delta;
    f32 zero;
    s32 n;
    s32 dim;
    s32 i;
    s32 ja, jb, jc, jd, je;
    u8 *p;
    u32 *fl;

    n = mp_last_local_player_index_us + 1;
    dim = D_L39_0024E3D0[0];
    func_00193680();
    zero = 0.0f;
    func_L39_005EEF00();
    if (((SoundSystemState *)mp_sound_state_us)->f43 & 8) {
        func_00194CB8(2, 0, 0, 0, 0);
    } else if (((SoundSystemState *)mp_sound_state_us)->f43 & 0x13) {
        func_00194CB8(2, ((SoundSystemState *)mp_sound_state_us)->f40, ((SoundSystemState *)mp_sound_state_us)->fB4, ((SoundSystemState *)mp_sound_state_us)->f41, ((SoundSystemState *)mp_sound_state_us)->f42);
    } else if (((SoundSystemState *)mp_sound_state_us)->f43 & 4) {
        func_00194D30(2, ((SoundSystemState *)mp_sound_state_us)->fB4, 0xC, 3);
    }
    ((SoundSystemState *)mp_sound_state_us)->f43 = 0;
    if (((SoundSystemState *)mp_sound_state_us)->f1B20 & 2) {
        s32 v = ((SoundSystemState *)mp_sound_state_us)->vol[1];
        if (dim) {
            v = v * 3 / 5;
        }
        ((SoundSystemState *)mp_sound_state_us)->vol[1] = v;
        func_00193CA0(1, v);
    }
    if (((SoundSystemState *)mp_sound_state_us)->f1B20 & 1) {
        func_00193CA0(0, ((SoundSystemState *)mp_sound_state_us)->vol[0]);
    }
    if (((SoundSystemState *)mp_sound_state_us)->f1B20 & 8) {
        func_00193CA0(3, ((SoundSystemState *)mp_sound_state_us)->vol[3]);
    }
    if (((SoundSystemState *)mp_sound_state_us)->f1B20 & 0x10) {
        func_00193CA0(4, ((SoundSystemState *)mp_sound_state_us)->vol[4]);
    }
    if (((SoundSystemState *)mp_sound_state_us)->f1B20 & 4) {
        func_00193CA0(2, ((SoundSystemState *)mp_sound_state_us)->vol[2]);
        func_00193CA0(6, ((SoundSystemState *)mp_sound_state_us)->vol[2]);
    }
    if (((SoundSystemState *)mp_sound_state_us)->f1B20 & 0x20) {
        func_00193CA0(5, ((SoundSystemState *)mp_sound_state_us)->vol[5]);
    }

    fl = (u32 *)0x70000000;
    p = (u8 *)0x70000000 + 0xD0;
    for (ja = 0; ja < n; ja++) {
        arr[ja] = (s32 *)p;
        p += 0xD0;
    }
    func_00388440((void *)0x70000000, 0, p - (u8 *)0x70000000);

    for (i = 0; i < 52; i++) {
        SoundOwnerMoby *obj;
        s32 dead;
        s32 mode;

        if (((SoundSystemState *)mp_sound_state_us)->ent[i].state != 7) {
            if (((SoundSystemState *)mp_sound_state_us)->ent[i].handle == 0) {
                continue;
            }
            if (((SoundSystemState *)mp_sound_state_us)->ent[i].handle == 0xFFFFFFFF) {
                continue;
            }
        }
        obj = ((SoundSystemState *)mp_sound_state_us)->ent[i].obj;
        dead = 0;
        if (obj != 0) {
            u8 st = obj->f20;
            if (st == 0xFE) {
                goto is_dead;
            }
            if (st == 0xFD) {
            is_dead:
                dead = 1;
            }
        }
        if (dead) {
            ((SoundSystemState *)mp_sound_state_us)->ent[i].obj = 0;
        }
        if (((SoundSystemState *)mp_sound_state_us)->ent[i].state == 4 || (((SoundSystemState *)mp_sound_state_us)->ent[i].state != 6 && dead && ((SoundSystemState *)mp_sound_state_us)->ent[i].info->f18 != 0)) {
            fl[i] = 0x20;
            continue;
        }
        mode = D_L39_002412A8;
        if (mode != 0 && mode != 2 && mode != 6 && ((SoundSystemState *)mp_sound_state_us)->ent[i].state != 7) {
            fl[i] = 0x10;
            continue;
        }
        {
            if (((SoundSystemState *)mp_sound_state_us)->ent[i].obj != 0 && !(((SoundSystemState *)mp_sound_state_us)->ent[i].flags & 8)) {
                if (((SoundSystemState *)mp_sound_state_us)->ent[i].flags & 0x40) {
                    vu0_v4 tmp;
                    func_003888C8(&tmp, &((SoundSystemState *)mp_sound_state_us)->ent[i].v30, obj->mC0);
                    vec_add_ba(&tmp, &tmp, &obj->v10);
                    track_004A9E58(&delta, &tmp, &((SoundSystemState *)mp_sound_state_us)->ent[i].pos);
                } else {
                    ((SoundSystemState *)mp_sound_state_us)->ent[i].pos.z -= 1.0f;
                    track_004A9E58(&delta, &((SoundSystemState *)mp_sound_state_us)->ent[i].obj->v10, &((SoundSystemState *)mp_sound_state_us)->ent[i].pos);
                    ((SoundSystemState *)mp_sound_state_us)->ent[i].pos.z += 1.0f;
                }
            } else {
                qzero(&delta);
            }
        }
        {
            s32 share[4];
            if (!(((SoundSystemState *)mp_sound_state_us)->ent[i].flags & 0x10)) {
                for (jb = 0; jb < n; jb++) {
                    share[jb] = func_0039EB38(&((SoundSystemState *)mp_sound_state_us)->ent[i], &((SoundSystemState *)mp_sound_state_us)->ent[i].pos, mp_game_cameras_us + jb * 0x460, (void *)1);
                    arr[jb][i] = share[jb] * ((SoundSystemState *)mp_sound_state_us)->ent[i].vol / 1024;
                }
                if (!(((SoundSystemState *)mp_sound_state_us)->ent[i].info->f19 & 2)) {
                    fl[i] |= 8;
                }
            } else {
                for (jc = 0; jc < n; jc++) {
                    share[jc] = 0x400;
                    arr[jc][i] = ((SoundSystemState *)mp_sound_state_us)->ent[i].vol;
                }
            }
            if (dim && !(((SoundSystemState *)mp_sound_state_us)->ent[i].info->f19 & 4) && zero < ((SoundSystemState *)mp_sound_state_us)->ent[i].pos.z) {
                for (jd = 0; jd < n; jd++) {
                    arr[jd][i] /= 2;
                }
            }
            fl[i] |= 1;
            {
                s32 s1 = 0;
                s32 s2 = 0;
                for (je = 0; je < n; je++) {
                    s1 += share[je];
                    s2 += arr[je][i];
                }
                s1 = s1 < 0x400 - D_L39_00241268 ? s1 : 0x400 - D_L39_00241268;
                s2 = s2 < 0x400 - D_L39_00241268 ? s2 : 0x400 - D_L39_00241268;
                if (s1 < 0x20 && s2 < 0x20 && (((SoundSystemState *)mp_sound_state_us)->ent[i].flags & 4)) {
                    fl[i] = 0x20;
                }
            }
        }
    }

    for (i = 0; i < 52; i++) {
        u32 f;
        u32 h;
        if (fl[i] == 0) {
            continue;
        }
        h = ((SoundSystemState *)mp_sound_state_us)->ent[i].handle;
        ((SoundSystemState *)mp_sound_state_us)->ent[i].handle = 0xFFFFFFFF;
        f = fl[i];
        if (f & 0x20) {
            if (((SoundSystemState *)mp_sound_state_us)->ent[i].state == 7) {
                ((SoundSystemState *)mp_sound_state_us)->ent[i].obj = 0;
                ((SoundSystemState *)mp_sound_state_us)->ent[i].f40 = 0;
                ((SoundSystemState *)mp_sound_state_us)->ent[i].state = 0;
                continue;
            }
            func_00193E88(h);
            ((SoundSystemState *)mp_sound_state_us)->ent[i].state = 6;
            func_00193F70(h, func_003A0130, &((SoundSystemState *)mp_sound_state_us)->ent[i]);
            ((SoundSystemState *)mp_sound_state_us)->ent[i].f4C = ((SoundSystemState *)mp_sound_state_us)->ent[i].f13;
        } else if (f & 0x10) {
            func_00193F70(h, func_003A0130, &((SoundSystemState *)mp_sound_state_us)->ent[i]);
            ((SoundSystemState *)mp_sound_state_us)->ent[i].f4C = ((SoundSystemState *)mp_sound_state_us)->ent[i].f13;
        } else {
            s32 f14 = ((SoundSystemState *)mp_sound_state_us)->ent[i].f14;
            s32 mode = f14 ? 0x11 : 1;
            s32 f18 = ((SoundSystemState *)mp_sound_state_us)->ent[i].f18;
            s32 pan = 0;
            s32 aux = 0;
            s32 sum;
            s32 k;
            SoundDef *info;
            if (f18) {
                aux = f18;
                mode |= 8;
            }
            if (f & 2) {
                mode |= 6;
                pan = func_0039EB98(&((SoundSystemState *)mp_sound_state_us)->ent[i], &((SoundSystemState *)mp_sound_state_us)->ent[i].pos);
            }
            sum = 0;
            for (k = 0; k < n; k++) {
                sum += arr[k][i];
            }
            sum = sum < 0x400 - D_L39_00241268 ? sum : 0x400 - D_L39_00241268;
            if (((SoundSystemState *)mp_sound_state_us)->ent[i].state != 7) {
                func_00193FF8(h, mode, sum, pan, aux, f14, func_003A0130, &((SoundSystemState *)mp_sound_state_us)->ent[i]);
                ((SoundSystemState *)mp_sound_state_us)->ent[i].f4C = ((SoundSystemState *)mp_sound_state_us)->ent[i].f13;
            } else {
                info = ((SoundSystemState *)mp_sound_state_us)->ent[i].info;
                if (info == 0 || ((SoundSystemState *)mp_sound_state_us)->f90[info->f1C] == -1 || ((SoundSystemState *)mp_sound_state_us)->f90[info->f1C] == 0) {
                    ((SoundSystemState *)mp_sound_state_us)->ent[i].obj = 0;
                    ((SoundSystemState *)mp_sound_state_us)->ent[i].f40 = 0;
                    ((SoundSystemState *)mp_sound_state_us)->ent[i].state = 0;
                } else {
                    ((SoundSystemState *)mp_sound_state_us)->ent[i].state = 1;
                    func_00193E28(((SoundSystemState *)mp_sound_state_us)->f90[info->f1C], info->f1A, sum, pan, aux, f14, func_003A00E8, &((SoundSystemState *)mp_sound_state_us)->ent[i]);
                }
            }
        }
    }
    stream_update_mp_us();
    func_00194760();
    func_00193680();
    func_00194758();
    ((SoundSystemState *)mp_sound_state_us)->f44 = 0;
    return 0;
}
/* localdecomp:end func_L39_005EFFE8 */
