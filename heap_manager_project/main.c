#include "heap.h"
#include <stdio.h>
static unsigned char region[65536];
int main(){heap_init(region,sizeof(region));int *a=heap_alloc(100*sizeof(int));char*b=heap_alloc(256);heap_free(a);double*c=heap_alloc(50*sizeof(double));heap_free(b);heap_free(c);puts("OK");return 0;}
