#include <lcthw/dbg.h>
#include <lcthw/list.h>
#include <lcthw/list_algos.h>
#include <stdlib.h>

int List_bubble_sort(List *list, List_compare func) {
  check(List_is_valid(list) && func != NULL, "Invalid argument.");
  int len = list->count;
  ListNode *i;
  for (int m = 0; m < len - 1; m++) {
    i = list->first;
    for (int n = 0; n < len - 1; n++) {
      if (func(i->value, i->next->value) > 0) {
        ListNode *prev = i->prev;
        ListNode *next = i->next;
        if (!next->next) {
          list->last = i;
        } else {
          next->next->prev = i;
        }
        if (!prev) {
          list->first = next;
          next->prev = NULL;
        } else {
          prev->next = next;
          next->prev = prev;
        }
        i->next = next->next;
        i->prev = next;
        next->next = i;
        continue;
      }
      i = i->next;
    }
  }
  return 0;
error:
  return 1;
}

int List_merge_sort(List *list, List_compare func) {
  check(List_is_valid(list) && func != NULL, "Invalid argument.");

  ListNode *start = list->first;
  ListNode *end = list->last;
  if (start == end) {
    return 0;
  }

  ListNode **splitted = List_split(list);
  List *left = List_create();
  List *right = List_create();
  left->count = (list->count + 1) / 2;
  left->first = list->first;
  left->last = splitted[0];
  right->count = list->count / 2;
  right->first = splitted[1];
  right->last = list->last;

  List_merge_sort(left, func);
  List_merge_sort(right, func);

  list->first = NULL;
  list->last = NULL;
  list->count = 0;

  ListNode *cur1 = left->first;
  ListNode *cur2 = right->first;
  ListNode *next1 = cur1;
  ListNode *next2 = cur2;
  for (; cur1 || cur2; cur1 = next1, cur2 = next2) {
    if (cur1 && cur2) {
      void *value1 = cur1->value;
      void *value2 = cur2->value;
      if (func(value1, value2) > 0) {
        next2 = cur2->next;
        List_push_node(list, cur2);
      } else {
        next1 = cur1->next;
        List_push_node(list, cur1);
      }
      continue;
    }
    if (cur1) {
      next1 = cur1->next;
      List_push_node(list, cur1);
    }
    if (cur2) {
      next2 = cur2->next;
      List_push_node(list, cur2);
    }
  }
  free(left);
  free(right);
  free(splitted);
  return 0;
error:
  return 1;
}

int List_insert_sorted(List *list, void *value, List_compare func) {
  check(List_is_valid(list), "List is invalid.");
  ListNode *node = calloc(1, sizeof(ListNode));
  node->value = value;
  LIST_FOREACH(list, first, next, cur) {
    if (func(cur->value, value) < 0) {
      continue;
    }
    node->next = cur;
    if (!cur->prev) {
      list->first = node;
    } else {
      cur->prev->next = node;
    }
    cur->prev = node;
    list->count++;
    break;
  }
  return 0;
error:
  return 1;
}