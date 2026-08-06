#include <lcthw/dbg.h>
#include <lcthw/list.h>
#include <lcthw/list_algos.h>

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
    return res;
  }

  ListNode **splitted = List_split(list);
  List left = {.count = (list->count + 1) / 2,
               .first = list->first,
               .last = splitted[0]};
  List right = {
      .count = list->count / 2, .first = splitted[1], .last = list->last};

  List *left_sorted = List_merge_sort(&left, func);
  List *right_sorted = List_merge_sort(&right, func);

  ListNode *cur1 = left_sorted->first;
  ListNode *cur2 = right_sorted->first;
  for (; cur1 || cur2;) {
    if (cur1 && cur2) {
      void *value1 = cur1->value;
      void *value2 = cur2->value;
      if (func(value1, value2) > 0) {
        List_push(res, value2);
        cur2 = cur2->next;
      } else {
        List_push(res, value1);
        cur1 = cur1->next;
      }
      continue;
    }
    if (cur1) {
      List_push(res, cur1->value);
      cur1 = cur1->next;
    }
    if (cur2) {
      List_push(res, cur2->value);
      cur2 = cur2->next;
    }
  }
  List_destroy(left_sorted);
  List_destroy(right_sorted);
  free(splitted);
  return res;
error:
  return NULL;
}