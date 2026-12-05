#include "pattern.h"
#include "pattern_internal.h"
#include "tree.h"
#include <stdlib.h>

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
			tree_free(prev);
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
	t_node	*tmp1;
	t_node	*prev;
	t_node	*tmp2;

	prev = NULL;
	if (lo > 0)
	{
		prev = simple_rep(lo, node);
		if (!prev)
			return (NULL);
	}
	tmp2 = tree_clone(node);
	if (!tmp2)
	{
		tree_free(prev);
		return (NULL);
	}
	tmp1 = node_new(N_STAR, tmp2, NULL);
	if (!tmp1)
	{
		tree_free(tmp2);
		tree_free(prev);
		return (NULL);
	}
	if (!prev)
		return (tmp1);
	tmp2 = node_new(N_CAT, prev, tmp1);
	if (!tmp2)
	{
		tree_free(prev);
		tree_free(tmp1);
		return (NULL);
	}
	return (tmp2);
}

static t_node	*range_rep(unsigned long lo, unsigned long hi, t_node *node)
{
	t_node	*tmp;
	t_node	*prev;
	t_node	*cat;
	t_node	*tmp2;

	prev = NULL;
	if (lo > 0)
	{
		prev = simple_rep(lo, node);
		if (!prev)
			return (NULL);
	}
	for (unsigned long i = 0; i < hi - lo; i++)
	{
		tmp = tree_clone(node);
		if (!tmp)
		{
			tree_free(prev);
			return (NULL);
		}
		tmp2 = node_new(N_QUESTION_MARK, tmp, NULL);
		if (!tmp2)
		{
			tree_free(prev);
			tree_free(tmp);
			return (NULL);
		}
		if (!prev)
			prev = tmp2;
		else
		{
			cat = node_new(N_CAT, prev, tmp2);
			if (!cat)
			{
				tree_free(tmp2);
				tree_free(prev);
				return (NULL);
			}
			prev = cat;
		}
	}
	return (prev);
}

static t_node	*fail_free(t_pcur *p, t_node *node, t_pattern_error err)
{
	tree_free(node);
	return (pcur_fail(p, err));
}

t_node	*parse_interval(t_pcur *p, t_node *node)
{
	char			*end;
	unsigned long	lo;
	unsigned long	hi;
	char			c;
	t_node			*res;

	pcur_advance(p);
	c = pcur_peek(p);
	if (c < '0' || c > '9')
		return (fail_free(p, node, PAT_ERR_MISSING_OPERAND));
	lo = strtoul(p->s + p->pos, &end, 10);
	if (lo > 1000000)
		return (fail_free(p, node, PAT_ERR_UNSUPPORTED));
	p->pos += end - (p->s + p->pos);
	if (pcur_peek(p) == '}')
	{
		pcur_advance(p);
		if (lo == 0)
			return (fail_free(p, node, PAT_ERR_UNSUPPORTED));
		res = simple_rep(lo, node);
		if (!res)
			return (fail_free(p, node, PAT_ERR_ALLOC));
		tree_free(node);
		return (res);
	}
	if (pcur_peek(p) != ',')
		return (fail_free(p, node, PAT_ERR_MISSING_OPERAND));
	pcur_advance(p);
	if (pcur_peek(p) == '}')
	{
		pcur_advance(p);
		res = star_rep(lo, node);
		if (!res)
			return (fail_free(p, node, PAT_ERR_ALLOC));
		tree_free(node);
		return (res);
	}
	hi = strtoul(p->s + p->pos, &end, 10);
	if (hi > 1000000)
		return (fail_free(p, node, PAT_ERR_UNSUPPORTED));
	p->pos += end - (p->s + p->pos);
	if (pcur_peek(p) != '}')
		return (fail_free(p, node, PAT_ERR_MISSING_OPERAND));
	if (hi < lo)
		return (fail_free(p, node, PAT_ERR_NEGATIVE_RANGE));
	pcur_advance(p);
	if (hi == 0)
		return (fail_free(p, node, PAT_ERR_UNSUPPORTED));
	res = range_rep(lo, hi, node);
	if (!res)
		return (fail_free(p, node, PAT_ERR_ALLOC));
	tree_free(node);
	return (res);
}
