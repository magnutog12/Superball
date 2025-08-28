/*
Magnus Terry
03/03/2025
This program analyzes a single board state of the superball game
using disjoint sets to gather data about scoring cells.
*/
#include <cstdio>
#include <cstring>
#include <iostream>
#include <vector>

#include "disjoint.h"
#include <set>
#include <vector>
#include <map>
using namespace std;

class Superball {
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
    int r;
    int c;
    int mss;
    int empty;
    vector <int> board;
    vector <int> goals;
    vector <int> colors;
    // used map of struct to hold meta data
    map<int, SetData> setData;
};

void usage(const char *s) 
{
  fprintf(stderr, "usage: sb-analyze rows cols min-score-size colors\n");
  if (s != NULL) fprintf(stderr, "%s\n", s);
  exit(1);
}

Superball::Superball(int argc, char **argv)
{

  int i, j;
  string s;

  if (argc != 5) usage(NULL);

  if (sscanf(argv[1], "%d", &r) == 0 || r <= 0) usage("Bad rows");
  if (sscanf(argv[2], "%d", &c) == 0 || c <= 0) usage("Bad cols");
  if (sscanf(argv[3], "%d", &mss) == 0 || mss <= 0) usage("Bad min-score-size");

  colors.resize(256, 0);

  for (i = 0; i < (int) strlen(argv[4]); i++) {
    if (!isalpha(argv[4][i])) usage("Colors must be distinct letters");
    if (!islower(argv[4][i])) usage("Colors must be lowercase letters");
    if (colors[argv[4][i]] != 0) usage("Duplicate color");
    colors[argv[4][i]] = 2+i;
    colors[toupper(argv[4][i])] = 2+i;
  }

  board.resize(r*c);
  goals.resize(r*c, 0);

  empty = 0;

  for (i = 0; i < r; i++) {
    if (!(cin >> s)) {
      fprintf(stderr, "Bad board: not enough rows on standard input\n");
      exit(1);
    }
    if ((int) s.size() != c) {
      fprintf(stderr, "Bad board on row %d - wrong number of characters.\n", i);
      exit(1);
    }
    for (j = 0; j < c; j++) {
      if (s[j] != '*' && s[j] != '.' && colors[s[j]] == 0) {
        fprintf(stderr, "Bad board row %d - bad character %c.\n", i, s[j]);
        exit(1);
      }
      board[i*c+j] = s[j];
      if (board[i*c+j] == '.') empty++;
      if (board[i*c+j] == '*') empty++;
      if (isupper(board[i*c+j]) || board[i*c+j] == '*') {
        goals[i*c+j] = 1;
        board[i*c+j] = tolower(board[i*c+j]);
      }
    }
  }
}

void Superball::analyze_superball(DisjointSet &ds)
{
    // initialize each element as its own set
    for(int i = 0; i < r * c; i++){
      if(board[i] != '.' && board[i] != '*'){
        
        setData[i].Size = 1;
        setData[i].color = board[i];
        setData[i].isGoal = goals[i] != 0;
        
        if(goals[i] != 0){
          int row = i / c;
          int col = i % c;
          setData[i].scoringCell.insert(make_pair(row, col));
      }
      }
    }

    // find horozontial pairs
    for(int i = 0; i < r; i++){
      for(int j = 0; j < c - 1; j++){
        int element = i * c + j;
        int rightIndex = element + 1;
        // union the elements if they are a valid char
        if(board[element] == board[rightIndex]
         && (board[element] != '.' && board[element] != '*'))
        {
          int r1 = ds.Find(element);
          int r2 = ds.Find(rightIndex);
          if(r1 != r2){
            int set = ds.Union(r1, r2);

            // populate map with meta data 
            setData[set].Size = setData[r1].Size + setData[r2].Size;
            setData[set].isGoal = setData[r1].isGoal || setData[r2].isGoal;
            setData[set].color = board[element];
            
            // for each set, if it has a goal cell, insert scoring cells
            if(setData[set].isGoal){
              if(setData[set].scoringCell.empty()){
                if(goals[element] != 0){
                  setData[set].scoringCell.clear();
                  setData[set].scoringCell.insert(make_pair(i, j));
                }
                if(goals[rightIndex] != 0){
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
    for(int i = 0; i < r - 1; i++){
      for(int j = 0; j < c; j++){
        int element = i * c + j;
        int belowIndex = (i + 1) * c + j;
         // union the elements if they are a valid char
        if(board[element] == board[belowIndex]
         && (board[element] != '.' && board[element] != '*'))
        {
          int r1 = ds.Find(element);
          int r2 = ds.Find(belowIndex);
          if(r1 != r2){
            int set = ds.Union(r1, r2);
              
            // populate map with meta data 
            setData[set].Size = setData[r1].Size + setData[r2].Size;
            setData[set].isGoal = setData[r1].isGoal || setData[r2].isGoal;
            setData[set].color = board[element];

            // for each set, if it has a goal cell, insert scoring cells
            if(setData[set].isGoal){
              if(setData[set].scoringCell.empty()){
                if(goals[element] != 0){
                  setData[set].scoringCell.clear();
                  setData[set].scoringCell.insert(make_pair(i, j));
                }
                if(goals[belowIndex] != 0){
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
    for(int i = 0; i < r * c; i++){
      int root = ds.Find(i);
      if(i != root){
        if(setData[root].scoringCell.empty()){
          setData[root].scoringCell = setData[i].scoringCell;
        }
      }
    }
}

void Superball::print(DisjointSet &ds)
{
  printf("Scoring sets: \n");
  for(map<int, SetData>::iterator it = setData.begin(); it != setData.end(); it++){
    // check if conditions are met
    if(it->second.Size >= mss && it->second.color != 0 
      && it->second.isGoal && !it->second.scoringCell.empty()){
      
      // ensure that you only print root representatives to avoid duplicate prints
      int root = ds.Find(it->first);  
      if(it->first != root) continue;
    
        printf(" Size: %2d ", it->second.Size);
        printf(" Char: %c ", it->second.color);
        
        printf(" Scoring Cell: ");
        for(set<pair<int, int>>::iterator iq = it->second.scoringCell.begin(); iq != it->second.scoringCell.end(); iq++){     
          printf("%d,%d", iq->first, iq->second);
        }
        printf("\n");
    }
  }
}

int main(int argc, char **argv)
{
  Superball *s;
  
  s = new Superball(argc, argv);

  DisjointSetByRankWPC ds(s->r*s->c);

  s->analyze_superball(ds);

  s->print(ds);
  
}
