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

/* quod filum aureum de una aetate dicit */
nomen structura {
    i32 stantes;
    i32 lapsae;
    i32 ablatae;
    i32 digestum;
} AetasAurea;

nomen structura {
         Murus* murus;
    AetasAurea  aetates[MURI_AETATES + I];
           s32  aetates_numerus;
            i8* imago[II];      /* status ad aetates VIII et XVI */
           s32  roboris_numerus;
} Aureum;

nomen structura {
    constans i8* p;
    constans i8* finis;
} Lector;

interior vacuum
_spatia (
    Lector* l)
{
    dum (   l->p < l->finis
         && (*l->p == ' ' || *l->p == '\t' || *l->p == '\r'))
    {
        l->p++;
    }
}

interior vacuum
_lineam_finire (
    Lector* l)
{
    dum (l->p < l->finis && *l->p != '\n')
    {
        l->p++;
    }
    si (l->p < l->finis)
    {
        l->p++;
    }
}

interior b32
_verbum (
       Lector* l,
    character* capsa,
          i32  capacitas)
{
    i32 n = ZEPHYRUM;

    _spatia(l);
    dum (   l->p < l->finis && *l->p != ' ' && *l->p != '\t'
         && *l->p != '\r' && *l->p != '\n' && n + I < capacitas)
    {
        capsa[n++] = (character)*l->p++;
    }
    capsa[n] = '\0';
    redde n > ZEPHYRUM;
}

/* numerus decimalis, signo permisso; valor ut i32 (semen totum
 * capit), vocans in s32 vertit */
interior b32
_numerus (
    Lector* l,
       i32* valor)
{
    b32 negativus  = FALSUM;
    b32 aliquid    = FALSUM;
    i32 v          = ZEPHYRUM;

    _spatia(l);
    si (l->p < l->finis && *l->p == '-')
    {
        negativus = VERUM;
        l->p++;
    }
    dum (l->p < l->finis && *l->p >= '0' && *l->p <= '9')
    {
        v        = v * X + (i32)(*l->p - '0');
        aliquid  = VERUM;
        l->p++;
    }
    *valor = negativus ? (i32)(-(s32)v) : v;
    redde aliquid;
}

interior s32
_signatus (
    Lector* l)
{
    i32 v = ZEPHYRUM;

    (vacuum)_numerus(l, &v);
    redde (s32)v;
}

interior i32
_hexadecimalis (
    Lector* l)
{
    i32 v = ZEPHYRUM;

    _spatia(l);
    per (;;)
    {
        i32 c;

        si (l->p >= l->finis)
        {
            frange;
        }
        c = (i32)*l->p;
        si (c >= '0' && c <= '9')
        {
            c -= '0';
        }
        alioquin si (c >= 'a' && c <= 'f')
        {
            c = c - 'a' + X;
        }
        alioquin
        {
            frange;
        }
        v = (v << IV) | c;
        l->p++;
    }
    redde v;
}

/* notas (una per locum) in seriem ad cellulas ordinis h, strati d */
interior vacuum
_notas (
             Lector* l,
    constans  Murus* m,
                 i8* series,
                s32  h,
                s32  d)
{
    s32 k;

    _spatia(l);
    per (k = ZEPHYRUM; k < m->loci && l->p < l->finis; k++)
    {
        series[muri_cellula(m, h, k, d)] = (i8)(*l->p - '0');
        l->p++;
    }
}

/* filum aureum legere; FALSUM si deest aut mancum */
interior b32
_aureum_legere (
               Piscina* piscina,
    constans character* titulus,
                Aureum* a)
{
    character  via[CXXVIII];
    character  verbum[XXXII];
       chorda  textus;
       Lector  l;
        Murus* m      = NIHIL;
          s32  loci   = ZEPHYRUM;
          i32  semen  = ZEPHYRUM;

    memset(a, ZEPHYRUM, magnitudo(*a));
    sprintf(via, "%s%s.txt", VIA_AUREORUM, titulus);
    textus = filum_legere_totum(via, piscina);
    si (textus.mensura == ZEPHYRUM)
    {
        redde FALSUM;
    }
    l.p      = textus.datum;
    l.finis  = textus.datum + textus.mensura;
    dum (l.p < l.finis)
    {
        si (!_verbum(&l, verbum, XXXII) || verbum[ZEPHYRUM] == '#')
        {
            _lineam_finire(&l);
            perge;
        }
        si (!strcmp(verbum, "places"))
        {
            loci = _signatus(&l);
        }
        alioquin si (!strcmp(verbum, "courses"))
        {
            memoriae_index cellulae;

            m = muri_creare(piscina, loci, _signatus(&l));
            si (!m)
            {
                redde FALSUM;
            }
            cellulae = (memoriae_index)m->loci
                * (memoriae_index)m->ordines * MURI_STRATA;
            m->semen = semen;
            a->murus = m;
            a->imago[ZEPHYRUM]  = (i8*)piscina_allocare(piscina,
                cellulae);
            a->imago[I]         = (i8*)piscina_allocare(piscina,
                cellulae);
            memset(a->imago[ZEPHYRUM], ZEPHYRUM, cellulae);
            memset(a->imago[I], ZEPHYRUM, cellulae);
        }
        alioquin si (!m)
        {
            /* "seed" ante "places" venit */
            si (!strcmp(verbum, "seed"))
            {
                (vacuum)_numerus(&l, &semen);
            }
        }
        alioquin si (!strcmp(verbum, "closed"))
        {
            m->clausus = _signatus(&l) != ZEPHYRUM;
        }
        alioquin si (!strcmp(verbum, "parapet"))
        {
            m->pinnae = _signatus(&l);
        }
        alioquin si (!strcmp(verbum, "water"))
        {
            m->aqua = _signatus(&l);
        }
        alioquin si (!strcmp(verbum, "rob"))
        {
            m->rapina = _signatus(&l);
        }
        alioquin si (!strcmp(verbum, "falls"))
        {
            m->ruinae = _signatus(&l);
        }
        alioquin si (!strcmp(verbum, "gate"))
        {
            m->porta = _signatus(&l) != ZEPHYRUM;
        }
        alioquin si (!strcmp(verbum, "brick"))
        {
            m->lateres = _signatus(&l) != ZEPHYRUM;
        }
        alioquin si (!strcmp(verbum, "place"))
        {
                  s32  par  = _signatus(&l);
                  s32  k    = _signatus(&l);
            MuriLocus* locus;

            si (   par < ZEPHYRUM || par > I || k < ZEPHYRUM
                || k >= m->loci)
            {
                redde FALSUM;
            }
            locus                 = &m->locus[par][k];
            locus->humus          = _signatus(&l);
            locus->summum         = _signatus(&l);
            locus->turris         = _signatus(&l) != ZEPHYRUM;
            locus->prope_portam   = _signatus(&l) != ZEPHYRUM;
            locus->sub[ZEPHYRUM]  = _signatus(&l);
            locus->sub[I]         = _signatus(&l);
        }
        alioquin si (   !strcmp(verbum, "kind")
                     || !strcmp(verbum, "first"))
        {
            s32 h = _signatus(&l);
            s32 d = _signatus(&l);

            si (   h < ZEPHYRUM || h >= m->ordines || d < ZEPHYRUM
                || d >= MURI_STRATA)
            {
                redde FALSUM;
            }
            _notas(&l, m, verbum[ZEPHYRUM] == 'k' ? m->genera
                : m->status, h, d);
        }
        alioquin si (!strcmp(verbum, "state"))
        {
            s32 t = _signatus(&l);
            s32 h = _signatus(&l);
            s32 d = _signatus(&l);

            si (   (t != VIII && t != XVI) || h < ZEPHYRUM
                || h >= m->ordines || d < ZEPHYRUM || d >= MURI_STRATA)
            {
                redde FALSUM;
            }
            _notas(&l, m, a->imago[t == VIII ? ZEPHYRUM : I], h, d);
        }
        alioquin si (!strcmp(verbum, "r"))
        {
            s32 cellulae = m->loci * m->ordines * MURI_STRATA;
            i32 v;

            dum (a->roboris_numerus < cellulae && _numerus(&l, &v))
            {
                m->robur[a->roboris_numerus++] = (s32)v;
            }
        }
        alioquin si (!strcmp(verbum, "round"))
        {
            s32 t = _signatus(&l);

            si (t != a->aetates_numerus || t > MURI_AETATES)
            {
                redde FALSUM;
            }
            a->aetates[t].stantes   = (i32)_signatus(&l);
            a->aetates[t].lapsae    = (i32)_signatus(&l);
            a->aetates[t].ablatae   = (i32)_signatus(&l);
            a->aetates[t].digestum  = _hexadecimalis(&l);
            a->aetates_numerus++;
        }
        _lineam_finire(&l);
    }
    redde m != NIHIL;
}

/* aetates omnes agere et cum aureo conferre; reddit numerum
 * discrepantiarum */
interior s32
_aureum_probare (
               Piscina* piscina,
    constans character* titulus)
{
       Aureum a;
    MuriSumma summa;
          s32 vitia = ZEPHYRUM;
          s32 t;

    si (!_aureum_legere(piscina, titulus, &a))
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
               Aureum  a;
            MuriSumma  summa;
                  i32  structae;
                  s32  cellulae;
                   i8* prior;
                  s32  t;
                  s32  i;
                  s32  resurgentes       = ZEPHYRUM;
                  s32  sepultae_mutatae  = ZEPHYRUM;

        CREDO_NECESSE(_aureum_legere(c->piscina, MURI[w], &a));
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
        Aureum a;
           i32 initium;
           s32 t;

        CREDO_NECESSE(_aureum_legere(c->piscina, MURI[w], &a));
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
            Aureum  a;
            Aureum  b;
                i8* primus;
    memoriae_index  cellulae;
               i32  da;
               s32  t;

    CREDO_NECESSE(_aureum_legere(c->piscina, "tower-1-00-wall", &a));
    CREDO_NECESSE(_aureum_legere(c->piscina, "tower-1-00-wall", &b));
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

    CREDO_NECESSE(_aureum_legere(c->piscina, "tower-1-00-wall", &b));
    b.murus->semen += I;
    CREDO_VERUM(muri_incipere(b.murus));
    per (t = I; t <= MURI_AETATES; t++)
    {
        CREDO_VERUM(muri_aetatem_agere(b.murus));
    }
    CREDO_INAEQUALITAS_I32(muri_digestum(b.murus), da);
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
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("muri", SECTIONES);
}
