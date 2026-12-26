#include "../main.h"

// copy ASCII source string to encoded u8 destination
void copy_woff(u8 *dest, const char *src, uint size)
{
	for (uint i = 0; i < size; ++i)
		dest[i] = src[i] + code_offset;
}

ulong count_unique(const char *words[], const uint *len, uint n, uint from)
{
	// first and last word give the common prefix
	uint cur = from, last = n - 1;
	uint lim = len[0] < len[last] ? len[0] : len[last];
	while (cur < lim && words[0][cur] == words[last][cur])
		cur++;

	// count unique characters after prefix
	uint unique = 0;
	u8 prev = 0;
	for (uint i = 0; i < n; ++i) {
		if (len[i] <= cur)
			continue;
		u8 ch = words[i][cur];
		if (ch != prev) { // unique are consecutive
			unique++;
			prev = ch;
		}
	}
	return create_pair(cur - from, unique); // {LCP length, child count}
}

ulong build_branch(const char* words[], const uint *lens, u8 *out, uint n, uint ari, uint wdi) 
{
	ulong lc_pair = count_unique(words, lens, n, wdi);
	uint len, cnt, done;
	extract_pair(lc_pair, &len, &cnt);

	done = words[0][wdi + len] == 0; // 1 if words[0] ends here (end flag + skip count)
	copy_woff(out + ari, words[0] + wdi, len);
	out[ari + len] = pack_count(cnt, done);

	uint offset = ari + len + 1 + cnt; // start of varint sizes
	uint reserved = cnt > 0 ? cnt - 1 : 0; // optimistic 1-byte guess for each size
	uint children_start = offset + reserved;
	uint sum_ari = children_start; // current write position for next child
	uint sizes[cnt > 1 ? cnt - 1 : 1];

	for (uint i = 0; i < cnt; ++i) {
		u8 key = words[done][wdi + len];
		out[ari + len + 1 + i] = key + code_offset; // child key

		uint end = done + 1; // words sharing this key
		while (end < n && lens[end] > wdi + len && words[end][wdi + len] == key)
			end++;

		uint child_ari = sum_ari;
		ulong ari_done_pair = build_branch(words + done, lens + done, out, end - done, sum_ari, wdi + len + 1);
		uint tmp_done;
		extract_pair(ari_done_pair, &sum_ari, &tmp_done);
		if (i + 1 < cnt) // exclude last child (included in parent)
			sizes[i] = sum_ari - child_ari;
		done += tmp_done;
	}

	if (cnt > 1) { // encode child sizes into the reserved table space
		uint tbl_len = 0;
		for (uint i = 0; i + 1 < cnt; ++i)
			tbl_len += uvar_len(sizes[i]);
		if (tbl_len > reserved) { // grow table by shifting all child subtrees right
			uint extra = tbl_len - reserved;
			memmove(out + children_start + extra, out + children_start, sum_ari - children_start);
			sum_ari += extra;
		}
		uint p = offset;
		for (uint i = 0; i + 1 < cnt; ++i)
			p += encode_uvar(out + p, sizes[i]);
	}
	return create_pair(sum_ari, done); // where we stopped
}
