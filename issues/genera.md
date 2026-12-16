# Kinds and properties of an item (second draft, 2026-12-16)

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
- An item holds one thing. Where an older item holds several, each
  becomes its own item and names the older one under `was born of`.
- Where two kinds seem to fit, go by what the house has written, not
  by how the thing looks. A gap that a spec or a decision leaves on
  purpose is `left out for now, on purpose`, even where it shows as a
  fault.

## Kinds

### 1. Something is wrong
- it does the wrong thing
- it exposes something it should protect
- it loses or spoils data
- it is slower or hungrier than it should be
- it works on one system and not on another
- it leans on something outside the house
- it breaks some other rule of the house
- it is hard to use rightly
- two things share one name
- a test that cannot fail
- code in use that has no test
- words that no longer match the code
- the same code in two places
- finished code that nothing uses

### 2. Something is not there
- left out for now, on purpose
- begun and not finished
- an agent noticed it missing
- an idea, not yet wanted
- Fran wants it
- ruled out for good
- a vision not yet shaped

### 3. Work
- a task
- a campaign and its steps
- work in hand
- where a session left off
- the record of a session
- a brief to agents
- something done again and again

### 4. Something was decided
- a principle
- a ruling on how a unit is built
- a decision about the plan
- a standing rule for agents
- an exception to a rule, with its reason
- left undecided on purpose

### 5. Something is asked
- a question
- two writings disagree

### 6. Something was found out
- what an experiment showed
- a trap in how one works
- a fact about the world outside the house
- an account of a mishap
- a way of working that paid off
- a survey of facts gathered once

### 7. A description of what there is
- what a unit is for
- something a unit lets you do
- the map of the code
- how to do a thing, in words
- code worth copying
- the worklog of a unit
- a machine and what is on it
- a word of the house and what it means
- how a thing came to be as it is

### 8. In the plan
- a claim in the plan
- the outline of a curriculum
- a brainstorming run

### 9. Something to watch
- a danger in our circumstances
- something relied on and not checked
- a date that matters
- a prediction to check later
- a number we watch over time

## Properties every item carries

### kind
One of the kinds above.

### about
What in the repository the item concerns: a unit from the registry, a
file, a tool, or several of these. A reference to something that
exists, not a word chosen. If nothing in the repository can be named,
the item belongs in the plan.

### machines
The machines the item mentions, in its body or otherwise: none, one
or several names from this list. A machine is named in a body by the
same name and no other.
- the Alienware PC
- the Mac mini

### stands
For families 1, 2, 3, 5 and 9, which are work or call for it.
- still open
- someone has it in hand
- done in part
- done
- dropped without doing
- replaced by another item

### holds
For families 4, 6, 7 and 8, which are notes. When it was last found
so is under `reviewed`.
- holds as far as is known
- no longer true
- replaced by another item

### waits on
- waits on nothing
- waits on Fran
- waits on someone else
- waits on the world outside
- waits on finding out

### said by
With the date.
- Fran said it
- an agent said it
- someone else said it
- a written source says it

### checked
- a run shows it
- read in the code, not run
- reported, not checked in the code

### written
The date the item was written.

### reviewed
The date it was last looked at and found still true, and the commit
it was checked against. Empty until its first review.

### confirmed
How many reviews have found it still true.

### relations
Each names another item.
- is an instance of
- is blocked by
- follows
- answers
- was born of
- replaces
- is the same as

### clusters
The clusters Fran has placed it in. An item in none is in the inbox.

## Properties added by family

### Family 1: serious
- stops the work or risks harm
- gets in the way
- small

### Family 1: shows
- every time
- only sometimes
- only on hostile or extreme input

### Family 1: where
The file and line, with the line quoted, so that a later check can
see whether it still stands there. Lines move: the check looks for
the quoted line near the place cited, not only at it.

### Family 2: reason
Words; or `not recorded`.

### Family 2: would bring it back
Words; or `not recorded`.

### Family 3: steps
A list, each step done or not.

### Family 4: decided by
- Fran decided
- an agent decided on Fran's word
- an agent decided alone

### Family 6: conditions
The system, the version and the date measured.

### Family 9: by when
A date; or `no date`.

## What an item's body should hold

Enough for a session with no memory of this one to answer a question
from it or to take it up: what it is, why it matters, what was known
when it was written, and, for work, what the next step would be.
References to other items are by their names, not by a number alone,
and terms of the house are said in plain words at first use.
