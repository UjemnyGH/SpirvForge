#include "spirv_forge_glsl_preprocessor.h"
#include <iterator>

bool sf::GlslPreprocessor::_isDefined(std::string const& name) {
  for(auto define : mDefines) {
    if(define.name == name)
      return true;
  }

  return false;
}

std::optional<std::string&> sf::GlslPreprocessor::_getDefineContent(std::string const& name) {
  for(auto define : mDefines) {
    if(define.name == name)
      return define.content;
  }

  return std::nullopt;
}

uint32_t sf::GlslPreprocessor::_define(std::string const& content) {
  mDefines.push_back(PreprocessorDefines());

  size_t usedNameOffset = content.find_first_of(' ', 9);
  
  if(usedNameOffset == std::string::npos)
    usedNameOffset = content.find_first_of('(', 9);
  
  size_t contentOffset = usedNameOffset;

  // +9 to skip #define
  mDefines.rbegin()->name.assign(content.begin() + 9, content.begin() + usedNameOffset - 1);

  if(content[usedNameOffset] == '(') {
    size_t argsIter = usedNameOffset + 1;
    std::string argName;

    // Add all arguments
    while(content[argsIter] != ')') {
      if(content[argsIter] == ',') {
        mDefines.rbegin()->arguments.push_back(argName);
        argName.clear();

        argsIter++;
      }

      if(content[argsIter] != ' ' && content[argsIter] != '\t' && content[argsIter] != '\r' && content[argsIter] != '\n')
        argName += content[argsIter];

      argsIter++;
    }

    contentOffset = argsIter + 1;
  }

  std::string defineContent, realContentTmp;
  defineContent.assign(content.begin() + contentOffset, content.end());

  size_t contentIter = 0;
  
  // Remove '/' from content
  while(defineContent[contentIter]) {
    if(defineContent[contentIter] != '\\')
      realContentTmp += defineContent[contentIter];

    contentIter++;
  }

  mDefines.rbegin()->content.assign(realContentTmp.begin(), realContentTmp.end());

  return content.size();
}

uint32_t sf::GlslPreprocessor::_undef(std::string const& content) {
  if(_isDefined(std::string(content.begin() + 7, content.end()))) {
    size_t iter = 0;

    for(auto define : mDefines) {
      if(define.name == std::string(content.begin() + 7, content.end()))
        break;

      iter++;
    }

    mDefines.erase(mDefines.begin() + iter);
  }

  return content.size();
}

uint32_t sf::GlslPreprocessor::_resolveDefine(std::string const& content) {
  
}

uint32_t sf::GlslPreprocessor::_if(std::string const& content) {

}

uint32_t sf::GlslPreprocessor::_ifdef(std::string const& content) {

}

uint32_t sf::GlslPreprocessor::_ifndef(std::string const& content) {

}

uint32_t sf::GlslPreprocessor::_else() {

}

uint32_t sf::GlslPreprocessor::_elif(std::string const& content) {

}

uint32_t sf::GlslPreprocessor::_endif() {

}

uint32_t sf::GlslPreprocessor::_error(std::string const& content) {
  std::optional<std::string&> line = _getDefineContent("_LINE_");

  if(line.has_value())
    mErrorMessages += line.value() + " | ";

  std::copy(content.begin(), content.end() - 1, std::back_inserter(mErrorMessages));
  mErrorMessages += "/n";

  return content.size();
}

uint32_t sf::GlslPreprocessor::_pragma(std::string const& content) {
  return content.size();
}

uint32_t sf::GlslPreprocessor::_extension(std::string const& content) {

}

uint32_t sf::GlslPreprocessor::_version(std::string const& content) {

}

uint32_t sf::GlslPreprocessor::_line(std::string const& content) {

}

uint32_t sf::GlslPreprocessor::_defineDefaults() {

}

std::string sf::GlslPreprocessor::preprocess(std::vector<uint8_t> const& glslCode) {

}

inline std::vector<uint8_t>& sf::GlslPreprocessor::get() {
  return mPreprocessedCode;
}