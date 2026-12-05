#include "malloc.h"
#include <stdio.h>



int main(){
	int *ptr = malloc(sizeof(int));
	int *ptr2 = malloc(sizeof(int));
	int *ptr3 = malloc(sizeof(int));

	*ptr = 1;
	*ptr = 2;
	*ptr = 3;

	printf("FIRST PTR: %p SECOND PTR: %p THIRD PTR: %p\n", ptr, ptr2, ptr3);
	return 0;

}
