set(LLVM_TARGET_DEFINITIONS Options.td)
tablegen(LLVM Options.inc -gen-opt-parser-defs)
add_public_tablegen_target(DsymutilTableGen)

llvm_expand_pseudo_components(dsymutil_targets
  AllTargetsCodeGens AllTargetsDescs AllTargetsInfos
  )

add_llvm_component_library(LLVMDsymutil
  DsymutilDriver.cpp
  BinaryHolder.cpp
  CFBundle.cpp
  DebugMap.cpp
  DwarfLinkerForBinary.cpp
  MachODebugMapParser.cpp
  MachOUtils.cpp
  Reproducer.cpp
  RelocationMap.cpp
  SwiftModule.cpp

  DEPENDS
  DsymutilTableGen
  intrinsics_gen

  LINK_COMPONENTS
  ${dsymutil_targets}
  AsmPrinter
  BitReader
  BitStreamReader
  CodeGen
  CodeGenTypes
  DWARFLinker
  DWARFLinkerClassic
  DWARFLinkerParallel
  DebugInfoDWARF
  DebugInfoDWARFLowLevel
  MC
  Object
  Option
  Remarks
  Support
  Target
  TargetParser
  )

if(APPLE)
  target_link_libraries(LLVMDsymutil PRIVATE "-framework CoreFoundation")
endif()
