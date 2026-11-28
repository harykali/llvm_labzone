#include "codegen.h"
#include "llvm/IR/Verifier.h"
#include "llvm/IR/Value.h"
#include "llvm/IR/Type.h"
#include "llvm/IR/irBuilder.h"
using namespace llvm;
llvm::Value *CodeGen::VisitorBinaryExpr(BinaryExpr *binaryExpr)
{
    llvm::Value *left = binaryExpr->left->Accept(this);
    llvm::Value *right = binaryExpr->right->Accept(this);
    switch (binaryExpr->op)
    {
    case OPCode::ADD:
    {
        return IRbuilder.CreateNSWAdd(left, right, "addtmp");
    }
    case OPCode::SUB:
    {
        return IRbuilder.CreateNSWSub(left, right, "subtmp");
    }
    case OPCode::MUL:
    {
        return IRbuilder.CreateNSWMul(left, right, "multmp");
    }
    case OPCode::DIV:
    {
        return IRbuilder.CreateSDiv(left, right, "divtmp");
    }
    default:
        break;
    }
    return nullptr;
}
llvm::Value *CodeGen::VisitorNumberExpr(NumberExpr *numberExpr)
{
    return IRbuilder.getInt32(numberExpr->number);
}

llvm::Value *CodeGen::VisitorVariableDecl(VariableDecl *variableDecl)
{
    llvm::Type *varType = nullptr;
    if (variableDecl->ty== CType::GetIntType())
    {
        varType = IRbuilder.getInt32Ty();
    }
    llvm::Value *value = IRbuilder.CreateAlloca(varType, nullptr, variableDecl->name);
    varAddrMap.insert({variableDecl->name, value});
    return value;
}
llvm::Value *CodeGen::VisitorAssignExpr(AssignExpr *expr)
{
    //put the left value into the map, and then store the right value into the left address
    auto left= expr->left;
    VariableAccessExpr *varAccessExpr = (VariableAccessExpr *)left.get();
    llvm::Value *leftvalAddr=varAddrMap.lookup(varAccessExpr->name);
    llvm::Value *rightVal = expr->right->Accept(this);
    IRbuilder.CreateStore(rightVal, leftvalAddr);
    return rightVal;
}
llvm::Value *CodeGen::VisitorVariableAccessExpr(VariableAccessExpr *factorExpr)
{
    llvm::Value *varAddr = varAddrMap.lookup(factorExpr->name);
    llvm::Type *ty = nullptr;
    if(factorExpr->ty==CType::GetIntType())
    {
        ty = IRbuilder.getInt32Ty();
    }
    return IRbuilder.CreateLoad(ty, varAddr, factorExpr->name);
}

llvm::Value *CodeGen::VisitorProgram(Program *program)
{

    auto printfFuncType = FunctionType::get(IRbuilder.getInt32Ty(), {IRbuilder.getPtrTy()}, true);
    auto printfFunc = Function::Create(printfFuncType, GlobalValue::ExternalLinkage, "printf", module.get());

    auto mFuncType = FunctionType::get(IRbuilder.getInt32Ty(), false);
    auto mFunc = Function::Create(mFuncType, GlobalValue::ExternalLinkage, "main", module.get());

    BasicBlock *entryBB = BasicBlock::Create(context, "entry", mFunc);

    IRbuilder.SetInsertPoint(entryBB);
    llvm::Value *lastVal = nullptr;
    for (auto &expr : program->exprVec)
    {
        lastVal= expr->Accept(this);
        if (!program)
            continue;

        if (lastVal->getType()->isIntegerTy() && lastVal->getType()->getIntegerBitWidth() != 32)
        {
            lastVal = IRbuilder.CreateIntCast(lastVal, IRbuilder.getInt32Ty(), true, "tmp_cast");
        }

        IRbuilder.CreateCall(printfFunc, {IRbuilder.CreateGlobalString("expr val: %d\n"), lastVal});
    }

    IRbuilder.CreateRet(IRbuilder.getInt32(0));

    verifyFunction(*mFunc);
    module->print(outs(), nullptr);

    return nullptr;
}
