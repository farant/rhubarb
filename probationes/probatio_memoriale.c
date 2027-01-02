/* probatio_memoriale.c - memoriale cursus: lineae, mutationes solae,
 * exemplar servati, signa, messes opificum, finis octetorum, cursus
 * veteres, sumptus gradus unius
 */
#include "latina.h"
#include "piscina.h"
#include "credo.h"
#include "memoriale.h"
#include "iter_directoria.h"
#include "fenestra_tempus.h"
#include "filum.h"
#include <stdio.h>
#include <string.h>

#define SEDES "build/probatio_memoriale"

interior Memoriale*
_creare (
    Piscina* piscina,
        i32  servanda,
        i32  octeti_omnium,
        i32  octeti_cursus)
{
    MemorialisOptiones o;

    memset(&o, ZEPHYRUM, magnitudo(o));
    o.ludus          = "Proba/Tio";
    o.directorium    = SEDES;
    o.servanda       = servanda;
    o.octeti_omnium  = octeti_omnium;
    o.octeti_cursus  = octeti_cursus;
    redde memoriale_creare(&o, piscina);
}

interior chorda
_legere (
    constans character* via,
    constans character* titulus,
               Piscina* piscina)
{
    character tota[MEMORIALIS_VIA + XXXII];

    sprintf(tota, "%s/%s", via, titulus);
    redde filum_legere_totum(tota, piscina);
}

interior i32
_quoties (
                chorda  textus,
    constans character* acus)
{
    i32 n        = (i32)strlen(acus);
    i32 numerus  = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k + n <= textus.mensura; k++)
    {
        si (memcmp(textus.datum + k, acus, (memoriae_index)n)
            == ZEPHYRUM)
        {
            numerus++;
        }
    }
    redde numerus;
}

interior i32
_cursus_numerare (
    Piscina* piscina)
{
     DirectoriumIterator* iterator = directorium_iterator_aperire(SEDES,
         piscina);
    DirectoriumIntroitus* introitus;
                     i32  numerus = ZEPHYRUM;

    dum (   iterator
         && (introitus = directorium_iterator_proximum(iterator)))
    {
        si (introitus->genus == INTROITUS_DIRECTORIUM)
        {
            numerus++;
        }
    }
    si (iterator)
    {
        directorium_iterator_claudere(iterator);
    }
    redde numerus;
}

interior vacuum*
_duplicare (
               constans vacuum* ingressus,
                       Piscina* piscina,
    constans OpificisContextus* contextus)
{
    i32* exitus = (i32*)piscina_allocare(piscina, magnitudo(i32));

    (vacuum)contextus;
    si (exitus)
    {
        *exitus = *(constans i32*)ingressus * II;
    }
    redde exitus;
}

interior vacuum
_sectio_lineae (
    CredoContextus* c)
{
             Piscina* piscina = piscina_generare_dynamicum("lineae",
                 MXXIV * MXXIV);
           Memoriale* m;
             Eventus  e;
    ModeramenNotitia  n;
                 s32  locus[III];
           character  via[MEMORIALIS_VIA];
              chorda  acta;
                 i32  k;

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    (vacuum)filum_arborem_delere(SEDES);
    m = _creare(piscina, ZEPHYRUM, ZEPHYRUM, ZEPHYRUM);
    CREDO_NECESSE (m != NIHIL);

    CREDO_GRADUS("ante initium nihil scribitur");
    memoriale_gradus(m, XVI);
    CREDO_FALSUM (memoriale_currit(m));
    CREDO_AEQUALIS_I32 (memoriale_gradus_numerus(m), ZEPHYRUM);

    CREDO_GRADUS("cursus cum servato");
    CREDO_VERUM (filum_scribere_literis(SEDES "/ante.volumen",
        "status"));
    CREDO_NECESSE (memoriale_incipere(m, SEDES "/ante.volumen"));
    strcpy(via, memoriale_via(m));
    memset(&e, ZEPHYRUM, magnitudo(e));
    e.genus                = EVENTUS_CLAVIS_DEPRESSUS;
    e.tempus               = 1234;
    e.datum.clavis.clavis  = (clavis_t)'w';
    memset(&n, ZEPHYRUM, magnitudo(n));
    n.genus                  = MODERAMEN_NOTITIA_MUTATA;
    n.tempus_ms              = 77;
    n.lectio.bullae          = V;
    n.lectio.sinister_x      = -32768;
    n.lectio.trahens_dexter  = CCLV;
    locus[ZEPHYRUM]          = -CL;
    locus[I]                 = ZEPHYRUM;
    locus[II]                = 2147483647;
    memoriale_eventum(m, &e);
    per (k = ZEPHYRUM; k < C; k++)
    {
        memoriale_gradus(m, XVI);
        memoriale_quadrum(m, k + D);
        si (k == ZEPHYRUM)
        {
            memoriale_moderamen(m, &n);
            memoriale_momentum(m, "saluit", -III);
            memoriale_friationem(m, "summa 0A");
        }
        memoriale_rem(m, "tempus anni", "ver");
        memoriale_rem_numeri(m, "dies", k < L ? -I : (s64)II);
        memoriale_spatium(m, "in aere", k >= XX && k < XXX);
        memoriale_mensuras(m, "via", locus, III);
        memoriale_curare(m);
    }
    memoriale_finire(m);
    CREDO_FALSUM (memoriale_currit(m));
    acta = _legere(via, "acta.txt", piscina);
    CREDO_AEQUALIS_I32 (_quoties(acta, "memoriale 1 _roba__io "), I);
    CREDO_AEQUALIS_I32 (_quoties(acta, "\ng 16\n"), C);
    CREDO_AEQUALIS_I32 (_quoties(acta, "\ne 6 1234 119 0 0 0 0 0\n"),
        I);
    CREDO_AEQUALIS_I32 (_quoties(acta,
        "\nm 0 3 77 5 -32768 0 0 0 0 255\n"), I);
    CREDO_AEQUALIS_I32 (_quoties(acta, " -150 0 2147483647\n"), C);
    CREDO_AEQUALIS_I32 (_quoties(acta, "\nf summa 0A\n"), I);
    CREDO_AEQUALIS_I32 (_quoties(acta, "\nfinis 100 1600\n"), I);
    CREDO_AEQUALIS_I32 (_quoties(acta, "\na "), ZEPHYRUM);

    CREDO_GRADUS("mutatio sola scribitur");
    CREDO_AEQUALIS_I32 (_quoties(acta, "\nc tempus_anni ver\n"), I);
    CREDO_AEQUALIS_I32 (_quoties(acta, "\nc dies "), II);
    CREDO_AEQUALIS_I32 (_quoties(acta, "\nc dies -1\n"), I);
    CREDO_AEQUALIS_I32 (_quoties(acta, "\ns "), II);
    CREDO_AEQUALIS_I32 (_quoties(acta, " in aere\n"), I);

    CREDO_GRADUS("semel per secundam");
    CREDO_AEQUALIS_I32 (_quoties(acta, "\nq "), II);
    CREDO_AEQUALIS_I32 (_quoties(acta, "\nq 1 500 16\n"), I);

    CREDO_GRADUS("exemplar servati");
    CREDO_AEQUALIS_I32 (_quoties(_legere(via, "servatum.volumen",
        piscina), "status"), I);
    CREDO_AEQUALIS_I32 (_quoties(acta,
        "\nc servatum servatum.volumen\n"), I);

    CREDO_GRADUS("servatum nullum; NIHIL toleratur");
    CREDO_VERUM (memoriale_incipere(m, SEDES "/numquam"));
    strcpy(via, memoriale_via(m));
    memoriale_destruere(m);
    CREDO_AEQUALIS_I32 (_quoties(_legere(via, "acta.txt", piscina),
        "\nc servatum nullum\n"), I);
    memoriale_gradus(NIHIL, I);
    memoriale_signum(NIHIL, "x");
    memoriale_curare(NIHIL);
    memoriale_destruere(NIHIL);
    CREDO_FALSUM (memoriale_incipere(NIHIL, NIHIL));
    piscina_destruere(piscina);
}

interior vacuum
_sectio_messium (
    CredoContextus* c)
{
            Piscina* piscina = piscina_generare_dynamicum("messes",
                MXXIV * MXXIV);
           Memoriale* m;
            Opifices* o;
     OpificisTessera  tesserae[III];
           character  via[MEMORIALIS_VIA];
              chorda  acta;
                 i32  k;

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    m = _creare(piscina, ZEPHYRUM, ZEPHYRUM, ZEPHYRUM);
    o = opifices_creare(II, piscina);
    CREDO_NECESSE (m != NIHIL && o != NIHIL);
    CREDO_NECESSE (memoriale_incipere(m, NIHIL));
    strcpy(via, memoriale_via(m));
    opifices_opus_nominare(o, _duplicare, "solum struere");
    per (k = ZEPHYRUM; k < III; k++)
    {
        tesserae[k] = opifices_mittere(o, _duplicare, &k, magnitudo(k),
            MXXIV);
    }
    CREDO_GRADUS("ordo messis, non missionis, cum ordinali missionis");
    per (k = III; k > ZEPHYRUM; k--)
    {
         vacuum* exitus;
        Piscina* p;

        CREDO_VERUM (opifices_exspectare(o, tesserae[k - I],
            ZEPHYRUM));
        memoriale_gradus(m, k);
        CREDO_VERUM (opifices_metere(o, tesserae[k - I], &exitus, &p));
        piscina_destruere(p);
        memoriale_messes(m, o, "terra");
    }
    opifices_destruere(o);
    memoriale_destruere(m);
    acta = _legere(via, "acta.txt", piscina);
    CREDO_AEQUALIS_I32 (_quoties(acta, "t 0 terra: solum struere\n"),
        I);
    CREDO_AEQUALIS_I32 (_quoties(acta,
        "\no 0 3\ng 2\no 0 2\ng 1\no 0 1\n"), I);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_signorum (
    CredoContextus* c)
{
      Piscina* piscina = piscina_generare_dynamicum("signa",
          MXXIV * MXXIV);
    Memoriale* m;
    character  signati_via[MEMORIALIS_VIA];
          i32  k;

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    (vacuum)filum_arborem_delere(SEDES);
    m = _creare(piscina, III, ZEPHYRUM, ZEPHYRUM);
    CREDO_NECESSE (m != NIHIL);
    CREDO_GRADUS("signum in acta et in signa");
    CREDO_NECESSE (memoriale_incipere(m, NIHIL));
    strcpy(signati_via, memoriale_via(m));
    memoriale_gradus(m, XX);
    memoriale_signum(m, "clavis\nF6");
    memoriale_finire(m);
    CREDO_AEQUALIS_I32 (_quoties(_legere(signati_via, "signa.txt",
        piscina), "b 1 20 clavis F6\n"), I);
    CREDO_AEQUALIS_I32 (_quoties(_legere(signati_via, "acta.txt",
        piscina), "\nb 1 20 clavis F6\n"), I);

    CREDO_GRADUS("aliena in directorio manent, non signati decidunt");
    CREDO_VERUM (filum_directorium_creare(SEDES "/memoriale-mea"));
    per (k = ZEPHYRUM; k < VI; k++)
    {
        CREDO_VERUM (memoriale_incipere(m, NIHIL));
    }
    CREDO_AEQUALIS_I32 (_cursus_numerare(piscina), III + II);
    CREDO_VERUM (filum_directorium_existit(signati_via));
    CREDO_VERUM (filum_directorium_existit(SEDES "/memoriale-mea"));
    memoriale_destruere(m);

    CREDO_GRADUS("finis octetorum omnium");
    m = _creare(piscina, C, I, ZEPHYRUM);
    CREDO_NECESSE (m != NIHIL);
    CREDO_VERUM (memoriale_incipere(m, NIHIL));
    CREDO_AEQUALIS_I32 (_cursus_numerare(piscina), I + II);
    memoriale_destruere(m);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_finium (
    CredoContextus* c)
{
             Piscina* piscina = piscina_generare_dynamicum("fines",
                 MXXIV * MXXIV);
           Memoriale* m;
    MemorialisNumeri  numeri;
           character  via[MEMORIALIS_VIA];
              chorda  acta;
                 i32  k;

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    m = _creare(piscina, ZEPHYRUM, ZEPHYRUM, M);
    CREDO_NECESSE (m != NIHIL);
    CREDO_NECESSE (memoriale_incipere(m, NIHIL));
    strcpy(via, memoriale_via(m));
    CREDO_GRADUS("plena: acta desinunt, signum tamen servat");
    per (k = ZEPHYRUM; k < M; k++)
    {
        memoriale_gradus(m, XVI);
        memoriale_curare(m);
    }
    memoriale_signum(m, "sero");
    memoriale_numeri(m, &numeri);
    CREDO_VERUM (numeri.plenum);
    CREDO_VERUM (numeri.octeti <= M);
    memoriale_finire(m);
    acta = _legere(via, "acta.txt", piscina);
    CREDO_AEQUALIS_I32 (_quoties(acta, "\nfinis 1000 16000\n"), I);
    CREDO_AEQUALIS_I32 (_quoties(_legere(via, "signa.txt", piscina),
        " sero\n"), I);
    memoriale_destruere(m);

    CREDO_GRADUS("discus numquam vocatur: lineae numerantur");
    m = _creare(piscina, ZEPHYRUM, ZEPHYRUM, ZEPHYRUM);
    CREDO_NECESSE (m != NIHIL);
    CREDO_NECESSE (memoriale_incipere(m, NIHIL));
    strcpy(via, memoriale_via(m));
    per (k = ZEPHYRUM; k < 300000; k++)
    {
        memoriale_gradus(m, XVI);
    }
    memoriale_numeri(m, &numeri);
    CREDO_VERUM (numeri.amissae > ZEPHYRUM);
    fac
    {
        memoriale_curare(m);
        memoriale_numeri(m, &numeri);
        k = numeri.lineae;
        memoriale_gradus(m, XVI);
        memoriale_numeri(m, &numeri);
    } dum (numeri.lineae == k);
    memoriale_destruere(m);
    acta = _legere(via, "acta.txt", piscina);
    CREDO_AEQUALIS_I32 (_quoties(acta, "\na "), I);
    CREDO_AEQUALIS_I32 (_quoties(acta, "\nfinis "), I);
    piscina_destruere(piscina);
}

/* numerus imprimitur; limes laxus est, ne machina onerata frangat */
interior vacuum
_sectio_sumptus (
    CredoContextus* c)
{
      Piscina* piscina = piscina_generare_dynamicum("sumptus",
          MXXIV * MXXIV);
    Memoriale* m;
          s32  valores[XII];
          f64  us;
          i64  initium;
          i32  k;

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    memset(valores, ZEPHYRUM, magnitudo(valores));
    m = _creare(piscina, ZEPHYRUM, ZEPHYRUM, ZEPHYRUM);
    CREDO_NECESSE (m != NIHIL);
    CREDO_NECESSE (memoriale_incipere(m, NIHIL));
    initium = fenestra_tempus_obtinere_pulsus();
    per (k = ZEPHYRUM; k < XX * M; k++)
    {
        memoriale_gradus(m, VIII);
        memoriale_quadrum(m, k);
        valores[k % XII] = (s32)k;
        memoriale_mensuras(m, "via", valores, XII);
        memoriale_spatium(m, "in aere", (k / C) % II);
        memoriale_rem(m, "scaena", "terra");
        memoriale_curare(m);
    }
    us = (f64)(fenestra_tempus_obtinere_pulsus() - initium) * 1e6
        / fenestra_tempus_obtinere_frequentiam() / (f64)(XX * M);
    memoriale_destruere(m);
    imprimere("memoriale: gradus unus %.2f us\n", us);
    CREDO_VERUM (us < 200.0);
    (vacuum)filum_arborem_delere(SEDES);
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "lineae", _sectio_lineae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "messes", _sectio_messium, NIHIL, NIHIL, NIHIL, NIHIL },
    { "signa", _sectio_signorum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fines", _sectio_finium, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sumptus", _sectio_sumptus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("memoriale", SECTIONES);
}
