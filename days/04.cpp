#include "aoc.h"

Answer part1(const Input& in) {
  string key = in.text;
  long number = 0;

  while (true) {
    number++;
    string attempt = key + to_string(number);
    auto digest = md5(attempt);
    if (digest[0] == 0 && digest[1] == 0 && (digest[2] >> 4) == 0) {
      return number;
    }
  }
  return 0;
}

Answer part2(const Input& in) {
  string key = in.text;
  long number = 0;

  while (true) {
    number++;
    string attempt = key + to_string(number);
    auto digest = md5(attempt);
    if (digest[0] == 0 && digest[1] == 0 && digest[2] == 0) {
      return number;
    }
  }
  return 0;
}
