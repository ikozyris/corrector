#include "../main.h"

// to avoid offsets larger than characters (133)
// 230 < code < 256
#define ascii2code(ch) (ch + 133)
#define code2ascii(code) (code - 133)
#define iscode(code) (code >= ascii2code('a'))


u8 search(const u8 *ar, const u8 *word)
{
	uint ari = 0, wi = 0; // array index, word index
	while (ar[ari] == word[wi]) {
		wi++;
		if (iscode(ar[ari + 1])) // matched character
			ari++;
		else {
			for (uint i = 1; i <= ar[ari + 1]; ++i) // enumerate on nodes
				if (ar[ar[ari + i] + i + ari] == word[wi]) {
					ari += ar[ari + i] + i; // skip to the node
					break;
				}
			if (word[wi] + ar[ari + 1] <= 1) // both ended
				return true;
		}
		if ((word[wi] | ar[ari]) == 0) // null terminator
			return false;
	}
	return false;
}

// call search and convert ASCII word
u8 search_s(const u8 *ar, const char *word, u8 *tmp) 
{
	const u8 *cword = tmp;
	while (*word) {
		*tmp = ascii2code(*word);
		++tmp; ++word;
	}
	*tmp = 0;
	return search(ar, cword);
}
