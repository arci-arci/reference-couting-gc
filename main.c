#include "snekstack.h"
#include "snekobject.h"
#include <stdio.h>
#include <stdlib.h>
#include <mcheck.h>

void no_op(enum mcheck_status status) {}


int main(void) {
  // int is_enabled = mcheck(&no_op);
  // printf("checking_enabled=%d\n", is_enabled);

  snek_object_t *obj = new_snek_integer(10);


  return 0;
}
