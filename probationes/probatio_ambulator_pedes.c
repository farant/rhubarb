/* probatio_ambulator_pedes.c - lusor clivum et scalas ambulat: plantae
 * solum tangunt nec secant, corpus nihil sentit */

#include "ambulator_pedes.h"
#include "credo.h"
#include "heros.h"
#include "heros_plagula.h"
#include "mundus.h"
#include "mundus_forma.h"
#include "mundus_solum.h"
#include "sceletus.h"
#include "statua_glb.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define LATITUDO   40        /* cellae */
#define ALTITUDO   160
#define DT         (1.0f / 60.0f)
#define ALTUS      0.4f      /* gradus scalarum oppidi */
#define PLANUM     0.75f

nomen enumeratio {
    SOLUM_PLANUM = ZEPHYRUM,
    SOLUM_CLIVUS,            /* XXVII gradus, secundum z sursum */
    SOLUM_TRANSVERSUM,       /* clivus a latere */
    SOLUM_SCALAE
} SoliForma;

hic_manens     Piscina* piscina_suitae;
hic_manens         i8* genera;
hic_manens        f32* altitudines;
hic_manens MundusSolum solum;
hic_manens   SoliForma forma_soli;

nomen structura {
    f32 infra;       /* planta stans sub solo, maximum */
    f32 supra;       /* pes imus supra solum, medium */
    f32 planta;      /* calx contra digitos pedis stantis, medium */
    f32 pelvis;      /* celeritas verticalis maxima */
    f32 genu;        /* quantum fines excedat, gradus */
    i32 intacta;     /* quadra sine aptatione */
} Mensurae;

/* ut ludus eam legit: per plagulam, cum cyclis */
interior Statua*
_figura (
    constans character* via)
{
    StatuaFructus f = statua_glb_legere(heros_plagula(via,
        piscina_suitae), piscina_suitae);

    CREDO_VERUM(f.successus);
    redde f.statua;
}

interior f32
_altum (
    f32 x,
    f32 z)
{
    commutatio (forma_soli)
    {
        casus SOLUM_CLIVUS:
            redde z * 0.5f;
        casus SOLUM_TRANSVERSUM:
            redde x * 0.45f;
        casus SOLUM_SCALAE:
            redde (f32)floor((f64)(z / PLANUM)) * ALTUS;
        casus SOLUM_PLANUM:
        ordinarius:
            redde 0.0f;
    }
}

interior vacuum
_solum_struere (
    SoliForma f)
{
    i32 x;
    i32 z;

    si (!genera)
    {
        genera       = (i8*)piscina_allocare(piscina_suitae,
            LATITUDO * ALTITUDO);
        altitudines  = (f32*)piscina_allocare(piscina_suitae,
            LATITUDO * ALTITUDO * magnitudo(f32));
    }
    forma_soli = f;
    memset(&solum, ZEPHYRUM, magnitudo(solum));
    solum.latitudo     = LATITUDO;
    solum.altitudo     = ALTITUDO;
    solum.genera       = genera;
    solum.altitudines  = altitudines;
    solum.origo_x      = -5.0f;
    solum.origo_z      = -20.0f;
    per (z = ZEPHYRUM; z < ALTITUDO; z++)
    {
        per (x = ZEPHYRUM; x < LATITUDO; x++)
        {
            genera[z * LATITUDO + x] = (i8)MUNDUS_SOLUM_GRESSIBILE;
            altitudines[z * LATITUDO + x] = _altum(-5.0f + ((f32)x
                + 0.5f) * 0.25f, -20.0f + ((f32)z + 0.5f) * 0.25f);
        }
    }
}

/* figura per solum ambulat aut currit, sursum aut deorsum; plantae ad
 * superficiem veram mensurantur */
interior vacuum
_ambulare (
    Statua* statua,
       b32  aptata,
       b32  currit,
       f32  directio,
  Mensurae* e)
{
        AmbulatorPedes* pedes = ambulator_pedes_creare(piscina_suitae);
               Piscina* q = piscina_generare_dynamicum("quadrum",
                   I << XX);
                chorda* tituli = (chorda*)piscina_allocare(
                    piscina_suitae, (memoriae_index)HEROIS_ARTICULI
                        * magnitudo(chorda));
                Mundus mundus;
          MundusCorpus corpus;
           MundusForma forma;
              Sceletus s;
                   f32 prior    = 0.0f;
                   f32 summa    = 0.0f;
                   f32 planta   = 0.0f;
                   i32 numerus  = ZEPHYRUM;
                   i32 n;
                   i32 k;

    memset(e, ZEPHYRUM, magnitudo(*e));
    memset(&corpus, ZEPHYRUM, magnitudo(corpus));
    corpus.radius = MUNDUS_CORPORIS_RADIUS;
    per (k = ZEPHYRUM; k < (i32)HEROIS_ARTICULI; k++)
    {
        tituli[k] = chorda_ex_literis(heros_articuli_titulus(k),
            piscina_suitae);
    }
    mundus.solum     = &solum;
    mundus.corpora   = &corpus;
    mundus.corporum  = I;
    CREDO_VERUM(sceletus_legere(&s, statua, tituli, piscina_suitae));
    CREDO_NON_NIHIL(pedes);
    CREDO_VERUM(mundus_corpus_ponere(&mundus, &corpus, 0.1f, directio
        > 0.0f ? -8.0f : 8.0f));
    forma                = mundus_forma(statua, q);
    corpus.intendit      = VERUM;
    corpus.intentum_x    = 0.0f;
    corpus.intentum_z    = directio;
    corpus.currere_vult  = currit;
    per (n = ZEPHYRUM; n < 90; n++)
    {
           StatuaLocata l;
           MundusCorpus ante;
        SceletusHabitus h;
                    f32 imum = 1.0e9f;
                    f32 pelvis;

        mundus_gradi(&mundus, DT);
        ante = corpus;
        piscina_vacare(q);
        si (!mundus_corpus_locare(&corpus, &forma, &l, q))
        {
            CREDO_CULPA("figura non locata");
            frange;
        }
        si (aptata)
        {
            si (!ambulator_pedes_aptare(pedes, &corpus, &solum,
                n & I ? tituli : NIHIL, (s64)((f32)n * DT * 1000.0f),
                &l))
            {
                e->intacta++;
            }
        }
        /* corpus nihil sentit */
        si (memcmp(&ante, &corpus, magnitudo(ante)) != ZEPHYRUM)
        {
            CREDO_CULPA("corpus mutatum est");
        }
        si (n < XXX)
        {
            perge;
        }
        sceletus_habitum_metiri(&s, l.matrices, &h);
        per (k = ZEPHYRUM; k < SCELETUS_LATERA; k++)
        {
            f32 infimum   = 1.0e9f;
            f32 calx      = 0.0f;
            f32 digiti    = 0.0f;
            f32 z_calx    = 1.0e9f;
            f32 z_digiti  = -1.0e9f;
            i32 i;

            per (i = ZEPHYRUM; i < s.solearum[k]; i++)
            {
                StereometriaVector a = sceletus_soleam_locare(&s,
                    l.matrices, k, i);
                StereometriaVector p =
                    stereometria_punctum_transformare(l.locatio, a,
                    NIHIL);
                f32 d = p.y - _altum(p.x, p.z);

                infimum = d < infimum ? d : infimum;
                si (a.z < z_calx)
                {
                    z_calx  = a.z;
                    calx    = d;
                }
                si (a.z > z_digiti)
                {
                    z_digiti  = a.z;
                    digiti    = d;
                }
            }
            e->infra  = -infimum > e->infra ? -infimum : e->infra;
            si (infimum < imum)
            {
                imum    = infimum;
                planta  += (f32)fabs((f64)(calx - digiti)) * 0.5f;
            }
            si (h.valet[k][SCELETUS_GENU_FLEXIO])
            {
                f32 g = h.mensurae[k][SCELETUS_GENU_FLEXIO];
                f32 v = g - sceletus_fines(SCELETUS_GENU_FLEXIO)
                    ->maximum;

                e->genu = v > e->genu ? v : e->genu;
            }
        }
        summa  += (f32)fabs((f64)imum);
        numerus++;
        pelvis = l.locatio.e[XIII] + h.loci[SCELETUS_PELVIS].y
            * l.locatio.e[V];
        si (   n > XXX && (f32)fabs((f64)(pelvis - prior)) / DT
            > e->pelvis)
        {
            e->pelvis = (f32)fabs((f64)(pelvis - prior)) / DT;
        }
        prior = pelvis;
    }
    e->supra   = summa / (f32)numerus;
    e->planta  = planta / (f32)numerus;
    ambulator_pedes_destruere(pedes);
    piscina_destruere(q);
}

hic_manens constans character* constans SOLA[] = { "planum", "clivus",
    "transversum", "scalae" };

interior vacuum
_probare (
      Statua* statua,
    SoliForma f)
{
    i32 k;

    _solum_struere(f);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        Mensurae nuda;
        Mensurae apta;
             f32 directio = k & I ? -1.0f : 1.0f;

        _ambulare(statua, FALSUM, k >= II, directio, &nuda);
        _ambulare(statua, VERUM, k >= II, directio, &apta);
        imprimere("  %-11s %s %s: infra %.3f -> %.3f, imus %.3f -> %.3f"
            ", planta %.3f -> %.3f, pelvis %.2f -> %.2f"
            ", genu %.1f, intacta %u\n",
            SOLA[f], k >= II ? "currit " : "ambulat", k & I ? "deorsum"
                : "sursum ", (f64)nuda.infra, (f64)apta.infra,
            (f64)nuda.supra, (f64)apta.supra, (f64)nuda.planta,
            (f64)apta.planta, (f64)nuda.pelvis, (f64)apta.pelvis,
            (f64)apta.genu, apta.intacta);
        CREDO_VERUM(apta.genu < 0.5f);
        si (f == SOLUM_PLANUM)
        {
            CREDO_F32_PROXIMUS(apta.infra, nuda.infra, 0.01f);
            CREDO_F32_PROXIMUS(apta.supra, nuda.supra, 0.01f);
        }
        alioquin
        {
            /* in scalis currens digitis gradum paulum radit */
            CREDO_VERUM(apta.infra < 0.09f || (f == SOLUM_SCALAE
                && k >= II && apta.infra < nuda.infra * 0.6f));
            CREDO_VERUM(apta.supra < 0.15f);
            CREDO_VERUM(apta.intacta == ZEPHYRUM);
            CREDO_VERUM(f != SOLUM_SCALAE || apta.pelvis < nuda.pelvis
                * 0.65f);
        }
    }
}

interior vacuum
_sectio_vulpes (
    CredoContextus* ctx)
{
    Statua* s = _figura("statuae/fox-remade.glb");
       i32  f;

    (vacuum)ctx;
    per (f = ZEPHYRUM; f <= (i32)SOLUM_SCALAE; f++)
    {
        _probare(s, (SoliForma)f);
    }
}

interior vacuum
_sectio_procyon (
    CredoContextus* ctx)
{
    Statua* s = _figura("statuae/raccoon-remade.glb");
       i32  f;

    (vacuum)ctx;
    per (f = ZEPHYRUM; f <= (i32)SOLUM_SCALAE; f++)
    {
        _probare(s, (SoliForma)f);
    }
}

interior vacuum
_sectio_fungus (
    CredoContextus* ctx)
{
    Statua* s = _figura("statuae/mushroom-remade.glb");
       i32  f;

    (vacuum)ctx;
    per (f = ZEPHYRUM; f <= (i32)SOLUM_SCALAE; f++)
    {
        _probare(s, (SoliForma)f);
    }
}

/* in aere positura cycli intacta manet; sine solo nihil */
interior vacuum
_sectio_aer (
    CredoContextus* ctx)
{
        AmbulatorPedes* p = ambulator_pedes_creare(piscina_suitae);
                Statua* s = _figura("statuae/fox-remade.glb");
                Mundus  mundus;
          MundusCorpus  c;
           MundusForma  forma = mundus_forma(s, piscina_suitae);
          StatuaLocata  l;
    StereometriaMatrix* datae;
                   i32  n;

    (vacuum)ctx;
    _solum_struere(SOLUM_SCALAE);
    memset(&mundus, ZEPHYRUM, magnitudo(mundus));
    memset(&c, ZEPHYRUM, magnitudo(c));
    c.radius      = MUNDUS_CORPORIS_RADIUS;
    mundus.solum  = &solum;
    CREDO_VERUM(mundus_corpus_ponere(&mundus, &c, 0.0f, 0.0f));
    CREDO_VERUM(mundus_corpus_locare(&c, &forma, &l, piscina_suitae));
    datae = (StereometriaMatrix*)piscina_allocare(piscina_suitae,
        (memoriae_index)s->nodorum * magnitudo(StereometriaMatrix));
    memcpy(datae, l.matrices, (memoriae_index)s->nodorum
        * magnitudo(StereometriaMatrix));
    CREDO_FALSUM(ambulator_pedes_aptare(p, &c, NIHIL, NIHIL, 0, &l));
    per (n = ZEPHYRUM; n < XL; n++)
    {
        StatuaLocata q = l;
                 b32 mutata;

        c.in_aere      = n >= X;
        c.celeritas_y  = n >= X ? 5.0f : 0.0f;
        mutata     = ambulator_pedes_aptare(p, &c, &solum, NIHIL,
            (s64)n * XVI, &q);
        CREDO_VERUM(n >= X || mutata);
        CREDO_VERUM(n < XXX || (!mutata && q.matrices == l.matrices));
    }
    /* datae numquam scribuntur */
    CREDO_VERUM(memcmp(datae, l.matrices, (memoriae_index)s->nodorum
        * magnitudo(StereometriaMatrix)) == ZEPHYRUM);
    ambulator_pedes_exuere(p);
    CREDO_VERUM(ambulator_pedes_aptare(ambulator_pedes_creare(
        piscina_suitae), &c, &solum, NIHIL, 0, &l) == FALSUM);
    ambulator_pedes_destruere(p);
    ambulator_pedes_destruere(NIHIL);
}

/* ossa sola eadem sunt ac sceletus totus; tonnae tantum absunt */
interior vacuum
_sectio_ossa (
    CredoContextus* ctx)
{
    hic_manens constans character* constans VIAE[IV] = {
        "statuae/fox-remade.glb", "statuae/raccoon-remade.glb",
        "statuae/mushroom-remade.glb", "statuae/rabbit-remade.glb"
    };
    i32 k;

    (vacuum)ctx;
    per (k = ZEPHYRUM; k < IV; k++)
    {
                 Statua* s       = _figura(VIAE[k]);
                 chorda* tituli;
               Sceletus  totus;
               Sceletus  ossa;
                    i32  n;
         memoriae_index  nodi    = (memoriae_index)s->nodorum;

        tituli = (chorda*)piscina_allocare(piscina_suitae,
            nodi * magnitudo(chorda));
        per (n = ZEPHYRUM; n < s->nodorum; n++)
        {
            tituli[n] = chorda_ex_literis(heros_articuli_titulus(n),
                piscina_suitae);
        }
        CREDO_VERUM(sceletus_legere(&totus, s, tituli,
            piscina_suitae));
        CREDO_VERUM(sceletus_ossa_legere(&ossa, s, tituli,
            piscina_suitae));
        CREDO_VERUM(totus.corpus.adest && totus.caput.adest);
        CREDO_VERUM(!ossa.corpus.adest && !ossa.caput.adest);
        CREDO_VERUM(memcmp(ossa.quies, totus.quies,
            nodi * magnitudo(StereometriaMatrix)) == ZEPHYRUM);
        CREDO_VERUM(memcmp(ossa.pondera, totus.pondera,
            nodi * magnitudo(f32)) == ZEPHYRUM);
        CREDO_VERUM(memcmp(ossa.media, totus.media,
            nodi * magnitudo(StereometriaVector)) == ZEPHYRUM);
        /* cetera: indices et tonnae aequantur, deinde totum */
        ossa.quies    = totus.quies;
        ossa.pondera  = totus.pondera;
        ossa.media    = totus.media;
        ossa.corpus   = totus.corpus;
        ossa.caput    = totus.caput;
        CREDO_VERUM(memcmp(&ossa, &totus, magnitudo(ossa)) == ZEPHYRUM);
    }
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "vulpes", _sectio_vulpes, NIHIL, NIHIL, NIHIL, NIHIL },
    { "procyon", _sectio_procyon, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fungus", _sectio_fungus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "aer", _sectio_aer, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ossa", _sectio_ossa, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

integer
principale (vacuum)
{
    s32 exitus;

    piscina_suitae  = piscina_generare_dynamicum(
        "probatio_ambulator_pedes", I << XXII);
    exitus          = credo_suitam_currere("ambulator_pedes",
        SECTIONES);
    piscina_destruere(piscina_suitae);
    redde exitus;
}
