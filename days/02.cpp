#include "aoc.h"

Answer part1(const Input& in) {

  int ans = 0;

  for (const string& line : in.lines()) {
    vector<string> dims = split(line, 'x');
    const int l = stoi(dims[0]), w = stoi(dims[1]), h = stoi(dims[2]); 
    ans += 2 * (w * l + w * h + h * l) + min({w * h, w * l, l * h});
  }

  return ans;
 
  
}

Answer part2(const Input& in) {
  int ans = 0;

  for (const string& line : in.lines()) {
    vector<string> dims = split(line, 'x');
    const int l = stoi(dims[0]), w = stoi(dims[1]), h = stoi(dims[2]); 
    ans += w * l * h + 2 * min({w, h, l}) + 2 * max({min(w, l), min(l, h), min(w, h)});
  }

  return ans;

}
