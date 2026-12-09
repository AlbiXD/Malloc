#include "malloc.h"
#include <stdlib.h>
#include <unistd.h>
static struct heap_info main_heap = {NULL};
void* heap_top;

void* init_heap(struct heap_info *heap, uint64_t size){
	struct meta_data *meta = NULL;

	heap->ptr = mmap(NULL, 4096,
			PROT_READ | PROT_WRITE,
			MAP_PRIVATE | MAP_ANONYMOUS,
			-1, 0);

	meta = (struct meta_data *) heap->ptr;
	*meta = (struct meta_data) {0, size+sizeof(struct meta_data)};


	struct meta_data *next_available_chunk = (struct meta_data *) ((char *) meta + meta->size);

	next_available_chunk->size = 0x1;
	heap_top = (void *)next_available_chunk;
	return  ((void *) (uint8_t *) meta + sizeof(struct meta_data));

}



void* add_chunk(struct heap_info *heap, uint64_t size){
	struct meta_data *chunk	= (struct meta_data *) heap_top;
	chunk->size = (size + sizeof(struct meta_data) << 3) | chunk->size;

	struct meta_data *next_chunk = ((struct meta_data *) (uint8_t  *) chunk +  (chunk->size >> 3));
	
	next_chunk->size = 0x1;

	heap_top = (void *) next_chunk;

	return (void * ) ((uint8_t *) chunk + sizeof(struct meta_data));
}
void* my_malloc(uint64_t size){
	if(size <= 0) return 0;
	//Initialize Heap
	if(main_heap.ptr == NULL) return init_heap(&main_heap, size);

	return add_chunk(&main_heap, size);

}

void free( void* ptr){		
	return;
}
