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
  EXPECT_THAT_ERROR(dsymutil::linkDsymBundle("-", Bundle, Diagnostics),
                    Failed());
  SmallString<128> Missing(Temp.path());
  sys::path::append(Missing, "missing");
  EXPECT_THAT_ERROR(dsymutil::linkDsymBundle(Missing, Bundle, Diagnostics),
                    Failed());
  StringRef Input = DSYMUTIL_TEST_BINARY;
  StringRef Prefix = sys::path::parent_path(sys::path::parent_path(Input));
  ASSERT_THAT_ERROR(
      dsymutil::linkDsymBundle(Input, Bundle, Diagnostics, Prefix),
      Succeeded());
  sys::path::append(Bundle, "Contents", "Resources", "DWARF",
                    "basic.macho.x86_64");
  auto Binary = object::ObjectFile::createObjectFile(Bundle);
  ASSERT_THAT_EXPECTED(Binary, Succeeded());
  auto DWARF = DWARFContext::create(*Binary->getBinary());
  EXPECT_EQ(DWARF->getNumCompileUnits(), 3u) << Messages;
}
