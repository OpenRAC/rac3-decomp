#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/particles/update_particles.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void reset_buffer_upload(void);
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 queue_buffer_upload();
extern s32 movie_table_index(s32);


typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3A2EE0;
typedef struct {
    V4_3A2EE0 v0; V4_3A2EE0 v10;
    f32 f20; f32 f24; f32 f28; s32 f2C; s32 f30; s32 f34; s32 f38; s32 f3C;
    s32 f40; s32 f44; s32 f48; s32 f4C;
} Particle;
extern u8 *particle_pool_slots;
extern s32 colour_lerp(s32, s32, f32);
extern f32 angle_add(f32, f32);
extern f32 rand_range(f32, f32);
extern void vec_scale(f32 *, void *, f32);
extern s32 timer_tick(void *);
/* localdecomp:start func_003A8308 */
/* from boot_elf's func_003A8708 (its twin) */
#include "vu0.h"
__asm__(".extern D_001D6EEC,4");
/* Updates every particle that belongs to owner: fades its alpha with remaining life, shifts its
   color toward fade_color, spins it, grows it if flagged, moves it with a 1% drag per frame and
   frees it when its life runs out. */
void update_particles(s32 owner, s32 fade_color) {
    s32 i, off;
    if (particle_pool_slots) {
        off = 0;
        for (i = 0x1FF; i >= 0; i--) {
            Particle *particle = (Particle *)(off + (s32)particle_pool_slots);
            if (particle->f48 == owner) {
                f32 life_left = (f32)particle->f40 / (f32)particle->f44;
                particle->f30 = particle->f2C;
                particle->f38 = (s32)((f32)particle->f34 * life_left);
                particle->f30 = colour_lerp(fade_color, particle->f2C, (life_left * life_left) * life_left);
                particle->f24 = angle_add(particle->f24, particle->f20);
                if (particle->f3C) particle->f28 += rand_range(0.001f, 0.003f);
                vec_add_ab(&particle->v0, &particle->v0, &particle->v10);
                vec_scale(&particle->v10.x, &particle->v10, 0.99f);
                if (timer_tick(&particle->f40)) particle->f48 = 0;
            }
            off += 0x50;
        }
    }
}
/* localdecomp:end func_003A8308 */

typedef struct { u8 pad0[0x24]; f32 f24; f32 f28; u8 pad2C[4]; s32 f30; u8 pad34[4]; s32 f38; s32 f3C; u8 pad40[8]; s32 f48; s32 f4C; } ParticlePoolSlot;
extern ParticlePoolSlot *particle_pool_slots_003A8450;
extern f32 screen_particle_alpha_scale;
/* localdecomp:start func_003A8450 */
/* PAL candidate for `draw_particles` (from the US draft, rac3-uya-decomp func_003A8708, commit 13cf5c5).
   The US callee func_003D9760 is at 0x003D98C0 in PAL: it is `fx_billboard` there. */


__asm__(".extern D_001D6EEC_003A8450_003A8450, 4");
__asm__(".extern D_001D6EF0_003A8450, 4");
typedef struct { u8 pad0[0x24]; f32 f24; f32 f28; u8 pad2C[4]; s32 f30; u8 pad34[4]; s32 f38; s32 f3C; u8 pad40[8]; s32 f48; s32 f4C; } E_3A3028_003A8450;
extern E_3A3028_003A8450 *particle_pool_slots_003A8450_003A8450;
extern f32 screen_particle_alpha_scale_003A8450;
extern void fx_billboard(E_3A3028_003A8450 *, s32, s32, s32, f32, f32, f32);
/* Draws every live particle in the pool as a sprite, with its alpha multiplied by the global
   particle alpha scale. */
void draw_particles(void) {
    s32 i;
    s32 off;
    if (particle_pool_slots_003A8450_003A8450) {
        off = 0;
        for (i = 0x1FF; i >= 0; i--) {
            E_3A3028_003A8450 *particle = (E_3A3028_003A8450 *)((u8 *)particle_pool_slots_003A8450_003A8450 + off);
            if (particle->f48) {
                s32 blend_bits = particle->f3C >> 1;
                s32 blend = 1;
                if (blend_bits) { blend_bits = blend_bits ^ 1; blend = blend_bits != 0; }
                fx_billboard(particle, particle->f4C, particle->f30 | ((s32)((f32)particle->f38 * screen_particle_alpha_scale_003A8450) << 24), blend, particle->f28, 0.001f, particle->f24);
            }
            off += 0x50;
        }
    }
}
/* localdecomp:end func_003A8450 */

/* localdecomp:start func_003A8500 */
typedef struct { u8 pad0[0x24]; s32 serve; } IopUploadRpcClient;
extern IopUploadRpcClient iop_upload_rpc_client __attribute__((section(".sdata")));
extern s32 iop_upload_base;
extern s32 iop_upload_size;
extern s32 iop_upload_cursor;
extern s32 iop_upload_record_count;
extern s32 gadget_sound_bank_iop_base;
extern s32 iop_upload_records[256];
extern void func_00121FE8(s32);
extern s32 func_00122630(void *, s32, s32);
extern s32 func_00122A10(void *);
extern s32 func_00122810(void *, s32, s32, void *, s32, void *, s32, void *, void *);
/* Binds to the IOP RPC server 0x11, retrying until it is there, and asks it for the destination
   buffer's address and size. Then empties the upload queue. */
void func_003A8500(void) {
    s32 reply[4];
    s32 i;
    func_00121FE8(0);
    while (1) {
        if (func_00122630(&iop_upload_rpc_client, 0x11, 1) < 0) {
            while (1) {
            }
        }
        while (func_00122A10(&iop_upload_rpc_client) != 0) {
        }
        if (iop_upload_rpc_client.serve != 0) {
            break;
        }
        for (i = 0xFFFF; i != -1; i--) {
        }
    }
    func_00122810(&iop_upload_rpc_client, 2, 0, 0, 0, reply, 0x10, 0, 0);
    iop_upload_base = reply[0];
    iop_upload_size = reply[1];
    iop_upload_record_count = 0;
    iop_upload_cursor = iop_upload_base;
    gadget_sound_bank_iop_base = reply[2];
    for (i = 0; i < 0x40; i++) {
        iop_upload_records[i * 4] = 0;
        iop_upload_records[i * 4 + 1] = 0;
    }
}
/* localdecomp:end func_003A8500 */

/* PAL retail bytes for `reset_buffer_upload`.
   The three globals are reached through `lui $at` in retail (not through $gp): the
   assembler's expansion, through an alias declared sized with an `.extern X, 16` hint (docs/wiki/Matching-Patterns.md: gcc leaves the access to the assembler as one macro, which the hint makes it expand with lui, as SN's single-pass Ps2EeAs did)
   (docs/wiki/Matching-Patterns.md, "Globals: gp vs lui"). */

extern s32 iop_upload_records[];

/* localdecomp:start func_003A8630 */
extern s32 iop_upload_record_count_003A8630;
extern s32 iop_upload_cursor_003A8630;
extern s32 iop_upload_base_003A8630;
__asm__(".extern D_001D4B34_003A8630, 16");
__asm__(".extern D_001D4B30_003A8630, 16");
__asm__(".extern D_001D4B00_003A8630, 16");
extern s32 iop_upload_records[];
/* Empties the upload queue: no records, and the next transfer goes to the start of the
   destination buffer. */
void reset_buffer_upload(void) {
    s32 i;
    s32 *record = iop_upload_records;
    iop_upload_record_count_003A8630 = 0;
    iop_upload_cursor_003A8630 = iop_upload_base_003A8630;
    for (i = 0x3F; i >= 0; i--) {
        record[0] = 0;
        record[1] = 0;
        record += 4;
    }
}
/* localdecomp:end func_003A8630 */

typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; } IopUploadRecord;
extern s32 iop_upload_base;
extern s32 iop_upload_size;
extern s32 iop_upload_cursor;
extern s32 iop_upload_record_count;
extern IopUploadRecord iop_upload_records_3A3128[];
extern s32 sif_set_dma_syscall();
/* localdecomp:start func_003A8678 */
/* from boot_elf's func_003A8A30 */
typedef struct { s32 base; s32 size; u8 pad8[0x28]; s32 cur; s32 count; } IopUploadQueue;
extern IopUploadQueue iop_upload_base_003A8678 __attribute__((section(".sdata")));
/* Queues a transfer of qwords quadwords from src to the next free space of a destination buffer
   (probably on the IOP) and records it. Returns the record's index, -1 if reserve_qwords do not
   fit, or -2 if all 64 records are used. */
s32 queue_buffer_upload(s32 src, s32 qwords, s32 reserve_qwords, s32 tag) {
    s32 dest = iop_upload_base_003A8678.cur;
    s32 transfer[4];
    s32 index;
    if (iop_upload_base_003A8678.size - (dest - iop_upload_base_003A8678.base) < reserve_qwords * 16) return -1;
    if (iop_upload_base_003A8678.count == 0x40) return -2;
    transfer[0] = src;
    transfer[1] = dest;
    transfer[2] = qwords << 4;
    transfer[3] = 0;
    sif_set_dma_syscall(transfer, 1);
    index = iop_upload_base_003A8678.count++;
    ((IopUploadRecord *)((u8 *)iop_upload_records_3A3128 + index * 16))->f0 = iop_upload_base_003A8678.cur;
    iop_upload_records_3A3128[index].f4 = reserve_qwords;
    iop_upload_records_3A3128[index].f8 = tag;
    iop_upload_base_003A8678.cur = iop_upload_base_003A8678.cur + reserve_qwords * 16;
    return index;
}
/* localdecomp:end func_003A8678 */

extern u8 movie_id_bases;
/* localdecomp:start func_003A8770 */
extern u8 movie_id_bases_003A8770;
__asm__(".extern D_001D7FC0_003A8770, 8");
/* Maps a movie id of 100 or more to its index in the disc's movie table by subtracting the
   highest-indexed nonzero base in the byte table `movie_id_bases` that does not exceed it. Smaller ids
   are returned unchanged. */
s32 movie_table_index(s32 movie_id) {
    s32 i;
    s32 base;
    if (movie_id >= 100) {
        for (i = 0x3B; i >= 0; i--) {
            base = *(&movie_id_bases_003A8770 + i);
            if (movie_id >= base && base != 0) {
                movie_id -= base;
                break;
            }
        }
    }
    return movie_id;
}
/* localdecomp:end func_003A8770 */
