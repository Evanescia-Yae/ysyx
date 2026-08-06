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

List *List_merge_sort(List *list, List_compare func) {
  check(List_is_valid(list) && func != NULL, "Invalid argument.");
  List *res = List_create();

  ListNode *start = list->first;
  ListNode *end = list->last;
  if (start == end) {
    List_push_node(res, start);
    return res;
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

  List *left_sorted = List_merge_sort(left, func);
  List *right_sorted = List_merge_sort(right, func);

  ListNode *cur1 = left_sorted->first;
  ListNode *cur2 = right_sorted->first;
  ListNode *next1 = cur1;
  ListNode *next2 = cur2;
  for (; cur1 || cur2; cur1 = next1, cur2 = next2) {
    if (cur1 && cur2) {
      void *value1 = cur1->value;
      void *value2 = cur2->value;
      if (func(value1, value2) > 0) {
        next2 = cur2->next;
        List_push_node(res, cur2);
      } else {
        next1 = cur1->next;
        List_push_node(res, cur1);
      }
      continue;
    }
    if (cur1) {
      next1 = cur1->next;
      List_push_node(res, cur1);
    }
    if (cur2) {
      next2 = cur2->next;
      List_push_node(res, cur2);
    }
  }
  free(left);
  free(right);
  free(left_sorted);
  free(right_sorted);
  free(splitted);
  return res;
error:
  return NULL;
}