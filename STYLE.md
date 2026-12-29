# Writing prose

The full rules with examples, as the user wrote them. `READERS.md` says who the text is for, and `checks/prose/rules.luwu` holds the
shapes the gate checks.

This applies every time you write a code comment, a doc comment, documentation, a commit message or any other prose
I'll read, in every project.

- **Reword an unclear clause after a comma. Don't cut it off with a full stop.** A clause that says plainly how it follows
  from the rest is good, and it often reads better than two short sentences: ", because Y", ", but X", ", while W", or ", and"
  with a named subject ("The second arm wants the whole error for its message, and `err is` gives the error a name").
  A ", which is/has/means/returns" clause that describes the noun before it is fine too.
  Clauses that hang loosely need rewording: ", with X", ", without V", ", making U", ", and it W", and a ", which" that means the whole
  sentence. Three or more joined clauses are a run-on. Error messages are stricter: no ", and" clause there.
  A ", so Z" clause often adds an unrelated fact, skips a step, or puts the main point last. Rewrite the whole paragraph around
  it to explain the missing step and lead with the main point. Splitting the sentence leaves the same hole.
  Handle an unclear clause like this:
  - Say how the facts connect, with "because" or "and", and name the subject instead of "it".
  - Often the comma can just be removed and the sentence reads better ("a footer like this site's with link
    columns").
  - Otherwise restructure the sentence so the fact is part of it ("you write the callout once as a class that gets
    the same methods", "... because ...").
  - If the clause repeats the example or the surrounding text, drop it ("right in the function's signature", "at
    full speed", "with a link to its own page").
- **No "in the order X verbs them" clauses.** ", in the order the overview and the contents box list them" or
  "in the order its menu lists them" restates what the list's position already shows. Drop it, or say the order
  directly when it matters ("alphabetical", "the order Luau added them").
- **No trailing comparison clauses that end in a back-pointing pronoun.** Don't end a sentence with *the (same)
  way / like / as* + a new subject + a verb + *it/them* ("Parentheses take the object apart the same way its
  constructor call builds it", "like the class's primary constructor takes them"). The reader has to hold two
  subjects and work out what the pronoun points to. Show the comparison with an example after a colon, or state the
  fact directly ("Parentheses bind them by position: `Cat("Nanuk", 9)` makes a cat, and `Cat(name, lives)` binds
  the same two values back out.").
- **No quips.** Cut punchy one-liners that add nothing ("A class can.", "You write the rules.", "for free", "never
  goes stale"). A short sentence that states a fact is fine.
- **No "x keeps its y" or "y lives in z".** Nobody talks like "the parser keeps its children", "a chip keeps its text
  out of the heading", "settings live under `luwu.*`" or "the code lives in `src/`". Say what happens instead: "the
  parser stores its children", "a chip's text isn't part of the heading", "settings go under `luwu.*`", "the code is
  in `src/`". The literal meanings stay ("keeps the stack balanced", a value that lives in a register). The same
  goes for things that "bring", "carry" or "take" something "with it/them" ("classes bring their types with them",
  "the error carries its position with it"): say what happens ("exported classes can be used as types").
- **No "its own" or "X's own".** "An object holds its own values", "a heading of its own", "on its own line", "the
  class's own methods" and every other "own" like them are padding. Drop "own" ("each object stores the values of its
  class's fields", "the class's methods"), or say the fact directly ("a separate heading", "on a separate line").
- **No sentence-final pronoun without a clear referent.** "Classes and Traits explains how to write them" leaves
  "them" pointing at nothing in the sentence. Name the thing ("explains how to write classes") or restructure.
- **No filler pointer sentences.** "X says where it goes", "X covers that" and "X has the details" add nothing. Link
  the page in an italic "See [page]" line, or say in a few words what the reader finds there.
- **Give a reason only when the reader needs it.** A clear ", because ..." is fine in a long sentence too. A reason about
  internals isn't ("reported as UnknownSymbol because luwu-lsp's quick fixes read it"): fold it in ("for luwu-lsp's quick
  fixes") or drop it. Quoted product wording that contains "because" (an error message) stays as it is.
- **Vary sentence length.** A run of short, same-shaped sentences reads as unreviewed machine prose.
- **No clipped, quippy sentences in docs.** Lines like "Patterns nest.", "The table is evaluated once.", "The field's
  name comes first." and "Destructure each item in a for loop's header." break the rules above. A paragraph that
  introduces or explains something is one or two real sentences that describe the concept well enough for a reader
  who needs to understand it. Name the subject instead of leaning on "it", and get the flow from sentence structure
  rather than comma add-ons.
- **Don't fix bad doc prose by adding words.** Rewording the same thin claim longer ("builds a table with a field for
  each local instead of array items") makes it worse. A good docs sentence tells the reader what they can do, often as
  "You can ..." or "Put/Use X to ...". It gives a concrete equivalent ("is the same as") or the reason to use the
  feature, then adds the rule the reader has to know. Skip the inline equivalent when the code example right below
  already shows the code: a sentence full of inline code blocks is confusing. Rewrites I've given, bad → good:
  - "A pattern in a for loop's header destructures each item as the loop reaches it." → "You can destructure loop
    variables in `for` loops:"
  - "In an expression, `.{ name, email }` builds a table with a field for each local instead of array items:" → "In
    an expression, `.{ name, email }` is the same as `{ name = name, email = email }` and keeps you from needing to
    restate the same name twice:"
  - "`Color.{ r, g, b }` is the same as `Color { r = r, g = g, b = b }` for plain old data (POD) classes:" →
    "Restructuring syntax also works when creating plain-old-data (POD) classes:"
  - "Put `export` in front of a pattern to export every name in the pattern. Classes re-exported this way bring
    their types with them:" → "Put `export` in front of a pattern to re-export names and types while destructuring.
    Like all exports, these exports create `const` bindings:"
- **Commit messages.** The subject is `type(scope): message` (`fix:`, `feat:`, `perf:`, `refactor:`), with a scope
  only when one makes sense. Keep it short and to the point: one fact, no commas unless I'd put one there, and no
  second clause tacked on. The body is simple sentences a reader gets on the first pass: the concrete situation,
  then what changed. Each sentence states one fact, without clause chains or packed parentheticals.
- **Describe changes as actions on code.** In commit messages, PR descriptions and fix tables, a fix says what the
  change did, in the past tense, and names the code it touched: "Added a check to `luaH_resizearray` that raises
  "table overflow" past `MAXSIZE`", "Moved the operand loads in the x64 and A64 lowerings before the tag branch". A
  bug says what the code did wrong and what broke: "`lua_newobject` ran a GC step that can reallocate the stack and
  then read the class from its old stack slot." Never write terse present-tense state where data seems to act ("A
  table value clears the old constant", "`NUM_TO_INT` on A64 compares with 2^31 and gives `INT_MIN`"). A table only
  stores values. Code is what does things.
- **When I hand you sentences, use them.** Fix typos and grammar only. Don't rewrite them into vaguer prose.


## Error messages

- Lead with what the user can do, or state what's wrong in one clause and follow with the fix. A syntax error that
  explains at length before the fix is unreadable.
- Suggest a specific rewrite as "Did you mean '...'?" and always ship a luwu-lsp quick action for the rewrite.
- Put the more important part first. When the rewrite says it all, open with it: "Did you mean 'if (try foo())? then'?
  'try foo()' is always truthy." When the reader first has to know what's wrong, open with that: "Unknown comment
  directive 'struct'. Did you mean 'strict'?"
- A reason is fine ("because" included). Don't justify a rule in a chain of clauses joined with ";" or ", so".
- Name the thing. No "it", "they" or "something".
- Wording the user dictated stays as written: put `// prose: user's wording` above the message.
