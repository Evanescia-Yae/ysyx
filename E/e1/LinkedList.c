#include <stdio.h>
#include <stdlib.h>

typedef struct LinkedList {
    int value;
    struct LinkedList* next;
} LinkedList;

LinkedList* New();
LinkedList* FromArray(int*, int);
void Delete(LinkedList*);
void AddLast(LinkedList*, int);
int Contains(LinkedList*, int);
int Get(LinkedList*, int);
void Remove(LinkedList*, int);

LinkedList* New() {
    LinkedList* res = (LinkedList*) calloc(sizeof(LinkedList), 1);
    while (!res) {
        res = (LinkedList*) calloc(sizeof(LinkedList), 1);
    }
    return res;
}

LinkedList* FromArray(int* array, int len) {
    LinkedList* sentinel = New();
    LinkedList* current = sentinel;
    for (int i = 0; i < len; i++) {
        current->next = New();
        current = current->next;
        current->value = array[i];
    }
    return sentinel;
}

void Delete(LinkedList* target) {
    if (target->next) {
        Delete(target->next);
    }
    free(target);
}

void AddLast(LinkedList* target, int value) {
    LinkedList* newItem = New();
    newItem->value = value;
    while (target->next) {
        target = target->next;
    }
    target->next = newItem;
}

int Contains(LinkedList* target, int value) {
    LinkedList* current = target->next;
    while (target->next && target->value != value) {
        target = target->next;
    }
    return target->value == value;
}

int Get(LinkedList* target, int index) {
    int count = 0;
    while (target->next && count <= index) {
        target = target->next;
        count++;
    }
    return target->value;
}

void Remove(LinkedList* target, int index) {
    int count = 0;
    while (target->next && count <= index - 1) {
        target = target->next;
        count++;
    }
    LinkedList* removee = target->next;
    target->next = target->next->next;
    free(removee);
}

void Print(LinkedList* target) {
    printf("List: ");
    target = target->next;
    while (target) {
        printf("%d ", target->value);
        target = target->next;
    }
    printf("\n");
}

void test1() {
    int test1_source[4] = {1, 2, 3, 4};
    LinkedList* test1 = FromArray(test1_source, 4);
    Print(test1);

    AddLast(test1, 5);
    printf("addlast %d\n", 5);
    AddLast(test1, 6);
    printf("addlast %d\n", 6);
    Print(test1);

    Remove(test1, 0);
    printf("remove at index %d\n", 0);
    Remove(test1, 3);
    printf("remove at index %d\n", 3);
    Print(test1);

    AddLast(test1, 7);
    printf("addlast %d\n", 7);
    Print(test1);

    Remove(test1, 4);
    printf("remove at index %d\n", 4);
    Print(test1);

    printf("test1 contains %d: %s\n" , 5, Contains(test1, 5) ? "true" : "false");
    printf("test1 contains %d: %s\n" , 6, Contains(test1, 6) ? "true" : "false");
    printf("test1 at index 0: %d\n", Get(test1, 0));
    printf("test1 at index 3: %d\n", Get(test1, 3));
}

int main() {
    test1();
    return 0;
}