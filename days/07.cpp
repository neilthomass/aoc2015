#include "aoc.h"
#include <cstdint>

struct Gate {
  string op; // "ASSIGN", "AND", "OR", "LSHIFT", "RSHIFT", "NOT"
  string a, b;
  string out;
};

unordered_map<string, Gate> parse(const Input& in) {
  unordered_map<string, Gate> out;
  for (const string& line : in.lines())
  {
    size_t arrow = line.find(" -> ");
    if (arrow == string::npos) continue;

    string lhs = line.substr(0, arrow);
    string wire = line.substr(arrow + 4);

    vector<string> tok = split(lhs, ' ');
    Gate g;

    if (tok.size() == 1)
    {
      g.op = "ASSIGN";
      g.a = tok[0];
    } else if (tok.size() == 2) {
      g.op = "NOT";
      g.a = tok[1];
    } else {
      g.op = tok[1];
      g.a = tok[0];
      g.b = tok[2];
    }

    out[wire] = g;
  }

  return out;
}


uint16_t eval(const string& wire, unordered_map<string, Gate>& gates,
  unordered_map<string, uint16_t>& cache) {

  if (wire[0] >= '0' && wire[0] <='9') 
    return static_cast<uint16_t>(stoi(wire));
  
  if (cache.find(wire) != cache.end()) return cache[wire];

  const Gate& g = gates.at(wire);
  uint16_t result;

  if (g.op == "ASSIGN") result = eval(g.a, gates, cache);
  else if (g.op == "NOT") result = ~eval(g.a, gates, cache);
  else if (g.op == "AND") result = eval(g.a, gates, cache) & eval(g.b, gates, cache);
  else if (g.op == "OR") result = eval(g.a, gates, cache) | eval(g.b, gates, cache);
  else if (g.op == "LSHIFT") result = eval(g.a, gates, cache) << eval(g.b, gates, cache);
  else /* right shift */ result = eval(g.a, gates, cache) >> eval(g.b, gates, cache);

  cache[wire] = result;
  return result;
}

Answer part1(const Input& in) {

  unordered_map<string, Gate> gates = parse(in);
  unordered_map<string, uint16_t> out;
  unordered_map<string, uint16_t> cache;

  

  for (const auto& [name, g] : gates)
  {
    out[name] = eval(name, gates, cache);
  }

  return out["a"];
}

Answer part2(const Input& in) {
  unordered_map<string, Gate> gates = parse(in);
  unordered_map<string, uint16_t> out;
  unordered_map<string, uint16_t> cache;
  cache["b"] = 16076;

  for (const auto& [name, g] : gates)
  {
    out[name] = eval(name, gates, cache);
  }

  return out["a"];
}

