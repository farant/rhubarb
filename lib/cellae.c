/* cellae.c - Cellae activationis combinatae super catalogum exactum
 *
 * Catalogus: clausura BFS ordine D82/D84 (vide cellae.h). Duplicata per
 * tabulam dispersam: clavis = textus repraesentantis {q, -q} (pars
 * prima non nulla positiva), textus anuli canonicus (probatur).
 * Candidatum refutatum (iam adest) piscinam ad notam reficit.
 * Vide lib/cellae.worklog.md.
 */
#include "cellae.h"
#include "tabula_dispersa.h"
#include "extensio.h"
#include "radices.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

structura Catalogus {
    constans Anulus* anulus;
          Quaternio* elementa;
                i32* profunditates;
                s32* torsiones;
                i32  numerus;
                i32  capacitas;
                i32  gradus;
                b32  truncatus;
};


/* ==================================================
 * Auxilia
 * ================================================== */

/* -q */
interior b32
_negatum (
     Quaternio  q,
       Piscina* piscina,
     Quaternio* exitus)
{
    Quaternio nullum;

    si (!quaternio_nullum(quaternio_anulus(q), piscina, &nullum))
    {
        redde FALSUM;
    }
    redde quaternio_subtrahe(nullum, q, piscina, exitus);
}

/* clavis rotationis: textus q aut -q, pars prima non nulla positiva */
interior b32
_clavis (
     Quaternio  q,
       Piscina* piscina,
        chorda* exitus)
{
     constans Anulus* anulus = quaternio_anulus(q);
                 i32  k;

    per (k = ZEPHYRUM; k < IV; k++)
    {
        constans vacuum* pars = quaternio_pars(q, k);

        si (!anulus->est_nullum(anulus, pars))
        {
            s32 signum = ZEPHYRUM;

            si (!anulus->signum(anulus, pars, piscina, &signum))
            {
                redde FALSUM;
            }
            si (signum < ZEPHYRUM && !_negatum(q, piscina, &q))
            {
                redde FALSUM;
            }
            frange;
        }
    }
    *exitus = quaternio_ad_chordam(q, piscina);
    redde VERUM;
}

/* orientatio summae ad repraesentantem {s, -s} (pars prima non nulla
 * positiva, ut _clavis): +1 aut -1; summa nulla +1 */
interior b32
_orientatio (
     Quaternio  s,
       Piscina* piscina,
           s32* exitus)
{
     constans Anulus* anulus = quaternio_anulus(s);
                 i32  k;

    *exitus = I;
    per (k = ZEPHYRUM; k < IV; k++)
    {
        constans vacuum* pars = quaternio_pars(s, k);

        si (!anulus->est_nullum(anulus, pars))
        {
            s32 signum = ZEPHYRUM;

            si (!anulus->signum(anulus, pars, piscina, &signum))
            {
                redde FALSUM;
            }
            *exitus = signum < ZEPHYRUM ? -(s32)I : (s32)I;
            redde VERUM;
        }
    }
    redde VERUM;
}

/* locus pro elemento novo; FALSUM si limes (truncatus notatur ab
 * vocante) */
interior b32
_capacitas (
    Catalogus* c,
          i32  limes,
      Piscina* piscina)
{
    si (limes > ZEPHYRUM && c->numerus >= limes)
    {
        redde FALSUM;
    }
    si (c->numerus >= c->capacitas)
    {
              i32  nova = c->capacitas * II;
        Quaternio* e = (Quaternio*)piscina_allocare(piscina,
            (memoriae_index)nova * magnitudo(Quaternio));
        i32* p = (i32*)piscina_allocare(piscina,
            (memoriae_index)nova * magnitudo(i32));
        s32* t = (s32*)piscina_allocare(piscina,
            (memoriae_index)nova * magnitudo(s32));
        i32 k;

        per (k = ZEPHYRUM; k < c->numerus; k++)
        {
            e[k] = c->elementa[k];
            p[k] = c->profunditates[k];
            t[k] = c->torsiones[k];
        }
        c->elementa       = e;
        c->profunditates  = p;
        c->torsiones      = t;
        c->capacitas      = nova;
    }
    redde VERUM;
}

/* q addere si nondum adest; *additum: VERUM si additum. Refutatum
 * (adest) piscinam ad notam reficit. */
interior b32
_addere (
          Catalogus* c,
     TabulaDispersa* tabula,
          Quaternio  q,
                i32  profunditas,
                s32  torsio,
                i32  limes,
            Piscina* piscina,
     PiscinaNotatio  nota)
{
    chorda clavis;

    si (!_clavis(q, piscina, &clavis))
    {
        redde FALSUM;
    }
    si (tabula_dispersa_continet(tabula, clavis))
    {
        piscina_reficere(piscina, nota);
        redde VERUM;
    }
    si (!_capacitas(c, limes, piscina))
    {
        c->truncatus = VERUM;
        piscina_reficere(piscina, nota);
        redde VERUM;
    }
    si (!tabula_dispersa_inserere(tabula, clavis, NIHIL))
    {
        redde FALSUM;
    }
    c->elementa[c->numerus]       = q;
    c->profunditates[c->numerus]  = profunditas;
    c->torsiones[c->numerus]      = torsio;
    c->numerus++;
    redde VERUM;
}


/* ==================================================
 * Clausura
 * ================================================== */

b32
catalogus_clausura (
    constans Quaternio*  generatores,
          constans s32*  torsiones,
                   i32   numerus,
                   i32   limes,
                   i32   gradus_maximi,
               Piscina*  piscina,
             Catalogus** exitus)
{
     constans Anulus* anulus;
           Catalogus* c;
      TabulaDispersa* tabula;
           Quaternio  unum;
                 i32  g;
                 i32  r;
                 i32  prior;

    si (   numerus   == ZEPHYRUM || generatores == NIHIL
        || torsiones == NIHIL)
    {
        redde FALSUM;
    }
    anulus = quaternio_anulus(generatores[ZEPHYRUM]);
    si (anulus == NIHIL || anulus->signum == NIHIL)
    {
        redde FALSUM;
    }
    per (g = I; g < numerus; g++)
    {
        si (quaternio_anulus(generatores[g]) != anulus)
        {
            redde FALSUM;
        }
    }
    c = (Catalogus*)piscina_allocare(piscina, magnitudo(Catalogus));
    tabula = tabula_dispersa_creare_chorda(piscina, (i32)MMXLVIII);
    si (   c == NIHIL || tabula == NIHIL
        || !quaternio_unum(anulus, piscina,
        &unum))
    {
        redde FALSUM;
    }
    c->anulus     = anulus;
    c->numerus    = ZEPHYRUM;
    c->capacitas  = (i32)LXIV;
    c->gradus     = ZEPHYRUM;
    c->truncatus  = FALSUM;
    c->elementa       = (Quaternio*)piscina_allocare(piscina,
        (memoriae_index)c->capacitas * magnitudo(Quaternio));
    c->profunditates  = (i32*)piscina_allocare(piscina,
        (memoriae_index)c->capacitas * magnitudo(i32));
    c->torsiones      = (s32*)piscina_allocare(piscina,
        (memoriae_index)c->capacitas * magnitudo(s32));
    /* gradus 0: 1, deinde generatores */
    si (!_addere(c, tabula, unum, ZEPHYRUM, ZEPHYRUM, limes, piscina,
        piscina_notare(piscina)))
    {
        redde FALSUM;
    }
    per (g = ZEPHYRUM; g < numerus; g++)
    {
        si (!_addere(c, tabula, generatores[g], ZEPHYRUM, torsiones[g],
            limes, piscina, piscina_notare(piscina)))
        {
            redde FALSUM;
        }
    }
    c->gradus  = I;
    r          = I;
    fac
    {
        i32 i;

        prior = c->numerus;
        per (i = ZEPHYRUM; i < prior; i++)
        {
            per (g = ZEPHYRUM; g < numerus; g++)
            {
                PiscinaNotatio nota = piscina_notare(piscina);
                     Quaternio productum;

                si (!quaternio_multiplica(c->elementa[i],
                    generatores[g],
                    piscina, &productum))
                {
                    redde FALSUM;
                }
                si (!_addere(c, tabula, productum, r, c->torsiones[i]
                    + torsiones[g], limes, piscina, nota))
                {
                    redde FALSUM;
                }
            }
        }
        si (c->numerus > prior)
        {
            c->gradus++;
        }
        r++;
    } dum (c->numerus > prior && (gradus_maximi == ZEPHYRUM
        || c->gradus < gradus_maximi));
    *exitus = c;
    redde VERUM;
}


/* ==================================================
 * Lectio
 * ================================================== */

i32
catalogus_numerus (
    constans Catalogus* catalogus)
{
    redde catalogus->numerus;
}

Quaternio
catalogus_elementum (
    constans Catalogus* catalogus,
                   i32  i)
{
    Quaternio nullus;

    si (i < catalogus->numerus)
    {
        redde catalogus->elementa[i];
    }
    nullus.anulus = NIHIL;
    nullus.partes = NIHIL;
    redde nullus;
}

i32
catalogus_profunditas (
    constans Catalogus* catalogus,
                   i32  i)
{
    redde i < catalogus->numerus ? catalogus->profunditates[i]
        : (i32)-1;
}

s32
catalogus_torsio (
    constans Catalogus* catalogus,
                   i32  i)
{
    redde i < catalogus->numerus ? catalogus->torsiones[i] : ZEPHYRUM;
}

b32
catalogus_nullum (
    constans Catalogus* catalogus,
                   i32  i)
{
    si (i >= catalogus->numerus)
    {
        redde FALSUM;
    }
    redde catalogus->anulus->est_nullum(catalogus->anulus,
        quaternio_pars(catalogus->elementa[i], ZEPHYRUM));
}

b32
catalogus_truncatus (
    constans Catalogus* catalogus)
{
    redde catalogus->truncatus;
}

i32
catalogus_gradus (
    constans Catalogus* catalogus)
{
    redde catalogus->gradus;
}

b32
catalogus_pars (
    constans Catalogus*  catalogus,
          constans i32*  indices,
                   i32   numerus,
               Piscina*  piscina,
             Catalogus** exitus)
{
     Catalogus* c;
            i8* visus;
           i32  k;

    si (numerus == ZEPHYRUM)
    {
        redde FALSUM;
    }
    visus = (i8*)piscina_allocare(piscina,
        (memoriae_index)catalogus->numerus);
    per (k = ZEPHYRUM; k < catalogus->numerus; k++)
    {
        visus[k] = ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (indices[k] >= catalogus->numerus || visus[indices[k]])
        {
            redde FALSUM;
        }
        visus[indices[k]] = I;
    }
    c = (Catalogus*)piscina_allocare(piscina, magnitudo(Catalogus));
    c->anulus = catalogus->anulus;
    c->numerus = numerus;
    c->capacitas = numerus;
    c->gradus = catalogus->gradus;
    c->truncatus = catalogus->truncatus;
    c->elementa       = (Quaternio*)piscina_allocare(piscina,
        (memoriae_index)numerus * magnitudo(Quaternio));
    c->profunditates  = (i32*)piscina_allocare(piscina,
        (memoriae_index)numerus * magnitudo(i32));
    c->torsiones      = (s32*)piscina_allocare(piscina,
        (memoriae_index)numerus * magnitudo(s32));
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        c->elementa[k]       = catalogus->elementa[indices[k]];
        c->profunditates[k]  = catalogus->profunditates[indices[k]];
        c->torsiones[k]      = catalogus->torsiones[indices[k]];
    }
    *exitus = c;
    redde VERUM;
}

b32
catalogus_ex_punctis (
    constans Quaternio*  puncta,
                   i32   numerus,
               Piscina*  piscina,
             Catalogus** exitus)
{
     constans Anulus* anulus;
           Catalogus* c;
      TabulaDispersa* tabula;
                 i32  k;

    si (numerus == ZEPHYRUM || puncta == NIHIL)
    {
        redde FALSUM;
    }
    anulus = quaternio_anulus(puncta[ZEPHYRUM]);
    si (anulus == NIHIL || anulus->signum == NIHIL)
    {
        redde FALSUM;
    }
    c = (Catalogus*)piscina_allocare(piscina, magnitudo(Catalogus));
    tabula = tabula_dispersa_creare_chorda(piscina, (i32)MMXLVIII);
    si (c == NIHIL || tabula == NIHIL)
    {
        redde FALSUM;
    }
    c->anulus     = anulus;
    c->numerus    = ZEPHYRUM;
    c->capacitas  = numerus;
    c->gradus     = ZEPHYRUM;
    c->truncatus  = FALSUM;
    c->elementa       = (Quaternio*)piscina_allocare(piscina,
        (memoriae_index)numerus * magnitudo(Quaternio));
    c->profunditates  = (i32*)piscina_allocare(piscina,
        (memoriae_index)numerus * magnitudo(i32));
    c->torsiones      = (s32*)piscina_allocare(piscina,
        (memoriae_index)numerus * magnitudo(s32));
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        Quaternio q = puncta[k];
           chorda clavis;
              i32 j;
              b32 nullum = VERUM;

        si (quaternio_anulus(q) != anulus)
        {
            redde FALSUM;
        }
        per (j = ZEPHYRUM; j < IV; j++)
        {
            nullum = nullum && anulus->est_nullum(anulus,
                quaternio_pars(q, j));
        }
        /* punctum nullum signum non habet; repetitum (ad signum)
         * refutatur, non tacite deletur */
        si (   nullum || !_clavis(q, piscina, &clavis)
            || tabula_dispersa_continet(tabula, clavis)
            || !tabula_dispersa_inserere(tabula, clavis, NIHIL))
        {
            redde FALSUM;
        }
        c->elementa[c->numerus]       = q;
        c->profunditates[c->numerus]  = ZEPHYRUM;
        c->torsiones[c->numerus]      = ZEPHYRUM;
        c->numerus++;
    }
    *exitus = c;
    redde VERUM;
}


/* ==================================================
 * Activatio
 * ================================================== */

#define GENUS_NULLUM    0              /* s = 0 */
#define GENUS_REALE     1              /* v = 0 */
#define GENUS_NULLA     2              /* a = 0 */
#define GENUS_GENERALE  3

nomen structura {
            i32  k;
            s32  signum;               /* D94: signum a (D82: 0) */
            i32  regula;
            i32  numerus;
            i32* ligatae;
} CellaK;

nomen structura {
            i32  genus;
    RadixRealis  tangens;              /* tan^2 h (genus generale) */
            i32  numerus_axium;        /* paritas axium */
            i32* axes;
            i32  numerus_k;
            i32  capacitas_k;          /* per_k: IV, duplicando */
         CellaK* per_k;                /* sine limite (recensio M2) */
            i32  signum_visitationis;  /* separatio: visitatio currens */
            i32  paritas_visitationis;
            i32  signum_visitationis_negati;   /* D94: -s */
            i32  paritas_visitationis_negati;
            s32  relatio;              /* imago (D94): summa canonica
                                        * integra = relatio x
                                        * repraesentans; aliter +1 */
} Punctum;

nomen structura {
            i32  k;
            i32  numerus;              /* termini m < k/2 */
    RadixRealis* termini;
         duplex* fluitantes;           /* termini ut duplices (filtrum) */
} Termini;

/* intervallum duplicium (filtrum certum, infra) */
nomen structura {
    duplex infra;
    duplex supra;
} Intervallum;

structura Activatio {
    constans Catalogus* catalogus;
             Quaternio* axes;
                   i32  numerus_axium;
                   b32  truncata;
        TabulaDispersa* puncta;         /* clavis -> Punctum* */
                   i32  numerus_terminorum;
                   i32  capacitas_terminorum;
               Piscina* piscina;
                    i8* visum_par;        /* cella: bit paritatis visae */
                   i32* variabilis;       /* cella -> variabilis SAT + 1 */
                   i32  capacitas_cellarum;
                   i32* tacta;            /* cellae tactae (<= capacitas) */
                   i32* literae;          /* SAT: literae clausularum */
                   i32  capacitas_literarum;
                   i32  visitatio;        /* signum separationis currentis */
                duplex* fluitantia;       /* elementa ut duplices (IV) */
                    i8* fluitantia_parata;
                   i32  cella;            /* CELLAE_CELLA_* */
                   b32  filtrum;
        TabulaDispersa* combinationes;   /* (index, +-1)... -> Punctum* */
               Piscina* piscina_combinationum;   /* ubi combinationes
                                          * habitant: piscina; iudica:
                                          * opus vocationis */
            Intervallum*  axes_intervalla;  /* (u, |u|^2) per axem */
        constans vacuum** quadrata_axium;   /* |u|^2 exacta per axem
                                          * (budget B1 D4) */
                    b32  axes_certae;
                 duplex* axes_unitae;      /* u / |u| (gradus I scrutinii) */
            Intervallum* valores_axium;    /* scrutinium: valor per axem */
                    i32* reliquae;         /* scrutinium: axes reliquae */
                    i64  numerus_filtro;
                    i64  numerus_exacte;
                    i64  numerus_ligatae;
                    b32  limes_attactus;        /* SAT: limes */
                    s64* imago;            /* VIII per elementum; NIHIL
                                            * sine imagine (T4b) */
                    s64 imago_denominator;
                    b32 imago_utere;
                    i64 numerus_imagine;
                    i64 numerus_algebraice;
    /* termini S_k per k, crescens (indicatores stabiles) */
    Termini** termini;
};

interior constans Algebraicus*
_pars (
    Quaternio q,
          i32 k)
{
    redde (constans Algebraicus*)quaternio_pars(q, k);
}

/* clavis axis: pars vectoria per partem primam non nullam divisa */
interior b32
_clavis_axis (
    Quaternio  q,
      Piscina* piscina,
       chorda* exitus)
{
    Algebraicus inversum;
            i32 primus = I;
            i32 k;
         chorda c;

    dum (primus <= III && algebraicus_est_nullum(*_pars(q, primus)))
    {
        primus++;
    }
    si (   primus > III
        || !algebraicus_inversum(*_pars(q, primus), piscina,
        &inversum))
    {
        redde FALSUM;
    }
    c = chorda_ex_literis("", piscina);
    per (k = I; k <= III; k++)
    {
        c = chorda_concatenare(c, algebraicus_ad_chordam(
            algebraicus_multiplica(*_pars(q, k), inversum, piscina),
            piscina), piscina);
        c = chorda_concatenare(c, chorda_ex_literis("|", piscina),
            piscina);
    }
    *exitus = c;
    redde VERUM;
}


/* ==================================================
 * Imago integra catalogi (cellae II T4b)
 *
 * Pars j elementi i = (p + q alpha)/D: alpha generator corporis
 * (basis {1, alpha} super Q), D denominator communis minimus, p, q in
 * s64 cum |p|, |q| <= CELLAE_IMAGO_LIMES. Summa = additiones
 * integrorum (VIII ponderum: < 2^43), et valor idem SSE integri idem
 * (basis): clavis puncti exacta sine numeris algebraicis. Coefficiens
 * maior aut D extra s64: nulla imago, via algebraica sola (nihil
 * tacite rotundatur).
 * ================================================== */

#define CELLAE_IMAGO_LIMES   ((s64)1 << 40)
/* summa externa (activatio_cella): |x| <= 2^62, ergo -x in s64 (clavis
 * canonica negat; recensio L1: -2^63 olim) */
#define CELLAE_IMAGO_SUMMA_LIMES  ((s64)1 << 62)
#define CELLAE_IMAGO_CLAVIS  (I + VIII * VIII)   /* octeti */

/* numerus magnus ut s64 cum |x| <= limes (limes 0: s64 quilibet) */
interior b32
_s64_intra (
    Magnus  x,
       s64  limes,
       s64* exitus)
{
    si (!magnus_ad_s64(x, exitus))
    {
        redde FALSUM;
    }
    redde limes == 0 || (*exitus <= limes && *exitus >= -limes);
}

/* q * D ut integer (limes ut _s64_intra); FALSUM si non integer */
interior b32
_imago_coefficiens (
    Fractio  q,
     Magnus  denominator,
        s64  limes,
    Piscina* piscina,
        s64* exitus)
{
    Magnus quotiens;
    Magnus residuum;

    si (   !magnus_divide(denominator, fractio_denominator(q), piscina,
            &quotiens, &residuum)
        || magnus_signum(residuum) != 0)
    {
        redde FALSUM;
    }
    redde _s64_intra(magnus_multiplica(fractio_numerator(q), quotiens,
        piscina), limes, exitus);
}

/* imago activationis (in piscina eius, computatio refecta); nulla si
 * limes: VERUM tamen (imago optionalis), FALSUM solum si allocatio */
interior b32
_imago_parare (
    Activatio* a)
{
    constans Catalogus* c = a->catalogus;
                   s64* imago;
                Magnus  d = magnus_ex_s64(I);
        PiscinaNotatio  nota;
                   i32  i;
                   i32  j;
                   b32  bona = VERUM;

    imago = (s64*)piscina_allocare(a->piscina,
        (memoriae_index)c->numerus * VIII * magnitudo(s64));
    si (imago == NIHIL)
    {
        redde FALSUM;
    }
    nota = piscina_notare(a->piscina);
    /* D = mcm denominatorum */
    per (i = ZEPHYRUM; i < c->numerus && bona; i++)
    {
        per (j = ZEPHYRUM; j < VIII && bona; j++)
        {
            Magnus n = fractio_denominator(algebraicus_coefficiens(
                *_pars(c->elementa[i], j / II), j % II, a->piscina));
            Magnus residuum;

            bona = magnus_divide(magnus_multiplica(d, n, a->piscina),
                magnus_divisor_communis(d, n, a->piscina), a->piscina,
                &d, &residuum)
                && magnus_ad_s64(d, &a->imago_denominator);
        }
    }
    per (i = ZEPHYRUM; i < c->numerus && bona; i++)
    {
        per (j = ZEPHYRUM; j < VIII && bona; j++)
        {
            bona = _imago_coefficiens(algebraicus_coefficiens(
                *_pars(c->elementa[i], j / II), j % II, a->piscina), d,
                CELLAE_IMAGO_LIMES, a->piscina, &imago[i * VIII + j]);
        }
    }
    piscina_reficere(a->piscina, nota);
    a->imago = bona ? imago : NIHIL;
    si (!bona)
    {
        a->imago_denominator = I;
    }
    redde VERUM;
}

/* summa (p, q) partium in canonicam (integer primus non nullus
 * positivus) et clavis: octetus 1, deinde VIII x VIII octeti
 * (little-endian). *epsilon: summa = epsilon x canonica (nulla: +1).
 * Claves generales (textus quaternionis) octetum 1 numquam continent:
 * nomina disiuncta. */
interior chorda
_imago_clavis (
     s64* t,
      i8* octeti,
     s32* epsilon)
{
    i32 m;
    i32 b;

    *epsilon = I;
    per (m = ZEPHYRUM; m < VIII; m++)
    {
        si (t[m] != 0)
        {
            *epsilon = t[m] < 0 ? -(s32)I : (s32)I;
            frange;
        }
    }
    octeti[ZEPHYRUM] = I;
    per (m = ZEPHYRUM; m < VIII; m++)
    {
        i64 u;

        t[m]  = t[m] * *epsilon;
        u     = (i64)t[m];
        per (b = ZEPHYRUM; b < VIII; b++)
        {
            octeti[I + m * VIII + b] = (i8)((u >> (b * VIII)) & 0xFFu);
        }
    }
    redde chorda_ex_buffer(octeti, (i32)CELLAE_IMAGO_CLAVIS);
}

/* quaternio in imagine: VERUM sse repraesentabilis (omnis coefficiens
 * x D integer, |.| <= 2^62) - proprietas VALORIS, non viae; computatio
 * in piscina */
interior b32
_imago_ex_summa (
    constans Activatio* a,
             Quaternio  s,
               Piscina* piscina,
                   s64* t)
{
    Magnus d = magnus_ex_s64(a->imago_denominator);
       i32 j;

    per (j = ZEPHYRUM; j < VIII; j++)
    {
        si (!_imago_coefficiens(algebraicus_coefficiens(*_pars(s,
            j / II), j % II, piscina), d, CELLAE_IMAGO_SUMMA_LIMES,
            piscina, &t[j]))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* activatio vacua super catalogum; FALSUM si corpus non quadraticum
 * ordinatum aut catalogus vacuus */
interior b32
_activatio_nova (
    constans Catalogus*  catalogus,
                   i32   capacitas_axium,
                   i32   cella,
               Piscina*  piscina,
             Activatio** exitus)
{
            Activatio* a;
    constans Extensio* corpus;
                  i32  i;

    si (catalogus->numerus == ZEPHYRUM || capacitas_axium == ZEPHYRUM)
    {
        redde FALSUM;
    }
    /* anulus extensionis? contextus = corpus et extensio_anulus(corpus)
     * idem anulus (alii anuli: Algebraicus non sunt, non legendi) */
    corpus = (constans Extensio*)catalogus->anulus->contextus;
    si (   corpus                  == NIHIL
        || extensio_anulus(corpus) != catalogus->anulus
        || extensio_gradus(corpus) != II || !extensio_ordinata(corpus))
    {
        redde FALSUM;
    }
    a = (Activatio*)piscina_allocare(piscina, magnitudo(Activatio));
    a->puncta = tabula_dispersa_creare_chorda(piscina, (i32)MMXLVIII);
    a->axes = (Quaternio*)piscina_allocare(piscina,
        (memoriae_index)capacitas_axium * magnitudo(Quaternio));
    a->catalogus             = catalogus;
    a->cella                 = cella;
    a->numerus_axium         = ZEPHYRUM;
    a->truncata              = FALSUM;
    a->termini               = NIHIL;
    a->numerus_terminorum    = ZEPHYRUM;
    a->capacitas_terminorum  = ZEPHYRUM;
    a->piscina               = piscina;
    a->visum_par             = NIHIL;
    a->variabilis            = NIHIL;
    a->capacitas_cellarum    = ZEPHYRUM;
    a->tacta                 = NIHIL;
    a->literae               = NIHIL;
    a->capacitas_literarum   = ZEPHYRUM;
    a->visitatio             = ZEPHYRUM;
    a->filtrum               = VERUM;
    a->combinationes = tabula_dispersa_creare_chorda(piscina,
        (i32)MMXLVIII);
    a->piscina_combinationum  = piscina;
    a->axes_intervalla        = NIHIL;
    a->quadrata_axium         = NIHIL;
    a->axes_certae            = FALSUM;
    a->axes_unitae            = NIHIL;
    a->valores_axium          = NIHIL;
    a->reliquae               = NIHIL;
    a->numerus_filtro         = 0;
    a->numerus_exacte         = 0;
    a->numerus_ligatae        = 0;
    a->limes_attactus         = FALSUM;
    a->imago                  = NIHIL;
    a->imago_denominator      = I;
    a->imago_utere            = VERUM;
    a->numerus_imagine        = 0;
    a->numerus_algebraice     = 0;
    a->fluitantia = (duplex*)piscina_allocare(piscina,
        (memoriae_index)catalogus->numerus * IV * magnitudo(duplex));
    a->fluitantia_parata = (i8*)piscina_allocare(piscina,
        (memoriae_index)catalogus->numerus);
    si (   a->axes              == NIHIL || a->fluitantia == NIHIL
        || a->fluitantia_parata == NIHIL)
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < catalogus->numerus; i++)
    {
        a->fluitantia_parata[i] = ZEPHYRUM;
    }
    si (!_imago_parare(a))
    {
        redde FALSUM;
    }
    *exitus = a;
    redde VERUM;
}

/* axis ex parte vectoria q (pura servatur: (0, v)); antipodes et
 * multipla idem (clavis _clavis_axis), primus manet. FALSUM si pars
 * vectoria nulla aut error. */
interior b32
_axem_addere (
         Activatio* a,
    TabulaDispersa* visae,
         Quaternio  q,
               i32  axes_maximae)
{
     Quaternio nullum;
     Quaternio pura;
        chorda clavis;

    si (   algebraicus_est_nullum(*_pars(q, I))
        && algebraicus_est_nullum(*_pars(q, II))
        && algebraicus_est_nullum(*_pars(q, III)))
    {
        redde FALSUM;
    }
    si (!_clavis_axis(q, a->piscina, &clavis))
    {
        redde FALSUM;
    }
    si (tabula_dispersa_continet(visae, clavis))
    {
        redde VERUM;
    }
    si (axes_maximae > ZEPHYRUM && a->numerus_axium >= axes_maximae)
    {
        a->truncata = VERUM;
        redde VERUM;
    }
    si (   !quaternio_nullum(quaternio_anulus(q), a->piscina, &nullum)
        || !quaternio_ex_partibus(quaternio_anulus(q),
            quaternio_pars(nullum, ZEPHYRUM), quaternio_pars(q, I),
            quaternio_pars(q, II), quaternio_pars(q, III), a->piscina,
            &pura)
        || !tabula_dispersa_inserere(visae, clavis, NIHIL))
    {
        redde FALSUM;
    }
    a->axes[a->numerus_axium++] = pura;
    redde VERUM;
}

/* tabula propria: partes vectoriae elementorum, ordine primae
 * apparitionis (+-1 sine axe praetermittitur) */
interior b32
_axes_proprii (
     Activatio* a,
           i32  axes_maximae)
{
    TabulaDispersa* visae = tabula_dispersa_creare_chorda(a->piscina,
        (i32)MMXLVIII);
               i32 i;

    si (visae == NIHIL)
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < a->catalogus->numerus; i++)
    {
        Quaternio q = a->catalogus->elementa[i];

        si (   algebraicus_est_nullum(*_pars(q, I))
            && algebraicus_est_nullum(*_pars(q, II))
            && algebraicus_est_nullum(*_pars(q, III)))
        {
            perge;                     /* +-1: sine axe */
        }
        si (!_axem_addere(a, visae, q, axes_maximae))
        {
            redde FALSUM;
        }
    }
    redde a->numerus_axium > ZEPHYRUM;
}

b32
activatio_ex_catalogo (
    constans Catalogus*  catalogus,
                   i32   axes_maximae,
               Piscina*  piscina,
             Activatio** exitus)
{
    redde activatio_creare(catalogus, NIHIL, ZEPHYRUM, CELLAE_CELLA_D82,
        axes_maximae, piscina, exitus);
}

/* QUADRATA AXIUM (budget B1 D4): |u_k|^2 exacta partis vectoriae
 * cuiusque axis SEMEL ad creationem (piscina activationis, nulla
 * notatio pendet) - quaternio_proximi_quadrata ea pro omni puncto
 * legit (olim omni vocatione recomputata: ~IX% cursus). Axes post
 * creationem immutabiles sunt. */
interior b32
_quadrata_parare (
    Activatio* a)
{
     constans Anulus* anulus;
              vacuum* nullum;
                 i32  j;

    a->quadrata_axium = NIHIL;
    si (a->numerus_axium == ZEPHYRUM)
    {
        redde VERUM;
    }
    anulus = quaternio_anulus(a->axes[ZEPHYRUM]);
    a->quadrata_axium = (constans vacuum**)piscina_allocare(a->piscina,
        (memoriae_index)a->numerus_axium * magnitudo(vacuum*));
    nullum = piscina_allocare(a->piscina,
        (memoriae_index)anulus->mensura);
    si (a->quadrata_axium == NIHIL || nullum == NIHIL)
    {
        redde FALSUM;
    }
    anulus->nullum(anulus, nullum);
    per (j = ZEPHYRUM; j < a->numerus_axium; j++)
    {
        Quaternio  vector;
           vacuum* quadratum;

        quadratum = piscina_allocare(a->piscina,
            (memoriae_index)anulus->mensura);
        si (   quadratum == NIHIL
            || !quaternio_ex_partibus(anulus, nullum,
                   quaternio_pars(a->axes[j], I),
                   quaternio_pars(a->axes[j], II),
                   quaternio_pars(a->axes[j], III), a->piscina, &vector)
            || !quaternio_norma(vector, a->piscina, quadratum))
        {
            redde FALSUM;
        }
        a->quadrata_axium[j] = quadratum;
    }
    redde VERUM;
}

b32
activatio_creare (
    constans Catalogus*  catalogus,
    constans Quaternio*  axes,
                   i32   numerus_axium,
                   i32   cella,
                   i32   axes_maximae,
               Piscina*  piscina,
             Activatio** exitus)
{
         Activatio* a;
    TabulaDispersa* visae;
               i32  i;

    si (cella != CELLAE_CELLA_D82 && cella != CELLAE_CELLA_D94)
    {
        redde FALSUM;
    }
    si (axes == NIHIL)
    {
        si (   !_activatio_nova(catalogus, catalogus->numerus, cella,
                piscina, &a)
            || !_axes_proprii(a, axes_maximae)
            || !_quadrata_parare(a))
        {
            redde FALSUM;
        }
        *exitus = a;
        redde VERUM;
    }
    si (   numerus_axium == ZEPHYRUM
        || !_activatio_nova(catalogus, numerus_axium, cella, piscina,
        &a))
    {
        redde FALSUM;
    }
    visae = tabula_dispersa_creare_chorda(piscina, (i32)MMXLVIII);
    si (visae == NIHIL)
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < numerus_axium; i++)
    {
        /* anulus alienus aut pars vectoria nulla: refutatur */
        si (   quaternio_anulus(axes[i]) != catalogus->anulus
            || !_axem_addere(a, visae, axes[i], axes_maximae))
        {
            redde FALSUM;
        }
    }
    si (!_quadrata_parare(a))
    {
        redde FALSUM;
    }
    *exitus = a;
    redde VERUM;
}

Quaternio
activatio_axis (
    constans Activatio* activatio,
                   i32  i)
{
    Quaternio nullus;

    si (i < activatio->numerus_axium)
    {
        redde activatio->axes[i];
    }
    nullus.anulus = NIHIL;
    nullus.partes = NIHIL;
    redde nullus;
}

i32
activatio_axes (
    constans Activatio* activatio)
{
    redde activatio->numerus_axium;
}

b32
activatio_truncata (
    constans Activatio* activatio)
{
    redde activatio->truncata;
}

/* S_k(u) = sum_l C(k, 2l+1) (-1)^l u^l: radices tan^2(m pi/k), m = 1 ..
 * (k-1)/2, crescentes (D123). Tabula per k sine limite (recensio M2:
 * olim LXIV k per activationem, deinde FALSUM); indicatores
 * stabiles. */
interior Termini*
_termini (
    Activatio* a,
          i32  k)
{
     Termini* t;
         i32  j;

    per (j = ZEPHYRUM; j < a->numerus_terminorum; j++)
    {
        si (a->termini[j]->k == k)
        {
            redde a->termini[j];
        }
    }
    si (a->numerus_terminorum == a->capacitas_terminorum)
    {
              i32 capacitas = a->capacitas_terminorum == ZEPHYRUM ? VIII
                  : a->capacitas_terminorum * II;
        Termini** nova = (Termini**)piscina_allocare(a->piscina,
            (memoriae_index)capacitas * magnitudo(Termini*));

        si (nova == NIHIL)
        {
            redde NIHIL;
        }
        si (a->numerus_terminorum > ZEPHYRUM)
        {
            memcpy(nova, a->termini,
                (memoriae_index)a->numerus_terminorum
                * magnitudo(Termini*));
        }
        a->termini               = nova;
        a->capacitas_terminorum  = capacitas;
    }
    t = (Termini*)piscina_allocare(a->piscina, magnitudo(Termini));
    si (t == NIHIL)
    {
        redde NIHIL;
    }
    t->k           = k;
    t->numerus     = (k - I) / II;
    t->termini     = NIHIL;
    t->fluitantes  = NIHIL;
    si (t->numerus > ZEPHYRUM)
    {
        Magnus* c = (Magnus*)piscina_allocare(a->piscina,
            (memoriae_index)(t->numerus + I) * magnitudo(Magnus));
            Magnus binomium  = magnus_ex_s64(I);
        Polynomium s         = polynomium_nullum();
               i32 n         = ZEPHYRUM;
               i32 m;

        per (m = I; m <= k; m++)
        {
            (vacuum)magnus_divide(magnus_multiplica(binomium,
                magnus_ex_s64((s64)(k - m + I)), a->piscina),
                magnus_ex_s64((s64)m), a->piscina, &binomium, NIHIL);
            si (m % II == I && (m - I) / II <= t->numerus)
            {
                c[(m - I) / II] = ((m - I) / II) % II == I
                    ? magnus_nega(binomium, a->piscina) : binomium;
            }
        }
        si (   !polynomium_ex_coefficientibus(c, t->numerus + I,
            ZEPHYRUM,
                a->piscina, &s)
            || !radices_reales(s, a->piscina, &t->termini, &n)
            || (i32)n != t->numerus)
        {
            redde NIHIL;
        }
        t->fluitantes = (duplex*)piscina_allocare(a->piscina,
            (memoriae_index)t->numerus * magnitudo(duplex));
        per (m = ZEPHYRUM; m < t->numerus; m++)
        {
               chorda textus;
            character alveus[LXIV];

            si (   !radix_ad_chordam(t->termini[m], XX, a->piscina,
                &textus)
                || textus.mensura >= LXIV)
            {
                redde NIHIL;
            }
            memcpy(alveus, textus.datum,
                (memoriae_index)textus.mensura);
            alveus[textus.mensura]  = '\0';
            t->fluitantes[m]        = strtod(alveus, NIHIL);
        }
    }
    a->termini[a->numerus_terminorum++] = t;
    redde t;
}

/* tan^2 h ut radix: t^2 - Tr t + N (corpus quadraticum) */
interior b32
_tangens (
    Algebraicus  t,
        Piscina* piscina,
    RadixRealis* exitus)
{
        Fractio  q          = fractio_ex_s64(ZEPHYRUM);
        Fractio  vestigium  = fractio_ex_s64(ZEPHYRUM);
        Fractio  norma      = fractio_ex_s64(ZEPHYRUM);
         Magnus  d;
         Magnus  c[III];
     Polynomium  f         = polynomium_nullum();
    RadixRealis* r         = NIHIL;
            i32  n         = ZEPHYRUM;
            s32  signum    = ZEPHYRUM;
        Fractio  dimidium  = fractio_ex_s64(ZEPHYRUM);

    si (algebraicus_est_rationalis(t, piscina, &q))
    {
        *exitus = radix_ex_fractione(q, piscina);
        redde VERUM;
    }
    si (   !algebraicus_vestigium(t, piscina, &vestigium)
        || !algebraicus_norma(t, piscina, &norma))
    {
        redde FALSUM;
    }
    d = magnus_multiplica(fractio_denominator(vestigium),
        fractio_denominator(norma), piscina);
    c[II] = d;
    c[I] = magnus_nega(fractio_numerator(fractio_multiplica(vestigium,
        fractio_ex_magno(d), piscina)), piscina);
    c[ZEPHYRUM] = fractio_numerator(fractio_multiplica(norma,
        fractio_ex_magno(d), piscina));
    si (   !polynomium_ex_coefficientibus(c, III, ZEPHYRUM, piscina, &f)
        || !radices_reales(f, piscina, &r, &n) || n != II
        || !fractio_ex_s64_s64(I, II, piscina, &dimidium)
        || !algebraicus_signum(algebraicus_subtrahe(t,
            algebraicus_ex_fractione(algebraicus_corpus(t),
            fractio_multiplica(vestigium, dimidium, piscina), piscina),
            piscina), piscina, &signum))
    {
        redde FALSUM;
    }
    *exitus = r[signum > ZEPHYRUM ? I : ZEPHYRUM];
    redde VERUM;
}

/* punctum novum (sine k, in tabulam non insertum): genus, tan^2 h,
 * paritas axium. Computationes exactae in opus (refectae in fine); in
 * piscina activationis sola effecta: punctum, axes, tan^2 h
 * transcripta. */
interior Punctum*
_punctum_novum (
       Activatio* a,
       Quaternio  s,
         Piscina* opus,
    constans i32* candidatae,          /* NIHIL: axes omnes */
             i32  numerus_candidatarum)
{
           Piscina* piscina  = a->piscina;
           Punctum* p;
               b32  a_nulla;
               b32  v_nulla;
           Piscina* labor;            /* opus, aliter piscina */
    PiscinaNotatio  nota_laboris;

    labor = opus != NIHIL ? opus : piscina;
    nota_laboris = piscina_notare(labor);
    p = (Punctum*)piscina_allocare(piscina, magnitudo(Punctum));
    p->signum_visitationis = ZEPHYRUM;
    p->paritas_visitationis = ZEPHYRUM;
    p->signum_visitationis_negati = ZEPHYRUM;
    p->paritas_visitationis_negati = ZEPHYRUM;
    p->numerus_k = ZEPHYRUM;
    p->capacitas_k = ZEPHYRUM;
    p->per_k = NIHIL;
    p->numerus_axium = ZEPHYRUM;
    p->axes = NIHIL;
    p->relatio = I;
    a_nulla = algebraicus_est_nullum(*_pars(s, ZEPHYRUM));
    v_nulla = algebraicus_est_nullum(*_pars(s, I))
        && algebraicus_est_nullum(*_pars(s, II))
        && algebraicus_est_nullum(*_pars(s, III));
    si (v_nulla)
    {
        p->genus = a_nulla ? GENUS_NULLUM : GENUS_REALE;
    } alioquin
    {
        p->axes = (i32*)piscina_allocare(piscina,
            (memoriae_index)a->numerus_axium * magnitudo(i32));
        si (candidatae == NIHIL)
        {
            si (!quaternio_proximi_quadrata(s, a->axes,
                a->quadrata_axium,
                a->numerus_axium, VERUM, labor, p->axes,
                &p->numerus_axium))
            {
                redde NIHIL;
            }
        } alioquin
        {
            /* filtrum ceteras axes certe inferiores probavit */
            Quaternio* selectae = (Quaternio*)piscina_allocare(labor,
                (memoriae_index)numerus_candidatarum * magnitudo(Quaternio));
            constans vacuum** quadrata_selecta = (constans vacuum**)
                piscina_allocare(labor, (memoriae_index)
                numerus_candidatarum * magnitudo(vacuum*));
                   i32 j;

            per (j = ZEPHYRUM; j < numerus_candidatarum; j++)
            {
                selectae[j] = a->axes[candidatae[j]];
                si (quadrata_selecta != NIHIL)
                {
                    quadrata_selecta[j] = a->quadrata_axium != NIHIL
                        ? a->quadrata_axium[candidatae[j]] : NIHIL;
                }
            }
            si (!quaternio_proximi_quadrata(s, selectae,
                quadrata_selecta, numerus_candidatarum, VERUM,
                labor, p->axes, &p->numerus_axium))
            {
                redde NIHIL;
            }
            per (j = ZEPHYRUM; j < p->numerus_axium; j++)
            {
                p->axes[j] = candidatae[p->axes[j]];
            }
        }
        si (a_nulla)
        {
            p->genus = GENUS_NULLA;
        } alioquin
        {
            Algebraicus v2 = algebraicus_adde(algebraicus_adde(
                algebraicus_multiplica(*_pars(s, I), *_pars(s, I),
                labor),
                algebraicus_multiplica(*_pars(s, II), *_pars(s, II),
                labor), labor), algebraicus_multiplica(*_pars(s,
                III),
                *_pars(s, III), labor), labor);
            Algebraicus t;
            RadixRealis r;

            p->genus = GENUS_GENERALE;
            si (   !algebraicus_divide(v2, algebraicus_multiplica(
                    *_pars(s, ZEPHYRUM), *_pars(s, ZEPHYRUM), labor),
                    labor, &t)
                || !_tangens(t, labor, &r))
            {
                redde NIHIL;
            }
            p->tangens.f      = polynomium_transcribe(r.f, piscina);
            p->tangens.infra  = fractio_transcribe(r.infra, piscina);
            p->tangens.supra  = fractio_transcribe(r.supra, piscina);
        }
    }
    si (labor != piscina)
    {
        piscina_reficere(labor, nota_laboris);
    }
    redde p;
}

/* punctum per clavem generalem (textus repraesentantis {s, -s}). Clavis
 * in opus (piscina temporaria vocantis) aut, opus NIHIL, in piscina
 * activationis cum refectione si inventum: inventio nihil relinquit;
 * solum punctum novum (clave transcripta) manet. */
interior Punctum*
_punctum (
       Activatio* a,
       Quaternio  s,
         Piscina* opus,
    constans i32* candidatae,          /* NIHIL: axes omnes */
             i32  numerus_candidatarum)
{
           Piscina* piscina  = a->piscina;
    PiscinaNotatio  nota     = piscina_notare(piscina);
            chorda  clavis;
            vacuum* inventum = NIHIL;
           Punctum* p;

    si (!_clavis(s, opus != NIHIL ? opus : piscina, &clavis))
    {
        redde NIHIL;
    }
    si (tabula_dispersa_invenire(a->puncta, clavis, &inventum))
    {
        si (opus == NIHIL)
        {
            piscina_reficere(piscina, nota);
        }
        redde (Punctum*)inventum;
    }
    clavis  = chorda_transcribere(clavis, piscina);
    p       = _punctum_novum(a, s, opus, candidatae,
        numerus_candidatarum);
    si (p == NIHIL || !tabula_dispersa_inserere(a->puncta, clavis, p))
    {
        redde NIHIL;
    }
    redde p;
}

/* punctum per clavem imaginis (_imago_clavis; s = epsilon x
 * canonica): inventum, aut novum ex s (clavis transcripta). Relatio
 * canonicae ad repraesentantem semel computatur (D94), ergo orientatio
 * summae cuiusque = epsilon x relatio sine signis algebraicis. Opus
 * NIHIL: piscina activationis. */
interior b32
_punctum_imaginis (
       Activatio*  a,
       Quaternio   s,
          chorda   clavis,
             s32   epsilon,
         Piscina*  opus,
    constans i32*  candidatae,
             i32   numerus_candidatarum,
         Punctum** exitus)
{
     vacuum* inventum    = NIHIL;
        s32  orientatio  = I;

    si (tabula_dispersa_invenire(a->puncta, clavis, &inventum))
    {
        *exitus = (Punctum*)inventum;
        redde VERUM;
    }
    si (a->cella == CELLAE_CELLA_D94)
    {
        PiscinaNotatio nota = piscina_notare(a->piscina);

        si (!_orientatio(s, opus != NIHIL ? opus : a->piscina,
            &orientatio))
        {
            redde FALSUM;
        }
        si (opus == NIHIL)
        {
            piscina_reficere(a->piscina, nota);
        }
    }
    *exitus = _punctum_novum(a, s, opus, candidatae,
        numerus_candidatarum);
    si (   *exitus == NIHIL
        || !tabula_dispersa_inserere(a->puncta, chorda_transcribere(
            clavis, a->piscina), *exitus))
    {
        redde FALSUM;
    }
    (*exitus)->relatio = epsilon * orientatio;
    redde VERUM;
}

/* signum(tan^2 h - terminus m) (m ab 0): per indicium fluitans (tan^2
 * h certe inclusum, e.g. ex vectore) si intervalla disiuncta, aliter
 * exacte. Terminus ut in filtro: duplex correcte rotundatus, dilatatus
 * 1e-15 relative et 1e-19 absolute; aequalitas numquam per indicium. */
interior b32
_terminum_comparare (
               Activatio* activatio,
        constans Punctum* p,
        constans Termini* t,
                     i32  m,
    constans Intervallum* indicium,
                     s32* exitus)
{
    si (indicium != NIHIL)
    {
             duplex f = t->fluitantes[m];
        Intervallum terminus;

        terminus.infra = f * (1.0 - 1e-15) - 1e-19;
        terminus.supra = f * (1.0 + 1e-15) + 1e-19;
        si (indicium->infra > terminus.supra)
        {
            *exitus = I;
            redde VERUM;
        }
        si (indicium->supra < terminus.infra)
        {
            *exitus = -(s32)I;
            redde VERUM;
        }
    }
    {
        /* computatio sola (radices per valorem): refecta */
        PiscinaNotatio nota = piscina_notare(activatio->piscina);
                   b32 bene = radix_compara(p->tangens, t->termini[m],
                       activatio->piscina, exitus);

        piscina_reficere(activatio->piscina, nota);
        redde bene;
    }
}

/* cella puncti ad k (memoria per k et signum in puncto). Punctum est
 * {s, -s} (tan^2 h, genus, axes signo non mutantur); cella phasis
 * (D94) signum a summae ipsius postulat: signum = signum(a), ad D82
 * neglectum (0). */
interior b32
_cella_puncti (
                Activatio* activatio,
                  Punctum* p,
                      i32  k,
                      s32  signum,
     constans Intervallum* indicium,    /* tan^2 h fluitans aut NIHIL */
                    Cella* exitus)
{
     CellaK* ck;
        i32  nv = activatio->numerus_axium + I;
        i32  sectiones[II];
        i32  n_sec = I;
        i32  j;
        i32  m;
        b32  phasis = activatio->cella == CELLAE_CELLA_D94;

    si (!phasis)
    {
        signum = ZEPHYRUM;
    }
    per (j = ZEPHYRUM; j < p->numerus_k; j++)
    {
        si (p->per_k[j].k == k && p->per_k[j].signum == signum)
        {
            exitus->regula   = p->per_k[j].regula;
            exitus->numerus  = p->per_k[j].numerus;
            exitus->ligatae  = p->per_k[j].ligatae;
            redde VERUM;
        }
    }
    si (p->numerus_k == p->capacitas_k)
    {
        /* memoria parva: scala D94 {6,12,24} x signum = 6 */
        i32 capacitas = p->capacitas_k == ZEPHYRUM ? IV
            : p->capacitas_k * II;
        CellaK* nova = (CellaK*)piscina_allocare(activatio->piscina,
            (memoriae_index)capacitas * magnitudo(CellaK));

        si (nova == NIHIL)
        {
            redde FALSUM;
        }
        si (p->numerus_k > ZEPHYRUM)
        {
            memcpy(nova, p->per_k, (memoriae_index)p->numerus_k
                * magnitudo(CellaK));
        }
        p->per_k        = nova;
        p->capacitas_k  = capacitas;
    }
    ck          = &p->per_k[p->numerus_k];
    ck->k       = k;
    ck->signum  = signum;
    si (p->genus == GENUS_NULLUM || p->genus == GENUS_REALE)
    {
        ck->ligatae = (i32*)piscina_allocare(activatio->piscina,
            magnitudo(i32));
        /* D94: summa realis negativa, h = pi: sector k - 1, axis nd -
         * eadem cella ac summa nulla (D119 exacte) */
        ck->regula = (p->genus == GENUS_NULLUM
            || (phasis && signum < ZEPHYRUM))
            ? (k - I) * nv + activatio->numerus_axium
            : activatio->numerus_axium;
        ck->ligatae[ZEPHYRUM]  = ck->regula;
        ck->numerus            = I;
    } alioquin
    {
        si (p->genus == GENUS_NULLA)
        {
            sectiones[ZEPHYRUM] = k / II;
            si (k % II == ZEPHYRUM)
            {
                sectiones[I]  = k / II - I;
                n_sec         = II;
            }
        } alioquin si (!phasis || signum > ZEPHYRUM)
        {
             Termini* t    = _termini(activatio, k);
                 b32  par  = FALSUM;

            si (t == NIHIL)
            {
                redde FALSUM;
            }
            sectiones[ZEPHYRUM] = ZEPHYRUM;
            per (m = I; m <= t->numerus; m++)
            {
                s32 s = ZEPHYRUM;

                si (!_terminum_comparare(activatio, p, t, m - I,
                    indicium,
                    &s))
                {
                    redde FALSUM;
                }
                si (s < ZEPHYRUM)
                {
                    frange;
                }
                sectiones[ZEPHYRUM]  = m;
                par                  = s == ZEPHYRUM;
            }
            si (par)
            {
                sectiones[I]  = sectiones[ZEPHYRUM] - I;
                n_sec         = II;
            }
        } alioquin
        {
            /* D94, a < 0: h in (pi/2, pi). Termini m <= k/2 (cos >= 0 >
             * cos h) omnes numerantur; m = k - m', m' < k/2: cos h <=
             * cos(m pi/k) sse tan^2 h <= tan^2(m' pi/k). Regula =
             * numerus terminorum cum cos h <= cos(m pi/k); paritas ad
             * m' = m_par: termini {m - 1, m}, m = k - m'. */
             Termini* t     = _termini(activatio, k);
                 i32  plus  = ZEPHYRUM;
                 b32  par   = FALSUM;

            si (t == NIHIL)
            {
                redde FALSUM;
            }
            per (m = t->numerus; m >= I; m--)
            {
                s32 s = ZEPHYRUM;

                si (!_terminum_comparare(activatio, p, t, m - I,
                    indicium,
                    &s))
                {
                    redde FALSUM;
                }
                si (s > ZEPHYRUM)
                {
                    frange;            /* tan^2 h > tan^2(m' pi/k) */
                }
                plus++;
                par = s == ZEPHYRUM;
            }
            sectiones[ZEPHYRUM] = k / II + plus;
            si (par)
            {
                sectiones[I]  = sectiones[ZEPHYRUM] - I;
                n_sec         = II;
            }
        }
        ck->numerus = n_sec * p->numerus_axium;
        ck->ligatae = (i32*)piscina_allocare(activatio->piscina,
            (memoriae_index)ck->numerus * magnitudo(i32));
        ck->regula = sectiones[ZEPHYRUM] * nv + p->axes[ZEPHYRUM];
        per (m = ZEPHYRUM; m < n_sec; m++)
        {
            per (j = ZEPHYRUM; j < p->numerus_axium; j++)
            {
                ck->ligatae[m * p->numerus_axium + j] =
                    sectiones[m] * nv
                    + p->axes[j];
            }
        }
    }
    p->numerus_k++;
    exitus->regula   = ck->regula;
    exitus->numerus  = ck->numerus;
    exitus->ligatae  = ck->ligatae;
    redde VERUM;
}

/* activatio_cella in opere vocationis: computationes omnes (imago,
 * clavis, punctum novum, signum a) in opus; in activatione sola
 * effecta (punctum, cella) - recensio N1 */
interior b32
_activatio_cella_intra (
     Activatio* activatio,
     Quaternio  summa,
           i32  k,
       Piscina* opus,
         Cella* exitus)
{
    Punctum* p       = NIHIL;
        s32  signum  = ZEPHYRUM;

    si (activatio->imago != NIHIL && activatio->imago_utere)
    {
        /* repraesentabilis: nomen imaginis (idem punctum ac summae
         * quaestionum); aliter via generalis */
        s64 t[VIII];

        si (_imago_ex_summa(activatio, summa, opus, t))
        {
            s32 epsilon;
             i8 octeti[CELLAE_IMAGO_CLAVIS];
         chorda clavis;

            activatio->numerus_imagine++;
            /* clavis PRIUS: ordo aestimationis argumentorum in C non
             * definitur, et epsilon in eadem vocatione legebatur */
            clavis = _imago_clavis(t, octeti, &epsilon);
            si (!_punctum_imaginis(activatio, summa, clavis, epsilon,
                opus, NIHIL, ZEPHYRUM, &p))
            {
                redde FALSUM;
            }
        }
    }
    si (p == NIHIL)
    {
        activatio->numerus_algebraice++;
        p = _punctum(activatio, summa, opus, NIHIL, ZEPHYRUM);
    }
    si (p == NIHIL)
    {
        redde FALSUM;
    }
    si (   activatio->cella == CELLAE_CELLA_D94
        && !algebraicus_signum(*_pars(summa, ZEPHYRUM), opus, &signum))
    {
        redde FALSUM;
    }
    redde _cella_puncti(activatio, p, k, signum, NIHIL, exitus);
}

b32
activatio_cella (
     Activatio* activatio,
     Quaternio  summa,
           i32  k,
         Cella* exitus)
{
    Piscina* opus;
        b32  bene;

    si (   k < I
        || quaternio_anulus(summa) != activatio->catalogus->anulus)
    {
        redde FALSUM;
    }
    opus = piscina_generare_dynamicum("cellae_cella",
        (memoriae_index)4096);
    si (opus == NIHIL)
    {
        redde FALSUM;
    }
    bene = _activatio_cella_intra(activatio, summa, k, opus, exitus);
    piscina_destruere(opus);
    redde bene;
}


/* ==================================================
 * Filtrum fluitans certum
 *
 * Intervalla duplicium: omnis operatio ultra errorem suum (<= u |x|, u =
 * 2^-53) dilatatur, ergo valor verus semper intra est. Elementa et
 * termini ex decimalibus certis (XX digiti) correcte ad duplicem.
 * ================================================== */

#define CELLAE_DILATATIO  4.5e-16      /* > 2u per operationem */
#define CELLAE_MINIMUM    1e-300

interior Intervallum
_iv (
    duplex infra,
    duplex supra)
{
    Intervallum r;

    r.infra = infra - fabs(infra) * CELLAE_DILATATIO - CELLAE_MINIMUM;
    r.supra = supra + fabs(supra) * CELLAE_DILATATIO + CELLAE_MINIMUM;
    redde r;
}

interior Intervallum
_iv_adde (
    Intervallum x,
    Intervallum y)
{
    redde _iv(x.infra + y.infra, x.supra + y.supra);
}

interior Intervallum
_iv_subtrahe (
    Intervallum x,
    Intervallum y)
{
    redde _iv(x.infra - y.supra, x.supra - y.infra);
}

interior Intervallum
_iv_multiplica (
    Intervallum x,
    Intervallum y)
{
    duplex p1 = x.infra * y.infra;
    duplex p2 = x.infra * y.supra;
    duplex p3 = x.supra * y.infra;
    duplex p4 = x.supra * y.supra;
    duplex lo = p1;
    duplex hi = p1;

    si (p2 < lo) lo = p2;
    si (p3 < lo) lo = p3;
    si (p4 < lo) lo = p4;
    si (p2 > hi) hi = p2;
    si (p3 > hi) hi = p3;
    si (p4 > hi) hi = p4;
    redde _iv(lo, hi);
}

interior Intervallum
_iv_quadratum (
    Intervallum x)
{
    duplex a = x.infra * x.infra;
    duplex b = x.supra * x.supra;

    si (x.infra <= 0.0 && x.supra >= 0.0)
    {
        redde _iv(0.0, a > b ? a : b);
    }
    redde _iv(a < b ? a : b, a > b ? a : b);
}

/* x / y, y > 0 certe */
interior Intervallum
_iv_divide_positivo (
    Intervallum x,
    Intervallum y)
{
    duplex q1 = x.infra / y.infra;
    duplex q2 = x.infra / y.supra;
    duplex q3 = x.supra / y.infra;
    duplex q4 = x.supra / y.supra;
    duplex lo = q1;
    duplex hi = q1;

    si (q2 < lo) lo = q2;
    si (q3 < lo) lo = q3;
    si (q4 < lo) lo = q4;
    si (q2 > hi) hi = q2;
    si (q3 > hi) hi = q3;
    si (q4 > hi) hi = q4;
    redde _iv(lo, hi);
}

interior b32
_iv_continet_nullum (
    Intervallum x)
{
    redde x.infra <= 0.0 && x.supra >= 0.0;
}

interior b32
_duplex_ex (
    Algebraicus  x,
        Piscina* piscina,
         duplex* exitus)
{
    PiscinaNotatio nota    = piscina_notare(piscina);
            chorda textus  = algebraicus_ad_ostendendum(x, XX, piscina);
         character alveus[LXIV];

    si (textus.mensura == ZEPHYRUM || textus.mensura >= LXIV)
    {
        piscina_reficere(piscina, nota);
        redde FALSUM;
    }
    memcpy(alveus, textus.datum, (memoriae_index)textus.mensura);
    alveus[textus.mensura] = '\0';
    piscina_reficere(piscina, nota);
    *exitus = strtod(alveus, NIHIL);
    redde VERUM;
}

/* elementum i ut duplices (pigre); NIHIL si non convertibile (pars
 * >= ~1e43: textus ultra alveum) - semel probatum (II), deinde via
 * exacta (recensio M1: olim iudicium totum FALSUM) */
interior constans duplex*
_fluitans (
    Activatio* a,
          i32  i)
{
    si (a->fluitantia_parata[i] == II)
    {
        redde NIHIL;
    }
    si (!a->fluitantia_parata[i])
    {
        i32 j;

        per (j = ZEPHYRUM; j < IV; j++)
        {
            si (!_duplex_ex(*_pars(a->catalogus->elementa[i], j),
                a->piscina, &a->fluitantia[i * IV + j]))
            {
                a->fluitantia_parata[i] = II;
                redde NIHIL;
            }
        }
        a->fluitantia_parata[i] = I;
    }
    redde &a->fluitantia[i * IV];
}

interior Intervallum
_iv_elementi (
    duplex x)
{
    /* correcte rotundatum ex XX digitis certis: |err| <= u |x| + 1e-20 */
    redde _iv(x - 1e-19, x + 1e-19);
}

vacuum
activatio_filtrum (
     Activatio* activatio,
           b32  utere)
{
    activatio->filtrum = utere;
}

vacuum
activatio_imago (
     Activatio* activatio,
           b32  utere)
{
    activatio->imago_utere = utere;
}

vacuum
activatio_statistica (
    constans Activatio* activatio,
      CellaeStatistica* exitus)
{
    exitus->filtro      = activatio->numerus_filtro;
    exitus->exacte      = activatio->numerus_exacte;
    exitus->ligatae     = activatio->numerus_ligatae;
    exitus->imagine     = activatio->numerus_imagine;
    exitus->algebraice  = activatio->numerus_algebraice;
    exitus->puncta =
        (i64)tabula_dispersa_numerus(activatio->puncta);
}


/* ==================================================
 * Separabilitas
 * ================================================== */

#define CELLAE_LIMES_DECISIONUM 200000L

/* alvei per cellam ad k (nulli; per indices tactos purgantur) */
interior b32
_alvei_cellarum (
    Activatio* a,
          i32  k)
{
    i32 opus = k * (a->numerus_axium + I);
    i32 j;

    si (opus <= a->capacitas_cellarum)
    {
        redde VERUM;
    }
    a->visum_par = (i8*)piscina_allocare(a->piscina,
        (memoriae_index)opus);
    a->variabilis = (i32*)piscina_allocare(a->piscina,
        (memoriae_index)opus * magnitudo(i32));
    /* cella in tacta semel tantum (cum visum_par/variabilis nullum),
     * ergo numerus tactorum <= cellae ad k */
    a->tacta = (i32*)piscina_allocare(a->piscina,
        (memoriae_index)opus * magnitudo(i32));
    si (   a->visum_par == NIHIL || a->variabilis == NIHIL
        || a->tacta     == NIHIL)
    {
        redde FALSUM;
    }
    per (j = ZEPHYRUM; j < opus; j++)
    {
        a->visum_par[j]   = ZEPHYRUM;
        a->variabilis[j]  = ZEPHYRUM;
    }
    a->capacitas_cellarum = opus;
    redde VERUM;
}

/* cella regulae fixae: sector superior/inferior, axis ultima/prima */
interior i32
_cella_fixa (
    constans Cella* c,
               i32  nv,
               b32  superior,
               b32  ultima)
{
    i32 sector  = c->ligatae[ZEPHYRUM] / nv;
    i32 axis    = c->ligatae[ZEPHYRUM] % nv;
    i32 j;

    per (j = I; j < c->numerus; j++)
    {
        i32 s = c->ligatae[j] / nv;
        i32 x = c->ligatae[j] % nv;

        si (superior ? s > sector : s < sector) sector = s;
        si (ultima ? x > axis : x < axis) axis = x;
    }
    redde sector * nv + axis;
}

/* SAT (D121/D124): variabilis = pars cellae (paritas assignata); clausula
 * per punctum: aliqua cellarum eius paritatem puncti habet */
nomen structura {
             i32  numerus_clausularum;
    constans i32* volitum;
    constans i32* initium;
    constans i32* longitudo;
    constans i32* literae;
             s32* valor;                  /* -1 incertum, 0, 1 */
             i32* vestigium;
             i32  altitudo;
            long  decisiones;
} Sat;

interior b32
_sat_propaga (
    Sat* t)
{
    b32 mutatum = VERUM;

    dum (mutatum)
    {
        i32 m;

        mutatum = FALSUM;
        per (m = ZEPHYRUM; m < t->numerus_clausularum; m++)
        {
            i32 volitum  = t->volitum[m];
            s32 liber    = -(s32)I;
            i32 liberi   = ZEPHYRUM;
            b32 satis    = FALSUM;
            i32 j;

            per (j = ZEPHYRUM; j < t->longitudo[m] && !satis; j++)
            {
                i32 v = t->literae[t->initium[m] + j];

                si (t->valor[v] == (s32)volitum)
                {
                    satis = VERUM;
                } alioquin si (t->valor[v] < ZEPHYRUM)
                {
                    si (liber != (s32)v)
                    {
                        liberi++;
                    }
                    liber = (s32)v;
                }
            }
            si (satis)
            {
                perge;
            }
            si (liberi == ZEPHYRUM)
            {
                redde FALSUM;
            }
            si (liberi == I)
            {
                t->valor[liber]              = (s32)volitum;
                t->vestigium[t->altitudo++]  = (i32)liber;
                mutatum                      = VERUM;
            }
        }
    }
    redde VERUM;
}

/* 1 satisfactum, 0 non, -1 limes decisionum */
interior s32
_sat_solve (
    Sat* t)
{
    i32 nota       = t->altitudo;
    s32 eligendus  = -(s32)I;
    i32 volitum    = ZEPHYRUM;
    s32 r;
    i32 m;

    si (!_sat_propaga(t))
    {
        r = ZEPHYRUM;
        salta finis;
    }
    per (m = ZEPHYRUM; m < t->numerus_clausularum && eligendus < 0; m++)
    {
        b32 satis       = FALSUM;
        s32 candidatus  = -(s32)I;
        i32 j;

        per (j = ZEPHYRUM; j < t->longitudo[m]; j++)
        {
            i32 v = t->literae[t->initium[m] + j];

            si (t->valor[v] == (s32)t->volitum[m])
            {
                satis = VERUM;
                frange;
            }
            si (t->valor[v] < ZEPHYRUM && candidatus < 0)
            {
                candidatus = (s32)v;
            }
        }
        si (!satis)
        {
            eligendus  = candidatus;
            volitum    = t->volitum[m];
        }
    }
    si (eligendus < 0)
    {
        redde I;
    }
    si (++t->decisiones > CELLAE_LIMES_DECISIONUM)
    {
        r = -(s32)I;
        salta finis;
    }
    t->valor[eligendus]          = (s32)volitum;
    t->vestigium[t->altitudo++]  = (i32)eligendus;
    r                            = _sat_solve(t);
    si (r != ZEPHYRUM)
    {
        salta finis;
    }
    t->valor[eligendus]  = (s32)(I - volitum);
    r                    = _sat_solve(t);
finis:
    si (r != I)
    {
        dum (t->altitudo > nota)
        {
            t->valor[t->vestigium[--t->altitudo]] = -(s32)I;
        }
    }
    redde r;
}

/* vector coefficientium: pars a k independens (semel per copiam) */
nomen structura {
            s32 coefficientes[CELLAE_N_SIGNATA_MAXIMA];   /* >= VII */
            i32 paritas;          /* valor (0/1): paritas aut tabula */
            s32 orientatio;       /* summa = orientatio x repraesentans
                                    * puncti (D94; D82: +1) */
            s32  signum_fluitans;  /* signum a (0 ignotum) */
            b32  fluitans_decisus;         /* a, v != 0 et axis unica per filtrum */
            i32  axis;
            i32* candidatae;       /* axes candidatae (numerus > 0) */
            i32  numerus_candidatarum;
    Intervallum  tangens;          /* tan^2 h */
            b32  tangens_validum;  /* tangens computatum (certum) */
    Intervallum  partes[IV];       /* summa per intervalla */
            b32  partes_validae;   /* filtrum: partes computatae */
        Punctum* punctum;          /* via exacta (pigre) */
            i32  cella;            /* cella fluitans ad k currentem */
} Vector;

/* axis exacte normata ut duplices: partes vectoriae per partem
 * maximam (|.|, exacte comparatam) divisae, ergo |u| in [1, sqrt 3] et
 * XX decimales errorem RELATIVUM <= 1e-19 dant, scala axis quavis.
 * FALSUM si pars vectoria nulla aut conversio deficit. Computatio in
 * piscina (vocans reficit). */
interior b32
_axis_normata (
    Quaternio  q,
      Piscina* piscina,
       duplex* u)
{
    i32 optima = ZEPHYRUM;
    i32 m;

    per (m = I; m < IV; m++)
    {
        constans Algebraicus* x = _pars(q, m);
                         s32  signum;

        si (algebraicus_est_nullum(*x))
        {
            perge;
        }
        si (optima == ZEPHYRUM)
        {
            optima = m;
            perge;
        }
        si (!algebraicus_compara(algebraicus_multiplica(*x, *x,
            piscina),
            algebraicus_multiplica(*_pars(q, optima), *_pars(q, optima),
            piscina), piscina, &signum))
        {
            redde FALSUM;
        }
        si (signum > ZEPHYRUM)
        {
            optima = m;
        }
    }
    si (optima == ZEPHYRUM)
    {
        redde FALSUM;
    }
    u[ZEPHYRUM] = 0.0;
    per (m = I; m < IV; m++)
    {
        Algebraicus quotiens;

        si (   !algebraicus_divide(*_pars(q, m), *_pars(q, optima),
                piscina, &quotiens)
            || !_duplex_ex(quotiens, piscina, &u[m]))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* intervalla axium et normarum (semel per activationem). Axes ante
 * conversionem normatae (_axis_normata; recensio H1: axes parvae olim
 * in XX decimalibus directionem falsam aut NaN dabant, maximum verum
 * praetermissum). Normatio deficiens aut |u|^2 non certe positivum:
 * axes_certae FALSUM, filtrum axes non eligit (via exacta, axes
 * omnes); FALSUM solum si allocatio. */
interior b32
_axes_intervalla (
    Activatio* a)
{
    i32 j;

    si (a->axes_intervalla != NIHIL)
    {
        redde VERUM;
    }
    a->axes_intervalla = (Intervallum*)piscina_allocare(a->piscina,
        (memoriae_index)a->numerus_axium * IV * magnitudo(Intervallum));
    a->axes_unitae = (duplex*)piscina_allocare(a->piscina,
        (memoriae_index)a->numerus_axium * III * magnitudo(duplex));
    a->valores_axium = (Intervallum*)piscina_allocare(a->piscina,
        (memoriae_index)a->numerus_axium * magnitudo(Intervallum));
    a->reliquae = (i32*)piscina_allocare(a->piscina,
        (memoriae_index)a->numerus_axium * magnitudo(i32));
    si (   a->axes_intervalla == NIHIL || a->axes_unitae == NIHIL
        || a->valores_axium   == NIHIL || a->reliquae == NIHIL)
    {
        redde FALSUM;
    }
    a->axes_certae = VERUM;
    per (j = ZEPHYRUM; j < a->numerus_axium; j++)
    {
                duplex  u[IV];
                duplex  norma;
           Intervallum* x     = &a->axes_intervalla[j * IV];
        PiscinaNotatio  nota  = piscina_notare(a->piscina);
                   b32  normata;

        /* ex axe ipso (axes externi elementa catalogi non sunt) */
        normata = _axis_normata(a->axes[j], a->piscina, u);
        piscina_reficere(a->piscina, nota);
        si (!normata)
        {
            a->axes_certae = FALSUM;
            redde VERUM;
        }
        x[ZEPHYRUM]  = _iv_elementi(u[I]);
        x[I]         = _iv_elementi(u[II]);
        x[II]        = _iv_elementi(u[III]);
        x[III]      = _iv_adde(_iv_adde(_iv_quadratum(x[ZEPHYRUM]),
            _iv_quadratum(x[I])), _iv_quadratum(x[II]));
        norma = sqrt(u[I] * u[I] + u[II] * u[II] + u[III] * u[III]);
        si (!(x[III].infra > 0.0) || !(norma > 0.0))
        {
            a->axes_certae = FALSUM;
            redde VERUM;
        }
        a->axes_unitae[j * III]       = u[I] / norma;
        a->axes_unitae[j * III + I]   = u[II] / norma;
        a->axes_unitae[j * III + II]  = u[III] / norma;
    }
    redde VERUM;
}

/* pars k-independens: partes, axis, tan^2 h per intervalla */
interior b32
_vector_parare (
       Activatio* a,
    constans i32* pondera,
             i32  n,
          Vector* x,
         Piscina* opus)
{
    Intervallum  partes[IV];
    Intervallum* valores;
         duplex  optimum_infra  = -1.0;
            s32  optimus        = -(s32)I;
            i32  j;
            i32  m;

    x->fluitans_decisus      = FALSUM;
    x->numerus_candidatarum  = ZEPHYRUM;
    x->candidatae            = NIHIL;
    x->punctum               = NIHIL;
    x->orientatio            = I;
    x->signum_fluitans       = ZEPHYRUM;
    x->partes_validae        = FALSUM;
    x->tangens_validum       = FALSUM;
    si (!a->filtrum)
    {
        redde VERUM;
    }
    per (j = ZEPHYRUM; j < IV; j++)
    {
        partes[j].infra = 0.0;
        partes[j].supra = 0.0;
    }
    per (j = ZEPHYRUM; j < n; j++)
    {
        constans duplex* e;

        si (x->coefficientes[j] == ZEPHYRUM)
        {
            perge;
        }
        e = _fluitans(a, pondera[j]);
        si (e == NIHIL)
        {
            redde VERUM;               /* extra duplices: exacte */
        }
        per (m = ZEPHYRUM; m < IV; m++)
        {
            partes[m] = x->coefficientes[j] > ZEPHYRUM
                ? _iv_adde(partes[m], _iv_elementi(e[m]))
                : _iv_subtrahe(partes[m], _iv_elementi(e[m]));
        }
    }
    per (m = ZEPHYRUM; m < IV; m++)
    {
        x->partes[m] = partes[m];
    }
    x->partes_validae = VERUM;
    si (   (_iv_continet_nullum(partes[I])
        && _iv_continet_nullum(partes[II])
        && _iv_continet_nullum(partes[III]))
        || _iv_continet_nullum(partes[ZEPHYRUM]))
    {
        redde VERUM;                   /* summa realis/nulla/a = 0: exacte */
    }
    x->signum_fluitans = partes[ZEPHYRUM].infra
        > 0.0 ? (s32)I : -(s32)I;
    {
        /* a^2 > 0 certe (a 0 non continet; nisi underflow) */
        Intervallum a2 = _iv_quadratum(partes[ZEPHYRUM]);

        si (a2.infra > 0.0)
        {
            x->tangens = _iv_divide_positivo(_iv_adde(_iv_adde(
                _iv_quadratum(partes[I]), _iv_quadratum(partes[II])),
                _iv_quadratum(partes[III])), a2);
            x->tangens_validum = VERUM;
        }
    }
    si (!_axes_intervalla(a))
    {
        redde FALSUM;
    }
    si (!a->axes_certae)
    {
        redde VERUM;                   /* axes incertae: exacte */
    }
    /* alvei activationis (intra vocationem solum; nulla reentrantia) */
    valores = a->valores_axium;
    {
        /* gradus I: duplices simplices f_j = (v . u_j/|u_j|)^2 (v medium);
         * |f_j - verum_j| <= delta/2 certe, ergo axis cum f_j < F - delta
         * certe infra maximum verum (F = max f). Gradus II: intervalla
         * solis reliquis. */
        duplex  medium[III];
        duplex  latitudo = 0.0;
        duplex  norma_v;
        duplex  maximum_f = -1.0;
        duplex  delta;
           i32* reliquae            = a->reliquae;
           i32  numerus_reliquarum  = ZEPHYRUM;

        per (m = ZEPHYRUM; m < III; m++)
        {
            duplex dimidia = 0.5 * (partes[m + I].supra - partes[m
                + I].infra);

            medium[m] = 0.5 * (partes[m + I].infra + partes[m
                + I].supra);
            si (dimidia > latitudo) latitudo = dimidia;
        }
        norma_v = sqrt(medium[0] * medium[0] + medium[1] * medium[1]
            + medium[2] * medium[2]) + 1.8 * latitudo;
        /* error scalaris <= sqrt3 latitudo + 1e-15 |v|; quadrati <= 2 |v|
         * error + error^2; dilatatum generose */
        delta = 4.0 * (1.8 * latitudo
            + 1e-15 * norma_v) * (2.0 * norma_v
            + 1.8 * latitudo + 1e-15 * norma_v)
            + 1e-12 * norma_v * norma_v
            + 1e-300;
        per (j = ZEPHYRUM; j < a->numerus_axium; j++)
        {
            constans duplex* u = &a->axes_unitae[j * III];
                     duplex  d = medium[0] * u[0] + medium[1] * u[1]
                         + medium[2] * u[2];

            valores[j].infra = d * d;
            si (valores[j].infra > maximum_f) maximum_f =
                                                  valores[j].infra;
        }
        per (j = ZEPHYRUM; j < a->numerus_axium; j++)
        {
            /* NaN manet (numquam certe infra) */
            si (!(valores[j].infra < maximum_f - delta))
            {
                reliquae[numerus_reliquarum++] = j;
            }
        }
        per (m = ZEPHYRUM; m < numerus_reliquarum; m++)
        {
            constans Intervallum* u =
                &a->axes_intervalla[reliquae[m] * IV];
            Intervallum scalare = _iv_adde(_iv_adde(_iv_multiplica(
                partes[I], u[ZEPHYRUM]), _iv_multiplica(partes[II],
                u[I])),
                _iv_multiplica(partes[III], u[II]));

            valores[reliquae[m]] = _iv_divide_positivo(_iv_quadratum(
                scalare), u[III]);
            si (valores[reliquae[m]].infra > optimum_infra)
            {
                optimum_infra  = valores[reliquae[m]].infra;
                optimus        = (s32)reliquae[m];
            }
        }
        /* candidatae crescentes: reliquae (crescentes) quarum supra >=
         * infra optimi; in loco compactantur, deinde in opus magnitudine
         * exacta transcribuntur (vector eas post vocationem tenet) */
        per (m = ZEPHYRUM; m < numerus_reliquarum; m++)
        {
            si (!(valores[reliquae[m]].supra < optimum_infra))
            {
                reliquae[x->numerus_candidatarum++] = reliquae[m];
            }
        }
        si (x->numerus_candidatarum > ZEPHYRUM)
        {
            x->candidatae = (i32*)piscina_allocare(opus,
                (memoriae_index)x->numerus_candidatarum * magnitudo(i32));
            si (x->candidatae == NIHIL)
            {
                redde FALSUM;
            }
            memcpy(x->candidatae, reliquae, (memoriae_index)
                x->numerus_candidatarum * magnitudo(i32));
        }
    }
    /* decisus solum cum axis vera inventa (optimus >= 0; olim -1 ->
     * cella extra alveum) et tan^2 h certum */
    si (   x->numerus_candidatarum == I && optimus >= ZEPHYRUM
        && x->tangens_validum)
    {
        x->fluitans_decisus  = VERUM;
        x->axis              = (i32)optimus;
    }
    redde VERUM;
}

/* in tabula combinationum: punctum et orientatio summae combinationis
 * canonicae (coefficiens primus +1) ad repraesentantem puncti */
nomen structura {
    Punctum* punctum;
        s32  orientatio;
} Combinatio;

/* summa exacta vectoris (numeri algebraici, in opus) */
interior b32
_summa_exacta (
          Activatio* a,
       constans i32* pondera,
                i32  n,
    constans Vector* x,
            Piscina* opus,
          Quaternio* exitus)
{
    i32 j;

    si (!quaternio_nullum(a->catalogus->anulus, opus, exitus))
    {
        redde FALSUM;
    }
    per (j = ZEPHYRUM; j < n; j++)
    {
        Quaternio q = a->catalogus->elementa[pondera[j]];

        si (x->coefficientes[j] == ZEPHYRUM)
        {
            perge;
        }
        si (!(x->coefficientes[j] > ZEPHYRUM ? quaternio_adde(*exitus,
            q,
            opus, exitus) : quaternio_subtrahe(*exitus, q, opus,
            exitus)))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* punctum vectoris per imaginem integram: summa = additiones s64,
 * clavis canonica; summa algebraica solum si punctum novum */
interior b32
_vector_punctum_imagine (
       Activatio* a,
    constans i32* pondera,
             i32  n,
          Vector* x,
         Piscina* opus)
{
       s64  t[VIII];
        i8  octeti[CELLAE_IMAGO_CLAVIS];
       s32  epsilon;
    chorda  clavis;
    vacuum* inventum = NIHIL;
       i32  j;
       i32  m;

    per (m = ZEPHYRUM; m < VIII; m++)
    {
        t[m] = 0;
    }
    per (j = ZEPHYRUM; j < n; j++)
    {
        constans s64* e = &a->imago[pondera[j] * VIII];

        si (x->coefficientes[j] > ZEPHYRUM)
        {
            per (m = ZEPHYRUM; m < VIII; m++)
            {
                t[m] += e[m];
            }
        } alioquin si (x->coefficientes[j] < ZEPHYRUM)
        {
            per (m = ZEPHYRUM; m < VIII; m++)
            {
                t[m] -= e[m];
            }
        }
    }
    clavis = _imago_clavis(t, octeti, &epsilon);
    a->numerus_imagine++;
    si (tabula_dispersa_invenire(a->puncta, clavis, &inventum))
    {
        x->punctum = (Punctum*)inventum;
    } alioquin
    {
        Quaternio s;

        si (   !_summa_exacta(a, pondera, n, x, opus, &s)
            || !_punctum_imaginis(a, s, clavis, epsilon, opus,
                x->numerus_candidatarum
                    > ZEPHYRUM ? x->candidatae : NIHIL,
                x->numerus_candidatarum, &x->punctum))
        {
            redde FALSUM;
        }
    }
    x->orientatio = a->cella == CELLAE_CELLA_D94
        ? epsilon * x->punctum->relatio : (s32)I;
    redde VERUM;
}

/* punctum exactum vectoris: per imaginem integram si adest, aliter per
 * combinationem canonicam (eadem combinatio, idem punctum) aut summam
 * exactam */
interior b32
_vector_punctum (
       Activatio* a,
    constans i32* pondera,
             i32  n,
          Vector* x,
         Piscina* opus)
{
    /* clavis binaria: '#' + per pondus IV octeti, +-(index + 1)
     * signatum
     * (ordine indicum, signo primi +1); in acervo, transcribitur solum
     * cum inseritur */
           i8  clavis_octeti[CELLAE_N_SIGNATA_MAXIMA * IV + I];
       chorda  clavis;
       vacuum* inventum = NIHIL;
          s32  primum;
          i32  ordo[CELLAE_N_SIGNATA_MAXIMA];
          i32  longitudo = ZEPHYRUM;
          i32  j;
          i32  u;

    si (x->punctum != NIHIL)
    {
        redde VERUM;
    }
    si (a->imago != NIHIL && a->imago_utere)
    {
        redde _vector_punctum_imagine(a, pondera, n, x, opus);
    }
    a->numerus_algebraice++;
    per (j = ZEPHYRUM; j < n; j++)
    {
        si (x->coefficientes[j] != ZEPHYRUM)
        {
            ordo[longitudo++] = j;
        }
    }
    per (j = I; j < longitudo; j++)
    {
        i32 w = ordo[j];
        s32 l = (s32)j - I;

        dum (l >= ZEPHYRUM && pondera[ordo[l]] > pondera[w])
        {
            ordo[l + I] = ordo[l];
            l--;
        }
        ordo[l + I] = w;
    }
    primum = longitudo > ZEPHYRUM ? x->coefficientes[ordo[ZEPHYRUM]]
        : (s32)I;
    clavis_octeti[ZEPHYRUM] = (i8)'#';
    per (u = ZEPHYRUM; u < longitudo; u++)
    {
        s32 valor = (s32)(pondera[ordo[u]] + I);
        i32 bits;

        si (x->coefficientes[ordo[u]] * primum < ZEPHYRUM)
        {
            valor = -valor;
        }
        bits                             = (i32)valor;
        clavis_octeti[I + u * IV]        = (i8)(bits & 0xFFu);
        clavis_octeti[I + u * IV + I]    = (i8)((bits >> 8) & 0xFFu);
        clavis_octeti[I + u * IV + II]   = (i8)((bits >> 16) & 0xFFu);
        clavis_octeti[I + u * IV + III]  = (i8)((bits >> 24) & 0xFFu);
    }
    clavis = chorda_ex_buffer(clavis_octeti, (i32)(I + longitudo * IV));
    si (tabula_dispersa_invenire(a->combinationes, clavis, &inventum))
    {
        x->punctum = ((Combinatio*)inventum)->punctum;
        /* summa nulla: s = -s, orientatio nulla (semper +1) - aliter
         * larvae oppositae eiusdem combinationis (relatio signata)
         * puncta diversa viderentur */
        x->orientatio = x->punctum->genus == GENUS_NULLUM ? (s32)I
            : primum * ((Combinatio*)inventum)->orientatio;
        redde VERUM;
    }
    {
        Quaternio s;

        si (!_summa_exacta(a, pondera, n, x, opus, &s))
        {
            redde FALSUM;
        }
        x->punctum = _punctum(a, s, opus, x->numerus_candidatarum
            > ZEPHYRUM ? x->candidatae : NIHIL,
            x->numerus_candidatarum);
        x->orientatio = I;
        si (   a->cella == CELLAE_CELLA_D94
            && !_orientatio(s, opus, &x->orientatio))
        {
            redde FALSUM;
        }
    }
    {
        Combinatio* nova = (Combinatio*)piscina_allocare(
            a->piscina_combinationum, magnitudo(Combinatio));

        si (x->punctum == NIHIL || nova == NIHIL)
        {
            redde FALSUM;
        }
        nova->punctum     = x->punctum;
        nova->orientatio  = primum * x->orientatio;
        si (!tabula_dispersa_inserere(a->combinationes,
            chorda_transcribere(clavis, a->piscina_combinationum),
            nova))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* cella vectoris ad k: per filtrum si sector stricte decisus, aliter
 * exacte */
interior b32
_vector_cella (
       Activatio* a,
    constans i32* pondera,
             i32  n,
          Vector* x,
             i32  k,
         Piscina* opus,
           Cella* exitus)
{
    si (x->fluitans_decisus)
    {
        Termini* termini  = _termini(a, k);
            i32  sector   = ZEPHYRUM;
            b32  decisus  = VERUM;
            s32  m;

        si (termini == NIHIL)
        {
            redde FALSUM;
        }
        si (   a->cella == CELLAE_CELLA_D94
            && x->signum_fluitans < ZEPHYRUM)
        {
            /* D94, a < 0: floor(k/2) + #{m' : tan^2(m' pi/k) >=
             * tan^2 h}, a maximo deorsum; aequalitas numquam per
             * filtrum */
            sector = (i32)(k / II);
            per (m = (s32)termini->numerus - (s32)I; m >= 0 && decisus;
                m--)
            {
                     duplex t = termini->fluitantes[m];
                Intervallum terminus = _iv(t * (1.0 - 1e-15) - 1e-19,
                    t * (1.0 + 1e-15) + 1e-19);

                si (terminus.infra > x->tangens.supra)
                {
                    sector++;
                } alioquin si (terminus.supra < x->tangens.infra)
                {
                    frange;
                } alioquin
                {
                    decisus = FALSUM;
                }
            }
        }
        alioquin per (m = ZEPHYRUM; m < (s32)termini->numerus
                     && decisus;
                     m++)
                 {
                 duplex t = termini->fluitantes[m];
            Intervallum terminus = _iv(t * (1.0 - 1e-15) - 1e-19,
                t * (1.0 + 1e-15) + 1e-19);

            si (x->tangens.infra > terminus.supra)
            {
                sector = (i32)m + I;
            } alioquin si (x->tangens.supra >= terminus.infra)
            {
                decisus = FALSUM;
            }
                 }
        si (decisus)
        {
            x->cella = sector * (a->numerus_axium + I)
                + x->axis;
            exitus->regula   = x->cella;
            exitus->numerus  = I;
            exitus->ligatae  = &x->cella;
            a->numerus_filtro++;
            redde VERUM;
        }
    }
    si (!_vector_punctum(a, pondera, n, x, opus))
    {
        redde FALSUM;
    }
    {
        /* D94: signum a summae = orientatio (repraesentans a > 0),
         * nisi a nullus */
        s32 signum = (   x->punctum->genus == GENUS_NULLUM
                      || x->punctum->genus == GENUS_NULLA)
            ? ZEPHYRUM : x->orientatio;

        si (!_cella_puncti(a, x->punctum, k, signum, x->tangens_validum
            ? &x->tangens : NIHIL, exitus))
        {
            redde FALSUM;
        }
    }
    a->numerus_exacte++;
    si (exitus->numerus > I)
    {
        a->numerus_ligatae++;
    }
    redde VERUM;
}

/* separabilitas ad unum k (vectores parati) */
/* literae SAT in alveo activationis crescente (duplicatur; piscina non
 * liberat, ergo summa <= II x maxima necessitas) */
interior b32
_literae_capere (
    Activatio* a,
          i32  necessitas)
{
    i32  capacitas;
    i32* nova;

    si (necessitas <= a->capacitas_literarum)
    {
        redde VERUM;
    }
    capacitas = a->capacitas_literarum * II;
    si (capacitas < necessitas) capacitas = necessitas;
    si (capacitas < LXIV) capacitas = LXIV;    /* parvum: crescentia probatur */
    nova = (i32*)piscina_allocare(a->piscina, (memoriae_index)capacitas
        * magnitudo(i32));
    si (nova == NIHIL)
    {
        redde FALSUM;
    }
    si (a->capacitas_literarum > ZEPHYRUM)
    {
        memcpy(nova, a->literae, (memoriae_index)a->capacitas_literarum
            * magnitudo(i32));
    }
    a->literae              = nova;
    a->capacitas_literarum  = capacitas;
    redde VERUM;
}

/* cella vectoris v ad k, per memoriam (numerus 0 = nondum) si data:
 * modi eiusdem k cellas semel computant (cellae II T4). Cella
 * memorata valet intra k: ligatae in x->cella aut in puncto. */
interior b32
_cella_vectoris (
       Activatio* a,
    constans i32* pondera,
             i32  n,
          Vector* vectores,
             i32  v,
             i32  k,
           Cella* memoria,
         Piscina* opus,
           Cella* exitus)
{
    si (memoria != NIHIL && memoria[v].numerus > ZEPHYRUM)
    {
        *exitus = memoria[v];
        redde VERUM;
    }
    si (!_vector_cella(a, pondera, n, &vectores[v], k, opus, exitus))
    {
        redde FALSUM;
    }
    si (memoria != NIHIL)
    {
        memoria[v] = *exitus;
    }
    redde VERUM;
}

interior b32
_separat_ad_k (
       Activatio* a,
    constans i32* pondera,
             i32  n,
          Vector* vectores,
             i32  numerus,
             i32  k,
             i32  modus,
           Cella* memoria,             /* NIHIL: sine memoria */
         Piscina* opus,
             b32* exitus)
{
          i32  nv                = a->numerus_axium + I;
          i32* tacta;
          i32  numerus_tactorum  = ZEPHYRUM;
          i32  v;
          i32  j;
          b32  separat           = VERUM;
        Cella* cellae;

    si (!_alvei_cellarum(a, k))
    {
        redde FALSUM;
    }
    cellae = (Cella*)piscina_allocare(opus, (memoriae_index)numerus
        * magnitudo(Cella));
    tacta = a->tacta;
    si (cellae == NIHIL)
    {
        redde FALSUM;
    }
    si (modus != CELLAE_POSSIBILIS)
    {
        per (v = ZEPHYRUM; v < numerus && separat; v++)
        {
                     i32  unica[I];
            constans i32* lista      = unica;
                     i32  longitudo  = I;

            si (!_cella_vectoris(a, pondera, n, vectores, v, k, memoria,
                opus, &cellae[v]))
            {
                redde FALSUM;
            }
            si (modus == CELLAE_REGULA)
            {
                unica[ZEPHYRUM] = cellae[v].regula;
            } alioquin si (modus == CELLAE_ROBUSTA)
            {
                lista      = cellae[v].ligatae;
                longitudo  = cellae[v].numerus;
            } alioquin
            {
                unica[ZEPHYRUM] = _cella_fixa(&cellae[v], nv,
                    (b32)((modus - III) / II), (b32)((modus - III)
                        % II));
            }
            per (j = ZEPHYRUM; j < longitudo && separat; j++)
            {
                i32 cella = lista[j];

                si (a->visum_par[cella] == ZEPHYRUM)
                {
                    tacta[numerus_tactorum++] = cella;
                }
                si (a->visum_par[cella]
                    & (I << (I - vectores[v].paritas)))
                {
                    separat = FALSUM;
                }
                a->visum_par[cella] = (i8)(a->visum_par[cella]
                    | (I << vectores[v].paritas));
            }
        }
        per (j = ZEPHYRUM; j < numerus_tactorum; j++)
        {
            a->visum_par[tacta[j]] = ZEPHYRUM;
        }
        *exitus = separat;
        redde VERUM;
    }
    /* possibilis: punctum exactum paritatem unam habet; cella fluitans
     * (sine paritate) clausulam unitariam dat */
    {
        Sat  t;
        i32* volitum = (i32*)piscina_allocare(opus,
            (memoriae_index)numerus * magnitudo(i32));
        i32* initium = (i32*)piscina_allocare(opus,
            (memoriae_index)numerus * magnitudo(i32));
        i32* longitudo = (i32*)piscina_allocare(opus,
            (memoriae_index)numerus * magnitudo(i32));
        i32 clausulae          = ZEPHYRUM;
        i32 numerus_literarum  = ZEPHYRUM;
        i32 variabiles         = ZEPHYRUM;
        s32 r                  = I;

        a->visitatio++;
        per (v = ZEPHYRUM; v < numerus && separat; v++)
        {
            Cella c;

            si (!_cella_vectoris(a, pondera, n, vectores, v, k, memoria,
                opus, &c))
            {
                redde FALSUM;
            }
            si (c.numerus > I || vectores[v].punctum != NIHIL)
            {
                Punctum* p = vectores[v].punctum;
                    /* D94: s et -s puncta diversa (orientatio) */
                    b32 negatum = a->cella == CELLAE_CELLA_D94
                        && vectores[v].orientatio < ZEPHYRUM;
                    i32* signum_v = p == NIHIL ? NIHIL : negatum
                        ? &p->signum_visitationis_negati
                        : &p->signum_visitationis;
                    i32* paritas_v = p == NIHIL ? NIHIL : negatum
                        ? &p->paritas_visitationis_negati
                        : &p->paritas_visitationis;

                si (p != NIHIL && *signum_v == a->visitatio)
                {
                    si (*paritas_v != vectores[v].paritas)
                    {
                        separat = FALSUM;
                    }
                    perge;
                }
                si (p != NIHIL)
                {
                    *signum_v   = a->visitatio;
                    *paritas_v  = vectores[v].paritas;
                }
            }
            si (!_literae_capere(a, numerus_literarum + c.numerus))
            {
                redde FALSUM;
            }
            volitum[clausulae]    = vectores[v].paritas;
            initium[clausulae]    = numerus_literarum;
            longitudo[clausulae]  = c.numerus;
            per (j = ZEPHYRUM; j < c.numerus; j++)
            {
                i32 cella = c.ligatae[j];

                si (a->variabilis[cella] == ZEPHYRUM)
                {
                    a->variabilis[cella]       = ++variabiles;
                    tacta[numerus_tactorum++]  = cella;
                }
                a->literae[numerus_literarum++] = a->variabilis[cella]
                    - I;
            }
            clausulae++;
        }
        si (separat)
        {
            t.numerus_clausularum  = clausulae;
            t.volitum              = volitum;
            t.initium              = initium;
            t.longitudo            = longitudo;
            t.literae              = a->literae;
            t.valor = (s32*)piscina_allocare(opus, (memoriae_index)
                (variabiles + I) * magnitudo(s32));
            t.vestigium = (i32*)piscina_allocare(opus, (memoriae_index)
                (variabiles + I) * magnitudo(i32));
            t.altitudo    = ZEPHYRUM;
            t.decisiones  = 0L;
            per (j = ZEPHYRUM; j < variabiles; j++)
            {
                t.valor[j] = -(s32)I;
            }
            r = _sat_solve(&t);
        }
        per (j = ZEPHYRUM; j < numerus_tactorum; j++)
        {
            a->variabilis[tacta[j]] = ZEPHYRUM;
        }
        si (r < ZEPHYRUM)
        {
            a->limes_attactus = VERUM;
            redde FALSUM;              /* limes decisionum: indecisum */
        }
        *exitus = separat && r == I;
        redde VERUM;
    }
}

/* copia ponderum contra scalam k ordine: *k_primus = primus k qui
 * separat (0 nullus). Pars a k independens semel. */
interior b32
_separat_scala (
       Activatio* a,
    constans i32* pondera,
             i32  n,
    constans i32* scala,
             i32  numerus_k,
             i32  modus,
         Piscina* opus,
             i32* k_primus)
{
       i32  vectores_omnes  = I;
       i32  numerus         = ZEPHYRUM;
    Vector* vectores;
       i32  v;
       i32  j;
       i32  index_k;

    *k_primus = ZEPHYRUM;
    per (j = ZEPHYRUM; j < n; j++)
    {
        vectores_omnes *= III;
    }
    vectores = (Vector*)piscina_allocare(opus,
        (memoriae_index)vectores_omnes * magnitudo(Vector));
    si (vectores == NIHIL)
    {
        redde FALSUM;
    }
    /* vectores plicati: coefficiens primus non nullus +1 (et nullus) */
    per (v = ZEPHYRUM; v < vectores_omnes; v++)
    {
        Vector* x        = &vectores[numerus];
           i32  r        = v;
           b32  primus   = VERUM;
           b32  negatus  = FALSUM;

        x->paritas = ZEPHYRUM;
        per (j = ZEPHYRUM; j < n && !negatus; j++)
        {
            i32 digitus = r % III;

            r /= III;
            x->coefficientes[j] = digitus == ZEPHYRUM ? ZEPHYRUM
                : digitus == I ? (s32)I : -(s32)I;
            si (digitus == ZEPHYRUM)
            {
                perge;
            }
            si (primus && digitus == II)
            {
                negatus = VERUM;
                perge;
            }
            primus      = FALSUM;
            x->paritas  ^= I;
        }
        si (negatus)
        {
            perge;
        }
        si (!_vector_parare(a, pondera, n, x, opus))
        {
            redde FALSUM;
        }
        numerus++;
    }
    per (index_k = ZEPHYRUM; index_k < numerus_k; index_k++)
    {
        b32 verdictum = FALSUM;

        si (!_separat_ad_k(a, pondera, n, vectores, numerus,
            scala[index_k], modus, NIHIL, opus, &verdictum))
        {
            redde FALSUM;
        }
        si (verdictum)
        {
            *k_primus = scala[index_k];
            redde VERUM;
        }
    }
    redde VERUM;
}

interior b32
_separat_validum (
    constans Activatio* a,
          constans i32* pondera,
                   i32  n,
                   i32  modus)
{
    i32 j;
    i32 l;

    /* encodatio antipodalis: cella combinata (D82) sola */
    si (   n        == ZEPHYRUM || n > VII || modus > CELLAE_FIXA(I, I)
        || a->cella != CELLAE_CELLA_D82)
    {
        redde FALSUM;
    }
    per (j = ZEPHYRUM; j < n; j++)
    {
        si (pondera[j] >= a->catalogus->numerus)
        {
            redde FALSUM;
        }
        /* pondera distincta (indices catalogi; recensio P2) */
        per (l = ZEPHYRUM; l < j; l++)
        {
            si (pondera[l] == pondera[j])
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}

/* separatio ad k unum in opere dato (notatur, reficitur) */
interior b32
_separat_unum (
       Activatio* a,
    constans i32* pondera,
             i32  n,
             i32  k,
             i32  modus,
         Piscina* opus,
             b32* exitus)
{
    PiscinaNotatio nota      = piscina_notare(opus);
               i32 k_primus  = ZEPHYRUM;
               b32 bene;

    si (k < I || !_separat_validum(a, pondera, n, modus))
    {
        redde FALSUM;
    }
    bene = _separat_scala(a, pondera, n, &k, I, modus, opus, &k_primus);
    piscina_reficere(opus, nota);
    si (bene)
    {
        *exitus = k_primus != ZEPHYRUM;
    }
    redde bene;
}

b32
activatio_separat (
       Activatio* activatio,
    constans i32* pondera,
             i32  n,
             i32  k,
             i32  modus,
             b32* exitus)
{
    Piscina* opus;
        b32  bene;

    si (k < I || !_separat_validum(activatio, pondera, n, modus))
    {
        redde FALSUM;
    }
    opus = piscina_generare_dynamicum("cellae_separatio",
        (memoriae_index)65536);
    si (opus == NIHIL)
    {
        redde FALSUM;
    }
    bene = _separat_unum(activatio, pondera, n, k, modus, opus, exitus);
    piscina_destruere(opus);
    redde bene;
}


/* ==================================================
 * Encodatio signata (cellae II, T3): summa = sum +-q_i (bitum i larvae:
 * + si 1), tabula veritatis super 2^n larvas
 * ================================================== */

interior b32
_iudicium_validum (
    constans Activatio* a,
          constans i32* pondera,
                   i32  n,
          constans i32* scala_k,
                   i32  numerus_k,
           constans i8* tabula)
{
    i32 j;
    i32 l;

    si (   n       == ZEPHYRUM || n > CELLAE_N_SIGNATA_MAXIMA
        || pondera == NIHIL
        || scala_k == NIHIL || numerus_k == ZEPHYRUM || tabula == NIHIL)
    {
        redde FALSUM;
    }
    per (j = ZEPHYRUM; j < numerus_k; j++)
    {
        si (scala_k[j] < I)
        {
            redde FALSUM;
        }
    }
    per (j = ZEPHYRUM; j < (i32)(I << n); j++)
    {
        si (tabula[j] > I)
        {
            redde FALSUM;
        }
    }
    per (j = ZEPHYRUM; j < n; j++)
    {
        si (pondera[j] >= a->catalogus->numerus)
        {
            redde FALSUM;
        }
        per (l = ZEPHYRUM; l < j; l++)
        {
            si (pondera[l] == pondera[j])
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}

/* summae v et w certe diversae per intervalla (D82: et v != -w) */
interior b32
_disiunctae (
    constans Activatio* a,
       constans Vector* v,
       constans Vector* w)
{
    b32 directa  = FALSUM;
    b32 negata   = FALSUM;
    i32 m;

    si (!v->partes_validae || !w->partes_validae)
    {
        redde FALSUM;
    }
    per (m = ZEPHYRUM; m < IV; m++)
    {
        directa = directa || v->partes[m].supra < w->partes[m].infra
            || w->partes[m].supra < v->partes[m].infra;
        negata = negata || v->partes[m].supra < -w->partes[m].supra
            || -w->partes[m].infra < v->partes[m].infra;
    }
    redde a->cella == CELLAE_CELLA_D94 ? directa : directa && negata;
}

/* concursus: duae larvae valoris diversi, punctum exactum idem (D94:
 * et orientatio eadem, i.e. summa eadem; D82: summa eadem aut opposita,
 * quas cella plicata non distinguit). Ab k independens: cella eadem ad
 * omne k, ergo nullus modus ullo k separat. Paria intervallis disiuncta
 * sine via exacta praetereuntur. */
interior b32
_concursus (
       Activatio* a,
    constans i32* pondera,
             i32  n,
          Vector* vectores,
             i32  numerus,
         Piscina* opus,
             b32* exitus)
{
    i32 v;
    i32 w;

    *exitus = FALSUM;
    per (v = ZEPHYRUM; v < numerus; v++)
    {
        per (w = v + I; w < numerus; w++)
        {
            si (   vectores[v].paritas == vectores[w].paritas
                || _disiunctae(a, &vectores[v], &vectores[w]))
            {
                perge;
            }
            si (   (vectores[v].punctum == NIHIL
                && !_vector_punctum(a, pondera, n, &vectores[v], opus))
                || (vectores[w].punctum == NIHIL
                && !_vector_punctum(a, pondera, n, &vectores[w], opus)))
            {
                redde FALSUM;
            }
            si (   vectores[v].punctum == vectores[w].punctum
                && (   a->cella != CELLAE_CELLA_D94
                    || vectores[v].orientatio
                        == vectores[w].orientatio))
            {
                *exitus = VERUM;
                redde VERUM;
            }
        }
    }
    redde VERUM;
}

interior b32
_iudica_intra (
          Activatio* a,
       constans i32* pondera,
                i32  n,
       constans i32* scala_k,
                i32  numerus_k,
        constans i8* tabula,
            Piscina* opus,
           Iudicium* exitus)
{
       i32  numerus = (i32)(I << n);
    Vector* vectores;
       i32  v;
       i32  j;
       i32  index_k;
       b32  limes_ullo_k = FALSUM;

    vectores = (Vector*)piscina_allocare(opus, (memoriae_index)numerus
        * magnitudo(Vector));
    si (vectores == NIHIL)
    {
        redde FALSUM;
    }
    per (v = ZEPHYRUM; v < numerus; v++)
    {
        per (j = ZEPHYRUM; j < n; j++)
        {
            vectores[v].coefficientes[j] = ((v >> j) & I) ? (s32)I
                : -(s32)I;
        }
        vectores[v].paritas = (i32)tabula[v];
        si (!_vector_parare(a, pondera, n, &vectores[v], opus))
        {
            redde FALSUM;
        }
    }
    exitus->regula      = FALSUM;
    exitus->robusta     = FALSUM;
    exitus->possibilis  = FALSUM;
    exitus->ligata      = FALSUM;
    exitus->concursus   = FALSUM;
    per (index_k = ZEPHYRUM; index_k < numerus_k; index_k++)
    {
          i32  k        = scala_k[index_k];
          b32  regula   = FALSUM;
          b32  robusta  = FALSUM;
          b32  possibilis;
        Cella* memoria = (Cella*)piscina_allocare(opus,
            (memoriae_index)numerus * magnitudo(Cella));

        si (memoria == NIHIL)
        {
            redde FALSUM;
        }
        per (v = ZEPHYRUM; v < numerus; v++)
        {
            memoria[v].numerus = ZEPHYRUM;
        }
        /* ligata: aliqua larva ad aliquod k plus quam unam cellam */
        per (v = ZEPHYRUM; v < numerus && !exitus->ligata; v++)
        {
            Cella c;

            si (!_cella_vectoris(a, pondera, n, vectores, v, k, memoria,
                opus, &c))
            {
                redde FALSUM;
            }
            exitus->ligata = c.numerus > I;
        }
        /* robusta => regula (cella regulae inter ligatas): regula
         * deficiente robusta FALSUM sine quaestione */
        si (!_separat_ad_k(a, pondera, n, vectores, numerus, k,
                CELLAE_REGULA, memoria, opus, &regula))
        {
            redde FALSUM;
        }
        si (   regula
            && !_separat_ad_k(a, pondera, n, vectores, numerus, k,
                CELLAE_ROBUSTA, memoria, opus, &robusta))
        {
            redde FALSUM;
        }
        possibilis = robusta;
        si (!robusta && !exitus->possibilis)
        {
            a->limes_attactus = FALSUM;
            si (!_separat_ad_k(a, pondera, n, vectores, numerus, k,
                CELLAE_POSSIBILIS, memoria, opus, &possibilis))
            {
                si (!a->limes_attactus)
                {
                    redde FALSUM;
                }
                limes_ullo_k  = VERUM;
                possibilis    = FALSUM;
            }
        }
        exitus->regula      = exitus->regula || regula;
        exitus->robusta     = exitus->robusta || robusta;
        exitus->possibilis  = exitus->possibilis || possibilis;
    }
    /* concursus possibilem ad omne k excludit: si possibilis, nullus */
    si (   !exitus->possibilis
        && !_concursus(a, pondera, n, vectores, numerus, opus,
            &exitus->concursus))
    {
        redde FALSUM;
    }
    /* concursus verdictum dat (possibilis FALSUM certe) */
    exitus->indecisa = limes_ullo_k && !exitus->possibilis
        && !exitus->concursus;
    redde VERUM;
}

b32
activatio_iudica (
       Activatio* activatio,
    constans i32* pondera,
             i32  n,
    constans i32* scala_k,
             i32  numerus_k,
     constans i8* tabula,
        Iudicium* exitus)
{
     Piscina* opus;
    Iudicium  iudicium;
         b32  bene;

    si (!_iudicium_validum(activatio, pondera, n, scala_k, numerus_k,
        tabula))
    {
        redde FALSUM;
    }
    /* alveus primus IV KB (budget B1 D5): iudicium per vocationem */
    opus = piscina_generare_dynamicum("cellae_iudicium",
        (memoriae_index)4096);
    si (opus == NIHIL)
    {
        redde FALSUM;
    }
    {
        /* combinationes per vocationem: clavis signata copiam TOTAM
         * nominat, ergo alia copia numquam eam reddit (T4: III
         * milliones clavium, 97% memoriae, ad zeta_8 N = 7). Puncta
         * (summae exactae, inter copias communia) in activatione
         * manent. */
        TabulaDispersa* combinationes = activatio->combinationes;

        activatio->combinationes = tabula_dispersa_creare_chorda(opus,
            (i32)CCLVI);
        activatio->piscina_combinationum = opus;
        bene = activatio->combinationes != NIHIL
            && _iudica_intra(activatio, pondera, n, scala_k, numerus_k,
            tabula, opus, &iudicium);
        activatio->combinationes          = combinationes;
        activatio->piscina_combinationum  = activatio->piscina;
    }
    piscina_destruere(opus);
    si (bene)
    {
        *exitus = iudicium;
    }
    redde bene;
}

/* tabulae veritatis D94: XOR (paritas), AND (omnes), MAJ (> n/2) */
interior constans i8*
_tabula (
         i32  n,
         i32  genus,
     Piscina* piscina)
{
    i32  numerus = (i32)(I << n);
     i8* t;
    i32  larva;

    si (n == ZEPHYRUM || n > CELLAE_N_SIGNATA_MAXIMA)
    {
        redde NIHIL;
    }
    t = (i8*)piscina_allocare(piscina, (memoriae_index)numerus);
    si (t == NIHIL)
    {
        redde NIHIL;
    }
    per (larva = ZEPHYRUM; larva < numerus; larva++)
    {
        i32 bita  = ZEPHYRUM;
        i32 x     = larva;

        dum (x)
        {
            bita  += x & I;
            x     >>= I;
        }
        t[larva] = (i8)(genus == ZEPHYRUM ? (bita & I)
            : genus == I ? (larva == numerus - I) : (bita > n / II));
    }
    redde t;
}

constans i8*
cellae_paritas (
         i32  n,
     Piscina* piscina)
{
    redde _tabula(n, ZEPHYRUM, piscina);
}

constans i8*
cellae_et (
         i32  n,
     Piscina* piscina)
{
    redde _tabula(n, I, piscina);
}

constans i8*
cellae_maior (
         i32  n,
     Piscina* piscina)
{
    redde _tabula(n, II, piscina);
}


/* ==================================================
 * Quaestiones
 * ================================================== */

/* copia mascarum (u64, 0 vacuum) per apertam inscriptionem */
nomen structura {
    i64* claves;
    i64  capacitas;
    i64  numerus;
} Larvae;

interior b32
_larvae_initium (
       Larvae* m,
          i64  capacitas,
      Piscina* piscina)
{
    i64 j;

    m->capacitas  = capacitas;
    m->numerus    = 0;
    m->claves = (i64*)piscina_allocare(piscina,
        (memoriae_index)capacitas
        * magnitudo(i64));
    si (m->claves == NIHIL)
    {
        redde FALSUM;
    }
    per (j = 0; j < capacitas; j++)
    {
        m->claves[j] = 0;
    }
    redde VERUM;
}

interior i64
_larvae_locus (
    constans Larvae* m,
                i64  x)
{
    i64 h = (i64)((x * (i64)0x9E3779B97F4A7C15ULL) >> 17)
        % m->capacitas;

    dum (m->claves[h] != 0 && m->claves[h] != x)
    {
        h = (h + 1) % m->capacitas;
    }
    redde h;
}

interior b32
_larvae_continent (
    constans Larvae* m,
                i64  x)
{
    redde m->claves[_larvae_locus(m, x)] == x;
}

/* VERUM si novum additum */
interior b32
_larvae_adde (
     Larvae* m,
        i64  x,
    Piscina* piscina)
{
    i64 h;

    si (2 * (m->numerus + 1) > m->capacitas)
    {
        Larvae nova;
           i64 j;

        si (!_larvae_initium(&nova, 2 * m->capacitas + 16, piscina))
        {
            redde FALSUM;
        }
        per (j = 0; j < m->capacitas; j++)
        {
            si (m->claves[j] != 0)
            {
                nova.claves[_larvae_locus(&nova, m->claves[j])]
                    = m->claves[j];
                nova.numerus++;
            }
        }
        *m = nova;
    }
    h = _larvae_locus(m, x);
    si (m->claves[h] == x)
    {
        redde FALSUM;
    }
    m->claves[h] = x;
    m->numerus++;
    redde VERUM;
}

/* indices permissi */
interior i32
_permissi (
    constans Activatio*  a,
     constans Quaestio*  q,
               Piscina*  piscina,
                   i32** exitus)
{
    i32 n = q->indices != NIHIL ? q->numerus_indicum
        : a->catalogus->numerus;
    i32* x = (i32*)piscina_allocare(piscina, (memoriae_index)(n + I)
        * magnitudo(i32));
    i32 j;

    per (j = ZEPHYRUM; j < n; j++)
    {
        x[j] = q->indices != NIHIL ? q->indices[j] : j;
    }
    *exitus = x;
    redde n;
}

interior b32
_k_permissus (
    constans Activatio* a,
     constans Quaestio* q,
                   i32  k)
{
    redde q->cellae_maximae == ZEPHYRUM
        || k * (a->numerus_axium + I) <= q->cellae_maximae;
}

/* victorem servare (alveus crescens per n) */
interior b32
_servare (
       Capacitas* c,
             i32* capacitates,
             i32  n,
    constans i32* pondera,
             i32  k,
             i32  limes,
         Piscina* piscina)
{
     Victor* v;
        i32  j;

    si (c->servati[n] >= limes)
    {
        redde VERUM;
    }
    si (c->servati[n] >= capacitates[n])
    {
        i32 nova = capacitates[n] == ZEPHYRUM ? (i32)XVI
            : capacitates[n] * II;
        Victor* alveus = (Victor*)piscina_allocare(piscina,
            (memoriae_index)nova * magnitudo(Victor));

        si (alveus == NIHIL)
        {
            redde FALSUM;
        }
        per (j = ZEPHYRUM; j < c->servati[n]; j++)
        {
            alveus[j] = c->victores[n][j];
        }
        c->victores[n] = alveus;
        capacitates[n] = nova;
    }
    v = &c->victores[n][c->servati[n]++];
    per (j = ZEPHYRUM; j < CELLAE_N_MAXIMUS; j++)
    {
        v->pondera[j] = j < n ? pondera[j] : ZEPHYRUM;
    }
    v->n = n;
    v->k = k;
    redde VERUM;
}

interior vacuum
_capacitas_initium (
    Capacitas* c)
{
    i32 n;

    per (n = ZEPHYRUM; n <= CELLAE_N_MAXIMUS; n++)
    {
        c->numerus[n]   = 0;
        c->servati[n]   = ZEPHYRUM;
        c->victores[n]  = NIHIL;
    }
    c->maximum = ZEPHYRUM;
}

interior vacuum
_capacitas_maximum (
    Capacitas* c)
{
    i32 n;

    c->maximum = ZEPHYRUM;
    per (n = III; n <= CELLAE_N_MAXIMUS; n++)
    {
        si (c->numerus[n] > 0)
        {
            c->maximum = II * n;
        }
    }
}

interior b32
_quaestio_valida (
    constans Activatio* a,
    constans Quaestio*  q)
{
    i32 j;

    si (   q->scala_k   == NIHIL || q->numerus_k == ZEPHYRUM
        || q->n_maximum == ZEPHYRUM || q->n_maximum > CELLAE_N_MAXIMUS
        || q->modus > CELLAE_FIXA(I, I)
        || a->cella     != CELLAE_CELLA_D82)
    {
        redde FALSUM;
    }
    per (j = ZEPHYRUM; j < q->numerus_k; j++)
    {
        si (q->scala_k[j] < I)
        {
            redde FALSUM;
        }
    }
    si (q->indices != NIHIL)
    {
        per (j = ZEPHYRUM; j < q->numerus_indicum; j++)
        {
            si (   q->indices[j] >= a->catalogus->numerus
                || (j > ZEPHYRUM && q->indices[j] <= q->indices[j - I]))
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}

interior b32
_exhaustiva_intra (
             Activatio* a,
     constans Quaestio* q,
               Piscina* piscina,
               Piscina* opus,
             Capacitas* c)
{
        i32* indices;
        i32  m = _permissi(a, q, opus, &indices);
     Larvae  coniunctio[CELLAE_N_MAXIMUS + I];
        i32  capacitates[CELLAE_N_MAXIMUS + I];
        i32  index_k;
        i32  n;

    si (m > LXIV)
    {
        redde FALSUM;
    }
    per (n = ZEPHYRUM; n <= CELLAE_N_MAXIMUS; n++)
    {
        capacitates[n] = ZEPHYRUM;
        si (!_larvae_initium(&coniunctio[n], (i64)64, opus))
        {
            redde FALSUM;
        }
    }
    per (index_k = ZEPHYRUM; index_k < q->numerus_k; index_k++)
    {
           i32  k = q->scala_k[index_k];
        Larvae  gradus[CELLAE_N_MAXIMUS + I];
           i64* lista[CELLAE_N_MAXIMUS + I];
           i64  numerus[CELLAE_N_MAXIMUS + I];
           i64  capacitas_listae[CELLAE_N_MAXIMUS + I];

        si (!_k_permissus(a, q, k))
        {
            perge;
        }
        per (n = I; n <= q->n_maximum; n++)
        {
            numerus[n]           = 0;
            capacitas_listae[n]  = 64;
            lista[n] = (i64*)piscina_allocare(opus, (memoriae_index)64
                * magnitudo(i64));
            si (   lista[n] == NIHIL
                || !_larvae_initium(&gradus[n], (i64)64,
                opus))
            {
                redde FALSUM;
            }
        }
        per (n = I; n <= q->n_maximum; n++)
        {
            i64 b;
            i64 fontes = n == I ? (i64)m : numerus[n - I];

            per (b = 0; b < fontes; b++)
            {
                i64 basis   = n == I ? 0 : lista[n - I][b];
                s32 summus  = -(s32)I;
                i32 j;

                si (n > I)
                {
                    per (j = ZEPHYRUM; j < m; j++)
                    {
                        si (basis & ((i64)1 << j))
                        {
                            summus = (s32)j;
                        }
                    }
                }
                per (j = (n == I ? (i32)b : (i32)(summus + I)); j
                    < m; j++)
                {
                    i64 candidatus  = basis | ((i64)1 << j);
                    b32 omnes       = VERUM;
                    b32 verdictum   = FALSUM;
                    i32 pondera[CELLAE_N_MAXIMUS];
                    i32 np = ZEPHYRUM;
                    i32 t;

                    si (n > I)
                    {
                        per (t = ZEPHYRUM; t < m && omnes; t++)
                        {
                            si (   (basis & ((i64)1 << t))
                                && !_larvae_continent(&gradus[n - I],
                                candidatus & ~((i64)1 << t)))
                            {
                                omnes = FALSUM;
                            }
                        }
                    }
                    si (!omnes)
                    {
                        perge;
                    }
                    per (t = ZEPHYRUM; t < m; t++)
                    {
                        si (candidatus & ((i64)1 << t))
                        {
                            pondera[np++] = indices[t];
                        }
                    }
                    si (!_separat_unum(a, pondera, n, k, q->modus, opus,
                        &verdictum))
                    {
                        redde FALSUM;
                    }
                    si (!verdictum)
                    {
                        perge;
                    }
                    si (numerus[n] >= capacitas_listae[n])
                    {
                        i64* nova = (i64*)piscina_allocare(opus,
                            (memoriae_index)(2 * capacitas_listae[n])
                            * magnitudo(i64));
                        i64 u;

                        si (nova == NIHIL)
                        {
                            redde FALSUM;
                        }
                        per (u = 0; u < numerus[n]; u++)
                        {
                            nova[u] = lista[n][u];
                        }
                        lista[n]             = nova;
                        capacitas_listae[n]  *= 2;
                    }
                    lista[n][numerus[n]++] = candidatus;
                    (vacuum)_larvae_adde(&gradus[n], candidatus, opus);
                    si (_larvae_adde(&coniunctio[n], candidatus, opus))
                    {
                        c->numerus[n]++;
                        si (!_servare(c, capacitates, n, pondera, k,
                            q->limes_servandi, piscina))
                        {
                            redde FALSUM;
                        }
                    }
                    si (n == I)
                    {
                        frange;        /* singulum: j = b solum */
                    }
                }
            }
        }
    }
    _capacitas_maximum(c);
    redde VERUM;
}

b32
activatio_exhaustiva (
             Activatio* activatio,
     constans Quaestio* quaestio,
               Piscina* piscina,
             Capacitas* exitus)
{
    Piscina* opus;
  Capacitas  c;
        b32  bene;

    si (!_quaestio_valida(activatio, quaestio))
    {
        redde FALSUM;
    }
    opus = piscina_generare_dynamicum("cellae_quaestio",
        (memoriae_index)65536);
    si (opus == NIHIL)
    {
        redde FALSUM;
    }
    _capacitas_initium(&c);
    bene = _exhaustiva_intra(activatio, quaestio, piscina, opus, &c);
    piscina_destruere(opus);
    si (bene)
    {
        *exitus = c;
    }
    redde bene;
}

/* primus k scalae qui transit; *k 0 si nullus */
interior b32
_primus_k (
             Activatio* a,
     constans Quaestio* q,
          constans i32* pondera,
                   i32  n,
               Piscina* opus,
                   i32* k)
{
               i32* scala;
               i32  numerus = ZEPHYRUM;
               i32  index_k;
    PiscinaNotatio  nota;
               b32  bene;

    *k = ZEPHYRUM;
    si (!_separat_validum(a, pondera, n, q->modus))
    {
        redde FALSUM;
    }
    /* scala tota (recensio M2: olim LXIV primi, ceteri omissi) */
    nota   = piscina_notare(opus);
    scala  = (i32*)piscina_allocare(opus, (memoriae_index)q->numerus_k
        * magnitudo(i32));
    si (scala == NIHIL)
    {
        redde FALSUM;
    }
    per (index_k = ZEPHYRUM; index_k < q->numerus_k; index_k++)
    {
        si (_k_permissus(a, q, q->scala_k[index_k]))
        {
            scala[numerus++] = q->scala_k[index_k];
        }
    }
    si (numerus == ZEPHYRUM)
    {
        piscina_reficere(opus, nota);
        redde VERUM;
    }
    /* opus quaestionis reficitur (alvei manent: nulla liberatio per
     * copiam) */
    bene = _separat_scala(a, pondera, n, scala, numerus, q->modus, opus,
        k);
    piscina_reficere(opus, nota);
    redde bene;
}

interior b32
_avida_intra (
             Activatio* a,
     constans Quaestio* q,
               Piscina* piscina,
               Piscina* opus,
             Capacitas* c)
{
     i32* indices;
     i32  m = _permissi(a, q, opus, &indices);
     i32  limes = q->limes_triplicum == ZEPHYRUM
         || q->limes_triplicum > m
         ? m : q->limes_triplicum;
     i32 maximi = q->victores_maximi == ZEPHYRUM ? (i32)0x7fffffff
         : q->victores_maximi;
     i32 capacitates[CELLAE_N_MAXIMUS + I];
    /* victores omnes (positiones in indicibus), pro extensione */
     i32* positiones[CELLAE_N_MAXIMUS + I];
     i32  inventi[CELLAE_N_MAXIMUS + I];
     i32  n;
     i32  x;
     i32  y;
     i32  z;

    per (n = ZEPHYRUM; n <= CELLAE_N_MAXIMUS; n++)
    {
        capacitates[n]  = ZEPHYRUM;
        inventi[n]      = ZEPHYRUM;
        positiones[n]   = NIHIL;
    }
    si (q->n_maximum < III)
    {
        redde FALSUM;
    }
    /* positiones: alveus (maximi vel quot possibile) per n */
    per (n = III; n <= q->n_maximum; n++)
    {
        i32 spatium = maximi < (i32)4096 ? maximi : (i32)4096;

        positiones[n] = (i32*)piscina_allocare(opus, (memoriae_index)
            spatium * (memoriae_index)n * magnitudo(i32));
        si (positiones[n] == NIHIL)
        {
            redde FALSUM;
        }
    }
    per (x = ZEPHYRUM; x < limes
        && inventi[III] < maximi; x++) per (y = x + I; y < limes
                                           && inventi[III]
                                               < maximi; y++) per (z = y
                                                                  + I; z
                                                                  < limes
                                                                  && inventi[III]
                                                                      < maximi; z++)
                                                              {
        i32 pondera[III];
        i32 k = ZEPHYRUM;

        pondera[0] = indices[x];
        pondera[1] = indices[y];
        pondera[2] = indices[z];
        si (!_primus_k(a, q, pondera, III, opus, &k))
        {
            redde FALSUM;
        }
        si (k > ZEPHYRUM)
        {
            si (inventi[III] >= (i32)4096)
            {
                redde FALSUM;
            }
            positiones[III][inventi[III] * III + 0] = x;
            positiones[III][inventi[III] * III + 1] = y;
            positiones[III][inventi[III] * III + 2] = z;
            inventi[III]++;
            c->numerus[III]++;
            si (!_servare(c, capacitates, III, pondera, k,
                q->limes_servandi, piscina))
            {
                redde FALSUM;
            }
        }
                                                              }
    per (n = IV; n <= q->n_maximum; n++)
    {
        i32 prior = n - I;
        i32 w;

        si (inventi[prior] == ZEPHYRUM)
        {
            frange;
        }
        per (w = ZEPHYRUM; w < inventi[prior]
            && inventi[n] < maximi; w++)
        {
            constans i32* basis = &positiones[prior][w * prior];
                     i32  e;

            per (e = ZEPHYRUM; e < m && inventi[n] < maximi; e++)
            {
                i32 nova[CELLAE_N_MAXIMUS];
                i32 pondera[CELLAE_N_MAXIMUS];
                i32 locus = prior;
                i32 t;
                i32 u;
                b32 inest            = FALSUM;
                b32 duplex_inventum  = FALSUM;
                i32 k                = ZEPHYRUM;

                per (t = ZEPHYRUM; t < prior; t++)
                {
                    si (basis[t] == e) inest = VERUM;
                }
                si (inest)
                {
                    perge;
                }
                per (t = ZEPHYRUM; t < prior; t++)
                {
                    si (e < basis[t])
                    {
                        locus = t;
                        frange;
                    }
                }
                per (t = ZEPHYRUM; t < locus; t++) nova[t] = basis[t];
                nova[locus] = e;
                per (t = locus; t < prior; t++) nova[t + I] = basis[t];
                per (u = ZEPHYRUM; u < inventi[n]
                    && !duplex_inventum; u++)
                {
                    b32 par = VERUM;

                    per (t = ZEPHYRUM; t < n && par; t++)
                    {
                        par = positiones[n][u * n + t] == nova[t];
                    }
                    duplex_inventum = par;
                }
                si (duplex_inventum)
                {
                    perge;
                }
                per (t = ZEPHYRUM; t < n; t++)
                {
                    pondera[t] = indices[nova[t]];
                }
                si (!_primus_k(a, q, pondera, n, opus, &k))
                {
                    redde FALSUM;
                }
                si (k > ZEPHYRUM)
                {
                    si (inventi[n] >= (i32)4096)
                    {
                        redde FALSUM;
                    }
                    per (t = ZEPHYRUM; t < n; t++)
                    {
                        positiones[n][inventi[n] * n + t] = nova[t];
                    }
                    inventi[n]++;
                    c->numerus[n]++;
                    si (!_servare(c, capacitates, n, pondera, k,
                        q->limes_servandi, piscina))
                    {
                        redde FALSUM;
                    }
                }
            }
        }
    }
    _capacitas_maximum(c);
    redde VERUM;
}

b32
activatio_avida (
             Activatio* activatio,
     constans Quaestio* quaestio,
               Piscina* piscina,
             Capacitas* exitus)
{
    Piscina* opus;
  Capacitas  c;
        b32  bene;

    si (!_quaestio_valida(activatio, quaestio))
    {
        redde FALSUM;
    }
    opus = piscina_generare_dynamicum("cellae_quaestio",
        (memoriae_index)65536);
    si (opus == NIHIL)
    {
        redde FALSUM;
    }
    _capacitas_initium(&c);
    bene = _avida_intra(activatio, quaestio, piscina, opus, &c);
    piscina_destruere(opus);
    si (bene)
    {
        *exitus = c;
    }
    redde bene;
}
