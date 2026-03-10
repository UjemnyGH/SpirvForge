#pragma once
#ifndef _SPIRV_FORGE_GLSL_PREPROCESSOR_
#define _SPIRV_FORGE_GLSL_PREPROCESSOR_

#include <string>
#include <cstdint>
#include <vector>
#include <optional>

namespace sf {
  class GlslPreprocessor {
  private:
    enum DirectiveType_e {
      DirectiveType_None = 0,
      DirectiveType_Define,
      DirectiveType_Undef,
      DirectiveType_If,
      DirectiveType_Ifdef,
      DirectiveType_Ifndef,
      DirectiveType_Else,
      DirectiveType_Elif,
      DirectiveType_Endif,
      DirectiveType_Error,
      DirectiveType_Pragma,
      DirectiveType_Extension,
      DirectiveType_Version,
      DirectiveType_Line
    };

    struct PreprocessorDefines {
      std::string name;
      std::vector<std::string> arguments;
      std::string content;
    };

    struct helper_Directive {
      std::string name;
      DirectiveType_e type;
    };

    const helper_Directive mDirectives[13] = {
      { "define",    DirectiveType_Define },
      { "undef",     DirectiveType_Undef },
      { "if",        DirectiveType_If },
      { "ifdef",     DirectiveType_Ifdef },
      { "ifndef",    DirectiveType_Ifndef },
      { "else",      DirectiveType_Else },
      { "elif",      DirectiveType_Elif },
      { "endif",     DirectiveType_Endif },
      { "error",     DirectiveType_Error },
      { "pragma",    DirectiveType_Pragma },
      { "extension", DirectiveType_Extension },
      { "version",   DirectiveType_Version },
      { "line",      DirectiveType_Line }
    };

    std::vector<uint8_t> mPreprocessedCode;
    std::vector<PreprocessorDefines> mDefines;
    std::string mErrorMessages;

    bool _isDefined(std::string const& name);

    std::optional<std::string&> _getDefineContent(std::string const& name);

    // content is entire directive, every funtion return bytes to skip in the file

    uint32_t _define(std::string const& content);

    uint32_t _undef(std::string const& content);

    uint32_t _resolveDefine(std::string const& content);

    uint32_t _if(std::string const& content);

    uint32_t _ifdef(std::string const& content);

    uint32_t _ifndef(std::string const& content);

    uint32_t _else();

    uint32_t _elif(std::string const& content);

    uint32_t _endif();

    uint32_t _error(std::string const& content);

    uint32_t _pragma(std::string const& content);

    uint32_t _extension(std::string const& content);

    uint32_t _version(std::string const& content);

    uint32_t _line(std::string const& content);

    uint32_t _defineDefaults();

  public:
    /**
     * @brief Preprocess glsl source code
     * 
     * @param glslCode source code
     * @return std::string error messages
     */
    std::string preprocess(std::vector<uint8_t> const& glslCode);

    inline std::vector<uint8_t>& get();
  };
}

#endif