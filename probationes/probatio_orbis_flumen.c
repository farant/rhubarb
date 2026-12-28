/* probatio_orbis_flumen.c - flumina ut cursus: rete, libra, lapsus,
 * latitudo, lenitas. */

#include "latina.h"
#include "credo.h"
#include "orbis.h"
#include "orbis_flumen.h"
#include "piscina.h"

#define LATUS          CCC
#define AUREUS_CURSUUM  CXCII
#define AUREUS_SUMMA    2693293869u

nomen structura {
     OrbisMundus  mundus;
       OrbisAqua* aqua;
    OrbisFlumina* f;
} Res;

/* insulae pars cum montibus, lacubus et ora; limen parvum, ut flumina
 * multa sint */
interior Res
_parare (
    CredoContextus* c)
{
    Res r;

    r.mundus                         = orbis_mundus(VII);
    r.mundus.formula.fluminis_limen  = C;
    r.aqua = orbis_aquam_computare(c->piscina, &r.mundus, -DC, C,
        LATUS);
    r.f = orbis_flumina_computare(c->piscina, &r.mundus, r.aqua);
    redde r;
}

interior s32
_differentia (
    s32 a,
    s32 b)
{
    redde a > b ? a - b : b - a;
}

/* cella puncti; -I extra */
interior s32
_cella (
               constans OrbisAqua* a,
    constans OrbisFluminisPunctum* p)
{
    s32 latus  = ORBIS_CELLA * ORBIS_FLUMINIS_UNITAS;
    s32 x      = (p->x - a->x0 * latus) / latus;
    s32 z      = (p->z - a->z0 * latus) / latus;

    redde x < ZEPHYRUM || z < ZEPHYRUM || x >= a->latus
        || z >= a->latus ? -I : z * a->latus + x;
}

interior s64
_via (
    constans OrbisFluminisPunctum* p,
    constans OrbisFluminisPunctum* q)
{
    s64 d_x = (s64)p->x - q->x;
    s64 d_z = (s64)p->z - q->z;

    redde (s64)fixus_radix((i64)(d_x * d_x + d_z * d_z));
}

/* latitudo cursus cella una supra punctum j (IV puncta, insertis post
 * lapsum non numeratis); infinita si fons propior est */
interior s32
_latitudo_supra (
             constans OrbisCursus* v,
    constans OrbisFluminisPunctum* puncta,
                              s32  j)
{
    s32 relicta = IV;

    dum (relicta > ZEPHYRUM && j > ZEPHYRUM)
    {
        j--;
        si (   j == ZEPHYRUM || puncta[v->primum + j - I].lapsus
            == ZEPHYRUM)
        {
            relicta--;
        }
    }
    /* fons ipse tenuis ponitur, quantacumque area eius est */
    redde relicta > ZEPHYRUM || j == ZEPHYRUM ? 2000000000
        : puncta[v->primum + j].latitudo;
}

interior vacuum
_sectio_rete (
    CredoContextus* c)
{
     Res  r = _parare(c);
      i8* visa;
     s32  fines[V]        = { 0, 0, 0, 0, 0 };
     s32  mala_finium     = ZEPHYRUM;
     s32  mala_fontium    = ZEPHYRUM;
     s32  mala_confluens  = ZEPHYRUM;
     s32  minores         = ZEPHYRUM;
     s32  mala_serie      = ZEPHYRUM;
     s32  mala_longa      = ZEPHYRUM;
     s32  ex_lacu         = ZEPHYRUM;
     s32  fluminis        = ZEPHYRUM;
     s32  desertae        = ZEPHYRUM;
     s32  puncta          = ZEPHYRUM;
     s32  k;
     s32  j;

    CREDO_NECESSE(r.f != NIHIL);
    visa = (i8*)piscina_allocare(c->piscina, LATUS * LATUS);
    CREDO_NECESSE(visa != NIHIL);
    per (k = ZEPHYRUM; k < LATUS * LATUS; k++)
    {
        visa[k] = (i8)ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < r.f->cursuum; k++)
    {
                 constans OrbisCursus* u = &r.f->cursus[k];
        constans OrbisFluminisPunctum* p = &r.f->puncta[u->primum];
        constans OrbisFluminisPunctum* q = p + u->numerus - I;
                                  s32  a   =
                                      _cella(r.aqua, p);
                                  s32 b   =
                                      _cella(r.aqua, q);

        mala_serie += u->primum != puncta || u->numerus < II
            ? I : ZEPHYRUM;
        puncta     += u->numerus;
        fines[u->finis]++;
        mala_fontium += a < ZEPHYRUM
            || (p->libra != r.aqua->aqua[a]
            && u->origo == ORBIS_FINIS_LACUS) ? I : ZEPHYRUM;
        mala_fontium += (u->origo == ORBIS_FINIS_LACUS)
            != (r.aqua->lacus[a] > ZEPHYRUM) ? I : ZEPHYRUM;
        ex_lacu += u->origo == ORBIS_FINIS_LACUS ? I : ZEPHYRUM;
        si (u->finis == ORBIS_FINIS_MARE)
        {
            mala_finium += b < ZEPHYRUM || q->libra != ZEPHYRUM
                || r.aqua->lacus[b] != ORBIS_MARE ? I : ZEPHYRUM;
        }
        si (u->finis == ORBIS_FINIS_LACUS)
        {
            mala_finium += b < ZEPHYRUM || r.aqua->lacus[b] <= ZEPHYRUM
                || q->libra != r.aqua->aqua[b] ? I : ZEPHYRUM;
        }
        si (u->finis == ORBIS_FINIS_FLUMEN)
        {
            b32 inventum = FALSUM;

            si (u->in_cursum >= ZEPHYRUM && u->in_cursum < k)
            {
                constans OrbisCursus* v = &r.f->cursus[u->in_cursum];

                per (j = ZEPHYRUM; j < v->numerus; j++)
                {
                    constans OrbisFluminisPunctum* w =
                        &r.f->puncta[v->primum + j];

                    si (   w->x        == q->x && w->z == q->z
                        && w->libra    == q->libra
                        && w->latitudo >= q->latitudo)
                    {
                        inventum = VERUM;
                        minores += _latitudo_supra(v, r.f->puncta, j)
                            < q->latitudo ? I : ZEPHYRUM;
                    }
                }
            }
            mala_confluens += inventum ? ZEPHYRUM : I;
        }
        alioquin
        {
            mala_confluens += u->in_cursum != -I ? I : ZEPHYRUM;
        }
        per (j = ZEPHYRUM; j < u->numerus; j++)
        {
            s32 q_c = _cella(r.aqua, &p[j]);

            si (q_c >= ZEPHYRUM)
            {
                visa[q_c] = (i8)I;
            }
            /* puncta densa: intervalla cella breviora */
            si (j + I < u->numerus)
            {
                mala_longa += _via(&p[j], &p[j + I])
                    > ORBIS_CELLA * III / IV * ORBIS_FLUMINIS_UNITAS
                    ? I : ZEPHYRUM;
            }
        }
    }
    CREDO_GRADUS("fenestra varia: fines omnium generum");
    CREDO_MAIOR_S32(r.f->cursuum, L);
    CREDO_MAIOR_S32(fines[ORBIS_FINIS_LACUS], V);
    CREDO_MAIOR_S32(fines[ORBIS_FINIS_MARE], V);
    CREDO_MAIOR_S32(fines[ORBIS_FINIS_FLUMEN], XX);
    CREDO_MAIOR_S32(fines[ORBIS_FINIS_MARGO], ZEPHYRUM);
    CREDO_AEQUALIS_S32(fines[ORBIS_FINIS_CAPUT], ZEPHYRUM);
    CREDO_MAIOR_S32(ex_lacu, V);
    CREDO_GRADUS("cursus puncta omnia ordine tenent");
    CREDO_AEQUALIS_S32(mala_serie, ZEPHYRUM);
    CREDO_AEQUALIS_S32(puncta, r.f->punctorum);
    CREDO_GRADUS("in mari libra 0, in lacu libra lacus; exitus lacus"
        " in lacu ipso oritur");
    CREDO_AEQUALIS_S32(mala_finium, ZEPHYRUM);
    CREDO_AEQUALIS_S32(mala_fontium, ZEPHYRUM);
    CREDO_GRADUS("influens in puncto ipso fluminis maioris prioris"
        " desinit, eadem libra, non latius");
    CREDO_AEQUALIS_S32(mala_confluens, ZEPHYRUM);
    CREDO_GRADUS("in confluente cursus maior pergit");
    CREDO_AEQUALIS_S32(minores, ZEPHYRUM);
    CREDO_GRADUS("nullum intervallum inter puncta");
    CREDO_AEQUALIS_S32(mala_longa, ZEPHYRUM);
    CREDO_GRADUS("quaeque cella fluminis cursum prope habet");
    per (k = ZEPHYRUM; k < LATUS * LATUS; k++)
    {
        b32 prope  = FALSUM;
        s32 x      = k % LATUS;
        s32 z      = k / LATUS;
        s32 d_x;
        s32 d_z;

        si (   r.aqua->lacus[k] != ZEPHYRUM || r.aqua->area[k] < C
            || x < II || z < II || x >= LATUS - II || z >= LATUS - II)
        {
            perge;
        }
        fluminis++;
        per (d_z = -I; d_z <= I; d_z++)
        {
            per (d_x = -I; d_x <= I; d_x++)
            {
                prope = prope || visa[(z + d_z) * LATUS + x + d_x];
            }
        }
        desertae += prope ? ZEPHYRUM : I;
    }
    CREDO_MAIOR_S32(fluminis, D);
    CREDO_AEQUALIS_S32(desertae, ZEPHYRUM);
}

interior vacuum
_sectio_libra (
    CredoContextus* c)
{
    Res r = _parare(c);
    s32 clivus;
    s32 surgit       = ZEPHYRUM;
    s32 arduae       = ZEPHYRUM;
    s32 mali_lapsus  = ZEPHYRUM;
    s32 supra        = ZEPHYRUM;
    s32 lapsus       = ZEPHYRUM;
    s32 alti         = ZEPHYRUM;
    s32 plani        = ZEPHYRUM;
    s32 in_lacu      = ZEPHYRUM;
    s32 fluit        = ZEPHYRUM;
    s32 crebri       = ZEPHYRUM;
    s32 k;
    s32 j;

    CREDO_NECESSE(r.f != NIHIL);
    clivus = r.mundus.formula.fluminis_clivus;
    per (k = ZEPHYRUM; k < r.f->cursuum; k++)
    {
        constans OrbisCursus* u = &r.f->cursus[k];

        per (j = ZEPHYRUM; j < u->numerus; j++)
        {
            constans OrbisFluminisPunctum* p =
                &r.f->puncta[u->primum + j];
            s32 cella = _cella(r.aqua, p);
            s32 summa = -M * FIXUS_UNUM;
            s32 d_x;
            s32 d_z;
            s32 casura;
            s32 licita;

            per (d_z = -I; cella >= ZEPHYRUM && d_z <= I; d_z++)
            {
                per (d_x = -I; d_x <= I; d_x++)
                {
                    s32 x = cella % LATUS + d_x;
                    s32 z = cella / LATUS + d_z;

                    si (   x >= ZEPHYRUM && z >= ZEPHYRUM && x < LATUS
                        && z < LATUS
                        && r.aqua->aqua[z * LATUS + x] > summa)
                    {
                        summa = r.aqua->aqua[z * LATUS + x];
                    }
                }
            }
            supra += p->libra > summa ? I : ZEPHYRUM;
            si (j + I == u->numerus)
            {
                mali_lapsus += p->lapsus != ZEPHYRUM ? I : ZEPHYRUM;
                perge;
            }
            casura  = p->libra - p[I].libra;
            licita  = (s32)(_via(p, p + I) * clivus * LXIV / 10000)
                + LXIV;
            surgit  += casura < ZEPHYRUM ? I : ZEPHYRUM;
            plani   += casura == ZEPHYRUM ? I : ZEPHYRUM;
            si (p->lapsus == ZEPHYRUM)
            {
                arduae += casura > licita ? I : ZEPHYRUM;
                perge;
            }
            lapsus++;
            in_lacu += j < IV && u->origo == ORBIS_FINIS_LACUS
                && r.aqua->aqua[cella] - r.aqua->altitudo[cella]
                    > ZEPHYRUM ? I : ZEPHYRUM;
            si (j + II < u->numerus)
            {
                fluit += p[I].libra > p[II].libra ? I : ZEPHYRUM;
                crebri += j + III < u->numerus
                    && p[III].lapsus > ZEPHYRUM ? I : ZEPHYRUM;
            }
            alti         += p->lapsus > II * FIXUS_UNUM ? I : ZEPHYRUM;
            mali_lapsus  += p->lapsus != casura || casura <= ZEPHYRUM
                /* desilit in brevi, non in clivo longo */
                || _via(p, p + I) > III * ORBIS_FLUMINIS_UNITAS
                ? I : ZEPHYRUM;
        }
    }
    CREDO_GRADUS("libra deorsum numquam surgit");
    CREDO_AEQUALIS_S32(surgit, ZEPHYRUM);
    CREDO_GRADUS("extra lapsus aqua non arduior quam clivus lenis");
    CREDO_AEQUALIS_S32(arduae, ZEPHYRUM);
    CREDO_MAIOR_S32(plani, C);
    CREDO_GRADUS("lapsus breves sunt et altitudinem veram dicunt");
    CREDO_AEQUALIS_S32(mali_lapsus, ZEPHYRUM);
    CREDO_AEQUALIS_S32(lapsus, r.f->lapsuum);
    CREDO_MAIOR_S32(alti, C);
    CREDO_GRADUS("aqua e lacu plana exit: nullus lapsus ante labium");
    CREDO_AEQUALIS_S32(in_lacu, ZEPHYRUM);
    CREDO_GRADUS("sub lapsu aqua leniter pergit; in clivo arduo lapsus"
        " etiam intra cellam unam se sequuntur");
    CREDO_MAIOR_S32(fluit, lapsus * III / IV);
    CREDO_MAIOR_S32(crebri, C);
    CREDO_GRADUS("aqua numquam supra solum circumiectum");
    CREDO_AEQUALIS_S32(supra, ZEPHYRUM);

    CREDO_GRADUS("clivus maior pauciores lapsus dat; limen altius"
        " pauciores et altiores");
    {
         OrbisMundus  m = r.mundus;
        OrbisFlumina* g;
                 s32  maximus  = ZEPHYRUM;
                 s32  prior    = ZEPHYRUM;

        m.formula.fluminis_clivus = MM;
        g = orbis_flumina_computare(c->piscina, &m, r.aqua);
        CREDO_NECESSE(g != NIHIL);
        CREDO_MINOR_S32(g->lapsuum, r.f->lapsuum * III / IV);
        /* in clivo arduo lapsus colliguntur, non scala aequalis */
        m = r.mundus;
        m.formula.lapsus_summus = ZEPHYRUM;
        g = orbis_flumina_computare(c->piscina, &m, r.aqua);
        CREDO_NECESSE(g != NIHIL);
        CREDO_MINOR_S32(r.f->lapsuum, g->lapsuum * IX / X);
        m = r.mundus;
        m.formula.lapsus_minimus = XII;
        m.formula.lapsus_maximus = XII;
        g = orbis_flumina_computare(c->piscina, &m, r.aqua);
        CREDO_NECESSE(g != NIHIL);
        CREDO_MINOR_S32(g->lapsuum, r.f->lapsuum / II);
        per (k = ZEPHYRUM; k < g->punctorum; k++)
        {
            maximus = g->puncta[k].lapsus > maximus
                ? g->puncta[k].lapsus : maximus;
        }
        per (k = ZEPHYRUM; k < r.f->punctorum; k++)
        {
            prior = r.f->puncta[k].lapsus > prior
                ? r.f->puncta[k].lapsus : prior;
        }
        CREDO_MAIOR_S32(maximus, prior);
        CREDO_MAIOR_S32(maximus, XI * FIXUS_UNUM);
    }
}

interior vacuum
_sectio_forma (
    CredoContextus* c)
{
    Res r           = _parare(c);
    s32 acuti       = ZEPHYRUM;
    s32 obliqui     = ZEPHYRUM;
    s32 angustat    = ZEPHYRUM;
    s32 tenues      = ZEPHYRUM;
    s32 capita      = ZEPHYRUM;
    s32 latissimum  = ZEPHYRUM;
    s32 area        = ZEPHYRUM;
    s32 exspectata;
    s32 k;
    s32 j;

    CREDO_NECESSE(r.f != NIHIL);
    per (k = ZEPHYRUM; k < r.f->cursuum; k++)
    {
                 constans OrbisCursus* u = &r.f->cursus[k];
        constans OrbisFluminisPunctum* p = &r.f->puncta[u->primum];

        si (u->origo == ORBIS_FINIS_CAPUT)
        {
            capita++;
            tenues += p->latitudo
                < r.mundus.formula.fluminis_latitudo * FIXUS_UNUM / IV
                ? I : ZEPHYRUM;
        }
        per (j = ZEPHYRUM; j < u->numerus; j++)
        {
            latissimum = p[j].latitudo > latissimum ? p[j].latitudo
                : latissimum;
            angustat += p[j].latitudo <= ZEPHYRUM
                || (j + I < u->numerus
                && p[j].latitudo > p[j + I].latitudo + XVI)
                ? I : ZEPHYRUM;
            si (j > ZEPHYRUM && j + I < u->numerus)
            {
                s64 a_x = (s64)p[j].x - p[j - I].x;
                s64 a_z = (s64)p[j].z - p[j - I].z;
                s64 b_x = (s64)p[j + I].x - p[j].x;
                s64 b_z = (s64)p[j + I].z - p[j].z;

                /* anguli rectiores quam XLV graduum */
                acuti += (a_x * b_x + a_z * b_z) * X
                    < _via(&p[j - I], &p[j]) * _via(&p[j], &p[j + I])
                    * VII ? I : ZEPHYRUM;
                obliqui += _differentia(p[j].x, p[j + I].x) > C
                    && _differentia(p[j].z, p[j + I].z) > C
                    && _differentia(_differentia(p[j].x, p[j + I].x),
                    _differentia(p[j].z, p[j + I].z)) > C
                    ? I : ZEPHYRUM;
            }
        }
    }
    CREDO_GRADUS("cursus leves: pauci anguli, directiones liberae");
    CREDO_MINOR_S32(acuti * M, r.f->punctorum);
    CREDO_MAIOR_S32(obliqui, r.f->punctorum / II);
    CREDO_GRADUS("latitudo deorsum crescit, a fonte tenui");
    CREDO_AEQUALIS_S32(angustat, ZEPHYRUM);
    CREDO_MAIOR_S32(capita, L);
    CREDO_AEQUALIS_S32(tenues, capita);
    CREDO_GRADUS("latitudo ut radix areae; numquam supra summam");
    per (k = ZEPHYRUM; k < LATUS * LATUS; k++)
    {
        si (   r.aqua->lacus[k]  == ZEPHYRUM
            && r.aqua->fluxus[k] != (i8)ORBIS_FLUXUS_NULLUS
            && r.aqua->area[k] > area)
        {
            area = r.aqua->area[k];
        }
    }
    exspectata = (s32)fixus_radix((i64)((s64)area * FIXUS_UNUM / C
        * FIXUS_UNUM)) * r.mundus.formula.fluminis_latitudo;
    si (exspectata > r.mundus.formula.fluminis_latissimum * FIXUS_UNUM)
    {
        exspectata = r.mundus.formula.fluminis_latissimum * FIXUS_UNUM;
    }
    CREDO_MINOR_S32(_differentia(latissimum, exspectata),
        exspectata / XX);
    {
         OrbisMundus  m = r.mundus;
        OrbisFlumina* g;
                 s32  summa = ZEPHYRUM;

        m.formula.fluminis_latissimum = V;
        g = orbis_flumina_computare(c->piscina, &m, r.aqua);
        CREDO_NECESSE(g != NIHIL);
        per (k = ZEPHYRUM; k < g->punctorum; k++)
        {
            summa = g->puncta[k].latitudo > summa
                ? g->puncta[k].latitudo : summa;
        }
        CREDO_AEQUALIS_S32(summa, V * FIXUS_UNUM);
    }
}

interior vacuum
_sectio_eadem (
    CredoContextus* c)
{
               Res  r = _parare(c);
      OrbisFlumina* g;
               i32  summa      = 0u;
               s32  differunt  = ZEPHYRUM;
               s32  k;

    CREDO_NECESSE(r.f != NIHIL);
    g = orbis_flumina_computare(c->piscina, &r.mundus, r.aqua);
    CREDO_NECESSE(g != NIHIL);
    CREDO_GRADUS("eadem fenestra eadem flumina");
    CREDO_AEQUALIS_S32(g->punctorum, r.f->punctorum);
    CREDO_AEQUALIS_S32(g->cursuum, r.f->cursuum);
    per (k = ZEPHYRUM; k < r.f->punctorum; k++)
    {
        constans OrbisFluminisPunctum* p = &r.f->puncta[k];

        differunt += p->x != g->puncta[k].x
            || p->libra != g->puncta[k].libra ? I : ZEPHYRUM;
        summa = summa * 31u + (i32)p->x;
        summa = summa * 31u + (i32)p->z;
        summa = summa * 31u + (i32)p->libra;
        summa = summa * 31u + (i32)p->latitudo;
        summa = summa * 31u + (i32)p->lapsus;
    }
    CREDO_AEQUALIS_S32(differunt, ZEPHYRUM);
    CREDO_GRADUS("numeri AUREI: eadem flumina in omni machina");
    CREDO_AEQUALIS_S32(r.f->cursuum, AUREUS_CURSUUM);
    CREDO_AEQUALIS_I32(summa, AUREUS_SUMMA);

    CREDO_GRADUS("limen nimis altum: nulla flumina, non error");
    {
        OrbisMundus m = r.mundus;

        m.formula.fluminis_limen = 2000000000;
        g = orbis_flumina_computare(c->piscina, &m, r.aqua);
        CREDO_NECESSE(g != NIHIL);
        CREDO_AEQUALIS_S32(g->cursuum, ZEPHYRUM);
        CREDO_AEQUALIS_S32(g->punctorum, ZEPHYRUM);
        m.formula.fluminis_limen = ZEPHYRUM;
        CREDO_NIHIL(orbis_flumina_computare(c->piscina, &m, r.aqua));
    }
    CREDO_GRADUS("argumenta NIHIL");
    CREDO_NIHIL(orbis_flumina_computare(NIHIL, &r.mundus, r.aqua));
    CREDO_NIHIL(orbis_flumina_computare(c->piscina, NIHIL, r.aqua));
    CREDO_NIHIL(orbis_flumina_computare(c->piscina, &r.mundus,
        NIHIL));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "rete", _sectio_rete, NIHIL, NIHIL, NIHIL, NIHIL },
    { "libra", _sectio_libra, NIHIL, NIHIL, NIHIL, NIHIL },
    { "forma", _sectio_forma, NIHIL, NIHIL, NIHIL, NIHIL },
    { "eadem", _sectio_eadem, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("orbis_flumen", SECTIONES);
}
