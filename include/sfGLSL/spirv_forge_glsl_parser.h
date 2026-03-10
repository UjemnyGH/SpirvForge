#pragma once
#ifndef _SPIRV_FORGE_GLSL_PARSER_
#define _SPIRV_FORGE_GLSL_PARSER_

namespace sf {
  class GlslParser {
  private:
    
  public:
  };

  class GlslCompiler {
  private:

    struct Variable {
      Qualifier_e qualifier;
      VarType_e type;
      std::string name;
      std::vector<uint8_t> valueBytes;
    };

    struct Structure {
      std::string name;
      std::vector<Variable> fields;
    };

    struct Layout {
      Structure values;
      LayoutAttrib_e attributes;
      uint32_t location;
      uint32_t binding;
      uint32_t set;
      uint32_t pushConstant;
      // X, Y, Z
      uint32_t localSize[3];
    };

    struct Operator {
      Variable lhs, rhs;
      bool lhsIsValue, rhsIsValue;
      Operator *pLhsOp, *pRhsOp;
      OpType_e type;
    };

    struct Function {
      Variable function;
      std::vector<Variable> args;
    };

    struct FnCall {
      FnCallType_e type;
      std::string name;
      std::vector<Variable> args;
    };
  
    struct TokenNode {
      Type_e type;

      union {
        Variable var;
        Structure strct;
        Layout layout;
        Operator op;
        Function fn;
        FnCall fnCall;
      };
    };

    struct helper_Qualifier {
      std::string name;
      Qualifier_e quali;
    };

    struct helper_VariableType {
      std::string name;
      VarType_e type;
      uint32_t size;
    };

    const helper_Qualifier mQualifiers[7] = {
      { "const",   Qualifier_Const   },
      { "in",      Qualifier_In      },
      { "out",     Qualifier_Out     }, 
      { "inout",   Qualifier_Inout   }, 
      { "uniform", Qualifier_Uniform }, 
      { "buffer",  Qualifier_Buffer  },
      { "shared",  Qualifier_Shared  }
    };

    const helper_VariableType mVariableTypes[79] = {
      { "void",                    VarType_Void,                   0   }, 
      { "bool",                    VarType_Bool,                   1   }, 
      { "int",                     VarType_Int,                    4   }, 
      { "uint",                    VarType_Uint,                   4   }, 
      { "float",                   VarType_Float,                  4   }, 
      { "double",                  VarType_Double,                 8   },
      { "vec2",                    VarType_Vec2,                   8   }, 
      { "vec3",                    VarType_Vec3,                   12  }, 
      { "vec4",                    VarType_Vec4,                   16  }, 
      { "dvec2",                   VarType_Dvec2,                  16  }, 
      { "dvec3",                   VarType_Dvec3,                  24  }, 
      { "dvec4",                   VarType_Dvec4,                  32  },
      { "bvec2",                   VarType_Bvec2,                  2   }, 
      { "bvec3",                   VarType_Bvec3,                  3   }, 
      { "bvec4",                   VarType_Bvec4,                  4   }, 
      { "ivec2",                   VarType_Ivec2,                  8   }, 
      { "ivec3",                   VarType_Ivec3,                  12  }, 
      { "ivec4",                   VarType_Ivec4,                  16  }, 
      { "uvec2",                   VarType_Uvec2,                  8   }, 
      { "uvec3",                   VarType_Uvec3,                  12  }, 
      { "uvec4",                   VarType_Uvec4,                  16  },
      { "mat2",                    VarType_Mat2,                   16  }, 
      { "mat3",                    VarType_Mat3,                   36  }, 
      { "mat4",                    VarType_Mat4,                   64  }, 
      { "mat2x2",                  VarType_Mat2x2,                 16  }, 
      { "mat2x3",                  VarType_Mat2x3,                 24  }, 
      { "mat2x4",                  VarType_Mat2x4,                 32  }, 
      { "mat3x2",                  VarType_Mat3x2,                 24  }, 
      { "mat3x3",                  VarType_Mat3x3,                 36  }, 
      { "mat3x4",                  VarType_Mat3x4,                 48  }, 
      { "mat4x2",                  VarType_Mat4x2,                 32  }, 
      { "mat3x4",                  VarType_Mat4x3,                 48  }, 
      { "mat4x4",                  VarType_Mat4x4,                 64  },
      { "sampler2D",               VarType_Sampler2D,              8   }, 
      { "sampler3D",               VarType_Sampler3D,              8   }, 
      { "samplerCube",             VarType_SamplerCube,            8   }, 
      { "sampler2DArray",          VarType_Sampler2DArray,         8   }, 
      { "samplerCubeArray",        VarType_SamplerCubeArray,       8   },
      { "sampler2DShadow",         VarType_Sampler2DShadow,        8   }, 
      { "samplerCubeShadow",       VarType_SamplerCubeShadow,      8   }, 
      { "sampler2DArrayShadow",    VarType_Sampler2DArrayShadow,   8   }, 
      { "samplerCubeArrayShadow",  VarType_SamplerCubeArrayShadow, 8   },
      { "sampler2DMS",             VarType_Sampler2DMS,            8   }, 
      { "sampler2DMSArray",        VarType_Sampler2DMSArray,       8   },
      { "isampler2D",              VarType_Isampler2D,             8   }, 
      { "isampler3D",              VarType_Isampler3D,             8   }, 
      { "isamplerCube",            VarType_IsamplerCube,           8   }, 
      { "isampler2DArray",         VarType_Isampler2DArray,        8   }, 
      { "isamplerCubeArray",       VarType_IsamplerCubeArray,      8   }, 
      { "isampler2DMS",            VarType_Isampler2DMS,           8   }, 
      { "isampler2DMSArray",       VarType_Isampler2DMSArray,      8   },
      { "usampler2D",              VarType_Usampler2D,             8   }, 
      { "usampler3D",              VarType_Usampler3D,             8   }, 
      { "usamplerCube",            VarType_UsamplerCube,           8   }, 
      { "usampler2DArray",         VarType_Usampler2DArray,        8   }, 
      { "usamplerCubeArray",       VarType_UsamplerCubeArray,      8   }, 
      { "usampler2DMS",            VarType_Usampler2DMS,           8   }, 
      { "usampler2DMSArray",       VarType_Usampler2DMSArray,      8   },
      { "image2D",                 VarType_Image2D,                8   }, 
      { "image3D",                 VarType_Image3D,                8   }, 
      { "imageCube",               VarType_ImageCube,              8   },
      { "image2DArray",            VarType_Image2DArray,           8   }, 
      { "imageCubeArray",          VarType_ImageCubeArray,         8   },
      { "image2DMS",               VarType_Image2DMS,              8   }, 
      { "image2DMSArray",          VarType_Image2DMSArray,         8   },
      { "iimage2D",                VarType_Iimage2D,               8   }, 
      { "iimage3D",                VarType_Iimage3D,               8   }, 
      { "iimageCube",              VarType_IimageCube,             8   },
      { "iimage2DArray",           VarType_Iimage2DArray,          8   }, 
      { "iimageCubeArray",         VarType_IimageCubeArray,        8   },
      { "iimage2DMS",              VarType_Iimage2DMS,             8   }, 
      { "iimage2DMSArray",         VarType_Iimage2DMSArray,        8   },
      { "uimage2D",                VarType_Uimage2D,               8   }, 
      { "uimage3D",                VarType_Uimage3D,               8   }, 
      { "uimageCube",              VarType_UimageCube,             8   },
      { "uimage2DArray",           VarType_Uimage2DArray,          8   }, 
      { "uimageCubeArray",         VarType_UimageCubeArray,        8   },
      { "uimage2DMS",              VarType_Uimage2DMS,             8   }, 
      { "uimage2DMSArray",         VarType_Uimage2DMSArray,        8   }
    };

  public:
    struct ParserNode {
      ParserNode *pNext, *pPrev, *pParent;
      std::vector<ParserNode*> pChilds;

      TokenNode token;
    };

    

  };
}

#endif