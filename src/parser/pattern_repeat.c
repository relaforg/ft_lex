#include "pattern_internal.h"
#include "tree.h"
#include <stdlib.h>

/* WIP : intervalles c{n}, c{n,}, c{n,m} — logique reprise telle quelle. */

static t_node	*simple_rep(unsigned long lo, t_node *node)
{
	t_node	*prev;
	t_node	*tmp;
	t_node	*cat;

	prev = NULL;
	for (unsigned long i = 0; i < lo; i++)
	{
		tmp = tree_clone(node);
		if (!tmp)
		{
			free(prev);
			return (NULL);
		}
		if (!prev)
			prev = tmp;
		else
		{
			cat = node_new(N_CAT, prev, tmp);
			if (!cat)
			{
				tree_free(prev);
				tree_free(tmp);
				return (NULL);
			}
			prev = cat;
		}
	}
	return (prev);
}

static t_node	*star_rep(unsigned long lo, t_node *node)
{
	t_node	*tmp;

	node = simple_rep(lo, node);
	if (!node)
		return (NULL);
	tmp = node_new(N_STAR, node, NULL);
	if (!tmp)
	{
		tree_free(node);
		return (NULL);
	}
	node = tmp;
	return (node);
}

/* Curseur sur le '{' qui suit le caractere c. */
t_node	*parse_interval(t_pcur *p, t_node *node)
{
	char			*end;
	unsigned long	lo;
	unsigned long	hi;
	t_node			*tmp;

	pcur_advance(p);
	c = pcur_peek(p);
	if (c < '0' || c > '9')
		return (pcur_fail(p, PAT_ERR_MISSING_OPERAND));
	lo = strtoul(p->s + p->pos, &end, 10);
	p->pos += end - (p->s + p->pos);
	if (pcur_peek(p) == '}')
	{
		pcur_advance(p);
		return (simple_rep(lo, rep_char));
	}
	if (pcur_peek(p) != ',')
		return (pcur_fail(p, PAT_ERR_MISSING_OPERAND));
	pcur_advance(p);
	if (pcur_peek(p) == '}')
		return (star_rep(lo, rep_char));
	hi = strtoul(p->s + p->pos, &end, 10);
	p->pos += end - (p->s + p->pos);
	if (pcur_peek(p) != '}')
		return (pcur_fail(p, PAT_ERR_MISSING_OPERAND));
	if (hi < lo)
		return (pcur_fail(p, PAT_ERR_NEGATIVE_RANGE));
	tmp = node_char(c);
	if (!tmp)
		return (pcur_fail(p, PAT_ERR_ALLOC));
	return (tmp);
}
