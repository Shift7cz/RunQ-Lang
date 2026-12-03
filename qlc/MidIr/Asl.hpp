#pragma once
#include <map>
#include <vector>
#include "AslNode.hpp"

class Asl {
    int nextId = 0;
    std::map<int, std::string> regEntryInt; // todo: optimise
    std::map<std::string, int> regEntryString;
    int getNextId();

public:
    int addEntry(const std::string& identifier);

    std::vector<std::unique_ptr<AslNode>> list;

    void add(const AslNode &node);
    void print();

private:
    void printNode(int index);
};
