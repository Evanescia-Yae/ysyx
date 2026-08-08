#include <lcthw/list.h>

typedef int(*List_compare)(void *item1, void *item2);

int List_bubble_sort(List *list, List_compare func);
int List_merge_sort(List *list, List_compare func);
int List_insert_sorted(List *list, void *value, List_compare func);