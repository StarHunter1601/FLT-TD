#include <cstdio>
#include <cstdlib>
#include <memory>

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
class GenericASTNode {
public:
    virtual ~GenericASTNode() = default;
    virtual void toString() {};
    virtual Value *codegen() = 0;
};

class NumberASTNode : public GenericASTNode {
  int Val;

public:
    NumberASTNode(int Val)
    {
        this->Val = Val;
    }

    void toString() { printf("%d ",this->Val); }
    Value* codegen() { return ConstantInt::get(Type::getInt32Ty(*TheContext), Val, true); }
};

class BinaryExprAST : public GenericASTNode {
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

void CodeGenTopLevel(unique_ptr<GenericASTNode> AST_Root)
{
    // Create an anonymous function with no parameters
    vector<Type *> ArgumentsTypes(0);
    FunctionType *FT = FunctionType::get(Type::getInt32Ty(*TheContext), ArgumentsTypes, false);
    Function *F = Function::Create(FT, Function::ExternalLinkage, "main", TheModule.get());

    // Create a label 'entry' and set it to the current position in the builder
    BasicBlock *BB = BasicBlock::Create(*TheContext, "entry", F);
    Builder->SetInsertPoint(BB);

    // Generate the code for the body of the function and return the result
    if (Value *RetVal = AST_Root->codegen()) {
        Builder->CreateRet(RetVal);
    }

    auto Filename = "output.ll";
    std::error_code EC;
    raw_fd_ostream dest(Filename, EC);

    if (EC) {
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

unique_ptr<GenericASTNode> Z();
unique_ptr<GenericASTNode> E_AS(); // Addition and subtraction
unique_ptr<GenericASTNode> E_MDR(); // Multiplication, Division and Remainder
unique_ptr<GenericASTNode> T();

void next_symbol()
{
	symbol = yylex();
}

static void syntax_error(const char *msg)
{
    fprintf(stderr, "Syntax error: %s (symbol = %d)\n", msg, symbol);
    exit(1);
}

unique_ptr<GenericASTNode> T()
{
    if (symbol == NUMBER) {
        int value = yylval;          // read it before advancing
        next_symbol();
        return make_unique<NumberASTNode>(value);
    }
    if (symbol == '(') {
        next_symbol();
        auto e = E_AS();
        if (symbol != ')')
            syntax_error("expected ')'");
        next_symbol();
        return e;
    }
    syntax_error("expected a number or '('");
    return nullptr;
}

unique_ptr<GenericASTNode> E_MDR()
{
    auto left = T();
    while (symbol == '*' || symbol == '/' || symbol == '%') {
        char op = (char)symbol;
        next_symbol();
        auto right = T();
        left = make_unique<BinaryExprAST>(op, std::move(left), std::move(right));
    }
    return left;
}

unique_ptr<GenericASTNode> E_AS()
{
    auto left = E_MDR();
    while (symbol == '+' || symbol == '-') {
        char op = (char)symbol;
        next_symbol();
        auto right = E_MDR();
        left = make_unique<BinaryExprAST>(op, std::move(left), std::move(right));
    }
    return left;
}

unique_ptr<GenericASTNode> Z()
{
    auto root = E_AS();
    if (symbol != '.')
        syntax_error("expected '.' at the end of the expression");
    return root;
}

//===----------------------------------------------------------------------===//
// main function
//===----------------------------------------------------------------------===//
int main()
{
    InitializeModule();

    next_symbol();
    auto root = Z();
    CodeGenTopLevel(std::move(root));

    return 0;
}