#include <fcntl.h>
#include <sys/stat.h>
#include <vector>
#include <algorithm>
#include <iostream>
#include <time.h>
#include <random>
#include <mqueue.h>

#define DATA_QUEUE "/mq_data"
#define ACK_QUEUE  "/mq_ack"
#define ITERATIONS 1'000'000

static inline uint64_t now_ns() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC_RAW, &ts);
    return uint64_t(ts.tv_sec) * 1'000'000'000ull + ts.tv_nsec;
}

void generate_bits(uint8_t *data, size_t data_len) {
    std::minstd_rand gen(42);

    for (size_t i = 0; i < (data_len / 4) * 4; i += 4) {
        data[i] = gen() % 256;
        data[i+1] = gen() % 256;
        data[i+2] = gen() % 256;
        data[i+3] = gen() % 256;
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: sender <data_size>\n";
        return 1;
    }
    size_t DATA_SIZE = std::stoul(argv[1]);

    std::vector<uint8_t> data(DATA_SIZE);
    generate_bits(data.data(), DATA_SIZE);

    mqd_t mq_data, mq_ack;
    char ack;

    mq_data = mq_open(DATA_QUEUE, O_WRONLY);
    if (mq_data == -1) {
        perror("mq_open");
        return 1;
    }

    mq_ack  = mq_open(ACK_QUEUE, O_RDONLY);
    if (mq_ack == -1) {
        perror("mq_open");
        return 1;
    }

    std::vector<uint64_t> samples;
    samples.reserve(ITERATIONS);

    for (size_t i = 0; i < ITERATIONS; ++i) {
        uint64_t t0 = now_ns();

        mq_send(mq_data, (char*)data.data(), DATA_SIZE, 0);
        mq_receive(mq_ack, &ack, 1, nullptr);

        uint64_t t1 = now_ns();
        samples.push_back(t1 - t0);
    }

    std::sort(samples.begin(), samples.end());
    uint64_t median = samples[samples.size() / 2];

    std::cout << "Median latency: " << median << " ns (" << median / 1e6 << " ms)" << std::endl;

    mq_close(mq_data);
    mq_close(mq_ack);
}
