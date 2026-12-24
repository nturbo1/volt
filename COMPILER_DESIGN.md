# Compiler Design/Architectural notes
## If you are building a C/C++ compiler, structure your front-end around these four components:
| Component	| Recommended Data Structure |	Purpose |
| --------- | -------------------------- | --------- |
| File Storage | mmap or std::unique_ptr<char[]> per file |	Keeps source bytes immutable so pointers/offsets never invalidate.|
|Source Locations | uint32_t global offset + file offset table | Tracks exact file, line, and macro expansion chains in 4 bytes per token.|
|Include & Macro Stack | std::vector<std::unique_ptr<Lexer>> (Stack) | Pushes/pops file lexers (#include) and token lexers (macros) on demand.|
|Token & AST Memory | Bump/Arena Allocator | Allocates macro token lists and identifiers fast without heap fragmentation.|


