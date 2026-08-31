#include "aoc.h"


size_t in_memory_length(string input) 
{
  size_t length{0};

  for (size_t i = 1; i < input.size() - 1;)
  {
    if (input[i] == '\\')
      i += input[i + 1] == 'x' ? 4 : 2;
    else
      ++i;

    ++length;
  }

  return length;
}

Answer part1(const Input& in) {
    int answer{0};
    for (const string& line: in.lines()) {
      answer += line.size() - in_memory_length(line);
    }
    return answer;
}

size_t expanded_delta(string line)
{
  if (line.size() == 2) return 4;
  int counter = 0;
  for (int i = 1; i < line.size() - 1; ++i)
  {
    if (line[i] == '\\' || line[i] == '\"') counter += 1;
  }
  return 4 + counter;
}

Answer part2(const Input& in) {
  int answer = 0;
  for (const string& line : in.lines())
  {
    answer += expanded_delta(line);
  }
  return answer;
}


