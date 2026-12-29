# Changing the rules

Run `seal tests/run.luwu` after a change. The tests run every rule on an example that breaks it and on the examples in `docs/`. A rule
that isn't documented fails the tests.

## Adding a rule

| Kind | Where it goes | Where it's documented |
|---|---|---|
| Prose | a `Rule` in `checks/prose/rules.luwu` | `docs/prose.md` |
| Luwu and Luau | a `CodeRule` in `checks/code/code_rules.luwu`, `style_rules.luwu`, or `layout_rules.luwu` | `docs/luwu.md` |
| C++ | a `CppRule` in `checks/cpp/cpp_memory_rules.luwu` or `cpp_review_rules.luwu` | `docs/cpp.md` |

Each rule has a name, an instruction that says how to fix the problem, an example that breaks it, and a function that finds it. A C++ rule
also has similar code that passes.

In `docs/`, put a rule in the group it belongs to, above the rules that matter less. Its example starts with the line `-- Flagged` and has
the fixed code after `-- Instead`. C++ examples use `//`.

A C++ rule's `response` is `Refuse` when the rule is nearly always right, and `Tell` when it's less certain. An error inside a C++ rule is
ignored.

## Changing a limit

Change a limit for copied code in `checks/copies/copies.luwu`, and only with a real case in hand. `tests/copies.luwu` and `tests/rust.luwu` hold
real copies from Luwu and other projects. The size limits are at the top of `checks/copies/oversized.luwu`.

## Where things are

| Folder | What's in it |
|---|---|
| `cli/` | the three commands |
| `checks/prose/` | the prose rules, and the code that finds prose in source files |
| `checks/code/` | the Luwu and Luau rules (they read the syntax tree from seal's `ast` library) |
| `checks/cpp/` | the C++ rules (they read the text of the lines that changed) |
| `checks/copies/` | the search for copied code, and the size rules |
| `checks/shared/` | the configuration and the comments that accept code |

The search for copied code works in steps:

| Module | What it does |
|---|---|
| `languages.luwu` | says which language a file is in |
| `cpp_units.luwu`, `luwu_units.luwu`, and `rust_units.luwu` | find the functions and types in a file |
| `code_shapes.luwu` | turns a function or type into hashes that two copies share |
| `unit_index.luwu` | stores a project's hashes in `~/.cache/code-units` and reads changed files again |
| `projects.luwu` | picks the files that one file is compared with |
| `copies.luwu` | decides what counts as a copy |
| `origins.luwu` | decides whether matching code was there first, and which branch has it |
| `lookup.luwu` | ranks functions and types for `copies.luwu names` |
| `copy_lint.luwu` | writes the messages |

[agent-hooks](https://github.com/luwu-community/agent-hooks) depends on this repository. `checks/` never loads anything from there.
