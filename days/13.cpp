#include "aoc.h"


struct Rule {
  string person;
  int delta;
  string neighbor;
};

vector<Rule> parse(const Input& in)
{
  vector<Rule> out;
  for (const string& line: in.lines())
  {
    vector<string> tok = split(line, ' ');
    if (tok.size() != 11) continue;

    string person = tok[0];
    string sign = tok[2];
    int amount = stoi(tok[3]);
    string neighbor = tok[10];
    neighbor.pop_back();
    
    int delta = (sign == "gain") ? amount : -amount;

    out.push_back({person, delta, neighbor});
    
  }

  return out;
  
}

Answer part1(const Input& in) {
  unordered_map<string, unordered_map<string, int>> happiness;
  set<string> names;
  
  for (const Rule& r : parse(in)) {
      happiness[r.person][r.neighbor] = r.delta;  // NOT mirrored — directional!
      names.insert(r.person);
      names.insert(r.neighbor);
  }

  vector<string> people(names.begin(), names.end());
  
  int best = INT_MIN;
  vector<string> rest(people.begin() + 1, people.end());
  string first = people[0];

  do {
      vector<string> table = {first};
      table.insert(table.end(), rest.begin(), rest.end());

      int total = 0;
      for (size_t i = 0; i < table.size(); i++) {
          const string& a = table[i];
          const string& b = table[(i + 1) % table.size()];  // wraps last -> first, closing the loop
          total += happiness.at(a).at(b);  // a's happiness toward b
          total += happiness.at(b).at(a);  // b's happiness toward a
      }

      best = max(best, total);
  } while (next_permutation(rest.begin(), rest.end()));

  return best;
}

  


Answer part2(const Input& in) {
  set<string> names;
  for (const Rule& rule : parse(in)) {
    names.insert(rule.person);
    names.insert(rule.neighbor);
  }

  string input = in.text;
  for (const string& name : names) {
    input += "\nNeil would gain 0 happiness units by sitting next to " + name + ".";
    input += "\n" + name + " would gain 0 happiness units by sitting next to Neil.";
  }
  return part1(Input(input));
}
