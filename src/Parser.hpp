#ifndef PARSER_HPP
#define PARSER_HPP

#include "Definitions.hpp"
#include <string>
#include <vector>

class Parser
{
public:
  board_t parseBoard();
  board_t parseBoardString(std::string input);
  board_t parseBoardTokens(std::vector<std::string> tokens);
private:
  piece_t parsePiece(std::string token);
  board_t parseCompactBoard(std::string input);
};

#endif
