#include "sfGLSL/spirv_forge_glsl_lexer_keywords.h"

const bool sf::Token::operator==(Token const & tok) const {
  return (type == tok.type && subtype == tok.subtype && keyword == tok.keyword && text == tok.text);
}

const bool sf::Token::operator!=(Token const & tok) const {
  return (type != tok.type || subtype != tok.subtype || keyword != tok.keyword || text != tok.text);
}