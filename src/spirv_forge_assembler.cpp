#include "spirv_forge_assembler.h"
#include <iterator>

uint32_t sf::SpirvAssembler::genId(std::string const & name) {
  mSpirvIds[name] = mIdCounter;
  mIdCounter++;
}

void sf::SpirvAssembler::resetId() {
  mIdCounter = 1;
  mSpirvIds.clear();
}

uint32_t sf::SpirvAssembler::findId(std::string const & name) {
  auto it = mSpirvIds.find(name);

  if(it != mSpirvIds.end())
    return it->second;

  return 0;
}

std::string & sf::SpirvAssembler::findName(uint32_t id) {
  for(auto it : mSpirvIds) {
    if(it.second == id)
      return it.first;
  }

  return std::string();
}

sf::AsmSectionType_e sf::SpirvAssembler::getOpSectionType(SpirvOp_e operand) {
  switch(operand) {
  case SpirvOp_Capability:
    return AsmSectionType_Capability;

  case SpirvOp_Extension:
    return AsmSectionType_Extensions;

  case SpirvOp_ExtInstImport:
    return AsmSectionType_Imports;

  case SpirvOp_MemoryModel:
    return AsmSectionType_MemoryModel;

  case SpirvOp_EntryPoint:
    return AsmSectionType_EntryPoints;

  case SpirvOp_ExecutionMode:
  case SpirvOp_ExecutionModeId:
    return AsmSectionType_ExecutionModes;

  case SpirvOp_String:
  case SpirvOp_Source:
  case SpirvOp_SourceExtension:
  case SpirvOp_SourceContinued:
  case SpirvOp_Name:
  case SpirvOp_MemberName:
  case SpirvOp_ModuleProcessed:
    return AsmSectionType_Debug;

  case SpirvOp_Decorate:
  case SpirvOp_MemberDecorate:
  case SpirvOp_DecorationGroup:
  case SpirvOp_GroupDecorate:
  case SpirvOp_GroupMemberDecorate:
  case SpirvOp_DecorateId:
    return AsmSectionType_Annotations;

  case SpirvOp_TypeArray:
  case SpirvOp_TypeBool:
  case SpirvOp_TypeDeviceEvent:
  case SpirvOp_TypeEvent:
  case SpirvOp_TypeFloat:
  case SpirvOp_TypeForwardPointer:
  case SpirvOp_TypeFunction:
  case SpirvOp_TypeImage:
  case SpirvOp_TypeInt:
  case SpirvOp_TypeMatrix:
  case SpirvOp_TypeNamedBarrier:
  case SpirvOp_TypeOpaque:
  case SpirvOp_TypePipe:
  case SpirvOp_TypePipeStorage:
  case SpirvOp_TypePointer:
  case SpirvOp_TypeQueue:
  case SpirvOp_TypeReserveId:
  case SpirvOp_TypeRuntimeArray:
  case SpirvOp_TypeSampledImage:
  case SpirvOp_TypeSampler:
  case SpirvOp_TypeStruct:
  case SpirvOp_TypeVector:
  case SpirvOp_TypeVoid:
  case SpirvOp_Variable:
  case SpirvOp_Undef:
  case SpirvOp_Line:
  case SpirvOp_Constant:
  case SpirvOp_ConstantFalse:
  case SpirvOp_ConstantTrue:
  case SpirvOp_ConstantNull:
  case SpirvOp_ConstantSampler:
  case SpirvOp_ConstantPipeStorage:
  case SpirvOp_ConstantComposite:
    return AsmSectionType_Types;
  }

  return AsmSectionType_Functions;
}

std::vector<uint32_t> & sf::SpirvAssembler::get() {
  return mSpirvBakedBinary;
}

void sf::SpirvAssembler::addInst(AsmSectionType_e section, SpirvInstruction const & inst) {
  mSections[section].push_back(inst);
}

void sf::SpirvAssembler::bakeSpirvBinary() {
  SpirvHeader header = {
    SPIRV_FORGE_SPIRV_MAGIC_NUMBER,
    SPIRV_FORGE_SPIRV_VERSION,
    SPIRV_FORGE_SPIRV_GENERATOR_ID,
    mIdCounter,
    0
  };

  mSpirvBakedBinary.resize(sizeof(SpirvHeader));

  std::memcpy(&mSpirvBakedBinary[0], &header, sizeof(SpirvHeader));

  std::copy(mSections[AsmSectionType_Capability].begin(),     mSections[AsmSectionType_Capability].end(),     std::back_inserter(mSpirvBakedBinary));
  std::copy(mSections[AsmSectionType_Extensions].begin(),     mSections[AsmSectionType_Extensions].end(),     std::back_inserter(mSpirvBakedBinary));
  std::copy(mSections[AsmSectionType_Imports].begin(),        mSections[AsmSectionType_Imports].end(),        std::back_inserter(mSpirvBakedBinary));
  std::copy(mSections[AsmSectionType_MemoryModel].begin(),    mSections[AsmSectionType_MemoryModel].end(),    std::back_inserter(mSpirvBakedBinary));
  std::copy(mSections[AsmSectionType_EntryPoints].begin(),    mSections[AsmSectionType_EntryPoints].end(),    std::back_inserter(mSpirvBakedBinary));
  std::copy(mSections[AsmSectionType_ExecutionModes].begin(), mSections[AsmSectionType_ExecutionModes].end(), std::back_inserter(mSpirvBakedBinary));
  std::copy(mSections[AsmSectionType_Debug].begin(),          mSections[AsmSectionType_Debug].end(),          std::back_inserter(mSpirvBakedBinary));
  std::copy(mSections[AsmSectionType_Annotations].begin(),    mSections[AsmSectionType_Annotations].end(),    std::back_inserter(mSpirvBakedBinary));
  std::copy(mSections[AsmSectionType_Types].begin(),          mSections[AsmSectionType_Types].end(),          std::back_inserter(mSpirvBakedBinary));
  std::copy(mSections[AsmSectionType_Functions].begin(),      mSections[AsmSectionType_Functions].end(),      std::back_inserter(mSpirvBakedBinary));
}