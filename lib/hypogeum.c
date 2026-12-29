/* hypogeum.c - vide hypogeum.h
 *
 * Structura in quadris craticulae temptatur (Adumbratio) et sola
 * perfecta in Hypogeum transcribitur. Quaeque sors in sententia sua
 * trahitur: ordo argumentorum in C liber est. */

#include "hypogeum.h"
#include "chorda_aedificator.h"
#include "hypogeum_partes.h"
#include "sors.h"

#include <stdio.h>
#include <string.h>

#define NULLUM          HYPOGEUM_ABEST
#define PARIA_MAXIMA    XVII     /* latera communia craticulae */
#define SERIES_SOLI     0x68797001ULL
#define SERIES_INCOLAE  0x68797002ULL
#define LOCI_MAXIMI     144      /* LATUS x LATUS */
#define CONATUS_LOCI    LXIV

nomen structura {
    s32 a;
    s32 b;
} Par;

/* omnia quadris numerata: z * COLUMNAE + x */
nomen structura {
    b32 adest[HYPOGEUM_QUADRA];
    b32 iuncta[HYPOGEUM_QUADRA][HYPOGEUM_QUADRA];
    b32 ultra[HYPOGEUM_QUADRA];
    s32 cubiculorum;      /* petita, ante conatus electa */
    s32 ultra_portam;
    s32 scala;
    s32 vestibulum;
    s32 clavis;
    s32 demersum;
    s32 trochlea;
    s32 addita[HYPOGEUM_QUADRA];     /* munus; 0: nullum */
    b32 aula;                        /* petita */
    b32 magnum[HYPOGEUM_QUADRA];     /* aulae magnae quadra */
} Adumbratio;

interior vacuum
_vitium_ponere (
    HypogeumVitium* vitium,
    HypogeumVitium  valor)
{
    si (vitium)
    {
        *vitium = valor;
    }
}

/* numerus fortuitus in [0, limes), limes supra 0 */
interior s32
_sortiri (
    Sors* sors,
     s32  limes)
{
    redde (s32)sors_intra(sors, (i32)limes);
}


/* ==================================================
 * Structura
 * ================================================== */

interior b32
_vicina (
    s32 a,
    s32 b)
{
    s32 a_x = a % HYPOGEUM_COLUMNAE;
    s32 a_z = a / HYPOGEUM_COLUMNAE;
    s32 b_x = b % HYPOGEUM_COLUMNAE;
    s32 b_z = b / HYPOGEUM_COLUMNAE;

    redde (a_z == b_z && (a_x - b_x == I || b_x - a_x == I))
        || (a_x == b_x && (a_z - b_z == I || b_z - a_z == I));
}

interior vacuum
_iungere (
    Adumbratio* f,
           s32  a,
           s32  b,
           b32  iuncta)
{
    f->iuncta[a][b] = iuncta;
    f->iuncta[b][a] = iuncta;
}

/* distantiae ostiis numeratae; NULLUM: non attingitur */
interior vacuum
_distantias_computare (
    constans Adumbratio* f,
                    s32  ab,
                    s32* distantiae)
{
    s32 cauda[HYPOGEUM_QUADRA];
    s32 caput = ZEPHYRUM;
    s32 finis = ZEPHYRUM;
    s32 k;

    per (k = ZEPHYRUM; k < HYPOGEUM_QUADRA; k++)
    {
        distantiae[k] = NULLUM;
    }
    distantiae[ab] = ZEPHYRUM;
    cauda[finis++] = ab;
    dum (caput < finis)
    {
        s32 hic = cauda[caput++];

        per (k = ZEPHYRUM; k < HYPOGEUM_QUADRA; k++)
        {
            si (f->iuncta[hic][k] && distantiae[k] == NULLUM)
            {
                distantiae[k]   = distantiae[hic] + I;
                cauda[finis++]  = k;
            }
        }
    }
}

/* estne quadrum in ulla via brevissima inter duo? */
interior b32
_in_via (
    constans Adumbratio* f,
                    s32  ab,
                    s32  ad,
                    s32  quadrum)
{
    s32 ab_scala[HYPOGEUM_QUADRA];
    s32 ab_fine[HYPOGEUM_QUADRA];

    _distantias_computare(f, ab, ab_scala);
    _distantias_computare(f, ad, ab_fine);
    redde ab_scala[quadrum] + ab_fine[quadrum] == ab_scala[ad];
}

/* quadra IV quorum @angulus summus sinister est, in orbem; FALSUM:
 * craticulam excedunt */
interior b32
_quattuor (
    s32  angulus,
    s32* quadra)
{
    si (   angulus < ZEPHYRUM
        || angulus % HYPOGEUM_COLUMNAE == HYPOGEUM_COLUMNAE - I
        || angulus / HYPOGEUM_COLUMNAE >= HYPOGEUM_ORDINES - I)
    {
        redde FALSUM;
    }
    quadra[ZEPHYRUM]  = angulus;
    quadra[I]         = angulus + I;
    quadra[II]        = angulus + HYPOGEUM_COLUMNAE + I;
    quadra[III]       = angulus + HYPOGEUM_COLUMNAE;
    redde VERUM;
}

interior vacuum
_in_orbem_iungere (
     Adumbratio* f,
    constans s32* quadra)
{
    s32 k;

    per (k = ZEPHYRUM; k < HYPOGEUM_AULAE_QUADRA; k++)
    {
        f->adest[quadra[k]] = VERUM;
        _iungere(f, quadra[k],
            quadra[(k + I) % HYPOGEUM_AULAE_QUADRA], VERUM);
    }
}

/* aula magna prima ponitur; cetera ei accrescunt */
interior vacuum
_aulam_ponere (
    Adumbratio* f,
          Sors* sors)
{
    s32 quadra[HYPOGEUM_AULAE_QUADRA];
    s32 x = _sortiri(sors, HYPOGEUM_COLUMNAE - I);
    s32 z = _sortiri(sors, HYPOGEUM_ORDINES - I);
    s32 k;

    (vacuum)_quattuor(z * HYPOGEUM_COLUMNAE + x, quadra);
    _in_orbem_iungere(f, quadra);
    per (k = ZEPHYRUM; k < HYPOGEUM_AULAE_QUADRA; k++)
    {
        f->magnum[quadra[k]] = VERUM;
    }
}

/* (I) cubicula: quodque novum ostio uno praesenti iungitur, ergo omnia
 * attinguntur et ansa nondum est */
interior vacuum
_cubicula_ponere (
    Adumbratio* f,
          Sors* sors)
{
    Par paria[II * PARIA_MAXIMA];
    s32 numerus;
    s32 electum;
    s32 k;
    s32 a;
    s32 b;

    si (f->aula)
    {
        _aulam_ponere(f, sors);
    }
    alioquin
    {
        electum            = _sortiri(sors, HYPOGEUM_QUADRA);
        f->adest[electum]  = VERUM;
    }
    per (k = f->aula ? HYPOGEUM_AULAE_QUADRA : I; k < f->cubiculorum;
        k++)
    {
        numerus = ZEPHYRUM;
        per (a = ZEPHYRUM; a < HYPOGEUM_QUADRA; a++)
        {
            per (b = ZEPHYRUM; b < HYPOGEUM_QUADRA; b++)
            {
                si (f->adest[a] && !f->adest[b] && _vicina(a, b))
                {
                    paria[numerus].a = a;
                    paria[numerus].b = b;
                    numerus++;
                }
            }
        }
        electum                     = _sortiri(sors, numerus);
        f->adest[paria[electum].b]  = VERUM;
        _iungere(f, paria[electum].a, paria[electum].b, VERUM);
    }
}

/* (II) porta: ostium ultra quod exacte 'ultra_portam' cubicula sunt.
 * par.a = vestibulum, par.b = demersum */
interior b32
_portam_eligere (
    Adumbratio* f,
          Sors* sors)
{
    Par paria[II * PARIA_MAXIMA];
    s32 distantiae[HYPOGEUM_QUADRA];
    s32 numerus = ZEPHYRUM;
    s32 attacta;
    s32 electum;
    s32 a;
    s32 b;
    s32 k;

    per (a = ZEPHYRUM; a < HYPOGEUM_QUADRA; a++)
    {
        per (b = ZEPHYRUM; b < HYPOGEUM_QUADRA; b++)
        {
            si (!f->iuncta[a][b])
            {
                perge;
            }
            _iungere(f, a, b, FALSUM);
            _distantias_computare(f, b, distantiae);
            _iungere(f, a, b, VERUM);
            attacta = ZEPHYRUM;
            per (k = ZEPHYRUM; k < HYPOGEUM_QUADRA; k++)
            {
                attacta += distantiae[k] != NULLUM ? I : ZEPHYRUM;
            }
            si (attacta == f->ultra_portam)
            {
                paria[numerus].a = a;
                paria[numerus].b = b;
                numerus++;
            }
        }
    }
    si (numerus == ZEPHYRUM)
    {
        redde FALSUM;
    }
    electum        = _sortiri(sors, numerus);
    f->vestibulum  = paria[electum].a;
    f->demersum    = paria[electum].b;
    _iungere(f, f->vestibulum, f->demersum, FALSUM);
    _distantias_computare(f, f->demersum, distantiae);
    _iungere(f, f->vestibulum, f->demersum, VERUM);
    /* trochlea: remotissimum; inter paria primum manet */
    f->trochlea = f->demersum;
    per (k = ZEPHYRUM; k < HYPOGEUM_QUADRA; k++)
    {
        f->ultra[k] = distantiae[k] != NULLUM;
        si (distantiae[k] > distantiae[f->trochlea])
        {
            f->trochlea = k;
        }
    }
    redde VERUM;
}

/* (III) scala et clavis citra portam */
interior b32
_scalam_et_clavem_ponere (
    Adumbratio* f,
          Sors* sors)
{
    s32 loca[HYPOGEUM_QUADRA];
    s32 numerus = ZEPHYRUM;
    s32 electum;
    s32 k;

    per (k = ZEPHYRUM; k < HYPOGEUM_QUADRA; k++)
    {
        si (   f->adest[k] && !f->ultra[k] && k != f->vestibulum
            && !f->magnum[k])
        {
            loca[numerus++] = k;
        }
    }
    si (numerus == ZEPHYRUM)
    {
        redde FALSUM;
    }
    electum   = _sortiri(sors, numerus);
    f->scala  = loca[electum];
    numerus   = ZEPHYRUM;
    per (k = ZEPHYRUM; k < HYPOGEUM_QUADRA; k++)
    {
        /* scala et vestibulum ipsa in via sunt */
        si (   f->adest[k]
            && !f->ultra[k]
            && !_in_via(f, f->scala, f->vestibulum, k))
        {
            loca[numerus++] = k;
        }
    }
    si (numerus == ZEPHYRUM)
    {
        redde FALSUM;
    }
    electum    = _sortiri(sors, numerus);
    f->clavis  = loca[electum];
    redde VERUM;
}

/* (IV) ansae: ostia addita intra partem unam, quae clavem in viam
 * brevissimam non ponunt. FALSUM si nulla inventa */
interior b32
_ansas_addere (
    Adumbratio* f,
          Sors* sors)
{
    Par paria[PARIA_MAXIMA];
    s32 petitae;
    s32 numerus;
    s32 electum;
    s32 k;
    s32 a;
    s32 b;
    b32 licet;

    /* aula magna ipsa ansa est */
    petitae = (f->aula ? ZEPHYRUM : I)
        + _sortiri(sors, HYPOGEUM_ANSAE_MAXIMAE);
    per (k = ZEPHYRUM; k < petitae; k++)
    {
        numerus = ZEPHYRUM;
        per (a = ZEPHYRUM; a < HYPOGEUM_QUADRA; a++)
        {
            per (b = a + I; b < HYPOGEUM_QUADRA; b++)
            {
                si (   !f->adest[a]
                    || !f->adest[b]
                    || f->iuncta[a][b]
                    || f->ultra[a] != f->ultra[b]
                    || !_vicina(a, b))
                {
                    perge;
                }
                _iungere(f, a, b, VERUM);
                licet = !_in_via(f, f->scala, f->vestibulum, f->clavis);
                _iungere(f, a, b, FALSUM);
                si (licet)
                {
                    paria[numerus].a = a;
                    paria[numerus].b = b;
                    numerus++;
                }
            }
        }
        si (numerus == ZEPHYRUM)
        {
            redde f->aula || k > ZEPHYRUM;
        }
        electum = _sortiri(sors, numerus);
        _iungere(f, paria[electum].a, paria[electum].b, VERUM);
    }
    redde VERUM;
}

/* quadrum liberum munere impletur, ostio uno iunctum. @hospes: NULLUM:
 * quodvis primum citra portam */
interior b32
_additum_ponere (
       Adumbratio* f,
             Sors* sors,
              s32  hospes,
    HypogeumMunus  munus)
{
    Par paria[II * PARIA_MAXIMA];
    s32 numerus = ZEPHYRUM;
    s32 electum;
    s32 a;
    s32 b;

    per (a = ZEPHYRUM; a < HYPOGEUM_QUADRA; a++)
    {
        si (   !f->adest[a] || f->addita[a]
            || (hospes == NULLUM ? f->ultra[a] : a != hospes))
        {
            perge;
        }
        per (b = ZEPHYRUM; b < HYPOGEUM_QUADRA; b++)
        {
            si (!f->adest[b] && _vicina(a, b))
            {
                paria[numerus].a = a;
                paria[numerus].b = b;
                numerus++;
            }
        }
    }
    si (numerus == ZEPHYRUM)
    {
        redde FALSUM;
    }
    electum       = _sortiri(sors, numerus);
    a             = paria[electum].a;
    b             = paria[electum].b;
    f->adest[b]   = VERUM;
    f->ultra[b]   = f->ultra[a];
    f->addita[b]  = (s32)munus;
    _iungere(f, a, b, VERUM);
    redde VERUM;
}

/* trochlea angulus aulae quadrorum IV fit: arena iuxta, alae ceterae */
interior b32
_arenam_magnam_ponere (
    Adumbratio* f,
          Sors* sors)
{
    hic_manens constans s32 AD[IV] = { ZEPHYRUM, I, HYPOGEUM_COLUMNAE,
        HYPOGEUM_COLUMNAE + I };
    s32 loca[IV];
    s32 quadra[HYPOGEUM_AULAE_QUADRA];
    s32 numerus = ZEPHYRUM;
    s32 meum    = ZEPHYRUM;
    s32 arena;
    s32 j;
    s32 k;

    per (k = ZEPHYRUM; k < IV; k++)
    {
        b32 licet = _quattuor(f->trochlea - AD[k], quadra);
        b32 intus = FALSUM;

        per (j = ZEPHYRUM; licet && j < HYPOGEUM_AULAE_QUADRA; j++)
        {
            intus  = intus || quadra[j] == f->trochlea;
            licet  = quadra[j] == f->trochlea || !f->adest[quadra[j]];
        }
        si (licet && intus)
        {
            loca[numerus++] = f->trochlea - AD[k];
        }
    }
    si (numerus == ZEPHYRUM)
    {
        redde FALSUM;
    }
    (vacuum)_quattuor(loca[_sortiri(sors, numerus)], quadra);
    _in_orbem_iungere(f, quadra);
    per (k = ZEPHYRUM; k < HYPOGEUM_AULAE_QUADRA; k++)
    {
        meum                 = quadra[k] == f->trochlea ? k : meum;
        f->ultra[quadra[k]]  = VERUM;
    }
    arena = (meum + (_sortiri(sors, II) ? I : III))
        % HYPOGEUM_AULAE_QUADRA;
    per (k = ZEPHYRUM; k < HYPOGEUM_AULAE_QUADRA; k++)
    {
        si (k != meum)
        {
            f->addita[quadra[k]] = k == arena ? (s32)HYPOGEUM_ARENA
                : (s32)HYPOGEUM_ALA;
        }
    }
    redde VERUM;
}

/* (V) addita. FALSUM: arena debita locum non habet */
interior b32
_addita_ponere (
    Adumbratio* f,
          Sors* sors,
           s32  profunditas)
{
    HypogeumMunus munera[HYPOGEUM_ADDITA_MAXIMA];
              s32 petita;
              s32 k;

    si (   profunditas % HYPOGEUM_ARENAE_PERIODUS == ZEPHYRUM
        && !(profunditas >= HYPOGEUM_ARENAE_MAGNAE
        ? _arenam_magnam_ponere(f, sors)
        : _additum_ponere(f, sors, f->trochlea, HYPOGEUM_ARENA)))
    {
        redde FALSUM;
    }
    munera[ZEPHYRUM]  = HYPOGEUM_SACELLUM;
    munera[I]         = HYPOGEUM_THESAURUS;
    munera[II]        = HYPOGEUM_SALTUS;
    per (k = HYPOGEUM_ADDITA_MAXIMA - I; k > ZEPHYRUM; k--)
    {
                  s32 alter  = _sortiri(sors, k + I);
        HypogeumMunus m      = munera[k];

        munera[k]      = munera[alter];
        munera[alter]  = m;
    }
    petita = I + _sortiri(sors, HYPOGEUM_ADDITA_MAXIMA);
    per (k = ZEPHYRUM; k < petita; k++)
    {
        si (!_additum_ponere(f, sors, NULLUM, munera[k]))
        {
            frange;
        }
    }
    redde VERUM;
}

/* primum cubiculum quod munus habet; NULLUM licet */
interior s32
_cum_munere (
    constans Hypogeum* solum,
        HypogeumMunus  munus)
{
    s32 k;

    per (k = ZEPHYRUM; k < solum->cubiculorum; k++)
    {
        si (solum->cubicula[k].munus == munus)
        {
            redde k;
        }
    }
    redde NULLUM;
}

interior b32
_ampliari_potest (
    HypogeumMunus munus)
{
    redde munus == HYPOGEUM_COMMUNE || munus == HYPOGEUM_VESTIBULUM
        || munus == HYPOGEUM_CLAVIS;
}

/* quid cubiculum sit, ex munere et ostiis */
interior vacuum
_formam_eligere (
    Hypogeum* solum,
         s32  cubiculum,
        Sors* sors)
{
    HypogeumCubiculum* c = &solum->cubicula[cubiculum];
        HypogeumForma  formae[VIII];
                  s32  numerus = ZEPHYRUM;
                  b32  latera[IV];
                  s32  ostia;

    ostia = hypogeum_ostia_cubiculi(solum, cubiculum, latera);
    formae[numerus++] = HYPOGEUM_PLANA;
    commutatio (c->munus)
    {
        casus HYPOGEUM_COMMUNE:
            formae[numerus++] = HYPOGEUM_COLUMNATA;
            formae[numerus++] = HYPOGEUM_PULPITA;
            formae[numerus++] = HYPOGEUM_PONTES;
            si (   ostia == II
                && ((latera[ZEPHYRUM] && latera[II])
                    || (latera[I] && latera[III])))
            {
                /* raro licet: ergo ubi licet saepius */
                formae[numerus++] = HYPOGEUM_ANGUSTA;
                formae[numerus++] = HYPOGEUM_ANGUSTA;
                formae[numerus++] = HYPOGEUM_ANGUSTA;
            }
            frange;
        casus HYPOGEUM_VESTIBULUM:
        casus HYPOGEUM_CLAVIS:
            formae[numerus++] = HYPOGEUM_COLUMNATA;
            formae[numerus++] = HYPOGEUM_PULPITA;
            frange;
        casus HYPOGEUM_DEMERSUM:
        casus HYPOGEUM_TROCHLEA:
            formae[numerus++] = HYPOGEUM_PLANA;
            formae[numerus++] = HYPOGEUM_COLUMNATA;
            frange;
        casus HYPOGEUM_SACELLUM:
        casus HYPOGEUM_THESAURUS:
            formae[ZEPHYRUM] = HYPOGEUM_COLUMNATA;
            frange;
        casus HYPOGEUM_SCALA:
        casus HYPOGEUM_SALTUS:
        casus HYPOGEUM_ARENA:
        casus HYPOGEUM_CASTRA:
        casus HYPOGEUM_ALA:
        ordinarius:
            frange;
    }
    c->forma     = formae[_sortiri(sors, numerus)];
    c->varietas  = _sortiri(sors, II * HYPOGEUM_SALTUS_FORMAE);
    si (c->forma == HYPOGEUM_ANGUSTA)
    {
        /* moles secus viam: I si via secundum x */
        c->varietas = latera[I] ? I : ZEPHYRUM;
    }
    alioquin si (c->munus != HYPOGEUM_SALTUS)
    {
        c->varietas = c->varietas % II;
    }
}

/* cubiculorum pugnae fere dimidium dolia habet */
interior vacuum
_dolia_ponere (
    Hypogeum* solum,
        Sors* sors)
{
    s32 k;

    per (k = ZEPHYRUM; k < solum->cubiculorum; k++)
    {
        HypogeumCubiculum* c      = &solum->cubicula[k];
                      s32  sunt   = _sortiri(sors, II);
                      s32  quot   = _sortiri(sors, HYPOGEUM_DOLIA) + I;
                      s32  locus  = _sortiri(sors, IV);

        c->dolia        = ZEPHYRUM;
        c->dolii_locus  = ZEPHYRUM;
        si (   sunt && c->forma != HYPOGEUM_PONTES
            && (c->munus == HYPOGEUM_COMMUNE
            || c->munus == HYPOGEUM_VESTIBULUM
            || c->munus == HYPOGEUM_CLAVIS))
        {
            c->dolia        = quot;
            c->dolii_locus  = locus;
        }
    }
}

/* formae cubiculorum; interdum duo in aulam unam coeunt */
interior vacuum
_formas_ponere (
    Hypogeum* solum,
        Sors* sors)
{
    s32 loca[HYPOGEUM_OSTIA_MAXIMA];
    s32 numerus  = ZEPHYRUM;
    b32 aula     = FALSUM;
    s32 k;

    per (k = ZEPHYRUM; k < solum->cubiculorum; k++)
    {
        _formam_eligere(solum, k, sors);
        aula = aula || solum->cubicula[k].magnum;
    }
    si (aula)
    {
        HypogeumForma forma = _sortiri(sors, II) ? HYPOGEUM_COLUMNATA
            : HYPOGEUM_PLANA;

        per (k = ZEPHYRUM; k < solum->cubiculorum; k++)
        {
            si (solum->cubicula[k].magnum)
            {
                solum->cubicula[k].forma     = forma;
                solum->cubicula[k].varietas  = ZEPHYRUM;
            }
        }
    }
    per (k = ZEPHYRUM; k < solum->ostiorum; k++)
    {
        HypogeumOstium* o = &solum->ostia[k];

        si (   solum->cubicula[o->a].magnum
            && solum->cubicula[o->b].magnum)
        {
            o->amplum = VERUM;
        }
        alioquin si (   hypogeum_in_arena(solum, o->a)
                     && hypogeum_in_arena(solum, o->b))
        {
            o->amplum                               = VERUM;
            solum->cubicula[solum->trochlea].forma  = HYPOGEUM_PLANA;
        }
        alioquin si (   k != solum->porta
                     && _ampliari_potest(solum->cubicula[o->a].munus)
                     && _ampliari_potest(solum->cubicula[o->b].munus))
        {
            loca[numerus++] = k;
        }
    }
    si (!aula && numerus > ZEPHYRUM && _sortiri(sors, II) == ZEPHYRUM)
    {
        HypogeumOstium* o = &solum->ostia[loca[_sortiri(sors,
            numerus)]];
          HypogeumForma forma = _sortiri(sors, III) == ZEPHYRUM
              ? HYPOGEUM_PLANA : HYPOGEUM_COLUMNATA;

        o->amplum                       = VERUM;
        solum->cubicula[o->a].forma     = forma;
        solum->cubicula[o->b].forma     = forma;
        solum->cubicula[o->a].varietas  = ZEPHYRUM;
        solum->cubicula[o->b].varietas  = ZEPHYRUM;
    }
    _dolia_ponere(solum, sors);
}

interior HypogeumMunus
_munus (
    constans Adumbratio* f,
                    s32  quadrum)
{
    si (quadrum == f->scala)       redde HYPOGEUM_SCALA;
    si (quadrum == f->vestibulum)  redde HYPOGEUM_VESTIBULUM;
    si (quadrum == f->clavis)      redde HYPOGEUM_CLAVIS;
    si (quadrum == f->demersum)    redde HYPOGEUM_DEMERSUM;
    si (quadrum == f->trochlea)    redde HYPOGEUM_TROCHLEA;
    redde (HypogeumMunus)f->addita[quadrum];
}

interior vacuum
_transcribere (
    constans Adumbratio* f,
               Hypogeum* solum)
{
    HypogeumOstium* ostium;
               s32  indices[HYPOGEUM_QUADRA];
               s32  a;
               s32  b;

    per (a = ZEPHYRUM; a < HYPOGEUM_QUADRA; a++)
    {
        indices[a] = NULLUM;
        si (f->adest[a])
        {
            HypogeumCubiculum* c = &solum->cubicula[solum->cubiculorum];

            c->quadrum_x  = a % HYPOGEUM_COLUMNAE;
            c->quadrum_z  = a / HYPOGEUM_COLUMNAE;
            c->munus      = _munus(f, a);
            c->magnum     = f->magnum[a];
            indices[a]    = solum->cubiculorum++;
        }
    }
    solum->scala       = indices[f->scala];
    solum->vestibulum  = indices[f->vestibulum];
    solum->clavis      = indices[f->clavis];
    solum->demersum    = indices[f->demersum];
    solum->trochlea    = indices[f->trochlea];
    solum->sacellum    = _cum_munere(solum, HYPOGEUM_SACELLUM);
    solum->thesaurus   = _cum_munere(solum, HYPOGEUM_THESAURUS);
    solum->saltus      = _cum_munere(solum, HYPOGEUM_SALTUS);
    solum->arena       = _cum_munere(solum, HYPOGEUM_ARENA);
    per (a = ZEPHYRUM; a < HYPOGEUM_QUADRA; a++)
    {
        per (b = a + I; b < HYPOGEUM_QUADRA; b++)
        {
            si (!f->iuncta[a][b])
            {
                perge;
            }
            ostium     = &solum->ostia[solum->ostiorum];
            ostium->a  = indices[a];
            ostium->b  = indices[b];
            /* b aut ad dextram est aut infra */
            ostium->x = (a % HYPOGEUM_COLUMNAE) * HYPOGEUM_LATUS
                + (b == a + I ? HYPOGEUM_LATUS : HYPOGEUM_LATUS / II);
            ostium->z = (a / HYPOGEUM_COLUMNAE) * HYPOGEUM_LATUS
                + (b == a + I ? HYPOGEUM_LATUS / II : HYPOGEUM_LATUS);
            si (   (a == f->vestibulum && b == f->demersum)
                || (b == f->vestibulum && a == f->demersum))
            {
                solum->porta = solum->ostiorum;
            }
            solum->ostiorum++;
        }
    }
}

b32
hypogeum_struere (
               s64  semen,
               s32  castellum_x,
               s32  castellum_z,
               s32  profunditas,
          Hypogeum* exitus,
    HypogeumVitium* vitium)
{
          Sors basis;
          Sors columna;
          Sors ordo;
          Sors stratum;
          Sors sors;
    Adumbratio f;
           b32 aula;
           s32 cubiculorum;
           s32 ultra_portam;
           s32 k;

    si (!exitus)
    {
        _vitium_ponere(vitium, HYPOGEUM_VITIUM_ARGUMENTUM);
        redde FALSUM;
    }
    memset(exitus, ZEPHYRUM, magnitudo(*exitus));
    si (profunditas < I)
    {
        _vitium_ponere(vitium, HYPOGEUM_VITIUM_PROFUNDITAS);
        redde FALSUM;
    }
    sors_seminare(&basis, (i64)semen, SERIES_SOLI);
    columna  = sors_derivare(&basis, (i64)(i32)castellum_x);
    ordo     = sors_derivare(&columna, (i64)(i32)castellum_z);
    stratum  = sors_derivare(&ordo, (i64)(i32)profunditas);
    /* numeri ante conatus eliguntur: aliter conatus fracti solis parvis
     * nocerent, quae saepius franguntur */
    cubiculorum = HYPOGEUM_CUBICULA_MINIMA + _sortiri(&stratum,
        HYPOGEUM_PRIMA_MAXIMA - HYPOGEUM_CUBICULA_MINIMA + I);
    ultra_portam = HYPOGEUM_ULTRA_MINIMA + _sortiri(&stratum,
        HYPOGEUM_ULTRA_MAXIMA - HYPOGEUM_ULTRA_MINIMA + I);
    aula = profunditas >= HYPOGEUM_AULAE_PRIMA
        && profunditas % HYPOGEUM_ARENAE_PERIODUS != ZEPHYRUM;
    si (aula && cubiculorum == HYPOGEUM_CUBICULA_MINIMA)
    {
        cubiculorum++;                /* quadra IV aula tenet */
    }
    si (   profunditas >= HYPOGEUM_ARENAE_MAGNAE
        && profunditas % HYPOGEUM_ARENAE_PERIODUS == ZEPHYRUM)
    {
        cubiculorum = HYPOGEUM_CUBICULA_MINIMA;  /* locus arenae */
    }
    per (k = ZEPHYRUM; k < HYPOGEUM_CONATUS_MAXIMI; k++)
    {
        sors = sors_derivare(&stratum, (i64)(i32)k);
        memset(&f, ZEPHYRUM, magnitudo(f));
        f.aula          = aula;
        f.cubiculorum   = cubiculorum;
        f.ultra_portam  = ultra_portam;
        _cubicula_ponere(&f, &sors);
        si (   !_portam_eligere(&f, &sors)
            || !_scalam_et_clavem_ponere(&f, &sors)
            || !_ansas_addere(&f, &sors)
            || !_addita_ponere(&f, &sors, profunditas))
        {
            perge;
        }
        exitus->semen        = semen;
        exitus->castellum_x  = castellum_x;
        exitus->castellum_z  = castellum_z;
        exitus->profunditas  = profunditas;
        exitus->conatus      = k + I;
        _transcribere(&f, exitus);
        _formas_ponere(exitus, &sors);
        _vitium_ponere(vitium, HYPOGEUM_BENE);
        redde VERUM;
    }
    _vitium_ponere(vitium, HYPOGEUM_VITIUM_CONATUS);
    redde FALSUM;
}


/* ==================================================
 * Incolae
 * ================================================== */

HypogeumMores
hypogeum_mores_ordinarii (vacuum)
{
    HypogeumMores m;

    m.vestibulum.fungi          = VI;
    m.vestibulum.limi           = ZEPHYRUM;
    m.clavis.fungi              = ZEPHYRUM;
    m.clavis.limi               = I;
    m.demersum.fungi            = VI;
    m.demersum.limi             = I;
    m.trochlea.fungi            = ZEPHYRUM;
    m.trochlea.limi             = ZEPHYRUM;
    m.thesaurus.fungi           = IV;
    m.thesaurus.limi            = II;
    m.arena.fungi               = VI;
    m.arena.limi                = I;
    m.pontes.fungi              = ZEPHYRUM;
    m.pontes.limi               = I;
    m.aula.fungi                = IV;
    m.aula.limi                 = I;
    m.communia[ZEPHYRUM].fungi  = IV;
    m.communia[ZEPHYRUM].limi   = ZEPHYRUM;
    m.communia[I].fungi         = ZEPHYRUM;
    m.communia[I].limi          = I;
    m.communia[II].fungi        = ZEPHYRUM;
    m.communia[II].limi         = I;
    m.communia[III].fungi       = IV;
    m.communia[III].limi        = ZEPHYRUM;
    m.fungi_soli                = IV;
    m.remedii_numerator         = I;
    m.remedii_denominator       = IV;
    m.margo                     = II;
    m.spatium                   = II;
    m.spatium_ostii             = III;
    m.dolii_mora                = XC;
    m.dolii_radius              = XIV;
    m.dolii_damnum              = VI;
    m.dolii_damnum_athletae     = I;
    redde m;
}

interior b32
_portio_valida (
    constans HypogeumPortio* p)
{
    redde p->fungi >= ZEPHYRUM
        && p->fungi <= HYPOGEUM_FUNGI_MAXIMI
        && p->limi >= ZEPHYRUM
        && p->limi <= HYPOGEUM_LIMI_MAXIMI;
}

interior b32
_mores_validi (
    constans HypogeumMores* m)
{
    s32 k;

    per (k = ZEPHYRUM; k < HYPOGEUM_COMMUNIA_MAXIMA; k++)
    {
        si (!_portio_valida(&m->communia[k]))
        {
            redde FALSUM;
        }
    }
    /* spatium I minimum: duo in loco uno numquam */
    redde _portio_valida(&m->vestibulum)
        && _portio_valida(&m->clavis)
        && _portio_valida(&m->demersum)
        && _portio_valida(&m->trochlea)
        && _portio_valida(&m->thesaurus)
        && _portio_valida(&m->arena)
        && _portio_valida(&m->pontes)
        && _portio_valida(&m->aula)
        && m->fungi_soli >= ZEPHYRUM
        && m->remedii_numerator >= ZEPHYRUM
        && m->remedii_denominator >= I
        && m->remedii_numerator <= m->remedii_denominator
        && m->margo >= I
        && m->margo <= HYPOGEUM_LATUS / II
        && m->spatium >= I
        && m->spatium <= HYPOGEUM_LATUS
        && m->spatium_ostii >= I
        && m->spatium_ostii <= HYPOGEUM_LATUS
        && m->dolii_mora >= I
        && m->dolii_radius >= I
        && m->dolii_damnum >= ZEPHYRUM
        && m->dolii_damnum_athletae >= ZEPHYRUM;
}

/* indices intra fines sunt et munera cum eis consentiunt */
interior b32
_solum_validum (
    constans Hypogeum* solum)
{
    s32 k;

    si (   solum->cubiculorum < HYPOGEUM_CUBICULA_MINIMA
        || solum->cubiculorum > HYPOGEUM_CUBICULA_MAXIMA
        || solum->ostiorum < solum->cubiculorum
        || solum->ostiorum > HYPOGEUM_OSTIA_MAXIMA
        || solum->porta < ZEPHYRUM
        || solum->porta >= solum->ostiorum)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < solum->ostiorum; k++)
    {
        si (   solum->ostia[k].a < ZEPHYRUM
            || solum->ostia[k].b <= solum->ostia[k].a
            || solum->ostia[k].b >= solum->cubiculorum)
        {
            redde FALSUM;
        }
    }
    per (k = ZEPHYRUM; k < solum->cubiculorum; k++)
    {
        HypogeumMunus m = solum->cubicula[k].munus;

        si (   (m == HYPOGEUM_SCALA)      != (k == solum->scala)
            || (m == HYPOGEUM_VESTIBULUM) != (k == solum->vestibulum)
            || (m == HYPOGEUM_CLAVIS)     != (k == solum->clavis)
            || (m == HYPOGEUM_DEMERSUM)   != (k == solum->demersum)
            || (m == HYPOGEUM_TROCHLEA)   != (k == solum->trochlea)
            || (m == HYPOGEUM_SACELLUM)   != (k == solum->sacellum)
            || (m == HYPOGEUM_THESAURUS)  != (k == solum->thesaurus)
            || (m == HYPOGEUM_SALTUS)     != (k == solum->saltus)
            || (m == HYPOGEUM_ARENA)      != (k == solum->arena))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* FNV-1a super octetos numeri, a minimo */
interior i64
_miscere (
    i64 h,
    i64 valor)
{
    s32 k;

    per (k = ZEPHYRUM; k < VIII; k++)
    {
        h      = (h ^ (valor & 0xFFULL)) * 0x100000001B3ULL;
        valor  = valor >> VIII;
    }
    redde h;
}

/* vestigium structurae: campi ordine certo, numquam octeti structurae
 * ipsius. 'conatus' notitia est, non structura */
interior i64
_vestigium (
    constans Hypogeum* solum)
{
    i64 h = 0xCBF29CE484222325ULL;
    s32 k;

    h = _miscere(h, (i64)solum->semen);
    h = _miscere(h, (i64)(i32)solum->castellum_x);
    h = _miscere(h, (i64)(i32)solum->castellum_z);
    h = _miscere(h, (i64)(i32)solum->profunditas);
    h = _miscere(h, (i64)(i32)solum->cubiculorum);
    per (k = ZEPHYRUM; k < solum->cubiculorum; k++)
    {
        h = _miscere(h, (i64)(i32)solum->cubicula[k].quadrum_x);
        h = _miscere(h, (i64)(i32)solum->cubicula[k].quadrum_z);
        h = _miscere(h, (i64)(i32)solum->cubicula[k].munus);
        h = _miscere(h, (i64)(i32)solum->cubicula[k].forma);
        h = _miscere(h, (i64)(i32)solum->cubicula[k].varietas);
        h = _miscere(h, (i64)(i32)solum->cubicula[k].dolia);
        h = _miscere(h, (i64)(i32)solum->cubicula[k].dolii_locus);
    }
    h = _miscere(h, (i64)(i32)solum->ostiorum);
    per (k = ZEPHYRUM; k < solum->ostiorum; k++)
    {
        h = _miscere(h, (i64)(i32)solum->ostia[k].a);
        h = _miscere(h, (i64)(i32)solum->ostia[k].b);
        h = _miscere(h, (i64)(i32)solum->ostia[k].amplum);
    }
    redde _miscere(h, (i64)(i32)solum->porta);
}

interior b32
_remotum (
    s32 a_x,
    s32 a_z,
    s32 b_x,
    s32 b_z,
    s32 spatium)
{
    s32 d_x = a_x - b_x;
    s32 d_z = a_z - b_z;

    redde d_x * d_x + d_z * d_z >= spatium * spatium;
}

/* estne circa (x, z), a medio cubiculi, solum planum et vacuum? */
interior b32
_partes_sinunt (
    constans HypogeumPars* partes,
                      s32  numerus,
                      s32  x,
                      s32  z)
{
    s32 a;
    s32 k;

    x *= HYPOGEUM_QUARTAE;
    z *= HYPOGEUM_QUARTAE;
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        constans HypogeumPars* p = &partes[k];

        si (   p->summum > ZEPHYRUM
            && II * (x - p->x) < p->latitudo + HYPOGEUM_QUARTAE
            && II * (p->x - x) < p->latitudo + HYPOGEUM_QUARTAE
            && II * (z - p->z) < p->profunditas + HYPOGEUM_QUARTAE
            && II * (p->z - z) < p->profunditas + HYPOGEUM_QUARTAE)
        {
            redde FALSUM;
        }
    }
    /* anguli IV incolae omnes in solo stant */
    per (a = ZEPHYRUM; a < IV; a++)
    {
        s32 a_x   = x + (a % II ? III : -III);
        s32 a_z   = z + (a / II ? III : -III);
        b32 stat  = FALSUM;

        per (k = ZEPHYRUM; k < numerus && !stat; k++)
        {
            constans HypogeumPars* p = &partes[k];

            stat = p->summum == ZEPHYRUM
                && II * a_x >= II * p->x - p->latitudo
                && II * a_x <= II * p->x + p->latitudo
                && II * a_z >= II * p->z - p->profunditas
                && II * a_z <= II * p->z + p->profunditas;
        }
        si (!stat)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* loca cubiculi ubi incola stare potest: procul a parietibus, ostiis,
 * re media (si munus rem habet) */
interior s32
_loca_colligere (
         constans Hypogeum* solum,
    constans HypogeumMores* mores,
                       s32  cubiculum,
                       Par* loca)
{
    HypogeumMunus munus = solum->cubicula[cubiculum].munus;
     HypogeumPars partes[HYPOGEUM_PARTES_MAXIMAE];
              s32 partium;
              s32 medium_x;
              s32 medium_z;
              s32 numerus = ZEPHYRUM;
              s32 spatium = HYPOGEUM_LATUS / II - mores->margo;
              s32 x;
              s32 z;
              s32 k;
              b32 licet;

    partium = hypogeum_partes(solum, cubiculum, partes);
    hypogeum_medium(solum, cubiculum, &medium_x, &medium_z);
    per (z = medium_z - spatium; z <= medium_z + spatium; z++)
    {
        per (x = medium_x - spatium; x <= medium_x + spatium; x++)
        {
            licet = (munus == HYPOGEUM_COMMUNE
                || munus == HYPOGEUM_VESTIBULUM
                || _remotum(x, z, medium_x, medium_z, mores->spatium))
                && _partes_sinunt(partes, partium, x - medium_x,
                    z - medium_z);
            per (k = ZEPHYRUM; licet && k < solum->ostiorum; k++)
            {
                constans HypogeumOstium* o = &solum->ostia[k];

                licet = (o->a != cubiculum && o->b != cubiculum)
                    || _remotum(x, z, o->x, o->z,
                        mores->spatium_ostii);
            }
            si (licet)
            {
                loca[numerus].a = x;
                loca[numerus].b = z;
                numerus++;
            }
        }
    }
    redde numerus;
}

/* tot loca eligere, inter se remota. Conatus fortuiti; ultimus ordine
 * loca implet, quod densius est. Redde: quot conatus, 0 si frustra */
interior s32
_loca_eligere (
    constans Par* loca,
             s32  numerus,
             s32  petita,
             s32  spatium,
            Sors* sors,
             Par* electa)
{
    Par libera[LOCI_MAXIMI];
    s32 liberorum;
    s32 superstites;
    s32 electum;
    s32 conatus;
    s32 n;
    s32 k;

    per (conatus = I; conatus <= CONATUS_LOCI; conatus++)
    {
        per (k = ZEPHYRUM; k < numerus; k++)
        {
            libera[k] = loca[k];
        }
        liberorum = numerus;
        per (n = ZEPHYRUM; n < petita && liberorum > ZEPHYRUM; n++)
        {
            electum = conatus < CONATUS_LOCI
                ? _sortiri(sors, liberorum) : ZEPHYRUM;
            electa[n]    = libera[electum];
            superstites  = ZEPHYRUM;
            per (k = ZEPHYRUM; k < liberorum; k++)
            {
                si (_remotum(libera[k].a, libera[k].b, electa[n].a,
                    electa[n].b, spatium))
                {
                    libera[superstites] = libera[k];
                    superstites++;
                }
            }
            liberorum = superstites;
        }
        si (n == petita)
        {
            redde conatus;
        }
    }
    redde ZEPHYRUM;
}

/* portiones communes inter cubicula sine munere miscentur; cetera ex
 * munere suo */
interior vacuum
_portiones_ponere (
         constans Hypogeum* solum,
    constans HypogeumMores* mores,
                      Sors* sors,
            HypogeumPortio* portiones)
{
    HypogeumPortio communia[HYPOGEUM_COMMUNIA_MAXIMA];
               s32 numerus = ZEPHYRUM;
               s32 proxima = ZEPHYRUM;
               s32 k;

    per (k = ZEPHYRUM; k < HYPOGEUM_COMMUNIA_MAXIMA; k++)
    {
        communia[k] = mores->communia[k];
    }
    per (k = ZEPHYRUM; k < solum->cubiculorum; k++)
    {
        numerus += solum->cubicula[k].munus == HYPOGEUM_COMMUNE
            && solum->cubicula[k].forma != HYPOGEUM_PONTES
            && !solum->cubicula[k].magnum ? I : ZEPHYRUM;
    }
    per (k = numerus - I; k > ZEPHYRUM; k--)
    {
                   s32 alter  = _sortiri(sors, k + I);
        HypogeumPortio p      = communia[k];

        communia[k]      = communia[alter];
        communia[alter]  = p;
    }
    per (k = ZEPHYRUM; k < solum->cubiculorum; k++)
    {
        portiones[k].fungi  = ZEPHYRUM;
        portiones[k].limi   = ZEPHYRUM;
        si (solum->cubicula[k].magnum)
        {
            portiones[k] = mores->aula;
            perge;
        }
        commutatio (solum->cubicula[k].munus)
        {
            casus HYPOGEUM_VESTIBULUM:
                portiones[k] = mores->vestibulum;
                frange;
            casus HYPOGEUM_CLAVIS:
                portiones[k] = mores->clavis;
                frange;
            casus HYPOGEUM_DEMERSUM:
                portiones[k] = mores->demersum;
                frange;
            casus HYPOGEUM_TROCHLEA:
                portiones[k] = mores->trochlea;
                frange;
            casus HYPOGEUM_THESAURUS:
                portiones[k] = mores->thesaurus;
                frange;
            casus HYPOGEUM_ALA:
            casus HYPOGEUM_ARENA:
                portiones[k] = mores->arena;
                frange;
            casus HYPOGEUM_COMMUNE:
                si (solum->cubicula[k].forma == HYPOGEUM_PONTES)
                {
                    portiones[k] = mores->pontes;
                    frange;
                }
                portiones[k] = communia[proxima];
                proxima++;
                frange;
            casus HYPOGEUM_SCALA:
            casus HYPOGEUM_SACELLUM:
            casus HYPOGEUM_SALTUS:
            casus HYPOGEUM_CASTRA:
            ordinarius:
                frange;
        }
    }
}

/* cubiculum unum. Loca et remedia rivos suos habent: mores locorum
 * remedia non mutant, et cubiculum alterum alterum non tangit */
interior b32
_cubiculum_implere (
          constans Hypogeum* solum,
     constans HypogeumMores* mores,
                        s32  cubiculum,
    constans HypogeumPortio* portio,
              constans Sors* basis,
            HypogeumIncolae* exitus)
{
     Par loca[LOCI_MAXIMI];
     Par electa[HYPOGEUM_FUNGI_MAXIMI + HYPOGEUM_LIMI_MAXIMI];
    Sors rivus_locorum;
    Sors rivus_remediorum;
     s32 petita = portio->fungi + portio->limi;
     s32 numerus;
     s32 conatus;
     s32 k;

    si (petita == ZEPHYRUM)
    {
        redde VERUM;
    }
    rivus_locorum     = sors_derivare(basis, (i64)(II * cubiculum + I));
    rivus_remediorum  = sors_derivare(basis,
        (i64)(II * cubiculum + II));
    numerus  = _loca_colligere(solum, mores, cubiculum, loca);
    conatus  = _loca_eligere(loca, numerus, petita, mores->spatium,
        &rivus_locorum, electa);
    si (conatus == ZEPHYRUM)
    {
        redde FALSUM;
    }
    si (conatus > exitus->conatus)
    {
        exitus->conatus = conatus;
    }
    per (k = ZEPHYRUM; k < petita; k++)
    {
        HypogeumIncola* n = &exitus->incolae[exitus->numerus];

        n->genus = k < portio->fungi
            ? HYPOGEUM_FUNGUS : HYPOGEUM_LIMUS;
        n->cubiculum  = cubiculum;
        n->x          = electa[k].a;
        n->z          = electa[k].b;
        n->duorum     = n->genus == HYPOGEUM_FUNGUS
            && k >= mores->fungi_soli;
        n->remedia[ZEPHYRUM] = sors_casu(&rivus_remediorum,
            (i32)mores->remedii_numerator,
            (i32)mores->remedii_denominator);
        si (n->genus == HYPOGEUM_LIMUS)
        {
            n->remedia[I] = sors_casu(&rivus_remediorum,
                (i32)mores->remedii_numerator,
                (i32)mores->remedii_denominator);
        }
        exitus->numerus++;
    }
    redde VERUM;
}

b32
hypogeum_incolas_distribuere (
         constans Hypogeum* solum,
    constans HypogeumMores* mores,
                       s32  descensus,
           HypogeumIncolae* exitus,
            HypogeumVitium* vitium)
{
    HypogeumPortio portiones[HYPOGEUM_CUBICULA_MAXIMA];
              Sors structura_ipsa;
              Sors basis;
              Sors rivus_portionum;
    HypogeumVitium v = HYPOGEUM_BENE;
               s32 k;

    si (exitus)
    {
        memset(exitus, ZEPHYRUM, magnitudo(*exitus));
    }
    si (!solum || !mores || !exitus)    v = HYPOGEUM_VITIUM_ARGUMENTUM;
    alioquin si (!_solum_validum(solum)) v = HYPOGEUM_VITIUM_SOLUM;
    alioquin si (!_mores_validi(mores))  v = HYPOGEUM_VITIUM_MORES;
    alioquin si (descensus < ZEPHYRUM)   v = HYPOGEUM_VITIUM_DESCENSUS;
    si (v != HYPOGEUM_BENE)
    {
        _vitium_ponere(vitium, v);
        redde FALSUM;
    }
    sors_seminare(&structura_ipsa, _vestigium(solum), SERIES_INCOLAE);
    basis = sors_derivare(&structura_ipsa, (i64)(i32)descensus);
    rivus_portionum = sors_derivare(&basis, ZEPHYRUM);
    _portiones_ponere(solum, mores, &rivus_portionum, portiones);
    exitus->descensus = descensus;
    per (k = ZEPHYRUM; k < solum->cubiculorum; k++)
    {
        si (!_cubiculum_implere(solum, mores, k, &portiones[k], &basis,
            exitus))
        {
            memset(exitus, ZEPHYRUM, magnitudo(*exitus));
            _vitium_ponere(vitium, HYPOGEUM_VITIUM_LOCUS);
            redde FALSUM;
        }
    }
    _vitium_ponere(vitium, HYPOGEUM_BENE);
    redde VERUM;
}

vacuum
hypogeum_medium (
    constans Hypogeum* solum,
                  s32  cubiculum,
                  s32* x,
                  s32* z)
{
    constans HypogeumCubiculum* c = &solum->cubicula[cubiculum];

    *x = c->quadrum_x * HYPOGEUM_LATUS + HYPOGEUM_LATUS / II;
    *z = c->quadrum_z * HYPOGEUM_LATUS + HYPOGEUM_LATUS / II;
}


b32
hypogeum_in_arena (
    constans Hypogeum* solum,
                  s32  cubiculum)
{
    redde solum->arena != HYPOGEUM_ABEST
        && cubiculum != HYPOGEUM_ABEST
        && (cubiculum == solum->arena || cubiculum == solum->trochlea
        || solum->cubicula[cubiculum].munus == HYPOGEUM_ALA);
}


/* ==================================================
 * Textus
 * ================================================== */

constans character*
hypogeum_munus_titulus (
    HypogeumMunus munus)
{
    commutatio (munus)
    {
        casus HYPOGEUM_SCALA:       redde "SCALA";
        casus HYPOGEUM_VESTIBULUM:  redde "VESTIBULUM";
        casus HYPOGEUM_CLAVIS:      redde "CLAVIS";
        casus HYPOGEUM_DEMERSUM:    redde "DEMERSUM";
        casus HYPOGEUM_TROCHLEA:    redde "TROCHLEA";
        casus HYPOGEUM_SACELLUM:    redde "SACELLUM";
        casus HYPOGEUM_THESAURUS:   redde "THESAURUS";
        casus HYPOGEUM_SALTUS:      redde "SALTUS";
        casus HYPOGEUM_ARENA:       redde "ARENA";
        casus HYPOGEUM_CASTRA:      redde "CASTRA";
        casus HYPOGEUM_ALA:         redde "ALA";
        casus HYPOGEUM_COMMUNE:
        ordinarius:                 redde "";
    }
}

constans character*
hypogeum_vitium_textus (
    HypogeumVitium vitium)
{
    commutatio (vitium)
    {
        casus HYPOGEUM_BENE:
            redde "nullum vitium";
        casus HYPOGEUM_VITIUM_ARGUMENTUM:
            redde "argumentum NIHIL";
        casus HYPOGEUM_VITIUM_PROFUNDITAS:
            redde "profunditas infra I";
        casus HYPOGEUM_VITIUM_CONATUS:
            redde "nullus conatus leges omnes servavit";
        casus HYPOGEUM_VITIUM_DESCENSUS:
            redde "numerus descensuum infra 0";
        casus HYPOGEUM_VITIUM_SOLUM:
            redde "solum non ex hypogeum_struere";
        casus HYPOGEUM_VITIUM_MORES:
            redde "mos extra fines";
        casus HYPOGEUM_VITIUM_LOCUS:
            redde "incolae in cubiculum non capiuntur";
        ordinarius:
            redde "vitium ignotum";
    }
}

/* cella quadri in mappa cum pariete uno: latera communia sunt */
#define CELLA_LATA      XIII
#define CELLA_ALTA      IV
#define MAPPA_LATA      (HYPOGEUM_COLUMNAE * CELLA_LATA + I)
#define MAPPA_ALTA      (HYPOGEUM_ORDINES * CELLA_ALTA + I)

interior vacuum
_lineam_ponere (
             character* linea,
    constans character* textus)
{
    memcpy(linea, textus, strlen(textus));
}

interior vacuum
_cubiculum_pingere (
             character  mappa[MAPPA_ALTA][MAPPA_LATA],
     constans Hypogeum* solum,
constans HypogeumIncolae* incolae,
                   s32  cubiculum)
{
    hic_manens constans character* constans FORMAE[] = {
        "", "columnae", "angusta", "pulpita", "pontes"
    };
    constans HypogeumCubiculum* c = &solum->cubicula[cubiculum];
                     character  textus[LXIV];
                           s32  x0      = c->quadrum_x * CELLA_LATA;
                           s32  z0      = c->quadrum_z * CELLA_ALTA;
                           s32  fungi   = ZEPHYRUM;
                           s32  duorum  = ZEPHYRUM;
                           s32  limi    = ZEPHYRUM;
                           s32  k;

    per (k = ZEPHYRUM; k <= CELLA_LATA; k++)
    {
        character signum = k % CELLA_LATA == ZEPHYRUM ? '+' : '-';

        mappa[z0][x0 + k]               = signum;
        mappa[z0 + CELLA_ALTA][x0 + k]  = signum;
    }
    per (k = I; k < CELLA_ALTA; k++)
    {
        mappa[z0 + k][x0]               = '|';
        mappa[z0 + k][x0 + CELLA_LATA]  = '|';
    }
    _lineam_ponere(&mappa[z0 + I][x0 + II],
        hypogeum_munus_titulus(c->munus));
    sprintf(textus, "%d %s", cubiculum, FORMAE[c->forma]);
    _lineam_ponere(&mappa[z0 + II][x0 + II], textus);
    per (k = ZEPHYRUM; incolae && k < incolae->numerus; k++)
    {
        constans HypogeumIncola* n = &incolae->incolae[k];

        si (n->cubiculum != cubiculum)
        {
            perge;
        }
        si (n->genus == HYPOGEUM_LIMUS)
        {
            limi++;
        }
        alioquin
        {
            fungi++;
            duorum += n->duorum ? I : ZEPHYRUM;
        }
    }
    k = ZEPHYRUM;
    si (fungi > ZEPHYRUM)
    {
        k += sprintf(textus + k, "%df", fungi);
    }
    si (duorum > ZEPHYRUM)
    {
        k += sprintf(textus + k, "(-%d)", duorum);
    }
    si (limi > ZEPHYRUM)
    {
        k += sprintf(textus + k, "%s%dl", k > ZEPHYRUM ? " " : "",
            limi);
    }
    textus[k] = '\0';
    _lineam_ponere(&mappa[z0 + III][x0 + II], textus);
}

chorda
hypogeum_mappam_scribere (
           constans Hypogeum* solum,
    constans HypogeumIncolae* incolae,
                     Piscina* piscina)
{
            character  mappa[MAPPA_ALTA][MAPPA_LATA];
            character  textus[CCLVI];
    ChordaAedificator* a = chorda_aedificator_creare(piscina, MXXIV);
                  s32  remedia = ZEPHYRUM;
                  s32  finis;
                  s32  k;
                  s32  n;

    memset(mappa, ' ', magnitudo(mappa));
    per (k = ZEPHYRUM; k < solum->cubiculorum; k++)
    {
        _cubiculum_pingere(mappa, solum, incolae, k);
    }
    per (k = ZEPHYRUM; k < solum->ostiorum; k++)
    {
        constans HypogeumCubiculum* c =
            &solum->cubicula[solum->ostia[k].a];
        character signum  = k == solum->porta ? '#' : ' ';
              s32 x0      = c->quadrum_x * CELLA_LATA;
              s32 z0      = c->quadrum_z * CELLA_ALTA;

        si (solum->cubicula[solum->ostia[k].b].quadrum_z
            == c->quadrum_z)
        {
            mappa[z0 + II][x0 + CELLA_LATA] = signum;
            si (solum->ostia[k].amplum)
            {
                mappa[z0 + I][x0 + CELLA_LATA]    = ' ';
                mappa[z0 + III][x0 + CELLA_LATA]  = ' ';
            }
            perge;
        }
        per (n = solum->ostia[k].amplum ? I : IV; n <= CELLA_LATA
            - (solum->ostia[k].amplum ? I : IV); n++)
        {
            mappa[z0 + CELLA_ALTA][x0 + n] = signum;
        }
    }
    /* semen LXIV bitorum: XXXII superiora et inferiora hexadecimalia
     * (C89 formam longiorem non habet) */
    sprintf(textus, "semen %08x%08x castellum (%d, %d) profunditas %d: "
        "cubicula %d, ostia %d, ansae %d, conatus %d\n",
        (i32)((i64)solum->semen >> XXXII),
        (i32)((i64)solum->semen & 0xFFFFFFFFULL),
        solum->castellum_x, solum->castellum_z, solum->profunditas,
        solum->cubiculorum, solum->ostiorum,
        solum->ostiorum - solum->cubiculorum + I, solum->conatus);
    chorda_aedificator_appendere_literis(a, textus);
    per (k = ZEPHYRUM; k < MAPPA_ALTA; k++)
    {
        finis = MAPPA_LATA;
        dum (finis > ZEPHYRUM && mappa[k][finis - I] == ' ')
        {
            finis--;
        }
        si (finis == ZEPHYRUM)
        {
            perge;
        }
        memcpy(textus, mappa[k], (memoriae_index)finis);
        textus[finis] = '\0';
        chorda_aedificator_appendere_literis(a, textus);
        chorda_aedificator_appendere_character(a, '\n');
    }
    si (incolae)
    {
        per (k = ZEPHYRUM; k < incolae->numerus; k++)
        {
            remedia += incolae->incolae[k].remedia[ZEPHYRUM]
                ? I : ZEPHYRUM;
            remedia += incolae->incolae[k].remedia[I] ? I : ZEPHYRUM;
        }
        sprintf(textus, "descensus %d: incolae %d, remedia %d\n",
            incolae->descensus, incolae->numerus, remedia);
        chorda_aedificator_appendere_literis(a, textus);
    }
    redde chorda_aedificator_finire(a);
}
