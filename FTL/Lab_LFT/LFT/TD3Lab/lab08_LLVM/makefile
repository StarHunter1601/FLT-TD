LLVM_CONFIG = llvm-config-17

build_and_run:
	@lex -o lexer.cpp lexer.l
	@clang++-17 -g -O3 main.cpp lexer.cpp \
	    `$(LLVM_CONFIG) --cxxflags --ldflags --system-libs --libs core --link-shared` \
	    -o main -ll
	@./main

clean:
	rm -f lexer.cpp main