#pragma once

#include <vector>
#include <ctime>

typedef struct RequestInfo {
    int RequestId;
    std::time_t receivalTime;
    std::vector<unsigned char> buffer;
} RequestInfo;