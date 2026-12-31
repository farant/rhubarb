/* sessor_positura.c - vide sessor_positura.h
 *
 * Ossium inventio eadem est quae in unda_positura.c; ambae in modulum
 * unum coire debent ubi forma tertia venerit. */

#include "sessor_positura.h"

#include <math.h>
#include <string.h>

#define IN_RADIANTES            (STEREOMETRIA_PI / 180.0f)
#define EXTENSIO_MINIMA    0.6f     /* artus unius ossis */
#define EXTENSIO_MAXIMA    1.35f
#define QUADRUPEDIS_CLIVUS -38.0f   /* gradus: pectus tollitur */
#define COXA_SUPRA         0.02f    /* coxa supra sellam, partes
                                     * altitudinis personae */
#define TUNICA             0.3f     /* partes radii */
#define TUNICAE_PARS       0.7f
#define ARTUS_MAXIMI       IV

nomen structura {
                   s32 superius;    /* -1 = deest */
                   s32 inferius;
                   s32 extremum;
                   b32 crus;
                   i32 latus;       /* 0 = +x */
    StereometriaVector radix;       /* in quiete, spatio statuae */
    StereometriaVector medium;      /* genu aut cubitus */
    StereometriaVector finis;
} Artus;

structura SessorPositura {
      constans Statua* statua;
                Artus  artus[ARTUS_MAXIMI];
                  i32  numerus;
                  s32  truncus;
                  s32  caput;
                  b32  quadrupes;
   StereometriaMatrix  quies[SESSOR_NODI];
   StereometriaMatrix  matrices[SESSOR_NODI];
};

/* tituli GLB emptorum, deinde figurarum domus (heros.h) */
hic_manens constans character* BRACHIA[II][IV] = {
    { "upper_arm_l", "arm_l", "wing_l",
        "bracchium_sin" },
    { "upper_arm_r", "arm_r", "wing_r",
        "bracchium_dex" }
};
hic_manens constans character* BRACHIA_INFERIORA[II][II] = {
    { "forearm_l", "antebracchium_sin" },
    { "forearm_r", "antebracchium_dex" }
};
hic_manens constans character* MANUS[II][III] = {
    { "hand_l", "paw_l", "manus_sin" },
    { "hand_r", "paw_r", "manus_dex" }
};
hic_manens constans character* FEMORA[II][III] = {
    { "thigh_l", "leg_l", "crus_sin" },
    { "thigh_r", "leg_r", "crus_dex" }
};
hic_manens constans character* TIBIAE[II][II] = {
    { "shin_l", "tibia_sin" }, { "shin_r", "tibia_dex" }
};
hic_manens constans character* PEDES[II][III] = {
    { "foot_l", "boot_l", "pes_sin" },
    { "foot_r", "boot_r", "pes_dex" }
};
hic_manens constans character* TRUNCI[] = {
    "torso", "chest", "body", "corpus"
};
hic_manens constans character* CAPITA[] = { "head", "neck", "caput" };


/* ==================================================
 * Ossa invenire
 * ================================================== */

interior s32
_invenire (
             constans Statua* s,
             constans chorda* tituli,
    constans character* constans* optiones,
                         i32  numerus)
{
    i32 k;
    i32 n;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        per (n = ZEPHYRUM; n < s->nodorum; n++)
        {
            si (chorda_aequalis_literis(tituli[n], optiones[k]))
            {
                redde (s32)n;
            }
        }
    }
    redde -I;
}

interior StereometriaVector
_locus (
    constans StereometriaMatrix* m)
{
    redde stereometria_vector(m->e[XII], m->e[XIII], m->e[XIV]);
}

interior b32
_sub_nodo (
    constans Statua* s,
                s32  nodus,
                s32  radix)
{
    dum (nodus >= ZEPHYRUM && nodus != radix)
    {
        nodus = s->nodi[nodus].parens;
    }
    redde nodus == radix;
}

/* finis artus sine osse extremo: vertex a radice remotissimus */
interior StereometriaVector
_longissime (
    constans SessorPositura* p,
                        s32  radix)
{
       constans Statua* s        = p->statua;
    StereometriaVector  r        = _locus(&p->quies[radix]);
    StereometriaVector  optimum  = r;
                   f32  summa    = 0.0f;
                   i32  n;

    per (n = ZEPHYRUM; n < s->nodorum; n++)
    {
        constans StatuaRete* rete;
                        i32  k;
                        i32  j;

        si (   s->nodi[n].rete < ZEPHYRUM
            || !_sub_nodo(s, (s32)n, radix))
        {
            perge;
        }
        rete = &s->retia[s->nodi[n].rete];
        per (k = rete->pars_prima; k < rete->pars_prima + rete->partium;
            k++)
        {
            per (j = ZEPHYRUM; j < s->partes[k].indicum; j++)
            {
                constans f32* v = s->positiones + (memoriae_index)III
                    * s->indices[s->partes[k].index_primus + j];
                StereometriaVector w =
                    stereometria_punctum_transformare(p->quies[n],
                        stereometria_vector(v[ZEPHYRUM], v[I], v[II]),
                        NIHIL);
                f32 d = stereometria_longitudo(stereometria_subtrahere(
                    w, r));

                si (d > summa)
                {
                    summa    = d;
                    optimum  = w;
                }
            }
        }
    }
    redde optimum;
}

interior vacuum
_artum_addere (
    SessorPositura* p,
               s32  superius,
               s32  inferius,
               s32  extremum,
               b32  crus)
{
    Artus* a;

    si (superius < ZEPHYRUM || p->numerus >= ARTUS_MAXIMI)
    {
        redde;
    }
    a            = &p->artus[p->numerus++];
    a->superius  = superius;
    a->inferius  = inferius >= ZEPHYRUM && _sub_nodo(p->statua,
        inferius, superius) ? inferius : -I;
    a->extremum  = extremum >= ZEPHYRUM && _sub_nodo(p->statua,
        extremum, superius) ? extremum : -I;
    a->crus   = crus;
    a->radix  = _locus(&p->quies[superius]);
    a->latus  = a->radix.x >= 0.0f ? ZEPHYRUM : I;
    a->medium    = a->inferius >= ZEPHYRUM
        ? _locus(&p->quies[a->inferius]) : a->radix;
    a->finis     = a->extremum >= ZEPHYRUM
        ? _locus(&p->quies[a->extremum])
        : _longissime(p, superius);
}

/* quadrupes: ossa "leg_*" summa; posteriora crura, priora brachia */
interior vacuum
_quadrupedem_legere (
     SessorPositura* p,
    constans chorda* tituli)
{
    i32 n;

    per (n = ZEPHYRUM; n < p->statua->nodorum; n++)
    {
        i32 k;
        b32 sub = FALSUM;

        si (   tituli[n].mensura < V
            || memcmp(tituli[n].datum, "leg_", IV) != ZEPHYRUM)
        {
            perge;
        }
        per (k = ZEPHYRUM; k < p->numerus; k++)
        {
            sub = sub || _sub_nodo(p->statua, (s32)n,
                p->artus[k].superius);
        }
        si (!sub)
        {
            _artum_addere(p, (s32)n, -I, -I,
                p->quies[n].e[XIV] < 0.0f);
        }
    }
    p->quadrupes = p->numerus > ZEPHYRUM;
}

SessorPositura*
sessor_posituram_creare (
    Piscina* piscina)
{
    SessorPositura* p = (SessorPositura*)piscina_conari_allocare(
        piscina, magnitudo(SessorPositura));

    si (p)
    {
        memset(p, ZEPHYRUM, magnitudo(*p));
    }
    redde p;
}

i32
sessor_posituram_personae (
     SessorPositura* p,
    constans Statua* statua,
    constans chorda* tituli)
{
    i32 crura = ZEPHYRUM;
    i32 k;

    p->statua     = statua && statua->nodorum <= SESSOR_NODI
        ? statua : NIHIL;
    p->numerus    = ZEPHYRUM;
    p->quadrupes  = FALSUM;
    p->truncus    = -I;
    p->caput      = -I;
    si (!p->statua || !tituli)
    {
        redde ZEPHYRUM;
    }
    statua_positura(statua, -I, 0.0f, p->quies);
    p->truncus  = _invenire(statua, tituli, TRUNCI, IV);
    p->caput    = _invenire(statua, tituli, CAPITA, III);
    per (k = ZEPHYRUM; k < II; k++)
    {
        _artum_addere(p,
            _invenire(statua, tituli, FEMORA[k], III),
            _invenire(statua, tituli, TIBIAE[k], II),
            _invenire(statua, tituli, PEDES[k], III), VERUM);
    }
    crura = p->numerus;
    si (crura == ZEPHYRUM)
    {
        _quadrupedem_legere(p, tituli);
        redde p->numerus;
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        _artum_addere(p,
            _invenire(statua, tituli, BRACHIA[k], IV),
            _invenire(statua, tituli, BRACHIA_INFERIORA[k], II),
            _invenire(statua, tituli, MANUS[k], III), FALSUM);
    }
    redde p->numerus;
}


/* ==================================================
 * Habitus (in spatio statuae personae)
 * ================================================== */

interior vacuum
_applicare (
        SessorPositura* p,
                   s32  radix,
    StereometriaMatrix  delta)
{
    i32 n;

    per (n = ZEPHYRUM; n < p->statua->nodorum; n++)
    {
        si (_sub_nodo(p->statua, (s32)n, radix))
        {
            p->matrices[n] = stereometria_multiplicare(delta,
                p->matrices[n]);
        }
    }
}

interior StereometriaMatrix
_circa (
    StereometriaVector c,
    StereometriaMatrix m)
{
    redde stereometria_multiplicare(stereometria_translatio(c),
        stereometria_multiplicare(m, stereometria_translatio(
            stereometria_vector(-c.x, -c.y, -c.z))));
}

/* rotatio quae directionem @a in @b fert */
interior StereometriaMatrix
_inter_directiones (
    StereometriaVector a,
    StereometriaVector b)
{
    StereometriaVector axis  = stereometria_crux(a, b);
                   f32 s     = stereometria_longitudo(axis);
                   f32 c     = stereometria_productum(a, b);

    si (s < 0.00001f)
    {
        si (c > 0.0f)
        {
            redde stereometria_identitas();
        }
        axis = stereometria_vector(1.0f, 0.0f, 0.0f);
    }
    redde stereometria_ex_trs(stereometria_vector(0.0f, 0.0f, 0.0f),
        stereometria_quaternio_ex_axe(axis, (f32)atan2((f64)s,
            (f64)c)), stereometria_vector(1.0f, 1.0f, 1.0f));
}

/* I + (k - 1) * d * d^T: secundum @d extenditur */
interior StereometriaMatrix
_extensio (
    StereometriaVector d,
                   f32 k)
{
    StereometriaMatrix m = stereometria_identitas();
                   f32 q = k - 1.0f;

    m.e[ZEPHYRUM]  += q * d.x * d.x;
    m.e[I]         += q * d.x * d.y;
    m.e[II]        += q * d.x * d.z;
    m.e[IV]        += q * d.y * d.x;
    m.e[V]         += q * d.y * d.y;
    m.e[VI]        += q * d.y * d.z;
    m.e[VIII]      += q * d.z * d.x;
    m.e[IX]        += q * d.z * d.y;
    m.e[X]         += q * d.z * d.z;
    redde m;
}

/* punctum quietis nodi @nodus ubi nunc sit */
interior StereometriaVector
_nunc (
    constans SessorPositura* p,
                        s32  nodus,
         StereometriaVector  v)
{
    /* inversa quietis: rotatio et scala aequa */
     constans StereometriaMatrix* q = &p->quies[nodus];
              StereometriaVector  d = stereometria_subtrahere(v,
                  _locus(q));
    f32 s = q->e[ZEPHYRUM] * q->e[ZEPHYRUM] + q->e[I] * q->e[I]
        + q->e[II] * q->e[II];

    s = s > 0.0000001f ? s : 1.0f;
    redde stereometria_punctum_transformare(p->matrices[nodus],
        stereometria_vector(
            (q->e[ZEPHYRUM] * d.x + q->e[I] * d.y + q->e[II] * d.z) / s,
            (q->e[IV] * d.x + q->e[V] * d.y + q->e[VI] * d.z) / s,
            (q->e[VIII] * d.x + q->e[IX] * d.y + q->e[X] * d.z) / s),
        NIHIL);
}

/* os cuius cardo @c, finis nunc @finis: finis ad @meta */
interior vacuum
_dirigere (
        SessorPositura* p,
                   s32  nodus,
    StereometriaVector  c,
    StereometriaVector  finis,
    StereometriaVector  meta,
                   f32  minima,
                   f32  maxima)
{
    StereometriaVector a = stereometria_subtrahere(finis, c);
    StereometriaVector b = stereometria_subtrahere(meta, c);
                   f32 l = stereometria_longitudo(a);
                   f32 m = stereometria_longitudo(b);
                   f32 k;

    si (l < 0.0001f || m < 0.0001f)
    {
        redde;
    }
    a = stereometria_scalare(a, 1.0f / l);
    b = stereometria_scalare(b, 1.0f / m);
    k = m / l;
    k = k < minima ? minima : k > maxima ? maxima : k;
    _applicare(p, nodus, _circa(c, stereometria_multiplicare(
        _extensio(b, k), _inter_directiones(a, b))));
}

/* pes aut manus: forma non extenditur, rotatio quietis redit */
interior vacuum
_extremum_reficere (
    SessorPositura* p,
               s32  nodus)
{
    StereometriaVector d;
                   i32 n;

    si (nodus < ZEPHYRUM)
    {
        redde;
    }
    d = stereometria_subtrahere(_locus(&p->matrices[nodus]),
        _locus(&p->quies[nodus]));
    per (n = ZEPHYRUM; n < p->statua->nodorum; n++)
    {
        si (_sub_nodo(p->statua, (s32)n, nodus))
        {
            p->matrices[n] = stereometria_multiplicare(
                stereometria_translatio(d), p->quies[n]);
        }
    }
}

interior vacuum
_artum_ponere (
        SessorPositura* p,
        constans Artus* a,
    StereometriaVector  meta)
{
    StereometriaVector c  = _nunc(p, a->superius, a->radix);
    StereometriaVector d;
    StereometriaVector polus;
                   f32 superior;
                   f32 inferior;
                   f32 l;
                   f32 x;
                   f32 h;

    si (a->inferius < ZEPHYRUM)
    {
        _dirigere(p, a->superius, c, _nunc(p, a->superius, a->finis),
            meta, EXTENSIO_MINIMA, EXTENSIO_MAXIMA);
        si (a->crus)
        {
            _extremum_reficere(p, a->extremum);
        }
        redde;
    }
    superior  = stereometria_longitudo(stereometria_subtrahere(
        a->medium, a->radix));
    inferior  = stereometria_longitudo(stereometria_subtrahere(
        a->finis, a->medium));
    d = stereometria_subtrahere(meta, c);
    l = stereometria_longitudo(d);
    si (l < 0.0001f)
    {
        redde;
    }
    d  = stereometria_scalare(d, 1.0f / l);
    l  = l > 0.999f * (superior + inferior) ? 0.999f * (superior
        + inferior) : l;
    x  = (superior * superior - inferior * inferior + l * l)
        / (2.0f * l);
    h = superior * superior - x * x;
    h = h > 0.0f ? (f32)sqrt((f64)h) : 0.0f;
    /* genu ante et sursum, cubitus deorsum et extra */
    polus = a->crus
        ? stereometria_vector(a->latus == ZEPHYRUM ? 0.2f : -0.2f, 0.6f,
            1.0f)
        : stereometria_vector(a->latus == ZEPHYRUM ? 0.7f : -0.7f,
            -1.0f, -0.2f);
    polus = stereometria_normalizare(stereometria_subtrahere(polus,
        stereometria_scalare(d, stereometria_productum(polus, d))));
    _dirigere(p, a->superius, c, _nunc(p, a->superius, a->medium),
        stereometria_addere(c, stereometria_addere(
            stereometria_scalare(d, x),
            stereometria_scalare(polus, h))), 1.0f, 1.0f);
    _dirigere(p, a->inferius, _nunc(p, a->inferius, a->medium),
        _nunc(p, a->inferius, a->finis), meta, 1.0f, 1.0f);
    si (a->crus)
    {
        _extremum_reficere(p, a->extremum);
    }
}

/* medium coxarum in quiete; sine cruribus: medium imum */
interior StereometriaVector
_coxa (
    constans SessorPositura* p)
{
    StereometriaVector s = stereometria_vector(0.0f, 0.0f, 0.0f);
                   f32 n = 0.0f;
                   i32 k;

    per (k = ZEPHYRUM; k < p->numerus; k++)
    {
        si (p->artus[k].crus)
        {
            s = stereometria_addere(s, p->artus[k].radix);
            n += 1.0f;
        }
    }
    redde n > 0.0f ? stereometria_scalare(s, 1.0f / n) : s;
}

vacuum
sessor_posituram_locare (
          SessorPositura* p,
    constans SessorSedes* sedes,
                     f32  facies,
                     f32  sedet,
            StatuaLocata* locata)
{
             StereometriaMatrix  forma;
             StereometriaMatrix  inversa;
             StereometriaMatrix  prior    = locata->locatio;
    constans StereometriaMatrix* stantis  = locata->matrices;
             StereometriaVector  coxa;
                            f32  s;
                            i32  k;
                            i32  j;

    si (   !p->statua || p->statua != locata->statua
        || !(sedet > 0.0f))
    {
        redde;
    }
    coxa = _coxa(p);
    si (!p->quadrupes && p->truncus >= ZEPHYRUM)
    {
        /* tunica longa: crura brevia longe sub trunco, vestis sellam
         * tegit */
        f32 hiatus = p->quies[p->truncus].e[XIII] - coxa.y
            - TUNICA * p->statua->radius;

        coxa.y += hiatus > 0.0f ? TUNICAE_PARS * hiatus : 0.0f;
    }
    coxa.y -= COXA_SUPRA * p->statua->radius;
    /* scala et rotatio propria personae, sine facie in mundo */
    forma          = locata->locatio;
    forma.e[XII]   = 0.0f;
    forma.e[XIII]  = 0.0f;
    forma.e[XIV]   = 0.0f;
    forma = stereometria_multiplicare(stereometria_rotatio_y(-facies
        * IN_RADIANTES), forma);
    si (p->quadrupes)
    {
        forma = stereometria_multiplicare(stereometria_rotatio_x(
            QUADRUPEDIS_CLIVUS * IN_RADIANTES), forma);
    }
    forma          = stereometria_multiplicare(sedes->vehiculum,
        forma);
    forma.e[XII]   = sedes->sella.x;
    forma.e[XIII]  = sedes->sella.y;
    forma.e[XIV]   = sedes->sella.z;
    forma           = stereometria_multiplicare(forma,
        stereometria_translatio(stereometria_vector(-coxa.x, -coxa.y,
            -coxa.z)));
    locata->locatio = forma;

    /* mundus -> statua: transposita per quadratum scalae */
    s = forma.e[ZEPHYRUM] * forma.e[ZEPHYRUM] + forma.e[I] * forma.e[I]
        + forma.e[II] * forma.e[II];
    s        = s > 0.0000001f ? s : 1.0f;
    inversa  = stereometria_identitas();
    per (k = ZEPHYRUM; k < III; k++)
    {
        per (j = ZEPHYRUM; j < III; j++)
        {
            inversa.e[k * IV + j] = forma.e[j * IV + k] / s;
        }
    }
    inversa = stereometria_multiplicare(inversa,
        stereometria_translatio(
        stereometria_vector(-forma.e[XII], -forma.e[XIII],
            -forma.e[XIV])));

    /* a quiete, non a passu: pedes ambulare non pergunt */
    memcpy(p->matrices, p->quies, p->statua->nodorum
        * magnitudo(StereometriaMatrix));
    si (!p->quadrupes && p->truncus >= ZEPHYRUM)
    {
        _applicare(p, p->truncus, _circa(
            _locus(&p->quies[p->truncus]),
            stereometria_multiplicare(
                stereometria_rotatio_y(sedes->nutus * IN_RADIANTES),
                stereometria_rotatio_x(sedes->pronum * IN_RADIANTES))));
    }
    si (!p->quadrupes && p->caput >= ZEPHYRUM)
    {
        _applicare(p, p->caput, _circa(
            _locus(&p->matrices[p->caput]),
            stereometria_multiplicare(
                stereometria_rotatio_x(-sedes->pronum * IN_RADIANTES),
                stereometria_rotatio_y(-sedes->nutus * IN_RADIANTES))));
    }
    per (k = ZEPHYRUM; k < p->numerus; k++)
    {
        constans Artus* a = &p->artus[k];

        _artum_ponere(p, a, stereometria_punctum_transformare(inversa,
            a->crus ? sedes->pedes[a->latus] : sedes->manus[a->latus],
            NIHIL));
    }
    si (sedet < 1.0f && stantis)
    {
        /* miscetur in mundo, deinde in spatium sedentis redit */
        prior = stereometria_multiplicare(inversa, prior);
        per (k = ZEPHYRUM; k < p->statua->nodorum; k++)
        {
            StereometriaMatrix m = stereometria_multiplicare(prior,
                stantis[k]);

            per (j = ZEPHYRUM; j < XVI; j++)
            {
                p->matrices[k].e[j] = m.e[j] + (p->matrices[k].e[j]
                    - m.e[j]) * sedet;
            }
        }
    }
    locata->matrices = p->matrices;
    locata->sphaerae = NIHIL;
}
