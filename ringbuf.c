
#include <stdio.h>
#include <stdint.h>

#define BUFFER_SIZE 8

// Structure for ring buffer
typedef struct
{
    uint8_t data[BUFFER_SIZE];
    uint8_t head;
    uint8_t tail;
    uint8_t count;
} RingBuffer;


// Function declarations
void RingBuffer_Init(RingBuffer *rb);
int RingBuffer_Write(RingBuffer *rb, uint8_t value);
int RingBuffer_Read(RingBuffer *rb, uint8_t *value);
uint8_t RingBuffer_Count(RingBuffer *rb);
int RingBuffer_IsFull(RingBuffer *rb);
int RingBuffer_IsEmpty(RingBuffer *rb);


// Initialize the buffer
void RingBuffer_Init(RingBuffer *rb)
{
    rb->head = 0;
    rb->tail = 0;
    rb->count = 0;
}


// Write data into the buffer
int RingBuffer_Write(RingBuffer *rb, uint8_t value)
{
    if (rb->count == BUFFER_SIZE)
    {
        return 0;   // Buffer is full
    }

    rb->data[rb->head] = value;

    rb->head = (rb->head + 1) % BUFFER_SIZE;
    rb->count++;

    return 1;   // Write successful
}


// Read data from the buffer
int RingBuffer_Read(RingBuffer *rb, uint8_t *value)
{
    if (rb->count == 0)
    {
        return 0;   // Buffer is empty
    }

    *value = rb->data[rb->tail];

    rb->tail = (rb->tail + 1) % BUFFER_SIZE;
    rb->count--;

    return 1;   // Read successful
}


// Get number of bytes stored in buffer
uint8_t RingBuffer_Count(RingBuffer *rb)
{
    return rb->count;
}


// Check if buffer is full
int RingBuffer_IsFull(RingBuffer *rb)
{
    if (rb->count == BUFFER_SIZE)
    {
        return 1;
    }

    return 0;
}


// Check if buffer is empty
int RingBuffer_IsEmpty(RingBuffer *rb)
{
    if (rb->count == 0)
    {
        return 1;
    }

    return 0;
}


// Main function
int main(void)
{
    RingBuffer rb;
    uint8_t value;
    int result;
    int i;

    uint8_t data1[] = {0x41, 0x42, 0x43, 0x44,
                       0x45, 0x46, 0x47, 0x48};

    uint8_t data2[] = {0x49, 0x4A, 0x4B};

    RingBuffer_Init(&rb);


    // Step 1: Write 8 bytes into buffer
    for (i = 0; i < 8; i++)
    {
        result = RingBuffer_Write(&rb, data1[i]);

        if (result == 1)
        {
            printf("[WRITE] 0x%02X -> OK (count=%u)",
                   (unsigned int)data1[i],
                   (unsigned int)RingBuffer_Count(&rb));

            if (RingBuffer_IsFull(&rb))
            {
                printf(" FULL");
            }

            printf("\n");
        }
    }


    // Step 2: Try writing when buffer is full
    result = RingBuffer_Write(&rb, 0x99);

    if (result == 0)
    {
        printf("[WRITE] 0x99 -> FAIL (buffer full)\n");
    }


    // Step 3: Read 3 bytes
    for (i = 0; i < 3; i++)
    {
        result = RingBuffer_Read(&rb, &value);

        if (result == 1)
        {
            printf("[READ] -> 0x%02X (count=%u)\n",
                   (unsigned int)value,
                   (unsigned int)RingBuffer_Count(&rb));
        }
    }


    // Step 4: Write 3 new bytes into freed positions
    for (i = 0; i < 3; i++)
    {
        result = RingBuffer_Write(&rb, data2[i]);

        if (result == 1)
        {
            printf("[WRITE] 0x%02X -> OK (count=%u)",
                   (unsigned int)data2[i],
                   (unsigned int)RingBuffer_Count(&rb));

            if (RingBuffer_IsFull(&rb))
            {
                printf(" FULL");
            }

            printf("\n");
        }
    }


    // Step 5: Read all remaining 8 bytes
    for (i = 0; i < 8; i++)
    {
        result = RingBuffer_Read(&rb, &value);

        if (result == 1)
        {
            printf("[READ] -> 0x%02X (count=%u)\n",
                   (unsigned int)value,
                   (unsigned int)RingBuffer_Count(&rb));
        }
    }


    // Step 6: Try reading when buffer is empty
    result = RingBuffer_Read(&rb, &value);

    if (result == 0)
    {
        printf("[READ] (empty) -> FAIL (buffer empty)\n");
    }

    return 0;
}
