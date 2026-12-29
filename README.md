# house-rules

A strict linter for Luwu, Luau, prose, and the C++ in [Luwu](https://github.com/luwu-community/luwu). It flags more than Luwu's built-in lints
on purpose: those have to suit everyone's code, and these are one project's style rules.

```text
$ seal cli/code.luwu src
src/ages.luwu:1 [optional-lookup] "{ [string]: number }" a lookup can miss: make the value type optional (`{ [string]: true? }`)
```

Every message says how to fix the problem.

## The rules

| Page | What it's about |
|---|---|
| [Luwu and Luau](docs/luwu.md) | wrong results, types, control flow, and style |
| [Prose](docs/prose.md) | documentation, comments, commit messages, and error messages |
| [C++](docs/cpp.md) | memory safety and other mistakes in Luwu's C++ |
| [Copied code](docs/copies.md) | functions and types that a project has already |
| [Size](docs/size.md) | functions and types that are too big |

## Installing

You need a [seal](https://github.com/seal-runtime/seal) built with Luwu (0.9 or a prerelease of it), `git`, `rg`, and GNU `find`. The linter
has only run on Linux.

```sh
git clone https://github.com/luwu-community/house-rules
cd house-rules
seal setup project
```

`seal setup project` adds the type definitions that editors use.

## Usage

```text
seal cli/code.luwu <file or folder>...                   checks Luwu, Luau, and Luwu's C++
seal cli/prose.luwu <file> [note|fix|bug|error]          checks a document, or the comments in Luwu and Luau code
seal cli/copies.luwu names <name or word>...             finds existing functions and types
seal cli/copies.luwu check [<folder or Luwu branch>]     finds copies in what you wrote
```

A command that finds a problem exits with 1.

## Accepting flagged code

When flagged code is right as it stands, say why in a comment on its line or above it. A comment without a reason accepts nothing.

```luau
-- allow(cast): the host always sets this global
const config = host_config :: Config
```

- **Several rules:** separate the names with commas, as in `allow(cast, any)`.
- **A whole file:** write `-- allow-file(<rule>): <why>` on any line. This only works in Luwu and Luau.
- **Text that's only ASCII:** `allow-file(ascii)` turns off both `unicode` and `byte-cut`.
- **C++ and Rust:** start the comment with `//`. In C++, a comment above a function accepts the rule in the whole function.

Prose rules have no such comment. Reword the sentence, or change the rule.

## Configuration

The linter works without any configuration when your repositories are all in one folder. To change a path, copy `config.example.luwon` to
`config.luwon` and keep the lines you need. Git ignores that file.

```luau
return {
    luwu = "~/code/luwu",
    cache = "~/.cache",
}
```

| Setting | Default | What it's for |
|---|---|---|
| `repositories` | the folder that `house-rules` is in | the projects to search for copied code |
| `luwu` | `luwu` in that folder | the Luwu checkout that the C++ rules read |
| `luwu_worktrees` | `luwu-worktrees` in that folder | a folder with a git worktree for each Luwu branch |
| `luwu_lsp` | `luwu-lsp` in that folder | the checkout of Luwu's language server |
| `website` | `luwu-website` in that folder | the checkout of Luwu's website, whose strings are checked as prose |
| `reviews` | `copyreview/reviews` in that folder | votes on wording from copyreview, a tool that Luwu's maintainers use |
| `cache` | `$XDG_CACHE_HOME` or `~/.cache` | the index of functions and types |

A path can start with `~`. Set the `HOUSE_RULES_CONFIG` environment variable to use a configuration file somewhere else.

There's no setting that turns a rule off everywhere. Use `allow-file`, or remove the rule in a fork.

## Using the checks from Luwu code

Add an alias to your project's `.luaurc`: `"prose": "<path to house-rules>/checks/prose"`. Then call the prose check with a name for the text,
the text, and its kind:

```luau
const prose = require("@prose/prose")

for _, problem in prose.problems("summary", summary, "Note") do
    print(problem)
end
```

## With Claude Code

[agent-hooks](https://github.com/luwu-community/agent-hooks) runs this linter on what Claude Code writes.

## Contributing

[CONTRIBUTING.md](CONTRIBUTING.md) explains how to add a rule and where the code is.

## License

MIT, in [LICENSE.txt](LICENSE.txt). The code samples in `tests/fixtures` come from other projects, and `tests/fixtures/LICENSE.txt` has their
licenses.
