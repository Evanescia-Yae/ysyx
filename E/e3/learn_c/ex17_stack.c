#include <stdio.h>
#include <stdlib.h>

struct Node {
  int item;
  struct Node *prev;
};

typedef struct Stack {
  struct Node *top;
} Stack;

Stack *New() {
  Stack *res = malloc(sizeof(Stack));
  if (res) {
    res->top = NULL;
  } else {
    printf("Memory error.\n");
    exit(1);
  }
  return res;
}

void Push(Stack *target, int item) {
  struct Node *new_node = malloc(sizeof(struct Node));
  *new_node = (struct Node){.item = item, .prev = target->top};
  target->top = new_node;
}

int Pop(Stack *target, int *out) {
  struct Node *top = target->top;
  if (!top) {
    return 1;
  }
  *out = top->item;
  target->top = target->top->prev;
  free(top);
  return 0;
}

void Delete(Stack *target) {
  struct Node *top = target->top;
  while (top) {
    struct Node *out = top;
    top = top->prev;
    free(out);
  }
  free(target);
}

void Print(Stack *target) {
  struct Node *top = target->top;
  while (top) {
    printf("%d\n", top->item);
    top = top->prev;
  }
}

int main() {

}
