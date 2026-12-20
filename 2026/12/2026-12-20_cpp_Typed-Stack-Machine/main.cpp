#include <iostream>
#include <type_traits>
#include <variant>
#include <vector>

struct Push {
    int value;
};

struct Add {};
struct Sub {};
struct Mul {};
struct Div {};
struct Print {};

using Instruction = std::variant<Push, Add, Sub, Mul, Div, Print>;

class StackMachine {
public:
    void execute(const std::vector<Instruction>& instructions) {
        for (const auto& instruction : instructions) {
            std::visit([this](const auto& command) { executeCommand(command); }, instruction);
        }
    }

private:
    std::vector<int> stack_;

    void executeCommand(const Push& command) {
        stack_.push_back(command.value);
    }

    template <typename Operation>
    void executeBinary(Operation operation) {
        if (stack_.size() < 2) {
            std::cout << "Error: Not enough values on stack\n";
            return;
        }

        const int right = stack_.back();
        const int left = stack_[stack_.size() - 2];

        if constexpr (std::is_same_v<Operation, Div>) {
            if (right == 0) {
                std::cout << "Error: Division by zero\n";
                return;
            }
        }

        int result;
        if constexpr (std::is_same_v<Operation, Add>) {
            result = left + right;
        } else if constexpr (std::is_same_v<Operation, Sub>) {
            result = left - right;
        } else if constexpr (std::is_same_v<Operation, Mul>) {
            result = left * right;
        } else {
            result = left / right;
        }

        stack_.pop_back();
        stack_.back() = result;
    }

    void executeCommand(const Add& command) { executeBinary(command); }
    void executeCommand(const Sub& command) { executeBinary(command); }
    void executeCommand(const Mul& command) { executeBinary(command); }
    void executeCommand(const Div& command) { executeBinary(command); }

    void executeCommand(const Print&) const {
        if (stack_.empty()) {
            std::cout << "Error: Not enough values on stack\n";
            return;
        }
        std::cout << stack_.back() << '\n';
    }
};

int main() {
    const std::vector<Instruction> instructions{
        Push{10},// 10 
        Push{3},// 10 3
        Sub{}, // 7
        Push{2}, // 7 2
        Mul{},// 14
        Print{}, // 14
        Push{0}, // 14 0
        Div{}, // E
        Print{}// 0
    };

    StackMachine machine;
    machine.execute(instructions);

    return 0;
}

//コンパイル時は-std=c++17オプションを用いること。