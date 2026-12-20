#include <cstdio>
#include <cstdlib>
#include <memory>
#include <map>

#include "llvm/IR/IRBuilder.h"
#include "llvm/IR/Value.h"
#include "llvm/IR/NoFolder.h"
#include "llvm/Support/raw_ostream.h"

using namespace std;
using namespace llvm;

#define NUMBER 256
static unique_ptr<LLVMContext> TheContext;
static unique_ptr<IRBuilder<NoFolder>> Builder;
static unique_ptr<Module> TheModule;

static void InitializeModule()
{
    TheContext = std::make_unique<LLVMContext>();
    TheModule = std::make_unique<Module>("MyModule", *TheContext);
    Builder = std::make_unique<IRBuilder<NoFolder>>(*TheContext);
}

//===----------------------------------------------------------------------===//
// AST nodes
//===----------------------------------------------------------------------===//
class GenericASTNode
{
public:
    virtual ~GenericASTNode() = default;
    virtual void toString(){};
    virtual Value *codegen() = 0;
};

class StatementASTNode : public GenericASTNode
{
    unique_ptr<GenericASTNode> node;
    unique_ptr<GenericASTNode> nextNode;

public:
    StatementASTNode(unique_ptr<GenericASTNode> node, unique_ptr<GenericASTNode> nextNode)
    {
        this->node = std::move(node);
        this->nextNode = std::move(nextNode);
    }

    void toString() { return; }
    Value *codegen() { return nullptr; }
};

class NumberASTNode : public GenericASTNode
{
    int Val;

public:
    NumberASTNode(int Val)
    {
        this->Val = Val;
    }

    void toString() { printf("%d ",this->Val); }
    Value* codegen() { return ConstantInt::get(Type::getInt32Ty(*TheContext), Val, true); }
};

class VariableReadASTNode : public GenericASTNode
{
    string name;

public:
    VariableReadASTNode(char name[])
    {
        this->name = name;
    }

    void toString() { return; }
    Value *codegen() { return nullptr; }
};

class VariableDeclarationASTNode : public GenericASTNode
{
    string name;

public:
    VariableDeclarationASTNode(char name[])
    {
        this->name = name;
    }

    void toString() { return; }
    Value *codegen() { return nullptr; }
};

class VariableAssignASTNode : public GenericASTNode
{
    string varName;
    unique_ptr<GenericASTNode> value;

public:
    VariableAssignASTNode(char varName[], unique_ptr<GenericASTNode> value)
    {
        this->varName = varName;
        this->value = std::move(value);
    }

    void toString() { return; }
    Value *codegen() { return nullptr; }
};

class BinaryExprAST : public GenericASTNode
{
    char Op;
    unique_ptr<GenericASTNode> LHS, RHS;

public:
    BinaryExprAST(char Op, unique_ptr<GenericASTNode> LHS, unique_ptr<GenericASTNode> RHS)
    {
        this->Op = Op;
        this->LHS = std::move(LHS);
        this->RHS = std::move(RHS);
    }

    void toString() { this->LHS->toString(); printf("%c ",this->Op); this->RHS->toString(); }
    Value* codegen() {
        Value *L = LHS->codegen();
        Value *R = RHS->codegen();
        if (!L || !R) return nullptr;
  
        switch (Op) {
        case '+': return Builder->CreateAdd(L, R, "addtmp");
        case '-': return Builder->CreateSub(L, R, "subtmp");
        case '*': return Builder->CreateMul(L, R, "multmp");
        case '/': return Builder->CreateSDiv(L, R, "divtmp");
        case '%': return Builder->CreateSRem(L, R, "remtmp");
        default:  return nullptr; // unknown operator
        }
    }
};

class IfStatementAST : public GenericASTNode
{
    unique_ptr<GenericASTNode> Cond, TrueExpr, FalseExpr;

public:
    IfStatementAST(unique_ptr<GenericASTNode> Cond, unique_ptr<GenericASTNode> TrueExpr, unique_ptr<GenericASTNode> FalseExpr)
    {
        this->Cond = std::move(Cond);
        this->TrueExpr = std::move(TrueExpr);
        this->FalseExpr = std::move(FalseExpr);

        // only if statement
        if (this->FalseExpr == nullptr)
        {
            this->FalseExpr = make_unique<NumberASTNode>(0);
        }
    }

    void toString() { return; }
    Value *codegen()
{
    // COND
    Value *CondV = Cond->codegen();
    if (!CondV)
        return nullptr;

    Value *ZeroValue = ConstantInt::get(*TheContext, APInt(32, 0, true));
    Value *CompareResult = Builder->CreateICmpNE(CondV, ZeroValue, "cond");

    // BLOCKS
    Function *TheFunction = Builder->GetInsertBlock()->getParent();
    BasicBlock *ThenBB = BasicBlock::Create(*TheContext, "cond");
    BasicBlock *EndBB = BasicBlock::Create(*TheContext, "end");
    BasicBlock *BodyBB = BasicBlock::Create(*TheContext, "body");

    Builder->CreateCondBr(CompareResult, ThenBB, EndBB);

    // THEN
    TheFunction->insert(TheFunction->end(), ThenBB);
    Builder->SetInsertPoint(ThenBB);
    Value *ThenV = TrueExpr->codegen();
    if (!ThenV)
        return nullptr;
    Builder->CreateBr(BodyBB);
    ThenBB = Builder->GetInsertBlock();

    // ELSE
    TheFunction->insert(TheFunction->end(), EndBB);
    Builder->SetInsertPoint(EndBB);
    Value *ElseV = FalseExpr->codegen();
    if (!ElseV)
        return nullptr;
    Builder->CreateBr(BodyBB);
    EndBB = Builder->GetInsertBlock();

    // MERGE
    TheFunction->insert(TheFunction->end(), BodyBB);
    Builder->SetInsertPoint(BodyBB);
    PHINode *PN = Builder->CreatePHI(Type::getInt32Ty(*TheContext), 2, "PHItmp");
    PN->addIncoming(ThenV, ThenBB);
    PN->addIncoming(ElseV, EndBB);
    return PN;
}
};

class WhileStatementAST : public GenericASTNode
{
    unique_ptr<GenericASTNode> Cond, Body;

public:
    WhileStatementAST(
        unique_ptr<GenericASTNode> Cond,
        unique_ptr<GenericASTNode> Body)
    {
        this->Cond = std::move(Cond);
        this->Body = std::move(Body);
    }

    void toString() { return; }
    Value *codegen()
{
    // COND
    Value *CondV = Cond->codegen();
    if (!CondV)
        return nullptr;

    Value *ZeroValue = ConstantInt::get(*TheContext, APInt(32, 0, true));
    Value *CompareResult = Builder->CreateICmpNE(CondV, ZeroValue, "cond");

    // BLOCKS
    Function *TheFunction = Builder->GetInsertBlock()->getParent();
    BasicBlock *CondBB = BasicBlock::Create(*TheContext, "cond");
    BasicBlock *EndBB = BasicBlock::Create(*TheContext, "end");
    BasicBlock *BodyBB = BasicBlock::Create(*TheContext, "body");

    Builder->CreateCondBr(CompareResult, ThenBB, EndBB);

    // THEN
    TheFunction->insert(TheFunction->end(), ThenBB);
    Builder->SetInsertPoint(ThenBB);
    Value *ThenV = TrueExpr->codegen();
    if (!ThenV)
        return nullptr;
    Builder->CreateBr(BodyBB);
    ThenBB = Builder->GetInsertBlock();

    // ELSE
    TheFunction->insert(TheFunction->end(), EndBB);
    Builder->SetInsertPoint(EndBB);
    Value *ElseV = FalseExpr->codegen();
    if (!ElseV)
        return nullptr;
    Builder->CreateBr(BodyBB);
    EndBB = Builder->GetInsertBlock();

    // MERGE
    TheFunction->insert(TheFunction->end(), BodyBB);
    Builder->SetInsertPoint(BodyBB);
    PHINode *PN = Builder->CreatePHI(Type::getInt32Ty(*TheContext), 2, "PHItmp");
    PN->addIncoming(ThenV, ThenBB);
    PN->addIncoming(ElseV, EndBB);
    return PN;
}
};

void CodeGenTopLevel(shared_ptr<GenericASTNode> AST_Root)
{
    // Create an anonymous function with no parameters
    vector<Type *> ArgumentsTypes(0);
    FunctionType *FT = FunctionType::get(Type::getInt32Ty(*TheContext), ArgumentsTypes, false);
    Function *F = Function::Create(FT, Function::ExternalLinkage, "main", TheModule.get());

    // Create a label 'entry' and set it to the current position in the builder
    BasicBlock *BB = BasicBlock::Create(*TheContext, "entry", F);
    Builder->SetInsertPoint(BB);

    // Generate the code for the body of the function and return the result
    if (Value *RetVal = AST_Root->codegen())
    {
        Builder->CreateRet(RetVal);
    }

    auto Filename = "output.ll";
    std::error_code EC;
    raw_fd_ostream dest(Filename, EC);

    if (EC)
    {
        errs() << "Could not open file: " << EC.message();
        return;
    }

    F->print(errs());
    F->print(dest);
    F->eraseFromParent();
}

//===----------------------------------------------------------------------===//
// Parser
//===----------------------------------------------------------------------===//
int yylex();
int symbol;
extern int yylval;
extern char identifier[255];

unique_ptr<GenericASTNode> Z();
unique_ptr<GenericASTNode> E_AS();  // Addition and Subtraction
unique_ptr<GenericASTNode> E_MDR(); // Multiplication, Division and Remainders
unique_ptr<GenericASTNode> E_IF();
unique_ptr<GenericASTNode> E_WHILE();
unique_ptr<GenericASTNode> T();
unique_ptr<GenericASTNode> VAR_DECL();
unique_ptr<GenericASTNode> VAR_ASSIGN();

unique_ptr<GenericASTNode> Statements();
unique_ptr<GenericASTNode> Statement();

void next_symbol()
{
    symbol = yylex();
}

void error(const char *msg)
{
    fprintf(stderr, "Syntax error: %s (symbol = %d)\n", msg, symbol);
    exit(1);
}

void eat(int expected, const char *msg)
{
    if (symbol != expected)
        error(msg);
    next_symbol();
}

unique_ptr<GenericASTNode> Z()
{
    if (symbol == IF)
        return E_IF();
    return E_AS();
}

unique_ptr<GenericASTNode> E_IF()
{
    eat(IF, "expected 'if'");
    eat('(', "expected '(' after 'if'");
    auto Cond = E_AS();
    eat(')', "expected ')' after condition");

    eat('{', "expected '{' before then branch");
    auto TrueExpr = E_AS();
    eat('}', "expected '}' after then branch");

    eat(ELSE, "expected 'else'");

    eat('{', "expected '{' before else branch");
    auto FalseExpr = E_AS();
    eat('}', "expected '}' after else branch");

    return make_unique<IfStatementAST>(move(Cond), move(TrueExpr), move(FalseExpr));
}

unique_ptr<GenericASTNode> E_AS()
{
    auto LHS = E_MDR();
    while (symbol == '+' || symbol == '-')
    {
        char Op = symbol;
        next_symbol();
        auto RHS = E_MDR();
        LHS = make_unique<BinaryExprAST>(Op, move(LHS), move(RHS));
    }
    return LHS;
}

unique_ptr<GenericASTNode> E_MDR()
{
    auto LHS = T();
    while (symbol == '*' || symbol == '/' || symbol == '%')
    {
        char Op = symbol;
        next_symbol();
        auto RHS = T();
        LHS = make_unique<BinaryExprAST>(Op, move(LHS), move(RHS));
    }
    return LHS;
}

unique_ptr<GenericASTNode> T()
{
    if (symbol == NUMBER)
    {
        auto Result = make_unique<NumberASTNode>(yylval);
        next_symbol();
        return Result;
    }
    if (symbol == '(')
    {
        next_symbol();
        auto Result = E_AS();
        eat(')', "expected ')'");
        return Result;
    }
    error("expected number or '('");
    return nullptr;
}
//===----------------------------------------------------------------------===//
// main function
//===----------------------------------------------------------------------===//
int main()
{
    InitializeModule();

    next_symbol();
    CodeGenTopLevel(Z());

    return 0;
}