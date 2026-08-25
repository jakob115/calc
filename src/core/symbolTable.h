#pragma once

#include <unordered_map>
#include <string>
#include <stdexcept>

struct SymbolEntry {
    double value;
    bool isConst;
};

class SymbolTable {
    public:
        SymbolTable() {
            table["e"] = {2.71828182845905, true};
            table["pi"] = {3.14159265358979, true};
        }

        double get(const std::string &id) {
            auto it = table.find(id);
            if (it == table.end()) throw std::runtime_error("undefined variable: " + id);
            return it->second.value;
        }

        void set(const std::string &id, double val) {
            auto it = table.find(id);
            if (it != table.end() && it->second.isConst) {
                throw std::runtime_error("cannot reassign const: " + id);
            }
            table[id] = {val, false};
        }

    private:
        std::unordered_map<std::string, SymbolEntry> table;
};
