#include "transporter.h"

#include "device.h"


void transporter_start(void)
{
  motor_transporter_pwm_set(300);
}



void transporter_stop(void)
{
  motor_transporter_pwm_set(0);
}




