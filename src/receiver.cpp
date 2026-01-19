#include <fcntl.h>
#include <sys/stat.h>
#include <mqueue.h>
#include <iostream>
#include <cstdint>
#include <vector>

#define QUEUE_NAME "/posix_queue"
#define DATA_SIZE (size_t)1024

void crc32(const uint8_t* data, size_t data_len, uint32_t* result) {
    uint32_t crc = 0xFFFFFFFF;
    const uint32_t polynomial = 0xEDB88320;
    
    for (size_t i = 0; i < data_len; i++) {
        crc ^= data[i];
        for (size_t j = 0; j < 8; j++) {
            if (crc & 1) {
                crc = (crc >> 1) ^ polynomial;
            } else {
                crc = crc >> 1;
            }
        }
    }
    
    *result = ~crc;
}

int main() {
    mqd_t mq;
    std::vector<uint8_t> data(DATA_SIZE);
    unsigned int priority;
    
    mq = mq_open(QUEUE_NAME, O_RDONLY | O_NONBLOCK);
    if (mq == (mqd_t)-1) {
        perror("mq_open");
        return 1;
    }

    if (mq_receive(mq, (char *)data.data(), DATA_SIZE, &priority) == -1) {
        perror("mq_receive");
        mq_close(mq);
        return 1;
    }

    uint32_t crc;
    crc32(data.data(), DATA_SIZE, &crc);
    std::cout << "received crc: " << crc << std::endl;

    mq_close(mq);
    mq_unlink(QUEUE_NAME);

    return 0;
}
