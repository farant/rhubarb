/* ludus_exemplaria.c - vide ludus_exemplaria.h */

#include "ludus_exemplaria.h"
#include "fasti.h"
#include "filum.h"
#include "ludus_exemplaria_index.h"
#include "ludus_servatus_interna.h"
#include "xar.h"
#include <stdio.h>
#include <string.h>

#define CAPACITAS        LUDUS_SERVATUS_VIAE_CAPACITAS
#define LAESAE_MAXIMAE   9999u
#define PRIUS_MAXIMA     M      /* exemplaria tempore eodem */


/* ==================================================
 * Octeti
 * ================================================== */

/* plagula tota; vacua licet. FALSUM: non est aut legi non potest */
interior b32
_legere (
    constans character* via,
               Piscina* piscina,
                chorda* octeti)
{
    FilumStatus status;

    octeti->datum    = NIHIL;
    octeti->mensura  = ZEPHYRUM;
    si (!filum_status(via, &status) || !status.est_filum)
    {
        redde FALSUM;
    }
    si (status.mensura == ZEPHYRUM)
    {
        redde VERUM;
    }
    *octeti = filum_legere_totum(via, piscina);
    redde (memoriae_index)octeti->mensura == status.mensura;
}

interior b32
_pares (
    chorda a,
    chorda b)
{
    redde a.mensura == b.mensura && (a.mensura == ZEPHYRUM
        || memcmp(a.datum, b.datum, a.mensura) == ZEPHYRUM);
}

interior b32
_abesse (
    constans character* via)
{
    redde !filum_existit(via) || filum_delere(via);
}

/* in @meta quae abesse debet, usque ad discum, et relecta. Fracta:
 * nihil relinquit */
interior b32
_scribere (
    constans character* meta,
                chorda  octeti,
               Piscina* piscina)
{
    chorda relecti;

    si (   _abesse(meta) && filum_appendere_firmiter(meta, octeti)
        && _legere(meta, piscina, &relecti) && _pares(octeti, relecti))
    {
        redde VERUM;
    }
    (vacuum)_abesse(meta);
    redde FALSUM;
}

interior vacuum
_viam_addere (
              character  exitus[CAPACITAS],
    constans character* via,
    constans character* finis)
{
    sprintf(exitus, "%.*s%s", (integer)LUDUS_SERVATUS_VIA_MAXIMA, via,
        finis);
}

/* plagula temporaria et comites eius */
interior b32
_temporariam_delere (
    constans character* via,
    constans character* finis)
{
    hic_manens constans character* constans COMITES[] = {
        "", "-wal", "-shm", ".sera"
    };
    character basis[CAPACITAS];
    character plena[CAPACITAS + XVI];
          b32 bene = VERUM;
          i32 k;

    _viam_addere(basis, via, finis);
    per (k = ZEPHYRUM; k < (i32)(magnitudo(COMITES)
        / magnitudo(COMITES[ZEPHYRUM])); k++)
    {
        sprintf(plena, "%s%s", basis, COMITES[k]);
        bene = _abesse(plena) && bene;
    }
    redde bene;
}


/* ==================================================
 * Condere
 * ================================================== */

/* dies in quo homo lusit, loco suo */
interior s64
_dies (
    s64 tempus)
{
    Dies d = fasti_ex_unix_localis(tempus / 1000).dies;

    redde (s64)d.annus * 10000 + (s64)d.mensis * C + (s64)d.dies;
}

/* quae manere non debent delere; @novum semper manet */
interior vacuum
_vetera_delere (
    constans character* via,
    constans character* novum,
               Piscina* piscina)
{
    Xar* x      = ludus_exemplaria_enumerare(via, "tuta", piscina);
    i32  dies   = ZEPHYRUM;
    s64  prior  = ZEPHYRUM;
    i32  k;

    per (k = ZEPHYRUM; x && k < xar_numerus(x); k++)
    {
        constans LudusExemplarIntroitus* e = (constans
            LudusExemplarIntroitus*)xar_obtinere(x, k);
        s64 d        = _dies(e->numerus);
        b32 ultimum  = k > ZEPHYRUM && d != prior;

        /* primum cuiusque diei ordine hoc est ultimum eius */
        prior = d;
        si (ultimum)
        {
            dies++;
        }
        si (   k < LUDUS_EXEMPLARIA_NOVISSIMA
            || (ultimum && dies <= LUDUS_EXEMPLARIA_DIES)
            || strcmp(e->via, novum) == ZEPHYRUM)
        {
            perge;
        }
        (vacuum)filum_delere(e->via);
    }
}

/* servatum probatum sub sera */
interior LudusExemplarConditio
_condere (
    constans character* via,
                   s64  tempus,
               Piscina* piscina)
{
     character  novum[CAPACITAS];
     character  meta[CAPACITAS];
     character  finis[XL];
        chorda  octeti;
        chorda  prior;
           Xar* x;
           i32  k;

    /* acta nondum in plagula: sqlite ea claudens conferre debuit */
    _viam_addere(meta, via, "-wal");
    si (   filum_existit(meta) || !_legere(via, piscina, &octeti)
        || octeti.mensura == ZEPHYRUM)
    {
        redde LUDUS_EXEMPLAR_FRACTUM;
    }
    x = ludus_exemplaria_enumerare(via, "tuta", piscina);
    si (   x && xar_numerus(x) > ZEPHYRUM
        && _legere(((constans LudusExemplarIntroitus*)xar_obtinere(x,
            ZEPHYRUM))->via, piscina, &prior)
        && _pares(octeti, prior))
    {
        redde LUDUS_EXEMPLAR_IDEM;
    }
    per (k = ZEPHYRUM; k < PRIUS_MAXIMA; k++)
    {
        sprintf(finis, ".tuta-%s", chorda_ut_cstr(chorda_ex_s64(
            tempus + (s64)k, piscina), piscina));
        _viam_addere(meta, via, finis);
        si (!filum_existit(meta))
        {
            frange;
        }
        si (_legere(meta, piscina, &prior) && _pares(octeti, prior))
        {
            redde LUDUS_EXEMPLAR_IDEM;
        }
    }
    _viam_addere(novum, via, ".tuta-fit");
    si (   k == PRIUS_MAXIMA || !_scribere(novum, octeti, piscina)
        || !filum_movere(novum, meta))
    {
        (vacuum)_abesse(novum);
        redde LUDUS_EXEMPLAR_FRACTUM;
    }
    _vetera_delere(via, meta, piscina);
    redde LUDUS_EXEMPLAR_CONDITUM;
}

LudusExemplarConditio
ludus_exemplar_condere (
              constans character* via,
     constans LudusServatusForma* forma)
{
    LudusExemplarConditio  exitus  = LUDUS_EXEMPLAR_SUPERVACUUM;
     LudusServatusNotitia  notitia;
                FilumSera* sera;
                  Piscina* scheda;

    scheda = piscina_generare_dynamicum("ludus_exemplaria", LXIV * M);
    si (!scheda)
    {
        redde LUDUS_EXEMPLAR_FRACTUM;
    }
    sera = ludus_servatus_probare_sub_sera(via, forma, scheda,
        &notitia);
    si (   sera && notitia.status == LUDUS_SERVATUS_BONUS
        && notitia.index.tempus > ZEPHYRUM)
    {
        exitus = _condere(via, notitia.index.tempus, scheda);
    }
    filum_seram_liberare(sera);
    piscina_destruere(scheda);
    redde exitus;
}


/* ==================================================
 * Quaerere
 * ================================================== */

constans character*
ludus_exemplar_probandum_facere (
    constans character* via,
    constans character* exemplar,
               Piscina* piscina)
{
    character* meta = (character*)piscina_allocare(piscina, CAPACITAS);
       chorda  octeti;

    si (!meta)
    {
        redde NIHIL;
    }
    _viam_addere(meta, via, ".probandum");
    redde _temporariam_delere(via, ".probandum")
        && _legere(exemplar, piscina, &octeti)
        && _scribere(meta, octeti, piscina) ? meta : NIHIL;
}

vacuum
ludus_exemplar_probandum_delere (
    constans character* via,
               Piscina* piscina)
{
    (vacuum)piscina;
    (vacuum)_temporariam_delere(via, ".probandum");
}

nomen structura {
              constans character* via;
     constans LudusServatusForma* forma;
                         Piscina* scheda;
    /* optimum adhuc */
              constans character* optimum;
            LudusServatusNotitia  notitia;
                             b32  impeditum;
} Quaestio;

/* VERUM: @e totum legitur et novissimum adhuc est */
interior b32
_probare (
                            Quaestio* q,
     constans LudusExemplarIntroitus* e)
{
    LudusServatusNotitia  n;
                  chorda  octeti;
      constans character* copia;

    si (   !_legere(e->via, q->scheda, &octeti)
        || octeti.mensura == ZEPHYRUM)
    {
        redde FALSUM;
    }
    copia = ludus_exemplar_probandum_facere(q->via, e->via, q->scheda);
    si (!copia)
    {
        q->impeditum = VERUM;
        redde FALSUM;
    }
    n = ludus_servatus_inspicere(copia, q->forma, q->scheda);
    ludus_exemplar_probandum_delere(q->via, q->scheda);
    si (   n.status       != LUDUS_SERVATUS_BONUS
        || n.index.tempus == ZEPHYRUM
        || (q->optimum && n.index.tempus <= q->notitia.index.tempus))
    {
        redde FALSUM;
    }
    q->optimum = e->via;
    q->notitia = n;
    redde VERUM;
}

LudusExemplarInventio
ludus_exemplar_quaerere (
              constans character* via,
     constans LudusServatusForma* forma,
                         Piscina* piscina,
                   LudusExemplar* exemplar)
{
                Quaestio  q;
    LudusServatusNotitia  notitia;
               FilumSera* sera;
                     Xar* x;
                     i32  k;

    memset(exemplar, ZEPHYRUM, magnitudo(*exemplar));
    memset(&q, ZEPHYRUM, magnitudo(q));
    q.via    = via;
    q.forma  = forma;
    q.scheda  = piscina_generare_dynamicum("ludus_exemplaria",
        LXIV * M);
    si (!q.scheda)
    {
        redde LUDUS_EXEMPLAR_IMPEDITUM;
    }
    sera = ludus_servatus_probare_sub_sera(via, forma, q.scheda,
        &notitia);
    si (sera && notitia.status == LUDUS_SERVATUS_LAESUS)
    {
        /* tempus in nomine est: primum sanum novissimum est */
        x = ludus_exemplaria_enumerare(via, "tuta", q.scheda);
        per (k = ZEPHYRUM; x && k < xar_numerus(x); k++)
        {
            si (_probare(&q, (constans LudusExemplarIntroitus*)
                xar_obtinere(x, k)))
            {
                frange;
            }
        }
        x = ludus_exemplaria_enumerare(via, "ante", q.scheda);
        per (k = ZEPHYRUM; x && k < xar_numerus(x); k++)
        {
            (vacuum)_probare(&q, (constans LudusExemplarIntroitus*)
                xar_obtinere(x, k));
        }
    }
    filum_seram_liberare(sera);
    si (q.optimum)
    {
        exemplar->via = chorda_ut_cstr(chorda_ex_literis(q.optimum,
            piscina), piscina);
        exemplar->summa   = chorda_transcribere(q.notitia.index.summa,
            piscina);
        exemplar->tempus  = q.notitia.index.tempus;
    }
    piscina_destruere(q.scheda);
    redde exemplar->via ? LUDUS_EXEMPLAR_INVENTUM : q.impeditum
        ? LUDUS_EXEMPLAR_IMPEDITUM : LUDUS_EXEMPLAR_NULLUM;
}

vacuum
ludus_exemplar_tempus_scribere (
          s64  tempus,
    character* textus)
{
    hic_manens constans character* constans MENSES[] = {
        "Jan", "Feb", "Mar", "Apr", "May", "Jun",
        "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"
    };
    DiesHora d = fasti_ex_unix_localis(tempus / 1000);

    sprintf(textus, "%s %d, %d at %02d:%02d",
        MENSES[(d.dies.mensis + XI) % XII], (integer)d.dies.dies,
        (integer)d.dies.annus, (integer)d.hora.hora,
        (integer)d.hora.minutum);
}


/* ==================================================
 * Restituere
 * ================================================== */

/* plagula aut abest, ut @fons, aut eosdem octetos habet */
interior b32
_eadem (
    constans character* fons,
    constans character* meta,
               Piscina* piscina)
{
    chorda a;
    chorda b;

    si (!filum_existit(fons))
    {
        redde !filum_existit(meta);
    }
    redde _legere(fons, piscina, &a) && _legere(meta, piscina, &b)
        && _pares(a, b);
}

/* @fons (si est) in @meta, per nomen temporarium */
interior b32
_transcribere (
    constans character* via,
    constans character* fons,
    constans character* meta,
               Piscina* piscina)
{
    character interim[CAPACITAS];
       chorda octeti;

    si (!filum_existit(fons))
    {
        redde VERUM;
    }
    _viam_addere(interim, via, ".laesa-fit");
    redde _legere(fons, piscina, &octeti)
        && _scribere(interim, octeti, piscina)
        && filum_movere(interim, meta);
}

/* plagulam laesam cum actis suis ("-wal") transcribere. Si reditus
 * prior interruptus est, exemplar laesae par iam adest et sufficit */
interior b32
_laesam_servare (
    constans character* via,
             character  meta[CAPACITAS],
               Piscina* piscina)
{
         Dies hodie = fasti_dies_hodie();
    character acta[CAPACITAS];
    character meta_actorum[CAPACITAS];
    character finis[LXIV];
          i32 n;

    _viam_addere(acta, via, "-wal");
    per (n = I; n < LAESAE_MAXIMAE; n++)
    {
        sprintf(finis, ".laesa-%04d%02d%02d-%u", (integer)hodie.annus,
            (integer)hodie.mensis, (integer)hodie.dies, n);
        _viam_addere(meta, via, finis);
        (vacuum)strcat(finis, "-wal");
        _viam_addere(meta_actorum, via, finis);
        si (!filum_existit(meta) && !filum_existit(meta_actorum))
        {
            /* acta primum: plagula sola numquam pro tota habeatur */
            redde _transcribere(via, acta, meta_actorum, piscina)
                && _transcribere(via, via, meta, piscina)
                && _eadem(acta, meta_actorum, piscina)
                && _eadem(via, meta, piscina);
        }
        si (   _eadem(acta, meta_actorum, piscina)
            && _eadem(via, meta, piscina))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior LudusRestitutio
_restituere (
              constans character* via,
              constans character* exemplar,
     constans LudusServatusForma* forma,
                         Piscina* piscina,
                       character  laesa[CAPACITAS])
{
    character novum[CAPACITAS];
    character acta[CAPACITAS];
       chorda octeti;

    _viam_addere(novum, via, ".reddendum");
    _viam_addere(acta, via, "-wal");
    si (   !_temporariam_delere(via, ".reddendum")
        || !_legere(exemplar, piscina, &octeti)
        || !_scribere(novum, octeti, piscina))
    {
        redde LUDUS_RESTITUTIO_FRACTA;
    }
    /* copia ipsa probatur, non exemplar: haec servatum fiet */
    si (   ludus_servatus_inspicere(novum, forma, piscina).status
        != LUDUS_SERVATUS_BONUS
        || !_laesam_servare(via, laesa, piscina))
    {
        (vacuum)_temporariam_delere(via, ".reddendum");
        redde LUDUS_RESTITUTIO_FRACTA;
    }
    /* acta laesa copiae novae numquam iungantur: prius abeunt */
    si (!_abesse(acta) || !filum_movere(novum, via))
    {
        (vacuum)_temporariam_delere(via, ".reddendum");
        redde LUDUS_RESTITUTIO_FRACTA;
    }
    (vacuum)_temporariam_delere(via, ".reddendum");
    _viam_addere(acta, via, "-shm");
    (vacuum)_abesse(acta);
    redde LUDUS_RESTITUTUS;
}

LudusRestitutio
ludus_exemplar_restituere (
              constans character* via,
              constans character* exemplar,
     constans LudusServatusForma* forma,
                         Piscina* piscina,
                          chorda* laesa)
{
         LudusRestitutio  exitus = LUDUS_RESTITUTIO_VETITA;
    LudusServatusNotitia  notitia;
               FilumSera* sera;
                 Piscina* scheda;
               character  meta[CAPACITAS];

    si (laesa)
    {
        laesa->datum    = NIHIL;
        laesa->mensura  = ZEPHYRUM;
    }
    scheda = piscina_generare_dynamicum("ludus_exemplaria", LXIV * M);
    si (!scheda)
    {
        redde LUDUS_RESTITUTIO_FRACTA;
    }
    sera = ludus_servatus_probare_sub_sera(via, forma, scheda,
        &notitia);
    si (sera && notitia.status == LUDUS_SERVATUS_LAESUS)
    {
        exitus = _restituere(via, exemplar, forma, scheda, meta);
    }
    filum_seram_liberare(sera);
    si (exitus == LUDUS_RESTITUTUS && laesa)
    {
        *laesa = chorda_ex_literis(meta, piscina);
    }
    piscina_destruere(scheda);
    redde exitus;
}
