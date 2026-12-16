# Kinds and properties of an item (draft, last revised 2026-12-16)

This file says what kinds of thing an item can be and what properties
it carries. It is a draft, written to be revised: nothing in it is
settled, and no item in this folder follows it yet. The files
`NNNNN-slug.md` beside it were written before it and keep their older
headers until each is taken up and sorted.

What the store is. It holds two things by one method. The first is
the leading edge of work: what is wrong, what is missing, what is in
hand. The second is notes on rhubarb itself: what was decided, what
was found out, what there is and how it came to be. It is not a
tracker and not a manual, though it does some of the work of each.
An item that is finished does not leave; what it records stays as
knowledge.

What belongs here. The store is organized around the code of this
repository. An item belongs here when something in the repository can
be named as what it is about: a unit, a file, a tool. An item about
aims, people, money or other projects belongs in the plan, which is
the broader store. The kinds below serve both; family 8 lives in the
plan.

The repository and an installation. The repository speaks of kinds of
system and tells the story of how things were built, and that story
may name a machine by its common name (see `machines` below). It does
not hold what identifies an installation: addresses, host names,
serial numbers, account names, paths under a home directory, keys.

How it is meant to be used:

- An agent that finds something worth keeping writes it down with its
  kind and leaves it in the inbox. It does not place it in a cluster.
- Fran names clusters and says what goes in them. An agent may offer
  an item to a cluster; only Fran places it.
- Every list of values below is closed. Where nothing fits, write
  `not recorded`, or `other:` followed by words. Do not coin a value.
  A new value joins a list only on Fran's word.
- Kinds and values are phrases, written as they stand here.
- An item holds one deed or one subject. The history of one deed
  stays together in its worklog. Where an older item holds several
  unrelated things, each becomes its own item and names the older
  one under `was born of`.
- Where two kinds seem to fit, go by what the house has written, not
  by how the thing looks. A gap that a spec or a decision leaves on
  purpose is `left out for now, on purpose`, even where it shows as a
  fault.

## Kinds

Every kind is of one of two sorts, said by its prefix. A `to do` item
is for a deed: it is finished when the deed is done. A `to know` item
is for knowing: it is never finished, only true or no longer true.
Either sort may stand in any family. An item never changes sort: when
a thing known comes to call for a deed, a `to do` item is born of it
and the note stays; when a deed is done, what it taught is written as
a `to know` item.

The two are kept differently. `to do` items have a heartbeat: Fran
asks what is due a look, and each is looked at again at intervals
that lengthen as it keeps being confirmed. `to know` items are a
store to draw on, with no such round. Their upkeep is also begun by
Fran, by asking: what notes cite files changed since a date, whether
what is known of a unit is still true, whether any two notes
disagree. Nothing here goes over the store unasked. A session that
answers from a note says which notes it relied on and whether each
still matched the code.

What is known is in two tiers. The first is the record: dated
entries in worklogs and conversations, added to and never tidied,
each true as of its date. An entry does not go stale; at most a
later one answers or corrects it. The second is the summation: the
`now` field of an item, one to a subject, rewritten, saying what
holds today and naming the entries it rests on. To ask whether a
thing is still true is chiefly to ask it of a summation.

### 1. Something is wrong
- to do: it does the wrong thing
- to do: it exposes something it should protect
- to do: it loses or spoils data
- to do: it is slower or hungrier than it should be
- to do: it works on one system and not on another
- to do: it leans on something outside the house
- to do: it breaks some other rule of the house
- to do: it is hard to use rightly
- to do: two things share one name
- to do: a test that cannot fail
- to do: code in use that has no test
- to do: words that no longer match the code
- to do: the same code in two places
- to do: finished code that nothing uses

### 2. Something is not there
- to do: left out for now, on purpose
- to do: begun and not finished
- to do: an agent noticed it missing
- to know: an idea, not yet wanted
- to do: Fran wants it
- to know: ruled out for good
- to know: a vision not yet shaped

### 3. Work
- to do: a task
- to do: a campaign and its steps
- to do: work in hand
- to do: where a session left off
- to know: a brief to agents
- to do: something done again and again

### 4. Something was decided
- to know: a principle
- to know: a ruling on how a unit is built
- to know: a decision about the plan
- to know: a standing rule for agents
- to know: an exception to a rule, with its reason
- to know: left undecided on purpose

### 5. Something is asked
- to do: a question
- to do: two writings disagree

### 6. Something was found out
- to know: what an experiment showed
- to know: a trap in how one works
- to know: a fact about the world outside the house
- to know: an account of a mishap
- to know: a way of working that paid off
- to know: a survey of facts gathered once

### 7. A description of what there is
- to know: what a unit is for
- to know: something a unit lets you do
- to know: the map of the code
- to know: how to do a thing, in words
- to know: code worth copying
- to know: a machine and what is on it
- to know: a word of the house and what it means
- to know: how a thing came to be as it is

### 8. In the plan
- to know: a claim in the plan
- to know: the outline of a curriculum
- to know: a brainstorming run

### 9. Something to watch
- to know: a danger in our circumstances
- to do: something relied on and not checked
- to do: a date that matters
- to do: a prediction to check later
- to know: a number we watch over time

## Types of field

An item is made of fields, and every field is of one of these types.
The name of a type says how the field behaves; a field of that type
behaves so wherever it appears, in a `to do` item or a `to know` one.

Small:
- one phrase chosen from a closed list
- several phrases chosen from a closed list
- a date
- one line of words
- a pointer to something in the code, by name or by quoting it
- a pointer to another item

Large:
- what holds now, rewritten when it changes. Carries the date and
  commit it was written at, and names the entries it rests on. It is
  behind when a field of dated entries or a conversation in the same
  item has something later than it.
- dated entries, added at the end and never changed. Each entry has
  its date and who wrote it.
- a conversation of signed replies that can branch. Each reply has its
  author, its date, what it replies to, and one of: adds to it; asks
  about it; answers; disagrees; corrects it.
- a record of each time it was checked. One line each: see Verifying.
- steps, each marked done or not
- a table of rows and columns

## Properties every item carries

### gist
Type: one line of words. What the item is, said so that a list of
gists can be read without opening the items.

### kind
Type: one phrase chosen from a closed list.
One of the kinds above.

### about
Type: a pointer to something in the code, by name or by quoting it;
one or several. What in the repository the item concerns: a unit from
the registry, a file, a tool, or several of these. A reference to
something that exists, not a word chosen. If nothing in the repository
can be named, the item belongs in the plan.

### machines
Type: several phrases chosen from a closed list.
The machines the item mentions, in its body or otherwise: none, one
or several names from this list. A machine is named in a body by the
same name and no other.
- the Alienware PC
- the Mac mini
- the MacBook
- the VPS

### stands
Type: one phrase chosen from a closed list.
For `to do` items.
- still open
- someone has it in hand
- done in part
- done
- dropped without doing
- replaced by another item

### holds
Type: one phrase chosen from a closed list.
For `to know` items. When it was last found so is under `reviewed`.
- holds as far as is known
- no longer true
- replaced by another item

### waits on
Type: one phrase chosen from a closed list.
- waits on nothing
- waits on Fran
- waits on someone else
- waits on the world outside
- waits on finding out

### said by
Type: one phrase chosen from a closed list, with a date.
- Fran said it
- an agent said it
- someone else said it
- a written source says it

### checked
Read from the log of verifications, not written by hand: the
strongest kind of verification the item has had. Until it has one:
- reported, not checked in the code

### written
Type: a date.
The date the item was written.

### reviewed
Read from the log: the date and commit of its latest verification.

### confirmed
Read from the log: how many verifications found it true. For `to do`
items the count sets how long until the next look.

### relations
Type: a pointer to another item, under one phrase of the list.
Each names another item.
- is an instance of
- is blocked by
- follows
- answers
- was born of
- replaces
- is the same as

### clusters
Type: several phrases chosen from a closed list, the list being the
clusters Fran has named. The clusters Fran has placed it in. An item
in none is in the inbox. A cluster holds items of both sorts and may
sit within another cluster; Fran names and places clusters as he does
items.

## Properties added by family

### Family 1: serious
Type: one phrase chosen from a closed list.
- stops the work or risks harm
- gets in the way
- small

### Family 1: shows
Type: one phrase chosen from a closed list.
- every time
- only sometimes
- only on hostile or extreme input

### Family 1: where
Type: a pointer to something in the code, by name or by quoting it.
The file and line, with the line quoted, so that a later check can
see whether it still stands there. Lines move: the check looks for
the quoted line near the place cited, not only at it.

### Family 2: reason
Type: one line of words.
Words; or `not recorded`.

### Family 2: would bring it back
Type: one line of words.
Words; or `not recorded`.

### Family 3: steps
Type: steps, each marked done or not.
A list, each step done or not.

### Family 4: decided by
Type: one phrase chosen from a closed list.
- Fran decided
- an agent decided on Fran's word
- an agent decided alone

### Family 6: conditions
Type: one line of words.
The system, the version and the date measured.

### Family 9: by when
Type: a date.
A date; or `no date`.

## The large fields an item may carry

Any item may carry any of these; none is required but the first for
a `to know` item that describes what stands.

### now
Type: what holds now, rewritten when it changes. For a `to do` item,
what is wrong or wanted as it stands today. For a `to know` item about
a unit, a file, a word or a way of doing a thing, the description
itself.

### worklog
Type: dated entries, added at the end and never changed. What was
tried, done, found and said along the way. The history of one deed
stays in the worklog of its item and is not split into items of its
own.

### talk
Type: a conversation of signed replies that can branch. Remarks,
questions and disagreements about the item. What Fran says of a thing
is a reply of his here.

### verifications
Type: a record of each time it was checked.

### table
Type: a table of rows and columns. For a survey.

## Verifying

To verify is to find out whether an item is still true. It is done
when Fran asks, in four steps.

1. Fran names the items to verify.
2. The session reads them and says, claim by claim, which kinds of
   verification below seem to bear on each.
3. Fran says which to do.
4. The session lays out the work it expects to do: the programs it
   will run, the files it will read, what it will look up outside,
   which machine it needs, what it must ask Fran. When Fran agrees,
   it does the work and writes one line to the log for each.

### Kinds of verification
By looking:
- the quoted line is still where it was cited
- the thing named still exists
- the code was read and does what is said
- the history shows it

By running:
- it builds and its tests pass
- it was run and behaved as said
- it was run on another system
- it was measured again
- it was counted again

By comparing:
- it agrees with another writing of the house
- it agrees with a source outside the house

By asking:
- Fran confirmed it

### Outcomes
- found true
- found true in part
- found no longer true
- could not be checked

### The log
A section of the item's own file, one line to a verification: the
date, the kind, the outcome, the commit, who did it, and the machine
by its name from the `machines` list where one was used.

## Where items are kept

The code, with its comments in Latin, is the text. It is not marked
up for this store, and a session translates a comment when Fran
wants to read it.

A `to know` item about a place in the code is a gloss on it: written
in English, kept outside the source, and tied to its place by the
name of the function, type or file, or by quoting the words it
speaks of, never by a line number alone. When the name or the quoted
words can no longer be found, the gloss comes up for a look.

The worklog kept beside a source file, `name.worklog.md`, stays as it
is: a list of dated entries, newest last. It is the worklog field of
the item about that file, and nothing in it need move. An entry is
free prose. A passage in an entry may be lifted into the store by
beginning it with a `to know` kind, so that a script can gather every
such passage across all worklogs; an entry with no such passage is
still a good entry.

Summations are a body of their own, apart from the worklogs and from
this folder: a set of writings that can be read and handed on by
itself. A summation is written when Fran asks for it and not
otherwise, so the body is partial, and is meant to be. A subject
with no summation is not a fault, and a summation may leave a
heading `not yet written`. A page made by script lists which
subjects have one, which have part of one and which have none.
Where the body sits and what it is called are not yet settled.

A `to do` item, and anything with no one place in the code to hang
on, is a file of its own in this folder, named by number and slug.
A file does not move when its item is done; its path is its name
for good. Lists by kind, by cluster and by unit are made by a script
from the fields and are not written by hand.

## Writing an item

Write for a session with no memory of this one, which must answer a
question from the item or take it up. Name other items by what they
are, not by a number alone, and say a term of the house in plain
words at its first use. For work, say what the next step would be.
