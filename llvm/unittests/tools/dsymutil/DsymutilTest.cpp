//===- DsymutilTest.cpp - Darwin debug symbol bundle tests ----------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#include "llvm/ToolDrivers/dsymutil/Dsymutil.h"
#include "llvm/DebugInfo/DWARF/DWARFContext.h"
#include "llvm/Object/ObjectFile.h"
#include "llvm/Support/FileSystem.h"
#include "llvm/Support/Path.h"
#include "llvm/Support/TargetSelect.h"
#include "llvm/Testing/Support/Error.h"
#include "llvm/Testing/Support/SupportHelpers.h"
#include "gtest/gtest.h"

using namespace llvm;

TEST(DsymutilTest, LinkAfterError) {
  LLVMInitializeX86TargetInfo();
  LLVMInitializeX86Target();
  LLVMInitializeX86TargetMC();
  LLVMInitializeX86AsmPrinter();

  unittest::TempDir Temp("dsymutil-test", true);
  SmallString<128> Bundle(Temp.path());
  sys::path::append(Bundle, "test.dSYM");
  std::string Messages;
  raw_string_ostream Diagnostics(Messages);
  StringRef Input = DSYMUTIL_TEST_BINARY;
  SmallString<128> DwarfFile(Bundle);
  sys::path::append(DwarfFile, "Contents", "Resources", "DWARF",
                    sys::path::filename(Input));
  // A directory at the output file forces failure after opening the binary,
  // reading the debug map, and preparing the bundle.
  ASSERT_FALSE(sys::fs::create_directories(DwarfFile));
  EXPECT_THAT_ERROR(
      dsymutil::linkDsymBundle(Input, Bundle, Diagnostics, Temp.path()),
      Failed());
  EXPECT_NE(Messages.find("basic1.macho.x86_64.o unable to open object file"),
            std::string::npos) << Messages;
  ASSERT_FALSE(sys::fs::remove(DwarfFile));

  StringRef Prefix = sys::path::parent_path(sys::path::parent_path(Input));
  ASSERT_THAT_ERROR(
      dsymutil::linkDsymBundle(Input, Bundle, Diagnostics, Prefix),
      Succeeded());
  auto Binary = object::ObjectFile::createObjectFile(DwarfFile);
  ASSERT_THAT_EXPECTED(Binary, Succeeded());
  auto DWARF = DWARFContext::create(*Binary->getBinary());
  EXPECT_EQ(DWARF->getNumCompileUnits(), 3u) << Messages;
}
