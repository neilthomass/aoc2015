#include "aoc.h"


struct Instr {
  int op;
  int x1, y1, x2, y2;
};

vector<int> extract_nums(const string& s)
{
  vector<int> out;
  for (size_t i = 0; i < s.size();) {
    if (s[i] >= '0' && s[i] <= '9')
    {
      size_t start = i;
      while ( i < s.size() && s[i] >= '0' && s[i] <= '9') ++i;
      out.push_back(stoi(s.substr(start, i - start)));
    } else {
      i++;
    }
  }
  return out;
}

vector<Instr> parse(const Input& in)
{
  vector<Instr> out;
  for (const string& line : in.lines())
  {
    int op;
    if (line.starts_with("turn on")) op = 0;
    else if (line.starts_with("turn off")) op = 1;
    else if (line.starts_with("toggle")) op = 2;
    else continue;

    vector<int> n = extract_nums(line);
    if (n.size() != 4) continue;

    out.push_back({op, n[0], n[1], n[2], n[3]});
  }
  return out;
}


Answer part1(const Input& in) {
  vector<vector<bool>> grid(1000, vector<bool>(1000, false));

  for (const Instr& ins : parse(in))
  {
    for (int x = ins.x1; x <= ins.x2; x++) 
    {
      for (int y = ins.y1; y <= ins.y2; y++)
      {
        if (ins.op == 0) grid[x][y] = true;
        else if (ins.op == 1) grid[x][y] = false;
        else grid[x][y] = !grid[x][y];
      }

    }
  }
  long long count = 0;
  for (const auto& row: grid)
    for (bool b: row)
      if (b) ++count;

  return count;
}
Answer part2(const Input& in) 
{
  vector<vector<int>> grid(1000, vector<int>(1000, 0));

  for (const Instr& ins: parse(in))
  {
    for (int x = ins.x1; x <= ins.x2; x++)
    {
      for (int y = ins.y1; y <= ins.y2; y++)
      {
        if (ins.op == 0) grid[x][y] += 1;
        else if (ins.op == 1) grid[x][y] = max(0, grid[x][y] - 1);
        else grid[x][y] += 2;
      }
    }
  }
  long long brightness = 0;
  for (const auto& row: grid)
    for (int v : row)
      brightness += v;

  return brightness;
}