#pragma once

#include <string>
#include <chrono>

class Profiler {
    public:
        Profiler();
        void start();
        void stop(const std::string &tag);
        void timestamp(const std::string &tag);

    private:
        std::chrono::time_point<std::chrono::high_resolution_clock> point_start;
        std::chrono::time_point<std::chrono::high_resolution_clock> point_start_global;
};
