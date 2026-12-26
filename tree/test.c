#include "offset-encoding.c"
#include "tree-utils.c"
#include "tree.c"
#include <assert.h>

int main() {
	// lexicographically sorted
	const char *wordlist[] = {"head", "heat", "hope", "hopefully"};
	const uint lens[] = {4, 4, 4, 9};

	u8 array[256] = {};
	u8 tmp[32];
	ulong built = build_branch(wordlist, lens, array, 4, 0, 0);
	uint size, consumed;
	extract_pair(built, &size, &consumed);
	printf("built %u words with %u bytes\n", consumed, size);
	
	assert(search_s(array, "heat", tmp));
	assert(search_s(array, "head", tmp));
	assert(search_s(array, "hope", tmp));
	assert(search_s(array, "hopefully", tmp));
	assert(!search_s(array, "hopeless", tmp));
	assert(!search_s(array, "hopes", tmp));
	assert(!search_s(array, "hea", tmp));
	assert(!search_s(array, "heading", tmp));
	assert(!search_s(array, "hello", tmp));
	assert(!search_s(array, "h", tmp));
	assert(!search_s(array, "", tmp));
	print_branch(array, 0, 0, -1);

	// a complete word that is a prefix of branches
	const char *words2[] = {"hopefully", "hopeless", "hopes"};
	const uint lens2[] = {9, 8, 5};
	u8 array2[256] = {};

	build_branch(words2, lens2, array2, 3, 0, 0);

	assert(search_s(array2, "hopefully", tmp));
	assert(search_s(array2, "hopeless", tmp));
	assert(search_s(array2, "hopes", tmp));
	assert(!search_s(array2, "hopefull", tmp));
	assert(!search_s(array2, "hope", tmp));

	puts("\nall tests passed\n"); // size encoding is not tested but ok
	print_array(array, size);
	return 0;
}
