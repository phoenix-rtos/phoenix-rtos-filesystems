/*
 * Phoenix-RTOS
 *
 * Operating system kernel
 *
 * Jffs2 FileSystem - object cache interface backed by malloc().
 *
 * Copyright 2018, 2026 Phoenix Systems
 * Author: Kamil Amanowicz, Adam Greloch
 *
 * This file is part of Phoenix-RTOS.
 *
 * %LICENSE%
 */


#ifndef _OS_PHOENIX_SLAB_H_
#define _OS_PHOENIX_SLAB_H_


#define SLAB_HWCACHE_ALIGN   ((slab_flags_t)(1U << 0))
#define SLAB_ACCOUNT         ((slab_flags_t)0)
#define SLAB_MEM_SPREAD      ((slab_flags_t)0)
#define SLAB_RECLAIM_ACCOUNT ((slab_flags_t)0)


struct kmem_cache {
	size_t size;
	void (*ctor)(void *);
};


extern struct kmem_cache *kmem_cache_create(const char *name, size_t size, size_t align, slab_flags_t flags, void (*ctor)(void *));


extern void kmem_cache_destroy(struct kmem_cache *cache);


extern void kmem_cache_free(struct kmem_cache *cache, void *obj);


extern void *kmem_cache_alloc(struct kmem_cache *cache, gfp_t flags);


#endif /* _OS_PHOENIX_SLAB_H_ */
