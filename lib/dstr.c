#ifndef DSTR_C_
#define DSTR_C_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct DStr {
    char* value;
    size_t capacity;
    size_t length;
} dstr_t;

dstr_t* dstr_new(size_t capacity) {
    dstr_t* result = (dstr_t*)malloc(sizeof(dstr_t));

    size_t actual_cap = capacity + 1;
    char* value = (char*)malloc(sizeof(char) * actual_cap);
    if (value == NULL) {
        return NULL;
    }
    value[0] = '\0';

    result->value = value;
    result->capacity = actual_cap;
    result->length = 0;
    return result;
}

void dstr_destroy(dstr_t* ds) {
    if (ds) {
        free(ds->value);
        free(ds);
    }
}

int dstr_at(dstr_t* ds, size_t i) {
    if (i >= ds->length) {
        return -1;
    }

    return ds->value[i];
}

bool dstr_set(dstr_t* ds, size_t i, char c) {
    if (i >= ds->length) {
        return false;
    }

    ds->value[i] = c;

    return true;
}

bool dstr_append(dstr_t* ds, const char* str) {
    if (!ds || !ds->value || !str) {
        return false;
    }

    size_t str_len = strlen(str);

    if (str_len > SIZE_MAX - ds->length - 1) {
        return false;
    }

    size_t required_len = str_len + ds->length + 1;

    if (required_len > ds->capacity) {
        // x1.5 instead of x2 (wihtout using floating point num)
        size_t new_cap = ds->capacity + (ds->capacity / 2);  
        if (new_cap < required_len || ds->capacity > SIZE_MAX / 2) {
            new_cap = required_len;
        }

        char* new_value = (char*)realloc(ds->value, new_cap);
        if (!new_value) {
            return false;
        }

        ds->value = new_value;
        ds->capacity = new_cap;
    }

    memcpy(ds->value + ds->length, str, str_len + 1);
    ds->length += str_len;
    return true;
}

const char* dstr_get_string(dstr_t* ds) {
    return ds ? ds->value : NULL;
}

size_t dstr_length(dstr_t* ds) {
    return ds->length;
}

#endif /* ifndef DSTR_C_ */
