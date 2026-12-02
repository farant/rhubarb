/* arca_volumen.c - quae arca in plagula voluminis tangit (vide
 * include/arca_volumen.h)
 *
 * COGNITIO TABULARUM (probatio_arca_volumen eam pinnat):
 *   acta(seq, momentum, genus, datum, hora, machina, basis_hora,
 *        basis_machina, replica, basis_replica, seq_originis)
 *     - columnae et ordo ut ACTA_COLUMNAE in lib/volumen.c;
 *       seq_originis NULL actis propriis = seq
 *   massae(sigillum, contentum) - rowid implicitum, crescens (massae
 *     numquam delentur)
 *   praesentia(clavis, valor) - per volumen_praesens_* */
#include "arca_volumen.h"
#include "moneta.h"
#include "scrinium.h"

#include <string.h>

#define ACTA_POST \
    "SELECT seq, momentum, genus, datum, hora, machina, basis_hora," \
    " basis_machina, replica, basis_replica," \
    " COALESCE(seq_originis, seq) FROM acta WHERE seq > ? ORDER BY seq"

#define MASSAE_POST \
    "SELECT rowid, sigillum, length(contentum) FROM massae" \
    " WHERE rowid > ? ORDER BY rowid LIMIT ?"


/* ==================================================
 * incarnatio
 * ================================================== */

chorda
arca_volumen_incarnatio (
    Volumen* volumen,
    Piscina* piscina)
{
    chorda valor;
       b32 inventum = FALSUM;

    valor.datum    = NIHIL;
    valor.mensura  = ZEPHYRUM;
    si (!volumen || !piscina)
    {
        redde valor;
    }
    valor = volumen_praesens_legere(volumen,
        chorda_ex_literis(ARCA_CLAVIS_INCARNATIONIS, piscina), piscina,
        &inventum);
    si (inventum && valor.mensura == MONETA_ULID_MENSURA - I)
    {
        redde valor;
    }
    redde volumen_replica(volumen);
}

b32
arca_volumen_incarnationem_novare (
    Volumen* volumen)
{
    character ulid[MONETA_ULID_MENSURA];
    character titulus[XXXII];
       chorda clavis;
       chorda valor;

    si (!volumen)
    {
        redde FALSUM;
    }
    moneta_ulid_fortuita(ulid);
    strcpy(titulus, ARCA_CLAVIS_INCARNATIONIS);
    clavis.datum    = (i8*)titulus;
    clavis.mensura  = (i32)strlen(titulus);
    valor.datum     = (i8*)ulid;
    valor.mensura   = MONETA_ULID_MENSURA - I;
    redde volumen_praesens_ponere(volumen, clavis, valor);
}


/* ==================================================
 * acta et massae ordine
 * ================================================== */

Xar*
arca_volumen_acta_post (
    Volumen* volumen,
        s64  post_seq,
        i32  limes,
        i32  octeti_maximi,
    Piscina* piscina)
{
    ScriniumEnuntiatum* e;
                   Xar* acta;
                   i32  octeti = ZEPHYRUM;
               integer  gradus;

    si (!volumen || !piscina)
    {
        redde NIHIL;
    }
    acta  = xar_creare(piscina, (i32)magnitudo(VolumenActum));
    e     = scrinium_praeparare(volumen_scrinium(volumen), ACTA_POST);
    si (!acta || !e)
    {
        si (e)
        {
            scrinium_finire(e);
        }
        redde NIHIL;
    }
    scrinium_ligare_numerum(e, I, post_seq);
    dum ((gradus = scrinium_gradi(e)) == SCRINIUM_ORDO)
    {
        VolumenActum  a;
        VolumenActum* locus;
                 i32  linea;

        memset(&a, ZEPHYRUM, magnitudo(a));
        a.seq                = scrinium_columna_numerus(e, 0);
        a.momentum           = scrinium_columna_textus(e, 1, piscina);
        a.genus              = scrinium_columna_textus(e, 2, piscina);
        a.datum              = scrinium_columna_textus(e, 3, piscina);
        a.identitas.hora     = scrinium_columna_numerus(e, 4);
        a.identitas.machina  = scrinium_columna_textus(e, 5, piscina);
        a.basis.hora         = scrinium_columna_numerus(e, 6);
        a.basis.machina      = scrinium_columna_textus(e, 7, piscina);
        a.identitas.replica  = scrinium_columna_textus(e, 8, piscina);
        a.basis.replica      = scrinium_columna_textus(e, 9, piscina);
        a.seq_originis       = scrinium_columna_numerus(e, 10);
        linea                = arca_segmentum_actum_metiri(&a);
        /* actum primum semper; sequens solum si fines tenent */
        si (   xar_numerus(acta) > ZEPHYRUM
            && (   xar_numerus(acta) >= limes
                || linea > octeti_maximi
                || octeti > octeti_maximi - linea))
        {
            gradus = SCRINIUM_FACTUM;
            frange;
        }
        locus = (VolumenActum*)xar_addere(acta);
        si (!locus)
        {
            gradus = SCRINIUM_ERROR;
            frange;
        }
        *locus = a;
        octeti += linea;
    }
    scrinium_finire(e);
    redde gradus == SCRINIUM_FACTUM ? acta : NIHIL;
}

Xar*
arca_volumen_massae_post (
    Volumen* volumen,
        s64  post_ordine,
        i32  limes,
        s64* ad_ordinem,
    Piscina* piscina)
{
    ScriniumEnuntiatum* e;
                   Xar* massae;
                   s64  ultimus = post_ordine;
               integer  gradus;

    si (!volumen || !piscina)
    {
        redde NIHIL;
    }
    massae = xar_creare(piscina, (i32)magnitudo(ArcaMassaNota));
    e = scrinium_praeparare(volumen_scrinium(volumen),
        MASSAE_POST);
    si (!massae || !e)
    {
        si (e)
        {
            scrinium_finire(e);
        }
        redde NIHIL;
    }
    scrinium_ligare_numerum(e, I, post_ordine);
    scrinium_ligare_numerum(e, II, (s64)limes);
    dum ((gradus = scrinium_gradi(e)) == SCRINIUM_ORDO)
    {
        ArcaMassaNota* m = (ArcaMassaNota*)xar_addere(massae);

        si (!m)
        {
            gradus = SCRINIUM_ERROR;
            frange;
        }
        ultimus      = scrinium_columna_numerus(e, 0);
        m->sigillum  = scrinium_columna_textus(e, 1, piscina);
        m->mensura   = (i64)scrinium_columna_numerus(e, 2);
    }
    scrinium_finire(e);
    si (gradus != SCRINIUM_FACTUM)
    {
        redde NIHIL;
    }
    si (ad_ordinem)
    {
        *ad_ordinem = ultimus;
    }
    redde massae;
}

/* SELECT unius numeri; FALSUM si vitium */
interior b32
_numerum_quaerere (
              Scrinium* s,
    constans character* sql,
                   s64* exitus)
{
    ScriniumEnuntiatum* e = scrinium_praeparare(s, sql);
                   b32  bene;

    si (!e)
    {
        redde FALSUM;
    }
    bene = scrinium_gradi(e) == SCRINIUM_ORDO;
    si (bene)
    {
        *exitus = scrinium_columna_numerus(e, 0);
    }
    scrinium_finire(e);
    redde bene;
}

b32
arca_volumen_terminos (
    Volumen* volumen,
        s64* seq_ultimum,
        s64* massa_ultima)
{
     Scrinium* s;
          s64  seq    = ZEPHYRUM;
          s64  massa  = ZEPHYRUM;
          b32  propria;
          b32  bene;

    si (!volumen || !seq_ultimum || !massa_ultima)
    {
        redde FALSUM;
    }
    s = volumen_scrinium(volumen);
    /* transactio legendi una (BEGIN dilatum: nulla sera scribendi);
     * si vocator iam transactionem tenet, in ea legimus */
    propria = !volumen_in_transactione(volumen);
    si (propria && !scrinium_incipere(s))
    {
        redde FALSUM;
    }
    bene =    _numerum_quaerere(s,
                  "SELECT COALESCE(MAX(seq), 0) FROM acta", &seq)
           && _numerum_quaerere(s,
                  "SELECT COALESCE(MAX(rowid), 0) FROM massae", &massa);
    si (propria)
    {
        (vacuum)scrinium_committere(s);
    }
    si (bene)
    {
        *seq_ultimum   = seq;
        *massa_ultima  = massa;
    }
    redde bene;
}
