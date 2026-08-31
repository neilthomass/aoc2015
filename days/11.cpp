#include "aoc.h"
#include <unordered_set>

void inc(string& pw)
{
  for (int i = pw.size() - 1; i >= 0; --i)
  {
    if (pw[i] == 'z')
    {
      pw[i] = 'a';
    } else {
      pw[i]++;
      break;
    }
  }
}


bool three_inc(const string& in)
{
  if (in.size() < 3) return false;
  for (int i = 0; i + 2 < in.size(); ++i)
  {
    if (in[i+1] == in[i] + 1 && in[i+2] == in[i] + 2) return true;
  }
  return false;
}

bool no_confuse(const string& in)
{
  return in.find("l") == string::npos && in.find("i") == string::npos && in.find("o") == string::npos;
}

bool two_pairs(const string& in)
{
  unordered_set<char> pairs;
  for (int i = 0; i + 1 < in.size();)
  {
    if (in[i] == in[i + 1])
    {
      pairs.insert(in[i]);
      i += 2;
    } else {
      ++i;
    }
  }
  return pairs.size() >= 2;
}

Answer part1(const Input& in) {
  string out = in.text;

  do {
    inc(out);
  } while (
    !(three_inc(out) &&
    no_confuse(out) &&
    two_pairs(out))
  );
  return out;
}

Answer part2(const Input& in) {
    return part1(Input{part1(in).text});
}
