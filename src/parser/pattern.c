#include "pattern_internal.h"
#include "tree.h"

static t_node_type	postfix_type(char c)
{
	switch (c)
	{
	case '*':
		return (N_STAR);
	case '+':
		return (N_PLUS);
	case '?':
		return (N_QUESTION_MARK);
	}
	return (N_STAR);
}

t_pattern_error	pattern_parse(const char *pattern, t_node **out)
{
	t_pcur	p;
	t_node	*tree;

	*out = NULL;
	pcur_init(&p, pattern);
	tree = parse_alt(&p);
	if (!tree)
		return (p.err);
	if (pcur_peek(&p) == ')')
	{
		tree_free(tree);
		return (PAT_ERR_UNMATCHED_PAREN);
	}
	*out = tree;
	return (PAT_OK);
}

t_node	*parse_alt(t_pcur *p)
{
	t_node	*left;
	t_node	*right;
	t_node	*tmp;

	if (!pcur_peek(p) || pcur_peek(p) == '|' || pcur_peek(p) == ')')
		return (pcur_fail(p, PAT_ERR_EMPTY_ALTERNATIVE));
	left = parse_cat(p);
	if (!left)
		return (NULL);
	while (pcur_peek(p) == '|')
	{
		pcur_advance(p);
		if (!pcur_peek(p) || pcur_peek(p) == '|' || pcur_peek(p) == ')')
		{
			tree_free(left);
			return (pcur_fail(p, PAT_ERR_EMPTY_ALTERNATIVE));
		}
		right = parse_cat(p);
		if (!right)
		{
			tree_free(left);
			return (NULL);
		}
		tmp = node_new(N_ALT, left, right);
		if (!tmp)
		{
			tree_free(left);
			tree_free(right);
			return (pcur_fail(p, PAT_ERR_ALLOC));
		}
		left = tmp;
	}
	return (left);
}

t_node	*parse_cat(t_pcur *p)
{
	t_node	*left;
	t_node	*right;
	t_node	*tmp;

	left = parse_star(p);
	if (!left)
		return (NULL);
	while (pcur_peek(p) && pcur_peek(p) != '|' && pcur_peek(p) != ')')
	{
		right = parse_star(p);
		if (!right)
		{
			tree_free(left);
			return (NULL);
		}
		tmp = node_new(N_CAT, left, right);
		if (!tmp)
		{
			tree_free(left);
			tree_free(right);
			return (pcur_fail(p, PAT_ERR_ALLOC));
		}
		left = tmp;
	}
	return (left);
}

t_node	*parse_star(t_pcur *p)
{
	t_node	*node;
	t_node	*tmp;
	char	c;

	node = parse_atom(p);
	if (!node)
		return (NULL);
	c = pcur_peek(p);
	while (c == '*' || c == '+' || c == '?' || c == '{')
	{
		if (c == '{')
			node = parse_interval(p, node);
		else
		{
			tmp = node_new(postfix_type(c), node, NULL);
			if (!tmp)
			{
				tree_free(node);
				return (pcur_fail(p, PAT_ERR_ALLOC));
			}
			node = tmp;
			pcur_advance(p);
		}
		c = pcur_peek(p);
	}
	return (node);
}
