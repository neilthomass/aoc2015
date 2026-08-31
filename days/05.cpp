#include "aoc.h"
#include <unordered_set>

auto encode = [](char x, char y) {
  return x * 100000 + y;
};

bool isGood(const string& str) {

  bool twoRepeated = false;
  int numVowels = 0;

  for (size_t i = 0; i < str.size(); i++) {
    if (str[i] == 'a' || str[i] == 'i' || str[i] == 'e' || str[i] == 'o' ||  str[i] == 'u' ) {
      numVowels++;
    }
    if (i != str.size() - 1) {
      if (str[i] == str[i + 1]) twoRepeated = true;
      string window = str.substr(i, 2);
      if (window == "ab" || window == "cd" || window == "pq" || window == "xy") return false;
    }
    
  }
  return twoRepeated && numVowels > 2;
  
}

Answer part1(const Input& in) {
    vector<string> input = in.lines();
    int ans = 0;
    for (string l : input) {
      if (isGood(l)) ans++;
    }

    return ans;
}

bool hasNonOverlappingPair(const string& str) {
    for (size_t i = 0; i + 1 < str.size(); i++) {
        string pair = str.substr(i, 2);
        // search for this pair starting AFTER i+1 (no overlap)
        if (str.find(pair, i + 2) != string::npos) {
            return true;
        }
    }
    return false;
}

bool hasRepeatWithGap(const string& str) {
    for (size_t i = 0; i + 2 < str.size(); i++) {
        if (str[i] == str[i + 2]) return true;
    }
    return false;
}

Answer part2(const Input& in) {

  vector<string> str = in.lines();
  int ans = 0;
  for (string l : str)
    ans += hasNonOverlappingPair(l) && hasRepeatWithGap(l);

  return ans;
}
