/* probatio_harena_merces.c - castra, emptio, comites et auctus in solis
 * hypogei veris */

#include "latina.h"
#include "credo.h"
#include "constitutio.h"
#include "harena_merces.h"
#include "hypogeum_castra.h"
#include "piscina.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define SOLA           D
#define CURSUS         VI
#define GRADUS_MAXIMI  36000u          /* X minuta */

nomen structura {
       HarenaHypogeum h;
                Pugna p;
           PugnaMores m;
        HypogeumMores incolarum;
         HarenaMerces merces;
    HarenaMercesMores mores;
} Ludus;

interior b32
_incipere (
    Ludus* l,
      i64  semen,
      s32  castra,
      s32  nummi)
{
    l->m             = pugna_mores_ordinarii();
    l->incolarum     = hypogeum_mores_ordinarii();
    l->mores         = harena_merces_mores_ordinarii();
    l->mores.castra  = castra;
    si (   !harena_hypogeum_incipere(&l->h, &l->p, &l->m, &l->incolarum,
            I, semen)
        || !harena_hypogeum_castra_sinere(&l->h, &l->p, &l->m,
            &l->incolarum, castra))
    {
        redde FALSUM;
    }
    harena_merces_incipere(&l->merces, nummi, semen);
    redde VERUM;
}

interior vacuum
_gradus (
            Ludus* l,
    PugnaVoluntas  v,
              i32  numerus)
{
    PugnaAthleta priores[PUGNA_ATHLETAE];
             i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        memcpy(priores, l->p.athletae, magnitudo(priores));
        harena_merces_ante(&l->merces, &l->mores, &l->h, &l->p);
        harena_hypogeum_gradi(&l->h, &l->p, &l->m, &l->incolarum, &v,
            PUGNA_DT);
        harena_merces_post(&l->merces, &l->mores, &l->h, &l->p, &l->m,
            &v, priores, PUGNA_DT);
    }
}

interior PugnaVoluntas
_quies (vacuum)
{
    PugnaVoluntas v;

    memset(&v, ZEPHYRUM, magnitudo(v));
    redde v;
}

interior vacuum
_sectio_castra (
    CredoContextus* c)
{
    Ludus l;
    Ludus nuda;
      i64 semen;
      i32 prava     = ZEPHYRUM;
      i32 castra    = ZEPHYRUM;
      i32 plurimae  = ZEPHYRUM;

    (vacuum)c;
    CREDO_GRADUS("castra tuta sunt, solum ceterum idem");
    per (semen = I; semen <= SOLA; semen++)
    {
        s32 k;
        s32 j;

        CREDO_NECESSE(_incipere(&l, semen, LX, ZEPHYRUM));
        CREDO_NECESSE(_incipere(&nuda, semen, ZEPHYRUM, ZEPHYRUM));
        prava += hypogeum_castra_cubiculum(&nuda.h.solum)
            != HYPOGEUM_ABEST ? I : ZEPHYRUM;
        plurimae  = l.h.capsarum > plurimae ? l.h.capsarum : plurimae;
        k         = hypogeum_castra_cubiculum(&l.h.solum);
        si (k == HYPOGEUM_ABEST)
        {
            perge;
        }
        castra++;
        prava += nuda.h.solum.cubicula[k].munus != HYPOGEUM_COMMUNE
            || memcmp(nuda.h.solum.ostia, l.h.solum.ostia,
                magnitudo(l.h.solum.ostia)) != ZEPHYRUM ? I : ZEPHYRUM;
        per (j = ZEPHYRUM; j < (s32)PUGNA_CREATURAE; j++)
        {
            constans PugnaCreatura* b = &l.p.creaturae[j];

            prava += b->adest && harena_hypogeum_cubiculum(&l.h, b->x,
                b->z, 0.0f) == k ? I : ZEPHYRUM;
        }
    }
    imprimere("castra in %u ex %u, capsae plurimae %u\n", castra, SOLA,
        plurimae);
    CREDO_AEQUALIS_I32(prava, ZEPHYRUM);
    CREDO_VERUM(plurimae < HARENA_HYPOGEUM_CAPSAE);
    CREDO_VERUM(castra * C > SOLA * L && castra * C < SOLA * LXX);
}

/* ludus in castris primis, apud mercem @index */
interior b32
_ad_mercem (
    Ludus* l,
      i32  index,
      s32  nummi)
{
    i64 semen;

    per (semen = I; semen < C; semen++)
    {
        f32 x;
        f32 z;

        si (   !_incipere(l, semen, C, nummi)
            || hypogeum_castra_cubiculum(&l->h.solum) == HYPOGEUM_ABEST)
        {
            perge;
        }
        _gradus(l, _quies(), I);
        harena_hypogeum_in_cubiculo(&l->h, &l->p, l->merces.cubiculum);
        harena_merces_locus(&l->merces, &l->h, index, &x, &z);
        l->p.athletae[ZEPHYRUM].x = x;
        l->p.athletae[ZEPHYRUM].z = z;
        _gradus(l, _quies(), II);
        redde VERUM;
    }
    redde FALSUM;
}

interior vacuum
_sectio_emptio (
    CredoContextus* c)
{
            Ludus l;
    PugnaVoluntas v = _quies();
      PeculiumRes res;
              s32 pretium;
              i32 k;

    (vacuum)c;
    v.ictus = VERUM;
    CREDO_GRADUS("merx quaeque attingi potest");
    per (k = ZEPHYRUM; k < PECULIUM_MERCES; k++)
    {
        CREDO_NECESSE(_ad_mercem(&l, k, C));
        CREDO_AEQUALIS_S32(l.merces.ad_mercem, (s32)k);
    }

    CREDO_GRADUS("ictus emit, tenta bulla non iterum");
    CREDO_NECESSE(_ad_mercem(&l, I, C));
    l.merces.taberna.merx[I] = PECULIUM_CALCEI;
    pretium =
        l.mores.peculium.pretium[PECULIUM_CALCEI];
    _gradus(&l, v, I);
    CREDO_VERUM(l.merces.emit);
    _gradus(&l, v, V);
    CREDO_AEQUALIS_S32(l.merces.peculium.nummi, (s32)C - pretium);
    CREDO_AEQUALIS_S32(l.merces.peculium.res[PECULIUM_CALCEI], (s32)I);
    CREDO_VERUM(l.p.athletae[ZEPHYRUM].cursus_auctus
        == l.mores.peculium.calceorum_vis);

    CREDO_GRADUS("remedium: integris negatur, laesos sanat");
    CREDO_NECESSE(_ad_mercem(&l, I, C));
    l.merces.taberna.merx[I] = PECULIUM_REMEDIUM;
    _gradus(&l, v, I);
    CREDO_VERUM(l.merces.negat);
    CREDO_AEQUALIS_S32(l.merces.peculium.nummi, (s32)C);
    l.p.athletae[ZEPHYRUM].vita = I;
    _gradus(&l, _quies(), I);
    _gradus(&l, v, I);
    CREDO_AEQUALIS_S32(l.p.athletae[ZEPHYRUM].vita, (s32)III);

    CREDO_GRADUS("casus omnium: res manent, dimidium perit");
    l.merces.peculium.nummi                  = X;
    l.merces.peculium.res[PECULIUM_ASSECLA]  = II;
    harena_merces_cadere(&l.merces, &l.mores);
    CREDO_AEQUALIS_S32(l.merces.peculium.nummi, (s32)V);
    CREDO_AEQUALIS_S32(l.merces.peculium.res[PECULIUM_ASSECLA],
        (s32)II);

    CREDO_GRADUS("res offerendae ad numerum in locum suum redeunt");
    res = l.merces.taberna.merx[I];
    CREDO_VERUM(l.merces.taberna.vendita[I]);
    CREDO_AEQUALIS_S32((s32)res, (s32)PECULIUM_REMEDIUM);
}

/* extra muros exteriores aut infra solum? */
interior b32
_foris (
    constans Ludus* l,
               f32  x,
               f32  y,
               f32  z)
{
    redde !(x > -0.5f * l->p.latitudo - 0.6f
        && x < 0.5f * l->p.latitudo + 0.6f
        && z > -0.5f * l->p.profunditas - 0.6f
        && z < 0.5f * l->p.profunditas + 0.6f
        && y > -12.0f && y < 40.0f);
}

/* automaton cum rebus @res: solum perficit neque muros transit. Clavis
 * abest dum porta clausa transitur? tum murus transitus est */
interior vacuum
_perficere (
          Ludus* l,
            i32* finita,
            i32* foris,
            i32* casus_,
            i32* gradus)
{
    f32 ante_x   = 0.0f;
    f32 ante_z   = 0.0f;
    i32 pressus  = ZEPHYRUM;
    i32 vitat    = ZEPHYRUM;
    f64 quo      = 0.0;
    i32 k;

    per (k = ZEPHYRUM; k < GRADUS_MAXIMI
        && l->h.solum.profunditas < II; k++)
    {
        constans PugnaAthleta* a = &l->p.athletae[ZEPHYRUM];
                PugnaVoluntas  v = harena_hypogeum_automaton(&l->h,
                    &l->p, ZEPHYRUM);
                          i32 j;

        /* in hostem post columnam recta it: qui secundam totam haeret
         * paulisper aliorsum it, ut lusor quivis */
        pressus = fabs((f64)(a->x - ante_x)) + fabs((f64)(a->z
            - ante_z)) < 0.005 ? pressus + I : ZEPHYRUM;
        ante_x = a->x;
        ante_z = a->z;
        si (pressus > LX)
        {
            pressus  = ZEPHYRUM;
            vitat    = XXX;
            quo      = (f64)k;
        }
        si (vitat > ZEPHYRUM)
        {
            vitat--;
            v.x = (f32)cos(quo);
            v.z = (f32)sin(quo);
        }
        _gradus(l, v, I);
        *foris += _foris(l, a->x, a->y, a->z) ? I : ZEPHYRUM;
        per (j = ZEPHYRUM; j < l->merces.asseclae.numerus; j++)
        {
            constans Assecla* s = &l->merces.asseclae.comites[j];

            *foris += _foris(l, s->x, s->y, s->z) ? I : ZEPHYRUM;
        }
        si (l->p.exitus == PUGNA_PERDITA)
        {
            (*casus_)++;
            (vacuum)harena_hypogeum_resurgere(&l->h, &l->p, &l->m,
                &l->incolarum);
            harena_merces_cadere(&l->merces, &l->mores);
        }
    }
    si (l->h.solum.profunditas == II)
    {
        (*finita)++;
    }
    alioquin
    {
        imprimere("haeret: clavis %d porta %d cubiculum %d x %.2f y %.2f"
            " z %.2f\n", l->h.clavis, l->h.porta, l->h.cubiculum,
            (f64)l->p.athletae[ZEPHYRUM].x,
            (f64)l->p.athletae[ZEPHYRUM].y,
            (f64)l->p.athletae[ZEPHYRUM].z);
    }
    *gradus += k;
}

interior vacuum
_sectio_cursus (
    CredoContextus* c)
{
    hic_manens constans structura {
        constans character* titulus;
                       s32  calcei;
                       s32  asseclae;
                       s32  cetera;
    } RATIONES[] = {
        { "sine rebus", ZEPHYRUM, ZEPHYRUM, ZEPHYRUM },
        { "calcei I", I, ZEPHYRUM, ZEPHYRUM },
        { "calcei II", II, ZEPHYRUM, ZEPHYRUM },
        { "calcei III", III, ZEPHYRUM, ZEPHYRUM },
        { "omnia et asseclae VIII", III, VIII, I },
        { "asseclae VIII", ZEPHYRUM, VIII, ZEPHYRUM }
    };
    Ludus l;
      i32 j;

    (vacuum)c;
    per (j = ZEPHYRUM; j < magnitudo(RATIONES)
        / magnitudo(RATIONES[ZEPHYRUM]); j++)
    {
        i32 finita  = ZEPHYRUM;
        i32 foris   = ZEPHYRUM;
        i32 casus_  = ZEPHYRUM;
        i32 gradus  = ZEPHYRUM;
        i64 semen;

        CREDO_GRADUS(RATIONES[j].titulus);
        per (semen = I; semen <= CURSUS; semen++)
        {
            CREDO_NECESSE(_incipere(&l, semen, C, ZEPHYRUM));
            l.merces.peculium.res[PECULIUM_CALCEI]
                = RATIONES[j].calcei;
            l.merces.peculium.res[PECULIUM_ASSECLA]
                = RATIONES[j].asseclae;
            si (RATIONES[j].cetera)
            {
                l.merces.peculium.res[PECULIUM_CALIGAE]     = I;
                l.merces.peculium.res[PECULIUM_PINNA]       = III;
                l.merces.peculium.res[PECULIUM_CRYSTALLUS]  = V;
            }
            _perficere(&l, &finita, &foris, &casus_, &gradus);
        }
        imprimere("%s: finita %u/%u, foris %u, casus %u, gradus medii"
            " %u, glandes %d\n", RATIONES[j].titulus, finita, CURSUS,
            foris, casus_, gradus / CURSUS, l.merces.peculium.nummi);
        CREDO_AEQUALIS_I32(finita, CURSUS);
        CREDO_AEQUALIS_I32(foris, ZEPHYRUM);
    }
}

/* muri: cursor citissimus altissime saliens in omnem partem */
interior vacuum
_sectio_muri (
    CredoContextus* c)
{
    Ludus l;
      i64 semen;
      i32 foris   = ZEPHYRUM;
      i32 portae  = ZEPHYRUM;
      f32 summum  = 0.0f;
      i32 k;

    (vacuum)c;
    CREDO_GRADUS("nemo ex solo exit nec portam clausam transit");
    per (semen = I; semen <= XX; semen++)
    {
        CREDO_NECESSE(_incipere(&l, semen, C, ZEPHYRUM));
        l.merces.peculium.res[PECULIUM_CALCEI]      = III;
        l.merces.peculium.res[PECULIUM_CALIGAE]     = I;
        l.merces.peculium.res[PECULIUM_PINNA]       = III;
        l.merces.peculium.res[PECULIUM_CRYSTALLUS]  = V;
        per (k = ZEPHYRUM; k < 3600u; k++)
        {
            PugnaVoluntas  v   = _quies();
                      f64  a   = (f64)((k / XL) * VII + (i32)semen);
             PugnaAthleta* at  = &l.p.athletae[ZEPHYRUM];

            v.x       = (f32)cos(a);
            v.z       = (f32)sin(a);
            v.saltus  = k % XII < VI;
            v.fuga    = k % XVII == ZEPHYRUM;
            at->vita  = l.m.vita;
            _gradus(&l, v, I);
            foris   += _foris(&l, at->x, at->y, at->z) ? I : ZEPHYRUM;
            summum  = at->y > summum ? at->y : summum;
            portae  += !l.h.clavis && !l.h.porta
                && l.h.solum.profunditas == I
                && harena_hypogeum_cubiculum(&l.h, at->x, at->z, 0.0f)
                    == l.h.solum.demersum ? I : ZEPHYRUM;
        }
    }
    imprimere("saltus altissimus %.1f\n", (f64)summum);
    CREDO_AEQUALIS_I32(foris, ZEPHYRUM);
    CREDO_AEQUALIS_I32(portae, ZEPHYRUM);
}

interior vacuum
_sectio_constitutio (
    CredoContextus* c)
{
              Piscina* piscina = piscina_generare_dynamicum(
                  "probatio_harena_merces", 1048576u);
          Constitutio* tabula;
    HarenaMercesMores  mores   = harena_merces_mores_ordinarii();
     ConstitutioCausa  causa;

    (vacuum)c;
    CREDO_GRADUS("tabula numeros omnes accipit");
    CREDO_NON_NIHIL(piscina);
    causa.textus[ZEPHYRUM]  = '\0';
    tabula                  = constitutio_creare(piscina);
    CREDO_VERUM(harena_merces_mores_instituere(tabula, &mores, &causa));
    constitutio_destruere(tabula);
    piscina_destruere(piscina);
}

/* gigas victus semel numeratur; truces singuli */
interior vacuum
_sectio_victi (
    CredoContextus* c)
{
    GigasMores gigantis  = gigas_mores_ordinarii();
    GigasMores truces    = trux_mores_ordinarii();
         Ludus l;

    (vacuum)c;
    CREDO_NECESSE(_incipere(&l, I, ZEPHYRUM, ZEPHYRUM));
    _gradus(&l, _quies(), II);
    CREDO_AEQUALIS_I32(l.merces.victi[ARTES_VICTUS_GIGAS], ZEPHYRUM);
    l.h.gigantes.numerus  = I;
    l.h.gigas_victus      = VERUM;
    _gradus(&l, _quies(), V);
    CREDO_AEQUALIS_I32(l.merces.victi[ARTES_VICTUS_GIGAS], I);
    CREDO_AEQUALIS_S32(l.merces.peculium.res[PECULIUM_FAUCES],
        ZEPHYRUM);

    CREDO_GRADUS("dominus victus fauces relinquit, semel");
    l.mores.faucium                           = C;
    l.mores.peculium.maxima[PECULIUM_FAUCES]  = II;
    l.merces.gigas                            = FALSUM;
    _gradus(&l, _quies(), V);
    CREDO_AEQUALIS_S32(l.merces.peculium.res[PECULIUM_FAUCES], (s32)I);
    CREDO_VERUM(l.merces.nuntii_tempus > 0.0f
        && l.merces.res == PECULIUM_FAUCES);
    l.mores.faucium                     = ZEPHYRUM;
    l.merces.victi[ARTES_VICTUS_GIGAS]  = I;

    l.merces.gigas         = FALSUM;
    l.h.gigantis           = &gigantis;
    l.h.truces             = &truces;
    l.h.solum.profunditas  = IX;
    l.h.gigantes.numerus   = II;
    _gradus(&l, _quies(), V);
    CREDO_AEQUALIS_I32(l.merces.victi[ARTES_VICTUS_TRUX], II);
    CREDO_AEQUALIS_I32(l.merces.victi[ARTES_VICTUS_GIGAS], I);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "victi", _sectio_victi, NIHIL, NIHIL, NIHIL, NIHIL },
    { "castra", _sectio_castra, NIHIL, NIHIL, NIHIL, NIHIL },
    { "emptio", _sectio_emptio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "cursus", _sectio_cursus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "muri", _sectio_muri, NIHIL, NIHIL, NIHIL, NIHIL },
    { "constitutio", _sectio_constitutio, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("harena_merces", SECTIONES);
}
