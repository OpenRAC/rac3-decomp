#include "common.h"

/* localdecomp:start func_L40_00434418 */
typedef union { u8 b[8]; u16 h[4]; u32 w[2]; } B_00434418;
typedef struct { s32 a, valid; s16 item; u8 kind, pad; } E_00434418;
typedef struct {
    s32 pad0, stamp, last, player;
    u8 pad10[0x20]; s32 values[8]; u8 flags[8]; E_00434418 entries[8];
} P_00434418;
extern s32 D_001A5CD0[];
extern s32 D_001A6A80[];
extern u8 D_L40_00240410, D_L40_00240418, D_L40_00240420;
__asm__(".extern D_L40_00240410, 16");
__asm__(".extern D_L40_00240418, 16");
__asm__(".extern D_L40_00240420, 16");
extern u8 D_L40_002410C0, D_L40_002410C1;
__asm__(".extern D_L40_002410C0, 16");
__asm__(".extern D_L40_002410C1, 16");
extern u8 D_001D59B0_sda;
extern u32 D_L40_00247EC8;
__asm__(".extern D_L40_00247EC8, 16");
extern u8 D_L40_00247B48[];
extern void func_L39_00662B18(void *, void *, s32);
extern s32 func_L40_00449B20(s32);
extern s32 func_L40_0044A430(s32);
extern void *func_0011D534(void *, s32, s32);
extern void func_00196208(void);
extern void func_L01_00475AB0(void *, s32, s32);

/* Reads a counter kept scrambled behind a byte: collects its eight bytes through the byte,
   removes the address XOR and returns the mixed second word. A zero byte means 0. */
static __inline__ u32 get_00434418(u8 *scrambled, B_00434418 *scratch) {
    s32 n,k,m,i;
    u8 *d;
    u32 a,w0,w1;
    if (*scrambled == 0) return 0;
    n=*scrambled; k=((u32)scrambled-n)&7; m=n+1; d=scratch->b;
    for(i=0;i<40;i+=5) { s32 o=((k+i)&7)*4; *d++=(&D_L40_002410C0)[m + o]; }
    w0=scratch->w[0]; w1=scratch->w[1];
    w0^=(u32)scrambled;
    w1^=w0;
    scratch->w[0]=w0;
    a=w1>>16;
    w1^=a;
    w1=~(a|w1);
    scratch->w[1]=w1;
    return w1;
}

/* Stores a value scrambled: changes the byte that selects where the data lies (swapping it with
   a spare one), XORs the value and the byte's address with a key taken from the table, and
   scatters the bytes into the table. size 1 stores a single byte, otherwise the inverted word. */
static __inline__ void hide_00434418(u8 *scrambled, B_00434418 *scratch, u32 value, s32 size, s32 step) {
    u8 *q = scrambled;
    u32 z = value;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*scrambled == 0) {
        *scrambled = D_001D59B0_sda = D_L40_002410C0 + 1;
    } else {
        s32 t = *scrambled;
        *scrambled = D_L40_002410C1;
        D_L40_002410C1 = t;
    }
    key = ((u32 *)&D_L40_002410C0)[((u32)scrambled * D_L40_00247EC8) % 8];
    k = ((u32)q - *q) & 7;
    if (size == 1) {
        scratch->b[4] = z;
        value = scratch->w[1];
    } else {
        value = ~value;
    }
    scratch->w[0] = (u32)q ^ key;
    scratch->w[1] = ((value & 0xFFFF) | (value << 16)) ^ key;
    m = *q + 1;
    d = scratch->b;
    for (i = 0; i < step * 8; i += step) {
        s32 o = ((k + i) & 7) * 4;

        (&D_L40_002410C0)[m + o] = *d++;
    }
}

/* check_event_handler: handles a network event of the consistency check between consoles (they
   ask each other for the value at a random place in the game data and compare the answers; it
   reads like a tamper check). Kind 0 is a request: reads the place code and kind, remembers it
   in the sender's slot and, unless it is this console's own, resolves it. Kind 1 is an answer
   and stores the value for its sender. Kind 2 is a mismatch report: raises two scrambled
   counters (D_L40_00240410 and D_L40_00240418), asks for a player report and optionally shows a
   message. */
void func_L40_00434418(u8 *moby, s32 *event) {
    u8 kind_byte[16];
    B_00434418 scratch;
    s32 code, value;
    P_00434418 *rec=*(P_00434418 **)(moby+0x68);
    s32 event_kind=event[0]&15;
    s32 client_slot, entry_id;
    if(event_kind==1) goto one;
    if(event_kind==0) goto zero;
    if(event_kind==2) goto two;
    return;
zero:
        client_slot=(u32)event[0]>>10;
        func_L39_00662B18(event,&code,4);
        client_slot &= 7;
        func_L39_00662B18(event,kind_byte,1);
        rec->stamp=event[1]+((u32)event[0]>>13);
        if(client_slot==D_001A5CD0[2]) goto end;
        if(!kind_byte[0]) entry_id=func_L40_00449B20(code);
        else entry_id=func_L40_0044A430(code);
        if(entry_id) {
            func_0011D534(&rec->entries[client_slot],0,12);
            rec->entries[client_slot].a=0;
            rec->entries[client_slot].valid=1;
            rec->entries[client_slot].item=entry_id;
            rec->entries[client_slot].kind=kind_byte[0];
        }
        rec->player=client_slot;
        rec->last=D_001A5CD0[0x128/4];
        goto end;
    one:
        func_L39_00662B18(event,&value,4);
        rec->values[((u32)event[0]>>10)&7]=value;
        rec->flags[((u32)event[0]>>10)&7]=1;
        goto end;
    two:
        hide_00434418(&D_L40_00240410,&scratch,get_00434418(&D_L40_00240410,&scratch)+1,4,5);
        hide_00434418(&D_L40_00240418,&scratch,get_00434418(&D_L40_00240418,&scratch)+1,4,5);
        hide_00434418(&D_L40_00240420,&scratch,0,1,3);
        func_00196208();
        if(D_001A6A80[2]) func_L01_00475AB0(D_L40_00247B48,500,0);
        goto end;
end:;
}
/* localdecomp:end func_L40_00434418 */
