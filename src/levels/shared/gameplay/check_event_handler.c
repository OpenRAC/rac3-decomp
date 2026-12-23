#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/check_event_handler.h"

/* localdecomp:start func_L40_00434418 */
typedef union { u8 b[8]; u16 h[4]; u32 w[2]; } ScrambleScratch;
typedef struct { s32 a, valid; s16 item; u8 kind, pad; } CheckPendingRequest;
typedef struct {
    s32 pad0, stamp, last, player;
    u8 pad10[0x20]; s32 values[8]; u8 flags[8]; CheckPendingRequest entries[8];
} CheckMobyVars;
extern s32 mp_network_state[];
extern s32 consistency_check_config[];
extern u8 check_mismatch_count_scrambled, check_mismatch_count_scrambled_second, D_L40_00240420;
__asm__(".extern D_L40_00240410, 16");
__asm__(".extern D_L40_00240418, 16");
__asm__(".extern D_L40_00240420, 16");
extern u8 scramble_byte_table, scramble_spare_selector;
__asm__(".extern D_L40_002410C0, 16");
__asm__(".extern D_L40_002410C1, 16");
extern u8 scramble_byte_table_sda;
extern u32 scramble_key_multiplier;
__asm__(".extern D_L40_00247EC8, 16");
extern u8 check_mismatch_message[];
extern void guber_event_read(void *, void *, s32);
extern s32 ring_entry_add(s32);
extern s32 check_value_register(s32);
extern void *mp_memset(void *, s32, s32);
extern void net_request_player_report(void);
extern void func_L01_00475AB0(void *, s32, s32);

/* Reads a counter kept scrambled behind a byte: collects its eight bytes through the byte,
   removes the address XOR and returns the mixed second word. A zero byte means 0. */
static __inline__ u32 get_00434418(u8 *scrambled, ScrambleScratch *scratch) {
    s32 n,k,m,i;
    u8 *d;
    u32 a,w0,w1;
    if (*scrambled == 0) return 0;
    n=*scrambled; k=((u32)scrambled-n)&7; m=n+1; d=scratch->b;
    for(i=0;i<40;i+=5) { s32 o=((k+i)&7)*4; *d++=(&scramble_byte_table)[m + o]; }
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
static __inline__ void hide_00434418(u8 *scrambled, ScrambleScratch *scratch, u32 value, s32 size, s32 step) {
    u8 *q = scrambled;
    u32 z = value;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*scrambled == 0) {
        *scrambled = scramble_byte_table_sda = scramble_byte_table + 1;
    } else {
        s32 t = *scrambled;
        *scrambled = scramble_spare_selector;
        scramble_spare_selector = t;
    }
    key = ((u32 *)&scramble_byte_table)[((u32)scrambled * scramble_key_multiplier) % 8];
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

        (&scramble_byte_table)[m + o] = *d++;
    }
}

/* check_event_handler: handles a network event of the consistency check between consoles (they
   ask each other for the value at a random place in the game data and compare the answers; it
   reads like a tamper check). Kind 0 is a request: reads the place code and kind, remembers it
   in the sender's slot and, unless it is this console's own, resolves it. Kind 1 is an answer
   and stores the value for its sender. Kind 2 is a mismatch report: raises two scrambled
   counters (`check_mismatch_count_scrambled` and `check_mismatch_count_scrambled_second`), asks for a player report and optionally shows a
   message. */
void check_event_handler(u8 *moby, s32 *event) {
    u8 kind_byte[16];
    ScrambleScratch scratch;
    s32 code, value;
    CheckMobyVars *rec=*(CheckMobyVars **)(moby+0x68);
    s32 event_kind=event[0]&15;
    s32 client_slot, entry_id;
    if(event_kind==1) goto one;
    if(event_kind==0) goto zero;
    if(event_kind==2) goto two;
    return;
zero:
        client_slot=(u32)event[0]>>10;
        guber_event_read(event,&code,4);
        client_slot &= 7;
        guber_event_read(event,kind_byte,1);
        rec->stamp=event[1]+((u32)event[0]>>13);
        if(client_slot==mp_network_state[2]) goto end;
        if(!kind_byte[0]) entry_id=ring_entry_add(code);
        else entry_id=check_value_register(code);
        if(entry_id) {
            mp_memset(&rec->entries[client_slot],0,12);
            rec->entries[client_slot].a=0;
            rec->entries[client_slot].valid=1;
            rec->entries[client_slot].item=entry_id;
            rec->entries[client_slot].kind=kind_byte[0];
        }
        rec->player=client_slot;
        rec->last=mp_network_state[0x128/4];
        goto end;
    one:
        guber_event_read(event,&value,4);
        rec->values[((u32)event[0]>>10)&7]=value;
        rec->flags[((u32)event[0]>>10)&7]=1;
        goto end;
    two:
        hide_00434418(&check_mismatch_count_scrambled,&scratch,get_00434418(&check_mismatch_count_scrambled,&scratch)+1,4,5);
        hide_00434418(&check_mismatch_count_scrambled_second,&scratch,get_00434418(&check_mismatch_count_scrambled_second,&scratch)+1,4,5);
        hide_00434418(&D_L40_00240420,&scratch,0,1,3);
        net_request_player_report();
        if(consistency_check_config[2]) func_L01_00475AB0(check_mismatch_message,500,0);
        goto end;
end:;
}
/* localdecomp:end func_L40_00434418 */
