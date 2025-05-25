#ifndef CONTEXT_TRACKER_H
#define CONTEXT_TRACKER_H
#include <stack>
extern int blockId;
extern bool close;
class Symbol;
typedef std::vector<unsigned> quad_list;
// A utility class to track loop and function contexts
class ContextTracker {
private:
    int loopDepth;       // How many nested loops we're currently in
    int functionDepth;   // How many nested functions we're currently in
    std::stack<Symbol*> funcStack;
    
public:
    ContextTracker() : loopDepth(0), functionDepth(0) {}
    std::stack<int> blockStack;
    // Loop context management
    void enterLoop() { loopDepth++; }
    void exitLoop() { if (loopDepth > 0) loopDepth--; }
    bool isInLoop() const { return loopDepth > 0; }
    
    // Function context management
     void enterFunction(Symbol* f) {
      functionDepth++;
      funcStack.push(f);            // push the symbol
    }
    void exitFunction() {
      if(functionDepth>0) {
        functionDepth--;
        if (!funcStack.empty()) funcStack.pop();            // pop the symbol
      }
    }
    bool isInFunction() const { return functionDepth > 0; }
     Symbol* getCurrentFunctionSymbol() const {
      return funcStack.empty() ? nullptr : funcStack.top();
    }
};

#endif // CONTEXT_TRACKER_H
