#include "avm.h"
#include <iostream>
#include <cstring>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <binary_file> [options]" << std::endl;
        std::cerr << "Options:" << std::endl;
        std::cerr << "  -d    Debug mode (print instructions as they execute)" << std::endl;
        return 1;
    }
    
    bool debugMode = false;
    
    // Check for debug flag
    for (int i = 2; i < argc; i++) {
        if (strcmp(argv[i], "-d") == 0) {
            debugMode = true;
        }
    }
    
    AlphaVM vm;
    
    // Load the binary file
    std::cout << "Loading binary file: " << argv[1] << std::endl;
    if (!vm.loadBinary(argv[1])) {
        std::cerr << "Failed to load binary file!" << std::endl;
        return 1;
    }
    
    std::cout << "Binary file loaded successfully!" << std::endl;
    std::cout << "Starting execution..." << std::endl;
    std::cout << "=========================" << std::endl;
    
    // Run the VM
    vm.run();
    
    std::cout << "=========================" << std::endl;
    std::cout << "Execution completed!" << std::endl;
    
    return 0;
}