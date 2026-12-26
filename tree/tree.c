#include "../main.h"

// copy ASCII source string to encoded u8 destination
void copy_woff(u8 *dest, const char *src, uint size)
{
	for (uint i = 0; i < size; ++i)
		dest[i] = src[i] + code_offset;
}

ulong count_unique(const char *words[], const uint *len, uint n, uint from)
{
	// extend the common prefix while every word shares the same character
	uint cur = from, end = n - 1;
	while (cur < len[0]) {
		u8 target = words[0][cur];
		for (uint i = 0; i <= end; ++i)
			if (len[i] <= cur || words[i][cur] != target)
				goto a; // diverged
		cur++;
	}
a:
	// count unique characters after common prefix
	u8 seen[256] = {}; // bitmap for seen chars
	uint unique = 0;
	for (uint i = 0; i <= end; ++i) {
		if (len[i] <= cur)
			continue;
		u8 ch = words[i][cur];
		if (!seen[ch] && ch != 0)
			unique++;
		seen[ch] = 1;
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
	uint sum_ari = ari + len + 1 + 2 * cnt; // count + keys + offsets
	for (uint i = 0; i < cnt; ++i) {
		uint slot = ari + len + 1 + cnt + i;
		u8 key = words[done][wdi + len];
		out[ari + len + 1 + i] = key + code_offset; // child key

		uint end = done + 1; // words sharing this key
		while (end < n && lens[end] > wdi + len && words[end][wdi + len] == key)
			end++;

		out[slot] = sum_ari - slot; // offset relative to its slot
		ulong ari_done_pair = build_branch(words + done, lens + done, out, end - done, sum_ari, wdi + len + 1);
		uint tmp_done;
		extract_pair(ari_done_pair, &sum_ari, &tmp_done);
		done += tmp_done;
	}
	return create_pair(sum_ari, done); // where we stopped
}
