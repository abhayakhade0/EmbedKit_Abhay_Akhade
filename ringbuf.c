
#include <stdio.h>
#include <stdint.h>

#define BUFFER_SIZE 8U

typedef struct
{
    uint8_t buffer[BUFFER_SIZE];
    uint8_t head;
    uint8_t tail;
    uint8_t count;
} RingBuffer;


/* Initialize the buffer */
void init_buffer(RingBuffer *rb)
{
    rb->head = 0;
    rb->tail = 0;
    rb->count = 0;
}


/* Check buffer is full */
uint8_t is_full(RingBuffer *rb)
{
    if (rb->count == BUFFER_SIZE)
        return 1;

    return 0;
}


/* Check buffer is empty */
uint8_t is_empty(RingBuffer *rb)
{
    if (rb->count == 0)
        return 1;

    return 0;
}


/* Get number of elements */
uint8_t get_count(RingBuffer *rb)
{
    return rb->count;
}


/* Insert data into buffer */
uint8_t write_buffer(RingBuffer *rb, uint8_t value)
{
    if (is_full(rb))
    {
        return 0;
    }

    rb->buffer[rb->head] = value;
/*
 * Bitwise AND can avoid division operations
 * and is useful for efficient indexing on MCUs.
 * This method works when BUFFER_SIZE is a power of 2.
 */
    rb->head = (rb->head + 1U) & (BUFFER_SIZE - 1U);

    rb->count++;

    return 1;
}


/* Read data from buffer */
uint8_t read_buffer(RingBuffer *rb, uint8_t *value)
{
    if (is_empty(rb))
    {
        return 0;
    }

    *value = rb->buffer[rb->tail];
/*
 * Bitwise AND can avoid division operations
 * and is useful for efficient indexing on MCUs.
 * This method works when BUFFER_SIZE is a power of 2.
 */
    rb->tail = (rb->tail + 1U) & (BUFFER_SIZE - 1U);

    rb->count--;

    return 1;
}


int main(void)
{
    RingBuffer rb;
    uint8_t data;
    uint8_t i;

    init_buffer(&rb);

    printf("\nRING BUFFER PROGRAM\n");

    /* Write 8 bytes */
    printf("\nWriting 8 bytes:\n");

    for (i = 0; i < BUFFER_SIZE; i++)
    {
        data = (uint8_t)(0x41U + i);

        if (write_buffer(&rb, data))
        {
            printf("[WRITE] 0x%02X -> OK (count=%u)",
                   (unsigned)data, (unsigned)get_count(&rb));

            if (is_full(&rb))
                printf(" FULL");

            printf("\n");
        }
    }

    /* Try writing when full */
    printf("\nWriting when buffer is full:\n");

    if (!write_buffer(&rb, 0x99U))
    {
        printf("[WRITE] 0x99 -> FAIL (buffer full)\n");
    }

    /* Read 3 bytes */
    printf("\nReading 3 bytes:\n");

    for (i = 0; i < 3U; i++)
    {
        if (read_buffer(&rb, &data))
        {
            printf("[READ] -> 0x%02X (count=%u)\n",
                   (unsigned)data, (unsigned)get_count(&rb));
        }
    }

    /* Write 3 new bytes */
    printf("\nWriting 3 new bytes:\n");

    for (i = 0; i < 3U; i++)
    {
        data = (uint8_t)(0x49U + i);

        if (write_buffer(&rb, data))
        {
            printf("[WRITE] 0x%02X -> OK (count=%u)\n",
                   (unsigned)data, (unsigned)get_count(&rb));
        }
    }

    /* Read remaining data */
    printf("\nReading remaining bytes:\n");

    for (i = 0; i < BUFFER_SIZE; i++)
    {
        if (read_buffer(&rb, &data))
        {
            printf("[READ] -> 0x%02X (count=%u)\n",
                   (unsigned)data, (unsigned)get_count(&rb));
        }
    }

    if (is_empty(&rb))
        printf("\nBuffer is EMPTY\n");

    /* Try reading when empty */
    printf("\nReading when buffer is empty:\n");

    if (!read_buffer(&rb, &data))
    {
        printf("[READ] (empty) -> FAIL (buffer empty)\n");
    }

    return 0;
}
