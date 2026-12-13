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
#include "gmock/gmock.h"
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
  StringRef Input = DSYMUTIL_TEST_BINARY;
  StringRef Prefix = sys::path::parent_path(sys::path::parent_path(Input));
  SmallString<128> DwarfFile(Bundle);
  sys::path::append(DwarfFile, "Contents", "Resources", "DWARF",
                    sys::path::filename(Input));
  // Both calls use the same inputs. Only the output is obstructed.
  ASSERT_FALSE(sys::fs::create_directories(DwarfFile));
  EXPECT_THAT_ERROR(dsymutil::linkDsymBundle(Input, Bundle, errs(), Prefix),
                    Failed());
  ASSERT_FALSE(sys::fs::remove(DwarfFile));

  ASSERT_THAT_ERROR(dsymutil::linkDsymBundle(Input, Bundle, errs(), Prefix),
                    Succeeded());
  auto Binary = object::ObjectFile::createObjectFile(DwarfFile);
  ASSERT_THAT_EXPECTED(Binary, Succeeded());
  auto DWARF = DWARFContext::create(*Binary->getBinary());
  std::vector<std::pair<StringRef, StringRef>> Functions;
  for (const auto &Unit : DWARF->compile_units()) {
    DWARFDie CU = Unit->getUnitDIE(/*ExtractUnitDIEOnly=*/false);
    for (DWARFDie Child : CU.children())
      if (Child.getTag() == dwarf::DW_TAG_subprogram)
        Functions.emplace_back(CU.getShortName(), Child.getShortName());
  }
  EXPECT_THAT(Functions, testing::Contains(testing::Pair("basic1.c", "main")));
  EXPECT_THAT(Functions, testing::Contains(testing::Pair("basic2.c", "foo")));
  EXPECT_THAT(Functions, testing::Contains(testing::Pair("basic3.c", "bar")));
}
