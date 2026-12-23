#include "common.h"

/* localdecomp:start func_L39_005A61D8 */
/* The memory-card state machine (the frontbin's func_0039C410 with four more states, 32 to 35,
   and rac2's func_00298F00). Needs @ps2as: retail builds D_2412DC's address with lui/addiu although
   gcc treats the sized word as small data (Ps2EeAs learns the size only at the end of the file),
   which keeps it one insn until reload and gives the 0x258 chain $v0 in state 23. In a run of
   independent zero stores sched1 emits the last first, so the source order is state, cur, busy
   (and sub before index in states 32 and 34). */
extern struct { u8 pad[0x64C]; s32 f64C; s32 pad650[4]; s32 f660; s32 f664; } D_1F0A00;
extern s32 func_L39_0059A218();
extern void func_L39_005A8CC8(void);
extern u8 D_L39_00499348[], D_L39_004995D8[];
typedef struct {
    s32 port;  s32 slot;  s32 type;  s32 free;
    s32 info_result;   s32 format;   s16 save_index;   s16 header_index;   s32 bonus_count;
    s32 used_kb;   s32 load_errors;   s32 main_size;   s32 level_size;   s32 f30;
    u8 p34[0x18]; s32 f4C; u8 p50[0x18]; s32 f68; u8 p6C[0x18]; s32 f84; u8 p88[0x18];
} McCard_005A61D8;
typedef struct {
    McCard_005A61D8 c[2];
    s32 command, result, f148, port, level_index, busy, fd, state, step, queued_state, queued_port, error_code, error_port, buffer, size, f17C, poll_port, idle_frames, used_kb;
} McState_005A61D8;
typedef struct { u8 p0[0x10]; s32 size; u8 p14[0xC]; u8 name[0x20]; } McDirEntry_005A61D8;
typedef struct { s32 type; s32 size; u8 d[0x40]; } McRecord_005A61D8;
typedef struct { u8 p0[0x48]; s32 f48; } McFlags_005A61D8;
extern McState_005A61D8 D_1A43E0;
extern McFlags_005A61D8 D_1A4610;
extern McDirEntry_005A61D8 D_L39_00268C40[];
extern u8 D_L39_00268C60[];
extern char D_2411F8[], D_241210[], D_241228[], D_24123D[], D_241248[], D_24125D[], D_241268[];
extern char D_24127D[], D_241298[], D_2412AD[], D_2412B8[];
extern u32 D_2412DC;
extern char D_L39_002430F8[], D_L39_00243100[], D_L39_00243108[], D_L39_00243110[], D_L39_00243130[], D_L39_00243150[];
extern char D_L39_00243170[], D_L39_00243190[], D_L39_002431B0[], D_L39_002431D0[];
__asm__(".extern D_001D79B8_sda, 4");
extern s32 D_001D79B8_sda;
extern s16 D_225664[];
extern u8 D_21E260[], D_21E268[], D_224260[];
extern s32 func_13B838(s32, s32 *, s32 *);
extern s32 func_13B958(s32, s32, s32 *, s32 *, s32 *);
extern s32 func_13BC30(s32, s32);
extern s32 func_13BE30(s32, s32);
extern s32 func_13BAD8(s32, s32, char *, s32, s32, void *);
extern s32 func_11D534(s32, s32, s32);
extern s32 func_1205B0(u8 *, char *);
extern s32 func_120B70(u8 *, char *, s32);
extern void func_1206F4();
extern s32 func_120048();
extern s32 func_13B1F8(s32, s32, char *, s32);
extern s32 func_13B5A8(s32, void *, s32);
extern s32 func_13B6C0(s32, void *, s32);
extern s32 func_13B358(s32);
extern s32 func_13B320(s32, s32, char *);
extern s32 func_13BD00(s32, s32, char *);
extern s32 func_13B418(s32, s32, s32);
extern s32 func_L39_005C29A0(s32, s32, s32);
extern s32 func_0039E7C8();
extern s32 func_0039E788();
extern void func_L39_005A88B0();
extern s32 func_L39_005A8968();

void func_L39_005A61D8(void) {
    s32 found[4];
    char path[0x40];
    s32 t;

    if (D_1A43E0.busy != 0) {
        D_1A43E0.busy = func_13B838(1, &D_1A43E0.command, &D_1A43E0.result) == 0;
        return;
    }
    D_1A43E0.busy = 1;
    switch (D_1A43E0.state) {
    case 0:
        if ((u32)D_1A43E0.poll_port >= 2) D_1A43E0.poll_port = 0;
        if (func_13B958(D_1A43E0.c[D_1A43E0.poll_port].port, D_1A43E0.c[D_1A43E0.poll_port].slot, &D_1A43E0.c[D_1A43E0.poll_port].type, &D_1A43E0.c[D_1A43E0.poll_port].free, &D_1A43E0.c[D_1A43E0.poll_port].format) == 0) D_1A43E0.state = 1;
        break;
    case 1:
        if (D_1A43E0.result != 0) {
            D_1A43E0.c[D_1A43E0.poll_port].save_index = -4;
            D_1A43E0.c[D_1A43E0.poll_port].info_result = D_1A43E0.result;
            D_1A43E0.c[D_1A43E0.poll_port].load_errors = -1;
            D_1A43E0.c[D_1A43E0.poll_port].used_kb = 0;
            D_1A43E0.c[D_1A43E0.poll_port].f30 = -1;
            D_1A43E0.c[D_1A43E0.poll_port].f4C = -1;
            D_1A43E0.c[D_1A43E0.poll_port].f68 = -1;
            D_1A43E0.c[D_1A43E0.poll_port].f84 = -1;
            D_1A43E0.c[D_1A43E0.poll_port].bonus_count = 0;
        }
        D_1A43E0.poll_port++;
        if (D_1A43E0.queued_port < D_1A43E0.poll_port && D_1A43E0.queued_state >= 0) {
            D_1A43E0.state = 2;
            if (D_1A43E0.queued_port >= 0) {
                if (D_1A43E0.c[D_1A43E0.queued_port].info_result == 0 || D_1A43E0.queued_state == 0x18) {
                    D_1A43E0.port = D_1A43E0.queued_port;
                    D_1A43E0.state = D_1A43E0.queued_state;
                    D_1A43E0.error_code = 0;
                } else {
                    D_1A43E0.error_code = 0x271A;
                }
            } else {
                D_1A43E0.error_code = 0x271A;
            }
            D_1A43E0.queued_state = -1;
            D_1A43E0.queued_port = -1;
        } else {
            if (D_1A43E0.poll_port < 2) D_1A43E0.state = 0; else D_1A43E0.state = 2;
            D_1A43E0.busy = 0;
        }
        break;
    case 2:
        D_1A43E0.idle_frames++;
        if (D_1A43E0.queued_state >= 0 || D_1A43E0.idle_frames > 10) {
            D_1A43E0.idle_frames = 0;
            D_1A43E0.poll_port = 0;
            D_1A43E0.state = 0;
        }
        D_1A43E0.busy = 0;
        break;
    case 3:
        if (D_1A43E0.c[D_1A43E0.port].format == 0) {
            if (func_13BC30(D_1A43E0.c[D_1A43E0.port].port, D_1A43E0.c[D_1A43E0.port].slot) == 0) D_1A43E0.state = 4;
        } else {
            D_1A43E0.busy = 0;
            D_1A43E0.state = 2;
        }
        break;
    case 4:
        if (D_1A43E0.result != 0) {
            D_1A43E0.error_code = 1;
            D_1A43E0.error_port = D_1A43E0.port;
            D_1A43E0.state = 0;
            D_1A43E0.port = 0;
            D_1A43E0.busy = 0;
            break;
        }
        D_1A43E0.state = 0;
        D_1A43E0.port = 0;
        D_1A43E0.busy = 0;
        break;
    case 5:
        if (D_1A43E0.c[D_1A43E0.port].format == 0) {
            if (func_13BE30(D_1A43E0.c[D_1A43E0.port].port, D_1A43E0.c[D_1A43E0.port].slot) == 0) D_1A43E0.state = 6;
        } else {
            D_1A43E0.busy = 0;
            D_1A43E0.state = 2;
        }
        break;
    case 6:
        if (D_1A43E0.result != 0) {
            D_1A43E0.error_code = 2;
            D_1A43E0.error_port = D_1A43E0.port;
            D_1A43E0.state = 0;
            D_1A43E0.port = 0;
            D_1A43E0.busy = 0;
            break;
        }
        D_1A43E0.state = 0;
        D_1A43E0.port = 0;
        D_1A43E0.busy = 0;
        break;
    case 7:
        if (func_13BAD8(D_1A43E0.c[D_1A43E0.port].port, D_1A43E0.c[D_1A43E0.port].slot, D_241210, 0, 0xB, D_L39_00268C40) == 0) {
            D_1A43E0.step = 0;
            D_1A43E0.state = 8;
        }
        break;
    case 8:
        switch (D_1A43E0.step) {
        case 0:
            if (D_1A43E0.result > 0) {
                s32 i, total, has_file1, has_file2, has_file3, has_file4, n, total2;
                has_file1 = 0;
                func_11D534((s32)found, 0, 0x10);
                has_file2 = 0;
                has_file3 = 0;
                has_file4 = 0;
                i = 0;
                total = 0;
                for (; i < D_1A43E0.result; i++) {
                    McDirEntry_005A61D8 *entry = &D_L39_00268C40[i];
                    total += (u32)(entry->size + 0x3FF) >> 10;
                    if (func_1205B0(D_L39_00268C40[i].name, D_24123D) == 0) has_file1 = 1;
                    if (func_1205B0(D_L39_00268C40[i].name, D_24125D) == 0) has_file2 = 1;
                    if (func_1205B0(D_L39_00268C40[i].name, D_24127D) == 0) has_file3 = 1;
                    if (func_1205B0(D_L39_00268C40[i].name, D_2412AD) == 0) has_file4 = 1;
                    if (func_120B70(D_L39_00268C40[i].name, D_L39_002430F8, 4) == 0 && func_120B70(D_L39_00268C40[i].name + 5, D_L39_00243100, 4) == 0) {
                        n = entry->name[4] - '0';
                        if (n >= 0) {
                            if (n < 4) found[n] = 1;
                        }
                    }
                }
                total2 = total + 1;
                total = total2 + (D_1A43E0.result + 1) / 2;
                if ((total == 0x257 || total == 0x258) && D_1A43E0.result == 10 && has_file1 && has_file2 && has_file3 && has_file4
                    && found[0] && found[1] && found[2] && found[3]) {
                    D_1A43E0.c[D_1A43E0.port].used_kb = 0;
                    D_1A43E0.c[D_1A43E0.port].save_index = -1;
                    D_1A43E0.step = 1;
                    D_1A43E0.busy = 0;
                    break;
                }
                D_1A43E0.c[D_1A43E0.port].used_kb = total;
                D_1A43E0.c[D_1A43E0.port].save_index = -2;
            } else {
                D_1A43E0.c[D_1A43E0.port].save_index = -2;
                if (D_1A43E0.result == -2) {
                    D_1A43E0.error_code = 3;
                    D_1A43E0.error_port = D_1A43E0.port;
                } else if (D_1A43E0.result >= 0) {
                    D_1A43E0.c[D_1A43E0.port].save_index = -2;
                } else if (D_1A43E0.result != -4) {
                    D_1A43E0.error_code = 4;
                    D_1A43E0.error_port = D_1A43E0.port;
                }
            }
            D_1A43E0.state = 0;
            D_1A43E0.port = 0;
            D_1A43E0.busy = 0;
            break;
        case 1:
            func_120048(path, D_2412B8, 0);
            if (func_13B1F8(D_1A43E0.c[D_1A43E0.port].port, D_1A43E0.c[D_1A43E0.port].slot, path, 1) == 0) D_1A43E0.step++;
            break;
        case 2:
            if (D_1A43E0.result >= 0) {
                D_1A43E0.fd = D_1A43E0.result;
                D_1A43E0.step = 3;
            } else {
                D_1A43E0.c[D_1A43E0.port].save_index = -2;
                D_1A43E0.error_port = D_1A43E0.port;
                if (D_1A43E0.result == -7) D_1A43E0.error_code = 0x2710;
                else if (D_1A43E0.result == -5) D_1A43E0.error_code = 0x2711;
                else if (D_1A43E0.result == -4) D_1A43E0.error_code = 0x2712;
                else if (D_1A43E0.result == -3) D_1A43E0.error_code = 0x2713;
                else if (D_1A43E0.result == -2) D_1A43E0.error_code = 3;
                else D_1A43E0.error_code = 4;
                D_1A43E0.state = 0;
                D_1A43E0.port = 0;
            }
            D_1A43E0.busy = 0;
            break;
        case 3:
            D_1A43E0.size = 8;
            if (func_13B5A8(D_1A43E0.fd, &D_1A43E0.c[D_1A43E0.port].main_size, 8) == 0) D_1A43E0.step = 4;
            break;
        case 4:
            if (D_1A43E0.result == D_1A43E0.size) {
                D_1A43E0.c[D_1A43E0.port].load_errors = 0;
                if (D_1A43E0.c[D_1A43E0.port].main_size != func_0039E6A8(D_L39_00499348)) D_1A43E0.c[D_1A43E0.port].load_errors++;
                if (D_1A43E0.c[D_1A43E0.port].level_size != func_0039E6A8(D_L39_004995D8)) D_1A43E0.c[D_1A43E0.port].load_errors++;
                D_1A43E0.busy = 0;
                D_1A43E0.step = 5;
            } else {
                D_1A43E0.c[D_1A43E0.port].save_index = -2;
                D_1A43E0.error_port = D_1A43E0.port;
                if (D_1A43E0.result >= 0) {
                    D_1A43E0.error_code = 0x2716;
                    if (func_13B358(D_1A43E0.fd) == 0) {
                        D_1A43E0.state = 0;
                        D_1A43E0.port = 0;
                        D_1A43E0.busy = 0;
                    }
                } else {
                    if (D_1A43E0.result == -5) D_1A43E0.error_code = 0x2711;
                    else if (D_1A43E0.result == -4) D_1A43E0.error_code = 0x2714;
                    else if (D_1A43E0.result == -3) D_1A43E0.error_code = 0x2715;
                    else if (D_1A43E0.result == -2) D_1A43E0.error_code = 3;
                    else D_1A43E0.error_code = 4;
                    D_1A43E0.state = 0;
                    D_1A43E0.port = 0;
                    D_1A43E0.busy = 0;
                }
            }
            break;
        case 5:
            if (func_13B358(D_1A43E0.fd) == 0) {
                D_1A43E0.busy = 0;
                D_1A43E0.state = 0x15;
            }
            break;
        }
        break;
    case 9:
        D_1A43E0.state = 10;
        D_1A43E0.used_kb = 6;
        D_1A43E0.step = 0;
        D_1A43E0.c[D_1A43E0.port].save_index = 0;
    case 10:
        switch (D_1A43E0.step) {
        case 0:
            if (D_1A43E0.c[D_1A43E0.port].free + D_1A43E0.c[D_1A43E0.port].used_kb >= 0x258) {
                D_1A43E0.step = 1;
            } else {
                D_1A43E0.error_code = 7;
                D_1A43E0.error_port = D_1A43E0.port;
                D_1A43E0.state = 0;
                D_1A43E0.port = 0;
            }
            D_1A43E0.busy = 0;
            break;
        case 1:
            if (func_13B320(D_1A43E0.c[D_1A43E0.port].port, D_1A43E0.c[D_1A43E0.port].slot, D_2411F8) == 0) D_1A43E0.step = 2;
            break;
        case 2:
            if (D_1A43E0.result == 0 || D_1A43E0.result == -4) {
                D_1A43E0.step = 3;
            } else {
                D_1A43E0.error_port = D_1A43E0.port;
                if (D_1A43E0.result == -3) D_1A43E0.error_code = 7;
                else if (D_1A43E0.result == -2) D_1A43E0.error_code = 6;
                else D_1A43E0.error_code = 0xD;
                D_1A43E0.state = 0;
                D_1A43E0.port = 0;
                D_1A43E0.busy = 0;
            }
            break;
        case 3: {
            s32 *ptr;
            ((s32 (*)())func_L39_0059A218)(D_1F0A00.f664 << 11, &ptr);
            ((void (*)(s32, s32, s32))func_L39_005C29A0)((s32)ptr, D_1F0A00.f660 + D_1F0A00.f64C, D_1F0A00.f664);
            D_1A43E0.step = 4;
            D_1A43E0.busy = 0;
            break;
        }
        case 4:
            if (D_225664[0] == 0) D_1A43E0.step = 5;
            D_1A43E0.busy = 0;
            break;
        case 5: case 9: case 13: case 17: case 22:
            switch (D_1A43E0.step) {
            case 5: func_1206F4(found, D_241228); break;
            case 9: func_1206F4(found, D_241248); break;
            case 22: func_1206F4(found, D_241268); break;
            case 13: func_1206F4(found, D_241298); break;
            case 17: func_120048(found, D_2412B8, D_1A43E0.c[D_1A43E0.port].save_index); break;
            }
            if (func_13B1F8(D_1A43E0.c[D_1A43E0.port].port, D_1A43E0.c[D_1A43E0.port].slot, (char *)found, 0x203) == 0) {
                D_1A43E0.fd = -1;
                D_1A43E0.step++;
            }
            break;
        case 6: case 10: case 14: case 18: case 23:
            if (D_1A43E0.result >= 0) {
                s32 *ptr;
                if (D_1A43E0.fd < 0) D_1A43E0.fd = D_1A43E0.result;
                ((s32 (*)())func_L39_0059A218)(D_1F0A00.f664 << 11, &ptr);
                switch (D_1A43E0.step) {
                case 6:
                    D_1A43E0.size = 0x3C4;
                    D_1A43E0.buffer = (s32)ptr + ptr[0];
                    D_1A43E0.used_kb++;
                    break;
                case 10:
                    D_1A43E0.size = ptr[3];
                    D_1A43E0.buffer = (s32)ptr + ptr[2];
                    D_1A43E0.used_kb += (D_1A43E0.size + 0x3FF) >> 10;
                    break;
                case 23:
                    D_1A43E0.size = (0x258 - D_1A43E0.used_kb) << 10;
                    D_1A43E0.buffer = (s32)&D_2412DC;
                    break;
                case 14: {
                    s32 n = func_0039E7C8(D_21E260, 0, &D_001D79B8_sda);
                    D_1A43E0.buffer = (s32)D_21E260;
                    D_1A43E0.size = n;
                    D_1A43E0.used_kb += (D_1A43E0.size + 0x3FF) >> 10;
                    break;
                }
                case 18: {
                    s32 n = func_0039E6A8(D_L39_00499348);
                    n += func_0039E6A8(D_L39_004995D8) * 0x25;
                    D_1A43E0.size = n + 8;
                    D_1A43E0.buffer = (s32)ptr + ptr[4];
                    D_1A43E0.used_kb += (D_1A43E0.size + 0x3FF) >> 10;
                    break;
                }
                }
                if (func_13B6C0(D_1A43E0.fd, (void *)D_1A43E0.buffer, D_1A43E0.size) == 0) D_1A43E0.step++;
            } else {
                D_1A43E0.error_code = 0xA;
                D_1A43E0.error_port = D_1A43E0.port;
                D_1A43E0.state = 0;
                D_1A43E0.port = 0;
                D_1A43E0.busy = 0;
            }
            break;
        case 7: case 11: case 15: case 19: case 24:
            if (D_1A43E0.result == D_1A43E0.size) {
                if (func_13B358(D_1A43E0.fd) == 0) D_1A43E0.step++;
            } else {
                D_1A43E0.error_port = D_1A43E0.port;
                if (D_1A43E0.result >= 0) {
                    D_1A43E0.error_code = 0xB;
                    if (func_13B358(D_1A43E0.fd) == 0) {
                        D_1A43E0.state = 0;
                        D_1A43E0.port = 0;
                        D_1A43E0.busy = 0;
                    }
                } else {
                    if (D_1A43E0.result == -4) D_1A43E0.error_code = 8;
                    else if (D_1A43E0.result == -3) D_1A43E0.error_code = 7;
                    else if (D_1A43E0.result == -2) D_1A43E0.error_code = 6;
                    else D_1A43E0.error_code = 0xD;
                    D_1A43E0.state = 0;
                    D_1A43E0.port = 0;
                    D_1A43E0.busy = 0;
                }
            }
            break;
        case 8: case 12: case 16: case 20:
            if (D_1A43E0.result == 0) {
                D_1A43E0.step++;
            } else {
                D_1A43E0.error_code = 0xC;
                D_1A43E0.error_port = D_1A43E0.port;
                D_1A43E0.state = 0;
                D_1A43E0.port = 0;
            }
            D_1A43E0.busy = 0;
            break;
        case 21:
            if (++D_1A43E0.c[D_1A43E0.port].save_index < 4) D_1A43E0.step = 0x11;
            else D_1A43E0.step++;
            D_1A43E0.busy = 0;
            break;
        case 25:
            D_1A43E0.c[D_1A43E0.port].main_size = func_0039E6A8(D_L39_00499348);
            D_1A43E0.c[D_1A43E0.port].level_size = func_0039E6A8(D_L39_004995D8);
            D_1A43E0.c[D_1A43E0.port].save_index = -1;
            D_1A43E0.c[D_1A43E0.port].load_errors = 0;
            D_1A43E0.state = 0;
            D_1A43E0.port = 0;
            break;
        }
        break;
    case 11:
        D_1A43E0.state = 12;
        D_1A43E0.step = 0;
        D_1A43E0.c[D_1A43E0.port].save_index = -2;
    case 12:
        switch (D_1A43E0.step) {
        case 0:
            if (func_13BAD8(D_1A43E0.c[D_1A43E0.port].port, D_1A43E0.c[D_1A43E0.port].slot, D_241210, 0, 1, D_L39_00268C40) == 0) D_1A43E0.step = 1;
            break;
        case 1:
            if (D_1A43E0.result == 1) {
                func_120048(found, D_L39_00243108, D_2411F8, D_L39_00268C60);
                if (func_13BD00(D_1A43E0.c[D_1A43E0.port].port, D_1A43E0.c[D_1A43E0.port].slot, (char *)found) == 0) D_1A43E0.step = 2;
                break;
            }
            if (D_1A43E0.result == 0) {
                D_1A43E0.step = 3;
            } else {
                D_1A43E0.error_port = D_1A43E0.port;
                if (D_1A43E0.result == -5) D_1A43E0.error_code = 0x10;
                else if (D_1A43E0.result == -4) D_1A43E0.error_code = 0xF;
                else if (D_1A43E0.result == -2) D_1A43E0.error_code = 0xE;
                else D_1A43E0.error_code = 0x12;
                D_1A43E0.state = 0;
                D_1A43E0.port = 0;
            }
            D_1A43E0.busy = 0;
            break;
        case 2:
            if (func_13BAD8(D_1A43E0.c[D_1A43E0.port].port, D_1A43E0.c[D_1A43E0.port].slot, D_241210, 1, 1, D_L39_00268C40) == 0) D_1A43E0.step = 1;
            break;
        case 3:
            if (func_13BD00(D_1A43E0.c[D_1A43E0.port].port, D_1A43E0.c[D_1A43E0.port].slot, D_2411F8) == 0) D_1A43E0.step = 4;
            break;
        case 4:
            if (D_1A43E0.result != 0) {
                D_1A43E0.error_port = D_1A43E0.port;
                if (D_1A43E0.result == -6) D_1A43E0.error_code = 0x11;
                else if (D_1A43E0.result == -5) D_1A43E0.error_code = 0x10;
                else if (D_1A43E0.result == -4) D_1A43E0.error_code = 0xF;
                else if (D_1A43E0.result == -2) D_1A43E0.error_code = 0xE;
                else D_1A43E0.error_code = 0x12;
            }
            D_1A43E0.state = 0;
            D_1A43E0.port = 0;
            D_1A43E0.busy = 0;
            break;
        }
        break;
    case 21:
        D_1A43E0.state = 0x16;
        D_1A43E0.c[D_1A43E0.port].header_index = -1;
        D_1A43E0.level_index = 0;
        break;
    case 22:
        D_1A43E0.c[D_1A43E0.port].header_index++;
        if (D_1A43E0.c[D_1A43E0.port].header_index < 4) {
            D_1A43E0.step = 0;
            D_1A43E0.state = 0x17;
        } else {
            D_1A43E0.state = 0;
            D_1A43E0.port = 0;
            D_1A43E0.busy = 0;
        }
        break;
    case 13:
        if (D_1A43E0.c[D_1A43E0.port].save_index < 0) {
            D_1A43E0.error_code = 0x13;
            D_1A43E0.state = 0;
            D_1A43E0.port = 0;
            D_1A43E0.busy = 0;
            break;
        }
        D_1A43E0.level_index = 0;
        D_1A43E0.step = 0;
        D_1A43E0.state = 14;
    case 14:
    case 23:
        switch (D_1A43E0.step) {
        case 0:
            if (D_1A43E0.state == 0x17) func_120048(found, D_2412B8, D_1A43E0.c[D_1A43E0.port].header_index);
            else func_120048(found, D_2412B8, D_1A43E0.c[D_1A43E0.port].save_index);
            if (func_13B1F8(D_1A43E0.c[D_1A43E0.port].port, D_1A43E0.c[D_1A43E0.port].slot, (char *)found, 1) == 0) D_1A43E0.step++;
            break;
        case 1:
            if (D_1A43E0.result >= 0) {
                D_1A43E0.fd = D_1A43E0.result;
                D_1A43E0.step = 2;
            } else {
                D_1A43E0.error_port = D_1A43E0.port;
                if (D_1A43E0.result == -7) D_1A43E0.error_code = 0x14;
                else if (D_1A43E0.result == -5) D_1A43E0.error_code = 0x15;
                else if (D_1A43E0.result == -4) D_1A43E0.error_code = 0x16;
                else if (D_1A43E0.result == -3) D_1A43E0.error_code = 0x17;
                else if (D_1A43E0.result == -2) D_1A43E0.error_code = 0x18;
                else D_1A43E0.error_code = 0x1C;
                D_1A43E0.state = 0;
                D_1A43E0.port = 0;
            }
            D_1A43E0.busy = 0;
            break;
        case 2:
            D_1A43E0.size = 8;
            if (func_13B5A8(D_1A43E0.fd, &D_1A43E0.c[D_1A43E0.port].main_size, 8) == 0) D_1A43E0.step = 3;
            break;
        case 3:
            if (D_1A43E0.result == D_1A43E0.size) {
                D_1A43E0.busy = 0;
                D_1A43E0.step = 4;
            } else {
                D_1A43E0.error_port = D_1A43E0.port;
                if (D_1A43E0.result >= 0) {
                    D_1A43E0.error_code = 0x1B;
                    if (func_13B358(D_1A43E0.fd) == 0) {
                        D_1A43E0.state = 0;
                        D_1A43E0.port = 0;
                        D_1A43E0.busy = 0;
                    }
                } else {
                    if (D_1A43E0.result == -5) D_1A43E0.error_code = 0x15;
                    else if (D_1A43E0.result == -4) D_1A43E0.error_code = 0x19;
                    else if (D_1A43E0.result == -3) D_1A43E0.error_code = 0x1A;
                    else if (D_1A43E0.result == -2) D_1A43E0.error_code = 0x18;
                    else D_1A43E0.error_code = 0x1C;
                    D_1A43E0.state = 0;
                    D_1A43E0.port = 0;
                    D_1A43E0.busy = 0;
                }
            }
            break;
        case 4:
            D_1A43E0.size = D_1A43E0.c[D_1A43E0.port].main_size;
            if (func_13B5A8(D_1A43E0.fd, D_21E260, D_1A43E0.size) == 0) D_1A43E0.step = 5;
            break;
        case 5:
            if (D_1A43E0.result == D_1A43E0.size) {
                if (D_1A43E0.state == 0x17) {
                    func_L39_005A88B0(D_21E260, D_1A43E0.port, D_1A43E0.c[D_1A43E0.port].header_index);
                    D_1A43E0.step = 8;
                } else {
                    D_1A43E0.c[D_1A43E0.port].load_errors = ((s32 (*)())func_L39_005A8968)(D_21E260, D_21E260 + D_1A43E0.result, 0, D_L39_00499348);
                    D_1A43E0.step = 6;
                }
                D_1A43E0.busy = 0;
            } else {
                D_1A43E0.error_port = D_1A43E0.port;
                if (D_1A43E0.result >= 0) {
                    D_1A43E0.error_code = 0x1B;
                    if (func_13B358(D_1A43E0.fd) == 0) {
                        D_1A43E0.state = 0;
                        D_1A43E0.port = 0;
                        D_1A43E0.busy = 0;
                    }
                } else {
                    if (D_1A43E0.result == -5) D_1A43E0.error_code = 0x15;
                    else if (D_1A43E0.result == -4) D_1A43E0.error_code = 0x19;
                    else if (D_1A43E0.result == -3) D_1A43E0.error_code = 0x1A;
                    else if (D_1A43E0.result == -2) D_1A43E0.error_code = 0x18;
                    else D_1A43E0.error_code = 0x1C;
                    D_1A43E0.state = 0;
                    D_1A43E0.port = 0;
                    D_1A43E0.busy = 0;
                }
            }
            break;
        case 6:
            D_1A43E0.size = D_1A43E0.c[D_1A43E0.port].level_size;
            if (func_13B5A8(D_1A43E0.fd, D_224260, D_1A43E0.size) == 0) D_1A43E0.step = 7;
            break;
        case 7:
            if (D_1A43E0.result == D_1A43E0.size) {
                D_1A43E0.c[D_1A43E0.port].load_errors += ((s32 (*)())func_L39_005A8968)(D_224260, D_224260 + D_1A43E0.result, D_1A43E0.level_index, D_L39_004995D8);
                D_1A43E0.level_index++;
                if (D_1A43E0.level_index < 0x25) D_1A43E0.step = 6;
                else D_1A43E0.step = 8;
                D_1A43E0.busy = 0;
            } else {
                D_1A43E0.error_port = D_1A43E0.port;
                if (D_1A43E0.result >= 0) {
                    D_1A43E0.error_code = 0x1B;
                    if (func_13B358(D_1A43E0.fd) == 0) {
                        D_1A43E0.state = 0;
                        D_1A43E0.port = 0;
                        D_1A43E0.busy = 0;
                    }
                } else {
                    if (D_1A43E0.result == -5) D_1A43E0.error_code = 0x15;
                    else if (D_1A43E0.result == -4) D_1A43E0.error_code = 0x19;
                    else if (D_1A43E0.result == -3) D_1A43E0.error_code = 0x1A;
                    else if (D_1A43E0.result == -2) D_1A43E0.error_code = 0x18;
                    else D_1A43E0.error_code = 0x1C;
                    D_1A43E0.state = 0;
                    D_1A43E0.port = 0;
                    D_1A43E0.busy = 0;
                }
            }
            break;
        case 8:
            if (func_13B358(D_1A43E0.fd) == 0) {
                if (D_1A43E0.state == 0x17) {
                    D_1A43E0.busy = 0;
                    D_1A43E0.state = 0x16;
                } else {
                    func_L39_005A8CC8();
                    if (D_1A43E0.c[D_1A43E0.port].load_errors != 0) D_1A43E0.error_code = 0x1C;
                    D_1A43E0.state = 0;
                    D_1A43E0.port = 0;
                }
            }
            break;
        }
        break;
    case 15:
        if (D_1A43E0.c[D_1A43E0.port].load_errors != 0) {
            D_1A43E0.error_code = 0x2717;
            D_1A43E0.state = 0;
            D_1A43E0.port = 0;
            D_1A43E0.busy = 0;
            break;
        }
        if (D_1A43E0.c[D_1A43E0.port].save_index < 0) {
            D_1A43E0.error_code = 0x1D;
            D_1A43E0.state = 0;
            D_1A43E0.port = 0;
            D_1A43E0.busy = 0;
            break;
        }
        D_1A43E0.step = 0;
        D_1A43E0.state = 0x10;
    case 16:
        switch (D_1A43E0.step) {
        case 0:
            func_120048(found, D_2412B8, D_1A43E0.c[D_1A43E0.port].save_index);
            if (func_13B1F8(D_1A43E0.c[D_1A43E0.port].port, D_1A43E0.c[D_1A43E0.port].slot, (char *)found, 2) == 0) D_1A43E0.step = 1;
            break;
        case 1:
            if (D_1A43E0.result >= 0) {
                D_1A43E0.fd = D_1A43E0.result;
                D_1A43E0.step = 2;
            } else {
                D_1A43E0.error_port = D_1A43E0.port;
                if (D_1A43E0.result == -7) D_1A43E0.error_code = 0x1E;
                else if (D_1A43E0.result == -5) D_1A43E0.error_code = 0x1F;
                else if (D_1A43E0.result == -4) D_1A43E0.error_code = 0x20;
                else if (D_1A43E0.result == -3) D_1A43E0.error_code = 0x21;
                else if (D_1A43E0.result == -2) D_1A43E0.error_code = 0x22;
                else D_1A43E0.error_code = 0x26;
                D_1A43E0.state = 0;
                D_1A43E0.port = 0;
            }
            D_1A43E0.busy = 0;
            break;
        case 2:
            if (func_13B418(D_1A43E0.fd, 8, 0) == 0) D_1A43E0.step = 3;
            break;
        case 3:
            if (D_1A43E0.result >= 0) {
                D_1A43E0.step = 4;
            } else if (func_13B358(D_1A43E0.fd) == 0) {
                D_1A43E0.error_code = 0x26;
                D_1A43E0.state = 0;
                D_1A43E0.port = 0;
                D_1A43E0.busy = 0;
            }
            break;
        case 4:
            if (func_13B6C0(D_1A43E0.fd, D_21E260, func_0039E6A8(D_L39_00499348)) == 0) D_1A43E0.step = 5;
            break;
        case 5:
            if (D_1A43E0.result == func_0039E6A8(D_L39_00499348)) {
                D_1A43E0.step = 6;
            } else {
                D_1A43E0.error_port = D_1A43E0.port;
                if (D_1A43E0.result >= 0) {
                    D_1A43E0.error_code = 0x25;
                    if (func_13B358(D_1A43E0.fd) == 0) {
                        D_1A43E0.state = 0;
                        D_1A43E0.port = 0;
                        D_1A43E0.busy = 0;
                    }
                } else {
                    if (D_1A43E0.result == -5) D_1A43E0.error_code = 0x1F;
                    else if (D_1A43E0.result == -4) D_1A43E0.error_code = 0x23;
                    else if (D_1A43E0.result == -3) D_1A43E0.error_code = 0x24;
                    else if (D_1A43E0.result == -2) D_1A43E0.error_code = 0x22;
                    else D_1A43E0.error_code = 0x26;
                    D_1A43E0.state = 0;
                    D_1A43E0.port = 0;
                    D_1A43E0.busy = 0;
                }
            }
            break;
        case 6:
            if (func_13B418(D_1A43E0.fd, D_1A43E0.c[0].main_size + 8 + D_1A43E0.level_index * D_1A43E0.c[0].level_size, 0) == 0) D_1A43E0.step = 7;
            break;
        case 7:
            if (D_1A43E0.result == D_1A43E0.c[0].main_size + 8 + D_1A43E0.level_index * D_1A43E0.c[0].level_size) {
                D_1A43E0.step = 8;
            } else if (func_13B358(D_1A43E0.fd) == 0) {
                D_1A43E0.state = 0;
                D_1A43E0.port = 0;
                D_1A43E0.busy = 0;
            }
            break;
        case 8:
            if (func_13B6C0(D_1A43E0.fd, D_224260, func_0039E6A8(D_L39_004995D8)) == 0) D_1A43E0.step = 9;
            break;
        case 9:
            if (D_1A43E0.result == func_0039E6A8(D_L39_004995D8)) {
                D_1A43E0.step = 0xA;
            } else {
                D_1A43E0.error_port = D_1A43E0.port;
                if (D_1A43E0.result >= 0) {
                    D_1A43E0.error_code = 0x25;
                    if (func_13B358(D_1A43E0.fd) == 0) {
                        D_1A43E0.state = 0;
                        D_1A43E0.port = 0;
                        D_1A43E0.busy = 0;
                    }
                } else {
                    if (D_1A43E0.result == -5) D_1A43E0.error_code = 0x1F;
                    else if (D_1A43E0.result == -4) D_1A43E0.error_code = 0x23;
                    else if (D_1A43E0.result == -3) D_1A43E0.error_code = 0x24;
                    else if (D_1A43E0.result == -2) D_1A43E0.error_code = 0x18;
                    else D_1A43E0.error_code = 0x1C;
                    D_1A43E0.state = 0;
                    D_1A43E0.port = 0;
                    D_1A43E0.busy = 0;
                }
            }
            break;
        case 10:
            if (func_13B358(D_1A43E0.fd) == 0) {
                D_1A43E0.state = 0;
                D_1A43E0.port = 0;
            }
            break;
        }
        break;
    case 17: {
        s32 *ptr;
        ((s32 (*)())func_L39_0059A218)(D_1F0A00.f664 << 11, &ptr);
        ((void (*)(s32, s32, s32))func_L39_005C29A0)((s32)ptr, D_1F0A00.f660 + D_1F0A00.f64C, D_1F0A00.f664);
        D_1A43E0.step = 0x12;
        D_1A43E0.busy = 0;
        break;
    }
    case 18:
        if (D_225664[0] == 0) {
            s32 *ptr;
            ((s32 (*)())func_L39_0059A218)(D_1F0A00.f664 << 11, &ptr);
            D_1A43E0.step = 0x13;
            D_1A43E0.buffer = (s32)ptr + ptr[4];
        }
        D_1A43E0.busy = 0;
        break;
    case 19:
        if (D_1A43E0.c[D_1A43E0.port].load_errors != 0) {
            D_1A43E0.error_code = 0x2718;
            D_1A43E0.state = 0;
            D_1A43E0.port = 0;
            D_1A43E0.busy = 0;
            break;
        }
        if (D_1A43E0.c[D_1A43E0.port].save_index < 0) {
            D_1A43E0.error_code = 0x27;
            D_1A43E0.state = 0;
            D_1A43E0.port = 0;
            D_1A43E0.busy = 0;
            break;
        }
        D_1A43E0.level_index = 0;
        D_1A43E0.step = 0;
        D_1A43E0.state = 0x14;
    case 20:
        switch (D_1A43E0.step) {
        case 0:
            func_120048(found, D_2412B8, D_1A43E0.c[D_1A43E0.port].save_index);
            if (func_13B1F8(D_1A43E0.c[D_1A43E0.port].port, D_1A43E0.c[D_1A43E0.port].slot, (char *)found, 2) == 0) D_1A43E0.step = 1;
            break;
        case 1:
            if (D_1A43E0.result >= 0) {
                D_1A43E0.fd = D_1A43E0.result;
                t = func_0039E6A8(D_L39_00499348);
                t += func_0039E6A8(D_L39_004995D8) * 0x25;
                D_1A43E0.size = t + 8;
                if (func_13B6C0(D_1A43E0.fd, (void *)D_1A43E0.buffer, D_1A43E0.size) == 0) D_1A43E0.step = 2;
            } else {
                D_1A43E0.error_code = 0x2B;
                D_1A43E0.error_port = D_1A43E0.port;
                D_1A43E0.state = 0;
                D_1A43E0.port = 0;
                D_1A43E0.busy = 0;
            }
            break;
        case 2:
            if (D_1A43E0.result == D_1A43E0.size) {
                if (func_13B358(D_1A43E0.fd) == 0) D_1A43E0.step = 3;
            } else {
                D_1A43E0.error_port = D_1A43E0.port;
                if (D_1A43E0.result >= 0) {
                    D_1A43E0.error_code = 0xB;
                    if (func_13B358(D_1A43E0.fd) == 0) {
                        D_1A43E0.state = 0;
                        D_1A43E0.port = 0;
                        D_1A43E0.busy = 0;
                    }
                } else {
                    if (D_1A43E0.result == -4) D_1A43E0.error_code = 0x28;
                    else if (D_1A43E0.result == -3) D_1A43E0.error_code = 0x29;
                    else if (D_1A43E0.result == -2) D_1A43E0.error_code = 0x2A;
                    else D_1A43E0.error_code = 0x2D;
                    D_1A43E0.state = 0;
                    D_1A43E0.port = 0;
                    D_1A43E0.busy = 0;
                }
            }
            break;
        case 3:
            if (D_1A43E0.result != 0) {
                D_1A43E0.error_code = 0x2C;
                D_1A43E0.error_port = D_1A43E0.port;
            }
            D_1A43E0.state = 0;
            D_1A43E0.port = 0;
            D_1A43E0.busy = 0;
            break;
        }
        break;
    case 32:
        D_1A43E0.state = 33;
        D_1A43E0.step = 0;
        D_1A43E0.level_index = 0;
    case 33:
        switch (D_1A43E0.step) {
        case 0:
            if (func_13B1F8(D_1A43E0.c[D_1A43E0.port].port, D_1A43E0.c[D_1A43E0.port].slot, D_241298, 1) == 0) {
                D_1A43E0.step = 1;
            }
            break;
        case 1:
            if (D_1A43E0.result >= 0) {
                s32 n;

                D_1A43E0.fd = D_1A43E0.result;
                D_1A43E0.buffer = (s32)D_21E260;
                n = func_0039E6A8(&D_001D79B8_sda);
                D_1A43E0.size = n;
                if (func_13B5A8(D_1A43E0.fd, (void *)D_1A43E0.buffer, n) == 0) {
                    D_1A43E0.step = 2;
                }
                break;
            }
            D_1A43E0.error_code = 0x2E;
            D_1A43E0.error_port = D_1A43E0.port;
            D_1A43E0.state = 0;
            D_1A43E0.port = 0;
            D_1A43E0.busy = 0;
            break;
        case 2:
            if (D_1A43E0.result == D_1A43E0.size) {
                if (func_13B358(D_1A43E0.fd) == 0) {
                    D_1A43E0.step = 3;
                }
                break;
            }
            D_1A43E0.error_port = D_1A43E0.port;
            if (D_1A43E0.result >= 0) {
                D_1A43E0.error_code = 0x2F;
                if (func_13B358(D_1A43E0.fd) == 0) {
                    D_1A43E0.state = 0;
                    D_1A43E0.port = 0;
                    D_1A43E0.busy = 0;
                }
                break;
            }
            if (D_1A43E0.result == -5) {
                D_1A43E0.error_code = 0x30;
            } else if (D_1A43E0.result == -4) {
                D_1A43E0.error_code = 0x31;
            } else if (D_1A43E0.result == -3) {
                D_1A43E0.error_code = 0x32;
            } else if (D_1A43E0.result == -2) {
                D_1A43E0.error_code = 0x33;
            } else {
                D_1A43E0.error_code = 0x34;
            }
            D_1A43E0.state = 0;
            D_1A43E0.port = 0;
            D_1A43E0.busy = 0;
            break;
        case 3:
            if (D_1A43E0.result != 0) {
                D_1A43E0.error_code = 0x35;
                D_1A43E0.error_port = D_1A43E0.port;
            } else {
                D_1A43E0.c[D_1A43E0.port].load_errors = func_L39_005A8968(D_21E260, D_21E260 + D_1A43E0.size, 0, &D_001D79B8_sda);
            }
            D_1A43E0.state = 0;
            D_1A43E0.port = 0;
            D_1A43E0.busy = 0;
            break;
        }
        break;

    case 34:
        D_1A43E0.state = 35;
        D_1A43E0.step = 0;
        D_1A43E0.level_index = 0;
    case 35:
        switch (D_1A43E0.step) {
        case 0:
            if (func_13B1F8(D_1A43E0.c[D_1A43E0.port].port, D_1A43E0.c[D_1A43E0.port].slot, D_241298, 2) == 0) {
                D_1A43E0.step = 1;
            }
            break;
        case 1:
            if (D_1A43E0.result >= 0) {
                s32 n;

                D_1A43E0.fd = D_1A43E0.result;
                n = func_0039E6A8(&D_001D79B8_sda) + 8;
                D_1A43E0.size = n;
                if (func_13B6C0(D_1A43E0.fd, (void *)D_1A43E0.buffer, n) == 0) {
                    D_1A43E0.step = 2;
                }
                break;
            }
            D_1A43E0.error_code = 0x36;
            D_1A43E0.error_port = D_1A43E0.port;
            D_1A43E0.state = 0;
            D_1A43E0.port = 0;
            D_1A43E0.busy = 0;
            break;
        case 2:
            if (D_1A43E0.result == D_1A43E0.size) {
                if (func_13B358(D_1A43E0.fd) == 0) {
                    D_1A43E0.step = 3;
                }
                break;
            }
            D_1A43E0.error_port = D_1A43E0.port;
            if (D_1A43E0.result >= 0) {
                D_1A43E0.error_code = 0x37;
                if (func_13B358(D_1A43E0.fd) == 0) {
                    D_1A43E0.state = 0;
                    D_1A43E0.port = 0;
                    D_1A43E0.busy = 0;
                }
                break;
            }
            if (D_1A43E0.result == -4) {
                D_1A43E0.error_code = 0x38;
            } else if (D_1A43E0.result == -3) {
                D_1A43E0.error_code = 0x39;
            } else if (D_1A43E0.result == -2) {
                D_1A43E0.error_code = 0x3A;
            } else {
                D_1A43E0.error_code = 0x3B;
            }
            D_1A43E0.state = 0;
            D_1A43E0.port = 0;
            D_1A43E0.busy = 0;
            break;
        case 3:
            if (D_1A43E0.result != 0) {
                D_1A43E0.error_code = 0x3C;
                D_1A43E0.error_port = D_1A43E0.port;
            }
            D_1A43E0.state = 0;
            D_1A43E0.port = 0;
            D_1A43E0.busy = 0;
            break;
        }
        break;
    case 24:
        D_1A43E0.state = 0x19;
        D_1A43E0.step = 0;
        D_1A43E0.c[D_1A43E0.port].bonus_count = 1;
    case 25: {
        s32 group = D_1A43E0.step / 5;
        s32 file_number = D_1A43E0.step % 5;
        switch (group) {
        case 0: func_120048(found, D_L39_00243110, file_number); break;
        case 1: func_120048(found, D_L39_00243130, file_number); break;
        case 2: func_120048(found, D_L39_00243150, file_number); break;
        case 3: *(u8 *)found = 0; break;
        }
        if (*(u8 *)found == 0) {
            D_1A43E0.state = 0x1C;
            D_1A43E0.busy = 0;
        } else if (func_13B1F8(D_1A43E0.c[D_1A43E0.port].port, D_1A43E0.c[D_1A43E0.port].slot, (char *)found, 1) == 0) {
            D_1A43E0.state = 0x1A;
        }
        break;
    }
    case 26:
        if (D_1A43E0.result >= 0) {
            D_1A43E0.fd = D_1A43E0.result;
            if (func_13B5A8(D_1A43E0.fd, D_21E260, 0x2800) == 0) D_1A43E0.state = 0x1B;
        } else {
            D_1A43E0.busy = 0;
            D_1A43E0.state = 0x19;
            D_1A43E0.step = (D_1A43E0.step / 5 + 1) * 5;
        }
        break;
    case 27:
        if (D_1A43E0.result >= 0x2800) {
            McRecord_005A61D8 *ent;
            if (func_13B358(D_1A43E0.fd) != 0) return;
            if (func_0039E788(D_21E268) != 0) {
                ent = (McRecord_005A61D8 *)(D_21E268 + 8);
                while (ent->type != -1) {
                    if (ent->type == 10) {
                        D_1A4610.f48 |= 0x40;
                        if (ent->d[0x1F] != 0) {
                            D_1A4610.f48 |= 1;
                            D_1A43E0.c[D_1A43E0.port].bonus_count++;
                        }
                        break;
                    }
                    ent = (McRecord_005A61D8 *)((u8 *)ent + ((ent->size + 3) / 4 * 4 + 8));
                }
            }
            D_1A43E0.step++;
        } else {
            D_1A43E0.step = (D_1A43E0.step / 5 + 1) * 5;
        }
        D_1A43E0.state = 0x19;
        D_1A43E0.busy = 0;
        break;
    case 28:
        D_1A43E0.state = 0x1D;
        D_1A43E0.step = 0;
        D_1A43E0.c[D_1A43E0.port].bonus_count++;
    case 29:
        switch (D_1A43E0.step / 5) {
        case 0: func_120048(found, D_L39_00243170, D_1A43E0.step % 4); break;
        case 1: func_120048(found, D_L39_00243190, D_1A43E0.step % 4); break;
        case 2: func_120048(found, D_L39_002431B0, D_1A43E0.step % 4); break;
        case 3: func_120048(found, D_L39_002431D0, D_1A43E0.step % 4); break;
        case 4: *(u8 *)found = 0; break;
        }
        if (*(u8 *)found == 0) {
            D_1A43E0.state = 0;
            D_1A43E0.port = 0;
            D_1A43E0.busy = 0;
        } else if (func_13B1F8(D_1A43E0.c[D_1A43E0.port].port, D_1A43E0.c[D_1A43E0.port].slot, (char *)found, 1) == 0) {
            D_1A43E0.state = 0x1E;
        }
        break;
    case 30:
        if (D_1A43E0.result >= 0) {
            D_1A43E0.fd = D_1A43E0.result;
            if (func_13B5A8(D_1A43E0.fd, D_21E260, 0x2800) == 0) D_1A43E0.state = 0x1F;
        } else {
            D_1A43E0.busy = 0;
            D_1A43E0.state = 0x1D;
            D_1A43E0.step = (D_1A43E0.step / 5 + 1) * 5;
        }
        break;
    case 31:
        if (D_1A43E0.result >= 0x2800) {
            McRecord_005A61D8 *ent;
            if (func_13B358(D_1A43E0.fd) != 0) return;
            if (func_0039E788(D_21E268) != 0) {
                ent = (McRecord_005A61D8 *)(D_21E268 + 8);
                while (ent->type != -1) {
                    if (ent->type == 10) {
                        u8 *d = ent->d;
                        D_1A4610.f48 |= 0x80;
                        if (d[0x29] != 0) { D_1A4610.f48 |= 2; D_1A43E0.c[D_1A43E0.port].bonus_count++; }
                        if (d[0x1D] != 0) { D_1A4610.f48 |= 4; D_1A43E0.c[D_1A43E0.port].bonus_count++; }
                        if (d[0x25] != 0) { D_1A4610.f48 |= 8; D_1A43E0.c[D_1A43E0.port].bonus_count++; }
                        if (d[0x2D] != 0) { D_1A4610.f48 |= 0x10; D_1A43E0.c[D_1A43E0.port].bonus_count++; }
                        if (d[0x1C] != 0) { D_1A4610.f48 |= 0x20; D_1A43E0.c[D_1A43E0.port].bonus_count++; }
                        break;
                    }
                    ent = (McRecord_005A61D8 *)((u8 *)ent + ((ent->size + 3) / 4 * 4 + 8));
                }
            }
            D_1A43E0.step++;
        } else {
            D_1A43E0.step = (D_1A43E0.step / 5 + 1) * 5;
        }
        D_1A43E0.state = 0x1D;
        D_1A43E0.busy = 0;
        break;
    }
}
/* localdecomp:end func_L39_005A61D8 */

/* localdecomp:start func_L39_005A8658 */
void func_0013AF60();

/* Initializes the memory card library. */
void func_L39_005A8658(void) {
    func_0013AF60();
}
/* localdecomp:end func_L39_005A8658 */
