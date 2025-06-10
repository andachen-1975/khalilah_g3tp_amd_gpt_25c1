/**
 * @copyright Copyright (c) Quanta Computer Inc.
 * @brief This documentation describes the OEM SHA function as defined in the header files for eRPMC.
 *
 * The OEM SHA function provides cryptographic hashing capabilities, enabling secure data integrity verification
 * and authentication within the eRPMC (Embedded Remote Power Management Controller) system. This function is
 * implemented according to industry-standard SHA algorithms and is intended for use in OEM-specific applications
 * requiring robust security features.
 *
 * @note This function and its associated header files are proprietary to Quanta Computer Inc. and are intended
 * for use only in authorized OEM projects. Redistribution or modification without explicit permission is prohibited.
 */

#ifndef COM_SHA_H
#define COM_SHA_H

struct HASH_CTX; // forward decl

typedef struct HASH_VTAB
{
	void (*const init)(struct HASH_CTX *);
	void (*const update)(struct HASH_CTX *, const void *, int);
	const BYTE *(*const final)(struct HASH_CTX *);
	const BYTE *(*const hash)(const void *, int, BYTE *);
	int size;
} HASH_VTAB;

typedef struct HASH_CTX
{
	const HASH_VTAB *f;
	UINT64 count;
	BYTE buf[64];
	UINT32 state[8]; // upto SHA2
} HASH_CTX;

#define HASH_init(ctx) (ctx)->f->init(ctx)
#define HASH_update(ctx, data, len) (ctx)->f->update(ctx, data, len)
#define HASH_final(ctx) (ctx)->f->final(ctx)
#define HASH_hash(data, len, digest) (ctx)->f->hash(data, len, digest)
#define HASH_size(ctx) (ctx)->f->size

#define SHA256_BLOCK_SIZE 32

typedef HASH_CTX SHA256_CTX;

void SHA256_init(SHA256_CTX *ctx);
void SHA256_update(SHA256_CTX *ctx, const void *data, int len);
const BYTE *SHA256_final(SHA256_CTX *ctx);

// Convenience method. Returns digest address.
const BYTE *SHA256_hash(const void *data, int len, BYTE *digest);

#define SHA256_DIGEST_SIZE 32

#define ror(value, bits) (((value) >> (bits)) | ((value) << (32 - (bits))))
#define shr(value, bits) ((value) >> (bits))

#define HMAC_ipad 0x5C5C5C5C
#define HMAC_opad 0x36363636

#define HMAC_Opad_Data 0x5C
#define HMAC_Ipad_Data 0x36

// int HMAC_SHA_256(BYTE *Key, BYTE KeyLen, BYTE *Message, BYTE Message_Len);
enum _SHA_MODE_
{
	SHA_CMP = 0,
	SHA_CPY,
};

BOOL HMAC_SHA_256(BYTE mode, BYTE *Key, BYTE KeyLen, BYTE *Message, BYTE Message_Len, BYTE *Signature, BYTE Sig_Len);

#endif
