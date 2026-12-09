#ifndef MALLOC_H 
#define MALLOC_H
#include <stdint.h>
#include <sys/mman.h>

struct meta_data{
	uint64_t prev_size;
	uint64_t size;
};

struct heap_info{
	void* ptr;
};


void *my_malloc(uint64_t bytes);
void free(void *ptr);
#endif
