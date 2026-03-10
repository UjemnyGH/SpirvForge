#pragma once
#ifndef _SPIRV_FORGE_ASSEMBLER_
#define _SPIRV_FORGE_ASSEMBLER_

#include "spirv_forge_opcodes.h"
#include <string>

namespace sf {
  #define SPIRV_FORGE_SPIRV_MAGIC_NUMBER   0x07230203UL
  #define SPIRV_FORGE_SPIRV_VERSION        0x00010000UL
  #define SPIRV_FORGE_SPIRV_GENERATOR_ID   0x5A5A0001UL

  class SpirvAssembler {
  public:
    struct SpirvInstruction {
      SpirvOp_e opcode;
      std::vector<uint32_t> words;
    };
  
  private:
    struct SpirvHeader {
      uint32_t magic;
      uint32_t version;
      uint32_t generator;
      uint32_t bounds;
      uint32_t schema;
    };

    std::unordered_map<AsmSectionType_e, std::vector<SpirvInstruction>> mSections;
    uint32_t mIdCounter = 1;
    std::unordered_map<std::string, uint32_t> mSpirvIds;
    std::vector<uint32_t> mSpirvBakedBinary;

  public:
    uint32_t genId(std::string const & name);

    void resetId();

    uint32_t findId(std::string const & name);

    std::string & findName(uint32_t id);

    AsmSectionType_e getOpSectionType(SpirvOp_e operand);

    std::vector<uint32_t> & get();

    void addInst(AsmSectionType_e section, SpirvInstruction const & inst);

    void bakeSpirvBinary();
  };
}

#endif