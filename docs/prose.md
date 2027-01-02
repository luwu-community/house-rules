# Prose rules

`seal cli/prose.luwu <file> [note|fix|bug|error]` checks a document, or the comments in a Luwu or Luau file. The rules look for sentence
shapes that make text hard to follow. They can't tell whether a text reads well. The style guide in
[STYLE.md](../STYLE.md) explains the reasons and has more examples.

The second argument says what the text is, and `note` is the default. `fix` is a description of a change, `bug` is a description of a bug,
and `error` is an error message or lint warning. Some rules only apply to one kind.

The groups are in order of importance. Code spans and quoted phrases aren't checked. A prose rule can't be turned off for one sentence.

- [Words that point at nothing](#words-that-point-at-nothing)
- [Clauses added after a comma](#clauses-added-after-a-comma)
- [Error messages](#error-messages)
- [Fixes and bugs](#fixes-and-bugs)
- [Sentences that say little](#sentences-that-say-little)
- [Word choice](#word-choice)

## Words that point at nothing

The reader has to know what each word stands for.

| Rule | Flagged | Better |
|---|---|---|
| `undefined-opener` | "It failed to load." as the first sentence | "The settings file failed to load." |
| `trailing-them` | "Classes and Traits explains how to write them." | "Classes and Traits explains how to write a class." |
| `comma-and-it` | "The pass runs, and it frees the list." | "The pass runs and frees the list." |
| `comma-and-they` | "The fields are private, and they stay that way." | "The fields are private and stay that way." |
| `trailing-the-way` | "Parentheses split the object the way the constructor builds it." | "Parentheses split the object by position." |
| `trailing-like` | "Patterns bind like the constructor takes it." | "Patterns bind by position." |
| `trailing-as-them` | "Values bind in pairs as the caller passes them." | "The first value binds to the first name." |
| `as-x-does` | "An attribute with arguments needs brackets, as it already does on functions." | "Attributes with arguments need brackets on types and functions alike." |
| `as-x-reads-it` | "A parameter as the editor reads it." | "A parameter's name and type." |

## Clauses added after a comma

A clause after a comma is fine when it says how the two facts connect. These openings usually don't. Reword the clause, or make it part of the
sentence. Cutting it off with a full stop leaves the same hole.

| Rule | Flagged | Better |
|---|---|---|
| `comma-so` | "The table is frozen, so writes fail." | "Writing to the frozen table raises an error." |
| `run-on` | "The file loads, but the header is old, so it stops, because versions differ." | "The loader stops because the header is old." |
| `comma-which` | "The parser stores children, which costs memory." | "Storing the children costs the parser memory." |
| `comma-ing` | "The call returns early, skipping the check." | "The call returns early and skips the check." |
| `comma-making` | "The pass runs once, making builds faster." | "Builds are faster because the pass runs once." |
| `comma-meaning` | "The flag is off, meaning nothing changes." | "Nothing changes while the flag is off." |
| `comma-with` | "The site has a footer, with link columns." | "The site has a footer with link columns." |
| `comma-without` | "The call returns, without a value." | "The call returns no value." |
| `comma-where` | "Open the file, where the rules are listed." | "Open the file that lists the rules." |
| `comma-thus` and `comma-hence` | "The value is nil, thus the call fails." | "The call fails because the value is nil." |
| `comma-the-ing` | "The loader reads a header, the remaining bytes follow." | "The loader reads a header and then the remaining bytes." |
| `split-add-on` | "Both hold a document. That lets a tool read a broken file." | "Both hold a document, and a tool can read a broken file from it." |

`comma-which` allows a clause that describes the noun right before it, as in "the parser, which is in `Ast`".

## Error messages

The rules in this group only apply to `error`. The reader of an error has only the message.

| Rule | What to do |
|---|---|
| `error-fix-first` | Start with what the reader can do. For a specific rewrite, ask "Did you mean '...'?". |
| `error-pronoun` and `error-plural-pronoun` | Name the thing instead of writing "it", "they", or "them". |
| `error-vague-word` | Say which value, name, or kind the message is about instead of "something". |
| `comma-and-clause` | Say one thing in each sentence, and put what to do first. |
| `error-semicolon` | Don't chain clauses with ";". Say what's wrong once and leave out the justification. |

## Fixes and bugs

The rules in this group only apply to `fix` and `bug`.

| Rule | Applies to | Flagged | Better |
|---|---|---|---|
| `bug-names-code` | `bug` | "The loader read past the end." | "`luau_load` read past the end of the buffer." |
| `fix-past-tense` | `fix` | "The check is in `luaH_resizearray`." | "Added a size check to `luaH_resizearray`." |
| `data-acts` | both | "A table value clears the constant." | "`emitStore` clears the constant when it stores a table." |

## Sentences that say little

| Rule | Flagged | Better |
|---|---|---|
| `covers-that` | "The traits page covers that." | Link the page, or cut the sentence. |
| `has-the-details` | "The RFC has the details." | Link the page, or cut the sentence. |
| `short-take` | "Hexadecimal and binary literals take suffixes too." | "You can add a suffix to a hexadecimal or binary literal." |
| `paired-code-examples` | "`[Health]` jumps to the trait and `[math.max]` links to the library docs." | "Click `[Health]` to open the trait or `[math.max]` to open the library docs." |
| `implied-limitation` | "All code can use a `public` member, and only the class can use a `private` one. Use `internal` to share a member with the module." | "Today, two classes can't share a member without making it `public`. Use `internal` to share it with only the module." |
| `passive-after-take` | "Any error that no arm takes is raised again." | "If no arm matches the error, `try` raises it again." |
| `errors-explain` | "Errors explain their jargon in a Help note." | "When an error uses jargon, a Help note under it explains the term." |
| `in-the-order` | "Methods are listed in the order the menu shows." | "Methods are in alphabetical order." |
| `for-free` | "You get hashing for free." | "Every tag has a hash." |

## Word choice

| Rule | Flagged | Better |
|---|---|---|
| `oxford-comma` | "classes, traits and enums" | "classes, traits, and enums" |
| `its-own`, `their-own`, and `possessive-own` | "Each object has its own values." | "Each object has separate values." |
| `table-field` | "Setting a table field to nil deletes it." | "Setting a table property to nil deletes the property." |
| `wins` | "The project setting wins." | "The project setting replaces the user's." |
| `keeps-its` | "The parser keeps its children." | "The parser stores the children." |
| `verbs-its` | "A trait lists its needed traits after the name." | "Write the traits a trait needs after `needs`." |
| `lives-in` | "The code lives in src." | "The code is in `src`." |
| `with-it` | "The error carries the position with it." | "The error has a position." |

"Field" is for classes, objects, and traits. A table has properties.
