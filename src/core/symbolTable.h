#pragma once

#include <unordered_map>
#include <string>
#include <vector>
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

        std::vector<std::pair<std::string, SymbolEntry>> getAll() const {
            std::vector<std::pair<std::string, SymbolEntry>> table_v;
            for (const auto &[id, entry] : table) {
                table_v.emplace_back(id, entry);
            }
            return table_v;
        }

    private:
        std::unordered_map<std::string, SymbolEntry> table;
};
