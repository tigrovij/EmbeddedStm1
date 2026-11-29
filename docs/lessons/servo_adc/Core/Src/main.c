#include "main.h"
#include "servo_adc_lab.h"

int main(void)
{
  ServoAdcLab_Init();

  while (1)
  {
    ServoAdcLab_Update();
  }
}
