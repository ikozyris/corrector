#include "../main.h"

// to avoid offsets larger than characters (133)
// 230 <= code < 256
#define code_offset (255 - 'z')
#define ascii2code(ch) (ch + code_offset)
#define code2ascii(code) (code - code_offset)
#define iscode(code) (code >= ascii2code('a'))

// child count byte also packs end-of-word flag:
// field = 2 * children + end
#define pack_count(cnt, end) (((cnt) << 1) | (end))
#define child_count(field) ((field) >> 1)
#define is_end(field) ((field) & 1)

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
		uint i = 1;
		for (; i <= cnt; ++i) // match keys
			if (a[ari + i] == word[wi]) // key is first char of child
				break;
		if (i > cnt)
			return false; // no matching key
		ari += cnt + i;
		ari += a[ari]; // skip to node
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
static void print_branch(const u8 *a, uint ari, uint depth, int key)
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

	uint offs = ari + cnt + 1; // offsets come after the keys
	for (uint i = 0; i < cnt; ++i) {
		uint slot = offs + i;
		print_branch(a, slot + a[slot], depth + 1, a[ari + 1 + i]);
	}
}


static void print_array(const u8 *a, uint size)
{
	for (uint i = 0; i < size; ++i) {
		if (iscode(a[i]))
			printf("%c ", code2ascii(a[i]));
		else
			printf("%u ", a[i]);
	}
	putc('\n', stdout);
}
