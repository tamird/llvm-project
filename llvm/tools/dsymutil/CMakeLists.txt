set(LLVM_LINK_COMPONENTS Dsymutil)

add_llvm_tool(dsymutil Driver.cpp GENERATE_DRIVER)
