# Static compressed prefix tree in array

I was looking for an elegant way to store a static compressed prefix tree, but every implementation used a lot of extra (fragmented) memory through pointers. So, I created a simple format to store this tree in a single array.
My implementation offers:
 - Great cache locality
 - No memory fragmentation
 - Less memory usage than a static array of strings (actual compression)
 - Simple code

It can also do [fuzzy/partial matches](#string-comparison-with-penalty-for-character-distance-in-keyboard)


## How does it work?

<img alt="tree" src="graphics/tree.png" />

This is an ordinary prefix tree. Each node has string fragment and an array of pointers to each child.
Nodes and fragments are usually heap-allocated, which means memory fragmentation, and extra memory usage for each pointer.
It is obvious this can be improved, especially since our prefix tree can be static.

<br>

So, why don't we store everything in a single array, and each pointer will be an offset to the next fragment:

<img alt="h4eo29a4dt2211" src="graphics/array1.png" />

This is really simple to work on. To search for "heat":
 - compare characters until a number occurrence
 - the first number packs the child count and an end-of-word flag: `packed = 2 * children + end` (odd means the fragment is a complete word)
 - if prefix is not complete (even), iterate through keys until the first character matches
 - jump to offset and repeat

Rest of the built array demonstrating prefix that is also a word (`hope`).

<img alt="pe3f1ully1" src="graphics/array2.png" />

<br>

You can see the full code (with tests) in the `tree/` directory.

> Note: this format works is optimized for 8-bit elements since alphabet is small.
> As-is offsets have to be < 230. A UTF-8-like encoding with where offsets are negative 7-bit
> can allow for any offset size.
<br><br>

-----------

<br><br>

# String comparison with penalty for character distance in keyboard

A normal string comparison doesn't take into account that letters close in the keyboard are more likely to be (mis)swapped when typing.
So, the `table/` directory has a simple algorithm that creates a 26x26 2d array, that maps each letter's penalty to another letter.
For example, `w` and `s` have a (manhattan) distance of 1, whereas `q` and `r` are 2 keys apart, thus much less likely be swapped when typing.

However this is flawed in the case the 2 strings don't have equal length (such as when a key wasn't pressed). This issue can be mitigated by doing 2 comparisons, one from the start, and one from the end.

This usecase shows why the prefix tree format shown above is better than hashing which only works for exact matches.
