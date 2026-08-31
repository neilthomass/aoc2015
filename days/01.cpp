#include "aoc.h"

Answer part1(const Input& in) {
    int floor = 0;
    for (char c : in.text) {
        if (c == '(') {
            floor++;
        } else if (c == ')') {
            floor--;
        }
    }
    return floor;
}

Answer part2(const Input& in) {
    int floor = 0;
    for (int i = 0; i < in.text.size(); i++) {
        if (floor == -1) return i;
        if (in.text[i] == '(') floor++;
        else floor--;
    }
    return -1;
}
