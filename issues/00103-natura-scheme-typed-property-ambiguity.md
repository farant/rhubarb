<!-- issue 00103 | source: tabularium 01KZBWKZ0QXKFESZ1NZ0QNVR0V | written 2026-12-15 -->
# natura: a property typed by a SCHEME, so the apparatus describes the scheme, not the value

slug: natura-scheme-typed-property-ambiguity
tabularium id: 01KZBWKZ0QXKFESZ1NZ0QNVR0V
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-08-06   last event: 2026-08-06
tags: natura, semantica, quaestio
within: none
blocked by / blocks / follows / relates to: none
signature: Fable 5

## Description
FOUND by the loader, round LX (rule III, the only warning in the
corpus).

editio.index_isbn has the type genus="isbn" modulus="identificatio",
but isbn is a SPECIES of schema_identificandi [identification scheme],
not a genus. Par. 5.2 asks for a GENUS.

NOT made an error because: rule II (relations) already accepts 'a
genus OR a dictionary thing', and par. 4b deliberately requires the
address to be ignorant of its level ("whether it is a kind or an
instance is a fact you learn on arrival").

BUT a true observation remains: TYPING A PROPERTY BY A SCHEME MAKES THE
APPARATUS DESCRIBE THE SCHEME, NOT THE VALUE. 'opacus=falsum' [opaque =
false] is true of isbn as a system; it says nothing about the isbn of
this book. The same category that the format already knows elsewhere
(gerens: the macOS species never sleeps; an installation sleeps).

MISSING: a way to say 'a value drawn from scheme X', distinct from 'a
thing that is X'. ONE occurrence: noted, not built. If a second comes
(telephone number? postal code? ISO currency?), it becomes a
mechanism.

## Notes
(none)

## Original (Latin)
titulus:

    natura: proprietas SCHEMATE typata - apparatus schema describit, non valorem

corpus (exactly as stored):

INVENTUM ab oneratore, rota LX (regula III, monitum unicum in corpore).

editio.index_isbn typum habet genus="isbn" modulus="identificatio", sed isbn SPECIES est schematis_identificandi, non genus. Par.5.2 GENUS poscit.

NON vulnus factum quia: regula II (relationes) 'genus AUT rem dictionarii' iam accipit, et par.4b addressam gradus NESCIAM esse consulto iubet ("whether it is a kind or an instance is a fact you learn on arrival").

SED observatio vera manet: TYPARE PROPRIETATEM SCHEMATE FACIT UT APPARATUS SCHEMA DESCRIBAT, NON VALOREM. 'opacus=falsum' de isbn ut ratione verum est; de isbn huius libri nihil dicit. Eadem categoria quam formatum alibi iam novit (gerens: species macOS numquam dormit, installatio dormit).

DEEST: modus dicendi 'valor ex schemate X haustus' distinctus a 're quae X est'. Occurrentia UNA - notatum, non aedificatum. Si secunda venit (numerus telephonicus? codex postalis? ISO currency?), mechanismus fit.

## Audit (2026-12-15)
verdict: still valid
evidence: natura/opus_scriptum.genera:314 index_isbn is still genus="isbn" modulus="identificatio"; no 'value drawn from scheme' form found in natura/*.genera (looked for schemate / ex_schemate).
suggest: keep
