#include "snekstack.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>


stack_t *stack_new(size_t capacity) {
  stack_t *stack = (stack_t*)malloc(sizeof(stack_t));

  if (stack == NULL) {
    return NULL;
  }
  
  stack->count = 0;
  stack->capacity = capacity;
  stack->data = (void**)malloc(capacity * sizeof(void *));

  if (stack->data == NULL) {
    free(stack);
    stack = NULL;

    return NULL;
  }

  return stack;
}

void stack_push(stack_t *stack, void *obj) {
  if (stack->count == stack->capacity) {
    stack->capacity *= 2;
    void **new_data = realloc(stack->data, stack->capacity * sizeof(void*));

    if (new_data == NULL) {
      stack->capacity /= 2;
      return;
    }

    stack->data = new_data;
  }

  stack->data[stack->count] = obj;
  stack->count += 1;
}

void *stack_pop(stack_t *stack) {
  if (stack->capacity == 0 || stack->count == 0) {
    return NULL;
  }

  stack->count -= 1;
  void *item = stack->data[stack->count];

  return item;
}

void stack_free(stack_t *stack) {
  if (stack == NULL) {
    return;
  }

  if (stack->data != NULL) {
    free(stack->data);
    stack->count = 0;
  }
  
  free(stack);
}