#include "bitset.h"
#include "pattern_internal.h"
#include "tree.h"
#include <stdlib.h>
#include <string.h>

typedef struct s_posix_class
{
	const char	*name;
	void		(*fill)(uint64_t set[]);
}	t_posix_class;

static const t_posix_class	g_posix_classes[] = {
	{"[:alpha:]", set_alpha},
	{"[:digit:]", set_digit},
	{"[:alnum:]", set_alnum},
	{"[:lower:]", set_lower},
	{"[:upper:]", set_upper},
	{"[:space:]", set_space},
	{"[:blank:]", set_blank},
	{"[:punct:]", set_punctuation},
	{"[:cntrl:]", set_cntrl},
	{"[:graph:]", set_graph},
	{"[:print:]", set_print},
	{"[:xdigit:]", set_xdigit},
	{NULL, NULL}
};

/*
** Curseur sur un '['. Retourne :
**   1  une classe POSIX a ete reconnue et consommee
**   0  ce n'est pas une classe POSIX : le '[' est un caractere normal
**  -1  "[:" inconnu -> erreur
*/
static int	parse_posix_class(t_pcur *p, uint64_t set[])
{
	const char	*cur;
	size_t		len;

	cur = p->s + p->pos;
	for (size_t i = 0; g_posix_classes[i].name; i++)
	{
		len = strlen(g_posix_classes[i].name);
		if (!strncmp(cur, g_posix_classes[i].name, len))
		{
			p->pos += len;
			g_posix_classes[i].fill(set);
			return (1);
		}
	}
	if (!strncmp(cur, "[:", 2))
	{
		pcur_fail(p, PAT_ERR_UNMATCHED_PAREN);
		return (-1);
	}
	return (0);
}

/* Lit un caractere (eventuellement echappe). Curseur laisse SUR son
** dernier caractere, comme parse_escape. */
static unsigned char	class_char(t_pcur *p)
{
	if (pcur_peek(p) != '\\')
		return (pcur_peek(p));
	pcur_advance(p);
	return (parse_escape(p));
}

/* Curseur sur le dernier caractere de lo, suivi de "-hi". */
static bool	class_range(t_pcur *p, uint64_t set[], unsigned char lo)
{
	unsigned char	hi;

	pcur_advance(p);
	pcur_advance(p);
	hi = class_char(p);
	if (lo > hi)
	{
		pcur_fail(p, PAT_ERR_NEGATIVE_RANGE);
		return (false);
	}
	pcur_advance(p);
	set_range(set, lo, hi);
	return (true);
}

/* Un element de classe : [:posix:], a-z, ou un caractere seul. */
static bool	class_item(t_pcur *p, uint64_t set[])
{
	unsigned char	c;
	int				posix;

	if (pcur_peek(p) == '[')
	{
		posix = parse_posix_class(p, set);
		if (posix != 0)
			return (posix > 0);
	}
	c = class_char(p);
	if (p->s[p->pos + 1] == '-' && p->s[p->pos + 2]
		&& p->s[p->pos + 2] != ']')
		return (class_range(p, set, c));
	bitset_set(set, c);
	pcur_advance(p);
	return (true);
}

/*
** Appele juste apres le '['. Un ']' en toute premiere position (apres
** l'eventuel '^') est litteral : "[]a]" et "[^]a]" sont valides.
*/
t_node	*parse_class(t_pcur *p)
{
	t_node	*node;
	bool	is_neg;
	bool	first;

	node = node_new(N_CLASS, NULL, NULL);
	if (!node)
		return (pcur_fail(p, PAT_ERR_ALLOC));
	is_neg = pcur_match(p, '^');
	first = true;
	while (pcur_peek(p) && (first || pcur_peek(p) != ']'))
	{
		first = false;
		if (!class_item(p, node->set))
		{
			free(node);
			return (NULL);
		}
	}
	if (!pcur_peek(p))
	{
		free(node);
		return (pcur_fail(p, PAT_ERR_UNCLOSED_PAREN));
	}
	if (is_neg)
		bitset_neg(node->set, 4);
	pcur_advance(p);
	return (node);
}
