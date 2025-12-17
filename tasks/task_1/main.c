#include <stdio.h>
#include <stdlib.h>
#include "utils_2.h"
#include "convert.h"

int main() {
    char *string = NULL;
    char *string2 = NULL;
    char *res_string = NULL;
    u_status_t status;
    
    fprintf(stdout, "Input number: ");
    status = read_string(stdin, &string);
    if (status != U_OK) { 
        fprintf(stderr, "ERROR at read_string: "); 
        u_status_print(stderr, status, u_status_to_string);
        return 13; 
    }

    long long value = 0;
    status = parse_signed_ll(string, &value, LLONG_MIN, LLONG_MAX);
    if (status != U_OK) { 
        fprintf(stderr, "ERROR at parse_signed_ll: "); 
        u_status_print(stderr, status, u_status_to_string);
        free(string);
        return 14; 
    }

    free(string);

    fprintf(stdout, "Input base: ");
    status = read_string(stdin, &string2);
    if (status != U_OK) { 
        fprintf(stderr, "ERROR at read_string: "); 
        u_status_print(stderr, status, u_status_to_string);
        free(string2);
        return 15;
    }

    unsigned short base = 0;
    status = parse_unsigned_ll(string2, (unsigned long long*)&base, 2, 32);
    if (status != U_OK) { 
        fprintf(stderr, "ERROR at parse_unsigned_ll: "); 
        u_status_print(stderr, status, u_status_to_string);
        free(string2);
        return 16; 
    }

    free(string2);

    if (!base_allowed(base)) { 
        fprintf(stderr, "ERROR: wrong base\n"); 
        return -1; 
    }

    status = convert(base, value, &res_string);
    if (status != U_OK) { 
        fprintf(stderr, "ERROR at convert: "); 
        u_status_print(stderr, status, u_status_to_string);
        return 17; 
    }

    fprintf(stdout, "Result: %s\n", res_string);

    if (res_string != NULL) {
        free(res_string);
        res_string = NULL;
    }
}