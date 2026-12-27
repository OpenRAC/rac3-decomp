# Multiplayer menu (level 39)

The menus of the multiplayer game: profiles, buddies, clans, lobbies, staging, statistics and downloads, for play on
one console, on a local network and on the internet. This directory also has the network code and the rules of the
games that all multiplayer maps use.

Facts come from the C if there is no tag. **(data)** is read from the PAL disc: the class table of the level, its
placed mobys and its texts. The words are in [conventions](../conventions.md).

The code of this level alone is in `src/levels/39_multiplayer_menu/` (815 files: ber 26, bigint 25, card 1, crypto 123, dnas 32, gameplay 95, hero 4, moby 4, network 125, render 2, rsa 17, save 6, ssl 57, ssl2 12, ssl3 21, system 14, text 11, ui 228).
The pvars of its classes are in [`include/pvars/multiplayer_menu.h`](../../../include/pvars/multiplayer_menu.h).

## How the parts work

### Ber

| File | What it has |
|---|---|
| `ber_decode_u16_expect.c` | Decodes a 16 bit INTEGER and compares it with an expected value. |
| `ber_decode_unsigned_integer.c` | Decodes the content of an unsigned INTEGER: a negative value or an empty one fails with 0x801, and leading zero bytes are skipped. |
| `ber_encode_bit_string.c` | Encodes a BIT STRING value: first the unused bit count, then the bytes, with the unused bits of the last byte cleared. |
| `ber_encode_unsigned_integer.c` | Encodes an unsigned INTEGER from its big endian bytes: leading zeros are dropped, and a zero byte is added in front when the top bit would make it negative (or the value is empty). |
| `ber_end_indefinite.c` | Writes the two zero bytes that end an indefinite length value, once, and clears the pending flag. |
| `ber_flush_pending.c` | Flushes the entries collected by the writer: it measures them (`ber_tokens_encoded_length`), grows the output buffer when needed (0x803 on failure), encodes them backwards into it (`ber_tokens_encode_backwards`) and passes the bytes to the sink. |
| `ber_input_cursor_get.c` | Copies the read cursor (data pointer and bytes remaining, stored 12 bytes into the input record) into dst. |
| `ber_measure_complete_elements.c` | Walks the BER elements of a block and reports how many bytes of it hold whole elements that fit in max bytes, comparing each element against dst with `mem_compare_checked`. |
| `ber_node_alloc.c` | Takes the next free node of a node table (growing the table by `ber_node_table_grow` when it is full), clears it (0x28 bytes) and gives its index. |
| `ber_node_check_type.c` | Checks that a node has the given tag and no class bits, and that its constructed bit agrees with the tag (tags 0x10 and 0x11, SEQUENCE and SET, must be constructed). |
| `ber_node_get_integer.c` | Reads the value of an INTEGER node (up to 8 bytes, big endian, sign-extended from the top bit) into *out. |
| `ber_node_header_size.c` | Computes the size of the BER header of a node: the tag bytes (1 to 4 by the tag value) plus the length bytes (1 for a value below 0x80, up to 5), or one byte for indefinite length. |
| `ber_node_insert_after.c` | Links a node into a sibling chain right after another one: the new node gets the same parent (which is marked changed) and takes over the next-sibling link, and the existing node then points to it. |
| `ber_node_read_header.c` | Reads a BER header into a node: the class bits, the tag (with the long form of 0x1F) and the length (short form, long form of 1 to 8 bytes, or 0x80 for indefinite length), then the content pointer and the header size. |
| `ber_node_set_header.c` | Stores the tag and the flag byte of a node: the class bits plus the low flag bits, with the constructed bit added for the SEQUENCE and SET tags (0x10, 0x11) when there are no class bits. |
| `ber_node_set_integer.c` | Sets a node to an INTEGER with the given value: the value is stored in as few big endian bytes as possible (a sign bit for negative values), in the given buffer or in one allocated here (flag marks it as owned). |
| `ber_node_set_unused_bits.c` | Marks a node as a bit string with the given unused bit count in its extra byte; the first time it also bumps the content length by one for that byte. |
| `ber_node_table_free.c` | Frees the data of the nodes that own it, the node array when the table owns it and the table itself when it was heap allocated; the count is reset. |
| `ber_node_table_grow.c` | Grows a node table to hold n nodes, moving the array when needed and fixing the parent, sibling and child pointers of every node to the new addresses. |
| `ber_node_table_init.c` | Initializes a node table: stores the node array pointer, the node count and the capacity, and marks the table as owning its memory when no array is given. |
| `ber_node_write_header.c` | Writes the BER header of a node: the tag byte (class bits plus the tag, or 0x1F followed by one to three 7-bit groups for tags of 0x1F and more) and the length (short form, long form 0x81 to 0x84, or one byte for indefinite length, written as 0x50, probably meant to be 0x80). |
| `ber_parse_tree.c` | Parses a BER encoded buffer into a tree of nodes, each with its tag, length, content, parent, next sibling and first child. |
| `ber_read_header.c` | Reads a BER header at data: the tag byte (with high tag number extension bytes), then the length (short form, or 0x81 to 0x84 followed by 1 to 4 length bytes, or 0x80 for indefinite length on constructed items). |
| `ber_skip_element_tokens.c` | Advances the cursor past one element in an array of 5 word BER tokens: it counts the opening tokens (flag 0x20, kinds 0x30 and 0x31, or tagged constructed ones) and the closing marker 0x103 until the nesting depth is back to zero. |
| `ber_stream_refill.c` | Refills the read buffer of an input stream: the unread bytes are moved to the front and the rest is read from the source. |
| `ber_tokens_encoded_length.c` | Computes the DER length of a group of BER tokens: recursively for a constructed group (terminated by flag 0x103), or the sum of the piece lengths for a primitive one, plus the header size from `ber_write_header`. |

### Bigint

| File | What it has |
|---|---|
| `bigint_add.c` | Adds two big numbers: r = a + b, with carry propagation over 64 bit words and one more word when the carry runs out. |
| `bigint_add_in_place.c` | Adds a big number into another in place, total = total + addend, extending total with zero words first when it is shorter, and growing it by one word when the final carry is set. |
| `bigint_add_signed.c` | Signed subtraction of two big numbers given as magnitudes with signs, result = first - second: equal signs subtract the smaller magnitude from the larger, different signs add the magnitudes. |
| `bigint_add_word.c` | Adds one 64 bit word to a big number in place, carrying upwards and growing the number by one word when the carry runs out. |
| `bigint_bit_length.c` | Returns the number of significant bits of a big number (0 when it has no data). |
| `bigint_copy.c` | Copies a big number record (64 bit words) into another, growing the destination when its capacity is too small. |
| `bigint_divmod.c` | Big number division: quotient = dividend / divisor and remainder = dividend mod divisor. |
| `bigint_exp_window_plan.c` | Plans the windows of an exponent: it picks a window size from the bit length, allocates a table of (squarings, window) pairs and fills it by scanning the exponent from the top. |
| `bigint_ext_gcd.c` | Extended Euclidean algorithm: finds the greatest common divisor of a and b together with the two coefficients of the Bezout identity, kept as unsigned numbers. |
| `bigint_ext_gcd_step.c` | One step of the extended Euclidean coefficient update: the new coefficient is the previous one combined with quotient * current coefficient, with the sign tracked apart from the magnitude. |
| `bigint_free.c` | Clears and frees the word array of a big number and resets the record to empty. |
| `bigint_from_bytes.c` | Loads a big number from a big endian byte string: the bytes are packed into 64 bit words from the end and leading zero words are removed. |
| `bigint_from_montgomery.c` | Converts a number out of Montgomery form by a Montgomery multiplication with 1. |
| `bigint_init.c` | Initialises a big number record to empty: capacity 0, length 0, no data. |
| `bigint_mod_exp.c` | Modular exponentiation result = base^exp_value mod mod_value. |
| `bigint_mul.c` | Multiplies two big numbers, product = lhs * rhs, schoolbook style with one row of word multiply-adds per word of lhs, then trims the length. |
| `bigint_shift_bits_left.c` | Shifts a big number left by a number of bits: whole words first (bigint_shift_words_left), then the rest by shifting each word and carrying the high bits into the next one, adding a word when the top overflows. |
| `bigint_shift_bits_right.c` | Shifts a big number right by a number of bits: whole words first (bigint_shift_words_right), then the rest by shifting each word and pulling in the low bits of the next word. |
| `bigint_shift_words_right.c` | Divides a big number by 2^(64 n) by dropping its n lowest words (the number becomes 0 when n is as large as it). |
| `bigint_square_words.c` | Adds the square of each word of num into result at the matching double position (the diagonal terms of a Montgomery squaring): each square is built from 32-bit products, and a final carry is run upwards. |
| `bigint_to_bytes.c` | Writes a big number as big endian bytes without leading zeros (one 0 byte for the value 0). |
| `bigint_to_bytes_padded.c` | Writes a big number as exactly len big endian bytes, with leading zero bytes. |
| `bigint_to_montgomery.c` | Converts a number into Montgomery form, value * R mod modulus: it shifts a copy left by the word count of the modulus and reduces it. |
| `bigint_trim.c` | Sets the length of a big number so that its top word is not zero, starting the search at word index top_index (the length never goes below 1). |
| `bigint_window_size.c` | Chooses the window size for an exponent from its bit length: 2 up to 0x12 bits, then 3, 4, 5 and 6 from 0x13, 0x50, 0x17E and 0x3FC bits. |

### Card

| File | What it has |
|---|---|
| `mp_leave_state_get.c` | Returns the state of leaving the multiplayer menu. |

### Crypto

| File | What it has |
|---|---|
| `alg_call_init_if_unset.c` | Calls the first function of a method record on an object, with the given argument, when the object exists and has no value yet. |
| `alg_cipher_slot_finish.c` | Ends a cipher run: when the slot is marked for reset it calls the algorithm's reset method, clears the mark, then calls its finish method with the given arguments. |
| `alg_cipher_slot_mark_reset.c` | Marks a cipher slot as needing a reset before its next use (sets the flag to 1). |
| `alg_cipher_slot_run.c` | Callback of a cipher slot: asks the algorithm for the output length, grows the slot buffer to it, lets the algorithm prepare the buffer when it wants to (method), and calls the algorithm to fill it. |
| `alg_count_matching_items.c` | Counts the entries of a null-terminated item list whose type equals key, up to the first entry of type `alg_software_object_type`, and returns that count plus the position plus 2. |
| `alg_get_table_46f030.c` | Stores the address D_L39_0046F030 in *arg0 and returns 1. |
| `alg_get_word.c` | Copies a word: *arg1 = *arg0. |
| `alg_install_big_ops.c` | Fills a table of seven big number operations: each slot takes the caller's replacement when it is non-zero, otherwise the default (modular exponentiation, the two modulus form, the Chinese remainder form, the inverse check, modulus, gcd and multiply-modulo). |
| `alg_load_encrypt_key.c` | Loads an algorithm and its parameters through the method of the record's +0x28 object, then sets up the key for encryption from the parameter block that call leaves (`alg_register_matching_item` with direction 1), and marks the record as loaded (flag 1). |
| `alg_load_named_key.c` | Reads a key description (name, info and a key id) from the context's source, accepts it only when the name is one of two known names (error 0x21E otherwise), asks the key store for it with `asn1_decode_value_simple` and registers the result as an entry of the context. |
| `alg_obj_call_method_10.c` | Checks that the record is an algorithm object (type tag `alg_obj_type_tag`), then calls method +0x10 of the inner object's method table with seven pass-through arguments. |
| `alg_obj_new.c` | Creates a table object: allocates a 0x24-byte control record and a buffer of count words plus 0x20 bytes (8-byte aligned inside), links them, optionally copies an 8-byte value into the record, allocates the table from the pool and fills it with 0xFF. |
| `alg_object_new.c` | Initialises (or first allocates, 0x30 bytes) an algorithm object: sets its owner and methods, clears its sub state at +0x20, and stores the handler `alg_object_run_method`, the table `alg_object_methods` and two arguments. |
| `alg_register_matching_item.c` | Finds the first item of a null-terminated list with the given type, key and number, then looks at the table of the closing item (type `alg_software_object_type`); when the table has a value at that position it adds the item's entry to the context under `alg_matched_item_entry_id`. |
| `alg_slot_set_owner_and_methods.c` | Stores an owner value at +4 of a record and the default method table (`alg_default_methods`) at +0. |
| `asn1_add_error.c` | Adds two numbers to the error queue as text: the offset of the failure in the buffer (a1) and the byte in question (a0), through `ERR_add_error_data` with four strings. |
| `asn1_decode_item.c` | Core of the template driven BER decoder: decodes the item (and, for a constructed item, the items after it up to the closing 0x103 marker) from the input, checks tags, lengths and optional or missing parts, and stores each decoded value in the slot table or hands it to the item handler. |
| `asn1_decode_value_simple.c` | Runs asn1_decode_item on one template item without an input stream, frees the error name it may have produced and, on success, stores the number of bytes used in used_len_out when that is given. |
| `asn1_encode_item.c` | Core of the template driven encoder: walks the item array and writes each item into the context, producing the sequence of values and closing markers (0x103) that the length pass and the writer turn into bytes. |
| `asn1_get_length.c` | Reads a DER length: 0x80 means indefinite (the flag in indefinite is set), a value below 0x80 is the length itself, otherwise up to 8 following bytes hold it. pp is the in/out read pointer, length_out receives the length and bytes_left is the number of bytes available. |
| `asn1_item_is_streamed.c` | Scans a template item array from the given item to the end of its group and returns 1 when any item in it has a streaming flag (0x8800), otherwise 0. |
| `asn1_object_free.c` | Frees an OBJECT: its name strings and its content when it owns them (flags 4 and 8) and the object itself when it is heap allocated (flag 1). |
| `asn1_object_new.c` | Allocates an empty OBJECT (0x18 bytes) marked as heap allocated. |
| `asn1_object_to_text.c` | Format the object name or dotted identifier in dst within capacity. |
| `asn1_octet_string_new.c` | Allocates an empty OCTET STRING (a string of type 4); a wrapper for ASN1_STRING_type_new. |
| `asn1_path_append_index.c` | Builds a dotted path for error messages: it puts the object name and, when index is not -1, the index in brackets (name[index]), in front of the existing path string; the old first component is dropped first when an index is given. |
| `asn1_put_object.c` | Writes an ASN.1 identifier and length: constructed bit, class, tag (long form above 30), then the length (indefinite 0x80 when constructed == 2 and length == 0). |
| `asn1_string_cmp.c` | Compares two ASN1 strings: first by length, then by content, then by type. |
| `asn1_string_free.c` | Frees an ASN1_STRING and its data. |
| `asn1_string_type_new.c` | Allocates an empty ASN1_STRING of the given type (0x18 bytes). |
| `asn1_type_clear.c` | Frees the content of an ASN1_TYPE according to its type (an OBJECT or a string type) and resets it to type 0 with no value. |
| `asn1_type_free.c` | Frees an ASN1_TYPE: its content (`asn1_type_clear`), then the object. |
| `asn1_type_new.c` | Allocates an ASN1_TYPE (8 bytes) with type -1 (unset) and no value. |
| `bio_add_flags.c` | Set the requested flags in bio without disturbing existing flags. |
| `bio_ctrl.c` | Dispatch cmd with larg and parg on bio between callback notifications. |
| `bio_fd_should_retry.c` | BIO_fd_should_retry: Tells whether an I/O result means "try again": true when the result is 0 or -1 and the current error number is a non-fatal one. |
| `bio_free_all.c` | Release the chain starting at bio, stopping when another owner still holds a reference. |
| `bio_int_ctrl.c` | Pass number by address with command and value to the control method of bio. |
| `bio_new.c` | Allocate a BIO and initialize it with method. |
| `bio_push.c` | Append child to the chain at head, notify the filter and return the new head. |
| `bio_retry_reason.c` | Return the stored reason for the last special retry on bio. |
| `bio_s_file.c` | Returns the method table of the stdio file BIO (`bio_file_method`). |
| `bio_socket_control_unsupported.c` | Report a missing socket control method and return zero. |
| `bio_wrap_socket.c` | Allocate a socket BIO for fd with the requested close policy. |
| `bn_ctx_new.c` | Allocates a big number context (0x110 bytes: a counter and 12 temporary big numbers), initialises it and marks it as heap allocated (flag 1). |
| `bn_fix_top.c` | Trims a big number: drops leading zero words so the top word is non-zero (or the length is 0). |
| `bn_init.c` | Initialises a big number: zeroes its 0x14 bytes. |
| `bn_lshift.c` | Shifts a big number left: r = a << n. |
| `bn_mask_bits.c` | Truncates a big number to its low n bits (r mod 2^n). |
| `bn_mod_exp_dispatch.c` | Front end of modular exponentiation that handles the trivial cases: a zero base gives 0, a zero exponent gives 1 and an exponent of 1 gives a copy of base (all return 0). |
| `bn_mod_mul_montgomery.c` | Montgomery multiplication: r = a * b * R^-1 mod N (a squaring when a and b are the same), followed by the Montgomery reduction. |
| `bn_new.c` | Allocates a big number (0x14 bytes) with no digits, positive, marked as heap allocated (flags 1). |
| `bn_num_bits_word.c` | Number of significant bits of a word: narrows to a byte by range tests, then looks up the bit count of the byte in the table `bn_nibble_bit_lengths`. |
| `bn_one_ptr.c` | Returns the address of the constant `bn_one_value`, the big number 1 used by the modular exponentiation code. |
| `bn_sub_words.c` | Multi-word subtraction with borrow, result = minuend - subtrahend over n words of 64 bits, unrolled four times. |
| `cert_list_add_checked.c` | Adds an entry to an entry list: when a4 is given it first converts a3 through `item_alloc_copy_register`, then calls `typed_entry_list_append`. |
| `crypto_add_lock.c` | Add delta to counter under the specified lock or use the atomic callback. |
| `crypto_algorithm_set_create.c` | Builds a 0x28-byte record that names three algorithms and registers it in the context under entry_key. |
| `crypto_attrs_insert.c` | Append record to attrs. |
| `crypto_attrs_reserve.c` | Ensure space in attrs for count pointers. |
| `crypto_attrs_set.c` | Pack group, id, kind, data and length as a temporary record for attrs. |
| `crypto_ctx_check_ready.c` | Runs crypto_ctx_check_method (which returns its error if it fails), then requires bit 0 of the flags; returns 0x202 when it is clear, otherwise 0. |
| `crypto_ctx_init.c` | Clears a crypto context: its entry list (`entry_list_init`, +0xC), the sub-object (`crypto_handle_reset_sub`) and the 8 bytes. |
| `crypto_ctx_set_method.c` | Installs the method object a1 on the context a0: calls its first vtable method, then its second one if present, and keeps the second one's result in a0->r. |
| `crypto_get_random_method.c` | Install the default generator on first use and return the shared generator. |
| `crypto_handle_new.c` | Allocates tag 0x38-byte crypto handle, clears it with `crypto_ctx_init`, points its self field at itself and sets its type tag to the table `crypto_handle_type_tag`. |
| `crypto_handle_validate.c` | Checks that p is tag handle made by crypto_handle_new: non-null, its self field points at itself and its tag is `crypto_handle_type_tag`. |
| `crypto_id_not_listed.c` | Scan count entries of list for key. |
| `crypto_lock.c` | Run the installed lock callback and return its result. |
| `crypto_lock_name.c` | Return the built-in or application lock name at index, using a fallback for unknown locks. |
| `crypto_method_ctx_free.c` | Run method cleanup on ctx, free its attributes and release the wrapper if owned. |
| `crypto_method_ctx_new.c` | Allocate an owned method context with empty attribute and algorithm slots. |
| `crypto_method_init.c` | Bind method to ctx and return the initialization result for params, options and user_data. |
| `crypto_param_unsupported.c` | Returns the error code 0x21D (parameter not supported) without doing anything. |
| `crypto_process_buffer_128.c` | Runs a buffer of len bytes through a cipher set up on the spot and returns the byte count in *outlen: new crypto handle, new object keyed with the 8 bytes (a2, a3), one update call and one final call. |
| `crypto_random_add.c` | Mix num bytes of data into the two state buffers of generator. |
| `crypto_random_cleanup.c` | Send cleanup command 2 to generator and free an owned wrapper. |
| `crypto_random_mix.c` | Call the generator's input mixing method. |
| `crypto_random_reseed.c` | Pass mode by address to generator command 0x10. |
| `crypto_set_mem_functions.c` | Install the allocation, resize and release callbacks together only when all three are present. |
| `des_method_schedule_size_a.c` | Stores 0x80 (the size of one DES key schedule) in *out and returns 0. |
| `des_set_key.c` | Build the 16-round DES schedule from key. |
| `evp_add_cipher.c` | Register cipher under its short and long names. |
| `evp_bytes_to_key.c` | Derives a key and an IV from a password: hashes password, salt and the previous digest count times, and concatenates the digests until the key and IV lengths of the cipher are filled. |
| `evp_cipher_ctx_block_size.c` | Return the block size in bytes for the cipher bound to ctx. |
| `evp_cipher_init.c` | Starts encryption or decryption: enc below 0 means keep the mode stored in the context (+4); a non-zero mode calls EVP_EncryptInit, zero calls EVP_DecryptInit. |
| `evp_cleanup.c` | Remove the registered digest and cipher names. |
| `evp_ctx_set_cipher.c` | Attaches a cipher to a context: clears and, when the size differs, frees the old per-cipher data block, allocates a new one of the cipher's context size and clears it, stores the cipher, and resets the counters. |
| `evp_decode_block.c` | Decodes base64 text (whole groups of four characters) into bytes, after skipping leading spaces and dropping trailing whitespace. |
| `evp_decode_init.c` | Prepares a base64 decoding context: clears the pending count, the line number and the newline flag, and sets the line length to 30 bytes. |
| `evp_decode_update.c` | Decodes base64 text incrementally: it collects characters (ignoring whitespace and noting "=" padding) and decodes each full group of four with EVP_DecodeBlock, keeping the leftover in the context. |
| `evp_decrypt_update.c` | EVP_DecryptUpdate: Decrypts a chunk of data while holding back the final block, because the padding can only be checked in EVP_DecryptFinal: when the chunk would end exactly on a block boundary, the last block is kept in the context buffer (+0x4C) instead of being output. |
| `evp_digest_final.c` | Finish the digest in out, report its length if requested and wipe the state of ctx. |
| `evp_digest_update.c` | Pass length bytes of data to the active digest method of ctx. |
| `evp_encode_ctx_new.c` | EVP_ENCODE_CTX_new: Allocates a zeroed 0x60-byte base64 encoder/decoder context (num, length, 80 bytes of line data, line number, expect-newline flag). |
| `evp_get_cipher_by_name.c` | Look up name in the type 2 registry for ciphers. |
| `evp_md_ctx_new.c` | Allocate a digest context with no method or state and return it or zero. |
| `evp_md_ctx_set_digest.c` | Attaches a digest to a context: clears and, when the size differs, frees the old per-digest data block, allocates a new one of the digest's data size and clears it, and stores the digest and the size. |
| `evp_md_ctx_size.c` | Return the digest length in bytes from the method installed in ctx. |
| `evp_md_size.c` | Returns the word of a digest object, the length of its output; callers compare it with a buffer length. |
| `evp_pkey_copy_parameters.c` | Check matching types and copy the DSA parameters from src to dst if needed. |
| `evp_pkey_free.c` | Drop a reference to key. |
| `evp_pkey_size.c` | Return the RSA or DSA signature size in bytes or zero for a missing or unsupported key. |
| `evp_pkey_type.c` | Map type and its aliases to the RSA, DSA or DH base ID. |
| `evp_sign_final.c` | Finalize a copy of digest and sign with a supported key. |
| `pem_asn1_read_bio.c` | Scan bio for a block matching name. |
| `pem_decode_iv.c` | Decode size bytes of hexadecimal IV at cursor into iv. |
| `pem_do_header.c` | Use callback or the default password reader to decrypt data in place with ctx. |
| `pem_get_cipher_info.c` | Parse the PEM encryption header into cipher, including the hex IV. |
| `pem_like_decode_default.c` | Runs the decoder chain `pem_like_decode_run` with no state and the default method table returned by `default_method_table`. |
| `pem_read_bio_x509.c` | Request an X.509 certificate from bio through the PEM decoder with the supplied output slot and password callback. |
| `x509_cinf_new.c` | Allocates an empty X509_CINF (0x28 bytes) with its sub-objects: serial number, signature algorithm, issuer, validity, subject and public key. |
| `x509_default_cert_dir.c` | Returns the default certificate directory string (`x509_default_cert_dir_path`). |
| `x509_get_not_before.c` | Return the start of the certificate validity interval. |
| `x509_get_pubkey_parameters.c` | Gives a key without parameters the DSA parameters of the first certificate in the chain that has them, and copies them to the earlier certificates and to the key itself. |
| `x509_lookup_hash_dir.c` | Returns the method table of the hashed directory certificate lookup (`x509_hash_dir_lookup_method`). |
| `x509_name_cmp.c` | Compare the names by entry count, values and set indices, then object identifiers. |
| `x509_name_hash.c` | Encode name and return the first four MD5 bytes as a little-endian certificate store hash. |
| `x509_object_cmp.c` | Compare two store entries by type, then by subject for certificates. |
| `x509_object_hash.c` | Return the certificate subject name hash for a type 1 store entry, or zero for other types. |
| `x509_store_get_by_subject.c` | Looks a certificate or CRL up by its subject name: first in the objects already cached in the store, then by asking each lookup method in turn (from the context current_method on). |
| `x509_store_new.c` | Allocate a certificate store with a subject cache, lookup method stack and extra data. |
| `x509_subject_name_cmp.c` | Compare the subject names of the two certificates for the store comparator. |

### Dnas

| File | What it has |
|---|---|
| `dnas_block_driver.c` | Handle entry or exit at a protected block boundary. |
| `dnas_block_exit.c` | Apply the exit operations for the range from start to end, respecting the offsets relative to base. |
| `dnas_build_challenge_reply.c` | Build the reply from input, report and challenge. |
| `dnas_create_semaphore.c` | Create a DNAS semaphore with the given initial count, limit and option word. |
| `dnas_decode_challenge_pair.c` | Decode two blocks from input into output using key. |
| `dnas_decrypt_blocks.c` | Decrypt blocks of eight bytes from input to output in context. |
| `dnas_device_init.c` | Initialize the device layer with input, bind its driver and seed the random generator. |
| `dnas_device_shutdown.c` | Stop the device service and release its heap reference. |
| `dnas_encode_record_block.c` | Encode one input block with the record material into output. |
| `dnas_exit_mask_a.c` | Apply the first mask to words before end except the listed offsets relative to base. |
| `dnas_finish_decrypt.c` | Finalize and release the decryption context. |
| `dnas_finish_encrypt.c` | Finalize and release the encryption context. |
| `dnas_finish_triple_decrypt.c` | Finish the three-key decryption context and return its status. |
| `dnas_finish_triple_encrypt.c` | Finish the three-key encryption context and return its status. |
| `dnas_format_path.c` | Overwrite the temporary buffer with pseudorandom bytes. |
| `dnas_init_triple_cbc_decrypt.c` | Copy n bytes from the source to the destination. |
| `dnas_init_workers.c` | Validate the version and test settings, prepare the arena and start the authentication worker. |
| `dnas_parse_reply.c` | Check type, flag and len, then dispatch the body to the reply or error parser. |
| `dnas_random.c` | Advance the library generator and return a nonnegative 31-bit value. |
| `dnas_random_seed.c` | Initialize the random state from the low 32 bits of seed. |
| `dnas_read_be32.c` | Decode four unaligned big-endian bytes into the word at output. |
| `dnas_read_error_reply.c` | Translate the single response code in data into error. |
| `dnas_receive_reply.c` | Overwrite the temporary buffer with pseudorandom bytes. |
| `dnas_set_payload_length.c` | Store size in the header length field in network order. |
| `dnas_sha1_compress.c` | Return x rotated left by n bits. |
| `dnas_sha1_init.c` | Set the five starting words of the DNAS SHA-1 state. |
| `dnas_ssl_read.c` | Read up to len bytes into buf through ssl, stopping at EOF. |
| `dnas_swap_u32.c` | Return value with its four bytes reversed for the DNAS wire format. |
| `dnas_trace_handshake.c` | Track the version and handshake state of ssl. |
| `dnas_two_key_cbc_encrypt.c` | Encrypt blocks from input to output with iv, reusing the first key part as the third. |
| `dnas_unpack_record.c` | Unpack size bytes from input with the supplied key material. |
| `dnas_write_message_header.c` | Write the session fields, type and flag into header. |

### Gameplay

| File | What it has |
|---|---|
| `ascii_to_charset_inplace.c` | Converts ASCII text to the game's character set, in place. |
| `ascii_to_charset_inplace_b.c` | Makes the menu frame run while the network code waits. |
| `byte_sink_init.c` | Initialises a byte sink object: it stores the sink record, clears the record (buffer 0, length 0) and sets the method table `byte_sink_methods`. |
| `byte_swap_u16_wrapper.c` | Calls the 16 bit byte swap (`byte_swap_u16`) on the low 16 bits of the argument. |
| `byte_swap_u32.c` | Reverses the byte order of a 32 bit value (as htonl or ntohl does on a little endian machine). |
| `bytes_equal_len_prefixed.c` | Compares two (length, data) records: true when the lengths match and the bytes are equal. |
| `calendar_day_of_year.c` | Return the one-based day of year for the zero-based month and supplied day, accounting for leap years. |
| `call_first_method.c` | Calls the first function of the table of an object. |
| `cancel_check.c` | Calls the cancel callback of a record with its argument and returns 1 when it asks to stop, 0 otherwise (also for a null record). |
| `cbc_encrypt_blocks.c` | CBC-encrypts whole blocks with the cipher object ci. |
| `charset_setup.c` | Prepares the game's text code page tables before a conversion. |
| `charset_to_ucs2_char.c` | Converts one character to UCS-2 with the character table. |
| `compare_ptrptr_by_key.c` | Comparison callback for a sorted list of pointers: passes the first word of each pointed-to object to `ASN1_STRING_cmp`. |
| `config_array_set.c` | Sets one entry of a configuration array from a name such as "name[3]" and a text. |
| `config_value_set.c` | Sets one value of the consistency check from a name and a text. |
| `ctx_salt_pointer.c` | Returns the address 0x2C bytes into a context, the 8-byte salt that EVP_BytesToKey reads. |
| `d2i_asn1_printablestring.c` | Decodes a DER PrintableString: d2i_ASN1_type_bytes with the printable-string mask (2). |
| `d2i_asn1_type_bytes.c` | Decodes a DER string of any type allowed by the mask type (the table `asn1_tag_type_bits` maps each tag to the allowed types): reads the header, checks the tag and the length, and copies the content into an ASN1_STRING with a terminating zero. |
| `d2i_asn1_utctime.c` | Decodes a DER UTCTime: reads the string with tag 0x17, then checks it with ASN1_UTCTIME_check. |
| `d2i_ds_aparams.c` | Decodes DER DSA parameters: a SEQUENCE of the three INTEGERs p, q and g, into a DSA object. |
| `d2i_x509_cinf.c` | Decodes a DER X509_CINF (the signed part of a certificate) in OpenSSL's M_ASN1_D2I style. |
| `date_record_normalise_to_utc.c` | Applies the zone offset of a date record (in minutes) to its fields so the record is in UTC: minutes and hours are carried into the day, month and year using the month length table `days_in_month_by_number` (29 days for a leap February). |
| `default_prompt_or_null.c` | Returns the stored default prompt string (`pem_default_prompt_buffer`), or 0 when it is empty. |
| `des3_method_init_a.c` | Calls `des3_crypt_block` and returns 0. |
| `des3_method_init_b.c` | Calls `des3_crypt_block` and returns 0. |
| `des3_set_decrypt_key.c` | Builds a three-key DES (EDE) key schedule of 0x180 bytes for decryption from a 24-byte key: the last key part goes first. |
| `des3_set_encrypt_key.c` | Builds a three-key DES (EDE) key schedule of 0x180 bytes for encryption from a 24-byte key: `des_set_key_schedule` for key parts 1 and 3, `des_set_key_decrypt` for key part 2. |
| `dh_builtin_method.c` | Return the method descriptor used for the default DH implementation. |
| `dh_compute_key.c` | Compute the shared value from peer into out within capacity. |
| `dh_get_param.c` | Look up key in the DH store, caching it from the source if needed. |
| `dh_new.c` | Call the DH constructor with the method supplied by the registered factory. |
| `dh_set_param.c` | Store length bytes of data for DH parameter id in group 0x12. |
| `dir_ctrl.c` | Control call of the directory lookup: command 2 adds directories. |
| `disc_read_break_pending_mp.c` | Stops a disc read that is still going on and marks it as broken off. |
| `div_128_by_64.c` | Divides a 128-bit value (dividend_high:dividend_low) by a 64-bit divisor in two 32-bit halves. |
| `dsa_method_size.c` | Return the registered signature size for dsa or -1 if unavailable. |
| `dsa_new.c` | Return the registered DSA constructor result or null if no constructor is installed. |
| `fd_new.c` | Creates the state of a file descriptor BIO: clears init, the descriptor and the flags. |
| `generalized_time_parse.c` | Parses a GeneralizedTime string (YYYYMMDDHH, then optional minutes and seconds, an optional fraction after . or , and a zone of Z or +/-HHMM) into a date record, checking each field. |
| `get_value_or_error_0x_b_b.c` | Stores the word at +4 of a in *out and returns 0xB when it is zero, otherwise 0. |
| `gethostbyname.c` | Looks up the address of a host. |
| `hmac_ctx_copy.c` | Copy the three digest contexts, key and method from src to dst. |
| `hmac_key_buffers_init.c` | Allocates three buffers of the key length and fills two of them with buf_a copy of the key (the third stays empty). |
| `i2d_asn1_set.c` | Encodes a STACK as a DER SET or SEQUENCE: sums the element sizes (walking from the last element), writes the header, then each element in order. |
| `i2d_asn1_utctime.c` | Encodes a UTCTime as DER: i2d_ASN1_bytes with the tag 0x17. |
| `i2d_x509_name_entries.c` | Rebuilds the cached DER encoding of an X509_NAME: sums the RDN SET sizes (entries with the same set number share a SET), writes the outer SEQUENCE, each SET header and every entry into the name's byte buffer, and clears the modified flag. |
| `inet_aton.c` | Reads an IP address from text, in all its forms. |
| `key_store_query_pair.c` | Asks the key store (`asn1_decode_value_simple` with `public_key_info_template`) for a record and returns two of its words. |
| `key_store_update.c` | Sends an update to the key store (`codec_run_with_output_sink` with `public_key_info_template`) built from the two words of arg3 and the given values. |
| `level_hook_clear.c` | Calls `net_rpc_send_rslv`(0) and `split_screen_setup_view0`(0, 0, 0) and returns 0; a small hook used by the level code to clear a pair of state values. |
| `level_sound_play_now.c` | Plays a level sound and updates the sound twice, so that it starts in this frame. |
| `lh_delete.c` | Unlink key from table and shrink sparse buckets. |
| `lh_expand.c` | Split the next bucket of table. |
| `lh_new.c` | Create a linear hash table using the supplied callbacks or string defaults. |
| `lh_retrieve.c` | Look up key in table and count the hit or miss. |
| `method_call_finish.c` | Calls the method of the object's method table with the object itself. |
| `method_call_finish_b.c` | Calls the method of the object's method table with the object itself (the same shape as `method_call_finish`). |
| `method_const_9_c.c` | Returns the constant 9. |
| `method_select_and_call.c` | Calls method +0x18 of an object (obj, a1, a2, a3, a4). |
| `montgomery_constant.c` | Computes the one-word Montgomery constant of an odd modulus (the negated inverse of its lowest word modulo 2^64), one bit at a time. |
| `montgomery_square.c` | Montgomery squaring, result = value * value * R^-1 mod modulus: it computes the cross products once, doubles them, adds the squares and then reduces word by word with the constant minv; a final subtraction of the modulus keeps the result below it. |
| `mp_channel_filter_game_chat.c` | Restrict the list to type 6 game chat channels before automatic selection. |
| `mp_channel_join_challenge.c` | Sort the clan ids to form a shared challenge channel name and join the new or existing world. |
| `mp_find_game_city_name.c` | Return the city label, the Any text for zero or an empty string for an unknown id. |
| `mp_find_game_close.c` | Clear the game list flag before popping the GUI slot and closing the screen. |
| `mp_find_game_init.c` | Prepare the base item description. |
| `mp_find_game_input.c` | Move between criteria and results. |
| `mp_find_game_open.c` | Screen 15 (Find Game). |
| `mp_front_end_shutdown.c` | Closes the multiplayer menu: keyboard, images, menu manager and lobby. |
| `param_size_create.c` | Creates a 4-byte parameter holding a size. |
| `pkcs1_unpad_type1.c` | Checks and strips PKCS#1 block type 1 padding: 00 01, then FF bytes, then 00. |
| `pool_realloc.c` | Resizes the tracked buffer *a1 to a2 bytes (`lib_realloc`) and updates its pool record. |
| `pool_track.c` | Appends ptr record (ptr, size, free_fn) to ptr growable list: when it is full, the capacity grows by 10 entries (12 bytes each) and the old entries are copied over. |
| `range_table_find.c` | Returns the first range that holds `key`, or 0. |
| `range_table_remove.c` | Removes entry idx from the table of 32 registered modulus-size ranges (`modexp_range_table`, 16 bytes per entry; count in `modexp_range_count`) by moving the later entries down. |
| `rc2_cbc_encrypt.c` | Process length bytes from in to out under schedule and update iv. |
| `rc2_set_key.c` | Expand len bytes from data into the RC2 schedule in key. |
| `return_zero_method.c` | Does nothing and returns 0 (a method that always succeeds). |
| `rng_read.c` | Reads random bytes from a random generator object: it checks the object through `crypto_ctx_check_ready` and calls the read method (+0xC of its table). |
| `script_default_program_table.c` | Returns the default program table `script_default_program_data`. |
| `script_query_node.c` | Host callback of the script VM that works on named entries. |
| `script_vm_init.c` | Clears a script VM (0xE8 bytes), initialises its table at +8 and stores the program table value. |
| `script_vm_load_program.c` | Scans a script program (an array of instruction words ending in 0) to build the VM tables: the label table (an instruction 0x20 gives the index of a label and its address) and the number of variables used (instructions 0x10 to 0x13). |
| `script_vm_node_op.c` | Executes one node navigation instruction of a script VM: it stores the current node under a label (op 0), sets the flag and jumps (ops 1 to 3), or walks a repeat count along the next, previous or child links (ops 8 to 10), writing the steps left to a register when asked. |
| `script_vm_op_call_host.c` | Script opcode handler: calls the host callback stored with the VM, its user value, the registers and three operands (each a literal or a register). |
| `script_vm_operand.c` | Reads a script operand: values with bit 7 set name a register (low four bits), anything else is the value itself. |
| `script_vm_pop_regs.c` | Pops values off the VM stack back into the registers named by the operands. |
| `script_vm_set_field_c8.c` | Stores a value of a script VM. |
| `sk_delete_ptr.c` | Removes the first element of a stack that equals a value, and returns it; returns 0 when it is not in the stack. |
| `sk_pop.c` | Remove and return the last item of stack or null if empty. |
| `sk_zero.c` | Clear the used slots of stack and reset its count without releasing the items. |
| `ssl23_write_bytes.c` | Flush the pending hello on ssl, retaining the offset on a short write. |
| `strtoul_r.c` | Newlib-style _strtoul_r (args: nptr, endptr, base, errno ptr) strtoul_r: Parses an unsigned number from the string nptr in the given base (0 means detect: 0x for hex, 0 for octal, else decimal), as newlib's _strtoul_r does. |
| `unsupported_operation.c` | Always returns 0x20F, the code for an operation the library does not support. |
| `wrterror.c` | Accept the allocator error message. |

### Hero

| File | What it has |
|---|---|
| `mp_active_player_count.c` | Returns how many of the eight controllers are in use. |
| `mp_invite_find_player.c` | Ask for a player name and look up its account. |
| `mp_skill_update_player.c` | Fold this match into lifetime, weapon and mode totals. |
| `mp_staging_local_player.c` | Match the displayed name to an occupied slot and count preceding local players. |

### Moby

| File | What it has |
|---|---|
| `d2i_asn1_object.c` | Decodes a DER OBJECT IDENTIFIER: checks the header and the tag 6, then copies the content into the object (a new one when a is empty or not heap allocated). |
| `lib_state_init_defaults.c` | Resets the library state record (from `crypto_get_globals`): sets its table pointer to `lib_state_default_table`, its hook to `RSA_free` and clears the five words .. +0x38. |
| `lib_state_set_field_28.c` | Stores a value in the word of the library state record. |
| `lib_state_set_field_30.c` | Stores a value in the word of the library state record. |

### Network

| File | What it has |
|---|---|
| `cipher_session_block_size.c` | Stores the block size of the session (the word) in *arg1 and returns 0. |
| `cipher_session_new.c` | Creates (or initialises, when p is given) a cipher session: clears it, sets the method table (`cipher_session_methods`), the mode words, and sets up a cipher slot and a key slot from the algorithm descriptions. |
| `cipher_session_set_keys_encrypt.c` | Sets the key of the key slot and of the cipher slot for encryption, checks that both give the same block size (error 0x20C otherwise), and allocates the session buffer of twice that size. |
| `mp_account_login.c` | Encode credentials and wait for the login reply while pumping the network. |
| `mp_account_sign_in.c` | Log in, complete the lobby connection and publish the local player name. |
| `mp_chat_text_add.c` | Adds a text to the chat, broken into lines that fit the window. |
| `mp_clan_invites_close.c` | Pop the GUI slot and close the Clan Invitations widgets. |
| `mp_clan_invites_destroy.c` | Restore the Clan Invitations method table and call the base destructor with the supplied flags. |
| `mp_clan_invites_init.c` | Prepare the base item description. |
| `mp_clan_invites_input.c` | Return one for an entry with a nonnegative id, otherwise zero. |
| `mp_clan_invites_navigate.c` | Wrap the selected list at its ends or leave it for its heading on Back. |
| `mp_clan_invites_open.c` | Screen 10 (Clan Invitations). |
| `mp_clan_invites_revoke.c` | Request cancellation and flag the outgoing list for refresh. |
| `mp_clan_invites_send.c` | Check membership and ignore status before inviting someone. |
| `mp_clan_join_screen_check_state.c` | Sends a player who already has a clan off the CLAN screen: asks for screen 9 (clan lobby) when flagged as leader (+0x34, probably), or for screen 6 (clan members) when in a clan, and returns 1; otherwise returns 0. |
| `mp_clan_join_screen_destroy.c` | from rac4-decomp's func_004EE7B0, renamed, constants adapted |
| `mp_clan_join_screen_enter.c` | Enters the clan invitations: title, footers, frame and list. |
| `mp_clan_join_screen_init.c` | construct a label with its text and colour |
| `mp_clan_join_screen_leave.c` | Leaves the clan invitations: saves the lists in the player's statistics and closes the menu. |
| `mp_clan_join_screen_update_invitations.c` | Refreshes the invitation list of the CLAN screen (screen 8, vtable `mp_clan_join_screen_vtable`): requests invitations while the refresh flag is 1, and when the list changes copies up to 64 clan names into the list widget (text 0x101D when there are none), keeps the highlight on the same invitation and lays out the row bars. |
| `mp_clan_lobby_screen_destroy.c` | from rac4-decomp's func_004EE7B0, renamed, constants adapted |
| `mp_clan_lobby_screen_enter.c` | Enters the clan lobby: title, footers, frame, list of members and details. |
| `mp_clan_lobby_screen_init.c` | Builds the screen of the clan lobby. |
| `mp_clan_lobby_screen_input.c` | Handles one menu event for the clan lobby screen (screen 9), the leader's page, and returns 1 when used. |
| `mp_clan_lobby_screen_leave.c` | Leaves the screen: gives its GUI slot back and closes the menu. |
| `mp_clan_lobby_screen_move_highlight.c` | Moves the highlight between the list and the buttons of the clan lobby. |
| `mp_clan_lobby_screen_refresh.c` | Refreshes the header of the clan lobby: the clan, its opponent and their results. |
| `mp_clan_message_screen_check_state.c` | Returns 1 and asks for screen 8 (CLAN) when the player has no clan (id -1) and is not flagged as leader (+0x34, probably); otherwise returns 0. |
| `mp_clan_message_screen_destroy.c` | from rac4-decomp's func_004EE7B0, renamed, constants adapted |
| `mp_clan_message_screen_enter.c` | Enters the screen with the clan's message. |
| `mp_clan_message_screen_leave.c` | Leaves the screen: gives its GUI slot back and closes the menu. |
| `mp_clan_message_screen_update.c` | Asks for the clan's messages and shows the newest. |
| `mp_clan_request_members.c` | Request the current clan's membership when enabled. |
| `mp_clan_retry_lists.c` | Retry clan lists pending for more than 15 seconds and service deferred member notifications. |
| `mp_clan_screen_check_state.c` | Sends the player elsewhere when a clan screen does not apply: if the leader flag (+0x34, probably) is set it asks for screen 9 (clan lobby) and returns 1; if the player has no clan (id below 0) it shows message 0x1732, asks for screen 25 (the Online Play hub) and returns 1; otherwise returns 0. |
| `mp_clan_screen_destroy.c` | from rac4-decomp's func_004EE7B0, renamed, constants adapted |
| `mp_clan_screen_enter.c` | Enters the clan screen: title, footers, frame, list of members and details. |
| `mp_clan_screen_init.c` | The menu items are C++ objects built on the stack; their constructors are inlined here. |
| `mp_clan_screen_input.c` | Input of the clan screen: refreshes its parts, moves the highlight and runs the chosen action. |
| `mp_clan_screen_leave.c` | Leaves the screen: gives its GUI slot back and closes the menu. |
| `mp_clan_screen_move_highlight.c` | Moves the highlight between the list and the buttons of the clan screen. |
| `mp_clan_screen_update_header.c` | Refreshes the header of the CLAN MEMBERS and CLAN STATS screen (screen 6) every 750 frames: sets the title to the clan's name, shows the name of the clan being challenged (text 0x1328 when there is none) and writes two pairs of clan statistics, probably wins and losses. |
| `mp_clan_screen_update_member_list.c` | Fills the list of members of the clan screen, with their state behind the name. |
| `mp_game_create.c` | Create and join a world, publish its settings and wait for matching game details. |
| `mp_game_finish_create.c` | Clear the create wait flag on the lobby game service. |
| `mp_game_info_close.c` | Pop the GUI slot and close the Game Info widgets. |
| `mp_game_info_init.c` | Prepare the base item description. |
| `mp_game_info_input.c` | Return success if already in the channel, otherwise return the join result. |
| `mp_game_info_open.c` | Screen 16 (Game Info). |
| `mp_game_info_refresh.c` | Refresh the game and its players on demand or after five seconds. |
| `mp_game_list_reset.c` | Cancel list and filter waits, disable auto refresh and reset timestamps and the ten-second interval. |
| `mp_game_settings_mask_shift.c` | Look up an option's mask and find the lowest set bit. |
| `mp_game_settings_set_filter.c` | Enable an option filter and record its comparison and operand. |
| `mp_invite_pick_buddy.c` | Show the buddy picker, invite the selected account and request a fresh list. |
| `mp_license_end_session.c` | Close the lobby session when the player declines the agreement. |
| `mp_lobby_notify_chat.c` | Forward the chat notification to the installed application callback if present. |
| `mp_match_hud_dismiss.c` | Hides the match display. |
| `mp_match_rules_close.c` | Pop the GUI slot and close the match rules widgets. |
| `mp_match_rules_destroy.c` | Restore the match rules method table and call the base destructor with the supplied flags. |
| `mp_match_rules_frame.c` | Create the shared frame and highlight elements for match rules. |
| `mp_match_rules_init.c` | Prepare the label description. |
| `mp_match_rules_input.c` | Service slot notices and dismiss on confirmation, removal, a room change or match start. |
| `mp_match_rules_load.c` | Store the rule values and borrow the weapon flags for display. |
| `mp_message_box_configure.c` | Sets up the message box (screen 11) before it opens. button_mask enables the buttons: bit 0 Yes, 1 No, 2 OK, 3 Cancel, 4 Retry, 5 Disconnect (enabled state 3, disabled 0; the same bits come back as the result). |
| `mp_message_box_result.c` | Return the button result after the modal message box closes. |
| `mp_message_box_screen_create_elements.c` | Makes the GUI elements of the message box, small or tall. |
| `mp_message_box_screen_destroy.c` | from rac4-decomp's func_004EE7B0, renamed, constants adapted |
| `mp_message_box_screen_enter.c` | Enters the message box and lights up its first button. |
| `mp_message_box_screen_input.c` | Input of the message box: moves between its buttons and ends with the chosen one. |
| `mp_message_box_screen_leave.c` | Leaves the message box: gives its GUI slot back and closes the menu. |
| `mp_message_box_set_text.c` | From rac4-decomp's func_L00_0071AB38 It is how mp_menu_message_box passes the message text. |
| `mp_online_close.c` | Pop the GUI slot and close the Online Play widgets. |
| `mp_online_destroy.c` | Restore the Online Play method table and release the settings buffer before calling the base destructor with the supplied flags. |
| `mp_online_init.c` | Prepare the base item description and return its address. |
| `mp_online_input.c` | Return the current widget state. |
| `mp_online_navigate.c` | Switch focus between the actions and buddy list and wrap at their ends. |
| `mp_online_open.c` | Screen 25 (Online Play). |
| `mp_online_refresh_buddies.c` | Refresh the buddy pane when the list revision changes. |
| `mp_online_reset_account.c` | Clear policy and account state on logout. |
| `mp_player_details_destroy.c` | Restore the Player Details method table and call the base destructor with the supplied flags. |
| `mp_player_details_frame.c` | Create the shared frame and highlight elements for Player Details. |
| `mp_player_details_input.c` | Refresh presence and relationships. |
| `mp_player_details_select.c` | Set the target account and follow permission. |
| `mp_player_lookup_send_private.c` | Optionally check the recipient's presence, validate the text and send a direct line. |
| `mp_player_panel_update.c` | Shows the statistics, clan, rank and state of the selected player. |
| `mp_private_message_close.c` | Pop the GUI slot and close the Private Message widgets. |
| `mp_private_message_destroy.c` | Restore the Private Message method table and call the base destructor with the supplied flags. |
| `mp_private_message_init.c` | Prepare the base item description. |
| `mp_private_message_input.c` | Move between actions, open the keyboard and reject an empty composition. |
| `mp_private_message_open.c` | Screen 28 (Private Message). |
| `mp_private_message_set_title.c` | Forward the title to the first widget. |
| `mp_profiles_connect.c` | Connects to the server with the chosen profile. |
| `mp_results_account_stats.c` | Look up the account for a results slot. |
| `mp_room_slot_update.c` | Find this console's nth player. |
| `mp_staging_check_clan.c` | Periodically refresh clan status. |
| `mp_staging_start_match.c` | Release staging resources, record recent players, shut down menu voice and enter the selected map. |
| `mp_stats_close.c` | Pop the GUI slot and close the Stats widgets. |
| `mp_stats_destroy.c` | Restore the Stats method table and call the base destructor with the supplied flags. |
| `mp_stats_fill_choices.c` | List up to 25 stat labels and fit the bars to 13 visible rows. |
| `mp_stats_input.c` | Return the child at the supplied index. |
| `mp_stats_open.c` | Screen 35 (Stats). |
| `mp_stats_select_row.c` | Save the selected row and highlight its name and value together. |
| `mp_stats_set_mode.c` | Store the entry mode supplied by the calling menu. |
| `mp_team_skin_close.c` | Close the picker, clear its preview and detach the caller's output pointers. |
| `mp_team_skin_configure.c` | Bind the output pointers and controller and set the available teams and special skins. |
| `mp_team_skin_destroy.c` | Restore the team and skin picker method table and call the base destructor with the supplied flags. |
| `mp_team_skin_flush_updates.c` | While the picker is open, let the host send queued slot notices to up to seven peers. |
| `mp_team_skin_frame.c` | Create the shared frame and highlight elements for team and skin picker. |
| `mp_team_skin_init.c` | Prepare the choice list description. |
| `mp_team_skin_input.c` | Read the assigned controller, skip locked skins and write selections through the caller's pointers. |
| `net_bind.c` | Gives a socket its own address and port. |
| `net_close.c` | Closes a socket and frees its record. |
| `net_errno_ptr.c` | Returns the address of the network error of this thread, or of the shared one. |
| `net_error_to_errno.c` | Maps a negative error code from the network RPC library (-0x1F4 to -0x202) to an errno value (for example -0x1F4 gives 0x74, -0x1FE gives 0x68). 0 stays 0 and an unknown code gives -1. |
| `net_free.c` | Frees memory of the network library, through the hook if one is set. |
| `net_lock.c` | Takes the lock of the network library, and makes it at the first use. |
| `net_malloc.c` | From rac4-decomp's func_L00_005668D8, renamed Allocator used by the socket layer. |
| `net_port_to_wire.c` | From rac4-decomp's func_L00_00566D30, renamed Converts a port to the library's form: 0 stays -1 (unset), else the low 16 bits are byte swapped with htons (`byte_swap_u16`). |
| `net_rpc_send_rslv.c` | Stops the host lookup that is going on. |
| `net_sockaddr_to_ip.c` | Clears the 16 bytes at out and stores the word at in[0], byte swapped by htonl (`byte_swap_u32`), in out[1]. |
| `net_socket_ensure_open.c` | Opens the socket on the other processor if that was not done yet. |
| `net_socket_find.c` | Returns the socket record with descriptor fd from the socket list (head D_0046F550), or 0 if there is none. |
| `sce_sif_exit_rpc.c` | Ends the RPC layer and keeps the result. |
| `ssl23_client_hello.c` | Build a compatible client hello for ssl with the highest enabled version. |
| `ssl23_get_client_method.c` | Select the client method for SSLv2, SSLv3 or TLS 1.0 by version. |

### Render

| File | What it has |
|---|---|
| `mp_image_widget_create_elements.c` | Makes the two sprites of an image widget, one to show and one to fade in. |
| `mp_image_widget_forget_elements.c` | Forgets the GUI elements of an image widget and gives back its image buffer. |

### Rsa

| File | What it has |
|---|---|
| `rsa_decrypt_block.c` | Decrypts a block into dst: it runs the transform (alg_vt8_call_checked_b) and finishes it, then the unpad method from the object's table, and copies the data out. |
| `rsa_dup.c` | Copy the method, attributes and optional extra data of rsa. |
| `rsa_free.c` | Drop a reference to rsa and release its method context, attributes and extra data on final release. |
| `rsa_key_fetch_two_prime.c` | Fetches the RSA private key stored in a pool entry and flattens a two prime key into an array of 16 words (n, e, d, then p, q, the exponents and the coefficient). |
| `rsa_method_cleanup.c` | Release the integers and per-prime arithmetic contexts held by ctx and return zero. |
| `rsa_method_private_decrypt.c` | Handle mode 2 on length input bytes. |
| `rsa_method_private_encrypt.c` | Apply the selected encoding and private operation to length bytes at input with options. |
| `rsa_method_transform.c` | Dispatch mode to the RSA method for length bytes of input with options and output arguments out, out_len and capacity. |
| `rsa_object_free.c` | Clears and frees the state buffer of an RSA transform object and releases its base state. |
| `rsa_object_init.c` | Initializes an RSA transform object: base initialization (alg_object_new), clears the 8-byte state and stores the table `rsa_object_methods`. |
| `rsa_op_unsupported.c` | Returns 0x217, the code for an RSA operation that is not available. |
| `rsa_public_key_load.c` | Loads an RSA public key (a modulus and an exponent, each as bytes and length) into big numbers, checks the exponent is valid, and allocates a block buffer of the modulus length in bytes. |
| `rsa_register_sign_methods.c` | Register RSA signing and verification callbacks for digest and octet string forms. |
| `rsa_set_param.c` | Copy length bytes of data into RSA parameter id, replacing any earlier entry. |
| `rsa_set_sign_callback.c` | Install the digest signing callback. |
| `rsa_setup_encrypt.c` | Prepares an RSA object for encryption: it runs the descriptor search (alg_try_descriptors_embedded) and, when that reports a size, records it and sets up the block buffer with rsa_set_block_size (encrypt side). |
| `rsa_size.c` | Return the modulus width of rsa excluding a leading sign byte, or zero if absent. |

### Save

| File | What it has |
|---|---|
| `mp_invite_send_slot_notices.c` | Keep sending queued host slot updates while the invite popup covers staging. |
| `mp_profile_editor_save.c` | Mark the record in use, clear an unused password and request a save with a completion callback. |
| `mp_profiles_check_card.c` | First state of the profile screen: waits for the memory card and opens the card dialog if needed. |
| `mp_profiles_check_card_dialog.c` | Checks how the card dialog ended. |
| `mp_staging_request_slot_change.c` | Save the pending local action and send a state 1 slot update to the host. |
| `mp_staging_row_to_slot.c` | Return the occupied match slot with the row's displayed name, or -1 if none matches. |

### Ssl

| File | What it has |
|---|---|
| `ssl_cert_new.c` | Allocate a zeroed certificate container with its first key slot active and one reference. |
| `ssl_cert_type.c` | Return the SSL certificate slot for pkey or the key in certificate. |
| `ssl_cipher_code_compare.c` | Compare cipher IDs without their version byte. |
| `ssl_cipher_description.c` | Format protocol, key exchange, authentication, cipher and MAC details for cipher in buf of size len. |
| `ssl_cipher_name_compare.c` | Compare cipher entries by name and return the string comparison result. |
| `ssl_clear.c` | Reset connection for another handshake. |
| `ssl_clear_algorithm_flags.c` | Reset the registered algorithm mask and return 1. |
| `ssl_create_cipher_list.c` | Apply the rules in str to the ciphers of ssl_method. |
| `ssl_ctrl.c` | Apply a connection command to ssl with value and selector. |
| `ssl_decode_cipher_list.c` | Decode len bytes at cursor using the ssl method. |
| `ssl_dispatch_cert_free.c` | Invoke the registered certificate release method. |
| `ssl_dispatch_cert_retain.c` | Invoke the certificate reference increment hook. |
| `ssl_dispatch_cert_verify.c` | Return the certificate signature verification result or zero if the method is missing. |
| `ssl_dispatch_key_decode.c` | Return the decoded public key or null without a decoder. |
| `ssl_dispatch_key_free.c` | Release key through the registered method or report a missing hook. |
| `ssl_dispatch_key_retain.c` | Retain key through the registered callback or report a missing callback. |
| `ssl_dispatch_name_compare.c` | Return the registered X.509 name comparison result or zero when unavailable. |
| `ssl_dispatch_name_free.c` | Release an X.509 name through its registered method or report a missing hook. |
| `ssl_dispatch_signature_type.c` | Return the certificate signature key type or zero when the method is missing. |
| `ssl_dispatch_store_ctx_init.c` | Initialize context for store, cert and chain. |
| `ssl_dispatch_store_ex_index.c` | Return a new verification context extension index or -1 if no method is registered. |
| `ssl_dispatch_store_free.c` | Release store through its registered method or record a missing hook. |
| `ssl_dispatch_store_new.c` | Return a new certificate store through the method table or null if unavailable. |
| `ssl_dispatch_store_verify.c` | Return the result of setting the store verification callback or zero without a method. |
| `ssl_do_handshake.c` | Check for renegotiation on ssl and run its handshake if needed. |
| `ssl_encode_cipher_list.c` | Write list to buf using the cipher format of ssl. |
| `ssl_get_ex_data_x509_store_ctx_idx.c` | Reserve the certificate verification slot used to recover the SSL connection. |
| `ssl_get_new_session.c` | Replace the session on ssl and generate a unique ID when requested. |
| `ssl_get_rbio.c` | Return the BIO used for reads on ssl. |
| `ssl_get_sorted_ciphers.c` | Return the cipher index of ssl or its context, or null if neither supplies one. |
| `ssl_key_size.c` | Return the supported key size or zero for a missing or disabled key. |
| `ssl_library_cleanup.c` | Release SSL algorithm names, random services, certificate hooks and error state. |
| `ssl_library_init.c` | Register algorithms, certificate methods and random services for the SSL library. |
| `ssl_load_cipher_methods.c` | Resolve the bulk ciphers and digest methods used to build SSL cipher preferences. |
| `ssl_move_cipher_to_tail.c` | Move node to the end of the preference list, updating head and tail. |
| `ssl_read.c` | Return the protocol read result for ssl, or zero after a received shutdown. |
| `ssl_read_clock.c` | Read the console clock and convert the packed calendar to seconds from the epoch. |
| `ssl_register_algorithms.c` | Install the available ciphers, digests and aliases and mark supported families. |
| `ssl_register_method_ranges_once.c` | Register the table of method factories, size ranges and flags on the first SSL startup. |
| `ssl_register_x509_methods.c` | Enable certificate support and install the numbered X.509 and key callbacks. |
| `ssl_session_cmp.c` | Compare session versions, ID lengths and ID bytes. |
| `ssl_session_hash.c` | Return the first four session ID bytes as a little-endian cache hash. |
| `ssl_session_list_add.c` | Move session to the front of cache, unlinking it first if necessary. |
| `ssl_session_list_remove.c` | Detach session from the cache list, fixing the sentinel links at either end. |
| `ssl_session_new.c` | Allocate a session with one reference, a creation time and a default timeout. |
| `ssl_set_cert_option.c` | Set certificate dispatch option zero or one to value. |
| `ssl_set_info_callback.c` | Install callback on ssl for handshake progress reports. |
| `ssl_set_pkey.c` | Install a reference to key in the appropriate slot of cert and invalidate cached checks. |
| `ssl_set_time_parser.c` | Install the callback for decoding SSL timestamps. |
| `ssl_startup_stub.c` | Accept the SSL startup call before algorithm registration. |
| `ssl_time_cmp.c` | Compare left and right using the time callback, forwarding both extra arguments. |
| `ssl_time_format.c` | Encode value in format into out within capacity. |
| `ssl_time_parse.c` | Decode length bytes of data in format into out with the registered callback. |
| `ssl_unpack_name_entry.c` | Split entry into object identifier and value. |
| `ssl_use_certificate.c` | Give ssl a private certificate container if needed. |
| `ssl_verify_error_to_alert.c` | Map a certificate verification error to its fatal handshake alert. |
| `ssl_write.c` | Write num bytes from buf with the active ssl method. |

### Ssl2

| File | What it has |
|---|---|
| `ssl2_base_method.c` | Initialize and return the shared SSLv2 method table. |
| `ssl2_client_finished.c` | Send the SSLv2 connection ID in the finished message for ssl and return the write status. |
| `ssl2_control_stub.c` | Return zero for an unsupported SSLv2 operation. |
| `ssl2_enc.c` | Transform the current SSL 2 record in place if a cipher is active. |
| `ssl2_error_reason.c` | Translate a peer error code into the reason recorded on the SSL error queue. |
| `ssl2_generate_key_material.c` | Fill the SSLv2 key material of ssl in digest-sized blocks using the session secret and both hello values. |
| `ssl2_get_cipher_by_char.c` | Decode three bytes through the sorted SSLv2 cipher index. |
| `ssl2_new.c` | Allocate and initialize SSLv2 state for ssl. |
| `ssl2_partial_read.c` | Adds received bytes to the count read so far. |
| `ssl2_put_cipher_by_char.c` | Encode cipher into three bytes at out. |
| `ssl2_send_error.c` | Queue a three-byte SSLv2 error for code on ssl if none is pending. |
| `ssl2_write.c` | Write len bytes from buf through ssl after completing pending handshake and error output. |

### Ssl3

| File | What it has |
|---|---|
| `ssl3_base_method.c` | Return the shared method table used to initialize the SSLv3 client. |
| `ssl3_ca_name_compare.c` | Return the X.509 ordering of the two CA name pointers for the request list. |
| `ssl3_cert_verify_mac.c` | Write the CertificateVerify digest for ssl to out without a sender label. |
| `ssl3_check_renegotiation.c` | Start a pending handshake on ssl when both buffers are empty. |
| `ssl3_cipher_at.c` | Return the cipher at preference index in the reversed table or null outside it. |
| `ssl3_client_hello.c` | Compose the client hello for ssl with its random, session ID and ciphers. |
| `ssl3_final_finish_mac.c` | Write the two SSL 3 Finished hashes for sender of sender_len bytes consecutively at out. |
| `ssl3_free.c` | Release the SSLv3 digests, record buffers and handshake state of ssl. |
| `ssl3_generate_key_block.c` | Expand the master secret and server and client randoms of ssl into length bytes at out for both record directions. |
| `ssl3_get_certificate_request.c` | Read the optional certificate request on ssl and build its list of CA names. |
| `ssl3_new.c` | Allocate SSLv3 state and both handshake digests for ssl. |
| `ssl3_num_ciphers.c` | Return the number of SSLv3 cipher entries. |
| `ssl3_output_cert_chain.c` | Encode cert, its chain and extra certificates in the handshake buffer of ssl. |
| `ssl3_pending.c` | Return buffered plaintext bytes for ssl or zero while reading a record body. |
| `ssl3_read_retry.c` | Mark ssl as waiting for input. |
| `ssl3_request_renegotiation.c` | Set the pending handshake flag on an active ssl connection. |
| `ssl3_send_cert_verify.c` | Sign the handshake transcript with the client key of ssl. |
| `ssl3_send_change_cipher_spec.c` | Prepare the single byte 1 in build_state and write the ChangeCipherSpec record, resuming from write_state. |
| `ssl3_send_finished.c` | Build the Finished message in build_state from the transcript and sender of sender_len bytes. |
| `ssl3_setup_key_block.c` | Resolve the session cipher and allocate key material for both directions of ssl if absent. |
| `ssl3_write_bytes.c` | Split len bytes from buf into records of type on ssl. |

### System

| File | What it has |
|---|---|
| `buf_mem_free.c` | Wipe the entire allocated area of buffer and free both allocations if present. |
| `buffer_alloc.c` | Allocates a buffer of *len bytes (`lib_malloc`), stores pointer and length in out. |
| `buffer_wipe_and_free.c` | Wipes (`mem_set_checked`) and frees the buffer of a pointer and length pair. |
| `by_file_ctrl.c` | Control call of the file lookup: command 1 loads a certificate file. |
| `copy_buffer.c` | Copies p->n bytes from p->src to p->dst (`mem_copy_checked`) and returns 0. |
| `dh_free.c` | Drop one DH reference and release the context, parameter store and object on the last reference. |
| `digest_buffer_oneshot.c` | Hashes a buffer in one call: initialises a local 0x5C-byte digest context, feeds it the data, writes the digest to the output (a static buffer when none is given) and wipes the context. |
| `file_new.c` | Creates the state of a file BIO: clears the init flag, the file pointer and the flags. |
| `hmac_key_buffers_free.c` | Wipes and frees the three key buffers made by hmac_key_buffers_init (third, first, then second). |
| `install_free_method_b.c` | Stores the address `buffer_wipe_and_free_callback` at +8 of p and returns 0 (installs a method pointer). |
| `install_hmac_free_method.c` | Stores the address of `hmac_key_buffers_free` (the key buffers free function) at +8 of p. |
| `modexp_engine_free.c` | Frees a modular exponentiation engine: its Montgomery record, the modulus copy and the recipe, then the engine itself. |
| `mp_profiles_resume_callback.c` | Called when the game mode that the profile screen opened is over: makes the screen go on. |
| `mp_skill_team_callback.c` | Forward the rating callback to the two-team calculation. |

### Text

| File | What it has |
|---|---|
| `i2d_asn1_bit_string.c` | Encodes an ASN1_BIT_STRING as DER: tag 3, one byte with the number of unused bits (from the flags when bit 3 is set), the data, and the last byte masked to the used bits. |
| `i2d_asn1_octet_string.c` | Encodes an OCTET STRING as DER: i2d_ASN1_bytes with the tag 4. |
| `lh_string_hash.c` | Mix each byte of text with its position. |
| `mp_text_field_set_value_offset.c` | Sets the offset of the name text from the label and marks it as set (+0x23C = 1). |
| `mp_text_field_update.c` | Per-frame update of a text field: builds the text to show, with the cursor or masked, and places it. |
| `mp_text_list_scene_setup.c` | Sets up the network screen: frame, title, list of texts and status line. |
| `mp_text_row_clear_value.c` | Clears the value of a text row. |
| `mp_text_row_create_elements.c` | Makes the GUI elements of the widget that are not there yet. |
| `mp_text_row_init.c` | Initializes the widget from its item. |
| `mp_text_row_set_value_align.c` | Maps arg1 (-1, 0, 1, otherwise unchanged) to the alignment code 1, 3, 2 and passes it to the value text element. |
| `mp_text_row_update.c` | Per-frame update of a text row: shows or hides it and sets its texts, places and colors. |

### Ui

| File | What it has |
|---|---|
| `entry_list_append.c` | Appends key (key, value) pair to the entry list of key crypto context, growing the array by one 8-byte slot with `pool_realloc`. |
| `entry_list_find.c` | Looks up key in a crypto context's entry list and stores the matching value in *out. |
| `gui_element_get_rect_mp.c` | from rac4-decomp's func_L00_0069D2F0, renamed |
| `gui_screen_get_state_mp.c` | Returns the state of a GUI screen. |
| `gui_slot_release_mp.c` | Gives back a GUI slot of the current page. |
| `item_list_create.c` | Allocates an empty 12-byte item list record (count, capacity, items) and stores it in list_out. |
| `mp_announcements_refresh.c` | Asks for news and clan messages and fills the list of announcements. |
| `mp_announcements_screen_destroy.c` | from rac4-decomp's func_004EE7B0, renamed, constants adapted |
| `mp_announcements_screen_enter.c` | Enters the announcements: title, footers and frame. |
| `mp_announcements_screen_init.c` | Construct a label with its text and colour They become widgets through mp_menu_build_items. |
| `mp_announcements_screen_input.c` | Input of the announcements: closes the screen, or opens the chosen one. |
| `mp_buddies_panel_update.c` | Shows the statistics, clan, rank and state of the selected buddy. |
| `mp_buddies_refresh.c` | Fills the list of buddies, with their state behind the name. |
| `mp_buddies_screen_destroy.c` | from rac4-decomp's func_004EE7B0, renamed, constants adapted |
| `mp_buddies_screen_enter.c` | Enters the buddies screen: title, footers, frame, list and details. |
| `mp_buddies_screen_leave.c` | Leaves the buddies screen: gives its GUI slot back and closes the menu. |
| `mp_button_create_elements.c` | Makes the GUI elements of the widget that are not there yet. |
| `mp_button_forget_elements.c` | From rac4-decomp's func_L00_004F7328 Forgets the four elements (ids -1). |
| `mp_button_update.c` | Per-frame update of a button: shows or hides it and sets its text, frame, size and color. |
| `mp_challenges_list_a_refresh.c` | Goes back from the challenges, unless the clan data is still being read. |
| `mp_challenges_screen_destroy.c` | from rac4-decomp's func_004EE7B0, renamed, constants adapted |
| `mp_challenges_screen_input.c` | Input of the challenges: accepts, refuses or takes back a challenge. |
| `mp_channel_initialize.c` | Clear channel membership, filters and both lists. |
| `mp_choice_row_create_elements.c` | Makes the GUI elements of the widget that are not there yet. |
| `mp_choice_row_set_value_align.c` | Aligns the value: -1 left, 0 centre, 1 right (assumed). |
| `mp_choice_row_set_value_offset.c` | Sets the value column offset to offset and marks it as set (+0x147C = 1). |
| `mp_choice_row_update.c` | Per-frame update of a choice: shows or hides it and sets its name, option and color. |
| `mp_city_check_membership.c` | Recheck clan or challenge eligibility when the timer expires. |
| `mp_city_close.c` | Clear the active game filters and arrows, restore focus and pop the city page. |
| `mp_city_destroy.c` | Restore the city lobby method table and release the settings buffer before calling the base destructor with the supplied flags. |
| `mp_city_input.c` | Service the three live lists and channel changes. |
| `mp_city_open.c` | Screen 31 (city lobby). |
| `mp_city_poll_channels.c` | Refresh channel choices for the saved city and update the previous and next links when the list arrives. |
| `mp_city_refresh_chat.c` | Follow new chat when already at the bottom. |
| `mp_city_refresh_games.c` | Filter up to 224 games from the latest group and keep focus on the same world. |
| `mp_city_refresh_players.c` | Fetch channel players, keep names and account records together while sorting and restore the selected account. |
| `mp_city_select_close.c` | Close the widgets and invalidate all frame handles for the next visit. |
| `mp_city_select_destroy.c` | Restore the City Select method table and call the base destructor with the supplied flags. |
| `mp_city_select_frame.c` | Create the shared frame and highlight elements for City Select. |
| `mp_city_select_init.c` | Prepare the base item description. |
| `mp_city_select_input.c` | Refresh the list, draw scroll arrows and return the chosen city id through the screen. |
| `mp_city_select_open.c` | Screen 36 (City Select). |
| `mp_city_select_refresh.c` | Request locations and rebuild the list on a new revision. |
| `mp_city_select_set_mode.c` | Set the caller's list mode. |
| `mp_city_swap_names.c` | Swap two name pointers during the player list sort. |
| `mp_controls_bind.c` | Set the profile to edit, or zero for a detached controls screen. |
| `mp_controls_close.c` | Pop the GUI slot and close the Controls and Camera widgets. |
| `mp_controls_destroy.c` | Restore the Controls and Camera method table and call the base destructor with the supplied flags. |
| `mp_controls_init.c` | Prepare the base item description. |
| `mp_controls_open.c` | Screen 42 (Controls and Camera). |
| `mp_create_close.c` | Pop the GUI slot and close the Create Game widgets. |
| `mp_create_destroy.c` | Restore the Create Game method table and release the settings buffer before calling the base destructor with the supplied flags. |
| `mp_create_init.c` | Prepare the base item description. |
| `mp_create_input.c` | Keep reservations and local players within capacity. |
| `mp_create_open.c` | Screen 12 (Create Game). |
| `mp_create_prepare.c` | Remember how creation was opened. |
| `mp_create_submit.c` | Pack the listing and join the clan channel if needed. |
| `mp_dnas_screen_update.c` | Per-frame update of the DNAS authentication screen (Sony's online sign-on check) in the scene built by mp_menu_scene_setup. |
| `mp_entry.c` | Starts the program again with the launch settings as its arguments. |
| `mp_error_dialog_destroy.c` | Invalidate the frame and highlight ids before passing the flags to the base destructor. |
| `mp_error_dialog_frame.c` | Allocate the frame, movable button highlight and separator line. |
| `mp_error_dialog_init.c` | Prepare the base item description. |
| `mp_error_dialog_input.c` | Track the focused button. |
| `mp_error_dialog_open.c` | Screen 14 (error dialog). |
| `mp_gui_element_call_f32.c` | Finds a GUI element by its number and calls the function that its type has for this. |
| `mp_gui_element_call_f32x2.c` | Finds a GUI element by its number and calls the function that its type has for this. |
| `mp_gui_element_call_s32_s16_s16_s32.c` | Finds a GUI element by its number and calls the function that its type has for this. |
| `mp_gui_element_call_s32x2.c` | Finds a GUI element by its number and calls the function that its type has for this. |
| `mp_gui_image_buffer_get.c` | Returns the buffer for GUI images. |
| `mp_health_readout_dismiss.c` | Hides a player's health display. |
| `mp_ignore_list_refresh.c` | Fills the list of ignored players. |
| `mp_ignore_list_screen_enter.c` | Enters the ignore list: title, footers, frame and list. |
| `mp_ignore_list_screen_input.c` | Returns the current entry of a player list, or 0 when the list is not valid or has no current entry. |
| `mp_invite_close.c` | Pop the GUI slot and close the Game invitation widgets. |
| `mp_invite_destroy.c` | Restore the Game invitation method table and call the base destructor with the supplied flags. |
| `mp_invite_frame.c` | Create the shared frame and highlight elements for Game invitation. |
| `mp_invite_input.c` | Check for removal from the game and refresh the three lists before routing Cross to the selected player source. |
| `mp_keyboard_close.c` | Release the GUI slot and invalidate the extra keyboard element ids. |
| `mp_keyboard_destroy.c` | Restore the keyboard method table and call the base destructor with the supplied flags. |
| `mp_keyboard_frame.c` | Create the keyboard background, rules and highlight elements in the active GUI container. |
| `mp_keyboard_init.c` | Prepare the base item description. |
| `mp_keyboard_input.c` | Request the next menu screen. |
| `mp_keyboard_move.c` | Find the nearest key in the requested direction and move the focus there. |
| `mp_keyboard_set_title.c` | Call the heading's text setter. |
| `mp_keyboard_trim.c` | Remove trailing spaces in place and return the edit buffer for copying to the caller. |
| `mp_keyboard_update_caret.c` | Use the measured text bounds and blink timer to position and color the caret. |
| `mp_keyboard_update_labels.c` | Redraw the working key set and the special actions for the active character page. |
| `mp_label_init.c` | Initializes the widget from its item. |
| `mp_license_close.c` | (screen) Release the license text, pop the screen and restore the saved display mode. |
| `mp_license_destroy.c` | (screen, flags) Restore the license agreement method table and call the base destructor with the supplied flags. |
| `mp_license_init.c` | Prepare the base item description. |
| `mp_license_input.c` | (screen, event) Scroll the agreement, record acceptance and continue to announcements, or decline and end the session. |
| `mp_license_open.c` | (screen) Screen 20 (license agreement). |
| `mp_list_box_destroy.c` | from rac4-decomp's func_004EE7B0, renamed, constants adapted |
| `mp_list_box_init.c` | Initializes the widget from its item. |
| `mp_local_create_apply.c` | Copy the options and weapon mask into local match state, initialize offline play and return 1. |
| `mp_local_create_close.c` | Pop the GUI slot and close the local Create Game widgets. |
| `mp_local_create_destroy.c` | Restore the local Create Game method table and call the base destructor with the supplied flags. |
| `mp_local_create_init.c` | Prepare the base item description. |
| `mp_local_create_input.c` | Edit local match rules and prevent an unlimited game without a score target. |
| `mp_local_create_open.c` | Screen 21 (local Create Game). |
| `mp_local_players_destroy.c` | Restore the local staging method table and call the base destructor with the supplied flags. |
| `mp_local_players_init.c` | Prepare the label description. |
| `mp_local_players_leave.c` | Return 0 if the player declines to leave. |
| `mp_local_players_poll_pads.c` | Process joins, departures and team, skin and profile edits. |
| `mp_local_players_start.c` | Set host state 7, schedule the start 600 clock units ahead and hand off to the map loader. |
| `mp_local_profile_reapply.c` | Assigns the current profile to a local player again. |
| `mp_main_menu_animate.c` | Slide the two background elements across the screen in mode 12 until a mode change is requested. |
| `mp_main_menu_close.c` | Copy the saved display flag back to the manager before closing the widgets. |
| `mp_main_menu_destroy.c` | Restore the multiplayer main menu method table and call the base destructor with the supplied flags. |
| `mp_main_menu_init.c` | Prepare the base item description. |
| `mp_main_menu_input.c` | Queue the selected play mode, profile editor or exit. |
| `mp_main_menu_open.c` | Screen 24 (multiplayer main menu). |
| `mp_menu_busy_icon_hide.c` | Hides the busy icon. |
| `mp_menu_busy_icon_show.c` | Shows the busy icon in the middle of the screen. |
| `mp_menu_default_input.c` | Default input of a menu: up and down go to the next widget that can be selected. |
| `mp_menu_destroy.c` | Clears a menu and destroys it as a widget. |
| `mp_menu_elements_create.c` | Makes the frame of a menu: corners, border, fill and shadow. |
| `mp_menu_enter.c` | Enters a menu: makes the GUI elements of all widgets and lights up the first one. |
| `mp_menu_first_selectable.c` | From rac4-decomp's func_L00_0071B768 Returns the index of the first widget of the menu whose state is 3 or more (selectable), or -1. |
| `mp_menu_frame.c` | Runs and shows one frame of the menu, with the wait for the display and the clock of the frame time. |
| `mp_menu_highlight_set.c` | Places the light of a menu and its arrows, and sets its size. |
| `mp_menu_input.c` | Gives the event to the widget that is lit up. |
| `mp_menu_manager_draw.c` | Draws the lobby's screens: first the current screen through its draw method (vtable +0x18), then every screen above it, up to the topmost popup. |
| `mp_menu_manager_start.c` | Gives the menu its memory and makes the menu manager. |
| `mp_menu_manager_stop.c` | Closes the menu manager and takes it out of the chat. |
| `mp_menu_manager_update.c` | Per-frame update of the menu manager: gives the input to the current screen and updates it. |
| `mp_menu_notice_handler.c` | Shows the next notice of the queue and handles the button that opens it. |
| `mp_menu_overlay_arrow_set.c` | Places an arrow of the frame and sets its color, size and angle. |
| `mp_menu_pad_event.c` | Turns the buttons of the pad into a menu event, with repeats while one is held. |
| `mp_menu_private_message_box.c` | Opens a private message and returns the button that closed it. |
| `mp_menu_profile_load.c` | Copies the profile of the player, account and clan into the lobby. |
| `mp_menu_run_game_options.c` | Opens the options of the game and writes the chosen ones back. |
| `mp_menu_run_invite_screen.c` | Opens the invitations. |
| `mp_menu_scene_setup.c` | Sets up the scene behind the menu. |
| `mp_menu_scene_teardown.c` | Closes the scene behind the menu: DNAS, thread priority, GUI slot and images. |
| `mp_menu_set_footer_left.c` | Sets the text at the left of the footer. |
| `mp_menu_set_title.c` | Sets the title and makes the title bar as wide as the text needs. |
| `mp_menu_start.c` | Starts the multiplayer menu and runs it until it closes. |
| `mp_menu_state_set.c` | Stores the state of the multiplayer menu. |
| `mp_menu_update.c` | Per-frame update of a menu: fades its frame in or out and updates all widgets. |
| `mp_menu_update_step.c` | Updates network, keyboard, GUI, sound, lobby and menu for one frame. |
| `mp_name_field_init.c` | Clears the name in a record and fills in the stored one, if there is one. |
| `mp_notice_queue_add.c` | Adds a notice to the queue, if fewer than 12 are waiting. |
| `mp_overlay_screens_hide.c` | Hides the scoreboard and the map. |
| `mp_password_close.c` | Pop the GUI slot and close the password popup widgets. |
| `mp_password_destroy.c` | Restore the password popup method table and call the base destructor with the supplied flags. |
| `mp_password_init.c` | Prepare the base item description. |
| `mp_password_input.c` | Store result 1 or 2 for the selected button and dismiss the overlay. |
| `mp_password_open.c` | Screen 26 (password popup). |
| `mp_profile_editor_close.c` | Remove cached preview models and the attachment before closing the screen. |
| `mp_profile_editor_draw_preview.c` | Prepare and animate the selected skin and its joint attachment. |
| `mp_profile_editor_exit.c` | Request screen zero and reset the editor state. |
| `mp_profile_editor_open.c` | Screen 29 (profile editor). |
| `mp_profile_editor_set_preview_clip.c` | Save the clipping bounds to apply once before drawing the preview. |
| `mp_profile_editor_set_preview_position.c` | Copy the model position for the next skin preview. |
| `mp_profile_editor_setup_skins.c` | Install 22 choices on the skin selector and load the current profile. |
| `mp_profile_editor_update.c` | Dispatch the load, edit, save and exit states. |
| `mp_profiles_leave_with_confirm.c` | Closes the profile screen for a question with yes and no, which comes back to it. |
| `mp_profiles_login.c` | Logs in with a profile, and offers to make a new account if there is none. |
| `mp_profiles_screen_input.c` | Input of the profile screen: picks, makes, changes or deletes a profile, or connects with it. |
| `mp_profiles_screen_layout.c` | Places the parts of the profile screen for its current state. |
| `mp_profiles_screen_step.c` | Runs the state of the profile screen, then its input. |
| `mp_radar_dismiss.c` | Hides a player's radar and pauses its screen. |
| `mp_recent_destroy.c` | Restore the Recent Players method table and call the base destructor with the supplied flags. |
| `mp_recent_init.c` | Prepare the base item description. |
| `mp_recent_refresh.c` | Read career, clan, presence and skill data only when the selected account changes. |
| `mp_results_close.c` | Pop the results page and reset the shared display effect. |
| `mp_results_input.c` | Send rematch invitations, follow the new host or return to the lobby. |
| `mp_results_return_to_city.c` | Leave the game and rejoin the saved channel before opening the city lobby. |
| `mp_rules_close.c` | Pop the GUI slot and close the extra game options widgets. |
| `mp_rules_destroy.c` | Restore the extra game options method table and call the base destructor with the supplied flags. |
| `mp_rules_frame.c` | Create the shared frame and highlight elements for extra game options. |
| `mp_rules_init.c` | Prepare the check box description. |
| `mp_rules_input.c` | Read back the active rule widgets and update the navigation arrows. |
| `mp_rules_load.c` | Cache the caller's map and match rules for the options overlay. |
| `mp_rules_open.c` | Screen 13 (extra game options). |
| `mp_rules_screen_destroy.c` | from rac4-decomp's func_004EE7B0, renamed, constants adapted |
| `mp_rules_screen_init.c` | Constructs a menu item of type 0 with its text and rectangle (`mp_menu_item_init`) and returns it. |
| `mp_rules_screen_input.c` | Input of the rules screen for the player's own place in the match. |
| `mp_rules_store.c` | Write the edited rules through the output pointers in the order used by Create Game. |
| `mp_scene_highlight_set.c` | Places the bar behind the selected line, with a cap above or below it. |
| `mp_screen_frame_create.c` | Makes the frame of a full screen: panels, corners, title and footers. |
| `mp_service_start.c` | Stops a module of the other processor and unloads it. |
| `mp_skill_count_players.c` | Add the sizes of nonempty teams and count them. |
| `mp_skill_deviation_weight.c` | Compute the reciprocal square root weight for an opponent's deviation. |
| `mp_skill_expected_exponent.c` | Return the negative weighted rating gap divided by the rating scale for the base-ten exponent. |
| `mp_skill_log_factor.c` | Return the natural logarithm of ten divided by the rating scale for the expected score calculation. |
| `mp_skill_log_factor_squared.c` | Return the square of the rating scale factor used by the deviation and variance calculations. |
| `mp_skill_team_kill_range.c` | Write the smallest and largest total kills among nonempty teams. |
| `mp_skill_update_by_kills.c` | Estimate the result from the player's kills relative to the field. |
| `mp_skill_update_teams.c` | Update a two-team rating from the outcome and relative performance. |
| `mp_slider_create_elements.c` | Makes the GUI elements of the widget that are not there yet. |
| `mp_slider_forget_elements.c` | Forgets the GUI elements of the widget, so that they are made again. |
| `mp_slider_set_all_elements_s32.c` | Sets the font of both texts of the slider. |
| `mp_slider_update.c` | Per-frame update of a slider: keeps the value within its limits and places the track and the thumb. |
| `mp_spinner_create_elements.c` | Makes the GUI elements of the widget that are not there yet. |
| `mp_spinner_set_value_align.c` | Aligns the value: -1 left, 0 centre, 1 right (assumed). |
| `mp_spinner_set_value_offset.c` | Sets the offset of the value text from the label. |
| `mp_spinner_update.c` | Per-frame update of a spinner: shows or hides it and sets its text, value and color. |
| `mp_split_setup_destroy.c` | Restore the split screen staging method table and call the base destructor with the supplied flags. |
| `mp_split_setup_init.c` | Prepare the base item description and return its address. |
| `mp_staging_close.c` | Clear rematch and challenge state before popping the staging page. |
| `mp_staging_fill_rows.c` | Compact occupied slots into rows with names, voice, skill, team and readiness. |
| `mp_staging_input.c` | Update players, mute ignored accounts and process team, invite, ready and host actions. |
| `mp_staging_open.c` | Screen 33 (staging room). |
| `mp_staging_remember_players.c` | Record other participants in the eleven recent slots and reuse the oldest entry when necessary. |
| `mp_tips_input.c` | Refresh tips and ease the vertical text offset toward its upper or lower bound on Up or Down. |
| `mp_tips_refresh.c` | Fetch announcements and keep messages with the five-byte tips prefix. |
| `mp_titled_list_destroy.c` | Restore the Titled List method table and call the base destructor with the supplied flags. |
| `mp_titled_list_init.c` | Prepare the base item description. |
| `mp_titled_list_set_title.c` | Invoke the title widget's text setter. |
| `mp_toggle_row_create_elements.c` | Makes the GUI elements of the widget that are not there yet. |
| `mp_toggle_row_set_value_align.c` | Aligns the value: -1 left, 0 centre, 1 right (assumed). |
| `mp_toggle_row_set_value_offset.c` | Stores offset of the widget (its horizontal scale, which the toggle row uses as the value column offset). |
| `mp_toggle_row_update.c` | Per-frame update of a toggle: shows or hides it and sets its name, state and color. |
| `mp_two_choice_configure.c` | Install both labels and choose whether to close when the memory card stops being ready. |
| `mp_two_choice_destroy.c` | Restore the two-choice popup method table and call the base destructor with the supplied flags. |
| `mp_two_choice_init.c` | Prepare the item description. |
| `mp_weapon_hud_dismiss.c` | Hides a player's weapon display and pauses its screen. |
| `mp_weapons_destroy.c` | Restore the weapon picker method table and call the base destructor with the supplied flags. |
| `mp_weapons_init.c` | Prepare the base item description. |
| `mp_weapons_load.c` | Copy eight availability bytes into the picker before the overlay runs. |
| `mp_widget_default_init.c` | Initializes a widget with default values and a size of 1. |
| `mp_widget_set_name.c` | Sets the name of a widget, at most 0x33 characters. |
| `mp_widget_state_set.c` | Moves the widget into state v (stored at +4) and records in +8 which way it moved: from state 2 to 3 gives 1, 3 to 4 gives 2, 3 to 2 gives 6, 4 to 3 gives 5, 4 to 5 gives 3 and 5 to 4 gives 4. |
| `typed_entry_list_append.c` | Appends one entry (value, data, type, flag) to a growable array of entry records, growing it in steps of 10 records (16 bytes each) when full. |
| `widget_get_position_mp.c` | Returns the first word of a widget. |

## The maps

Fourteen more level numbers are maps for the multiplayer game. Each is linked as its own program with the shared
multiplayer code; the maps from 50 on are builds of 40 to 43 for split screen, linked at other addresses.

| Level | Map |
|---|---|
| 40, 50 | Bakisi Isles |
| 41, 51 | Hoven Gorge |
| 42, 52 | Outpost X12 |
| 43, 53 | Korgon Outpost |
| 44 | Metropolis |
| 45 | Blackwater City |
| 46 | Command Center |
| 47 | Blackwater Docks |
| 48 | Aquatos Sewers |
| 49 | Marcadia Palace |

The NTSC-U disc has two more, 54 and 55: split-screen builds of 44 and 45.
