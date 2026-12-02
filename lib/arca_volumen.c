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
#include "filum.h"
#include "moneta.h"
#include "scrinium.h"

#include <stdio.h>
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


/* ==================================================
 * imago (T3)
 * ================================================== */

#define CAUSA_MAXIMA  CCLVI
#define VIA_MAXIMA    MXXIV

hic_manens character CAUSA[CAUSA_MAXIMA];

constans character*
arca_volumen_causa (vacuum)
{
    redde CAUSA;
}

/* causa = "praefixum: res" (res NIHIL licet), truncata */
interior vacuum
_causam_ponere (
    constans character* praefixum,
    constans character* res)
{
    i32 n = ZEPHYRUM;

    dum (*praefixum && n < CAUSA_MAXIMA - I)
    {
        CAUSA[n++] = *praefixum++;
    }
    si (res)
    {
        si (n < CAUSA_MAXIMA - III)
        {
            CAUSA[n++] = ':';
            CAUSA[n++] = ' ';
        }
        dum (*res && n < CAUSA_MAXIMA - I)
        {
            CAUSA[n++] = *res++;
        }
    }
    CAUSA[n] = '\0';
}

/* res sqlite_master: titulus et definitio */
nomen structura {
    chorda titulus;
    chorda definitio;
} Definitio;

/* chorda in litteras terminatas (piscina) */
interior character*
_litterae (
     chorda  c,
    Piscina* p)
{
    character* l = (character*)piscina_allocare(p,
                       (memoriae_index)(c.mensura + I));

    si (c.mensura > ZEPHYRUM)
    {
        memcpy(l, c.datum, (size_t)c.mensura);
    }
    l[c.mensura] = '\0';
    redde l;
}

/* identificator SQL inter "..." (virgulae geminatae) */
interior character*
_identificator (
     chorda  titulus,
    Piscina* p)
{
    character* l = (character*)piscina_allocare(p,
                       (memoriae_index)(II * titulus.mensura + III));
          i32 n = ZEPHYRUM;
          i32 k;

    l[n++] = '"';
    per (k = ZEPHYRUM; k < (i32)titulus.mensura; k++)
    {
        si (titulus.datum[k] == '"')
        {
            l[n++] = '"';
        }
        l[n++] = (character)titulus.datum[k];
    }
    l[n++]  = '"';
    l[n]    = '\0';
    redde l;
}

/* definitiones generis dati ex fonte, ordine creationis; NIHIL si
 * vitium */
interior Xar*
_definitiones (
              Scrinium* s,
    constans character* sql,
               Piscina* p)
{
    ScriniumEnuntiatum* e    = scrinium_praeparare(s, sql);
                   Xar* res  = xar_creare(p, (i32)magnitudo(Definitio));
               integer  gradus;

    si (!e || !res)
    {
        si (e)
        {
            scrinium_finire(e);
        }
        redde NIHIL;
    }
    dum ((gradus = scrinium_gradi(e)) == SCRINIUM_ORDO)
    {
        Definitio* d = (Definitio*)xar_addere(res);

        si (!d)
        {
            gradus = SCRINIUM_ERROR;
            frange;
        }
        d->titulus    = scrinium_columna_textus(e, 0, p);
        d->definitio  = scrinium_columna_textus(e, 1, p);
    }
    scrinium_finire(e);
    redde gradus == SCRINIUM_FACTUM ? res : NIHIL;
}

/* "CREATE VIRTUAL" in initio definitionis (litteris quibuslibet)? */
interior b32
_virtualis (
    chorda definitio)
{
    constans character* signum  = "CREATE VIRTUAL";
                   i32  n       = (i32)strlen(signum);
                   i32  k;

    si ((i32)definitio.mensura < n)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        character c = (character)definitio.datum[k];

        si (c >= 'a' && c <= 'z')
        {
            c = (character)(c - 'a' + 'A');
        }
        si (c != signum[k])
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* tabulas creare et ordines copiare; deinde indices, conspectus,
 * incitamenta. FALSUM = vitium (causa posita). */
interior b32
_imaginem_implere (
    Scrinium* imago,
         s64* seq,
         s64* massa_ordo,
     Piscina* p)
{
          Xar* tabulae;
          Xar* cetera;
    character  sql[VIA_MAXIMA];
          s64  habet   = ZEPHYRUM;
          s64  versio  = ZEPHYRUM;
          i32  k;

    si (   !_numerum_quaerere(imago,
               "SELECT COALESCE(MAX(seq), 0) FROM fons.acta", seq)
        || !_numerum_quaerere(imago,
               "SELECT COALESCE(MAX(rowid), 0) FROM fons.massae",
               massa_ordo))
    {
        _causam_ponere("fons non est volumen", scrinium_error(imago));
        redde FALSUM;
    }
    tabulae = _definitiones(imago,
        "SELECT name, sql FROM fons.sqlite_master WHERE type = 'table'"
        " AND name NOT LIKE 'sqlite_%' ORDER BY rowid", p);
    cetera  = _definitiones(imago,
        "SELECT name, sql FROM fons.sqlite_master WHERE type IN"
        " ('index', 'view', 'trigger') AND sql IS NOT NULL"
        " ORDER BY rowid", p);
    si (!tabulae || !cetera)
    {
        _causam_ponere("definitiones fontis legi nequeunt",
            scrinium_error(imago));
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < xar_numerus(tabulae); k++)
    {
        Definitio* d        = (Definitio*)xar_obtinere(tabulae, k);
        character* titulus  = _identificator(d->titulus, p);

        si (_virtualis(d->definitio))
        {
            _causam_ponere("tabula virtualis", _litterae(d->titulus,
                p));
            redde FALSUM;
        }
        si (!scrinium_exsequi(imago, _litterae(d->definitio, p)))
        {
            _causam_ponere("tabula creari nequit",
                _litterae(d->titulus, p));
            redde FALSUM;
        }
        si (   d->titulus.mensura                     == VI
            && memcmp(d->titulus.datum, "massae", VI) == ZEPHYRUM)
        {
            /* contenta massarum NON copiantur: sigillum et ordo */
            strcpy(sql, "INSERT INTO main.massae (rowid, sigillum,"
                " contentum) SELECT rowid, sigillum, zeroblob(0) FROM"
                " fons.massae");
        }
        alioquin
        {
            si (strlen(titulus) * II + LXIV > VIA_MAXIMA)
            {
                _causam_ponere("titulus tabulae nimius", NIHIL);
                redde FALSUM;
            }
            sprintf(sql, "INSERT INTO main.%s SELECT * FROM fons.%s",
                titulus, titulus);
        }
        si (!scrinium_exsequi(imago, sql))
        {
            _causam_ponere("ordines copiari nequeunt",
                _litterae(d->titulus, p));
            redde FALSUM;
        }
    }
    /* numeratores AUTOINCREMENT (etiam ultra maximum praesentem) */
    si (   _numerum_quaerere(imago, "SELECT COUNT(*) FROM"
               " fons.sqlite_master WHERE name = 'sqlite_sequence'",
               &habet)
        && habet > ZEPHYRUM
        && _numerum_quaerere(imago, "SELECT COUNT(*) FROM"
               " main.sqlite_master WHERE name = 'sqlite_sequence'",
               &habet)
        && habet > ZEPHYRUM)
    {
        si (   !scrinium_exsequi(imago,
            "DELETE FROM main.sqlite_sequence")
            || !scrinium_exsequi(imago,
            "INSERT INTO main.sqlite_sequence"
                   " SELECT * FROM fons.sqlite_sequence"))
        {
            _causam_ponere("numeratores copiari nequeunt", NIHIL);
            redde FALSUM;
        }
    }
    per (k = ZEPHYRUM; k < xar_numerus(cetera); k++)
    {
        Definitio* d = (Definitio*)xar_obtinere(cetera, k);

        si (!scrinium_exsequi(imago, _litterae(d->definitio, p)))
        {
            _causam_ponere("definitio creari nequit",
                _litterae(d->titulus, p));
            redde FALSUM;
        }
    }
    si (   _numerum_quaerere(imago, "PRAGMA fons.user_version", &versio)
        && versio > ZEPHYRUM)
    {
        sprintf(sql, "PRAGMA main.user_version = %ld", (longus)versio);
        (vacuum)scrinium_exsequi(imago, sql);
    }
    redde VERUM;
}

interior vacuum
_imaginem_delere (
    constans character* via)
{
    character comes[VIA_MAXIMA + VIII];

    (vacuum)filum_delere(via);
    sprintf(comes, "%s-wal", via);
    (vacuum)filum_delere(comes);
    sprintf(comes, "%s-shm", via);
    (vacuum)filum_delere(comes);
}

b32
arca_volumen_imaginem_scribere (
               Volumen* volumen,
    constans character* via_exitus,
                   s64* seq,
                   s64* massa_ordo)
{
    constans character* via_fontis;
               Piscina* p;
              Scrinium* imago;
             character  sql[II * VIA_MAXIMA + LXIV];
                   i32  n;
                   i32  k;
                   b32  bene             = FALSUM;
                   b32  in_transactione  = FALSUM;

    CAUSA[0] = '\0';
    si (!volumen || !via_exitus || !seq || !massa_ordo)
    {
        _causam_ponere("argumentum nullum", NIHIL);
        redde FALSUM;
    }
    via_fontis = volumen_via(volumen);
    si (   !via_fontis || strlen(via_fontis) >= VIA_MAXIMA
        || strlen(via_exitus) >= VIA_MAXIMA)
    {
        _causam_ponere("via nimia aut nulla", NIHIL);
        redde FALSUM;
    }
    si (filum_existit(via_exitus))
    {
        _causam_ponere("meta iam exsistit", NIHIL);
        redde FALSUM;
    }
    p = piscina_generare_dynamicum("arca_imago", LXIV * MXXIV);
    si (!p)
    {
        _causam_ponere("memoria deest", NIHIL);
        redde FALSUM;
    }
    imago = scrinium_aperire(p, via_exitus);
    si (!imago)
    {
        _causam_ponere("imago aperiri nequit", NIHIL);
        _imaginem_delere(via_exitus);
        piscina_destruere(p);
        redde FALSUM;
    }
    /* fons ut 'fons' annexus: definitiones eius in 'main' (imagine)
     * VERBATIM currunt, sine schemate praefixo */
    n = (i32)sprintf(sql, "ATTACH DATABASE '");
    per (k = ZEPHYRUM; via_fontis[k]; k++)
    {
        si (via_fontis[k] == '\'')
        {
            sql[n++] = '\'';
        }
        sql[n++] = via_fontis[k];
    }
    strcpy(sql + n, "' AS fons");
    si (   !scrinium_exsequi(imago, "PRAGMA foreign_keys = OFF")
        || !scrinium_exsequi(imago, sql))
    {
        _causam_ponere("fons annecti nequit", scrinium_error(imago));
    }
    alioquin si (!scrinium_incipere(imago))
    {
        _causam_ponere("transactio incipi nequit",
            scrinium_error(imago));
    }
    alioquin
    {
        in_transactione  = VERUM;
        bene             = _imaginem_implere(imago, seq, massa_ordo, p);
        si (bene)
        {
            bene             = scrinium_committere(imago);
            in_transactione  = !bene;
            si (!bene)
            {
                _causam_ponere("imago committi nequit",
                    scrinium_error(imago));
            }
        }
    }
    si (in_transactione)
    {
        (vacuum)scrinium_revolvere(imago);
    }
    (vacuum)scrinium_exsequi(imago, "DETACH DATABASE fons");
    scrinium_claudere(imago);
    piscina_destruere(p);
    si (!bene)
    {
        _imaginem_delere(via_exitus);
    }
    redde bene;
}
