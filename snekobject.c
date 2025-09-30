#include "snekobject.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>


void refcount_dec(snek_object_t *obj) {
  if (obj == NULL) {
    return;
  }

  obj->refcount -= 1;

  if (obj->refcount == 0) {
    refcount_free(obj);
  }
}

void refcount_free(snek_object_t *obj) {
  switch (obj->kind) {
    case INTEGER:
        free(obj);
        break;
    case FLOAT:
        free(obj);
        break;
    case STRING:
        free(obj->data.v_string);
        free(obj);
        break;
    case VECTOR3: {
        refcount_dec(obj->data.v_vector3.x);
        refcount_dec(obj->data.v_vector3.y);
        refcount_dec(obj->data.v_vector3.z);
        free(obj);
        break;
    }
    case ARRAY: {
        for (size_t i = 0; i < obj->data.v_array.size; i++) {
            refcount_dec(snek_array_get(obj, i));
        }

        free(obj->data.v_array.elements);
        free(obj);
        break;
    }
  }
}


void refcount_inc(snek_object_t *obj) {
    if (obj == NULL) {
        return;
    }

    obj->refcount += 1;
}

snek_object_t *_new_snek_object() {
    snek_object_t *obj = calloc(1, sizeof(snek_object_t));

    if (obj == NULL) {
        return NULL;
    }

    obj->refcount = 1;
    return obj;
}

snek_object_t *new_snek_integer(int value) {
    snek_object_t *obj = _new_snek_object();
    if (obj == NULL) {
        return NULL;
    }

    obj->kind = INTEGER;
    obj->data.v_int = value;

    return obj;
}

snek_object_t *new_snek_float(float value) {
    snek_object_t *obj = _new_snek_object();
    if (obj == NULL) {
        return NULL;
    }

    obj->kind = FLOAT;
    obj->data.v_float = value;

    return obj;
}

snek_object_t *new_snek_string(char *value) {
    snek_object_t *obj = _new_snek_object();
    if (obj == NULL) {
        return NULL;
    }
    
    size_t len = strlen(value);
    char *dst = (char*)malloc(len + 1); 
    
    if (dst == NULL) {
        free(obj);

        return NULL;
    }
    
    strcpy(dst, value);
    obj->kind = STRING;
    obj->data.v_string = dst;

    return obj;
}

snek_object_t *new_snek_vector3(snek_object_t *x, snek_object_t *y, snek_object_t *z) {
    if (x == NULL || y == NULL || z == NULL){ 
        return NULL;
    }

    snek_object_t *obj = _new_snek_object();

    if (obj == NULL) {
        return NULL;
    }

    refcount_inc(x);
    refcount_inc(y);
    refcount_inc(z);
    snek_vector_t v3 = {.x = x, .y = y, .z = z};

    obj->kind = VECTOR3;
    obj->data.v_vector3 = v3;

    return obj;
}

snek_object_t *new_snek_array(size_t size) {
    snek_object_t *obj = _new_snek_object();
    if (obj == NULL) {
        return NULL;
    }

    snek_object_t **arr = calloc(size, sizeof(snek_object_t*));
     if (arr == NULL) {
        free(obj);
        return NULL;
    }


    snek_array_t snek_arr = {.size = size, .elements = arr};
    obj->kind = ARRAY;
    obj->data.v_array = snek_arr;

    return obj;
}

bool snek_array_set(snek_object_t *snek_obj, size_t index, snek_object_t *value) {
    if (snek_obj == NULL || value == NULL) {
        return false;
    }

    if (snek_obj->kind != ARRAY) {
        return false;
    }

    if (index >= snek_obj->data.v_array.size) {
        return false;
    }

    if (snek_obj->data.v_array.elements[index] != NULL) {
        refcount_dec(snek_obj->data.v_array.elements[index]);
    }

    refcount_inc(value);
    snek_obj->data.v_array.elements[index] = value;

    return true;
}

snek_object_t *snek_array_get(snek_object_t *snek_obj, size_t index) {
    if (snek_obj == NULL) {
        return NULL;
    }

    if (snek_obj->kind != ARRAY) {
        return NULL;
    }

    if (index >= snek_obj->data.v_array.size) {
        return NULL;
    }

    return snek_obj->data.v_array.elements[index];
}

int snek_length(snek_object_t *obj) {
    if (obj == NULL) {
        return -1;
    }

    switch (obj->kind) {
        case INTEGER:
            return 1;
        case FLOAT:
            return 1;
        case STRING:
            return strlen(obj->data.v_string);
        case VECTOR3:
            return 3;
        case ARRAY:
            return obj->data.v_array.size;
        default:
            return -1;
    }
}

snek_object_t *snek_add(snek_object_t *a, snek_object_t *b) {
  if (a == NULL || b == NULL) {
    return NULL;
  }

  if (a->kind == INTEGER) {
    if (b->kind == INTEGER) {
        int sum = a->data.v_int + b->data.v_int;
        return new_snek_integer(sum);
    }

    if (b->kind == FLOAT) {
        float sum = (float)a->data.v_int + b->data.v_float;
        return new_snek_float(sum);
    }

    return NULL;
  }

  if (a->kind == FLOAT) {
    if (b->kind == INTEGER) {
        float sum = a->data.v_float + (float)b->data.v_int;
        return new_snek_float(sum);
    }

    if (b->kind == FLOAT) {
        float sum = a->data.v_float + b->data.v_float;
        return new_snek_float(sum);
    }

    return NULL;
  }

  if (a->kind == STRING) {
    if (b->kind != STRING) {
        return NULL;
    }

    int new_len = snek_length(a) + snek_length(b) + 1;
    char *tmp_str = calloc(new_len, sizeof(char));
    strcat(tmp_str, a->data.v_string);
    strcat(tmp_str, b->data.v_string);

    snek_object_t *new_str = new_snek_string(tmp_str);
    free(tmp_str);
    tmp_str = NULL;

    return new_str;
  }

  if (a->kind == VECTOR3) {
    if (b->kind != VECTOR3) {
        return NULL;
    }

    snek_object_t *new_x = snek_add(a->data.v_vector3.x, b->data.v_vector3.x);
    snek_object_t *new_y = snek_add(a->data.v_vector3.y, b->data.v_vector3.y);
    snek_object_t *new_z = snek_add(a->data.v_vector3.z, b->data.v_vector3.z);
    
    snek_object_t *new_vec = new_snek_vector3(new_x, new_y, new_z);
    return new_vec;
  }

  if (a->kind == ARRAY) {
    if (b->kind != ARRAY) {
        return NULL;
    }

    size_t new_size = a->data.v_array.size + b->data.v_array.size;
    snek_object_t *new_snek_arr = new_snek_array(new_size);

    for (size_t i = 0; i < a->data.v_array.size; i++) {
        snek_object_t *element = snek_array_get(a, i);
        snek_array_set(new_snek_arr, i, element);
    }

    size_t last_idx = a->data.v_array.size;

    for (size_t i = 0; i < b->data.v_array.size; i++) {
        snek_object_t *element = snek_array_get(b, i);
        snek_array_set(new_snek_arr, last_idx + i, element);
    }

    return new_snek_arr;
  }

  return NULL;
}
