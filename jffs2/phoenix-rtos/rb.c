/*
 * Phoenix-RTOS
 *
 * Operating system kernel
 *
 * Jffs2 FileSystem - system specific information.
 *
 * Copyright 2018, 2026 Phoenix Systems
 * Author: Kamil Amanowicz, Adam Greloch
 *
 * This file is part of Phoenix-RTOS.
 *
 * %LICENSE%
 */

#include "../phoenix-rtos.h"
#include "rb.h"


struct rb_node *rb_first(struct rb_root *root)
{
	return container_of(lib_rbMinimum(&root->rb_node->n), struct rb_node, n);
}


struct rb_node *rb_last(struct rb_root *root)
{
	return container_of(lib_rbMaximum(&root->rb_node->n), struct rb_node, n);
}


struct rb_node *rb_next(const struct rb_node *node)
{
	return container_of(lib_rbNext(&node->n), struct rb_node, n);
}


struct rb_node *rb_prev(const struct rb_node *node)
{
	return container_of(lib_rbPrev(&node->n), struct rb_node, n);
}


void rb_erase(struct rb_node *rb_node, struct rb_root *rb_root)
{
	lib_rbRemove(&rb_root->t, &rb_node->n);
}


void rb_insert_color(struct rb_node *rb_node, struct rb_root *rb_root)
{
	rb_node->n.color = RB_RED;
	lib_rbInsertBalance(&rb_root->t, &rb_node->n);
}


void rb_replace_node(struct rb_node *victim, struct rb_node *new, struct rb_root *root)
{
	rbnode_t *old = &victim->n;
	rbnode_t *repl = &new->n;

	*repl = *old;

	if (old->left != NULL) {
		old->left->parent = repl;
	}

	if (old->right != NULL) {
		old->right->parent = repl;
	}

	if (old->parent == NULL) {
		root->t.root = repl;
	}
	else if (old->parent->left == old) {
		old->parent->left = repl;
	}
	else {
		old->parent->right = repl;
	}
}


static rbnode_t *rb_postorderFirst(rbnode_t *node)
{
	while ((node->left != NULL) || (node->right != NULL)) {
		node = (node->left != NULL) ? node->left : node->right;
	}

	return node;
}


struct rb_node *rb_next_postorder(const struct rb_node *node)
{
	rbnode_t *parent;

	if (node == NULL) {
		return NULL;
	}

	parent = node->n.parent;
	if (parent == NULL) {
		return NULL;
	}

	/* Both subtrees of parent have to be visited before the parent itself */
	if ((parent->left == &node->n) && (parent->right != NULL)) {
		return container_of(rb_postorderFirst(parent->right), struct rb_node, n);
	}

	return container_of(parent, struct rb_node, n);
}


struct rb_node *rb_first_postorder(const struct rb_root *root)
{
	if (root->t.root == NULL) {
		return NULL;
	}

	return container_of(rb_postorderFirst(root->t.root), struct rb_node, n);
}
