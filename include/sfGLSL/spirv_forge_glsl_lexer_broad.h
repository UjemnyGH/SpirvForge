#pragma once
#ifndef _SPIRV_FORGE_GLSL_PARSER_BROAD_
#define _SPIRV_FORGE_GLSL_PARSER_BROAD_

#include "spirv_forge_glsl_lexer_keywords.h"

namespace sf {
  class GlslLexerBroad {
  private:
    std::vector<Token> mTokens;

    bool _isWhite(uint8_t c);

    uint8_t _isOperator(uint8_t const* str);

    bool _isPunctuator(uint8_t c);

    bool _isNumeric(std::string const & str);

    bool _isHex(std::string const & str);

    Token _isKeyword(std::string const & str);

    Token _isLiteral(std::string const & str);

    void _addToken(std::string const & str);

  public:
    GlslLexerBroad() = default;

    std::vector<Token>& get();

    void parseGLSL(std::vector<uint8_t> const & code);
  };
}

#endif