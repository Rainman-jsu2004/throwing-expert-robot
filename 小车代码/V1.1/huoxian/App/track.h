#ifndef __TRACK_H__
#define __TRACK_H__

#include "main.h"

typedef enum {
    crossing = 0,
    cross_right,
    cross_left,
    cross_left_or_right,
    cross_none
} crossing_type;

unsigned char cross_detect(int16_t gray[], unsigned char cross);

#endif
