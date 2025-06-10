/**
 * @copyright Copyright (c) Quanta Computer Inc.
 * 
 * @file
 * @brief OEM SHA function implementation for eRPMC in C.
 *
 * This file contains the implementation of the OEM SHA (Secure Hash Algorithm) functions
 * specifically designed for use within the eRPMC (Embedded Remote Power Management Controller)
 * system. The functions provided here are tailored to meet the security and performance
 * requirements of eRPMC, ensuring data integrity and authentication as per OEM specifications.
 *
 * All rights reserved. Unauthorized copying, distribution, or modification of this file,
 * via any medium, is strictly prohibited without prior written permission from Quanta Computer Inc.
 */

//*****************************************************************************
// Include all header file
#include "..\include.h"
#include <string.h>
#ifdef Support_eRPMC
//
//*****************************************************************************

static const UINT32 K[64] =
{
	0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5,
	0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
	0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3,
	0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
	0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc,
	0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
	0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7,
	0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
	0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13,
	0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
	0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3,
	0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
	0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5,
	0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
	0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208,
	0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2
};

// *****************************************************************************
//  Global Var
// *****************************************************************************

// *****************************************************************************
//
//  Main Function
//
// *****************************************************************************
// 0x10A2 = 0x03 indicate eflash size=128k
// it8991AX IC is 0x1081 = 0x03 indicate eflash size=128k

static void SHA256_Transform(SHA256_CTX *ctx)
{
	UINT32 W[64];
	UINT32 A, B, C, D, E, F, G, H;
	BYTE *p = ctx->buf;
	int t;

	for (t = 0; t < 16; ++t)
	{
		UINT32 tmp = *p++ << 24;
		tmp |= *p++ << 16;
		tmp |= *p++ << 8;
		tmp |= *p++;
		W[t] = tmp;
	}

	for (; t < 64; t++)
	{
		UINT32 s0 = ror(W[t - 15], 7) ^ ror(W[t - 15], 18) ^ shr(W[t - 15], 3);
		UINT32 s1 = ror(W[t - 2], 17) ^ ror(W[t - 2], 19) ^ shr(W[t - 2], 10);
		W[t] = W[t - 16] + s0 + W[t - 7] + s1;
	}

	A = ctx->state[0];
	B = ctx->state[1];
	C = ctx->state[2];
	D = ctx->state[3];
	E = ctx->state[4];
	F = ctx->state[5];
	G = ctx->state[6];
	H = ctx->state[7];

	for (t = 0; t < 64; t++)
	{
		UINT32 s0 = ror(A, 2) ^ ror(A, 13) ^ ror(A, 22);
		UINT32 maj = (A & B) ^ (A & C) ^ (B & C);
		UINT32 t2 = s0 + maj;
		UINT32 s1 = ror(E, 6) ^ ror(E, 11) ^ ror(E, 25);
		UINT32 ch = (E & F) ^ ((~E) & G);
		UINT32 t1 = H + s1 + ch + K[t] + W[t];
		H = G;
		G = F;
		F = E;
		E = D + t1;
		D = C;
		C = B;
		B = A;
		A = t1 + t2;
	}

	ctx->state[0] += A;
	ctx->state[1] += B;
	ctx->state[2] += C;
	ctx->state[3] += D;
	ctx->state[4] += E;
	ctx->state[5] += F;
	ctx->state[6] += G;
	ctx->state[7] += H;
}

static const HASH_VTAB SHA256_VTAB =
{
	SHA256_init,
	SHA256_update,
	SHA256_final,
	SHA256_hash,
	SHA256_DIGEST_SIZE
};

void SHA256_init(SHA256_CTX *ctx)
{
	ctx->f = &SHA256_VTAB;
	ctx->state[0] = 0x6a09e667;
	ctx->state[1] = 0xbb67ae85;
	ctx->state[2] = 0x3c6ef372;
	ctx->state[3] = 0xa54ff53a;
	ctx->state[4] = 0x510e527f;
	ctx->state[5] = 0x9b05688c;
	ctx->state[6] = 0x1f83d9ab;
	ctx->state[7] = 0x5be0cd19;
	ctx->count = 0;
}

void SHA256_update(SHA256_CTX *ctx, const void *datav, int len)
{
	int i = (int)(ctx->count & 63);
	const BYTE *p = (const BYTE *)datav;
	ctx->count += len;

	while (len--)
	{
		ctx->buf[i++] = *p++;

		if (i == 64)
		{
			SHA256_Transform(ctx);
			i = 0;
		}
	}
}

const BYTE *SHA256_final(SHA256_CTX *ctx)
{
	BYTE *p = ctx->buf;
	UINT64 cnt = ctx->count * 8;
	int i;
	SHA256_update(ctx, (BYTE *)"\x80", 1);

	while ((ctx->count & 63) != 56)
	{
		SHA256_update(ctx, (BYTE *)"\0", 1);
	}

	for (i = 0; i < 8; ++i)
	{
		BYTE tmp = (BYTE)(cnt >> ((7 - i) * 8));
		SHA256_update(ctx, &tmp, 1);
	}

	for (i = 0; i < 8; i++)
	{
		UINT32 tmp = ctx->state[i];
		*p++ = tmp >> 24;
		*p++ = tmp >> 16;
		*p++ = tmp >> 8;
		*p++ = tmp >> 0;
	}

	return ctx->buf;
}

/* Convenience function */
const BYTE *SHA256_hash(const void *datac, int len, BYTE *digest)
{
	SHA256_CTX ctx;
	SHA256_init(&ctx);
	SHA256_update(&ctx, datac, len);
	// memcpy(digest, SHA256_final(&ctx), SHA256_DIGEST_SIZE);
	return digest;
}

// const BYTE* HMAC(BYTE *Key,BYTE KeyLen,BYTE *Message,BYTE Message_Len)
BOOL HMAC_SHA_256(BYTE mode, BYTE *Key, BYTE KeyLen, BYTE *Message, BYTE Message_Len, BYTE *Signature, BYTE Sig_Len)
{
	int i = 0;
	int AllLength = 0;
	BYTE temp_Data[0x20];
	SHA256_CTX ctx;

	// for(i=0;i<0x80;i++)
	//		SHA_BUFFER[i] = 0;

	// set key data ( xor HMAC_Ipad_Data ) to SHA_BUFFER
	for (i = 0; i < KeyLen; i++)
	{
		SHA_BUFFER[i] = *(Key + i) ^ HMAC_Ipad_Data;
	}

	// if key length < 0x40 , fill HMAC_Ipad_Data
	while (i < 0x40)
	{
		SHA_BUFFER[i] = HMAC_Ipad_Data;
		i++;
	}

	AllLength = 0x40; // Key Length
	AllLength += Message_Len;

	// set message data to SHA_BUFFER
	for (i = 0; i < Message_Len; i++)
	{
		SHA_BUFFER[0x40 + i] = *(Message + i);
	}

	SHA256_init(&ctx);
	SHA256_update(&ctx, (BYTE*)SHA_BUFFER, AllLength);
	SHA256_final(&ctx);

	for (i = 0; i < 0x20; i++)
	{
		temp_Data[i] = ctx.buf[i];
	}

	// set Key data to DLM ,then xor HMAC_Opad_Data
	for (i = 0; i < KeyLen; i++)
	{
		SHA_BUFFER[i] = *(Key + i) ^ HMAC_Opad_Data;
	}

	while (i < 0x40)
	{
		SHA_BUFFER[i] = HMAC_Opad_Data;
		i++;
	}

	AllLength = 0x40; // Key Length

	for (i = 0; i < 0x20; i++)
	{
		SHA_BUFFER[0x40 + i] = temp_Data[i];
	}

	AllLength += 0x20;
	SHA256_init(&ctx);
	SHA256_update(&ctx, (BYTE*)SHA_BUFFER, AllLength);
	SHA256_final(&ctx);
#if 0

	for (i = 0; i < 0x20; i++)
	{
		SHA_BUFFER[0xC0 + i] = ctx.buf[i];
	}

#endif

	switch (mode)
	{
	case SHA_CMP:
		i = 0x20 - Sig_Len;

		if (memcmp(Signature, (ctx.buf + i), Sig_Len) == 0)
		{
			return TRUE;
		}
		else
		{
			return FALSE;
		}

		break;

	case SHA_CPY:
		memcpy(Signature, ctx.buf, Sig_Len);
		break;
	}

	return 1;
}
#endif //Support_eRPMC
