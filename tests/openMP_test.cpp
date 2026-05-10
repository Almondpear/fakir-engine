#include <iostream>
#include <omp.h>

int main() {
    #pragma omp parallel
    {
        std::cout << "Thread " << omp_get_thread_num() << "\n";
    }
}

