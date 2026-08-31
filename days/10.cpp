#include "aoc.h"


string step(string& input) {
  string out;
  int j;
  for (int i = 0; i < input.size(); )
  {
    j = i;
    while (j < input.size() && input[j] == input[i]) j++;
    out += to_string(j - i) + input[i];
    i = j;
  }
  return out;
}

Answer part1(const Input& in) {

  string out = "1321131112";

  for (int i = 0; i < 40; ++i) out = step(out);

  return out.size();
  
}

Answer part2(const Input& in) {
  string out = "1321131112";

  for (int i = 0; i < 50; ++i) out = step(out);

  return out.size();
}
