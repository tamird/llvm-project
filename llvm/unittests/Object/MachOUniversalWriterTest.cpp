//===- MachOUniversalWriterTest.cpp - Universal Mach-O layout tests --------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#include "llvm/Object/MachOUniversalWriter.h"
#include "gtest/gtest.h"

using namespace llvm;
using namespace llvm::object;

TEST(MachOUniversalWriterTest, MinimumFatHeader) {
  // A slice can end beyond 4 GiB as long as its starting offset and size fit.
  EXPECT_EQ(getMinimumFatHeaderType({{UINT32_MAX, Align(32)}}),
            FatHeaderType::FatHeader);
  EXPECT_EQ(getMinimumFatHeaderType({{1ULL << 32, Align(32)}}),
            FatHeaderType::Fat64Header);

  // The first slice starts at offset 64. With byte alignment the second
  // slice can start at UINT32_MAX. With 32-byte alignment it cannot.
  constexpr uint64_t FirstSize = UINT32_MAX - 64;
  EXPECT_EQ(getMinimumFatHeaderType({{FirstSize, Align(32)}, {1, Align(1)}}),
            FatHeaderType::FatHeader);
  EXPECT_EQ(getMinimumFatHeaderType({{FirstSize, Align(32)}, {1, Align(32)}}),
            FatHeaderType::Fat64Header);
}
