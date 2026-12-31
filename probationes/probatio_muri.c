/* probatio_muri.c - Muri: ruina muri per sedecim aetates.
 *
 * AUREA: L muri ex officina castellorum (exemplaria/castella/aurea/,
 * regulis ipsius officinae scripti): post quamque aetatem numeri
 * stantium, lapsarum, ablatarum et digestum statuum octeto
 * conveniunt; status toti ad aetates VIII et XVI.
 *
 * PROPRIETATES (castella-spec.md X): nihil perit; aetas n + I intra
 * aetatem n stat; regula sustentationis post quamque aetatem
 * servatur; sine aqua, rapina et ruinis nihil amittitur.
 *
 * SUSTENTATIO manu structa: gradus dimidii lecti, facies in nucleo
 * pendens, limen superum. */

#include "latina.h"
#include "credo.h"
#include "muri.h"
#include "muri_aureum.h"
#include "filum.h"
#include "piscina.h"
#include <stdio.h>
#include <string.h>

#define VIA_AUREORUM  "exemplaria/castella/aurea/"
#define AUREA_NUMERUS L

hic_manens constans character* constans AUREA[AUREA_NUMERUS] = {
    "crag-8-00-keep", "crag-8-01-shelf", "crag-8-02-well",
    "ring-9-00-ring", "ring-9-01-well", "ring-9-02-hall",
    "ring-9-03-barracks", "ring-9-04-barracks", "ring-9-05-barracks",
    "ring-9-06-barracks", "ring-9-07-barracks", "ring-9-08-barracks",
    "ring-9-09-kitchen", "ring-9-10-kitchen", "ring-9-11-smithy",
    "ring-9-12-store", "ring-9-13-stables", "ring-9-14-chapel",
    "shore-10-00-fort", "shore-10-01-well", "shore-10-02-hall",
    "shore-10-03-chapel", "shore-10-04-kitchen", "shore-10-05-kitchen",
    "shore-10-06-stables", "shore-10-07-smithy", "shore-10-08-store",
    "spur-7-00-neck", "spur-7-01-brow", "spur-7-02-keep",
    "spur-7-03-well", "spur-7-04-stables", "spur-7-05-stables",
    "spur-7-06-barracks", "spur-7-07-barracks", "spur-7-08-barracks",
    "spur-7-09-smithy", "spur-7-10-kitchen", "spur-7-11-kitchen",
    "spur-7-12-store", "tower-1-00-wall", "tower-2-00-wall",
    "tower-3-00-wall", "tower-4-00-wall", "watch-5-00-watchtower",
    "watch-5-01-well", "watch-5-02-stables", "watch-6-00-watchtower",
    "watch-6-01-well", "watch-6-02-stables"
};

/* murum aureum ex titulo legere */
interior b32
_legere (
               Piscina* piscina,
    constans character* titulus,
            MuriAureum* a)
{
    character via[CXXVIII];

    sprintf(via, "%s%s.txt", VIA_AUREORUM, titulus);
    redde muri_aureum_legere(piscina, via, a);
}

/* aetates omnes agere et cum aureo conferre; reddit numerum
 * discrepantiarum */
interior s32
_aureum_probare (
               Piscina* piscina,
    constans character* titulus)
{
       MuriAureum a;
        MuriSumma summa;
              s32 vitia = ZEPHYRUM;
              s32 t;

    si (!_legere(piscina, titulus, &a))
    {
        imprimere("    %s: legi non potest\n", titulus);
        redde I;
    }
    si (   a.aetates_numerus != MURI_AETATES + I
        || a.roboris_numerus
            != a.murus->loci * a.murus->ordines * MURI_STRATA)
    {
        imprimere("    %s: filum mancum\n", titulus);
        redde I;
    }
    per (t = ZEPHYRUM; t <= MURI_AETATES; t++)
    {
        memoriae_index cellulae = (memoriae_index)a.murus->loci
            * (memoriae_index)a.murus->ordines * MURI_STRATA;
        b32 bene = t == ZEPHYRUM ? muri_incipere(a.murus)
            : muri_aetatem_agere(a.murus);

        muri_numerare(a.murus, &summa);
        si (   !bene
            || summa.stantes          != a.aetates[t].stantes
            || summa.lapsae           != a.aetates[t].lapsae
            || summa.ablatae          != a.aetates[t].ablatae
            || muri_digestum(a.murus) != a.aetates[t].digestum
            || (t == VIII && memcmp(a.murus->status,
                    a.imago[ZEPHYRUM], cellulae) != ZEPHYRUM)
            || (t == XVI && memcmp(a.murus->status, a.imago[I],
                    cellulae) != ZEPHYRUM))
        {
            si (vitia == ZEPHYRUM)
            {
                imprimere("    %s: discrepat in aetate %d"
                    " (%u %u %u, expectata %u %u %u)\n", titulus,
                    (integer)t, summa.stantes, summa.lapsae,
                    summa.ablatae, a.aetates[t].stantes,
                    a.aetates[t].lapsae, a.aetates[t].ablatae);
            }
            vitia++;
        }
    }
    redde vitia;
}

/* omnes L muri, omnes aetates, octeto */
interior vacuum
_sectio_aurea (
    CredoContextus* c)
{
    s32 conveniunt = ZEPHYRUM;
    s32 k;

    per (k = ZEPHYRUM; k < AUREA_NUMERUS; k++)
    {
        si (_aureum_probare(c->piscina, AUREA[k]) == ZEPHYRUM)
        {
            conveniunt++;
        }
    }
    imprimere("    %d ex %d muris in omnibus aetatibus conveniunt\n",
        (integer)conveniunt, (integer)AUREA_NUMERUS);
    CREDO_AEQUALIS_S32(conveniunt, AUREA_NUMERUS);
}

/* nihil perit; quod stat prius stetit; sepulta manent; regula
 * sustentationis post quamque aetatem servatur */
interior vacuum
_sectio_proprietates (
    CredoContextus* c)
{
    hic_manens constans character* constans MURI[] = {
        "watch-5-00-watchtower", "spur-7-00-neck", "crag-8-01-shelf",
        "shore-10-02-hall", "ring-9-00-ring"
    };
    s32 w;

    per (w = ZEPHYRUM; w < (s32)(magnitudo(MURI) / magnitudo(MURI[0]));
         w++)
    {
               MuriAureum  a;
                MuriSumma  summa;
                      i32  structae;
                      s32  cellulae;
                       i8* prior;
                      s32  t;
                      s32  i;
                      s32  resurgentes       = ZEPHYRUM;
                      s32  sepultae_mutatae  = ZEPHYRUM;

        CREDO_NECESSE(_legere(c->piscina, MURI[w], &a));
        cellulae  = a.murus->loci * a.murus->ordines * MURI_STRATA;
        prior     = (i8*)piscina_allocare(c->piscina,
            (memoriae_index)cellulae);
        CREDO_VERUM(muri_incipere(a.murus));
        muri_numerare(a.murus, &summa);
        structae = summa.stantes + summa.lapsae + summa.ablatae;
        CREDO_MAIOR_I32(summa.stantes, ZEPHYRUM);
        per (t = I; t <= MURI_AETATES; t++)
        {
            memcpy(prior, a.murus->status, (memoriae_index)cellulae);
            CREDO_VERUM(muri_aetatem_agere(a.murus));
            muri_numerare(a.murus, &summa);
            CREDO_AEQUALIS_I32(summa.stantes + summa.lapsae
                + summa.ablatae, structae);
            per (i = ZEPHYRUM; i < cellulae; i++)
            {
                si (   a.murus->status[i] == MURI_STANS
                    && prior[i]           != MURI_STANS)
                {
                    resurgentes++;
                }
                si (   (prior[i] == MURI_SEPULTA
                        || prior[i] == MURI_NULLA)
                    && a.murus->status[i] != prior[i])
                {
                    sepultae_mutatae++;
                }
            }
            /* iterum vocata nihil invenit */
            CREDO_AEQUALIS_I32(muri_sustinere(a.murus), ZEPHYRUM);
        }
        CREDO_AEQUALIS_S32(resurgentes, ZEPHYRUM);
        CREDO_AEQUALIS_S32(sepultae_mutatae, ZEPHYRUM);
        /* historia aliquid abstulit */
        CREDO_MINOR_I32(summa.stantes, structae);
    }
}

/* sine aqua, rapina et ruinis nihil in sedecim aetatibus amittitur */
interior vacuum
_sectio_quies (
    CredoContextus* c)
{
    hic_manens constans character* constans MURI[] = {
        "watch-6-00-watchtower", "tower-2-00-wall", "ring-9-00-ring"
    };
    s32 w;

    per (w = ZEPHYRUM; w < (s32)(magnitudo(MURI) / magnitudo(MURI[0]));
         w++)
    {
        MuriAureum a;
               i32 initium;
               s32 t;

        CREDO_NECESSE(_legere(c->piscina, MURI[w], &a));
        a.murus->aqua    = ZEPHYRUM;
        a.murus->rapina  = ZEPHYRUM;
        a.murus->ruinae  = ZEPHYRUM;
        CREDO_VERUM(muri_incipere(a.murus));
        initium = muri_digestum(a.murus);
        per (t = I; t <= MURI_AETATES; t++)
        {
            CREDO_VERUM(muri_aetatem_agere(a.murus));
        }
        CREDO_AEQUALIS_I32(muri_digestum(a.murus), initium);
    }
}

/* murus rectus manu structus: omnia strata stant, nexus currens
 * (par: k - I et k; impar: k et k + I) */
interior Murus*
_murus_rectus (
    Piscina* piscina,
        s32  loci,
        s32  ordines,
        b32  clausus)
{
    Murus* m = muri_creare(piscina, loci, ordines);
      s32  k;
      s32  i;

    si (!m)
    {
        redde NIHIL;
    }
    m->clausus = clausus;
    per (k = ZEPHYRUM; k < loci; k++)
    {
        MuriLocus* par    = &m->locus[ZEPHYRUM][k];
        MuriLocus* impar  = &m->locus[I][k];

        par->summum    = ordines;
        impar->summum  = ordines;
        par->sub[ZEPHYRUM]  = k > ZEPHYRUM ? k - I
            : (clausus ? loci - I : -I);
        par->sub[I]           = k;
        impar->sub[ZEPHYRUM]  = k;
        impar->sub[I]         = k + I < loci ? k + I
            : (clausus ? ZEPHYRUM : -I);
    }
    per (i = ZEPHYRUM; i < loci * ordines * MURI_STRATA; i++)
    {
        m->status[i]  = MURI_STANS;
        m->genera[i]  = (i8)(i % MURI_STRATA == I ? MURI_NUCLEUS
            : MURI_FACIES);
        m->robur[i]   = 1000;
    }
    redde m;
}

interior vacuum
_ordinem_ponere (
    Murus* m,
      s32  h,
      s32  d,
       i8  status)
{
    s32 k;

    per (k = ZEPHYRUM; k < m->loci; k++)
    {
        m->status[muri_cellula(m, h, k, d)] = status;
    }
}

/* dimidius lectus: tres ordines continuos prominere licet, quartus
 * cadit */
interior vacuum
_sectio_gradus (
    CredoContextus* c)
{
    /* scala nuclei: (ordo, locus) */
    hic_manens constans s32 SCALA[V][II] = {
        { 0, 0 }, { 1, 0 }, { 2, 1 }, { 3, 1 }, { 4, 2 }
    };
    Murus* m = _murus_rectus(c->piscina, VIII, VI, FALSUM);
      s32  i;

    CREDO_NECESSE_NON_NIHIL(m);
    memset(m->status, MURI_NULLA, (memoriae_index)(VIII * VI
        * MURI_STRATA));
    per (i = ZEPHYRUM; i < V; i++)
    {
        m->status[muri_cellula(m, SCALA[i][ZEPHYRUM], SCALA[i][I], I)]
            = MURI_STANS;
    }
    CREDO_AEQUALIS_I32(muri_sustinere(m), I);
    per (i = ZEPHYRUM; i < IV; i++)
    {
        CREDO_AEQUALIS_S32(m->status[muri_cellula(m,
            SCALA[i][ZEPHYRUM], SCALA[i][I], I)], MURI_STANS);
    }
    CREDO_AEQUALIS_S32(m->status[muri_cellula(m, IV, II, I)],
        MURI_LAPSA);

    /* lectus plenus: columna recta nullum finem habet */
    m = _murus_rectus(c->piscina, VIII, VI, VERUM);
    CREDO_NECESSE_NON_NIHIL(m);
    CREDO_AEQUALIS_I32(muri_sustinere(m), ZEPHYRUM);
}

/* facies in nucleo stante pendet super duos ordines amissos, non
 * super tres */
interior vacuum
_sectio_facies (
    CredoContextus* c)
{
    Murus* m = _murus_rectus(c->piscina, VI, VI, VERUM);

    CREDO_NECESSE_NON_NIHIL(m);
    _ordinem_ponere(m, I, ZEPHYRUM, MURI_ABLATA);
    _ordinem_ponere(m, II, ZEPHYRUM, MURI_ABLATA);
    CREDO_AEQUALIS_I32(muri_sustinere(m), ZEPHYRUM);
    CREDO_AEQUALIS_S32(m->status[muri_cellula(m, III, ZEPHYRUM,
        ZEPHYRUM)], MURI_STANS);

    _ordinem_ponere(m, III, ZEPHYRUM, MURI_ABLATA);
    /* ordines IV et V faciei exterioris: bis sex cellulae */
    CREDO_AEQUALIS_I32(muri_sustinere(m), XII);
    CREDO_AEQUALIS_S32(m->status[muri_cellula(m, IV, ZEPHYRUM,
        ZEPHYRUM)], MURI_LAPSA);
    /* facies interior et nucleus intacti */
    CREDO_AEQUALIS_S32(m->status[muri_cellula(m, V, ZEPHYRUM, II)],
        MURI_STANS);
    CREDO_AEQUALIS_S32(m->status[muri_cellula(m, V, ZEPHYRUM, I)],
        MURI_STANS);

    /* sine nucleo facies non pendet */
    m = _murus_rectus(c->piscina, VI, VI, VERUM);
    CREDO_NECESSE_NON_NIHIL(m);
    _ordinem_ponere(m, I, ZEPHYRUM, MURI_ABLATA);
    _ordinem_ponere(m, II, I, MURI_NULLA);
    _ordinem_ponere(m, III, I, MURI_NULLA);
    _ordinem_ponere(m, IV, I, MURI_NULLA);
    _ordinem_ponere(m, V, I, MURI_NULLA);
    CREDO_AEQUALIS_S32(m->status[muri_cellula(m, II, ZEPHYRUM,
        ZEPHYRUM)], MURI_STANS);
    CREDO_MAIOR_I32(muri_sustinere(m), ZEPHYRUM);
    CREDO_AEQUALIS_S32(m->status[muri_cellula(m, II, ZEPHYRUM,
        ZEPHYRUM)], MURI_LAPSA);
}

/* apertura trium locorum in ordinibus 0 et I; ordo II eam transit */
interior Murus*
_murus_apertus (
    Piscina* piscina,
         i8  genus)
{
    Murus* m = _murus_rectus(piscina, VII, III, FALSUM);
      s32  h;
      s32  k;
      s32  d;

    si (!m)
    {
        redde NIHIL;
    }
    per (h = ZEPHYRUM; h < II; h++)
    {
        per (k = II; k <= IV; k++)
        {
            per (d = ZEPHYRUM; d < MURI_STRATA; d++)
            {
                m->status[muri_cellula(m, h, k, d)] = MURI_NULLA;
            }
        }
    }
    per (k = ZEPHYRUM; k < VII; k++)
    {
        per (d = ZEPHYRUM; d < MURI_STRATA; d++)
        {
            m->genera[muri_cellula(m, II, k, d)] = genus;
        }
    }
    redde m;
}

/* limen superum utroque fine fultum aperturam transit; lapides
 * communes ibidem cadunt (et sustentatio iteratur: facies primo in
 * nucleo pendent, deinde cum eo cadunt) */
interior vacuum
_sectio_limen_superum (
    CredoContextus* c)
{
    Murus* m = _murus_apertus(c->piscina, MURI_LIMEN_SUPERUM);

    CREDO_NECESSE_NON_NIHIL(m);
    CREDO_AEQUALIS_I32(muri_sustinere(m), ZEPHYRUM);
    CREDO_AEQUALIS_S32(m->status[muri_cellula(m, II, III, I)],
        MURI_STANS);

    /* finis sinister trabis sine fulcro: tota cadit */
    m = _murus_apertus(c->piscina, MURI_LIMEN_SUPERUM);
    CREDO_NECESSE_NON_NIHIL(m);
    m->status[muri_cellula(m, I, I, I)]         = MURI_NULLA;
    m->status[muri_cellula(m, I, ZEPHYRUM, I)]  = MURI_NULLA;
    m->status[muri_cellula(m, I, II, I)]        = MURI_NULLA;
    CREDO_MAIOR_I32(muri_sustinere(m), ZEPHYRUM);
    CREDO_AEQUALIS_S32(m->status[muri_cellula(m, II, III, I)],
        MURI_LAPSA);

    m = _murus_apertus(c->piscina, MURI_FACIES);
    CREDO_NECESSE_NON_NIHIL(m);
    /* loci III et IV ordinis II, tria strata */
    CREDO_AEQUALIS_I32(muri_sustinere(m), VI);
    CREDO_AEQUALIS_S32(m->status[muri_cellula(m, II, III, ZEPHYRUM)],
        MURI_LAPSA);
    CREDO_AEQUALIS_S32(m->status[muri_cellula(m, II, II, I)],
        MURI_STANS);
}

/* argumenta mala et ordo vocationum */
interior vacuum
_sectio_fines (
    CredoContextus* c)
{
        Murus* m;
    MuriSumma  summa;
          s32  t;

    CREDO_NIHIL(muri_creare(NIHIL, IV, IV));
    CREDO_NIHIL(muri_creare(c->piscina, ZEPHYRUM, IV));
    CREDO_NIHIL(muri_creare(c->piscina, IV, -I));
    CREDO_FALSUM(muri_incipere(NIHIL));
    CREDO_FALSUM(muri_aetatem_agere(NIHIL));
    CREDO_AEQUALIS_I32(muri_sustinere(NIHIL), ZEPHYRUM);
    CREDO_AEQUALIS_I32(muri_digestum(NIHIL), ZEPHYRUM);
    muri_numerare(NIHIL, &summa);

    m = _murus_rectus(c->piscina, VI, IV, VERUM);
    CREDO_NECESSE_NON_NIHIL(m);
    CREDO_AEQUALIS_S32(m->aetas, -I);
    muri_numerare(m, NIHIL);
    muri_numerare(m, &summa);
    CREDO_AEQUALIS_I32(summa.stantes, VI * IV * MURI_STRATA);
    CREDO_AEQUALIS_I32(summa.lapsae + summa.ablatae, ZEPHYRUM);
    CREDO_AEQUALIS_S32(muri_cellula(m, II, III, I),
        (II * VI + III) * MURI_STRATA + I);
    /* ante muri_incipere aetas agi non potest */
    CREDO_FALSUM(muri_aetatem_agere(m));
    CREDO_VERUM(muri_incipere(m));
    CREDO_AEQUALIS_S32(m->aetas, ZEPHYRUM);
    per (t = I; t <= MURI_AETATES; t++)
    {
        CREDO_VERUM(muri_aetatem_agere(m));
        CREDO_AEQUALIS_S32(m->aetas, t);
    }
    /* historia finita */
    CREDO_FALSUM(muri_aetatem_agere(m));
    CREDO_AEQUALIS_S32(m->aetas, MURI_AETATES);
}

/* idem semen, idem murus; aliud semen, alia historia */
interior vacuum
_sectio_semen (
    CredoContextus* c)
{
            MuriAureum  a;
            MuriAureum  b;
                    i8* primus;
        memoriae_index  cellulae;
                   i32  da;
                   s32  t;

    CREDO_NECESSE(_legere(c->piscina, "tower-1-00-wall", &a));
    CREDO_NECESSE(_legere(c->piscina, "tower-1-00-wall", &b));
    cellulae  = (memoriae_index)a.murus->loci
        * (memoriae_index)a.murus->ordines * MURI_STRATA;
    primus    = (i8*)piscina_allocare(c->piscina, cellulae);
    memcpy(primus, a.murus->status, cellulae);
    CREDO_VERUM(muri_incipere(a.murus));
    CREDO_VERUM(muri_incipere(b.murus));
    per (t = I; t <= MURI_AETATES; t++)
    {
        CREDO_VERUM(muri_aetatem_agere(a.murus));
        CREDO_VERUM(muri_aetatem_agere(b.murus));
    }
    da = muri_digestum(a.murus);
    CREDO_AEQUALIS_I32(muri_digestum(b.murus), da);

    /* murus restitutus et iterum inceptus eandem historiam agit:
     * muri_incipere damnum vetus purgat */
    memcpy(a.murus->status, primus, cellulae);
    CREDO_VERUM(muri_incipere(a.murus));
    per (t = I; t <= MURI_AETATES; t++)
    {
        CREDO_VERUM(muri_aetatem_agere(a.murus));
    }
    CREDO_AEQUALIS_I32(muri_digestum(a.murus), da);

    CREDO_NECESSE(_legere(c->piscina, "tower-1-00-wall", &b));
    b.murus->semen += I;
    CREDO_VERUM(muri_incipere(b.murus));
    per (t = I; t <= MURI_AETATES; t++)
    {
        CREDO_VERUM(muri_aetatem_agere(b.murus));
    }
    CREDO_INAEQUALITAS_I32(muri_digestum(b.murus), da);
}

interior f64
_planum (
    vacuum* datum,
       f64  x,
       f64  z)
{
    (vacuum)datum;
    (vacuum)x;
    (vacuum)z;
    redde 0.0;
}

/* DOMUS, nullum castellum: anguli IV recti sine turribus, saxum
 * molle, muri tenues humiles, sine pinnis fasciisque; in fronte ostium
 * et fenestrae duae */
interior vacuum
_domum_parare (
    MuriConsilium* consilium,
    MuriPraecepta* praecepta)
{
    memset(consilium, ZEPHYRUM, magnitudo(*consilium));
    consilium->clausus                       = VERUM;
    consilium->vertices_numerus              = IV;
    consilium->vertices[I].x                 = 16.0;
    consilium->vertices[II].x                = 16.0;
    consilium->vertices[II].z                = 10.0;
    consilium->vertices[III].z               = 10.0;
    consilium->fenestrae_numerus             = III;
    consilium->fenestrae[ZEPHYRUM].s         = 8.0;
    consilium->fenestrae[ZEPHYRUM].imum      = -I;
    consilium->fenestrae[ZEPHYRUM].summum    = III;
    consilium->fenestrae[ZEPHYRUM].latitudo  = 1.0;
    consilium->fenestrae[I].s                = 3.5;
    consilium->fenestrae[I].imum             = II;
    consilium->fenestrae[I].summum           = III;
    consilium->fenestrae[I].latitudo         = 0.8;
    consilium->fenestrae[II]                 = consilium->fenestrae[I];
    consilium->fenestrae[II].s               = 12.5;

    *praecepta                = muri_praecepta_ordinaria();
    praecepta->lapis.cellula  = 1.2;
    praecepta->lapis.facies   = 1500;
    praecepta->lapis.nucleus  = 900;
    praecepta->ordines        = VII;
    praecepta->crassitudo     = 1.2;
    praecepta->pinnae         = ZEPHYRUM;
    praecepta->fasciae        = FALSUM;
    praecepta->semen          = VII;
}

/* cellulae frontis (cursus 0) prope s, in ordine supra humum: quot
 * genus aut statum dent */
interior s32
_in_fronte (
    constans Murus* m,
               f64  s,
               f64  dimidium,
               s32  supra,
                i8  status)
{
    s32 numerus = ZEPHYRUM;
    s32 k;

    per (k = ZEPHYRUM; k < m->loci; k++)
    {
                     s32 h = supra + m->locus[ZEPHYRUM][k].ordo_cursus;
        constans MuriLocus* l = &m->locus[h & I][k];

        si (   l->segmentum == ZEPHYRUM && l->s > s - dimidium
            && l->s < s + dimidium
            && m->status[muri_cellula(m, h, k, ZEPHYRUM)] == status)
        {
            numerus++;
        }
    }
    redde numerus;
}

interior vacuum
_sectio_domus (
    CredoContextus* c)
{
    MuriConsilium  consilium;
    MuriConsilium  prava;
    MuriPraecepta  praecepta;
            Murus* m;
        MuriSumma  nova;
        MuriSumma  vetus;
              s32  limina  = ZEPHYRUM;
              s32  ordo;
              s32  t;
              s32  i;

    _domum_parare(&consilium, &praecepta);
    m = muri_struere(c->piscina, &consilium, &praecepta, _planum,
        NIHIL);
    CREDO_NECESSE_NON_NIHIL(m);

    CREDO_GRADUS("cursus quattuor, sine turribus; summum planum");
    CREDO_AEQUALIS_S32(m->via->numerus, IV);
    CREDO_AEQUALIS_S32(m->via->segmenta[ZEPHYRUM].foramina_numerus,
        III);
    CREDO_AEQUALIS_S32(m->via->segmenta[I].foramina_numerus, ZEPHYRUM);
    CREDO_AEQUALIS_S32(_in_fronte(m, 8.0, 8.0, VI, MURI_NULLA),
        ZEPHYRUM);
    CREDO_VERUM(_in_fronte(m, 8.0, 8.0, VI, MURI_STANS) > X);

    CREDO_GRADUS("ostium ab humo patet, fenestrae ab ordine II");
    per (ordo = ZEPHYRUM; ordo <= III; ordo++)
    {
        CREDO_AEQUALIS_S32(_in_fronte(m, 8.0, 1.0, ordo, MURI_STANS),
            ZEPHYRUM);
        CREDO_VERUM(_in_fronte(m, 8.0, 1.0, ordo, MURI_NULLA)
            > ZEPHYRUM);
        per (i = I; i <= II; i++)
        {
            CREDO_AEQUALIS_S32(_in_fronte(m, consilium.fenestrae[i].s,
                0.8, ordo, MURI_NULLA) > ZEPHYRUM, ordo >= II);
        }
    }

    CREDO_GRADUS("supra aperturas omnia limine tenentur: nihil cadit");
    CREDO_AEQUALIS_S32(_in_fronte(m, 8.0, 8.0, IV, MURI_NULLA),
        ZEPHYRUM);
    per (i = ZEPHYRUM; i < m->loci * m->ordines * MURI_STRATA; i++)
    {
        limina += m->genera[i] == MURI_LIMEN_SUPERUM ? I : ZEPHYRUM;
        CREDO_FALSUM(m->genera[i] == MURI_FASCIA);
    }
    CREDO_VERUM(limina >= III * III * MURI_STRATA);
    CREDO_NECESSE(muri_incipere(m));
    CREDO_AEQUALIS_I32(muri_sustinere(m), ZEPHYRUM);

    CREDO_GRADUS("ruina ut in castello: nihil perit");
    muri_numerare(m, &nova);
    per (t = I; t <= MURI_AETATES; t++)
    {
        CREDO_NECESSE(muri_aetatem_agere(m));
    }
    muri_numerare(m, &vetus);
    CREDO_VERUM(vetus.stantes < nova.stantes);
    CREDO_AEQUALIS_I32(vetus.stantes + vetus.lapsae + vetus.ablatae,
        nova.stantes);

    CREDO_GRADUS("fenestrae pravae murum negant");
    prava                      = consilium;
    prava.fenestrae[I].cursus  = IV;
    CREDO_NIHIL(muri_struere(c->piscina, &prava, &praecepta, _planum,
        NIHIL));
    prava                  = consilium;
    prava.fenestrae[II].s  = 15.5;
    CREDO_NIHIL(muri_struere(c->piscina, &prava, &praecepta, _planum,
        NIHIL));
    prava                    = consilium;
    prava.fenestrae_numerus  = VII;
    per (i = III; i < VII; i++)
    {
        prava.fenestrae[i] = prava.fenestrae[I];
    }
    CREDO_NIHIL(muri_struere(c->piscina, &prava, &praecepta, _planum,
        NIHIL));
    prava.fenestrae_numerus = MURI_FENESTRAE_MAXIMAE + I;
    CREDO_NIHIL(muri_struere(c->piscina, &prava, &praecepta, _planum,
        NIHIL));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "aurea", _sectio_aurea, NIHIL, NIHIL, NIHIL, NIHIL },
    { "proprietates", _sectio_proprietates, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "quies", _sectio_quies, NIHIL, NIHIL, NIHIL, NIHIL },
    { "gradus", _sectio_gradus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "facies", _sectio_facies, NIHIL, NIHIL, NIHIL, NIHIL },
    { "limen_superum", _sectio_limen_superum, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "fines", _sectio_fines, NIHIL, NIHIL, NIHIL, NIHIL },
    { "semen", _sectio_semen, NIHIL, NIHIL, NIHIL, NIHIL },
    { "domus", _sectio_domus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("muri", SECTIONES);
}
