cmake_minimum_required(VERSION 3.20)

project(llvm_refine LANGUAGES C CXX)

include(../../cmake/LLVMProject.cmake)

add_llvm_lab(llvm_refine
    main.cc
    lexer.cc
    parser.cc
    printVisitor.cc
    codegen.cc
    type.cc
    scope.cc
    sema.cc
)
