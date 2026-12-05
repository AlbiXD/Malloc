#ifndef MALLOC_H 
#define MALLOC_H
#include <stdint.h>
#include <sys/mman.h>

struct meta_data{
	uint64_t size;
	uint8_t is_free;
	struct meta_data *next;
};

struct heap{
	uint64_t bytes_allocated;
	void* ptr;
};


void *malloc(uint64_t bytes);
void free(void *ptr);
#endif
