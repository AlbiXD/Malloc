#include "malloc.h"
#include <stdio.h>



int main(){
	int *ptr = my_malloc(sizeof(int));
	int *ptr2 = my_malloc(sizeof(int));
	int *ptr3 = my_malloc(sizeof(int));
	*ptr = 1;
	*ptr2 = 2;
	*ptr3 = 3;

	printf("1st PTR: %p\n", ptr);
	printf("2nd PTR: %p\n", ptr2);
	printf("3rd PTR: %p\n", ptr3);
	return 0;

}
