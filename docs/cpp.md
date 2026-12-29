# C++ rules

The C++ rules are for Luwu's source. Most come from bugs and review comments that kept coming back. `seal cli/code.luwu <file or folder>...`
checks the C++ in a Luwu checkout, and you can set the path to yours in the [configuration](../README.md#configuration). C++ in other
projects isn't checked, and neither is vendored or generated code.

The groups are in order of importance, and so are the rules in each group. A rule marked "less certain" can be wrong more often than the
others.

To accept code that's right as it stands, put `// allow(<rule>): <why>` on its line, above it, or above its function.

- [Memory safety and undefined behavior](#memory-safety-and-undefined-behavior)
- [Stack overflows](#stack-overflows)
- [Compiler limits](#compiler-limits)
- [Code that hides mistakes](#code-that-hides-mistakes)
- [Failing builds](#failing-builds)
- [Comments, paths, and layout](#comments-paths-and-layout)

## Memory safety and undefined behavior

A script can crash the host or read memory it shouldn't through code like this.

### `stale-stack-pointer`

The Lua stack can move when a call grows it, runs script code, or takes a step of garbage collection. A pointer taken before the call then
points at freed memory. Take the pointer after the call, or read the slot again.

```cpp
// Flagged
void copy(lua_State* L, int idx)
{
    const TValue* o = index2addr(L, idx);
    ensure_stack(L, 1);
    setobj2s(L, L->top, o);
}
// Instead
void copy(lua_State* L, int idx)
{
    ensure_stack(L, 1);
    const TValue* o = index2addr(L, idx);
    setobj2s(L, L->top, o);
}
```

### `popped-string`

Once a string is popped, the garbage collector can free it. Copy it into a `std::string` first, or pop it after its last use.

```cpp
// Flagged
const char* name_of(lua_State* L)
{
    const char* name = lua_tostring(L, -1);
    lua_pop(L, 1);
    return name;
}
// Instead
std::string name_of(lua_State* L)
{
    std::string name = lua_tostring(L, -1);
    lua_pop(L, 1);
    return name;
}
```

### `builtin-closure`

`luaR_accessor` can return a C function, and a C function has a function pointer where a Luwu function has its `Proto`. Test `isC` before
reading the closure's `l` fields. This rule reads `VM/`.

```cpp
// Flagged
void f(lua_State* L)
{
    const Closure* cl = luaR_accessor(L);
    use(cl->l.p);
}
// Instead
void f(lua_State* L)
{
    const Closure* cl = luaR_accessor(L);
    if (!cl->isC)
        use(cl->l.p);
}
```

### `unchecked-push`

Without a check, repeated calls from C write past the end of the stack. Call `ensure_stack(L, 1)` before the push, and before taking a
pointer into the stack. This rule reads `lapi.cpp`.

```cpp
// Flagged
int push(lua_State* L)
{
    setnilvalue(L->top);
    api_incr_top(L);
}
// Instead
int push(lua_State* L)
{
    ensure_stack(L, 1);
    setnilvalue(L->top);
    api_incr_top(L);
}
```

### `double-cast`

Casting NaN, or a number outside the type's range, to an integer is undefined behavior. Use `luai_num2int64`, `luai_num2uint64`, or
`luaL_checkinteger`, or check the range first.

```cpp
// Flagged
static int repeat(lua_State* L)
{
    int count = int(luaL_checknumber(L, 2));
}
// Instead
static int repeat(lua_State* L)
{
    int count = luaL_checkinteger(L, 2);
}
```

### `length-minus-offset`

The subtraction overflows `int` when the offset is near `INT_MIN`. Check that the offset is between 0 and the length first.

```cpp
// Flagged
int left(size_t len, int offset)
{
    return int(len) - offset;
}
// Instead
int left(size_t len, int offset)
{
    return offset >= 0 && unsigned(offset) <= len ? int(len) - offset : -1;
}
```

### `fixed-slot`

A script can pass more arguments than a function expects, and the extra ones take the slots after the parameters. Call `lua_settop` with the
number of parameters before creating a table, or use a negative index.

```cpp
// Flagged
static int pack(lua_State* L)
{
    lua_createtable(L, 0, 0);
    lua_rawseti(L, 2, 1);
}
// Instead
static int pack(lua_State* L)
{
    lua_settop(L, 1);
    lua_createtable(L, 0, 0);
    lua_rawseti(L, 2, 1);
}
```

## Stack overflows

Recursion without a limit overflows the C stack on input that's long or deeply nested.

### `parser-recursion`

Call `incrementRecursionCounter` in a parser function that calls itself, and restore `recursionCounter` before it returns. This rule reads
`Ast/`.

```cpp
// Flagged
AstExpr* Parser::parseIndex(AstExpr* expr)
{
    return parseIndex(expr);
}
// Instead
AstExpr* Parser::parseIndex(AstExpr* expr)
{
    unsigned int oldRecursionCount = recursionCounter;
    incrementRecursionCounter("index");
    AstExpr* result = parseIndex(expr);
    recursionCounter = oldRecursionCount;
    return result;
}
```

### `recursion-per-item`

A function that calls itself for the next item uses one stack frame per item. Write a loop.

```cpp
// Flagged
void visitArms(Arms arms, size_t index)
{
    visitArms(arms, index + 1);
}
// Instead
void visitArms(Arms arms)
{
    for (Arm* arm : arms)
        visit(arm);
}
```

### `script-recursion`

Less certain. A script can nest its data as deep as it likes. Count the depth against a named limit, or say in a comment what bounds it.

```cpp
// Flagged
static void write(lua_State* L, int index)
{
    write(L, index);
}
// Instead
static void write(lua_State* L, int index)
{
    if (++L->nCcalls >= LUAI_MAXCCALLS)
        return;
    write(L, index);
}
```

## Compiler limits

A big enough module goes past these limits, and the compiler then emits the wrong bytecode. Both rules read `Compiler/`.

### `narrowed-constant`

`LOP_LOADK` has 16 bits for the constant's index. A module with more than 32767 constants wraps the index and reads outside the constant
table. `emitLoadK` switches to `LOP_LOADKX` for those.

```cpp
// Flagged
void load(int32_t cid)
{
    bytecode.emitAD(LOP_LOADK, target, int16_t(cid));
}
// Instead
void load(int32_t cid)
{
    emitLoadK(target, cid);
}
```

### `unchecked-import`

An import id has 10 bits for each constant index. Check that every index is below 1024 and fall back to the long form.

```cpp
// Flagged
void import(int32_t id)
{
    uint32_t iid = BytecodeBuilder::getImportId(id);
}
// Instead
void import(int32_t id)
{
    if (id < 1024)
        iid = BytecodeBuilder::getImportId(id);
}
```

## Code that hides mistakes

### `enum-default`

List the remaining values as cases, and put the fallback after the `switch`. A `default` turns off `-Wswitch`. That warning fails the build
when someone adds a value to the enum and forgets this `switch`. Enums with hundreds of values are exempt, such as IR commands.

```cpp
// Flagged
int size(Kind kind)
{
    switch (kind)
    {
    case Kind::A:
        return 1;
    default:
        return 2;
    }
}
// Instead
int size(Kind kind)
{
    switch (kind)
    {
    case Kind::A:
        return 1;
    case Kind::B:
        break;
    }
    return 2;
}
```

### `compiler-visitor`

A separate `AstVisitor` in the compiler still compiles when someone adds a node kind, but skips the new node. Add a fact to the walk in
`Compiler/src/Facts.h`, or query the module index. This rule reads `Compiler/`.

```cpp
// Flagged
struct Finder : AstVisitor
{
};
// Instead
struct Finder
{
    static constexpr const char* kName = "Finder";
};
```

### `may-fail`

Nobody who runs the suite sees a test marked `may_fail` fail. Fix the test, or the code it tests.

```cpp
// Flagged
TEST_CASE("name" * doctest::may_fail())
// Instead
TEST_CASE("name")
```

### `raw-version`

Turn a bytecode version into a named feature in the loader's `features`, and test the feature. Each version number is then in one place.

```cpp
// Flagged
void load(int version)
{
    if (version >= 4)
        loadTypes();
}
// Instead
void load(int version)
{
    features.typeInfo = version >= 4;
    if (features.typeInfo)
        loadTypes();
}
```

### `generic-error`

`GenericError` only holds text. Give the error a type in `Analysis/include/Luau/Error.h` with the names and ranges that luwu-lsp's quick fix
needs. This rule reads `Analysis/`.

```cpp
// Flagged
void check()
{
    reportError(GenericError{"no member"}, location);
}
// Instead
void check()
{
    reportError(MissingMember{name}, location);
}
```

### `null-node`

Less certain. Later passes crash on a null syntax tree node. Return an error node from `reportExprError`, `reportStatError`, or
`reportTypeError`. If the caller never hands the null on, say why in a comment. This rule reads `Parser.cpp`.

```cpp
// Flagged
AstExpr* Parser::parseTry()
{
    return nullptr;
}
// Instead
AstExpr* Parser::parseTry()
{
    // the caller parses a call instead
    return nullptr;
}
```

## Failing builds

This code builds on one computer and fails somewhere else.

### `vm-cxx11`

The Makefile builds `VM/` as C++11. `cargo test` and CI reject newer syntax there even though the CMake build passes.

```cpp
// Flagged
void f()
{
    if constexpr (sizeof(int) == 4)
        g();
}
// Instead
void f()
{
    if (sizeof(int) == 4)
        g();
}
```

### `captured-binding`

A C++17 lambda can't capture a structured binding, and the clang that CI uses rejects it. `INFO`, `CAPTURE`, and `CHECK_MESSAGE` put their
message in a lambda. Name the pair, or copy the binding into a variable.

```cpp
// Flagged
void f()
{
    for (const auto& [name, count] : list)
    {
        INFO(name);
    }
}
// Instead
void f()
{
    for (const auto& entry : list)
    {
        INFO(entry.first);
    }
}
```

## Comments, paths, and layout

### `private-note`

`CLAUDE.md` notes aren't in Luwu's repository, and nobody else can read one that a comment cites. Cite the RFC, or say it in the comment.

```cpp
// Flagged
// see TRAITS.CLAUDE.md
// Instead
// see rfcs/classes/traits.md
```

### `home-path`

A path in someone's home folder only exists on one computer. Use a path relative to the repository.

```cpp
// Flagged
const char* root = "/home/someone/luwu";
// Instead
const char* root = "tests/conformance";
```

### `flag-tag`

Flags get renamed and removed. Start a comment about a feature with the feature's name and its RFC.

```cpp
// Flagged
// LuwuGenericNominals: infers the arguments
// Instead
// Luwu Traits (rfcs/classes/traits.md): infers the arguments
```

### `crowded-parameters`

Less certain. A new function with more than three parameters gets one per line.

```cpp
// Flagged
void draw(int left, int top, int width, int height)
{
}
// Instead
void draw(
    int left,
    int top,
    int width,
    int height
)
{
}
```
