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

#include <stdlib.h>
#include "../phoenix-rtos.h"
#include "slab.h"


struct kmem_cache *kmem_cache_create(const char *name, size_t size, size_t align, slab_flags_t flags, void (*ctor)(void *))
{
	struct kmem_cache *cache = malloc(sizeof(struct kmem_cache));

	(void)name;
	(void)flags;

	if (cache == NULL) {
		return NULL;
	}

	if (align > 1) {
		size = ((size + align - 1) / align) * align;
	}

	cache->size = size;
	cache->ctor = ctor;

	return cache;
}


void kmem_cache_destroy(struct kmem_cache *cache)
{
	free(cache);
}


void kmem_cache_free(struct kmem_cache *cache, void *obj)
{
	(void)cache;

	free(obj);
}


void *kmem_cache_alloc(struct kmem_cache *cache, gfp_t flags)
{
	void *obj = malloc(cache->size);

	(void)flags;

	if (obj == NULL) {
		return NULL;
	}

	memset(obj, 0, cache->size);

	if (cache->ctor != NULL) {
		cache->ctor(obj);
	}

	return obj;
}
