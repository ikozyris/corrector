#include "../main.h"

// encoded fragment ends by children count byte
// (count byte) 172 <= (smallest code) 230 <= code < 256
#define code_offset (255 - 'z')
#define ascii2code(ch) (ch + code_offset)
#define code2ascii(code) (code - code_offset)
#define iscode(code) (code >= ascii2code('a'))

// children count byte also packs end-of-word flag:
// field = 2 * children + end
#define pack_count(cnt, end) (((cnt) << 1) | (end))
#define child_count(field) ((field) >> 1)
#define is_end(field) ((field) & 1)

uint find_key(const u8 *a, uint ari, uint cnt, u8 key)
{
	uint i = 0;
	while (i < cnt && a[ari + 1 + i] < key) // sorted keys
		i++;
	return i;
}

uint child_index(const u8 *a, uint ari, uint cnt, uint idx)
{
	uint p = ari + cnt + 1;
	uint skip = 0;
	for (uint k = 0; k + 1 < cnt; ++k) {
		uint sz = decode_uvar(a, &p);
		if (k < idx)
			skip += sz; // sum each child size
	}
	return p + skip;
}

u8 search(const u8 *a, const u8 *word)
{
	uint ari = 0, wi = 0; // array index, word index
	while (1) {
		while (iscode(a[ari])) { // match fragment
			if (a[ari] != word[wi])
				return false;
			ari++; wi++;
		}
		uint field = a[ari]; // child count + end flag
		if (word[wi] == 0) // word ended
			return is_end(field);
		uint cnt = child_count(field);
		uint idx = find_key(a, ari, cnt, word[wi]);
		if (idx == cnt || a[ari + 1 + idx] != word[wi])
			return false; // no matching key
		ari = child_index(a, ari, cnt, idx);
		wi++; // read the key
	}
}

// call search and convert ASCII word
u8 search_s(const u8 *a, const char *word, u8 *tmp) 
{
	const u8 *cword = tmp;
	while (*word) {
		*tmp = ascii2code(*word);
		++tmp; ++word;
	}
	*tmp = 0;
	return search(a, cword);
}

// print a node and its children; key is -1 for the root
void print_branch(const u8 *a, uint ari, uint depth, int key)
{
	for (uint i = 0; i < depth; ++i)
		printf("  ");
	if (key >= 0)
		printf("%c -> ", code2ascii(key));

	uint start = ari;
	while (iscode(a[ari]))
		ari++;
	if (ari == start)
		printf("<empty>");
	else
		for (uint i = start; i < ari; ++i)
			putchar(code2ascii(a[i]));

	uint field = a[ari];
	uint cnt = child_count(field);
	printf(" (%u%s)\n", cnt, is_end(field) ? ", end" : "");

	uint size_pos = ari + cnt + 1; // sizes come after the keys
	uint child = size_pos;
	// skip child size table to reach the first child
	for (uint i = 0; i + 1 < cnt; ++i)
		skip_uvar(a, &child);
	for (uint i = 0; i < cnt; ++i) {
		print_branch(a, child, depth + 1, a[ari + 1 + i]);
		if (i + 1 < cnt)
			child += decode_uvar(a, &size_pos); // advance to next child
	}
}


void print_array(const u8 *a, uint size)
{
	for (uint i = 0; i < size; ++i) {
		if (iscode(a[i]))
			printf("%c ", code2ascii(a[i]));
		else
			printf("%u ", a[i]);
	}
	putc('\n', stdout);
}
