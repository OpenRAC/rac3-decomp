#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_005066C0.c, which this file was cut from */
extern u8 alg_default_methods[];

/* localdecomp:start func_L39_00507878 */
/* log: v1 type-check then forward through the vtable */
typedef struct AlgInnerMethods AlgInnerMethods;
typedef struct {
    u8 _p0[0xC];
    AlgInnerMethods *vt;
} AlgInnerObject;
struct AlgInnerMethods {
    u8 _p0[0x10];
    s32 (*f10)(AlgInnerObject *, s32, s32, s32, s32, s32, s32, s32);
};
typedef struct {
    u8 _p0[0x28];
    AlgInnerObject *inner;
} AlgRecord;

extern void alg_obj_type_tag(void *);
extern s32 crypto_ctx_check_ready(void *, void (*)(void));

/* alg_obj_call_method_10: Checks that the record is an algorithm object (type tag `alg_obj_type_tag`), then calls method +0x10 of the inner object's method table with seven pass-through arguments.
 * Parameters: arg0 the record (inner object at +0x28), a1 to a7 the arguments. Returns the type check error, or the method's result. */
s32 alg_obj_call_method_10(AlgRecord *rec, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7) {
    s32 status = crypto_ctx_check_ready(rec, alg_obj_type_tag);
    if (status == 0) {
        status = rec->inner->vt->f10(rec->inner, a1, a2, a3, a4, a5, a6, a7);
    }
    return status;
}
/* localdecomp:end func_L39_00507878 */

/* localdecomp:start func_L39_00507930 */
typedef struct V_00507930 { u8 pad[0x14]; s32 (*fn)(void *, s32, s32, s32, s32, s32, s32, s32); } V_00507930;
typedef struct O_00507930 { u8 pad[0xC]; V_00507930 *vt; } O_00507930;
/* alg_obj_call_method_14: Like alg_obj_call_method_10 but calls method +0x14 of the inner object's method table.
 * Parameters: arg0 the record, arg1 to arg7 the arguments. Returns the type check error, or 0 (the method's result is ignored). */
s32 alg_obj_call_method_14(void *rec, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    s32 status;
    O_00507930 *obj;

    status = crypto_ctx_check_ready(rec, alg_obj_type_tag);
    if (status != 0) {
        return status;
    }
    obj = *(O_00507930 **)((u8 *)rec + 0x28);
    obj->vt->fn(obj, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
}
/* localdecomp:end func_L39_00507930 */

/* localdecomp:start func_L39_005079E8 */
typedef s32 (*Fn_005079E8)(void *, s32, s32, s32, s32, s32);


/* alg_obj_call_method_18: Like alg_obj_call_method_10 but calls method +0x18 with five arguments.
 * Parameters: arg0 the record, arg1 to arg5 the arguments. */
s32 alg_obj_call_method_18(void *rec, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 status = crypto_ctx_check_ready(rec, alg_obj_type_tag);
    if (status == 0) {
        void *obj = *(void **)((u8 *)rec + 0x28);
        status = (*(Fn_005079E8 *)((u8 *)(*(void **)((u8 *)obj + 0xC)) + 0x18))(obj, arg1, arg2, arg3, arg4, arg5);
    }
    return status;
}
/* localdecomp:end func_L39_005079E8 */

/* localdecomp:start func_L39_00507A80 */
typedef s32 (*Fn_00507A80)(void *, s32, s32, s32, s32, s32);


/* alg_obj_call_method_1c: Like alg_obj_call_method_10 but calls method +0x1C with five arguments.
 * Parameters: arg0 the record, arg1 to arg5 the arguments. */
s32 alg_obj_call_method_1c(void *rec, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 status = crypto_ctx_check_ready(rec, alg_obj_type_tag);
    if (status == 0) {
        void *obj = *(void **)((u8 *)rec + 0x28);
        status = (*(Fn_00507A80 *)((u8 *)(*(void **)((u8 *)obj + 0xC)) + 0x1C))(obj, arg1, arg2, arg3, arg4, arg5);
    }
    return status;
}
/* localdecomp:end func_L39_00507A80 */

/* localdecomp:start func_L39_00507B18 */
/* alg_obj_type_tag: Type tag of the algorithm objects: its address is what `crypto_ctx_check_ready` compares against. The body calls the first method of the object's method table (+0xC).
 * Parameter arg0 is the object. */
void alg_obj_type_tag(void *obj) {
    (**(void (***)(void *))((u8 *)obj + 0xC))(obj);
}
/* localdecomp:end func_L39_00507B18 */

LINKER_REMNANT("asm/levels", func_L39_00507B40);

/* localdecomp:start func_L39_00507B48 */
extern s32 pool_alloc(void *, void *, s32);
extern s32 entry_list_append(void *, void *, void *);

/* alg_register_params: Checks an algorithm parameter triple (first at most 0x10, second at most 0xFF, third exactly 0x40; error 0x21D otherwise), copies it into a new 12-byte pool record and adds it as an entry of the context.
 * Parameters: arg0 the entry key, arg1 the context, arg2 the triple. */
s32 alg_register_params(void *key, void *ctx, u32 *params) {
    u32 *rec;
    s32 r;
    if (params[0] > 0x10 || params[1] > 0xFF || params[2] != 0x40) {
        return 0x21D;
    }
    r = pool_alloc(ctx, &rec, 0x10);
    if (r != 0) {
        return r;
    }
    rec[0] = params[0];
    rec[1] = params[1];
    rec[2] = params[2];
    return entry_list_append(ctx, key, rec);
}
/* localdecomp:end func_L39_00507B48 */

LINKER_REMNANT("asm/levels", func_L39_00507C00);

/* localdecomp:start func_L39_00507C20 */
/* alg_register_size_16: Adds a pool record holding the number 0x10 as an entry of the context.
 * Parameters: arg0 the entry key, arg1 the context. Returns 0 or an error code. */
s32 alg_register_size_16(void *key, void *ctx) {
    s32 *rec;
    s32 ret;

    ret = pool_alloc(ctx, &rec, 4);
    if (ret != 0) {
        return ret;
    }
    *rec = 0x10;
    return entry_list_append(ctx, key, rec);
}
/* localdecomp:end func_L39_00507C20 */

/* localdecomp:start func_L39_00507C80 */
extern s32 entry_list_find(void *, void *, void *);
extern s32 cipher_session_new(s32, void *, void *, s32, void *, void *, s32, s32);
extern u8 D_L39_0046D6F8[];

/* alg_make_cipher_session: Looks the algorithm set up in the context and creates a cipher session from it (`cipher_session_new` with mode 3).
 * Parameters: arg0 the algorithm key, arg1 the context. Returns the session, or 0 when the lookup fails. */
s32 alg_make_cipher_session(void *key, void *ctx) {
    void *rec;

    if (entry_list_find(ctx, &rec, key) != 0) {
        return 0;
    }
    return cipher_session_new(0, (u8 *)ctx + 0x14, key, 0, D_L39_0046D6F8, rec, 0, 3);
}
/* localdecomp:end func_L39_00507C80 */

LINKER_REMNANT("asm/levels", func_L39_00507CF8);

/* localdecomp:start func_L39_00507D00 */
typedef struct KeyInfo8 { s32 f0; s32 f4; } KeyInfo8;
typedef struct IvLoadHook { void *f0; void *f4; } IvLoadHook;
s32 pool_alloc(void *, void *, s32);
s32 pool_alloc_copy(void *, void *, s32, s32);
s32 entry_list_append(void *, void *, void *);
s32 cipher_session_load_iv();
extern u8 iv_load_hook_id[];

/* alg_register_key_info_8: Registers an 8-byte key description: allocates the record, lets the pool prepare it (`pool_alloc_copy`), keeps the second word, and adds two entries to the context, one of them with the helper `cipher_session_load_iv` as its callback.
 * Parameters: arg0 the entry key, arg1 the context, arg2 the two-word description. */
s32 alg_register_key_info_8(void *key, void *ctx, KeyInfo8 *info) {
    KeyInfo8 *rec;
    IvLoadHook *hook;
    s32 status;

    status = pool_alloc(ctx, &rec, 8);
    if (status != 0) {
        return status;
    }
    status = pool_alloc_copy(ctx, rec, info->f0, info->f4);
    if (status != 0) {
        return status;
    }
    rec->f4 = info->f4;
    status = pool_alloc(ctx, &hook, 8);
    if (status != 0) {
        return status;
    }
    hook->f0 = rec;
    hook->f4 = cipher_session_load_iv;
    status = entry_list_append(ctx, iv_load_hook_id, hook);
    if (status != 0) {
        return status;
    }
    return entry_list_append(ctx, key, rec);
}
/* localdecomp:end func_L39_00507D00 */

LINKER_REMNANT("asm/levels", func_L39_00507DC8);

/* localdecomp:start func_L39_00507DD0 */
void mem_copy_checked(void *, void *, s32);

/* alg_set_iv_8: Copies 8 bytes (an IV) into the algorithm object of a record whose flag 2 at +0x2C is set, and links the record back (+0x30). Returns 0, or 0x203 when the flag is not set.
 * Parameters: arg0 unused, arg1 the record, arg2 the 8 bytes. */
s32 alg_set_iv_8(void *arg0, void *rec, void *iv) {
    if (!(*(s32 *)((u8 *)rec + 0x2C) & 2)) {
        return 0x203;
    }
    mem_copy_checked((u8 *)*(void **)((u8 *)rec + 0x28) + 0x34, iv, 8);
    *(void **)((u8 *)*(void **)((u8 *)rec + 0x28) + 0x30) = rec;
    return 0;
}
/* localdecomp:end func_L39_00507DD0 */

LINKER_REMNANT("asm/levels", func_L39_00507E20);

/* localdecomp:start func_L39_00507E28 */
typedef struct KeyInfo12 { s32 f0; s32 f4; s32 f8; } KeyInfo12;
typedef struct B_00507E28 { void *f0; void *f4; } B_00507E28;
s32 pool_alloc(void *, void *, s32);
s32 pool_alloc_copy(void *, void *, s32, s32);
s32 entry_list_append(void *, void *, void *);
s32 cipher_session_load_iv();
extern u8 iv_load_hook_id[];

/* alg_register_key_info_12: Same as alg_register_key_info_8 for a 12-byte description (three words).
 * Parameters: arg0 the entry key, arg1 the context, arg2 the description. */
s32 alg_register_key_info_12(void *key, void *ctx, KeyInfo12 *info) {
    KeyInfo12 *rec;
    B_00507E28 *hook;
    s32 status;

    status = pool_alloc(ctx, &rec, 12);
    if (status != 0) {
        return status;
    }
    status = pool_alloc_copy(ctx, rec, info->f0, info->f4);
    if (status != 0) {
        return status;
    }
    rec->f4 = info->f4;
    rec->f8 = info->f8;
    status = pool_alloc(ctx, &hook, 8);
    if (status != 0) {
        return status;
    }
    hook->f0 = rec;
    hook->f4 = cipher_session_load_iv;
    status = entry_list_append(ctx, iv_load_hook_id, hook);
    if (status != 0) {
        return status;
    }
    return entry_list_append(ctx, key, rec);
}
/* localdecomp:end func_L39_00507E28 */

/* localdecomp:start func_L39_00507F00 */
void *alg_object_new(void *obj, s32 arg1, s32 arg2, s32 arg3);

/* alg_make_slot_by_key: Looks the algorithm set up in the context and creates a slot object from it (`alg_object_new`).
 * Parameters: arg0 the algorithm key, arg1 the context. Returns the object, or 0 when the lookup fails. */
s32 alg_make_slot_by_key(void *key, void *ctx) {
    s32 rec;

    if (entry_list_find(ctx, &rec, key) != 0) {
        return 0;
    }
    return (s32)alg_object_new(0, (s32)((u8 *)ctx + 0x14), (s32)key, rec);
}
/* localdecomp:end func_L39_00507F00 */

LINKER_REMNANT("asm/levels", func_L39_00507F60);

/* localdecomp:start func_L39_00507F68 */
extern u8 crypto_method_for_flag_4[];
extern u8 D_L39_0046EEF0[];
s32 entry_list_find(void *, void *, void *);
s32 pool_alloc(void *, void *, s32);
s32 pool_alloc_copy(void *, void *, s32, s32);
s32 entry_list_append(void *, void *, void *);

/* alg_register_length_entry: Finds two entries of the context (keys `crypto_method_for_flag_4` and D_L39_0046EEF0), allocates a pool record with a copy of the length word of the argument, links it in and adds it as an entry; clears bit 2 of the context flags. Returns 0 or an error code (0x203 when the second entry is missing).
 * Parameters: arg0 the entry key, arg1 the context, arg2 the two-word argument. */
s32 alg_register_length_entry(void *key, void *ctx, s32 *length_arg) {
    void *first;
    s32 *slot_ptr;
    s32 *rec;
    s32 status;

    status = entry_list_find(ctx, &first, crypto_method_for_flag_4);
    if (status != 0) {
        status = entry_list_find(ctx, &slot_ptr, D_L39_0046EEF0);
        if (status != 0) {
            return 0x203;
        }
        status = pool_alloc(ctx, &rec, 8);
        if (status == 0) {
            rec[1] = length_arg[1];
            *slot_ptr = (s32)rec;
            status = pool_alloc_copy(ctx, rec, length_arg[0], rec[1]);
            if (status == 0) {
                *(s32 *)((u8 *)ctx + 0x2C) &= ~4;
                status = entry_list_append(ctx, key, rec);
            }
        }
    }
    return status;
}
/* localdecomp:end func_L39_00507F68 */

/* localdecomp:start func_L39_00508040 */
extern s32 entry_list_append(void *, void *, void *);
/* alg_clear_entry: Sets the entry of the context under a key to 0.
 * Parameters: a0 the key, a1 the context. */
void alg_clear_entry(void *key, void *ctx) { entry_list_append(ctx, key, 0); }
/* localdecomp:end func_L39_00508040 */

/* localdecomp:start func_L39_00508068 */
extern u8 alg_flagged_slot_descriptor[];

/* alg_get_table_46ef10: Stores the address `alg_flagged_slot_descriptor` in *arg0 and returns 0.
 * Parameter arg0 receives the pointer. */
s32 alg_get_table_46ef10(void **out) {
    *out = alg_flagged_slot_descriptor;
    return 0;
}
/* localdecomp:end func_L39_00508068 */

/* localdecomp:start func_L39_00508080 */
typedef struct {
    u8 pad0[0x2C];
    s32 unk2C;
} FlaggedAlgSlot;

FlaggedAlgSlot *rsa_pad_object_new(s32, void *);

/* alg_make_slot_flagged: Creates a slot object for the context (`rsa_pad_object_new`) and sets its flags word (+0x2C) to 0xF1.
 * Parameters: arg0 unused, arg1 the context. Returns the object, or 0. */
FlaggedAlgSlot *alg_make_slot_flagged(void *arg0, u8 *ctx) {
    FlaggedAlgSlot *slot;

    slot = rsa_pad_object_new(0, ctx + 0x14);
    if (slot != 0) {
        slot->unk2C = 0xF1;
    }
    return slot;
}
/* localdecomp:end func_L39_00508080 */

LINKER_REMNANT("asm/levels", func_L39_005080B0);

/* localdecomp:start func_L39_005080B8 */
typedef struct {
    void *f0;
    s32 (*f4)(s32, void *, void *);
} RegisteredHook;

/* alg_call_registered_hook: Calls the hook registered under `iv_load_hook_id` (a function and its data) with the record's object and a user argument. Returns 0x203 when the record lacks flag 8, otherwise the lookup error or the hook's result.
 * Parameters: arg0 unused, arg1 the record, arg2 the argument. */
s32 alg_call_registered_hook(void *arg0, u8 *rec, void *user_arg) {
    RegisteredHook *hook;
    s32 status;

    if (!(*(s32 *)(rec + 0x2C) & 8)) {
        return 0x203;
    }
    status = entry_list_find(rec, &hook, iv_load_hook_id);
    if (status != 0) {
        return status;
    }
    return hook->f4(*(s32 *)(rec + 0x28), hook->f0, user_arg);
}
/* localdecomp:end func_L39_005080B8 */

/* localdecomp:start func_L39_00508128 */
typedef struct AlgObject AlgObject;
typedef struct AlgDescriptor {
    s32 f0;
    s32 f4;
    void *f8;
    s32 fC;
} AlgDescriptor;
struct AlgObject {
    s32 f0;
    s32 f4;
    s32 pad8;
    s32 (*fC)(AlgObject *, void *, void *, AlgDescriptor *, s32, void *);
};
extern s32 alg_fetch_or_make_entry(void *, void **, void *);

/* alg_try_descriptors: Tries a null-terminated list of algorithm descriptors one by one for one object: skips those for another algorithm id or direction, prepares the key if the descriptor needs one, and calls the object's method (+0xC). Stops at the first success and keeps the descriptor's id. Fatal errors (0x206, 0x20B, 0x207) are returned at once; otherwise it moves on and finally returns the last error (0x221 when none matched).
 * Parameters: ctx the context, obj the algorithm object, type the direction (1 encrypt, 0 decrypt), key the key block, arg4 unused value, list the descriptor list, arg6 passed on. */
s32 alg_try_descriptors(s32 *ctx_words, AlgObject *obj, s32 direction, void *key, void *extra, AlgDescriptor **descs, void *extra2) {
    void *key_data;
    s32 last_err;
    s32 status;

    last_err = 0x221;
    for (; *descs != 0; descs++) {
        if ((*descs)->f0 != obj->f4) {
            continue;
        }
        if ((*descs)->f4 != direction) {
            continue;
        }
        if ((*descs)->f8 != 0) {
            status = alg_fetch_or_make_entry(key, &key_data, (*descs)->f8);
            if (status != 0) {
                if (status == 0x206 || status == 0x20B || status == 0x207) {
                    return status;
                }
                last_err = status;
                continue;
            }
        } else {
            key_data = 0;
        }
        status = obj->fC(obj, key_data, extra, *descs, ctx_words[1], extra2);
        if (status != 0) {
            if (status == 0x206 || status == 0x20B || status == 0x207) {
                return status;
            }
            last_err = status;
            continue;
        }
        obj->f0 = (*descs)->fC;
        return status;
    }
    return last_err;
}
/* localdecomp:end func_L39_00508128 */

/* localdecomp:start func_L39_00508278 */
/* crypto_error_to_status: Maps a low level crypto error number (0 to 20) to the framework status code (0x201 to 0x227); unknown numbers map to 0x208.
 * Parameter arg0 is the error. */
s32 crypto_error_to_status(u32 err) {
    switch (err) {
    case 0: return 0;
    case 1: return 0x207;
    case 2: return 0x208;
    case 3: return 0x209;
    case 17: return 0x223;
    case 4: return 0x20A;
    case 18: return 0x20B;
    case 5: return 0x20C;
    case 6: return 0x20D;
    case 13: return 0x20F;
    case 12: return 0x210;
    case 7: return 0x215;
    case 11: return 0x216;
    case 9: return 0x217;
    case 10: return 0x218;
    case 15: return 0x201;
    case 16: return 0x206;
    case 19: return 0x226;
    case 20: return 0x227;
    default: return 0x208;
    }
}
/* localdecomp:end func_L39_00508278 */

/* localdecomp:start func_L39_00508340 */
u32 bit_length_of_bytes(s32, s32);

/* alg_check_size_limit: Checks that a size computed by `bit_length_of_bytes` from two words is at most 0x800; stores 0x40 in *arg0 and returns 0, or returns 7 when it is too large.
 * Parameters: arg0 the output, arg1 the two words. */
s32 alg_check_size_limit(s32 *out, s32 *in) {
    if (bit_length_of_bytes(in[0], in[1]) > 0x800) {
        return 7;
    }
    *out = 0x40;
    return 0;
}
/* localdecomp:end func_L39_00508340 */

/* localdecomp:start func_L39_00508388 */
extern void alg_install_big_ops(void **p, void *a0, void *a1, void *a2, void *a3, void *a4, void *a5, void *a6);
extern void rsa_public_key_load(void *, void *);
/* Puts the default big number operations back into the table at +0x24 of the record
   (`alg_install_big_ops` with no replacements), then releases the record with `rsa_public_key_load`.
   Parameters: rec the record, ctx passed on. */
void alg_reset_and_release(void *rec, void *ctx) {
    alg_install_big_ops((void **)((u8 *)rec + 0x24), 0, 0, 0, 0, 0, 0, 0);
    rsa_public_key_load(rec, ctx);
}
/* localdecomp:end func_L39_00508388 */

/* localdecomp:start func_L39_005083E0 */
void rsa_public_encrypt_update();

/* alg_call_5091e8: Calls `rsa_public_encrypt_update` with no arguments. */
void alg_call_5091e8() {
    rsa_public_encrypt_update();
}
/* localdecomp:end func_L39_005083E0 */

/* localdecomp:start func_L39_005083F8 */
void rsa_public_final(s32, s32, s32 *);

/* alg_clear_out_then_call: Sets *arg2 to 0 and then calls `rsa_public_final` (arg0, arg1, arg2).
 * Parameters: arg0, arg1 passed on, arg2 the output. */
void alg_clear_out_then_call(s32 arg0, s32 arg1, s32 *out) {
    *out = 0;
    rsa_public_final(arg0, arg1, out);
}
/* localdecomp:end func_L39_005083F8 */

/* localdecomp:start func_L39_00508410 */
/* round_up_to_block: Rounds a length up to a multiple of the block size and stores it in *arg1; returns 0.
 * Parameters: arg0 points at the block size, arg1 the output, arg2 the length. */
s32 round_up_to_block(u32 *block_size_ptr, u32 *out, u32 len) {
    u32 block_size = *block_size_ptr;
    if (len % block_size != 0) {
        len += block_size - len % block_size;
    }
    *out = len;
    return 0;
}
/* localdecomp:end func_L39_00508410 */
