#include "bitset.h"
#include "tree.h"
#include <stdlib.h>
#include <string.h>

t_node	*node_char(unsigned char c)
{
	t_node	*new;

	new = calloc(1, sizeof(t_node));
	if (!new)
		return (NULL);
	new->left = NULL;
	new->right = NULL;
	new->type = N_CLASS;
	bitset_set(new->set, c);
	return (new);
}

t_node	*node_new(t_node_type type, t_node *left, t_node *right)
{
	t_node	*new;

	new = calloc(1, sizeof(t_node));
	if (!new)
		return (NULL);
	new->left = left;
	if (type == N_STAR)
		right = NULL;
	new->right = right;
	new->type = type;
	return (new);
}

void	tree_free(t_node *root)
{
	if (!root)
		return ;
	tree_free(root->left);
	tree_free(root->right);
	free(root);
}

t_node	*tree_clone(t_node *root)
{
	t_node	*clone;
	t_node	*left;
	t_node	*right;

	if (!root)
		return (NULL);
	left = tree_clone(root->left);
	if (root->left && !left)
		return (NULL);
	right = tree_clone(root->right);
	if (root->right && !right)
	{
		tree_free(left);
		return (NULL);
	}
	clone = node_new(root->type, left, right);
	if (!clone)
	{
		tree_free(left);
		tree_free(right);
		return (NULL);
	}
	memcpy(clone->set, root->set, sizeof(root->set));
	return (clone);
}
