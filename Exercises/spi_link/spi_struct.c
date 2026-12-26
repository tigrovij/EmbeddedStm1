#include "spi_struct.h"

#include <stdint.h>
#include <stdlib.h>

typedef struct
{
    uint16_t random_value;
    uint32_t long_random;
    uint16_t sum;
    uint16_t sequence;
    uint16_t inverted_random;
} spi_reply_t;

_Static_assert(sizeof(spi_reply_t) == 16, "Both boards must use the same SPI reply layout");

void spi_struct_poll(SPI_HandleTypeDef *spi)
{
    uint8_t sequence;
    if (HAL_SPI_Receive(spi, &sequence, 1, 20) == HAL_OK)
    {
        static spi_reply_t reply;
        reply.random_value = (uint16_t)rand();
        reply.long_random = (uint32_t)rand();
        reply.sum = (uint16_t)(reply.random_value + sequence);
        reply.sequence = sequence;
        reply.inverted_random = (uint16_t)~reply.random_value;
        (void)HAL_SPI_Transmit(spi, (const uint8_t *)&reply, sizeof(reply), 50);
    }
}
