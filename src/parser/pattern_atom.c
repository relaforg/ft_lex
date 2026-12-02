#include "bitset.h"
#include "pattern_internal.h"
#include "tree.h"
#include <stdlib.h>

/*
** Le caractere c vient d'etre lu ; le curseur est SUR son dernier
** caractere. On le depasse, puis on regarde s'il est suivi d'un {n,m}.
*/
static t_node	*finish_literal(t_pcur *p, unsigned char c)
{
	t_node	*node;

	pcur_advance(p);
	node = node_char(c);
	if (!node)
		return (pcur_fail(p, PAT_ERR_ALLOC));
	return (node);
}

/* a, \n, \x41, \101 ... */
static t_node	*parse_char(t_pcur *p)
{
	unsigned char	c;

	c = pcur_peek(p);
	if (c == '\\')
	{
		if (!p->s[p->pos + 1])
			return (pcur_fail(p, PAT_ERR_TRAILING_BACKSLASH));
		pcur_advance(p);
		c = parse_escape(p);
	}
	return (finish_literal(p, c));
}

/* . = tout sauf '\n' */
static t_node	*parse_dot(t_pcur *p)
{
	t_node	*node;

	node = node_new(N_CLASS, NULL, NULL);
	if (!node)
		return (pcur_fail(p, PAT_ERR_ALLOC));
	for (size_t i = 0; i < 256; i++)
	{
		if (i != '\n')
			bitset_set(node->set, i);
	}
	pcur_advance(p);
	return (node);
}

/* ( alt ) : on redescend tout en haut de la grammaire */
static t_node	*parse_group(t_pcur *p)
{
	size_t	start;
	t_node	*sub;

	start = p->pos;
	if (!pcur_enter(p))
		return (NULL);
	pcur_advance(p);
	sub = parse_alt(p);
	if (!sub)
		return (NULL);
	if (!pcur_match(p, ')'))
	{
		tree_free(sub);
		p->pos = start;
		return (pcur_fail(p, PAT_ERR_UNCLOSED_PAREN));
	}
	pcur_leave(p);
	return (sub);
}

/* "abc" = CAT(CAT(a, b), c), sans interpreter les operateurs */
static t_node	*parse_string(t_pcur *p)
{
	t_node			*node;
	t_node			*tmp;
	t_node			*cat;
	unsigned char	c;

	node = NULL;
	pcur_advance(p);
	while ((c = pcur_peek(p)) && c != '"')
	{
		if (c == '\\')
		{
			pcur_advance(p);
			c = parse_escape(p);
		}
		tmp = node_char(c);
		if (!tmp)
			return (pcur_fail(p, PAT_ERR_ALLOC));
		if (!node)
			node = tmp;
		else
		{
			cat = node_new(N_CAT, node, tmp);
			if (!cat)
			{
				tree_free(node);
				tree_free(tmp);
				return (pcur_fail(p, PAT_ERR_ALLOC));
			}
			node = cat;
		}
		pcur_advance(p);
	}
	if (!c)
		return (pcur_fail(p, PAT_ERR_UNCLOSED_PAREN));
	pcur_advance(p);
	if (node)
		return (node);
	return (finish_literal(p, pcur_peek(p)));
}

t_node	*parse_atom(t_pcur *p)
{
	unsigned char	c;

	c = pcur_peek(p);
	if (c == '\0' || c == '|' || c == ')' || c == '*')
		return (pcur_fail(p, PAT_ERR_MISSING_OPERAND));
	if (c == '^' || c == '$')
		return (pcur_fail(p, PAT_ERR_UNSUPPORTED));
	if (c == '[')
	{
		pcur_advance(p);
		return (parse_class(p));
	}
	if (c == '.')
		return (parse_dot(p));
	if (c == '(')
		return (parse_group(p));
	if (c == '"')
		return (parse_string(p));
	return (parse_char(p));
}
