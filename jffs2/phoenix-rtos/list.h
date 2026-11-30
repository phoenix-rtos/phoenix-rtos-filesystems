/*
 * Phoenix-RTOS
 *
 * jffs2/list.h
 *
 * Linux-compatible struct list_head API built on top of libphoenix
 * circular list primitives (sys/list.h).
 *
 * Copyright 2026 Phoenix Systems
 * Author: Adam Greloch
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef _OS_PHOENIX_LIST_H_
#define _OS_PHOENIX_LIST_H_

#include <stddef.h>
#include <sys/list.h>


struct list_head {
	struct list_head *next;
	struct list_head *prev;
};


/* clang-format off */
#define LIST_HEAD_INIT(name) { &(name), &(name) }
#define LIST_HEAD(name)      struct list_head name = LIST_HEAD_INIT(name)
/* clang-format on */


/* Insert entry into the ring right before pos */
static inline void _list_insertBefore(struct list_head *entry, struct list_head *pos)
{
	void *ring = pos;
	lib_listAdd(&ring, entry, offsetof(struct list_head, next), offsetof(struct list_head, prev));
}


/* Unlink entry from its ring, entry's pointers are cleared */
static inline void _list_unlink(struct list_head *entry)
{
	void *ring = entry;
	lib_listRemove(&ring, entry, offsetof(struct list_head, next), offsetof(struct list_head, prev));
}


static inline void INIT_LIST_HEAD(struct list_head *list)
{
	list->next = list;
	list->prev = list;
}


static inline int list_empty(const struct list_head *head)
{
	return (head->next == head) ? 1 : 0;
}


/* Insert entry right after head (stack order) */
static inline void list_add(struct list_head *entry, struct list_head *head)
{
	_list_insertBefore(entry, head->next);
}


/* Insert entry right before head (queue order) */
static inline void list_add_tail(struct list_head *entry, struct list_head *head)
{
	_list_insertBefore(entry, head);
}


/* Remove entry from list, entry is left in an undefined (NULL-linked) state */
static inline void list_del(struct list_head *entry)
{
	_list_unlink(entry);
}


/* Remove entry from list and reinitialize it as an empty list */
static inline void list_del_init(struct list_head *entry)
{
	_list_unlink(entry);
	INIT_LIST_HEAD(entry);
}


static inline void list_move(struct list_head *entry, struct list_head *head)
{
	_list_unlink(entry);
	list_add(entry, head);
}


static inline void list_move_tail(struct list_head *entry, struct list_head *head)
{
	_list_unlink(entry);
	list_add_tail(entry, head);
}


#define list_entry(ptr, type, member)        container_of(ptr, type, member)
#define list_first_entry(head, type, member) list_entry((head)->next, type, member)
#define list_last_entry(head, type, member)  list_entry((head)->prev, type, member)
#define list_next_entry(pos, member)         list_entry((pos)->member.next, typeof(*(pos)), member)


#define list_for_each(pos, head) \
	for ((pos) = (head)->next; (pos) != (head); (pos) = (pos)->next)


#define list_for_each_safe(pos, n, head) \
	for ((pos) = (head)->next, (n) = (pos)->next; (pos) != (head); (pos) = (n), (n) = (pos)->next)


#define list_for_each_entry(pos, head, member) \
	for ((pos) = list_first_entry(head, typeof(*(pos)), member); \
			&(pos)->member != (head); \
			(pos) = list_next_entry(pos, member))


#define list_for_each_entry_safe(pos, n, head, member) \
	for ((pos) = list_first_entry(head, typeof(*(pos)), member), (n) = list_next_entry(pos, member); \
			&(pos)->member != (head); \
			(pos) = (n), (n) = list_next_entry(n, member))


#endif /* _OS_PHOENIX_LIST_H_ */
