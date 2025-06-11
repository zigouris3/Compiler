#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>

// Opcode names
const char* opcodeNames[] = {
    "assign", "add", "sub", "mul", "div", "mod",
    "uminus", "and", "or", "not", "jeq", "jne",
    "jle", "jge", "jlt", "jgt", "jump", "call",
    "pusharg", "funcenter", "funcexit", "newtable",
    "tablegetelem", "tablesetelem", "nop"
};

// Argument type names
const char* argTypeNames[] = {
    "label", "global", "formal", "local", "number",
    "string", "bool", "nil", "userfunc", "libfunc", "retval"
};

void dumpBinary(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open file " << filename << std::endl;
        return;
    }
    
    // Read magic number
    unsigned magic;
    file.read(reinterpret_cast<char*>(&magic), sizeof(magic));
    std::cout << "Magic Number: " << magic;
    if (magic == 340200501) {
        std::cout << " (valid)" << std::endl;
    } else {
        std::cout << " (INVALID!)" << std::endl;
        return;
    }
    
    // Read string constants
    unsigned strCount;
    file.read(reinterpret_cast<char*>(&strCount), sizeof(strCount));
    std::cout << "\nString Constants: " << strCount << std::endl;
    std::vector<std::string> strings;
    for (unsigned i = 0; i < strCount; i++) {
        unsigned len;
        file.read(reinterpret_cast<char*>(&len), sizeof(len));
        char* buffer = new char[len + 1];
        file.read(buffer, len);
        buffer[len] = '\0';
        strings.push_back(std::string(buffer));
        std::cout << "  [" << i << "] \"" << buffer << "\"" << std::endl;
        delete[] buffer;
    }
    
    // Read number constants
    unsigned numCount;
    file.read(reinterpret_cast<char*>(&numCount), sizeof(numCount));
    std::cout << "\nNumber Constants: " << numCount << std::endl;
    std::vector<double> numbers;
    for (unsigned i = 0; i < numCount; i++) {
        double num;
        file.read(reinterpret_cast<char*>(&num), sizeof(num));
        numbers.push_back(num);
        std::cout << "  [" << i << "] " << num << std::endl;
    }
    
    // Read user functions
    unsigned funcCount;
    file.read(reinterpret_cast<char*>(&funcCount), sizeof(funcCount));
    std::cout << "\nUser Functions: " << funcCount << std::endl;
    std::vector<std::string> userFuncs;
    for (unsigned i = 0; i < funcCount; i++) {
        unsigned address, localSize;
        file.read(reinterpret_cast<char*>(&address), sizeof(address));
        file.read(reinterpret_cast<char*>(&localSize), sizeof(localSize));
        unsigned len;
        file.read(reinterpret_cast<char*>(&len), sizeof(len));
        char* buffer = new char[len + 1];
        file.read(buffer, len);
        buffer[len] = '\0';
        userFuncs.push_back(std::string(buffer));
        std::cout << "  [" << i << "] " << buffer 
                  << " @ " << address 
                  << " (locals: " << localSize << ")" << std::endl;
        delete[] buffer;
    }
    
    // Read library functions
    unsigned libCount;
    file.read(reinterpret_cast<char*>(&libCount), sizeof(libCount));
    std::cout << "\nLibrary Functions: " << libCount << std::endl;
    std::vector<std::string> libFuncs;
    for (unsigned i = 0; i < libCount; i++) {
        unsigned len;
        file.read(reinterpret_cast<char*>(&len), sizeof(len));
        char* buffer = new char[len + 1];
        file.read(buffer, len);
        buffer[len] = '\0';
        libFuncs.push_back(std::string(buffer));
        std::cout << "  [" << i << "] " << buffer << std::endl;
        delete[] buffer;
    }
    
    // Read instructions
    unsigned codeSize;
    file.read(reinterpret_cast<char*>(&codeSize), sizeof(codeSize));
    std::cout << "\nInstructions: " << codeSize << std::endl;
    
    struct vmarg {
        unsigned char type;
        unsigned val;
    };
    
    auto printArg = [&](const vmarg& arg) {
        std::cout << argTypeNames[arg.type] << ":";
        switch (arg.type) {
            case 4: // number
                if (arg.val < numbers.size())
                    std::cout << numbers[arg.val];
                else
                    std::cout << "INVALID(" << arg.val << ")";
                break;
            case 5: // string
                if (arg.val < strings.size())
                    std::cout << "\"" << strings[arg.val] << "\"";
                else
                    std::cout << "INVALID(" << arg.val << ")";
                break;
            case 6: // bool
                std::cout << (arg.val ? "true" : "false");
                break;
            case 8: // userfunc
                if (arg.val < userFuncs.size())
                    std::cout << userFuncs[arg.val];
                else
                    std::cout << "INVALID(" << arg.val << ")";
                break;
            case 9: // libfunc
                if (arg.val < libFuncs.size())
                    std::cout << libFuncs[arg.val];
                else
                    std::cout << "INVALID(" << arg.val << ")";
                break;
            default:
                std::cout << arg.val;
        }
    };
    
    for (unsigned i = 0; i < codeSize; i++) {
        unsigned char opcode;
        vmarg result, arg1, arg2;
        unsigned srcLine;
        
        file.read(reinterpret_cast<char*>(&opcode), sizeof(opcode));
        file.read(reinterpret_cast<char*>(&result.type), sizeof(result.type));
        file.read(reinterpret_cast<char*>(&result.val), sizeof(result.val));
        file.read(reinterpret_cast<char*>(&arg1.type), sizeof(arg1.type));
        file.read(reinterpret_cast<char*>(&arg1.val), sizeof(arg1.val));
        file.read(reinterpret_cast<char*>(&arg2.type), sizeof(arg2.type));
        file.read(reinterpret_cast<char*>(&arg2.val), sizeof(arg2.val));
        file.read(reinterpret_cast<char*>(&srcLine), sizeof(srcLine));
        
        std::cout << std::setw(4) << i << ": "
                  << std::setw(15) << std::left << opcodeNames[opcode] << " ";
        
        printArg(result);
        std::cout << " ";
        printArg(arg1);
        std::cout << " ";
        printArg(arg2);
        std::cout << " (line " << srcLine << ")" << std::endl;
    }
    
    // Read global variables count
    unsigned globalCount;
    file.read(reinterpret_cast<char*>(&globalCount), sizeof(globalCount));
    std::cout << "\nGlobal Variables: " << globalCount << std::endl;
    
    file.close();
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <binary_file>" << std::endl;
        return 1;
    }
    
    dumpBinary(argv[1]);
    return 0;
}