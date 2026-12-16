<!-- issue 00184 | source: tabularium 01M2PN1VYHTYS0D7C2DFWKFDA2 | written 2026-12-15 -->
# crusta bash-oracle tail: backslash-newline removed before tokens (reader), and a multi-line heredoc inside backticks

slug: crusta-line-continuation-and-backtick-heredoc
tabularium id: 01M2PN1VYHTYS0D7C2DFWKFDA2
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-17   last event: 2026-09-17
tags: crusta, bash, oraculum, lector, P11b, cauda
within: none
blocked by / blocks / follows / relates to:
  follows: "Bash/POSIX parser in materia (sixth client): lexer modes
    driven by the parser, words split into parts, heredoc body by
    reference, 'declare -f' oracle" (impletum, fulfilled)

## Description
After P11b (2026-09-16): the oracle [the comparison against real bash]
gives declare -f 103/112 and the bash -n difference 118/121, pinned
rising [the pinned pass counts may only go up]. The classes left over
are not trivial:

(I) bash removes '\'+newline BEFORE tokenization everywhere except inside
single quotes, a quoted heredoc, or a comment: 'i\'+nl+'f' = if,
'fi\'+nl+'i', '$(\'+nl+'(' = '$((' (arithmetic with a newline inside),
'${v\'+nl+'#\'+nl+'*a}' = '${v#*a}', 'x\'+nl+')' in a case option,
'<\'+nl+'<' = heredoc. Our lexer reads the pair as a 'continuation'
part inside a word, or as LAMINA [whitespace] trivia between words, so
reserved words, operators and expansion syntax split by a continuation
are not recognised. FreeBSD cases: line-cont1, 4, 5, 6, 7, 8, 9, 10
(eight in the oracle; line-cont5 and 6 also in the sanity set). Remedy =
a lexer that skips the pairs when recognising in all modes while the
tokens keep the raw bytes (the byte law): a redesign of recognition,
not a rule.

(II) freebsd:heredoc5.0 - a heredoc inside backticks that crosses lines
('cat <<EOF && echo `cat <<EOF' nl 'bar' nl 'EOF' nl '`' nl 'foo' nl
'EOF'): the inner body is inside the backticks, the outer one after the
backtick's closing line; we report 2 missing closings, bash exits 0.

Tooling: ORACULUM_OMNIA=1 ./crusta/compile_probationes.sh oraculum;
./crusta/oraculum.sh -domus (the house corpus is already 234/234). The
gate is a tree-of-the-case first, then the pin is raised.

## Notes
- 2026-09-17: NEW MEASUREMENT 2026-09-17 (6c62ebf9): this wanted item now
  holds a NAMED PIN. probatio_crusta_differentia.c PINNA_GRAVITATIS =
  122 of 125. The three remaining disagreements ALL belong to this wanted
  item:
  - freebsd:line-cont5.0 and line-cont6.0 ('\'+newline before lexing)
  - freebsd:heredoc5.0 (heredoc in a multi-line substitution)
  The same three that PINNA_CONCORDIUM (118 of 125) sees. So: when this
  is fulfilled, both pins will rise to 125. The number MEASURES the
  worth of this wanted item; it does not estimate it.

## Original (Latin)
titulus: crusta: cauda oraculi bash - backslash+linea nova ante lexemata sublata (lector), heredoc intra backtick plurium linearum

corpus:
```
Post P11b (2026-09-16): oraculum declare -f CIII/CXII, differentia bash -n CXVIII/CXXI pinnati ascendentes. Classes relictae, non viles:
(I) bash '\'+linea nova ANTE tokenizationem tollit ubique praeter apices simplices, heredoc citatum, commentarium: 'i\'+nl+'f' = if, 'fi\'+nl+'i', '$(\'+nl+'(' = '$((' (arithmetica cum linea nova intra), '${v\'+nl+'#\'+nl+'*a}' = '${v#*a}', 'x\'+nl+')' in optione, '<\'+nl+'<' = heredoc. Lector noster par ut partem 'continuatio' intra verbum aut trivium LAMINA inter verba legit - verba reservata, operatores et syntaxis expansionis per continuationem scissa non agnoscuntur. Casus FreeBSD: line-cont1, 4, 5, 6, 7, 8, 9, 10 (VIII oraculi; line-cont5 et 6 etiam sanitas). Remedium = lector qui paria saltat in agnitione omnium modorum dum lexemata crudos octetos servant (lex octetorum): redesignatio recognitionis, non regula.
(II) freebsd:heredoc5.0 - heredoc intra backtick qui lineas transit ('cat <<EOF && echo `cat <<EOF' nl 'bar' nl 'EOF' nl '`' nl 'foo' nl 'EOF'): corpus interius intra backtick, exterius post lineam clausurae backtick; nos clausurae absentes II, bash exitus 0.
Instrumentum: ORACULUM_OMNIA=1 ./crusta/compile_probationes.sh oraculum; ./crusta/oraculum.sh -domus (domus iam CCXXXIV/CCXXXIV). Porta arbor casu primum, deinde pinna attollitur.
```

## Audit (2026-12-15)
verdict: still valid (inferred; the oracle was not run)
evidence: crusta/probationes/probatio_crusta_differentia.c:64-65 still
  pins PINNA_CONCORDIUM 118 and PINNA_GRAVITATIS 122 - the values the
  2026-09-17 note gives while the three FreeBSD cases (line-cont5.0,
  line-cont6.0, heredoc5.0) disagree; the note says both pins rise to
  125 when this is done. No commit message mentions line-cont or
  heredoc5.
suggest: keep
