#include <iostream>
#include <thread>
#include "sdk/memory.h"
#include "sdk/auto-dump.h"
#include "overlay/overlay.hpp"
#include "sdk/offsets.h"

offsetiki g_offsets = { 0 };

int main() {
    memory666* mem = nullptr;
    while (!mem || mem->pid == 0) {
        if (mem) delete mem;
        mem = new memory666("RustClient.exe");
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    module_t ga = mem->get_mod("GameAssembly.dll");
    module_t up = mem->get_mod("UnityPlayer.dll");

    if (!ga.b || !up.b) return 1;

    dumpiklol dumper(mem);
    dumper.dump_it(ga, up);

    std::cout << "baza created by setuping" << std::endl;

    overlayxd ov("Rust");
    if (!ov.wnd) return 1;

    while (ov.is_running()) {
        ov.update_pos();
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }

    delete mem;
    return 0;
}
