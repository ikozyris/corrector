#include "../main.h"

// 3-byte variable-length values (max 263415)
// 0..247 = 1 byte, 248..251 = 2 bytes, 252..255 = 3 bytes
// values after the first range are offset by 248 / 1272 to keep ranges continuous

uint uvar_len(uint v)
{
	if (v < 248U) return 1;
	if (v < 1272U) return 2;
	return 3;
}

uint encode_uvar(u8 *dst, uint v)
{
	if (v < 248U) {
		dst[0] = (u8)v;
		return 1;
	}
	if (v < 1272U) {
		v -= 248U;
		dst[0] = (u8)(248U + (v >> 8));
		dst[1] = (u8)v;
		return 2;
	}
	v -= 1272U;
	dst[0] = (u8)(252U + (v >> 16));
	dst[1] = (u8)(v >> 8);
	dst[2] = (u8)v;
	return 3;
}

uint decode_uvar(const u8 *a, uint *pos)
{
	uint i = *pos;
	uint b = a[i];
	if (b < 248U) {
		*pos = i + 1;
		return b;
	}
	if (b < 252U) {
		*pos = i + 2;
		return 248U + (((b - 248U) << 8) | a[i + 1]);
	}
	*pos = i + 3;
	return 1272U + (((b - 252U) << 16) | ((uint)a[i + 1] << 8) | a[i + 2]);
}

void skip_uvar(const u8 *a, uint *pos)
{
	uint b = a[*pos];
	if (b < 248U) *pos += 1;
	else if (b < 252U) *pos += 2;
	else *pos += 3;
}
