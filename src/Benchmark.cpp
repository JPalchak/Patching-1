#include <chrono>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <time.h>
#include <vector>
#include "Game.hpp"
#include "Parser.hpp"

struct benchmark_board_t
{
  std::string name;
  std::string input;
};

static std::string trim(std::string input)
{
  while (!input.empty() && (input[0] == ' ' || input[0] == '\t' || input[0] == '\r' || input[0] == '\n'))
    input.erase(0, 1);
  while (!input.empty())
  {
    char c = input[input.length() - 1];
    if (c != ' ' && c != '\t' && c != '\r' && c != '\n')
      break;
    input.erase(input.length() - 1, 1);
  }
  return input;
}

static std::vector<benchmark_board_t> loadBoards(std::string path)
{
  std::ifstream file(path.c_str());
  std::vector<benchmark_board_t> boards;
  std::string currentName;
  std::string line;

  if (!file)
  {
    std::cout << "missing boards file " << path << std::endl;
    return boards;
  }

  while (std::getline(file, line))
  {
    line = trim(line);
    if (line.empty())
      continue;

    if (line[0] == '#')
    {
      currentName = trim(line.substr(1));
      continue;
    }

    std::stringstream defaultName;
    defaultName << "board-" << (boards.size() + 1);

    benchmark_board_t board;
    board.name = currentName.empty() ? defaultName.str() : currentName;
    board.input = line;
    boards.push_back(board);
    currentName.clear();
  }

  return boards;
}

static int runBoard(board_t board, double seconds)
{
  Game game(board);
  int bestScore = 0;
  std::chrono::steady_clock::time_point deadline =
    std::chrono::steady_clock::now() + std::chrono::milliseconds((int) (seconds * 1000.0));

  while (std::chrono::steady_clock::now() < deadline)
  {
    board_t candidate = game.randomPermutation();
    (void) candidate;

    int score = game.isValid();
    if (score > bestScore)
      bestScore = score;
  }

  return bestScore;
}

int main(int argc, char **argv)
{
  std::string path = argc > 1 ? argv[1] : "benchmarks/boards.txt";
  double seconds = argc > 2 ? std::atof(argv[2]) : 2.0;

  if (seconds <= 0)
  {
    std::cout << "seconds must be positive" << std::endl;
    return 1;
  }

  srand((unsigned int) time(NULL));

  Parser parser;
  std::vector<benchmark_board_t> boards = loadBoards(path);
  if (boards.empty())
  {
    std::cout << "no boards found in " << path << std::endl;
    return 1;
  }

  for (int i = 0; i < (int) boards.size(); i++)
  {
    board_t board = parser.parseBoardString(boards[i].input);
    int score = runBoard(board, seconds);
    std::cout << (i + 1) << " best=" << score << " seconds=" << seconds << " " << boards[i].name << std::endl;
  }

  return 0;
}
