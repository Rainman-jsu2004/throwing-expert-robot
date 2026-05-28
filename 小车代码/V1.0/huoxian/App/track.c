/*
 *  Nanjing JIYU Technology Co.,Ltd All rights reserved.
 *  Copyright (C) 2024
 *  ==============================================================
 *
 *  motor.c
 *    巡线路口判断
 *  @author ZW
 *  --------------------------------------------------------------
 *
 */
#include "track.h"

float sum;

/* 该函数根据当前灰度传感器数组中的值检测交叉口或转弯情况。*/
unsigned char cross_detect(int16_t gray[], unsigned char cross)
{

    // 根据检测类型进行不同的判断
    switch (cross) {
        case cross_right:
            if (gray[6] == 0 ) return 1;
            break;
        case cross_left:
            if (gray[0] == 0  ) return 1;
            break;
        case cross_left_or_right:
            if (gray[0] == 0 || gray[6] == 0) return 1;
            break;
    }
    return 0;
}
