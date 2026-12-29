# Luwu and Luau rules

Run `seal cli/code.luwu <file or folder>...` to check Luwu and Luau files. The groups are in order of importance, and so
are the rules in each group. A rule marked "Luwu only" needs syntax that Luau doesn't have and skips `.luau` files.

To accept code that's right as it stands, put `-- allow(<rule>): <why>` on its line or above it. The
[README](../README.md#accepting-flagged-code) has the other ways.

- [Wrong results](#wrong-results)
- [Types](#types)
- [Control flow](#control-flow)
- [Tables and text](#tables-and-text)
- [Classes and functions](#classes-and-functions)
- [Naming and comments](#naming-and-comments)
- [Layout](#layout)

## Wrong results

Code that breaks one of these can give the wrong answer.

### `byte-cut`

Luwu only. `string.sub` counts bytes, and cutting text by bytes can split a character such as `é` in half. The rule looks at variables whose
name says they hold text a person reads, such as `title` or `message`. If the text is always ASCII, say so in a comment.

```luau
-- Flagged
local title = "héllo"
local short = title:sub(1, 2)
-- Instead
local title = collections.Text("héllo")
local short = title:sub(1, 2)
```

### `unicode`

`%a`, `%w`, `%l`, `%u`, and `a-z` only match ASCII letters. Names in Luwu can use any Unicode letter, and prose does too. Patterns for
file paths are left alone.

```luau
-- Flagged
local first = ("été 2026"):match("%a+")
-- Instead
local words = collections.Text("été 2026"):words()
```

### `optional-lookup`

A lookup in a map can miss. Make the value type optional, and the type checker reminds you to handle `nil`.

```luau
-- Flagged
const ages: { [string]: number } = {}
-- Instead
const ages: { [string]: number? } = {}
```

### `splitlines`

Splitting lines by hand with `gmatch` drops empty lines or leaves a `\r` at the end of each line. In a seal script, use `str.splitlines`.
Other scripts aren't checked.

```luau
-- Flagged
local fs = require("@std/fs")
for line in fs.readfile("notes.txt"):gmatch("[^\n]+") do
    print(line)
end
-- Instead
local fs = require("@std/fs")
local str = require("@std/str")
for _, line in str.splitlines(fs.readfile("notes.txt")) do
    print(line)
end
```

## Types

### `any`

`any` turns off type checking for everything it touches. Write the real type, or use `unknown` and narrow it before use.

```luau
-- Flagged
const function show(value: any)
    print(value)
end
-- Instead
const function show(value: unknown)
    print(value)
end
```

### `cast`

A cast hides a type error instead of fixing it. Check the value with a guard or an `assert`. Casting the result of a `decode` call is
fine because its type can't be known.

```luau
-- Flagged
local found: string? = nil
local name = found :: string
-- Instead
local found: string? = nil
local name = assert(found, "no name was given")
```

### `nested-table-type`

A table type inside another on one line doesn't say what the inner table is. Give the inner type a name.

```luau
-- Flagged
type Teams = { [string]: { string }? }
-- Instead
type Players = { string }
type Teams = { [string]: Players? }
```

## Control flow

### `nested-loop`

Move the inner loop into a named function. A short loop inside another is fine. The rule flags three nested loops, an outer loop that's
15 lines long, and blocks that are more than two deep.

```luau
-- Flagged
for _, floor in building do
    for _, room in floor do
        for _, desk in room do
            print(desk)
        end
    end
end
-- Instead
const function print_desks(floor: Floor)
    for _, room in floor do
        for _, desk in room do
            print(desk)
        end
    end
end

for _, floor in building do
    print_desks(floor)
end
```

### `guard`

Luwu only. An early exit that gives nothing, or only a literal, fits on one line as a guard.

```luau
-- Flagged
const function double(x: number?): number?
    if not x then
        return nil
    end
    return x * 2
end
-- Instead
const function double(x: number?): number?
    return nil if not x
    return x * 2
end
```

### `buried-guard`

Luwu only. A guard that returns a computed value is easy to miss in a run of 12 or more lines with no blank line. Put blank lines around
it, or write it as an `if`.

```luau
-- Flagged
const function price(order: Order): number
    const base = order.base
    const tax = order.tax
    const shipping = order.shipping
    const discount = order.discount
    const tip = order.tip
    const fees = order.fees
    const credit = order.credit
    return total_of(order) if order.is_final
    const before_tax = base + shipping + tip
    const after_tax = before_tax + tax + fees
    return after_tax - discount - credit
end
-- Instead
const function price(order: Order): number
    return total_of(order) if order.is_final

    const before_tax = order.base + order.shipping + order.tip
    const after_tax = before_tax + order.tax + order.fees
    return after_tax - order.discount - order.credit
end
```

### `if-const`

Luwu only. When a value is only used inside the `if` below it, bind it in the condition.

```luau
-- Flagged
const user = find_user(id)
if user then
    greet(user)
end
-- Instead
if const user = find_user(id) then
    greet(user)
end
```

### `result-method`

Luwu only. Bind the value of a result with a pattern. `result:err()` says nothing about whether the result was an error.

```luau
-- Flagged
if const err = result:err() then
    print(err)
end
-- Instead
if result is Err(err) then
    print(err)
end
```

### `loop-fallback`

Looping over `x or {}` hides that the list can be missing. Test for it, or leave the function early.

```luau
-- Flagged
for _, name in names or {} do
    print(name)
end
-- Instead
if names then
    for _, name in names do
        print(name)
    end
end
```

### `or-chain`

Luwu only. When one value is compared with several strings, write one pattern.

```luau
-- Flagged
const is_warm = color == "red" or color == "orange" or color == "yellow"
-- Instead
const is_warm = color is "red" | "orange" | "yellow"
```

### `match-expr`

Luwu only. An if-then-else expression with two or more `elseif` parts reads better as a `match`. Use `when` arms for ranges.

```luau
-- Flagged
const size = if n < 10 then "small" elseif n < 100 then "medium" elseif n < 1000 then "large" else "huge"
-- Instead
const size = match n
    when n < 10 then "small"
    when n < 100 then "medium"
    when n < 1000 then "large"
    else "huge"
```

### `single-arm-match`

Luwu only. A `match` statement with one `case` is an `if`.

```luau
-- Flagged
match answer
case is "yes" then
    save()
else
    cancel()
end
-- Instead
if answer is "yes" then
    save()
else
    cancel()
end
```

### `loop-when`

Luwu only. When an `if` is the only thing in a loop, fold its condition into the loop.

```luau
-- Flagged
for _, user in users do
    if user.is_active then
        greet(user)
        log(user)
    end
end
-- Instead
for _, user in users when user.is_active do
    greet(user)
    log(user)
end
```

### `one-line-if`

An `if` statement takes at least three lines. An if-then-else expression can stay on one.

```luau
-- Flagged
if ready then start() end
-- Instead
if ready then
    start()
end
```

### `guard-spacing`

Luwu only. A blank line after a value's guards shows which value they check.

```luau
-- Flagged
const user = find_user(id)
return if not user
const team = find_team(user)
return if not team
-- Instead
const user = find_user(id)
return if not user

const team = find_team(user)
return if not team
```

## Tables and text

### `comprehension`

Luwu only. Write a loop that only fills a new table as a comprehension.

```luau
-- Flagged
const doubled = {}
for _, x in numbers do
    table.insert(doubled, x * 2)
end
print(doubled)
-- Instead
const doubled = {
    for _, x in numbers
    give x * 2
}
print(doubled)
```

### `text-builder`

Luwu only. Build text in a `collections.Text` instead of a list of strings for `table.concat`.

```luau
-- Flagged
const parts = {}
for _, name in names do
    table.insert(parts, name)
end
print(table.concat(parts))
-- Instead
const text = collections.Text()
for _, name in names do
    text:push(name)
end
print(text:tostring())
```

### `set-not-list`

A list that's only searched is a set. Looking up a key in a set is faster than searching a list.

```luau
-- Flagged
const RESERVED = { "con", "nul" }
print(table.find(RESERVED, name) ~= nil)
-- Instead
const RESERVED: { [string]: true? } = {
    con = true,
    nul = true,
}
print(RESERVED[name] == true)
```

### `ordered-map`

Luwu only. A list of keys next to a map of their values or positions is a `collections.OrderedMap`. The class keeps the two in step.
`collections` needs the `DebugLuwuBuiltinClasses` flag.

```luau
-- Flagged
local order, positions = {}, {}
local key = "a"
table.insert(order, key)
positions[key] = #order
-- Instead
local ages = collections.OrderedMap()
ages:set("a", 1)
```

### `number-list`

Luwu only. In a file with `--!optimize 2`, do math over a `collections.Vec<number>`. The numbers in a `Vec` are unboxed.
`collections` needs the `DebugLuwuBuiltinClasses` flag.

```luau
-- Flagged
--!optimize 2
local sizes: { number } = {}
-- Instead
--!optimize 2
local sizes: collections.Vec<number> = collections.Vec()
```

### `record-shorthand`

Luwu only. Don't write each name twice.

```luau
-- Flagged
local user = { name = name, age = age }
-- Instead
local user = .{ name, age }
```

### `useless-shorthand`

Luwu only. The `.` before `{` does nothing when no field uses the shorthand.

```luau
-- Flagged
local point = .{ x = 1 }
-- Instead
local point = { x = 1 }
```

### `table-move`

Nobody remembers the order of `table.move`'s arguments. Say in a comment what it copies where.

```luau
-- Flagged
table.move(extra, 1, #extra, #all + 1, all)
-- Instead
table.move(extra, 1, #extra, #all + 1, all) -- appends the extra items
```

## Classes and functions

### `methods`

Luwu only. When two or more functions in a module take the same record first, they may be better as methods of a class. Keep the record
when that's simpler. Types that are decoded from JSON aren't flagged.

```luau
-- Flagged
type Box = { size: number }
const function grow(box: Box) end
export function shrink(box: Box) end
-- Instead
export class Box(size: number)
    function grow(self) end
    function shrink(self) end
end
```

### `shared-members`

Luwu only. When two classes in a file repeat two or more of the same fields or methods, move those to a trait that both implement.

```luau
-- Flagged
class Cat
    name = ""
    age = 0
end
class Dog
    name = ""
    age = 0
end
-- Instead
trait Pet
    name = ""
    age = 0
end
class Cat implements Pet end
class Dog implements Pet end
```

### `shared-prefix`

Luwu only. Names that start with the same word belong together. Nest them in a class, trait, or enum named after the word. Nested
declarations need the `DebugLuwuNestedDeclarations` flag.

```luau
-- Flagged
class LoadError end
class LoadResult end
-- Instead
enum Load
    class Error end
    class Result end
end
```

### `trait-of-variants`

Luwu only. A trait whose nested declarations are all `variant` is an `enum`.

```luau
-- Flagged
trait Shape
    variant class Circle end
    variant class Square end
end
-- Instead
enum Shape
    class Circle end
    class Square end
end
```

### `enum-of-associates`

Luwu only. An enum whose nested declarations are all `associated` has no variants. Write a `trait`.

```luau
-- Flagged
enum Tools
    associated class Saw end
    associated class Axe end
end
-- Instead
trait Tools
    class Saw end
    class Axe end
end
```

### `const-function`

Declare a function that's only called as a function, not as a variable.

```luau
-- Flagged
const add = function(a: number, b: number)
    return a + b
end
print(add(1, 2))
-- Instead
const function add(a: number, b: number)
    return a + b
end
print(add(1, 2))
```

### `redundant-public`

Luwu only. Members are public by default. When every member says `public`, remove the word everywhere.

```luau
-- Flagged
class Point
    public x = 0
    public y = 0
end
-- Instead
class Point
    x = 0
    y = 0
end
```

## Naming and comments

### `doc-comment`

A comment above a function or type that the module declares starts with `---` or `--[=[`. Editors only show those two when you hover the
name. Everything a module exports needs one.

```luau
-- Flagged
-- Adds one to a number
const function increment(x: number): number
    return x + 1
end
-- Instead
--- Adds one to a number
const function increment(x: number): number
    return x + 1
end
```

### `naming`

Values are `snake_case`. Types, classes, and the strings in a union are `PascalCase`. Unions that a module exports can be lowercase, and so
can unions of outside spellings such as `"flex-start"`.

```luau
-- Flagged
local userName = "sam"
type Status = "open" | "closed"
-- Instead
local user_name = "sam"
type Status = "Open" | "Closed"
```

## Layout

The layout rules are only about where lines break.

### `leading-then`

In an if-then-else expression, `then` goes at the end of the condition's line.

```luau
-- Flagged
local label = if is_open
    then "open"
    else "closed"
-- Instead
local label =
    if is_open then
        "open"
    else
        "closed"
```

### `one-line-chain`

A chain of two or more method calls puts every call on a separate line, the first included.

```luau
-- Flagged
local title = name:trim():upper()
-- Instead
local title = name
    :trim()
    :upper()
```

### `one-when-per-line`

Luwu only. Put each `when` on a separate line.

```luau
-- Flagged
for _, user in users when user.is_active when user.age > 18 do
    greet(user)
end
-- Instead
for
    _, user in users
    when user.is_active
    when user.age > 18
do
    greet(user)
end
```

### `one-field-per-line`

A table with named fields puts each one on a separate line.

```luau
-- Flagged
local point = { x = 1, y = 2 }
-- Instead
local point = {
    x = 1,
    y = 2,
}
```
