# Copied code

`cli/copies.luwu` finds functions and types that a project has already. It reads Luwu, Luau, and Rust projects, and the C++ of Luwu and luwu-lsp.
Code is only compared with code in the same language.

## Before you write something

Look for a function or type that does the job. Give a few names it could have, or words for what it works on:

```text
seal cli/copies.luwu names normalize placement
```

The results have the likeliest match first. The words can be in any naming style, and the search also looks inside functions. Add
`--in <folder or Luwu branch>` to search another project.

## After you wrote it

```text
seal cli/copies.luwu check [<folder or Luwu branch>] [--since <commit>]
```

In a Luwu branch, this checks everything the branch adds. In any other project, it checks the changes you haven't committed. `--since` picks
an older commit to start from. The command exits with 1 when it finds a copy.

### `copied-code`

A new function or type is nearly the same as an existing one. Local names, comments, and whitespace don't count. The message has the file and
line of the existing code. Call that one, or give it a parameter for the difference.

### `similar-code`

Less certain. Existing code likely does the same job: it uses the same rare names, holds the same enum values, or is written out inside the
new function. Read it before you decide.

To accept either one, put `// allow(<rule>): <why>` right above the function or type. Luwu and Luau use `--` instead of `//`.

## What isn't flagged

- Edits to existing code, renamed functions, and functions that moved within a file.
- Tests, fixtures, examples, benchmarks, and generated or vendored code. `SKIPPED` in `checks/copies/projects.luwu` is the full list.
- In Rust, code for `#[cfg(test)]`, the insides of macros, and build scripts.

## What counts as existing code

Only code from before your work counts:

- **Most projects:** the last commit. Files that git ignores and projects without a commit are compared as they are on disk.
- **Luwu branches:** the Luwu checkout from the [configuration](../README.md#configuration), usually on `integration`. Code that the branch
  added or deleted is left out. When only another branch has the code, the message names that branch, and the advice is to move the code
  down to the lowest branch that needs it.
- **Earlier commits on the same branch:** these only count when the code is exactly the same apart from local names.
