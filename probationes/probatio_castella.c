/* probatio_castella.c - Castella: situs, forma humi, consilia murorum.
 *
 * AUREA: muri principales officinae (non areae) e_x semine et genere
 * denuo structi cum filis aureis conferuntur: loci, summa, fulcra,
 * genera, status primus, robur - deinde tota ruina. Consilium numeris
 * fluitantibus fit; convenientia hic octeto exigitur. */

#include "latina.h"
#include "credo.h"
#include "castella.h"
#include "muri.h"
#include "muri_aureum.h"
#include "piscina.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define VIA_AUREORUM  "exemplaria/castella/aurea/"

/* murus aureus et praecepta quibus officina eum fecit */
nomen structura {
    constans character* titulus;
                   s32  genus;
                   i32  semen;
                   s32  opus;
                   s32  ruinae;     /* praeceptum officinae */
                   s32  lapis;      /* 0 granitum, I arenarius,
                                     * II calcarius, III arenarius
                                     * sine fasciis */
} Exemplum;

hic_manens constans Exemplum EXEMPLA[] = {
    { "watch-5-00-watchtower", CASTELLA_SPECULA, 5, 0, 4, 0 },
    { "watch-6-00-watchtower", CASTELLA_SPECULA, 6, 0, 4, 0 },
    { "tower-1-00-wall", CASTELLA_PROBA, 1, 0, 4, 0 },
    { "tower-2-00-wall", CASTELLA_PROBA, 2, 0, 8, 0 },
    { "tower-3-00-wall", CASTELLA_PROBA, 3, 0, 4, 0 },
    { "tower-4-00-wall", CASTELLA_PROBA, 4, 0, 4, 3 },
    { "ring-9-00-ring", CASTELLA_ANULUS, 9, 0, 8, 0 },
    { "spur-7-00-neck", CASTELLA_PROMUNTURIUM, 7, 0, 4, 0 },
    { "spur-7-01-brow", CASTELLA_PROMUNTURIUM, 7, 1, 4, 0 },
    { "spur-7-02-keep", CASTELLA_PROMUNTURIUM, 7, 2, 4, 0 },
    { "crag-8-00-keep", CASTELLA_RUPES, 8, 0, 4, 2 },
    { "crag-8-01-shelf", CASTELLA_RUPES, 8, 1, 4, 2 },
    { "shore-10-00-fort", CASTELLA_LITUS, 10, 0, 4, 0 }
};

#define EXEMPLA_NUMERUS \
    ((s32)(magnitudo(EXEMPLA) / magnitudo(EXEMPLA[0])))

/* aqua, rapina et lateres e_x capite fili aurei; ruinae et lapis e_x
 * tabula (filum ea non dicit) */
interior Castellum*
_struere (
              Piscina* piscina,
    constans Exemplum* e,
       constans Murus* aureus)
{
    CastellaPraecepta p = castella_praecepta_ordinaria();

    p.genus         = e->genus;
    p.semen         = e->semen;
    p.muri.aqua     = aureus->aqua;
    p.muri.rapina   = aureus->rapina;
    p.muri.ruinae   = e->ruinae;
    p.muri.lateres  = aureus->lateres;
    si (e->lapis == I || e->lapis == III)
    {
        p.muri.lapis    = muri_lapis_arenarius();
        p.muri.fasciae  = e->lapis != III;
    }
    alioquin si (e->lapis == II)
    {
        p.muri.lapis = muri_lapis_calcarius();
    }
    redde castella_struere(piscina, &p);
}

/* murum structum cum aureo conferre; reddit numerum discrepantiarum
 * et primam nuntiat */
interior s32
_conferre (
    constans character* titulus,
        constans Murus* m,
        constans Murus* a)
{
    s32 vitia = ZEPHYRUM;
    s32 par;
    s32 k;
    s32 c;

    si (   m->loci    != a->loci || m->ordines != a->ordines
        || m->clausus != a->clausus || m->pinnae != a->pinnae
        || m->ruinae  != a->ruinae || m->porta != a->porta
        || m->semen   != a->semen)
    {
        imprimere("    %s: caput discrepat: loci %d/%d ordines %d/%d"
            " ruinae %d/%d porta %d/%d semen %u/%u\n", titulus,
            (integer)m->loci, (integer)a->loci, (integer)m->ordines,
            (integer)a->ordines, (integer)m->ruinae,
            (integer)a->ruinae, (integer)m->porta, (integer)a->porta,
            m->semen, a->semen);
        redde I;
    }
    per (par = ZEPHYRUM; par < II; par++)
    {
        per (k = ZEPHYRUM; k < m->loci; k++)
        {
            constans MuriLocus* x = &m->locus[par][k];
            constans MuriLocus* y = &a->locus[par][k];

            si (   x->humus != y->humus || x->summum != y->summum
                || x->turris != y->turris
                || x->prope_portam != y->prope_portam
                || x->sub[ZEPHYRUM] != y->sub[ZEPHYRUM]
                || x->sub[I] != y->sub[I])
            {
                si (vitia == ZEPHYRUM)
                {
                    imprimere("    %s: locus %d/%d: humus %d/%d"
                        " summum %d/%d turris %d/%d porta %d/%d"
                        " sub %d,%d/%d,%d\n", titulus, (integer)par,
                        (integer)k, (integer)x->humus,
                        (integer)y->humus, (integer)x->summum,
                        (integer)y->summum, (integer)x->turris,
                        (integer)y->turris, (integer)x->prope_portam,
                        (integer)y->prope_portam,
                        (integer)x->sub[ZEPHYRUM], (integer)x->sub[I],
                        (integer)y->sub[ZEPHYRUM], (integer)y->sub[I]);
                }
                vitia++;
            }
        }
    }
    si (vitia)
    {
        imprimere("    %s: %d loci discrepant\n", titulus,
            (integer)vitia);
        redde vitia;
    }
    per (c = ZEPHYRUM; c < m->loci * m->ordines * MURI_STRATA; c++)
    {
        si (   m->genera[c] != a->genera[c]
            || m->status[c] != a->status[c]
            || m->robur[c]  != a->robur[c])
        {
            si (vitia == ZEPHYRUM)
            {
                imprimere("    %s: cellula %d (h %d k %d d %d): genus"
                    " %d/%d status %d/%d robur %d/%d\n", titulus,
                    (integer)c, (integer)(c / III / m->loci),
                    (integer)(c / III % m->loci), (integer)(c % III),
                    (integer)m->genera[c], (integer)a->genera[c],
                    (integer)m->status[c], (integer)a->status[c],
                    (integer)m->robur[c], (integer)a->robur[c]);
            }
            vitia++;
        }
    }
    si (vitia)
    {
        imprimere("    %s: %d cellulae discrepant\n", titulus,
            (integer)vitia);
    }
    redde vitia;
}

/* muri principales officinae denuo structi aureis pares sunt, et
 * ruina eorum eadem */
interior vacuum
_sectio_aurea (
    CredoContextus* c)
{
    s32 pares = ZEPHYRUM;
    s32 i;

    per (i = ZEPHYRUM; i < EXEMPLA_NUMERUS; i++)
    {
        constans Exemplum* e = &EXEMPLA[i];
                character  via[CXXVIII];
               MuriAureum  aureum;
                Castellum* castellum;
                    Murus* m;
                      s32  t;
                      b32  bene = VERUM;

        sprintf(via, "%s%s.txt", VIA_AUREORUM, e->titulus);
        CREDO_NECESSE(muri_aureum_legere(c->piscina, via, &aureum));
        castellum = _struere(c->piscina, e, aureum.murus);
        CREDO_NECESSE_NON_NIHIL(castellum);
        si (e->opus >= castellum->opera_numerus)
        {
            imprimere("    %s: opus %d deest (%d opera)\n", e->titulus,
                (integer)e->opus, (integer)castellum->opera_numerus);
            perge;
        }
        m = castellum->opera[e->opus].murus;
        si (_conferre(e->titulus, m, aureum.murus) != ZEPHYRUM)
        {
            perge;
        }
        per (t = ZEPHYRUM; t <= MURI_AETATES && bene; t++)
        {
            bene = t == ZEPHYRUM ? muri_incipere(m)
                : muri_aetatem_agere(m);
            si (bene && muri_digestum(m) != aureum.aetates[t].digestum)
            {
                imprimere("    %s: ruina discrepat in aetate %d\n",
                    e->titulus, (integer)t);
                bene = FALSUM;
            }
        }
        si (bene)
        {
            pares++;
        }
    }
    imprimere("    %d e_x %d muris structis aureis pares\n",
        (integer)pares, (integer)EXEMPLA_NUMERUS);
    CREDO_AEQUALIS_S32(pares, EXEMPLA_NUMERUS);
}

interior b32
_prope (
    f64 a,
    f64 b,
    f64 tolerantia)
{
    redde fabs(a - b) <= tolerantia;
}

/* digestum muri structi: genera, status, robur */
interior i32
_digestum_structi (
    constans Murus* m)
{
    i32 h = 0x811C9DC5u;
    s32 c;

    per (c = ZEPHYRUM; c < m->loci * m->ordines * MURI_STRATA; c++)
    {
        h ^= (i32)m->genera[c] | ((i32)m->status[c] << VIII);
        h *= 0x01000193u;
        h ^= (i32)m->robur[c];
        h *= 0x01000193u;
    }
    redde h;
}

/* omne genus, duodecim semina: struitur, aliquid stat, et quod
 * structum est se sustinet (quod stare non potuit sublatum est) */
interior vacuum
_sectio_genera (
    CredoContextus* c)
{
    s32 genus;
    i32 semen;
    s32 w;

    per (genus = CASTELLA_ANULUS; genus <= CASTELLA_PROBA; genus++)
    {
        per (semen = I; semen <= XII; semen++)
        {
            CastellaPraecepta  p = castella_praecepta_ordinaria();
                    Castellum* castellum;

            p.genus    = genus;
            p.semen    = semen;
            castellum  = castella_struere(c->piscina, &p);
            CREDO_NECESSE_NON_NIHIL(castellum);
            CREDO_AEQUALIS_S32(castellum->genus, genus);
            CREDO_MAIOR_S32(castellum->opera_numerus, ZEPHYRUM);
            per (w = ZEPHYRUM; w < castellum->opera_numerus; w++)
            {
                    Murus* m = castellum->opera[w].murus;
                MuriSumma  summa;

                CREDO_NECESSE_NON_NIHIL(m);
                CREDO_NON_NIHIL(castellum->opera[w].titulus);
                muri_numerare(m, &summa);
                CREDO_MAIOR_I32(summa.stantes, C);
                CREDO_AEQUALIS_I32(summa.lapsae + summa.ablatae,
                    ZEPHYRUM);
                CREDO_AEQUALIS_I32(muri_sustinere(m), ZEPHYRUM);
                CREDO_AEQUALIS_S32(m->aetas, -I);
                CREDO_NON_NIHIL(m->via);
                CREDO_VERUM(m->passus > 1.0 && m->passus < 3.5);
            }
        }
    }
}

/* digestum omnium murorum castelli, cum locis */
interior i32
_digestum_castelli (
    constans Castellum* castellum)
{
    i32 h = 0x811C9DC5u;
    s32 w;

    per (w = ZEPHYRUM; w < castellum->opera_numerus; w++)
    {
        constans Murus* m = castellum->opera[w].murus;

        h ^= (i32)m->loci | ((i32)m->ordines << XVI);
        h *= 0x01000193u;
        h ^= _digestum_structi(m);
        h *= 0x01000193u;
    }
    redde h;
}

/* FIXA: digesta castellorum per genus, semina I .. VIII, et unum cum
 * turribus magnis. Haec NON ab officina veniunt: statum huius
 * bibliothecae figunt (die 2026-12-24), ut mutatio regulae quam muri
 * aurei non tangunt appareat. Qui regulam sciens mutat, tabulam
 * renovat. */
hic_manens constans i32 FIXA[VI] = {
    0x6C0DD1AAu, 0x4E5B1596u, 0x752FADFAu, 0x34C5A843u, 0x68C8D96Au,
    0xB7BEABA0u
};

interior vacuum
_sectio_fixa (
    CredoContextus* c)
{
    CastellaPraecepta p;
                  i32 digestum;
                  i32 semen;
                  s32 genus;

    per (genus = CASTELLA_ANULUS; genus <= CASTELLA_SPECULA; genus++)
    {
        digestum = 0x811C9DC5u;
        per (semen = I; semen <= VIII; semen++)
        {
            Castellum* castellum;

            p          = castella_praecepta_ordinaria();
            p.genus    = genus;
            p.semen    = semen;
            castellum  = castella_struere(c->piscina, &p);
            CREDO_NECESSE_NON_NIHIL(castellum);
            digestum ^= _digestum_castelli(castellum);
            digestum *= 0x01000193u;
        }
        si (digestum != FIXA[genus])
        {
            imprimere("    fixa: genus %d digestum 0x%08Xu\n",
                (integer)genus, digestum);
        }
        CREDO_AEQUALIS_I32(digestum, FIXA[genus]);
    }
    /* turres magnae: murus turris solae ad IV coercetur */
    digestum = 0x811C9DC5u;
    per (genus = CASTELLA_RUPES; genus <= CASTELLA_SPECULA;
         genus += II)
    {
        Castellum* castellum;

        p              = castella_praecepta_ordinaria();
        p.genus        = genus;
        p.semen        = III;
        p.muri.turris  = 9.0;
        castellum      = castella_struere(c->piscina, &p);
        CREDO_NECESSE_NON_NIHIL(castellum);
        si (genus == CASTELLA_SPECULA)
        {
            /* radius 10.8: dimidium 5.4 ad IV coercetur */
            CREDO_VERUM(_prope(
                castellum->opera[ZEPHYRUM].praecepta.crassitudo, 4.0,
                1e-12));
        }
        digestum ^= _digestum_castelli(castellum);
        digestum *= 0x01000193u;
    }
    si (digestum != FIXA[V])
    {
        imprimere("    fixa: turres magnae digestum 0x%08Xu\n",
            digestum);
    }
    CREDO_AEQUALIS_I32(digestum, FIXA[V]);
}

/* idem semen, idem castellum; aliud semen, aliud; genus e_x semine */
interior vacuum
_sectio_semen (
    CredoContextus* c)
{
    CastellaPraecepta  p = castella_praecepta_ordinaria();
            Castellum* a;
            Castellum* b;
                  s32  visa[V];
                  i32  semen;
                  s32  g;

    p.genus  = CASTELLA_ANULUS;
    p.semen  = XXI;
    a        = castella_struere(c->piscina, &p);
    b        = castella_struere(c->piscina, &p);
    CREDO_NECESSE_NON_NIHIL(a);
    CREDO_NECESSE_NON_NIHIL(b);
    CREDO_AEQUALIS_S32(a->opera[ZEPHYRUM].murus->loci,
        b->opera[ZEPHYRUM].murus->loci);
    CREDO_AEQUALIS_I32(_digestum_structi(a->opera[ZEPHYRUM].murus),
        _digestum_structi(b->opera[ZEPHYRUM].murus));
    p.semen  = XXII;
    b        = castella_struere(c->piscina, &p);
    CREDO_NECESSE_NON_NIHIL(b);
    CREDO_INAEQUALITAS_I32(
        _digestum_structi(a->opera[ZEPHYRUM].murus),
        _digestum_structi(b->opera[ZEPHYRUM].murus));

    /* QUODLIBET: quinque genera situs, omnia aliquando */
    memset(visa, ZEPHYRUM, magnitudo(visa));
    p.genus = CASTELLA_QUODLIBET;
    per (semen = ZEPHYRUM; semen < LX; semen++)
    {
        p.semen  = semen;
        g        = castella_genus(&p);
        CREDO_VERUM(g >= CASTELLA_ANULUS && g <= CASTELLA_SPECULA);
        visa[g]++;
    }
    per (g = ZEPHYRUM; g < V; g++)
    {
        CREDO_MAIOR_S32(visa[g], ZEPHYRUM);
    }
    p.genus = CASTELLA_LITUS;
    CREDO_AEQUALIS_S32(castella_genus(&p), CASTELLA_LITUS);
}

/* specula: turris una rotunda, alta, ostium supra manum */
interior vacuum
_sectio_specula (
    CredoContextus* c)
{
    CastellaPraecepta  p = castella_praecepta_ordinaria();
            Castellum* castellum;
                Murus* m;
                  s32  k;
                  s32  aperturae  = ZEPHYRUM;
                  s32  limina     = ZEPHYRUM;
                  s32  i;

    p.genus    = CASTELLA_SPECULA;
    p.semen    = V;
    castellum  = castella_struere(c->piscina, &p);
    CREDO_NECESSE_NON_NIHIL(castellum);
    CREDO_AEQUALIS_S32(castellum->opera_numerus, I);
    CREDO_FALSUM(castellum->porta);
    m = castellum->opera[ZEPHYRUM].murus;
    CREDO_VERUM(m->clausus);
    CREDO_AEQUALIS_S32(m->via->numerus, I);
    /* radius 7.2: murus dimidio radii crassus */
    CREDO_VERUM(_prope(castellum->opera[ZEPHYRUM].praecepta.crassitudo,
        3.6, 1e-12));
    /* radius 7.2: circuitus 2 pi r */
    CREDO_VERUM(_prope(m->via->summa, 2.0 * 3.141592653589793 * 7.2,
        1e-9));
    /* XXI ordines et pinnae supra humum (castella-spec C2) */
    CREDO_VERUM(m->ordines >= XXIII && m->ordines <= XXVI);
    per (k = ZEPHYRUM; k < m->loci; k++)
    {
        constans MuriLocus* l = &m->locus[ZEPHYRUM][k];

        CREDO_VERUM(l->turris);
        /* punctum in circulo, via intro ad centrum */
        CREDO_VERUM(_prope(sqrt(l->x * l->x + l->z * l->z), 7.2,
            1e-9));
        CREDO_VERUM(_prope(l->x + l->n_x * 7.2, 0.0, 1e-9));
        CREDO_VERUM(_prope(l->z + l->n_z * 7.2, 0.0, 1e-9));
        /* anulus: uterque locus inferior adest */
        CREDO_VERUM(l->sub[ZEPHYRUM] >= ZEPHYRUM && l->sub[I]
            >= ZEPHYRUM);
    }
    /* ostium et fenestrae: aperturae supra humum in facie, limina
     * super eas */
    per (i = ZEPHYRUM; i < m->loci * m->ordines * MURI_STRATA; i++)
    {
                       s32 h   = i / MURI_STRATA
                           / m->loci;
                       s32 q   = i / MURI_STRATA
                           % m->loci;
        constans MuriLocus* l  = &m->locus[h & I][q];

        si (   m->status[i] == MURI_NULLA && h >= l->humus + II
            && h < l->summum - m->pinnae - I)
        {
            aperturae++;
        }
        si (m->genera[i] == MURI_LIMEN_SUPERUM)
        {
            limina++;
        }
    }
    CREDO_MAIOR_S32(aperturae, X);
    CREDO_MAIOR_S32(limina, X);
}

/* anulus: clausus, porta, turres, pinnae, fasciae */
interior vacuum
_sectio_anulus (
    CredoContextus* c)
{
    CastellaPraecepta  p = castella_praecepta_ordinaria();
            Castellum* castellum;
                Murus* m;
                  s32  turres             = ZEPHYRUM;
                  s32  cursus             = ZEPHYRUM;
                  s32  portae_vacuae      = ZEPHYRUM;
                  s32  portae_stantes     = ZEPHYRUM;
                  s32  fasciae            = ZEPHYRUM;
                  s32  intervalla         = ZEPHYRUM;
                  s32  pinnae_interiores  = ZEPHYRUM;
                  s32  h;
                  s32  k;

    p.genus    = CASTELLA_ANULUS;
    p.semen    = IX;
    castellum  = castella_struere(c->piscina, &p);
    CREDO_NECESSE_NON_NIHIL(castellum);
    CREDO_AEQUALIS_S32(castellum->opera_numerus, I);
    CREDO_VERUM(castellum->porta);
    m = castellum->opera[ZEPHYRUM].murus;
    CREDO_VERUM(m->clausus);
    CREDO_VERUM(m->porta);
    /* murus longus ruinas omnes accipit */
    CREDO_MAIOR_S32(m->loci, LX);
    CREDO_AEQUALIS_S32(m->ruinae, p.muri.ruinae);
    /* culmen collis medio situ */
    CREDO_VERUM(_prope(castella_altitudo(&castellum->solum, 0.0, 0.0),
        castellum->solum.summum, 2.0));
    /* extra collem humus multo inferior */
    CREDO_VERUM(castella_altitudo(&castellum->solum, 120.0, 0.0)
        < castellum->solum.summum - 5.0);
    per (k = ZEPHYRUM; k < m->loci; k++)
    {
        constans MuriLocus* l = &m->locus[ZEPHYRUM][k];

        si (l->turris)
        {
            turres++;
        }
        alioquin
        {
            cursus++;
        }
        /* via intro unitas est */
        CREDO_VERUM(_prope(l->n_x * l->n_x + l->n_z * l->n_z, 1.0,
            1e-9));
        per (h = ZEPHYRUM; h < m->ordines; h++)
        {
            constans MuriLocus* q = &m->locus[h & I][k];
            s32 supra = h - q->ordo_cursus;
             i8 facies = m->status[muri_cellula(m, h, k, ZEPHYRUM)];

            si (   !q->turris && q->porta_distantia < 2.9
                && supra >= ZEPHYRUM && supra < VI)
            {
                si (facies == MURI_NULLA)
                {
                    portae_vacuae++;
                }
                alioquin si (facies == MURI_STANS)
                {
                    portae_stantes++;
                }
            }
            si (   m->genera[muri_cellula(m, h, k, I)] == MURI_FASCIA
                && h % V                               == III)
            {
                fasciae++;
            }
            /* pinnae: facies exterior sola */
            si (h >= q->summum - m->pinnae && h < q->summum)
            {
                si (   m->status[muri_cellula(m, h, k, I)] != MURI_NULLA
                    || m->status[muri_cellula(m, h, k, II)]
                        != MURI_NULLA)
                {
                    pinnae_interiores++;
                }
                si (h == q->summum - I && facies == MURI_NULLA)
                {
                    intervalla++;
                }
            }
        }
    }
    CREDO_MAIOR_S32(turres, XL);
    CREDO_MAIOR_S32(cursus, XL);
    CREDO_AEQUALIS_S32(cursus + turres, m->loci);
    /* porta aperta */
    CREDO_MAIOR_S32(portae_vacuae, V);
    CREDO_AEQUALIS_S32(portae_stantes, ZEPHYRUM);
    CREDO_MAIOR_S32(fasciae, C);
    CREDO_AEQUALIS_S32(pinnae_interiores, ZEPHYRUM);
    /* tertius quisque locus in summo apertus */
    CREDO_MAIOR_S32(intervalla, m->loci / IV);
    CREDO_MINOR_S32(intervalla, m->loci / II);
}

/* via muri: recta sola; recta cum turri (latus, arcus, latus) */
interior vacuum
_sectio_via (
    CredoContextus* c)
{
    MuriConsilium  consilium;
    MuriPraecepta  praecepta = muri_praecepta_ordinaria();
          MuriVia* via = (MuriVia*)piscina_allocare(c->piscina,
              magnitudo(MuriVia));
              f64 x;
              f64 z;
              f64 n_x;
              f64 n_z;

    memset(&consilium, ZEPHYRUM, magnitudo(consilium));
    consilium.vertices_numerus  = II;
    consilium.vertices[I].x     = 30.0;
    CREDO_VERUM(muri_viam_ducere(&consilium, &praecepta, via));
    CREDO_AEQUALIS_S32(via->numerus, I);
    CREDO_AEQUALIS_S32(via->greges, I);
    CREDO_VERUM(_prope(via->summa, 30.0, 1e-9));
    muri_in_via(&via->segmenta[ZEPHYRUM], 12.0, &x, &z, &n_x, &n_z);
    CREDO_VERUM(_prope(x, 12.0, 1e-9) && _prope(z, 0.0, 1e-9));
    CREDO_VERUM(_prope(n_x, 0.0, 1e-9) && _prope(n_z, 1.0, 1e-9));

    /* turris in medio: murus, latus, arcus, latus, murus */
    consilium.vertices_numerus      = III;
    consilium.vertices[ZEPHYRUM].x  = -19.0;
    consilium.vertices[I].x         = 0.0;
    consilium.vertices[I].radius    = 6.0;
    consilium.vertices[II].x        = 19.0;
    CREDO_VERUM(muri_viam_ducere(&consilium, &praecepta, via));
    CREDO_AEQUALIS_S32(via->numerus, V);
    CREDO_AEQUALIS_S32(via->greges, III);
    CREDO_FALSUM(via->segmenta[ZEPHYRUM].turris);
    CREDO_VERUM(via->segmenta[I].turris);
    CREDO_VERUM(via->segmenta[II].arcus);
    CREDO_VERUM(via->segmenta[III].turris);
    CREDO_FALSUM(via->segmenta[IV].turris);
    CREDO_AEQUALIS_S32(via->segmenta[II].foramina_numerus, I);
    CREDO_VERUM(_prope(via->segmenta[II].longitudo,
        3.141592653589793 * 6.0, 1e-9));
    /* medius arcus: ante murum prominet (foras = -z) */
    muri_in_via(&via->segmenta[II], via->segmenta[II].longitudo / 2.0,
        &x, &z, &n_x, &n_z);
    CREDO_VERUM(_prope(x, 0.0, 1e-9));
    CREDO_VERUM(_prope(z, -7.6, 1e-9));
    CREDO_VERUM(_prope(n_z, 1.0, 1e-9));
    /* longitudines continuae */
    CREDO_VERUM(_prope(via->segmenta[IV].s1, via->summa, 1e-9));
    CREDO_VERUM(_prope(via->segmenta[III].s1, via->segmenta[IV].s0,
        1e-12));

    CREDO_FALSUM(muri_viam_ducere(NIHIL, &praecepta, via));
    CREDO_FALSUM(muri_viam_ducere(&consilium, NIHIL, via));
    CREDO_FALSUM(muri_viam_ducere(&consilium, &praecepta, NIHIL));
    consilium.vertices_numerus = I;
    CREDO_FALSUM(muri_viam_ducere(&consilium, &praecepta, via));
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

/* argumenta mala; murus brevis tertiam ruinarum accipit */
interior vacuum
_sectio_fines (
    CredoContextus* c)
{
    CastellaPraecepta  p = castella_praecepta_ordinaria();
        MuriConsilium  consilium;
        MuriPraecepta  praecepta = muri_praecepta_ordinaria();
                Murus* m;

    CREDO_NIHIL(castella_struere(NIHIL, &p));
    CREDO_NIHIL(castella_struere(c->piscina, NIHIL));
    p.genus = XCIX;
    CREDO_NIHIL(castella_struere(c->piscina, &p));
    CREDO_NIHIL(castella_genus_titulus(XCIX));
    CREDO_AEQUALIS_S32(castella_genus(NIHIL), CASTELLA_QUODLIBET);
    CREDO_VERUM(castella_altitudo(NIHIL, 1.0, 2.0) == 0.0);
    CREDO_VERUM(!strcmp(castella_genus_titulus(CASTELLA_SPECULA),
        "watch"));

    memset(&consilium, ZEPHYRUM, magnitudo(consilium));
    consilium.vertices_numerus  = II;
    consilium.vertices[I].x     = 30.0;
    CREDO_NIHIL(muri_struere(NIHIL, &consilium, &praecepta, _planum,
        NIHIL));
    CREDO_NIHIL(muri_struere(c->piscina, NIHIL, &praecepta, _planum,
        NIHIL));
    CREDO_NIHIL(muri_struere(c->piscina, &consilium, NIHIL, _planum,
        NIHIL));
    CREDO_NIHIL(muri_struere(c->piscina, &consilium, &praecepta, NIHIL,
        NIHIL));
    praecepta.ruinae = VII;
    m = muri_struere(c->piscina, &consilium, &praecepta, _planum,
        NIHIL);
    CREDO_NECESSE_NON_NIHIL(m);
    /* XXX unitates / 2.2 = XIV loci; humus plana: basis -I */
    CREDO_AEQUALIS_S32(m->loci, XIV);
    CREDO_AEQUALIS_S32(m->basis, -I);
    CREDO_AEQUALIS_S32(m->ordines, I + XII + II);
    CREDO_AEQUALIS_S32(m->ruinae, III);
    /* fines muri aperti anguli sunt; ordines impares in fine dextro
     * fulcrum unum habent */
    CREDO_AEQUALIS_S32(m->genera[muri_cellula(m, II, ZEPHYRUM,
        ZEPHYRUM)], MURI_ANGULUS);
    CREDO_AEQUALIS_S32(m->locus[ZEPHYRUM][ZEPHYRUM].sub[ZEPHYRUM], -I);
    CREDO_AEQUALIS_S32(m->locus[I][XIII].sub[I], -I);
    CREDO_AEQUALIS_S32(m->locus[I][XIII].sub[ZEPHYRUM], XIII);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "aurea", _sectio_aurea, NIHIL, NIHIL, NIHIL, NIHIL },
    { "genera", _sectio_genera, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fixa", _sectio_fixa, NIHIL, NIHIL, NIHIL, NIHIL },
    { "semen", _sectio_semen, NIHIL, NIHIL, NIHIL, NIHIL },
    { "specula", _sectio_specula, NIHIL, NIHIL, NIHIL, NIHIL },
    { "anulus", _sectio_anulus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "via", _sectio_via, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fines", _sectio_fines, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("castella", SECTIONES);
}
