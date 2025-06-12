#include "avm.h"
#include <iostream>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <bytecode_file>" << std::endl;
        return 1;
    }
    
    AlphaVM vm;
    
    if (!vm.loadBinary(argv[1])) {
        std::cerr << "Failed to load bytecode file: " << argv[1] << std::endl;
        return 1;
    }
    
    std::cout << "Executing " << argv[1] << "..." << std::endl;
    std::cout << "===========================================" << std::endl;
    
    vm.run();
    
    return 0;
}