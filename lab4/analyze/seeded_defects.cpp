// Isolated teaching fixture. Never link this file into the ticket application.
#include <cstdlib>

int seeded_memory_leak(bool early_return) {
    int* data = static_cast<int*>(std::malloc(sizeof(int)));
    if (!data) return -1;
    if (early_return) return 1;  // Intentional leak.
    std::free(data);
    return 0;
}

int seeded_double_free() {
    int* data = static_cast<int*>(std::malloc(sizeof(int)));
    if (!data) return -1;
    std::free(data);
    std::free(data);  // Intentional double free.
    return 0;
}

int seeded_null_dereference(int* data) {
    if (data == nullptr) return *data;  // Intentional null dereference.
    return *data;
}
