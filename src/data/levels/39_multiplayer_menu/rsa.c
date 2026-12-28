#include "common.h"

/* Initialised data (tools/data_in_c.py). The values come from your own disc. */

u8 rsa_private_attr_ids[] = {
#include "data_inc/D_L39_0046D300.inc"
};

u8 rsa_public_attr_ids[] = {
#include "data_inc/D_L39_0046D320.inc"
};

s32 rsa_sign_callback[] = {
#include "data_inc/D_L39_0046D3B0.inc"
};

s32 rsa_sign_octet_callback[] = {
#include "data_inc/D_L39_0046D3B4.inc"
};

s32 rsa_verify_callback[] = {
#include "data_inc/D_L39_0046D3B8.inc"
};

s32 rsa_verify_octet_callback[] = {
#include "data_inc/D_L39_0046D3BC.inc"
};

u8 rsa_object_methods[] = {
#include "data_inc/D_L39_0046F4B0.inc"
};

s8 rsa_engine_fallback_name[] = {
#include "data_inc/D_L39_004773B8.inc"
};

s8 rsa_free_reference_source[] = {
#include "data_inc/D_L39_00477538.inc"
};

u8 rsa_md5_digest_label[] = {
#include "data_inc/D_L39_00477560.inc"
};

u8 rsa_sha_digest_label[] = {
#include "data_inc/D_L39_00477570.inc"
};

u8 rsa_sha1_digest_label[] = {
#include "data_inc/D_L39_00477578.inc"
};

u8 rsa_md2_digest_label[] = {
#include "data_inc/D_L39_00477580.inc"
};

u8 rsa_ripemd160_digest_label[] = {
#include "data_inc/D_L39_00477590.inc"
};

s8 rsa_context_lock_source[] = {
#include "data_inc/D_L39_00477598.inc"
};
