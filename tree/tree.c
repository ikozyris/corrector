#include "../main.h"

// copy ASCII source string to encoded u8 destination
void copy_woff(u8 *dest, const char *src, uint size, uint off)
{
	for (uint i = 0; i < size; ++i)
		dest[i] = src[i] + off;
}

ulong count_unique(const char *words[], const uint *len, uint n, uint from)
{
	u8 target = words[0][from];
	uint end = 0;
	uint pr_end = 0;

	// find count of all words with same prefix
	for (uint i = 0; i < n; ++i)
		if (len[i] > from && words[i][from] == target)
			end = i;

	// extend len if possible
	uint cur = from;
	do {
		target = words[0][cur + 1];
		for (uint i = 0; i <= end; ++i) {
			if (len[i] < cur + 1 || words[i][cur + 1] != target)
				goto a;
		}
		cur++;
	} while (from != cur);
a:
	target = words[0][cur];

	// count unique characters after common prefix
	u8 seen[256] = {}; // bitmap for seen chars
	uint unique = 0;
	for (uint i = 0; i <= end; ++i) {
		if (len[i] < cur)
			continue;
		u8 ch = words[i][cur + 1];
		if (!seen[ch] && ch != 0)
			unique++;
		seen[ch] = 1;
	}
	return create_pair(cur + 1 - from, unique); // returns {LCP index, count}
}

ulong build_branch(const char* words[], const uint *lens, u8 *out, uint n, uint ari, uint wdi) 
{
	ulong lc_pair = count_unique(words, lens, n, wdi);
	uint len, cnt, done = 0;
	extract_pair(lc_pair, &len, &cnt);
	uint sum_ari = 0;
	// workaround for count_unique bug
	if (words[0][len + wdi - 1] == 0) { // end of word
		len--; // counted trailing 0
		cnt = 0;
		done++;
		sum_ari = 1;
	}
	copy_woff(out +ari, words[0] + wdi, len, 133);

	out[ari + len] = cnt;
	sum_ari += ari + len + cnt;
	for (uint i = 0; i < cnt; ++i) {
		out[ari + len + i] = sum_ari - ari - len - i;
		ulong ari_done_pair = build_branch(words + done, lens + done, out, n - done, sum_ari, wdi + len);
		uint tmp_done;
		extract_pair(ari_done_pair, &sum_ari, &tmp_done);
		done += tmp_done;
	}
	return create_pair(sum_ari, done); // where we stopped
}

