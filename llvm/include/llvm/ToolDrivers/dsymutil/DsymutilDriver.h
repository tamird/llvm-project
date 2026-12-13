//===- DsymutilDriver.h - Darwin debug symbol utilities ---------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_TOOLDRIVERS_DSYMUTIL_DSYMUTILDRIVER_H
#define LLVM_TOOLDRIVERS_DSYMUTIL_DSYMUTILDRIVER_H

#include "llvm/Support/Compiler.h"

namespace llvm::dsymutil {
LLVM_ABI int dsymutilDriverMain(int argc, char **argv);
} // namespace llvm::dsymutil

#endif
