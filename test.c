#include "snekstack.h"
#include "snekobject.h"
#include "munit.h"
#include <stdio.h>
#include <stdbool.h>



MunitTest create_test(char *name, MunitTestFunc fn) {
  return (MunitTest) {
    .name = name,
    .test = fn,
    .setup = NULL,
    .tear_down = NULL,
    .options = MUNIT_TEST_OPTION_NONE,
    .parameters = NULL,
  };
}

MunitTest munit_null_test = {NULL, NULL, NULL, NULL, MUNIT_TEST_OPTION_NONE, NULL};

MunitResult test_init_stack() {
  stack_t *stack = stack_new(3);

  munit_assert_ptr_not_null(stack);
  munit_assert_ptr_not_null(stack->data);
  munit_assert_ulong(stack->capacity, ==, 3);
  munit_assert_ulong(stack->count, ==, 0);

  stack_free(stack);
  stack->data = NULL;
  stack = NULL;

  return MUNIT_OK;
}

MunitResult test_stack_push() {
  stack_t *stack = stack_new(3);

  int one = 10;
  int two = 20;

  munit_assert_ptr_not_null(stack);
  munit_assert_ptr_not_null(stack->data);
  
  stack_push(stack, &one);
  stack_push(stack, &two);
  
  munit_assert_ulong(stack->capacity, ==, 3);
  munit_assert_ulong(stack->count, ==, 2);
  munit_assert_int(*((int *)(stack->data[0])), ==, one);
  munit_assert_int(*((int *)(stack->data[1])), ==, two);

  stack_free(stack);
  stack->data = NULL;
  stack = NULL;


  return MUNIT_OK;
}

MunitResult test_stack_push_and_resize() {
  stack_t *stack = stack_new(2);

  int one = 10;
  int two = 20;
  int three = 30;

  munit_assert_ptr_not_null(stack);
  munit_assert_ptr_not_null(stack->data);
  
  stack_push(stack, &one);
  stack_push(stack, &two);
  
  munit_assert_ulong(stack->capacity, ==, 2);
  munit_assert_ulong(stack->count, ==, 2);
  munit_assert_int(*((int *)(stack->data[0])), ==, one);
  munit_assert_int(*((int *)(stack->data[1])), ==, two);

  stack_push(stack, &three);
  munit_assert_ulong(stack->capacity, ==, 4);
  munit_assert_ulong(stack->count, ==, 3);
  munit_assert_int(*((int *)(stack->data[2])), ==, three);
  
  stack_free(stack);
  stack->data = NULL;
  stack = NULL;

  return MUNIT_OK;
}

MunitResult test_stack_pop() {
  stack_t *stack = stack_new(3);

  int one = 10;
  int two = 20;

  munit_assert_ptr_not_null(stack);
  munit_assert_ptr_not_null(stack->data);
  
  stack_push(stack, &one);
  stack_push(stack, &two);
  
  munit_assert_ulong(stack->capacity, ==, 3);
  munit_assert_ulong(stack->count, ==, 2);
  munit_assert_int(*((int *)(stack->data[0])), ==, one);
  munit_assert_int(*((int *)(stack->data[1])), ==, two);

  int *popped = (int *)stack_pop(stack);
  munit_assert_ulong(stack->count, ==, 1);
  munit_assert_int(*popped, ==, two);
  

  stack_free(stack);
  stack->data = NULL;
  stack = NULL;


  return MUNIT_OK;
}

MunitResult test_stack_free() {
  stack_t *stack = stack_new(3);

  int one = 10;
  int two = 20;
  int three = 30;

  munit_assert_ptr_not_null(stack);
  munit_assert_ptr_not_null(stack->data);
  
  stack_push(stack, &one);
  stack_push(stack, &two);
  stack_push(stack, &three);
  
  munit_assert_ulong(stack->capacity, ==, 3);
  munit_assert_ulong(stack->count, ==, 3);

  stack_free(stack);
  stack->data = NULL;
  stack = NULL;
  
  return MUNIT_OK;
}

MunitResult test_vector3_sum() {
  snek_object_t *x1 = new_snek_integer(42);
  snek_object_t *y1 = new_snek_string("Hello ");
  snek_object_t *z1 = new_snek_integer(69);

  snek_object_t *x2 = new_snek_integer(4);
  snek_object_t *y2 = new_snek_string("World!");
  snek_object_t *z2 = new_snek_float(6.0);


  snek_object_t *v1 = new_snek_vector3(x1, y1, z1);
  snek_object_t *v2 = new_snek_vector3(x2, y2, z2);
  snek_object_t *v = snek_add(v1, v2);

  munit_assert_ptr_not_null(v);
  munit_assert_int(v->kind, ==, VECTOR3);

  munit_assert_int(v->data.v_vector3.x->kind, ==, INTEGER);
  munit_assert_int(v->data.v_vector3.x->data.v_int, ==, 46);

  munit_assert_int(v->data.v_vector3.y->kind, ==, STRING);
  munit_assert_string_equal(v->data.v_vector3.y->data.v_string, "Hello World!");  
  munit_assert_ulong(snek_length(v->data.v_vector3.y), ==, 12);

  munit_assert_int(v->data.v_vector3.z->kind, ==, FLOAT);
  munit_assert_float(v->data.v_vector3.z->data.v_float, ==, 75.0);

  free(x1);
  free(y1->data.v_string);
  free(y1);
  free(z1);
  free(v1);
  
  free(x2);
  free(y2->data.v_string);
  free(z2);
  free(v2);
  
  free(v);

  return MUNIT_OK;
}

MunitResult test_array_sum() {
  snek_object_t *arr1 = new_snek_array(2);
  snek_object_t *obj = new_snek_integer(100);

  munit_assert_ptr_not_null(arr1);
  munit_assert(snek_array_set(arr1, 0, obj));
  munit_assert(snek_array_set(arr1, 1, obj));

  snek_object_t *arr2 = new_snek_array(1);
  munit_assert_ptr_not_null(arr2);
  munit_assert(snek_array_set(arr2, 0, obj));
  

  snek_object_t *arr = snek_add(arr1, arr2);
  munit_assert_ptr_not_null(arr);

  munit_assert_int(arr->kind, ==, ARRAY);
  munit_assert_int(arr->data.v_array.size, ==, 3);
  munit_assert_int(snek_array_get(arr, 0)->data.v_int, ==, 100);
  munit_assert_int(snek_array_get(arr, 1)->data.v_int, ==, 100);
  munit_assert_int(snek_array_get(arr, 2)->data.v_int, ==, 100);

  free(obj);
  
  free(arr1->data.v_array.elements);
  free(arr2->data.v_array.elements);
  free(arr1);
  free(arr2);

  free(arr->data.v_array.elements);
  free(arr);
}

MunitResult test_init_refcount() {
  snek_object_t *obj = new_snek_integer(10);
  munit_assert_int(obj->refcount, ==, 1);

  free(obj);

  return MUNIT_OK;
}

MunitResult test_increment_refcount() {
  snek_object_t *obj = new_snek_integer(10);
  munit_assert_int(obj->refcount, ==, 1);

  refcount_inc(obj);
  munit_assert_int(obj->refcount, ==, 2);

  free(obj);

  return MUNIT_OK;
}

MunitResult test_decrement_refcount() {
  snek_object_t *obj = new_snek_integer(10);
  munit_assert_int(obj->refcount, ==, 1);

  refcount_inc(obj);
  munit_assert_int(obj->refcount, ==, 2);

  refcount_dec(obj);
  munit_assert_int(obj->refcount, ==, 1);

  free(obj);

  return MUNIT_OK;
}

MunitResult test_free_string() {
  snek_object_t *obj = new_snek_string("Hello!");
  munit_assert_int(obj->refcount, ==, 1);

  refcount_inc(obj);
  munit_assert_int(obj->refcount, ==, 2);

  refcount_dec(obj);
  munit_assert_int(obj->refcount, ==, 1);
  munit_assert_string_equal(obj->data.v_string, "Hello!");
  
  refcount_dec(obj);

  return MUNIT_OK;
}

MunitResult test_free_vector3() {
  snek_object_t *string = new_snek_string("Hello!");
  snek_object_t *integer = new_snek_integer(10);
  snek_object_t *floating = new_snek_float(10.0);
  
  munit_assert_int(string->refcount, ==, 1);
  munit_assert_string_equal(string->data.v_string, "Hello!");
  munit_assert_int(integer->refcount, ==, 1);
  munit_assert_int(floating->refcount, ==, 1);

  snek_object_t *v = new_snek_vector3(
    string, integer, floating
  );

  munit_assert_int(v->refcount, ==, 1);
  munit_assert_int(string->refcount, ==, 2);
  munit_assert_int(integer->refcount, ==, 2);
  munit_assert_int(floating->refcount, ==, 2);

  refcount_dec(v);

  munit_assert_int(string->refcount, ==, 1);
  munit_assert_int(integer->refcount, ==, 1);
  munit_assert_int(floating->refcount, ==, 1);

  refcount_dec(string);
  refcount_dec(integer);
  refcount_dec(floating);

  return MUNIT_OK;
}

MunitResult test_free_array() {
  snek_object_t *arr = new_snek_array(2);
  snek_object_t *obj = new_snek_integer(100);

  munit_assert_ptr_not_null(arr);
  munit_assert_int(arr->refcount, ==, 1);
  munit_assert(snek_array_set(arr, 0, obj));
  munit_assert(snek_array_set(arr, 1, obj));
  munit_assert_int(obj->refcount, ==, 3);
  
  snek_object_t *obj2 = new_snek_integer(10);
  munit_assert(snek_array_set(arr, 1, obj2));
  munit_assert_int(obj->refcount, ==, 2);
  munit_assert_int(obj2->refcount, ==, 2);

  refcount_dec(arr);

  munit_assert_int(obj->refcount, ==, 1);
  munit_assert_int(obj2->refcount, ==, 1);

  refcount_dec(obj);
  refcount_dec(obj2);
  
  return MUNIT_OK;
}



int main(void) {

  MunitTest tests[] = {
    create_test("/test_init_stack", test_init_stack),
    create_test("/test_stack_push", test_stack_push),
    create_test("/test_stack_push_and_resize", test_stack_push_and_resize),
    create_test("/test_stack_pop",test_stack_pop),
    create_test("/test_stack_free", test_stack_free),
    create_test("/test_vector3_sum", test_vector3_sum),
    create_test("/test_array_sum", test_array_sum),
    
    create_test("/test_init_refcount", test_init_refcount),
    create_test("/test_increment_refcount", test_increment_refcount),
    create_test("/test_decrement_refcount", test_decrement_refcount),
    create_test("/test_free_string", test_free_string),
    create_test("/test_free_vector3", test_free_vector3),
    create_test("/test_free_array", test_free_array),
    munit_null_test
  };

  MunitSuite suite = {
      "/suite",
      tests,
      NULL,
      1,
      MUNIT_SUITE_OPTION_NONE
  };


  return munit_suite_main(&suite, NULL, 0, NULL);
}
