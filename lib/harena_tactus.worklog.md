# harena_tactus worklog

## 2026-12-31 After Fran's first evening on the phone

- Fran: works perfectly; buttons should say what they do on the turnip level, and
  go away where they do nothing; tap the swarm's cards. Modes added: SALTUS, VIA,
  FORAMEN, FURTUM, MACHINA, ONUS, ELECTIO, CASUS, CERTUS. A button that stays
  keeps its place, because the thumb remembers it.
- Hiding Attack broke something quietly: after a fall every floor waits for a new
  strike. CASUS ("Try again") covers all floors. Before hiding a button again,
  check harena_descensus.c for what reads it (petitur, prior_ictus).
- A tap belongs to the button table it began in (moderamen_tactile.c): changing the
  table drops older taps. ELECTIO comes 35 steps after the cards, FORAMEN stands in
  between, so a thumb that was mashing Attack cannot pick a card.
- Top centre texts move down 14 pixels under the pills (harena_scriptura_summum).
- The simulator stalls for seconds in the boss room (its Metal service works off a
  backlog). The phone itself logged 16.7 ms on floors 1 to 8.
