#include "sfGLSL/spirv_forge_glsl_lexer_broad.h"

bool sf::GlslLexerBroad::_isWhite(uint8_t c) {
  return c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == '\f';
}

uint8_t sf::GlslLexerBroad::_isOperator(uint8_t const* str) {
  if(str[0] == '?' || str[0] == ':')
    return 1;

  if(str[0] == '-' || str[0] == '+' || str[0] == '*' || str[0] =='/' || str[0] == '%' || str[0] == '<' || str[0] == '>' || str[0] == '!' || str[0] == '&' 
    || str[0] == '|' || str[0] == '^' || str[0] == '~' || str[0] == '=') {
    if(str[1] == '=' || str[1] == '&' || str[1] == '|' || str[1] == '<' || str[1] == '>' || str[1] == '^') {
      if(str[2] == '=')
        return 3;

      return 2;
    }
    
    return 1;
  }

  return 0;
}

bool sf::GlslLexerBroad::_isPunctuator(uint8_t c) {
  return c == '.' || c == ',' || c == ';' || c == '[' || c == ']' || c == '{' || c == '}' || c == '(' || c == ')';
}

bool sf::GlslLexerBroad::_isNumeric(std::string const & str) {
  for(size_t i = 0; i <  str.length(); i++) {
    if(!std::isdigit(str[i]) && str[i] != '.' && str[i] != 'l' && str[i] != 'L' && str[i] != 'f' && str[i]  != 'F' && str[i] != 'u' && str[i] != 'U')
      return false;
  }

  return true;
}

bool sf::GlslLexerBroad::_isHex(std::string const & str) {
  for(size_t i = 0; i < str.length(); i++) {
    if(!std::isdigit(str[i]) && str[i] != 'x' && str[i] != 'X' && str[i] != 'u' && str[i] != 'U' 
      && !(str[i] >= 'A' && str[i] <= 'F') && !(str[i] >= 'a' && str[i] <= 'f'))
      return false;
  }

  return true;
}

sf::Token sf::GlslLexerBroad::_isKeyword(std::string const & str) {
  auto it = gKeywordsLookup.find(str);

  if(it != gKeywordsLookup.end())
    return it->second;  

  return nulltok;
}

sf::Token sf::GlslLexerBroad::_isLiteral(std::string const & str) {
  // Booleans have only 2 states, true or false, so check for that
  if(str == "true" || str == "false")
    return {TokenType_Literal, TokenSubtype_LiteralBool, TokenKeyword_None, str}; 

  // Hex must have x or X as second character
  if(str.length() > 2 && str[0] == '0' && (str[1] == 'x' || str[1] == 'X') && _isHex(str))
    return {TokenType_Literal, TokenSubtype_LiteralHex, TokenKeyword_None, str}; 

  // If there is U or u at the end, it must be uint
  if(str.length() > 1 && (*str.rbegin() == 'u' || *str.rbegin() == 'U') && _isNumeric(str))
    return {TokenType_Literal, TokenSubtype_LiteralUint, TokenKeyword_None, str}; 

  // If there is l or L at the end, it must be double
  if(str.length() > 1 && (*str.rbegin() == 'l' || *str.rbegin() == 'L' || *(str.rbegin() - 1) == 'l' || *(str.rbegin() - 1) == 'L') && _isNumeric(str))
    return {TokenType_Literal, TokenSubtype_LiteralDouble, TokenKeyword_None, str};

  // Try to find a dot character ('.') in some place, if there is one, it must be a float
  for(auto c : str) {
    if(c == '.')
      return {TokenType_Literal, TokenSubtype_LiteralFloat, TokenKeyword_None, str};
  }

  // Check if some character is not a digit in a string, if there is one, then it is None subtype
  for(size_t i = 0; i < str.length(); i++) {
    // If there is minus sign ('-') in other place than 0, then ret None value
    if(str[i] == '-' && i != 0)
      return nulltok;

    if(!std::isdigit(str[i]) && str[i] != '-')
      return nulltok;
  }
  
  // If all characers are between '0' and '9' or are '-', it must be int
  return {TokenType_Literal, TokenSubtype_LiteralInt, TokenKeyword_None, str};
}

void sf::GlslLexerBroad::_addToken(std::string const & str) {
  Token result;

  result = _isLiteral(str);

  if(result != nulltok) {
    mTokens.push_back(result);

    return;
  }

  result = _isKeyword(str);

  if(result != nulltok) {
    mTokens.push_back(result);

    return;
  }

  mTokens.push_back({TokenType_Identifier, TokenSubtype_None, TokenKeyword_None, str});
}

std::vector<sf::Token>& sf::GlslLexerBroad::get() {
  return mTokens;
}

void sf::GlslLexerBroad::parseGLSL(std::vector<uint8_t> const & code) {
  uint8_t *p = (uint8_t*)&code[0];
  std::string token;

  while(p < (&code[0] + code.size())) {
    // Resolve multiline comments (skip them)
    if(p[0] == '/' && p[1] == '*') {
      bool endOfComment = false;
      while(!endOfComment) {
        if(p[0] == '*' && p[1] == '/')
          endOfComment = true;

        p++;
      }

      p++;

      continue;
    }

    // Resolve single line comments (also skip them)
    if(p[0] == '/' && p[1] == '/') {
      while(*p != '\n')
        p++;
      
      continue;
    }

    // On every white character resolve token string 
    if(_isWhite(*p)) {
      // Tho some string must exist, we cannot reolve nothing
      if(token.length() <= 0) {
        continue;
      }
      
      _addToken(token);

      token.clear();
      // Skip white space
      p++;

      // Skip everything else
      continue;
    }

    // If p + 1 is not a digit (p can be '.', which is a punctuator) and p is a punctuator, then also resolve token
    if((!std::isdigit(*(p + 1)) || *p != '.') && _isPunctuator(*p)) {
      // Everything before punctuator
      if(token.length() > 0)
        _addToken(std::string(token.begin(), token.end()));

      mTokens.push_back({TokenType_Punctuation, TokenSubtype_None, TokenKeyword_None, std::string(1, *(char*)p)});

      token.clear();
      // Skip punct
      p++;

      continue;
    }

    // Check if we have operator, operator can be of size 1, 2 or 3
    uint32_t operatorTokenLength = _isOperator(p);

    // Do basically the same as for resolving punctuator, but for operator
    if(operatorTokenLength) {
      // Everything before operator
      if(token.length() > 0)
        _addToken(std::string(token.begin(), token.end()));

      std::string op(1, (char)p[0]);

      for(uint32_t i = 1; i < operatorTokenLength; i++) {
        op += p[i];
      }

      mTokens.push_back({TokenType_Operator, TokenSubtype_None, TokenKeyword_None, op});

      token.clear();

      // This just add operator length as it is not always and only 1
      p += operatorTokenLength;

      continue;
    }

    token += *p;

    // Go to the next character
    p++;
  }
}