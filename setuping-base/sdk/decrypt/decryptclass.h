#pragma once
#include <cstdint>

class decrypt666 {
public:
    template <typename t>
    static t dec_off(t val, uint64_t key) {
        return (t)(val ^ key);
    }

    static uintptr_t get_ptr(uintptr_t base, uint64_t key) {
        if (!base) return 0;
        return base ^ key;
    }
};
