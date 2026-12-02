#include "bitset.h"
#include "pattern_internal.h"

void	set_range(uint64_t set[], unsigned char lo, unsigned char hi)
{
	for (int i = lo; i <= hi; i++)
		bitset_set(set, i);
}

void	set_lower(uint64_t set[])
{
	set_range(set, 'a', 'z');
}

void	set_upper(uint64_t set[])
{
	set_range(set, 'A', 'Z');
}

void	set_alpha(uint64_t set[])
{
	set_lower(set);
	set_upper(set);
}

void	set_digit(uint64_t set[])
{
	set_range(set, '0', '9');
}

void	set_alnum(uint64_t set[])
{
	set_alpha(set);
	set_digit(set);
}

void	set_punctuation(uint64_t set[])
{
	set_range(set, '!', '/');
	set_range(set, ':', '@');
	set_range(set, '[', '`');
	set_range(set, '{', '~');
}

void	set_space(uint64_t set[])
{
	set_range(set, '\t', '\r');
	bitset_set(set, ' ');
}

void	set_blank(uint64_t set[])
{
	bitset_set(set, ' ');
	bitset_set(set, '\t');
}

void	set_cntrl(uint64_t set[])
{
	set_range(set, 0x00, 0x1F);
	bitset_set(set, 0x7F);
}

void	set_graph(uint64_t set[])
{
	set_range(set, '!', '~');
}

void	set_print(uint64_t set[])
{
	set_range(set, ' ', '~');
}

void	set_xdigit(uint64_t set[])
{
	set_digit(set);
	set_range(set, 'a', 'f');
	set_range(set, 'A', 'F');
}
