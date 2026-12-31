/* probatio_harena_fauces.c - lusor foramen fit: quid cadat, quo non
 * eat, quomodo finiatur, duo, sacella, cursus iteratus */

#include "latina.h"
#include "credo.h"
#include "gigas_mores.h"
#include "harena_descensus.h"
#include "harena_fauces.h"
#include "harena_mores.h"
#include "piscina.h"
#include "pugna_mores.h"
#include "sors.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define SOLA          XL
#define DIMIDIUM      10.0f
#define GRADUS_USUS   900u          /* X secundae, clausura, lapsus */
#define PROFUNDA      8

nomen structura {
         HarenaDescensus d;
                   Pugna p;
              PugnaMores pugnae;
           HypogeumMores incolarum;
              GigasMores gigantis;
              GigasMores truces;
       HarenaMercesMores mercium;
       HarenaFaucesMores fauces;
    HarenaDescensusMores mores;
           PugnaVoluntas voluntates[PUGNA_ATHLETAE];
} Ludus;

hic_manens Piscina* _piscina;
hic_manens Ludus    _ludus;
hic_manens Pugna    _ante;

/* credo indicem gradus servat, non textum: manere debet */
hic_manens character _vestigium[LXIV];

interior vacuum
_parare (
    CredoContextus* c)
{
    Ludus* l = &_ludus;

    (vacuum)c;
    _piscina = piscina_generare_dynamicum("fauces", CDXCIX * M);
    memset(&_ante, ZEPHYRUM, magnitudo(_ante));
    memset(_vestigium, ZEPHYRUM, magnitudo(_vestigium));
    memset(l, ZEPHYRUM, magnitudo(*l));
    l->pugnae           = pugna_mores_ordinarii();
    l->incolarum        = hypogeum_mores_ordinarii();
    l->gigantis         = gigas_mores_ordinarii();
    l->truces           = trux_mores_ordinarii();
    l->mercium          = harena_merces_mores_ordinarii();
    l->fauces           = harena_fauces_mores_ordinarii();
    l->mores.pugnae     = &l->pugnae;
    l->mores.incolarum  = &l->incolarum;
    l->mores.gigantis   = &l->gigantis;
    l->mores.truces     = &l->truces;
    l->mores.mercium    = &l->mercium;
    l->mores.fauces     = &l->fauces;
    CREDO_NECESSE(harena_descensus_creare(&l->d, _piscina));
}

interior vacuum
_purgare (
    CredoContextus* c)
{
    (vacuum)c;
    piscina_destruere(_piscina);
}

interior b32
_solum (
    Ludus* l,
      i64  semen,
      s32  profunditas,
      i32  athletarum)
{
    HarenaViaticum v;

    memset(&v, ZEPHYRUM, magnitudo(v));
    v.profunditas     = profunditas;
    v.athletarum      = athletarum;
    v.vita[ZEPHYRUM]  = l->pugnae.vita;
    v.vita[I]         = l->pugnae.vita;
    memset(l->voluntates, ZEPHYRUM, magnitudo(l->voluntates));
    si (!harena_descensus_ex_viatico(&l->d, &l->p, &l->mores, semen,
        &v))
    {
        redde FALSUM;
    }
    l->d.merces.peculium.res[PECULIUM_FAUCES] = IX;
    redde VERUM;
}

interior HarenaDescensusEventus
_gradus (
    Ludus* l)
{
    _ante = l->p;
    redde harena_descensus_gradi(&l->d, &l->p, &l->mores, l->voluntates,
        DIMIDIUM);
}

/* bulla uno gradu tenta. Redde: foramen est? */
interior b32
_petere (
    Ludus* l,
      i32  lusor)
{
    b32 negatum;

    l->d.fauces->petunt[lusor] = VERUM;
    (vacuum)_gradus(l);
    l->d.fauces->petunt[lusor] = FALSUM;
    si (harena_fauces_lusor(l->d.fauces) != lusor)
    {
        negatum = l->d.fauces->negatum;
        (vacuum)_gradus(l);         /* bulla soluta */
        l->d.fauces->negatum = negatum;
        redde FALSUM;
    }
    redde VERUM;
}

interior s32
_quaerere (
    constans Ludus* l,
     HypogeumMunus  munus)
{
    s32 k;

    per (k = ZEPHYRUM; k < l->d.hypogeum.solum.cubiculorum; k++)
    {
        si (l->d.hypogeum.solum.cubicula[k].munus == munus)
        {
            redde k;
        }
    }
    redde HARENA_HYPOGEUM_NULLUM;
}

interior i32
_mortes (
    constans Pugna* p)
{
    i32 summa = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < p->eventuum; k++)
    {
        summa += p->eventus[k].genus == PUGNA_EVENTUS_MORITUR ? I
            : ZEPHYRUM;
    }
    redde summa;
}

/* ad centrum: solum planum, in quo creatura una statuitur */
interior PugnaCreatura*
_creaturam_ponere (
         Ludus* l,
    PugnaGenus  genus,
           f32  scala,
           f32  x,
           f32  z)
{
    i32 k = pugna_creaturam_addere(&l->p, &l->pugnae, genus, scala, x,
        z);

    CREDO_NECESSE(k != PUGNA_NEMO);
    l->p.creaturae[k].y      = 0.0f;
    l->p.creaturae[k].motus  = PUGNA_QUIESCIT;
    l->p.creaturae[k].mora   = 9.0f;
    redde &l->p.creaturae[k];
}

/* cubiculum planum et vacuum: scala prima abest, ergo vestibulum */
interior b32
_campus (
    Ludus* l,
      f32* x,
      f32* z)
{
    i64 semen;
    i32 k;

    per (semen = I; semen < CC; semen++)
    {
        s32 c;

        si (!_solum(l, semen, (s32)II, I))
        {
            perge;
        }
        per (c = ZEPHYRUM; c < l->d.hypogeum.solum.cubiculorum; c++)
        {
            si (   l->d.hypogeum.solum.cubicula[c].munus
                    != HYPOGEUM_COMMUNE
                || l->d.hypogeum.solum.cubicula[c].forma
                    != HYPOGEUM_PLANA
                || l->d.hypogeum.solum.cubicula[c].dolia > ZEPHYRUM)
            {
                perge;
            }
            harena_hypogeum_medium(&l->d.hypogeum, c, x, z);
            si (!harena_fauces_licet(&l->d.hypogeum, *x, *z, 4.0f))
            {
                perge;
            }
            /* incolae absunt */
            l->d.hypogeum.incolae.numerus = ZEPHYRUM;
            per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
            {
                l->p.creaturae[k].adest = FALSUM;
            }
            l->p.athletae[ZEPHYRUM].x        = *x;
            l->p.athletae[ZEPHYRUM].y        = 0.0f;
            l->p.athletae[ZEPHYRUM].z        = *z;
            l->p.athletae[ZEPHYRUM].in_solo  = VERUM;
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* cadit, moritur per viam solitam, praeda in ora; foramen crescit */
interior vacuum
_sectio_devorat (
    CredoContextus* c)
{
             Ludus* l = &_ludus;
      HarenaFauces* f = l->d.fauces;
      PugnaAthleta* a = &l->p.athletae[ZEPHYRUM];
     PugnaCreatura* b;
               i32  id;
               i32  mortes = ZEPHYRUM;
               i32  partes = ZEPHYRUM;
               i32  k;
               i32  j;
               s32  vita;
               f32  x;
               f32  z;
               f32  imum    = 0.0f;
               f32  mors_x  = 0.0f;

    (vacuum)c;
    CREDO_GRADUS("sine copia nihil fit; cum copia celatur");
    CREDO_NECESSE(_campus(l, &x, &z));
    l->d.merces.peculium.res[PECULIUM_FAUCES] = ZEPHYRUM;
    CREDO_FALSUM(_petere(l, ZEPHYRUM));
    CREDO_VERUM(f->negatum);
    l->d.merces.peculium.res[PECULIUM_FAUCES]  = I;
    vita                                       = a->vita;
    CREDO_VERUM(_petere(l, ZEPHYRUM));
    CREDO_AEQUALIS_I32(f->usus[ZEPHYRUM], I);
    CREDO_VERUM(a->alienus);

    CREDO_GRADUS("limax magna cadit, moritur semel, non partitur");
    per (k = ZEPHYRUM; k < LX; k++)
    {
        (vacuum)_gradus(l);
    }
    CREDO_VERUM(f->fauces.radius > 0.85f && f->fauces.radius < 0.91f);
    b   = _creaturam_ponere(l, PUGNA_LIMAX, 1.0f, x + 0.5f, z);
    id  = b->id;
    per (k = ZEPHYRUM; k < CXX; k++)
    {
        (vacuum)_gradus(l);
        si (b->adest && b->id == id)
        {
            imum = b->y < imum ? b->y : imum;
        }
        per (j = ZEPHYRUM; j < l->p.eventuum; j++)
        {
            partes += l->p.eventus[j].genus == PUGNA_EVENTUS_PARTITUR
                ? I : ZEPHYRUM;
            si (l->p.eventus[j].genus == PUGNA_EVENTUS_MORITUR)
            {
                mortes++;
                mors_x = l->p.eventus[j].x - x;
                CREDO_VERUM(l->p.eventus[j].y > -0.01f
                    && l->p.eventus[j].y < 1.0f);
            }
        }
    }
    CREDO_AEQUALIS_I32(mortes, I);
    CREDO_AEQUALIS_I32(partes, ZEPHYRUM);
    CREDO_VERUM(imum < -4.0f);
    CREDO_VERUM(mors_x > 0.85f && mors_x < 1.4f);
    CREDO_AEQUALIS_I32(f->devorati, I);
    CREDO_VERUM(f->fauces.radius > 0.95f);

    CREDO_GRADUS("ingens numquam cadit");
    b          = _creaturam_ponere(l, PUGNA_LIMAX, 1.0f, x, z);
    b->aliena  = VERUM;
    per (k = ZEPHYRUM; k < XXX; k++)
    {
        (vacuum)_gradus(l);
        CREDO_VERUM(b->adest && b->y > -0.01f);
    }
    b->adest = FALSUM;

    CREDO_GRADUS("post tempus lusor emergit, integer, in solo stat");
    per (k = ZEPHYRUM; k < GRADUS_USUS; k++)
    {
        (vacuum)_gradus(l);
    }
    CREDO_AEQUALIS_I32(harena_fauces_lusor(f), HARENA_FAUCES_NEMO);
    CREDO_FALSUM(a->alienus);
    CREDO_VERUM(a->in_solo && a->y > -0.01f && a->y < 0.01f);
    CREDO_AEQUALIS_S32(a->vita, vita);
}

/* dolium cadit sine vi; iter liberum fit */
interior vacuum
_sectio_dolium (
    CredoContextus* c)
{
             Ludus* l = &_ludus;
      HarenaFauces* f = l->d.fauces;
    HarenaHypogeum* h = &l->d.hypogeum;
               i64  semen;
               i32  viderunt  = ZEPHYRUM;
               i32  lapsus    = ZEPHYRUM;
               i32  k;
               i32  j;

    (vacuum)c;
    CREDO_GRADUS("dolium cadit, non explodit, capsa abest");
    per (semen = I; semen < XL; semen++)
    {
        CREDO_NECESSE(_solum(l, semen, (s32)II, I));
        per (j = ZEPHYRUM; j < h->doliorum; j++)
        {
            HarenaDolium* d = &h->dolia[j];

            si (   !harena_fauces_licet(h, d->x + 1.5f, d->z, 0.9f)
                || !harena_fauces_licet(h, d->x, d->z, 0.9f))
            {
                perge;
            }
            l->p.athletae[ZEPHYRUM].x        = d->x + 1.5f;
            l->p.athletae[ZEPHYRUM].y        = 0.0f;
            l->p.athletae[ZEPHYRUM].z        = d->z;
            l->p.athletae[ZEPHYRUM].in_solo  = VERUM;
            si (!_petere(l, ZEPHYRUM))
            {
                perge;
            }
            viderunt++;
            si (j % II)
            {
                d->status  = HARENA_DOLIUM_ARDET;
                d->mora    = XL;
            }
            l->voluntates[ZEPHYRUM].x = -0.5f;
            per (k = ZEPHYRUM; k < CC && d->status
                != HARENA_DOLIUM_ABEST; k++)
            {
                (vacuum)_gradus(l);
                si (d->x > f->fauces.x)
                {
                    l->voluntates[ZEPHYRUM].x = 0.0f;
                }
                CREDO_VERUM(h->capsae[d->capsa].maximum[COLLISIO_Y]
                    < -10.0f || d->status != HARENA_DOLIUM_CADIT);
            }
            lapsus += f->devorati ? I : ZEPHYRUM;
            CREDO_VERUM(d->status == HARENA_DOLIUM_ABEST);
            harena_fauces_finire(f, &l->fauces, h, &l->p, &l->pugnae);
            frange;
        }
    }
    imprimere("dolia: temptata %u, devorata %u\n", viderunt, lapsus);
    CREDO_VERUM(viderunt > X);
    CREDO_VERUM(lapsus * IV >= viderunt * III);
}

/* in quoque solo temere agitur: numquam in muro, hiatu, sacello */
interior vacuum
_sectio_loca (
    CredoContextus* c)
{
               Ludus* l = &_ludus;
        HarenaFauces* f = l->d.fauces;
      HarenaHypogeum* h = &l->d.hypogeum;
        PugnaAthleta* a = &l->p.athletae[ZEPHYRUM];
                Sors  sors;
                 i32  aperta    = ZEPHYRUM;
                 i32  sacella   = ZEPHYRUM;
                 i32  mortes    = ZEPHYRUM;
                 i32  devorati  = ZEPHYRUM;
                 i32  male      = ZEPHYRUM;
                 i32  laesi     = ZEPHYRUM;
                 i32  inclusi   = ZEPHYRUM;
                 i32  negata    = ZEPHYRUM;
                 i32  vetita    = ZEPHYRUM;
                 f32  maximus   = 0.0f;
                 i64  semen;

    (vacuum)c;
    sors_seminare(&sors, VII, I);
    per (semen = I; semen <= SOLA; semen++)
    {
        s32 cubiculum;

        CREDO_NECESSE(_solum(l, semen, (s32)(semen % PROFUNDA) + I, I));
        per (cubiculum = ZEPHYRUM; cubiculum < h->solum.cubiculorum;
            cubiculum++)
        {
            HypogeumMunus munus = h->solum.cubicula[cubiculum].munus;
                      b32 sacrum = munus == HYPOGEUM_SACELLUM
                          || munus == HYPOGEUM_CASTRA;
                      s32 vita;
                      i32 k;
                      i32 finis  = ZEPHYRUM;

            harena_hypogeum_in_cubiculo(h, &l->p, cubiculum);
            l->p.exitus = PUGNA_PUGNATUR;
            (vacuum)_gradus(l);
            /* locus temere in cubiculo */
            harena_hypogeum_medium(h, cubiculum, &a->x, &a->z);
            a->x               += sors_f32(&sors) * 10.0f - 5.0f;
            a->z               += sors_f32(&sors) * 10.0f - 5.0f;
            a->y               = 0.0f;
            a->in_solo         = VERUM;
            a->vita            = l->pugnae.vita;
            a->actus           = PUGNA_LIBER;
            vita               = a->vita;
            f->usus[ZEPHYRUM]  = ZEPHYRUM;
            si (!_petere(l, ZEPHYRUM))
            {
                negata++;
                CREDO_AEQUALIS_I32(f->usus[ZEPHYRUM], ZEPHYRUM);
                perge;
            }
            sacella  += sacrum ? I : ZEPHYRUM;
            aperta++;
            per (k = ZEPHYRUM; k < GRADUS_USUS && !finis; k++)
            {
                s32 hic;

                si (k % XLV == ZEPHYRUM)
                {
                    l->voluntates[ZEPHYRUM].x = sors_f32(&sors) * 2.0f
                        - 1.0f;
                    l->voluntates[ZEPHYRUM].z = sors_f32(&sors) * 2.0f
                        - 1.0f;
                }
                si (_gradus(l) != HARENA_DESCENSUS_PERGIT)
                {
                    frange;
                }
                mortes  += _mortes(&l->p);
                finis   = harena_fauces_lusor(f) == HARENA_FAUCES_NEMO;
                si (finis)
                {
                    frange;
                }
                male += harena_fauces_licet(h, f->fauces.x, f->fauces.z,
                    f->fauces.radius) ? ZEPHYRUM : I;
                hic = harena_hypogeum_cubiculum(h, f->fauces.x,
                    f->fauces.z, 0.0f);
                vetita += hic != HARENA_HYPOGEUM_NULLUM
                    && (h->solum.cubicula[hic].munus
                        == HYPOGEUM_SACELLUM
                    || h->solum.cubicula[hic].munus
                        == HYPOGEUM_CASTRA) ? I : ZEPHYRUM;
                maximus = f->fauces.radius > maximus
                    ? f->fauces.radius : maximus;
            }
            CREDO_VERUM(finis != ZEPHYRUM);
            devorati  += f->devorati;
            laesi     += a->vita < vita ? I : ZEPHYRUM;
            /* emersus: in solo consistit, nusquam haeret (sine
             * hostibus: limax irruens eum quolibet pellit) */
            memset(l->voluntates, ZEPHYRUM, magnitudo(l->voluntates));
            per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
            {
                l->p.creaturae[k].adest = FALSUM;
            }
            per (k = ZEPHYRUM; k < XL; k++)
            {
                (vacuum)_gradus(l);
            }
            inclusi += a->y < -0.01f || !harena_fauces_licet(h, a->x,
                a->z, 0.25f) ? I : ZEPHYRUM;
        }
    }
    imprimere("loca: aperta %u, negata %u, devorata %u, mortes %u,"
        " radius maximus %.2f\n", aperta, negata, devorati, mortes,
        (f64)maximus);
    CREDO_VERUM(aperta > CC);
    CREDO_AEQUALIS_I32(sacella, ZEPHYRUM);
    CREDO_AEQUALIS_I32(vetita, ZEPHYRUM);
    CREDO_AEQUALIS_I32(male, ZEPHYRUM);
    CREDO_AEQUALIS_I32(laesi, ZEPHYRUM);
    CREDO_AEQUALIS_I32(inclusi, ZEPHYRUM);
    CREDO_VERUM(devorati > XL && mortes > XX);
    CREDO_VERUM(maximus > 1.35f && maximus <= 2.2f);
}

/* ab ostio in sacellum ducitur: sistitur; ara et arca manent */
interior vacuum
_sectio_sacellum (
    CredoContextus* c)
{
             Ludus* l         = &_ludus;
      HarenaFauces* f         = l->d.fauces;
    HarenaHypogeum* h         = &l->d.hypogeum;
      PugnaAthleta* a         = &l->p.athletae[ZEPHYRUM];
               i32  temptata  = ZEPHYRUM;
               i32  intus     = ZEPHYRUM;
               i64  semen;

    (vacuum)c;
    per (semen = I; semen <= SOLA; semen++)
    {
        CollisioCapsa capsae[HARENA_HYPOGEUM_CAPSAE];
                  s32 sacellum;
                  s32 j;
                  f32 x;
                  f32 z;
                  i32 k;

        CREDO_NECESSE(_solum(l, semen, (s32)(semen % PROFUNDA) + I, I));
        sacellum = _quaerere(l, HYPOGEUM_SACELLUM);
        si (sacellum == HARENA_HYPOGEUM_NULLUM)
        {
            perge;
        }
        harena_hypogeum_medium(h, sacellum, &x, &z);
        per (j = ZEPHYRUM; j < h->solum.cubiculorum; j++)
        {
            f32 q_x;
            f32 q_z;

            si (!harena_hypogeum_iuncta(h, sacellum, j))
            {
                perge;
            }
            harena_hypogeum_medium(h, j, &q_x, &q_z);
            /* ante ostium, extra murum */
            a->x        = q_x + (x - q_x) * 0.3f;
            a->z        = q_z + (z - q_z) * 0.3f;
            a->y        = 0.0f;
            a->in_solo  = VERUM;
            memcpy(capsae, h->capsae, magnitudo(capsae));
            si (!_petere(l, ZEPHYRUM))
            {
                perge;
            }
            temptata++;
            per (k = ZEPHYRUM; k < CCC; k++)
            {
                l->voluntates[ZEPHYRUM].x = (x - f->fauces.x) * 0.2f;
                l->voluntates[ZEPHYRUM].z = (z - f->fauces.z) * 0.2f;
                (vacuum)_gradus(l);
                intus += harena_hypogeum_cubiculum(h, f->fauces.x,
                    f->fauces.z, 0.0f) == sacellum ? I : ZEPHYRUM;
            }
            per (k = ZEPHYRUM; k < h->capsarum; k++)
            {
                i32 q;
                b32 dolium = FALSUM;

                per (q = ZEPHYRUM; q < h->doliorum; q++)
                {
                    dolium = dolium || h->dolia[q].capsa == k;
                }
                CREDO_VERUM(dolium || memcmp(&capsae[k], &h->capsae[k],
                    magnitudo(capsae[k])) == ZEPHYRUM);
            }
            harena_fauces_finire(f, &l->fauces, h, &l->p, &l->pugnae);
            memset(l->voluntates, ZEPHYRUM, magnitudo(l->voluntates));
            frange;
        }
    }
    imprimere("sacella: temptata %u\n", temptata);
    CREDO_VERUM(temptata > V);
    CREDO_AEQUALIS_I32(intus, ZEPHYRUM);
}

/* unum in mundo; alter super foramen ambulat; celatus stare censetur */
interior vacuum
_sectio_duo (
    CredoContextus* c)
{
             Ludus* l = &_ludus;
      HarenaFauces* f = l->d.fauces;
      PugnaAthleta* b = &l->p.athletae[I];
               i32  k;
               i32  lapsus = ZEPHYRUM;
               f32  x;
               f32  z;

    (vacuum)c;
    CREDO_GRADUS("alteri negatur dum primus foramen est");
    CREDO_NECESSE(_campus(l, &x, &z));
    harena_descensus_socium_ponere(&l->d, &l->p, &l->mores, VERUM);
    CREDO_NECESSE(l->p.athletarum == II);
    CREDO_VERUM(_petere(l, ZEPHYRUM));
    CREDO_AEQUALIS_I32(f->usus[ZEPHYRUM], I);
    CREDO_FALSUM(_petere(l, I));
    CREDO_VERUM(f->negatum);
    CREDO_AEQUALIS_I32(f->usus[I], ZEPHYRUM);

    CREDO_GRADUS("alter super foramen tuto transit");
    per (k = ZEPHYRUM; k < LX; k++)
    {
        (vacuum)_gradus(l);
    }
    b->x                = f->fauces.x - 2.0f;
    b->z                = f->fauces.z;
    l->voluntates[I].x  = 1.0f;
    per (k = ZEPHYRUM; k < XLV; k++)
    {
        (vacuum)_gradus(l);
        lapsus += b->y < -0.01f ? I : ZEPHYRUM;
    }
    CREDO_AEQUALIS_I32(lapsus, ZEPHYRUM);
    CREDO_VERUM(b->x > f->fauces.x + 0.5f);

    CREDO_GRADUS("alter cadens ludum non perdit");
    l->voluntates[I].x  = 0.0f;
    b->x                = f->fauces.x + 5.0f;
    b->tutum            = 0.0f;
    (vacuum)pugna_athletam_ferire(&l->p, &l->pugnae, I, 99, 1.0f, 0.0f);
    CREDO_VERUM(b->actus == PUGNA_IACET);
    per (k = ZEPHYRUM; k < X; k++)
    {
        (vacuum)_gradus(l);
    }
    CREDO_VERUM(l->p.exitus == PUGNA_PUGNATUR);

    CREDO_GRADUS("post finem secundus potest; discedens finit");
    harena_fauces_finire(f, &l->fauces, &l->d.hypogeum, &l->p,
        &l->pugnae);
    pugna_athletam_erigere(&l->p, &l->pugnae, I, 1.0f);
    b->x        = x + 2.0f;
    b->y        = 0.0f;
    b->z        = z;
    b->in_solo  = VERUM;
    CREDO_VERUM(_petere(l, I));
    harena_descensus_socium_ponere(&l->d, &l->p, &l->mores, FALSUM);
    (vacuum)_gradus(l);
    CREDO_AEQUALIS_I32(harena_fauces_lusor(f), HARENA_FAUCES_NEMO);
    CREDO_FALSUM(l->p.athletae[ZEPHYRUM].alienus);
}

/* alter ad scalam: foramen ante finitur, solum novum integrum */
interior vacuum
_sectio_scalae (
    CredoContextus* c)
{
             Ludus* l = &_ludus;
      HarenaFauces* f = l->d.fauces;
               i32  k;
               f32  x;
               f32  z;

    (vacuum)c;
    CREDO_NECESSE(_campus(l, &x, &z));
    CREDO_VERUM(_petere(l, ZEPHYRUM));
    (vacuum)_creaturam_ponere(l, PUGNA_LIMAX, 1.0f, x + 0.3f, z);
    per (k = ZEPHYRUM; k < XX; k++)
    {
        (vacuum)_gradus(l);
    }
    l->d.hypogeum.transitus = HARENA_HYPOGEUM_TRANSITUS;
    (vacuum)_gradus(l);
    CREDO_AEQUALIS_I32(harena_fauces_lusor(f), HARENA_FAUCES_NEMO);
    CREDO_FALSUM(l->p.athletae[ZEPHYRUM].alienus);
    per (k = ZEPHYRUM; k < L; k++)
    {
        (vacuum)_gradus(l);
    }
    CREDO_AEQUALIS_S32(l->d.hypogeum.solum.profunditas, (s32)III);
    CREDO_FALSUM(l->p.athletae[ZEPHYRUM].alienus);
    /* solum novum: usus iterum omnes */
    CREDO_AEQUALIS_I32(f->usus[ZEPHYRUM], ZEPHYRUM);
}


/* foramen apertum in solo @profunditas, scala, deinde solum proprium
 * @locus; ibi bulla premitur si @petit. Redde: signatura finis */
interior i32
_in_proprium (
                    Ludus* l,
     HarenaDescensusLocus  locus,
                      s32  profunditas,
                      b32  petit)
{
         HarenaMores  visus  = harena_mores_ordinarii();
        HarenaFauces* f      = l->d.fauces;
                 i64  semen;
    HarenaDescensusMores proprii;
                 i32  k;
                 b32  patet = FALSUM;
    sprintf(_vestigium, "locus %u ex solo %d", (i32)locus, profunditas);
    proprii             = l->mores;
    proprii.saltus_per  = visus.saltus_per;
    proprii.carrus_per  = visus.carrus_per;
    proprii.vorago_per  = visus.vorago_per;
    proprii.bellum_per  = visus.bellum_per;
    CREDO_GRADUS(_vestigium);
    per (semen = I; semen < CD && !patet; semen++)
    {
        s32 c;

        si (harena_descensus_locus(&proprii, semen, I,
            profunditas + (s32)I) != locus)
        {
            perge;
        }
        CREDO_NECESSE(_solum(l, semen, profunditas, I));
        per (c = ZEPHYRUM; c < l->d.hypogeum.solum.cubiculorum
            && !patet; c++)
        {
            PugnaAthleta* a = &l->p.athletae[ZEPHYRUM];

            harena_hypogeum_medium(&l->d.hypogeum, c, &a->x, &a->z);
            a->y        = 0.0f;
            a->in_solo  = VERUM;
            patet = harena_fauces_licet(&l->d.hypogeum, a->x, a->z,
                2.0f) && _petere(l, ZEPHYRUM);
        }
    }
    CREDO_NECESSE(patet);
    per (k = ZEPHYRUM; k < XX; k++)
    {
        (vacuum)_gradus(l);
    }
    CREDO_AEQUALIS_I32(harena_fauces_lusor(f), ZEPHYRUM);
    l->mores.saltus_per = visus.saltus_per;
    l->mores.carrus_per = visus.carrus_per;
    l->mores.vorago_per = visus.vorago_per;
    l->mores.bellum_per = visus.bellum_per;
    l->d.hypogeum.transitus = HARENA_HYPOGEUM_TRANSITUS;
    (vacuum)_gradus(l);
    CREDO_AEQUALIS_I32(harena_fauces_lusor(f), HARENA_FAUCES_NEMO);
    per (k = ZEPHYRUM; k < L
        && !harena_descensus_extra_hypogeum(&l->d); k++)
    {
        (vacuum)_gradus(l);
    }
    CREDO_NECESSE(harena_descensus_extra_hypogeum(&l->d));
    CREDO_AEQUALIS_I32(f->usus[ZEPHYRUM], ZEPHYRUM);
    CREDO_VERUM(l->d.in_voragine
        || !l->p.athletae[ZEPHYRUM].alienus);
    si (l->d.in_bello)
    {
        /* iuxta signum, deinde iuxta turrem primam */
        l->p.athletae[ZEPHYRUM].x = l->d.bellum->signum.x + 0.8f;
        l->p.athletae[ZEPHYRUM].z = l->d.bellum->signum.z;
    }
    per (k = ZEPHYRUM; k < IV; k++)
    {
        si (k == II && l->d.in_bello)
        {
            CREDO_NECESSE(l->d.bellum->turres.numerus > ZEPHYRUM);
            l->p.athletae[ZEPHYRUM].x
                = l->d.bellum->turres.singulae[ZEPHYRUM].x + 0.8f;
            l->p.athletae[ZEPHYRUM].z
                = l->d.bellum->turres.singulae[ZEPHYRUM].z;
        }
        f->petunt[ZEPHYRUM] = petit && k % II == ZEPHYRUM;
        (vacuum)_gradus(l);
        CREDO_VERUM(f->negatum == f->petunt[ZEPHYRUM]);
        CREDO_AEQUALIS_I32(harena_fauces_lusor(f), HARENA_FAUCES_NEMO);
        CREDO_AEQUALIS_I32(f->usus[ZEPHYRUM], ZEPHYRUM);
    }
    f->petunt[ZEPHYRUM]  = FALSUM;
    k                    = pugna_signatura(&l->p);
    si (l->d.in_bello)
    {
        k += harena_bellum_signatura(l->d.bellum);
    }
    /* infra: solum solitum, ubi foramen iterum licet */
    l->p.exitus             = PUGNA_PUGNATUR;
    l->d.carrus->finis      = CD;
    l->d.saltus->finis      = CD;
    l->d.vorago->descendit  = CD;
    l->d.bellum->finis      = CD;
    l->mores.saltus_per     = ZEPHYRUM;
    l->mores.carrus_per     = ZEPHYRUM;
    l->mores.vorago_per     = ZEPHYRUM;
    l->mores.bellum_per     = ZEPHYRUM;
    (vacuum)_gradus(l);
    CREDO_FALSUM(harena_descensus_extra_hypogeum(&l->d));
    CREDO_AEQUALIS_I32(harena_fauces_residui(f, (s32)IX, ZEPHYRUM), IX);
    redde k;
}

/* petitio in locis propriis nihil mutat praeter sonum recusationis */
interior vacuum
_sectio_propria (
    CredoContextus* c)
{
    hic_manens constans HarenaDescensusLocus LOCI[IV] = {
        HARENA_DESCENSUS_SALTUS, HARENA_DESCENSUS_CARRUS,
        HARENA_DESCENSUS_VORAGO, HARENA_DESCENSUS_BELLUM
    };
    hic_manens constans s32 SOLA_ANTE[IV] = { 1, 4, 3, 6 };
                        i32 k;

    (vacuum)c;
    per (k = ZEPHYRUM; k < IV; k++)
    {
        i32 sine = _in_proprium(&_ludus, LOCI[k], SOLA_ANTE[k], FALSUM);

        CREDO_AEQUALIS_I32(_in_proprium(&_ludus, LOCI[k], SOLA_ANTE[k],
            VERUM), sine);
    }
}

interior i32
_cursus (
       Ludus* l,
         i32* signaturae,
         i32  numerus,
         i32* usus)
{
    i32 k;

    *usus = ZEPHYRUM;
    CREDO_NECESSE(_solum(l, XI, (s32)II, II));
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        i32 j;
        b32 prior = harena_fauces_lusor(l->d.fauces)
            != HARENA_FAUCES_NEMO;

        per (j = ZEPHYRUM; j < II; j++)
        {
            l->voluntates[j] = harena_descensus_automaton(&l->d, &l->p,
                j);
            l->d.fauces->petunt[j] = k % CCC == j * C + XX;
        }
        (vacuum)_gradus(l);
        *usus += !prior && harena_fauces_lusor(l->d.fauces)
            != HARENA_FAUCES_NEMO ? I : ZEPHYRUM;
        signaturae[k] = pugna_signatura(&l->p)
            ^ corpora_digestum(l->d.fauces->mundus);
    }
    redde signaturae[numerus - I];
}

/* mundi historia corporum reposita sigillum mutat: ludus novus */
interior vacuum
_sectio_iteratio (
    CredoContextus* c)
{
    i32  numerus  = 5000u;
    i32* a        = (i32*)piscina_allocare(_piscina, numerus
        * magnitudo(i32));
    i32 usus;
    i32 usus_ii;
    i32 finis;

    CREDO_NECESSE(a != NIHIL);
    finis = _cursus(&_ludus, a, numerus, &usus);
    _purgare(c);
    _parare(c);
    a = (i32*)piscina_allocare(_piscina, numerus * magnitudo(i32));
    CREDO_NECESSE(a != NIHIL);
    CREDO_AEQUALIS_I32(_cursus(&_ludus, a, numerus, &usus_ii), finis);
    CREDO_AEQUALIS_I32(usus, usus_ii);
    CREDO_VERUM(usus > III);
    imprimere("fauces: usus %u, signatura %08x\n", usus, finis);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "devorat", _sectio_devorat, _parare, _purgare, NIHIL, NIHIL },
    { "dolium", _sectio_dolium, _parare, _purgare, NIHIL, NIHIL },
    { "loca", _sectio_loca, _parare, _purgare, NIHIL, NIHIL },
    { "sacellum", _sectio_sacellum, _parare, _purgare, NIHIL, NIHIL },
    { "duo", _sectio_duo, _parare, _purgare, NIHIL, NIHIL },
    { "scalae", _sectio_scalae, _parare, _purgare, NIHIL, NIHIL },
    { "propria", _sectio_propria, _parare, _purgare, NIHIL, NIHIL },
    { "iteratio", _sectio_iteratio, _parare, _purgare, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

integer
principale (vacuum)
{
    redde credo_suitam_currere("harena_fauces", SECTIONES);
}
