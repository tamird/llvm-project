//===- Driver.cpp - dsymutil tool entry point -----------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#include "llvm/Support/LLVMDriver.h"
#include "llvm/ToolDrivers/dsymutil/DsymutilDriver.h"

int dsymutil_main(int argc, char **argv, const llvm::ToolContext &) {
  return llvm::dsymutil::dsymutilDriverMain(argc, argv);
}
