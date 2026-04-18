#include <iostream>
#include <string>
#include <vector>
#include "Parser.hpp"

piece_t Parser::parsePiece(std::string token)
{
  if (token == "AA")
    return CROSS;

  if (token.length() == 1)
  {
    piece_t p = token[0] - 'A';
    if (p >= SPOOL_LEFT && p <= STRAIGHT_VERTICAL)
      return p;
  }

  std::cout << "Parsing error : invalid piece(" << token << ')' << std::endl;
  return BLOCKER;
}

board_t Parser::parseCompactBoard(std::string input)
{
  board_t board;
  for (int i = 0; i < BOARD_WIDTH * BOARD_HEIGHT; i++)
  {
    if (i < (int) input.length())
      board[i] = parsePiece(input.substr(i, 1));
    else
      board[i] = BLOCKER;
  }

  return board;
}

board_t Parser::parseBoardTokens(std::vector<std::string> tokens)
{
  std::string compactInput;
  for (int i = 0; i < (int) tokens.size(); i++)
    compactInput += tokens[i];

  if ((int) compactInput.length() == BOARD_WIDTH * BOARD_HEIGHT)
    return parseCompactBoard(compactInput);

  board_t board;
  for (int i = 0; i < BOARD_WIDTH * BOARD_HEIGHT; i++)
  {
    if (i < (int) tokens.size())
      board[i] = parsePiece(tokens[i]);
    else
      board[i] = BLOCKER;
  }

  return board;
}

board_t Parser::parseBoardString(std::string input)
{
  std::vector<std::string> tokens;
  std::string token;

  for (int i = 0; i < (int) input.length(); i++)
  {
    if (input[i] == ' ' || input[i] == '\t' || input[i] == '\r' || input[i] == '\n')
    {
      if (!token.empty())
      {
        tokens.push_back(token);
        token.clear();
      }
    }
    else
    {
      token += input[i];
    }
  }

  if (!token.empty())
    tokens.push_back(token);

  return parseBoardTokens(tokens);
}

board_t Parser::parseBoard()
{
  std::vector<std::string> tokens;
  std::string token;
  while ((int) tokens.size() < BOARD_WIDTH * BOARD_HEIGHT && std::cin >> token)
  {
    tokens.push_back(token);
    if ((int) token.length() == BOARD_WIDTH * BOARD_HEIGHT)
      break;

    int compactLength = 0;
    for (int i = 0; i < (int) tokens.size(); i++)
      compactLength += (int) tokens[i].length();
    if (compactLength == BOARD_WIDTH * BOARD_HEIGHT)
      break;
  }

  return parseBoardTokens(tokens);
}
