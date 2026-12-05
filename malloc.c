#include "malloc.h"
#include <stdlib.h>
#include <unistd.h>
static struct heap HEAP = {0, 0};

//void *next_slot(void* hptr){

//}


void* init_heap(struct heap *HEAP, uint64_t size){

	HEAP->ptr = mmap(NULL, 4096,
			PROT_READ | PROT_WRITE,
			MAP_PRIVATE | MAP_ANONYMOUS,
			-1, 0);

	struct meta_data *mptr = (struct meta_data *) HEAP->ptr;
	*mptr = (struct meta_data) {size, 0, (struct meta_data *) ((char *) HEAP->ptr + size + sizeof(struct meta_data))};
	(mptr->next)->is_free = 1;
	mptr->next->next = NULL;
	return (void*) ((char *) HEAP->ptr  + sizeof(struct meta_data));
}


void* add_chunk(struct heap *hptr, uint64_t size){
	struct meta_data *mptr = (struct meta_data *) hptr->ptr;

	while(mptr){
		if(mptr->is_free){
			mptr->size = size;
			mptr->next =  (struct meta_data *) ((uint8_t *)mptr + sizeof(struct meta_data) + size);
			mptr->is_free = 0;
			mptr->next->is_free = 1;
			mptr->next->next = NULL;
			return (uint8_t *) mptr + sizeof(struct meta_data);
		}
		mptr = mptr->next;
		
	}
	return 0;
}

void* malloc(uint64_t size){
	if(size <= 0) return 0;

	//Initialize Heap
	if(HEAP.ptr == NULL) return init_heap(&HEAP, size);

	return add_chunk(&HEAP, size);

}

void free( void* ptr){
	return;
}
