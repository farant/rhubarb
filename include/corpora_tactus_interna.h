/*
 * corpora_tactus_interna.h - ianua PRIVATA corpora_tactus, pro
 * probatione sola
 *
 * corpora_tactus_quaerere facies et costas quae axem optimum dare non
 * possunt omittit. corpora_tactus_tarde nihil omittit. Fructus et
 * memoria octetum pro octeto eadem esse debent: probatio id in
 * paribus fortuitis asserit.
 */

#ifndef CORPORA_TACTUS_INTERNA_H
#define CORPORA_TACTUS_INTERNA_H

/* <aedilis corpus="lib/corpora_tactus.c"/> */

#include "latina.h"
#include "corpora_forma.h"
#include "corpora_tactus.h"

b32
corpora_tactus_tarde (
       constans CorporaForma* forma_a,
       constans CorporaSitus* situs_a,
       constans CorporaForma* forma_b,
       constans CorporaSitus* situs_b,
                         f32  margo,
        CorporaTactusMemoria* memoria,
               CorporaTactus* tactus);

#endif /* CORPORA_TACTUS_INTERNA_H */
