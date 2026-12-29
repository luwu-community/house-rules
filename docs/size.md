# Size rules

The size rules stop big functions and types from getting bigger. They compare your code with the last commit. No command runs the size rules
yet, only [agent-hooks](https://github.com/luwu-community/agent-hooks) after each edit.

The rules read Luwu, Luau, and Rust projects and the C++ of Luwu and luwu-lsp. `repeated-message` only reads Luwu's C++. Nothing is checked during
a merge, and moved code always passes.

To accept code, put `// allow(<rule>): <why>` on it or above it. Luwu and Luau use `--` instead of `//`. The comment accepts what you add
until the next commit.

## `long-function`

Split the function, or put the new code in a new one. A function is too big in either of these cases:

- **Long and tangled:** more than 120 lines of code and a branch score over 25.
- **Very tangled:** a branch score over 60 at any length.

The branch score goes up by one for each branch and loop, and by one more for every branch, loop, or lambda around it. A long function with
few branches is easy to read and isn't flagged.

A function that's already too big can still gain 15 lines and 12 points between two commits, enough for a bug fix. Each arm of a `switch`,
`match`, or `else if` chain with eight or more arms is measured apart from the rest of the function.

About one in a hundred functions in Luwu's C++ is over a limit.

## `crowded-struct`

Group the fields that are set and read together in a new type. A type with more than 30 fields can't get another one. In Luwu's C++, a new
field that takes a type past 20 is reported too, but less strictly. The comment that accepts a field goes on the field.

## `repeated-message`

A new error, report, or lint message is already somewhere else in Luwu's C++. Raise it from one helper that both places call. When the other
place is in another library, share a constant in `Common`. Asserts, internal errors, and messages of one or two words don't count.
