# Write for a reader who wasn't there

Everything you write here is read by people outside your session: teammates, contributors and users. Some of them
don't know the codebase area, the vuln, the fix, the branch or the request you're answering. **The goal is that they
understand it on the first read.** The automated check catches a few bad shapes and nothing else, so passing it isn't
the goal.

## Reports about Luwu

The readers of a report work on Luwu, but they may not know the code a report is about,
or the feature it belongs to. Give that context first, especially for a new feature that has never been pushed: what the
feature does, how someone uses it, and what part of it this report touches.

Explaining a concept that some of these readers may not know is fine. Skip what every one of them knows, such as what
the `integration` branch and the conformance tests are for.

Before you finish, reread your text as that reader:

- **Introduce it.** Start with what the thing is and where it shows up: the feature, what someone was doing, what they
  saw.
- **Explain it well and don't overexplain.** Say what was wrong or asked, what changed and what's left. Leave out the
  investigation and internals the reader can't act on.
- **Define a noun before you use it.** A function, a flag, a tool or a term of ours gets a few words saying what it is
  the first time. Don't write "the gate", "the glue" or "the walk" to someone who has never heard of it.
- **Leave no word pointing at nothing.** Every "it", "them", "this" and "that", and every preposition ("for", "with",
  "on"), has an object named nearby.
- **Use whole sentences.** No note-to-self fragments and no arrows or shorthand.
- Follow "Writing prose" in `~/.claude/CLAUDE.md`.

Bad: "Fixed the walk so restated fields don't bind twice."

Good: "A class can list a constructor parameter again in its body to give it a computed default. The type checker
crashed on some of those classes. It now waits for the default's type before recording the field."

Put a comma before the "and" or "or" that ends a list of three or more: classes, traits, and enums.

Say what to do in the imperative ("tell them apart with `is`") and not in a second sentence that opens with "You can".

## What the user's votes on website rewrites showed

- Don't reword the user's sentence only to satisfy the check. Report the flag and leave the sentence as written.
- Fix the whole paragraph when the problem is bigger than one sentence.
- Cut details the reader doesn't need, such as internal class names or the exact wording of an error.
- Use the exact term, such as "inline" or the `is` and `implements` keywords.
- Add no passive voice. Give an instruction where one fits.
- Add what helps: a link, a warning, or a bullet list.

## Sentence shapes the user rejected

- Two short sentences made by cutting a clear clause off with a full stop. The user: "stop 'fixing' , so by splitting
  sentences". Reword the clause when it's unclear, and leave it when it's clear.
- A split whose second sentence repeats a noun from the first: "Luau is open sourced with release 0.501. The release
  includes ...". Keep the two facts in one sentence.
- A second sentence that opens with "That lets", "That's why", or "You can ... them".
- A plain clause turned into a noun phrase: "the way you'd index it" became "as an index expression".
- A short phrase stretched out: "live in host memory" became "are stored in memory that belongs to the host program".
- An action turned into the subject: "Writing a scoped field uses the same syntax as reading one".
- One sentence that chains a colon, commas, and ", and" into a run-on. Break it into a list or two full thoughts.

## Sentence shapes the user kept

The user put these originals back. A rewrite should keep these shapes.

- A sentence that opens with "That's how you", "That makes", or "It's a good place for" and follows the sentence it
  points at.
- A reason stated with "Because". Some ", so" sentences were put back too, but the gate flags new ones: they often hide a
  skipped step in the paragraph.

## From the second round of votes

- Say what a thing does before telling the reader to call it. Don't force an instruction to the front of a sentence.
- Show with an example, such as "as in `thing is Rock`" or "like a player object".
- Link to a page that explains a confusing term.
- Name the key concept of the page, such as userdata for objects a host gives to scripts.
- Check every claim against the docs, such as which function returns an integer's mode.

## From the third round of votes

- In Luwu, an object is always an instance of a class. Call a value the host program hands to scripts "userdata" or a native class.
- A table has properties. Classes, objects, and traits have fields.
- A rewrite keeps every fact in the original, such as that nil and "doesn't exist" are the same thing in a Luau table.
- Write choices as bullets when each one needs an explanation. Say which choice is the default and why.
- After a code example, open with what the reader can do and why they'd do it, not with what is an error.
- When you tell the reader to print or inspect something, name the job it helps with, such as debug printing.
- Stop once the facts are stated. A sentence that restates them as a guarantee was rejected.
