#include "aoc.h"

auto encode = [](int x, int y) {
  return x * 100000 + y;
};

Answer part1(const Input& in) {
  
    string input = in.text;
    unordered_set<long long> seen;
    pair<int,int> cords({0, 0});

    for (char c : input) {
      switch (c) {
        case '^':
          cords.second++;
          break;
        case '>':
          cords.first++;
          break;
        case 'v':
          cords.second--;
          break;
        case '<':
          cords.first--;
          break;
          
      }
      
      seen.insert(encode(cords.first, cords.second));
    }

    return seen.size();
    
}

Answer part2(const Input& in) {

  string input = in.text;
  unordered_set<long long> seen({0});
  pair<int,int> santa({0, 0});
  pair<int,int> robot({0, 0});

auto move = [&](char c, pair<int,int>& cords) {

  switch (c) {
    case '^':
      cords.second++;
      break;
    case '>':
      cords.first++;
      break;
    case 'v':
      cords.second--;
      break;
    case '<':
      cords.first--;
      break;
  }
  seen.insert(encode(cords.first, cords.second));
  
};

size_t i = 0;
while (i < input.size()) {
  move(input[i++], santa);
  if (i >= input.size()) break;
  move(input[i++], robot);
}

  
  return seen.size();
    
    
}
  

