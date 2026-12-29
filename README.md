# house-rules

A strict linter for Luwu, Luau, Luwu's C++, and prose. It flags more than Luwu's lints do on purpose: those have to suit
everyone's code, and these are one project's style rules. People and agents can both use it.

## Checking your files

```text
seal cli/prose.luwu <file> [fix|bug|note]          checks a document's prose, or the comments in Luwu and Luau code
seal cli/code.luwu <file or folder>...             checks Luwu and Luau code, and the C++ in a Luwu checkout
seal cli/copies.luwu names <name or word>...       finds existing functions and types that do a job
seal cli/copies.luwu check [<folder or branch>]    compares new code with the code that was there before
```

Each problem is an instruction that says how to fix it. The commands exit with 1 when they find one.

## Setting it up

You need a seal built with Luwu, `rg`, `git`, and GNU `find`. It has only run on Linux.

1. Clone this repository next to your other ones and run `seal setup project` in it for seal's typedefs.
2. If your Luwu checkout isn't next to it, copy `config.example.luwon` to `config.luwon` and set the paths that differ.

[agent-hooks](https://github.com/luwu-community/agent-hooks) runs these checks on everything Claude Code writes.

## Using the prose checks from Luwu

```luwu
const prose = require("@prose/prose")

const found = prose.problems("summary", text, "Note")
```

Add the alias to the caller's `.luaurc`: `"prose": "<path to this repository>/checks/prose"`. Code in other languages runs
`cli/prose.luwu` and reads the exit code.

## Adding a flag

Add a `Rule` to `checks/prose/rules.luwu` with a name, an instruction, an example that breaks it, and a `breaks` function, then run
`seal tests/run.luwu`. Every caller gets the rule the next time it runs.

## Code rules

`checks/code/code_rules.luwu` holds rules about how Luau and Luwu code is written, checked on the syntax tree with seal's `ast`
library. A guard written as a three-line `if` is one example. These are personal requirements and stay out of the
language's linter. The hooks report them along with the prose flags.

`seal cli/code.luwu <file or folder>...` runs the code rules by hand. It prints each finding and exits 1 when there's
one.

To accept flagged code, put `-- allow(<rule>): <why>` on its line or in the comments right above it. One comment can
name several rules, separated by commas. A comment with no reason accepts nothing.

To turn a rule off for a whole file, put `-- allow-file(<rule>): <why>` on any line of the file. Use
`allow-file(ascii)` for a file whose text is only ASCII. It turns off `unicode` and `byte-cut`.

## C++ rules

`checks/cpp/cpp_memory_rules.luwu` and `checks/cpp/cpp_review_rules.luwu` hold rules for Luwu's C++. They come from bugs and review
notes that kept coming back. Casting a script's number to an integer type without a range check is one example. The rules read
only the lines an edit adds. Moving or rewording a line that already broke a rule isn't flagged.

A rule marked `Refuse` stops an `Edit` or `Write` call. A command that breaks one hears about it right after it runs. A
rule marked `Tell` is less certain. The stop hook reports it if the line is still there when the agent finishes. An error
inside a rule never blocks an edit.

To accept flagged C++, put `// allow(<rule>): <why>` on its line, in the comments right above it, or above its function. A
comment with no reason accepts nothing.

To add a rule, add a `CppRule` with an example that breaks it and C++ that passes, then run `seal tests/run.luwu`. The
test runs every rule on its example.

Two more C++ rules look past the edited lines. They're in `checks/cpp/cpp_growth.luwu`. The stop hook shows what's left when the
agent finishes.

- `repeated-message` finds a new error, report, or lint message that the checkout already has, or that the edit writes
  twice. The advice is one helper that raises it. When only another library has it, the advice is one constant in Common.
  Asserts, internal errors, and messages of one or two words don't count.
- `crowded-struct` finds a field added to a class or struct that ends up with more than 20. The advice is to group the
  fields that are set and read together. To accept a field, put the allow comment on the field, not on the struct.

## Code that's too big

`checks/copies/oversized.luwu` has two rules that keep big code from growing. They work on Luwu's C++, luwu-lsp's C++, Luwu, Luau, and
Rust. Both refuse an `Edit` or `Write` call. A command that breaks one hears about it right after it runs, and the stop hook
checks again.

- `long-function` refuses more code in a function that's too big, and a new function that starts out too big. That's over
  120 lines of code with a branch score over 25, or any branch score over 60. The branch score adds one for each branch and
  loop, and one more for each branch, loop, or lambda around it.
- `crowded-struct` refuses a new field in a type with more than 30, and a new type that starts out with more.

A function over a limit can still gain 15 lines and 12 points between two commits. That leaves room for a bug fix. An edit
that adds nothing always passes. Moved code passes too. Nothing is checked during a merge.

Each arm of a `switch`, `match`, or `else if` chain with eight arms or more is measured apart from the rest of its function. A
long flat `switch` isn't flagged, but one big arm in it is.

To accept code, put `// allow(<rule>): <why>` in a comment on it or above it. In an existing function or type, the comment accepts
what's added until the next commit. Each new field needs a comment.

About one function in a hundred in Luwu's C++ is over a limit. A big function grew 96 different times in the 700 commits
that the limits were tried on. About one in five of those would have been refused. To change how code is counted, edit `checks/copies/function_size.luwu`
for C++ and Rust or `checks/copies/luwu_size.luwu` for Luwu.

## Copied code

Before you write a function or type, look for one that does the job. Give a few names it could have, or words for what it
works on:

```
seal cli/copies.luwu names normalizePlacement inherit bits
```

The words are found in any style of name, joined VM names included, and in the code of functions that use such a name. Add
`--in <folder or Luwu branch>` to search from somewhere else.

To check what you wrote, run `dup.luwu check` in the checkout, or give it a folder or the name of a Luwu branch. It checks
everything a Luwu branch adds, and the uncommitted changes anywhere else. `--since <commit>` picks another start.

The hooks run the same check on every edit. It has two rules. They compare every new function, class, struct, enum, and
group of `#define` constants with the rest of the project, in Luwu's C++, luwu-lsp's C++, and every Luwu or Luau project in
the `repositories` folder of `config.luwon`.

- `copied-code` refuses a new function or type that's nearly the same as an existing one. Local names, comments, and
  whitespace don't count. The message gives the file and line of the existing code. To
  move a function to another file, delete it from the old one first. Code that moves down from another Luwu branch passes.
- `similar-code` tells the agent about existing code that likely does the same job. It uses the same rare names, holds
  the same enum values, or is written out inside the new function. The agent hears about it right after the edit, and
  the stop hook holds it back until the code is gone or accepted.

To accept either one, put `// allow(<rule>): <why>` right above the function or type (`-- allow(<rule>): <why>` in Luwu).

C++, Luwu, Luau, and Rust are compared, each with itself. In Rust that's functions, structs, enums, traits, and impls.
Code for `#[cfg(test)]`, the insides of macros, and build scripts in a `build` folder are left out.

An edit to existing code, a renamed function, and a function that moved within its file aren't new. An edit near two old
copies isn't flagged.

Only code from before the work counts as existing:

- In Luwu, a branch is compared with the `luwu` checkout of `config.luwon`, usually on `integration`. Code that the branch itself
  added or deleted since the branches it builds on is left out. The pipeline's branch files say what a
  branch builds on.
- Code from an earlier commit on the same branch counts only when it's exactly the same. Only the names of locals can differ. Code
  from the same commit or from uncommitted changes never counts.
- When only another branch has the code, the message names the lowest one, or the glue patch. The advice is to move the
  code down to the lowest branch that needs it.
- Any other project is compared with its last commit. Files that git ignores and projects without a commit are compared
  as they are on disk.

Tests, fixtures, examples, benchmarks, generated code, and vendored code are left out on both sides. `SKIPPED` in
`checks/copies/projects.luwu` has the list.

| Module | What it does |
|---|---|
| `checks/copies/cpp_units.luwu`, `checks/copies/luwu_units.luwu`, and `checks/copies/rust_units.luwu` | find the functions and types in a file |
| `checks/copies/languages.luwu` | says which language a file is in and what reads it |
| `checks/copies/code_shapes.luwu` | turns one into hashes that two copies share |
| `checks/copies/unit_index.luwu` | stores and searches a project's hashes in `~/.cache/code-units` |
| `checks/copies/projects.luwu` | picks the files that one file is compared with |
| `checks/copies/origins.luwu` | decides whether matching code was there before the work, and which branch has it |
| `checks/copies/lookup.luwu` | ranks functions and types by the words in their names and code |
| `cli/copies.luwu` | the command line version |
| `checks/copies/copies.luwu` | compares units and decides what counts as a copy |
| `checks/copies/copy_lint.luwu` | writes the messages and reads the accepting comments |

The cache compares each file's inode, size, and times with the last run and reads changed files again. The first edit in
a new Luwu worktree takes about a second to fill it.

`tests/copies.luwu` and `tests/rust.luwu` hold real copies that agents made. `tests/origins.luwu` builds a small checkout
with branches. Change a limit in `checks/copies/copies.luwu` only with one of those cases in hand, and run `seal tests/run.luwu`.

## License

MIT, in `LICENSE.txt`. The code samples in `tests/fixtures` come from Luwu, Luau, and Lua. `tests/fixtures/LICENSE.txt` has their license.
