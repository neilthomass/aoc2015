#include "aoc.h"
#include <algorithm>
#include <climits>


struct Edge
{
  string a, b;
  int dist;
};

vector<Edge> parse(const Input& in)
{
  vector<Edge> out;
  for (const string& line: in.lines())
  {
    vector<string> tok = split(line, ' ');
    if (tok.size() != 5) continue;
    out.push_back({tok[0], tok[2], stoi(tok[4])});
  }
  return out;
}

Answer part1(const Input& in) {
  
  int best = INT_MAX;
  
  unordered_map<string, unordered_map<string, int>> distances;
  
  for (const Edge& e : parse(in)) {
      distances[e.a][e.b] = e.dist;
      distances[e.b][e.a] = e.dist;
  }

  vector<string> names;
  for (const auto& [key, value] : distances) {
      names.push_back(key);
  }
  sort(names.begin(), names.end());
  

  do {
    int total = 0;
    for (size_t i = 0; i + 1 < names.size(); i++)
    {
      total += distances.at(names[i]).at(names[i + 1]);
    }
    best = min(best, total);
  } while (next_permutation(names.begin(),names.end()));

  return best;
}

Answer part2(const Input& in) {

  int best = INT_MIN;
  
  unordered_map<string, unordered_map<string, int>> distances;
  
  for (const Edge& e : parse(in)) {
      distances[e.a][e.b] = e.dist;
      distances[e.b][e.a] = e.dist;
  }

  vector<string> names;
  for (const auto& [key, value] : distances) {
      names.push_back(key);
  }
  sort(names.begin(), names.end());
  

  do {
    int total = 0;
    for (size_t i = 0; i + 1 < names.size(); i++)
    {
      total += distances.at(names[i]).at(names[i + 1]);
    }
    best = max(best, total);
  } while (next_permutation(names.begin(),names.end()));

  return best;

  
  
}
