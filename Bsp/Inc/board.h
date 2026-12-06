#ifndef SAFE_BOARD_H
#define SAFE_BOARD_H

#include "main.h"

/* CubeMX keeps all seven segment cathodes on GPIOB. */
#define BOARD_SEGMENT_PORT GPIOB
#define BOARD_SEGMENT_PINS (SEG_A_Pin | SEG_B_Pin | SEG_C_Pin | SEG_D_Pin | \
                            SEG_E_Pin | SEG_F_Pin | SEG_G_Pin)

#define BOARD_DIGIT_PORT GPIOA
#define BOARD_DIGIT_PINS (DIGIT_1_Pin | DIGIT_2_Pin | DIGIT_3_Pin)

/* Actual breadboard order, left to right. CubeMX labels name the keys. */
#define BOARD_DIGIT_LEFT_PIN DIGIT_3_Pin
#define BOARD_DIGIT_MIDDLE_PIN DIGIT_2_Pin
#define BOARD_DIGIT_RIGHT_PIN DIGIT_1_Pin

#define BOARD_ENCODER_A_PORT ENC_A_GPIO_Port
#define BOARD_ENCODER_A_PIN ENC_A_Pin
#define BOARD_ENCODER_B_PORT ENC_B_GPIO_Port
#define BOARD_ENCODER_B_PIN ENC_B_Pin
#define BOARD_ENCODER_BUTTON_PORT ENC_BUTTON_GPIO_Port
#define BOARD_ENCODER_BUTTON_PIN ENC_BUTTON_Pin

#endif
