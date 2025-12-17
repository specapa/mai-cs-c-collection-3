#ifndef CONVERT_H
#define CONVERT_H

#include "utils_2.h"
#include <stdbool.h>

bool base_allowed(unsigned short base);
u_status_t convert(unsigned short base, long long input, char **output);

#endif