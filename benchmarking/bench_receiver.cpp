#include <fcntl.h>
#include <sys/stat.h>
#include <mqueue.h>
#include <iostream>
#include <cstdint>
#include <cstdlib>
#include <vector>
#include <ctime>

#define DATA_QUEUE "/mq_data"
#define ACK_QUEUE  "/mq_ack"
#define ITERATIONS 1'000'000

static inline uint64_t now_ns() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC_RAW, &ts);
    return uint64_t(ts.tv_sec) * 1'000'000'000ull + ts.tv_nsec;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: receiver <data_size>\n";
        return 1;
    }
    size_t DATA_SIZE = std::stoul(argv[1]);
    std::vector<uint8_t> buffer(DATA_SIZE);
 
    mqd_t mq_data, mq_ack;
    struct mq_attr data_attr {};
    data_attr.mq_maxmsg  = 10;
    data_attr.mq_msgsize = DATA_SIZE;

    struct mq_attr ack_attr {};
    ack_attr.mq_maxmsg  = 10;
    ack_attr.mq_msgsize = 1;


    mq_data = mq_open(DATA_QUEUE, O_CREAT | O_RDONLY, 0666, &data_attr);
    if (mq_data == -1) {
        perror("mq_open");
        return 1;
    }

    mq_ack  = mq_open(ACK_QUEUE,  O_CREAT | O_WRONLY, 0666, &ack_attr);
    if (mq_ack == -1) {
        perror("mq_open");
        return 1;
    }

    for (size_t i = 0; i < ITERATIONS; ++i) {
        mq_receive(mq_data, (char*)buffer.data(), DATA_SIZE, nullptr);
        mq_send(mq_ack, "a", 1, 0);
    }

    mq_close(mq_data);
    mq_close(mq_ack);
    mq_unlink(DATA_QUEUE);
    mq_unlink(ACK_QUEUE);
}
