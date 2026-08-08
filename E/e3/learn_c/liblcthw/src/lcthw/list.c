#include <lcthw/dbg.h>
#include <lcthw/list.h>
#include <string.h>

int List_is_valid(List *list) {
  if (!list) {
    return 0;
  }
  if (list->count < 0) {
    return 0;
  }
  if (list->count > 0 && !list->first) {
    return 0;
  }
  return 1;
}
List *List_create() { return calloc(1, sizeof(List)); }

void List_destroy(List *list) {
  check(List_is_valid(list), "List is invalid.");
  LIST_FOREACH(list, first, next, cur) {
    if (cur->prev) {
      free(cur->prev);
    }
  }

  free(list->last);
  free(list);
error:
  return;
}

void List_clear(List *list) {
  check(List_is_valid(list), "List is invalid.");
  LIST_FOREACH(list, first, next, cur) { free(cur->value); }
error:
  return;
}

void List_clear_destroy(List *list) {
  check(List_is_valid(list), "List is invalid.");
  LIST_FOREACH(list, first, next, cur) {
    free(cur->value);
    if (cur->prev) {
      free(cur->prev->value);
      free(cur->prev);
    }
  }
  free(list->last);
  free(list);
error:
  return;
}

void List_push(List *list, void *value) {
  check(List_is_valid(list), "List is invalid.");
  ListNode *node = calloc(1, sizeof(ListNode));
  check_mem(node);

  node->value = value;

  if (list->last == NULL) {
    list->first = node;
    list->last = node;
  } else {
    list->last->next = node;
    node->prev = list->last;
    list->last = node;
  }

  list->count++;

error:
  return;
}

void List_push_head(List *list, void *value) {
  check(List_is_valid(list), "List is invalid.");
  ListNode *node = calloc(1, sizeof(ListNode));
  check_mem(node);

  node->value = value;

  if (list->first == NULL) {
    list->first = node;
    list->last = node;
  } else {
    node->next = list->first;
    list->first->prev = node;
    list->first = node;
  }

  list->count++;

error:
  return;
}

void *List_pop(List *list) {
  check(List_is_valid(list), "List is invalid.");
  ListNode *node = list->last;
  return node != NULL ? List_remove(list, node) : NULL;
error:
  return NULL;
}

void List_unshift(List *list, void *value) {
  check(List_is_valid(list), "List is invalid.");
  ListNode *node = calloc(1, sizeof(ListNode));
  check_mem(node);

  node->value = value;

  if (list->first == NULL) {
    list->first = node;
    list->last = node;
  } else {
    node->next = list->first;
    list->first->prev = node;
    list->first = node;
  }

  list->count++;

error:
  return;
}

void *List_shift(List *list) {
  check(List_is_valid(list), "List is invalid.");
  ListNode *node = list->first;
  return node != NULL ? List_remove(list, node) : NULL;
error:
  return NULL;
}

void *List_remove(List *list, ListNode *node) {
  check(List_is_valid(list), "List is invalid.");
  void *result = NULL;

  check(list->first && list->last, "List is empty.");
  check(node, "node can't be NULL");

  if (node == list->first && node == list->last) {
    list->first = NULL;
    list->last = NULL;
  } else if (node == list->first) {
    list->first = node->next;
    check(list->first != NULL,
          "Invalid list, somehow got a first that is NULL.");
    list->first->prev = NULL;
  } else if (node == list->last) {
    list->last = node->prev;
    check(list->last != NULL, "Invalid list, somehow got a next that is NULL.");
    list->last->next = NULL;
  } else {
    ListNode *after = node->next;
    ListNode *before = node->prev;
    after->prev = before;
    before->next = after;
  }

  list->count--;
  result = node->value;
  free(node);

error:
  return result;
}

int List_equal(List *list1, List *list2) {
  check(List_is_valid(list1) && List_is_valid(list2), "List is invalid");
  ListNode *cur2 = list2->first;
  LIST_FOREACH(list1, first, next, cur1) {
    if (cur1->value != cur2->value) {
      return 0;
    }
    cur2 = cur2->next;
  }
  return 1;
error:
  return 0;
}

List *List_copy(List *list) {
  check(List_is_valid(list), "List is invalid.");
  List *res = List_create();
  LIST_FOREACH(list, first, next, cur) {
    if (cur) {
      List_push(res, cur->value);
    }
  }
  return res;
error:
  return NULL;
}

List *List_from_array(void **array, int max_len) {
  List *res = List_create();
  for (int i = 0; i < max_len; i++) {
    List_push(res, array[i]);
  }
  return res;
}

List *List_concat(List *list1, List *list2) {
  check(List_is_valid(list1) && List_is_valid(list2), "List is invalid.");
  List *res = List_create();
  {
    LIST_FOREACH(list1, first, next, cur1) { List_push(res, cur1->value); }
  }
  {
    LIST_FOREACH(list2, first, next, cur2) { List_push(res, cur2->value); }
  }
  return res;
error:
  return NULL;
}

ListNode **List_split(List *list) {
  check(List_is_valid(list), "List is invalid.");
  ListNode **res = calloc(2, sizeof(List *));
  ListNode *head = list->first;
  ListNode *tail = list->last;
  int is_move_head = 1;
  for (; head->next != tail;) {
    if (is_move_head) {
      head = head->next;
    } else {
      tail = tail->prev;
    }
    is_move_head = !is_move_head;
  }
  res[0] = head;
  res[1] = tail;
  head->next = NULL;
  tail->prev = NULL;
  return res;
error:
  return NULL;
}

int List_len(List *list) {
  check(List_is_valid(list), "List is invalid.");
  int count = 0;
  LIST_FOREACH(list, first, next, cur) { count++; }
  return count;
error:
  return -1;
}

void List_push_node(List *list, ListNode *node) {
  if (list->last) {
    list->last->next = node;
    node->prev = list->last;
  } else {
    list->first = node;
    node->prev = NULL;
  }
  node->next = NULL;
  list->count++;
  list->last = node;
}

void List_print(List *list) {
  ListNode *cur = list->first;
  printf("[");
  while (cur) {
    printf("%s ", (char *)cur->value);
    cur = cur->next;
  }
  printf("]\n");
}