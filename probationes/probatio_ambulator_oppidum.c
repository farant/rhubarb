/* probatio_ambulator_oppidum.c - oppidum accessu paratur, discessu
 * redditur; idem fit quotcumque operarii sint */

#include "latina.h"
#include "ambulator_oppidum.h"
#include "credo.h"
#include "opifices.h"
#include "oppidum.h"
#include "oppidum_locus.h"
#include "oppidum_munia.h"
#include "oppidum_rete.h"
#include "piscina.h"
#include "terrenum.h"
#include <stdio.h>
#include <string.h>

nomen structura {
     OppidumLocus  locus;
    TerrenumRegio  regio;
     OppidumMunia* munia;
              i32  dimissae;
              i32  parandae;
} Mundus;

interior vacuum
_dimissa (
             vacuum* ctx,
    constans Statua* statua)
{
    si (statua)
    {
        ((Mundus*)ctx)->dimissae++;
    }
}

/* praeparatio ficta: post tot vocatus omnia parata sunt */
interior b32
_lente_parare (
                             vacuum* ctx,
    constans AmbulatorOppidumPartes* partes)
{
    Mundus* m = (Mundus*)ctx;

    si (partes && partes->numerus > ZEPHYRUM && m->parandae > ZEPHYRUM)
    {
        m->parandae--;
        redde FALSUM;
    }
    redde partes != NIHIL;
}

interior b32
_mundum_parare (
     Piscina* piscina,
      Mundus* m)
{
    OppidumPraecepta p = oppidum_praecepta_ordinaria();

    memset(m, ZEPHYRUM, magnitudo(*m));
    p.semen   = I;
    m->regio  = terrenum_regio(VII, TERRENUM_PLAGA_PINETUM);
    si (!oppidum_locum_ponere(piscina, &p, I, IV, &m->regio, &m->locus))
    {
        redde FALSUM;
    }
    m->munia = oppidum_munia_struere(piscina, m->locus.oppidum,
        oppidum_rete_nudum_struere(piscina, m->locus.oppidum),
        oppidum_munia_formae());
    si (m->munia)
    {
        oppidum_munia_occupare(m->locus.oppidum, m->munia);
    }
    redde m->munia != NIHIL;
}

interior vacuum
_sectio_argumenta (
    CredoContextus* c)
{
    AmbulatorOppidum  a;
        StatuaLocata  l;
     constans Statua* g = NIHIL;

    CREDO_FALSUM(ambulator_oppidum_initiare(&a, c->piscina, NIHIL,
        NIHIL, NIHIL, NIHIL, NIHIL));
    CREDO_FALSUM(ambulator_oppidum_adest(&a));
    CREDO_FALSUM(ambulator_oppidum_curare(&a, NIHIL, 0.0f, 0.0f));
    CREDO_AEQUALIS_I32(ambulator_oppidum_opera(&a, &l, &g, I),
        ZEPHYRUM);
    CREDO_VERUM(ambulator_oppidum_puteus(&a) == NIHIL);
    ambulator_oppidum_purgare(&a);
    ambulator_oppidum_finire(&a, NIHIL);
}

interior vacuum
_sectio_accessus (
    CredoContextus* c)
{
              Mundus* m = (Mundus*)piscina_allocare(c->piscina,
                  magnitudo(Mundus));
    AmbulatorOppidum* a = (AmbulatorOppidum*)piscina_allocare(
        c->piscina, magnitudo(AmbulatorOppidum));
            Opifices* o;
        StatuaLocata  l[AMBULATOR_OPPIDUM_PARTES];
     constans Statua* g[AMBULATOR_OPPIDUM_PARTES];
     constans Statua* prima;
     constans vacuum* pixela;
                 f32  procul;
                 f32  medium;
                 i32  n;
                 i32  k;

    CREDO_NECESSE(m && a && _mundum_parare(c->piscina, m));
    CREDO_NECESSE_NON_NIHIL(o = opifices_creare(I, c->piscina));
    CREDO_NECESSE(ambulator_oppidum_initiare(a, c->piscina, &m->locus,
        m->munia, NIHIL, _dimissa, m));
    CREDO_VERUM(a->radius > 60.0f && a->radius < 220.0f);

    CREDO_GRADUS("procul: statua una, simplex, non calcatur");
    procul = a->x + a->radius + AMBULATOR_OPPIDUM_ABEST + 10.0f;
    medium = a->x + a->radius + AMBULATOR_OPPIDUM_INCIPIT - 10.0f;
    CREDO_FALSUM(ambulator_oppidum_curare(a, o, procul, a->z));
    CREDO_FALSUM(a->tessera != ZEPHYRUM);
    CREDO_AEQUALIS_I32(ambulator_oppidum_opera(a, l, g,
        AMBULATOR_OPPIDUM_PARTES), I);
    CREDO_VERUM(g[ZEPHYRUM] == NIHIL);
    CREDO_VERUM(l[ZEPHYRUM].statua->indicum / III < 8000);
    CREDO_VERUM(l[ZEPHYRUM].statua->indicum / III > D);

    CREDO_GRADUS("in medio opus mittitur neque exspectatur");
    CREDO_FALSUM(ambulator_oppidum_curare(a, o, medium, a->z)
        && a->accessus == ZEPHYRUM);
    CREDO_VERUM(a->tessera != ZEPHYRUM || a->partes != NIHIL);

    CREDO_GRADUS("prope adesse debet: exspectatur");
    (vacuum)ambulator_oppidum_curare(a, o, a->x + a->radius
        + AMBULATOR_OPPIDUM_PARATUM - 10.0f, a->z);
    CREDO_NECESSE(ambulator_oppidum_adest(a));
    CREDO_AEQUALIS_I32(a->accessus, I);
    n = ambulator_oppidum_opera(a, l, g, AMBULATOR_OPPIDUM_PARTES);
    CREDO_VERUM(n > V);
    per (k = ZEPHYRUM; k < n; k++)
    {
        CREDO_VERUM(!l[k].statua || (l[k].matrices && l[k].sphaerae));
    }
    CREDO_NON_NIHIL(ambulator_oppidum_puteus(a));
    pixela  = a->materia->opus.color.pixela;
    prima   = l[ZEPHYRUM].statua;
    CREDO_NON_NIHIL(pixela);

    CREDO_GRADUS("inter fines nihil mutatur");
    CREDO_FALSUM(ambulator_oppidum_curare(a, o, a->x + a->radius
        + AMBULATOR_OPPIDUM_ABEST - 10.0f, a->z));
    CREDO_VERUM(ambulator_oppidum_adest(a));

    CREDO_GRADUS("discessus: longinquum statim, partes manent donec "
        "purgentur; redux eas sine opere recipit");
    CREDO_VERUM(ambulator_oppidum_curare(a, o, procul, a->z));
    CREDO_FALSUM(ambulator_oppidum_adest(a));
    CREDO_NON_NIHIL(a->partes);
    CREDO_AEQUALIS_I32(ambulator_oppidum_opera(a, l, g,
        AMBULATOR_OPPIDUM_PARTES), I);
    CREDO_VERUM(ambulator_oppidum_curare(a, o, a->x, a->z));
    (vacuum)ambulator_oppidum_opera(a, l, g, AMBULATOR_OPPIDUM_PARTES);
    CREDO_VERUM(l[ZEPHYRUM].statua == prima);
    CREDO_AEQUALIS_I32(a->accessus, I);
    ambulator_oppidum_purgare(a);
    CREDO_VERUM(ambulator_oppidum_adest(a));

    CREDO_GRADUS("purgatio omnes statuas dimittit et memoriam reddit");
    CREDO_VERUM(ambulator_oppidum_curare(a, o, procul, a->z));
    CREDO_AEQUALIS_I32(m->dimissae, ZEPHYRUM);
    ambulator_oppidum_purgare(a);
    CREDO_VERUM(m->dimissae > n);
    CREDO_VERUM(a->partes == NIHIL && a->piscina == NIHIL);

    CREDO_GRADUS("accessus alter texturas easdem habet");
    CREDO_VERUM(ambulator_oppidum_curare(a, o, a->x, a->z));
    CREDO_AEQUALIS_I32(a->accessus, II);
    CREDO_VERUM(a->materia->opus.color.pixela == pixela);

    CREDO_GRADUS("longe partes paulatim parantur: interim longinquum");
    CREDO_VERUM(ambulator_oppidum_curare(a, o, procul, a->z));
    ambulator_oppidum_purgare(a);
    a->praeparatio  = _lente_parare;
    m->parandae     = III;
    per (k = ZEPHYRUM; !a->partes && !a->defecit; k++)
    {
        (vacuum)ambulator_oppidum_curare(a, o, medium, a->z);
        si (a->tessera)
        {
            (vacuum)opifices_exspectare(o, a->tessera, ZEPHYRUM);
        }
    }
    dum (m->parandae > ZEPHYRUM)
    {
        CREDO_FALSUM(ambulator_oppidum_adest(a));
        CREDO_AEQUALIS_I32(ambulator_oppidum_opera(a, l, g,
            AMBULATOR_OPPIDUM_PARTES), I);
        CREDO_FALSUM(ambulator_oppidum_curare(a, o, medium, a->z));
    }
    CREDO_VERUM(ambulator_oppidum_curare(a, o, medium, a->z));
    CREDO_VERUM(ambulator_oppidum_adest(a));

    CREDO_GRADUS("qui prope venit paratione non exspectata intrat");
    CREDO_VERUM(ambulator_oppidum_curare(a, o, procul, a->z));
    ambulator_oppidum_purgare(a);
    CREDO_FALSUM(ambulator_oppidum_adest(a));
    m->parandae = M;
    CREDO_VERUM(ambulator_oppidum_curare(a, o, a->x, a->z));
    CREDO_VERUM(ambulator_oppidum_adest(a));
    ambulator_oppidum_finire(a, o);
    opifices_destruere(o);
}

interior vacuum
_sectio_purum (
    CredoContextus* c)
{
              Mundus* m = (Mundus*)piscina_allocare(c->piscina,
                  magnitudo(Mundus));
    AmbulatorOppidum* a = (AmbulatorOppidum*)piscina_allocare(
        c->piscina, II * magnitudo(AmbulatorOppidum));
            Opifices* o[II];
        StatuaLocata  l[II][AMBULATOR_OPPIDUM_PARTES];
     constans Statua* g[II][AMBULATOR_OPPIDUM_PARTES];
                 i32  n[II];
                 i32  k;

    CREDO_NECESSE(m && a && _mundum_parare(c->piscina, m));
    CREDO_GRADUS("sine operariis et cum duobus statuae eaedem");
    per (k = ZEPHYRUM; k < II; k++)
    {
        CREDO_NECESSE_NON_NIHIL(o[k] = opifices_creare((s32)k * II,
            c->piscina));
        CREDO_NECESSE(ambulator_oppidum_initiare(&a[k], c->piscina,
            &m->locus, m->munia, NIHIL, NIHIL, NIHIL));
        CREDO_NECESSE(ambulator_oppidum_curare(&a[k],
            k == ZEPHYRUM ? NIHIL : o[k], a[k].x,
            a[k].z));
        n[k] = ambulator_oppidum_opera(&a[k], l[k], g[k],
            AMBULATOR_OPPIDUM_PARTES);
    }
    CREDO_NECESSE(n[ZEPHYRUM] == n[I]);
    per (k = ZEPHYRUM; k < n[ZEPHYRUM]; k++)
    {
        constans Statua* p = l[ZEPHYRUM][k].statua;
        constans Statua* q = l[I][k].statua;

        CREDO_NECESSE((p == NIHIL) == (q == NIHIL));
        si (!p)
        {
            perge;
        }
        CREDO_NECESSE(p->indicum == q->indicum
            && p->verticum == q->verticum);
        si (memcmp(p->positiones, q->positiones, p->verticum * III
            * magnitudo(f32)) != ZEPHYRUM)
        {
            i32 j = ZEPHYRUM;

            dum (memcmp(&p->positiones[j], &q->positiones[j],
                magnitudo(f32)) == ZEPHYRUM)
            {
                j++;
            }
            imprimere("pars %u ex %u, vertices %u: %u: %.4f %.4f\n",
                (insignatus integer)k,
                (insignatus integer)n[ZEPHYRUM],
                (insignatus integer)p->verticum, (insignatus integer)j,
                (duplex)p->positiones[j], (duplex)q->positiones[j]);
        }
        CREDO_AEQUALIS_S32((s32)memcmp(p->positiones, q->positiones,
            p->verticum * III * magnitudo(f32)), ZEPHYRUM);
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        ambulator_oppidum_finire(&a[k], o[k]);
        opifices_destruere(o[k]);
    }
}

/* color longinquus medius imaginum esse debet: aliter oppidum colorem
 * mutat cum partes adveniunt */
interior vacuum
_medium (
    constans Imago* im,
               f64* m)
{
    i32 k;
    i32 q;

    m[ZEPHYRUM] = m[I] = m[II] = 0.0;
    per (k = ZEPHYRUM; k < im->latitudo * im->altitudo; k++)
    {
        per (q = ZEPHYRUM; q < III; q++)
        {
            m[q] += (f64)im->pixela[k * IV + q];
        }
    }
    per (q = ZEPHYRUM; q < III; q++)
    {
        m[q] /= (f64)(im->latitudo * im->altitudo) * 255.0;
    }
}

interior vacuum
_sectio_colores (
    CredoContextus* c)
{
    OppidumMateria* t = (OppidumMateria*)piscina_allocare(c->piscina,
        magnitudo(OppidumMateria));
     constans Imago* im[VII];
                i32  k;

    CREDO_NECESSE(t && oppidum_materiam_generare(c->piscina, NIHIL, I,
        t));
    im[ZEPHYRUM]  = &t->opus.color;
    im[I]         = &t->tectorium[ZEPHYRUM];
    im[II]        = &t->tectorium[I];
    im[III]       = &t->tectorium[II];
    im[IV]        = &t->tegulae.color;
    im[V]         = &t->via;
    im[VI]        = &t->lignum.color;
    per (k = ZEPHYRUM; k < VII; k++)
    {
        f32 v[III];
        f64 m[III];
        i32 q;

        CREDO_NECESSE(oppidum_statua_fons_medius((s32)(k == ZEPHYRUM
            ? ZEPHYRUM : k + I), v));
        _medium(im[k], m);
        imprimere("medius %u: %.2f %.2f %.2f, tabula %.2f %.2f %.2f\n",
            (insignatus integer)k, (duplex)m[ZEPHYRUM], (duplex)m[I],
            (duplex)m[II], (duplex)v[ZEPHYRUM], (duplex)v[I],
            (duplex)v[II]);
        per (q = ZEPHYRUM; q < III; q++)
        {
            f64 d = m[q] - (f64)v[q];

            CREDO_VERUM(d > -0.05 && d < 0.05);
        }
    }
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "argumenta", _sectio_argumenta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "accessus", _sectio_accessus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "purum", _sectio_purum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "colores", _sectio_colores, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ambulator_oppidum", SECTIONES);
}
