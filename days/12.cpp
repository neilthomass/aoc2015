#include "aoc.h"


vector<int> extract_nums(const string& s)
{
  vector<int> out;
  for (size_t i = 0; i < s.size();)
  {
    bool neg = s[i] == '-' && i + 1 < s.size() && isnumber(s[i + 1]);
    if (neg || isnumber(s[i]))
    {
      size_t start = i;
      if (neg) ++i;
      while (i < s.size() && isnumber(s[i])) i++;
      out.push_back(stoi(s.substr(start, i - start)));
      
    } else {
      i++;
    }
  }
  return out;
}

void skip_whitespace(const string& s, size_t& i)
{
  while (i < s.size() && isspace(static_cast<unsigned char>(s[i]))) i++;
}

long long sum_value(const string& s, size_t& i, bool& is_red)
{
  skip_whitespace(s, i);
  is_red = false;

  if (s[i] == '"') {
    string value;
    i++;
    while (s[i] != '"') {
      if (s[i] == '\\') i++;
      value += s[i++];
    }
    i++;
    is_red = value == "red";
    return 0;
  }

  if (s[i] == '[') {
    long long sum = 0;
    i++;
    skip_whitespace(s, i);
    while (s[i] != ']') {
      bool ignored;
      sum += sum_value(s, i, ignored);
      skip_whitespace(s, i);
      if (s[i] == ',') i++;
      skip_whitespace(s, i);
    }
    i++;
    return sum;
  }

  if (s[i] == '{') {
    long long sum = 0;
    bool object_is_red = false;
    i++;
    skip_whitespace(s, i);
    while (s[i] != '}') {
      bool ignored;
      sum_value(s, i, ignored);  // property name
      skip_whitespace(s, i);
      i++;                       // ':'

      bool value_is_red;
      sum += sum_value(s, i, value_is_red);
      object_is_red |= value_is_red;

      skip_whitespace(s, i);
      if (s[i] == ',') i++;
      skip_whitespace(s, i);
    }
    i++;
    return object_is_red ? 0 : sum;
  }

  size_t start = i;
  if (s[i] == '-') i++;
  while (i < s.size() && isdigit(static_cast<unsigned char>(s[i]))) i++;
  return stoll(s.substr(start, i - start));
}

Answer part1(const Input& in) {
  string input = in.text;
  vector<int> nums = extract_nums(input);
  long long sum = 0;
  for (int num : nums) sum += num;
  return sum;
}

Answer part2(const Input& in) {
  size_t i = 0;
  bool is_red;
  return sum_value(in.text, i, is_red);
}
