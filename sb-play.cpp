// Magnus Terry
// 5/6/2025
// This program "plays" a game of superball by reading a board from standard input and
// outputting moves to standard output. The program tries to find the best swaps to get the best possible score.

#include "disjoint.h"
#include <iostream>
#include <map>
#include <set>
#include <cstdio>
#include <cstring>

using namespace std;

class Superball
{
public:
  // struct to hold meta data about each scoring position
  struct SetData
  {
    char color;
    int Size;
    set<pair<int, int>> scoringCell;
    bool isGoal;
  };

  Superball(int argc, char **argv);
  void analyze_superball(DisjointSet &ds);
  void print(DisjointSet &ds);
  int player(DisjointSet &ds);
  int r;
  int c;
  int mss;
  int empty;
  vector<int> board;
  vector<int> goals;
  vector<int> colors;
  // used map of struct to hold meta data
  map<int, SetData> setData;
};

void usage(const char *s)
{
  if (s != NULL)
    fprintf(stderr, "%s\n", s);
  exit(1);
}

Superball::Superball(int argc, char **argv)
{

  int i, j;
  string s;

  if (argc != 5)
    usage(NULL);

  if (sscanf(argv[1], "%d", &r) == 0 || r <= 0)
    usage("Bad rows");
  if (sscanf(argv[2], "%d", &c) == 0 || c <= 0)
    usage("Bad cols");
  if (sscanf(argv[3], "%d", &mss) == 0 || mss <= 0)
    usage("Bad min-score-size");

  colors.resize(256, 0);

  for (i = 0; i < (int)strlen(argv[4]); i++)
  {
    if (!isalpha(argv[4][i]))
      usage("Colors must be distinct letters");
    if (!islower(argv[4][i]))
      usage("Colors must be lowercase letters");
    if (colors[argv[4][i]] != 0)
      usage("Duplicate color");
    colors[argv[4][i]] = 2 + i;
    colors[toupper(argv[4][i])] = 2 + i;
  }

  board.resize(r * c);
  goals.resize(r * c, 0);

  empty = 0;

  for (i = 0; i < r; i++)
  {
    if (!(cin >> s))
    {
      fprintf(stderr, "Bad board: not enough rows on standard input\n");
      exit(1);
    }
    if ((int)s.size() != c)
    {
      fprintf(stderr, "Bad board on row %d - wrong number of characters.\n", i);
      exit(1);
    }
    for (j = 0; j < c; j++)
    {
      if (s[j] != '*' && s[j] != '.' && colors[s[j]] == 0)
      {
        fprintf(stderr, "Bad board row %d - bad character %c.\n", i, s[j]);
        exit(1);
      }
      board[i * c + j] = s[j];
      if (board[i * c + j] == '.')
        empty++;
      if (board[i * c + j] == '*')
        empty++;
      if (isupper(board[i * c + j]) || board[i * c + j] == '*')
      {
        goals[i * c + j] = 1;
        board[i * c + j] = tolower(board[i * c + j]);
      }
    }
  }
}

void Superball::analyze_superball(DisjointSet &ds)
{
  // initialize each element as its own set
  for (int i = 0; i < r * c; i++)
  {
    if (board[i] != '.' && board[i] != '*')
    {

      setData[i].Size = 1;
      setData[i].color = board[i];
      setData[i].isGoal = goals[i] != 0;

      if (goals[i] != 0)
      {
        int row = i / c;
        int col = i % c;
        setData[i].scoringCell.insert(make_pair(row, col));
      }
    }
  }

  // find horozontial pairs
  for (int i = 0; i < r; i++)
  {
    for (int j = 0; j < c - 1; j++)
    {
      int element = i * c + j;
      int rightIndex = element + 1;
      // union the elements if they are a valid char
      if (board[element] == board[rightIndex] && (board[element] != '.' && board[element] != '*'))
      {
        int r1 = ds.Find(element);
        int r2 = ds.Find(rightIndex);
        if (r1 != r2)
        {
          int set = ds.Union(r1, r2);

          // populate map with meta data
          setData[set].Size = setData[r1].Size + setData[r2].Size;
          setData[set].isGoal = setData[r1].isGoal || setData[r2].isGoal;
          setData[set].color = board[element];

          // for each set, if it has a goal cell, insert scoring cells
          if (setData[set].isGoal)
          {
            if (setData[set].scoringCell.empty())
            {
              if (goals[element] != 0)
              {
                setData[set].scoringCell.clear();
                setData[set].scoringCell.insert(make_pair(i, j));
              }
              if (goals[rightIndex] != 0)
              {
                setData[set].scoringCell.clear();
                setData[set].scoringCell.insert(make_pair(i, j + 1));
              }
            }
          }
        }
      }
    }
  }

  // find vertical pairs
  for (int i = 0; i < r - 1; i++)
  {
    for (int j = 0; j < c; j++)
    {
      int element = i * c + j;
      int belowIndex = (i + 1) * c + j;
      // union the elements if they are a valid char
      if (board[element] == board[belowIndex] && (board[element] != '.' && board[element] != '*'))
      {
        int r1 = ds.Find(element);
        int r2 = ds.Find(belowIndex);
        if (r1 != r2)
        {
          int set = ds.Union(r1, r2);

          // populate map with meta data
          setData[set].Size = setData[r1].Size + setData[r2].Size;
          setData[set].isGoal = setData[r1].isGoal || setData[r2].isGoal;
          setData[set].color = board[element];

          // for each set, if it has a goal cell, insert scoring cells
          if (setData[set].isGoal)
          {
            if (setData[set].scoringCell.empty())
            {
              if (goals[element] != 0)
              {
                setData[set].scoringCell.clear();
                setData[set].scoringCell.insert(make_pair(i, j));
              }
              if (goals[belowIndex] != 0)
              {
                setData[set].scoringCell.clear();
                setData[set].scoringCell.insert(make_pair(i + 1, j));
              }
            }
          }
        }
      }
    }
  }
  // merge data into root (the print function only prints roots representatives to avoid duplicates)
  for (int i = 0; i < r * c; i++)
  {
    int root = ds.Find(i);
    if (i != root)
    {
      if (setData[root].scoringCell.empty())
      {
        setData[root].scoringCell = setData[i].scoringCell;
      }
    }
  }
}

void trySwap(Superball *s, int i, int j, bool &foundScorable)
{
  // ignore invalid swaps
  if (s->board[i] == '.' || s->board[i] == '*' ||
      s->board[j] == '.' || s->board[j] == '*' ||
      s->board[i] == s->board[j])
    return;

  swap(s->board[i], s->board[j]);

  DisjointSetByRankWPC ds(s->r * s->c);
  s->setData.clear();
  s->analyze_superball(ds);

  for (map<int, Superball::SetData>::iterator it = s->setData.begin(); it != s->setData.end(); ++it)
  {
    const Superball::SetData &data = it->second;
    if (data.isGoal && data.Size >= s->mss && !data.scoringCell.empty())
    {
      // found scoring swap
      int r1 = i / s->c;
      int c1 = i % s->c;
      int r2 = j / s->c;
      int c2 = j % s->c;
      cout << "SWAP " << r1 << " " << c1 << " " << r2 << " " << c2 << endl;
      foundScorable = true;

      swap(s->board[i], s->board[j]);
      return;
    }
  }

  // undo the swap
  swap(s->board[i], s->board[j]);
}

int main(int argc, char **argv)
{
  Superball *s;
  s = new Superball(argc, argv);
  DisjointSetByRankWPC ds(s->r * s->c);

  // try to score first
  s->setData.clear();
  s->analyze_superball(ds);
  for (map<int, Superball::SetData>::iterator it = s->setData.begin(); it != s->setData.end(); ++it)
  {
    const Superball::SetData &data = it->second;
    if (data.Size >= s->mss && data.isGoal && !data.scoringCell.empty())
    {
      pair<int, int> cell = *(data.scoringCell.begin());
      cout << "SCORE " << cell.first << " " << cell.second << endl;
      delete s;
      return 0;
    }
  }

  // try all possible swaps
  bool foundScorable = false;
  for (int i = 0; i < s->r * s->c && !foundScorable; i++)
  {
    if (s->board[i] == '.' || s->board[i] == '*')
      continue;

    // check all possible swaps
    for (int j = i + 1; j < s->r * s->c && !foundScorable; j++)
    {
      if (s->board[j] == '.' || s->board[j] == '*')
        continue;

      trySwap(s, i, j, foundScorable);
    }
  }

  // if no scoring swap found make the first valid swap
  if (!foundScorable)
  {
    for (int i = 0; i < s->r * s->c; i++)
    {
      if (s->board[i] == '.' || s->board[i] == '*')
        continue;

      for (int j = i + 1; j < s->r * s->c; j++)
      {
        if (s->board[j] == '.' || s->board[j] == '*')
          continue;

        int r1 = i / s->c;
        int c1 = i % s->c;
        int r2 = j / s->c;
        int c2 = j % s->c;
        cout << "SWAP " << r1 << " " << c1 << " " << r2 << " " << c2 << endl;
        delete s;
        return 0;
      }
    }
  }

  delete s;
  return 0;
}
