#include "convert.h"
#include <stdlib.h>

bool base_allowed(unsigned short base) {
    switch (base) {
        case 2:
        case 4:
        case 8:
        case 16:
        case 32:
            return true;
    }
    return false;
}

static char convert_to_char(unsigned short num) {
    switch (num) {
        case 0: return '0';
        case 1: return '1';
        case 2: return '2';
        case 3: return '3';
        case 4: return '4';
        case 5: return '5';
        case 6: return '6';
        case 7: return '7';
        case 8: return '8';
        case 9: return '9';
        case 10: return 'A';
        case 11: return 'B';
        case 12: return 'C';
        case 13: return 'D';
        case 14: return 'E';
        case 15: return 'F';
        case 16: return 'G';
        case 17: return 'H';
        case 18: return 'I';
        case 19: return 'J';
        case 20: return 'K';
        case 21: return 'L';
        case 22: return 'M';
        case 23: return 'N';
        case 24: return 'O';
        case 25: return 'P';
        case 26: return 'Q';
        case 27: return 'R';
        case 28: return 'S';
        case 29: return 'T';
        case 30: return 'U';
        case 31: return 'V';
        case 32: return 'W';
    }
    return '@';
}

static size_t base_cut(size_t base) {
    switch (base) {
        case 2: return 0x1;
        case 4: return 0x3;
        case 8: return 0x7;
        case 16: return 0xF;
        case 32: return 0x1F;
    }
    return 0x0;
}

static size_t get_mv(size_t base) {
    switch (base) {
        case 2: return 1;
        case 4: return 2;
        case 8: return 3;
        case 16: return 4;
        case 32: return 5;
    }
    return 0x0;
}

static size_t increment(size_t *vl) {
    size_t a = *vl;
    size_t mv = 1ULL;
    while (a & mv) {
        a ^= mv;
        mv <<= 1;
    }
    a |= mv;
    *vl = a;
    return *vl;
}

static size_t decrement(size_t *vl) {
    size_t a = *vl;
    size_t mv = 1ULL;
    while (!(a & mv)) {
        a |= mv;
        mv <<= 1;
    }
    a ^= mv;
    *vl = a;
    return *vl;
}

u_status_t convert(unsigned short base, long long input, char **output) {
    size_t capacity = 16;
    size_t size = 0;

    char *string = calloc(capacity, sizeof(char));
    if (string == NULL) return U_MEMORY_ALLOCATE_ERROR;

    if (!input) {
        string[0] = '0';
        *output = string;
        return U_OK;
    }

    size_t cut = base_cut(base);
    size_t default_mv = get_mv(base);

    unsigned char is_negative = 0;
    size_t uinput;
    if (input < 0) {
        is_negative = 1;
        uinput = (size_t)(~input);
        increment(&uinput);
    } else {
        uinput = (size_t)input;
    }

    while (uinput) {
        if (size == capacity) {
            size_t new_capacity = capacity;
            increment(&new_capacity);
            new_capacity = new_capacity << 1;
            char *tmp = (char*)realloc(string, new_capacity * sizeof(char));
            if (tmp == NULL) {
                free(string);
                return U_MEMORY_REALLOCATE_ERROR;
            }
            string = tmp;
            capacity = new_capacity;
        }
        string[size] = convert_to_char(uinput & cut);
        uinput = uinput >> default_mv;
        increment(&size);
    }

    if (is_negative) {
        if (size == capacity) {
            size_t new_capacity = capacity;
            increment(&new_capacity);
            new_capacity = new_capacity << 1;
            char *tmp = (char*)realloc(string, new_capacity * sizeof(char));
            if (tmp == NULL) {
                free(string);
                return U_MEMORY_REALLOCATE_ERROR;
            }
            string = tmp;
            capacity = new_capacity;
        }
        string[size] = '-';
        increment(&size);
    }

    size_t l = 0;
    size_t r = size;
    decrement(&r);
    for (; l < r; increment(&l), decrement(&r)) {
        char tmp = string[l];
        string[l] = string[r];
        string[r] = tmp;
    }

    *output = string;
    return U_OK;
}
