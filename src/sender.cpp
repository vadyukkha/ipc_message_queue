#include <fcntl.h>
#include <sys/stat.h>
#include <iostream>
#include <cstdlib>
#include <cstdint>
#include <random>
#include <vector>
#include <mqueue.h>

#define QUEUE_NAME "/posix_queue"
#define DATA_SIZE (size_t)1024

void generate_bits(uint8_t *data, size_t data_len) {
    std::minstd_rand gen(42);

    for (size_t i = 0; i < data_len; ++i) {
        data[i] = gen() % 256;
    }
}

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
    struct mq_attr attr;
    attr.mq_flags = 0;
    attr.mq_maxmsg  = 10;
    attr.mq_msgsize = DATA_SIZE;
    attr.mq_curmsgs = 0;

    std::vector<uint8_t> data(DATA_SIZE);
    generate_bits(data.data(), DATA_SIZE);
    
    mq = mq_open(QUEUE_NAME, O_CREAT | O_WRONLY | O_NONBLOCK, 0666, &attr);
    if (mq == (mqd_t)-1) {
        perror("mq_open");
        return 1;
    }

    if (mq_send(mq, (const char *)data.data(), DATA_SIZE, 0) == -1) {
        perror("mq_send");
        mq_close(mq);
        return 1;
    }
    
    uint32_t crc;
    crc32(data.data(), DATA_SIZE, &crc);
    std::cout << "sent crc: " << crc << std::endl;

    mq_close(mq);
    return 0;
}
