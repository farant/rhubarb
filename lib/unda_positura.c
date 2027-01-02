/* unda_positura.c - vide unda_positura.h */

#include "unda_positura.h"
#include "stereometria.h"

#include <math.h>
#include <string.h>

#define VERSIO_BIPEDIS     70.0f    /* gradus: latus viae obvertit */
#define VERSIO_QUADRUPEDIS 28.0f
#define PRONUM             -8.0f    /* paulum in viam nutat */
#define VERSURAE_CLIVUS    20.0f    /* gradus: intro in versura */
#define ORIENS             9.0f     /* celeritates lenitatum, per s */
#define OCCIDENS           11.0f
#define AERIS_LENITAS      9.0f
#define ICTUS_LENITAS      5.0f
#define VERSIONIS_LENITAS  7.0f
#define PONDUS_MINIMUM     0.004f

nomen enumeratio {
    LATUS_SINISTRUM = ZEPHYRUM,
    LATUS_DEXTRUM,
    LATERA
} Latus;

/* os: nodus et directio artus in spatio ossis (ad os proximum aut ad
 * medium reticuli) */
nomen structura {
                   s32 nodus;       /* -1 = deest */
    StereometriaVector ad;
} Os;

nomen structura {
     Os superius;
     Os inferius;
    s32 extremum;                   /* pes: planus manet */
    f32 signum;                     /* x: -1 aut 1 */
    f32 ante;                       /* z: -1 .. 1 (quadrupes) */
} Artus;

#define CRURA_MAXIMA  VI

structura UndaPositura {
      constans Statua* statua;
                Artus  brachia[LATERA];
                Artus  crura[CRURA_MAXIMA];
                  i32  crurum;
                  s32  truncus;
                  s32  caput;
                  b32  quadrupes;
                  f32  pondus;
                  f32  aer;          /* 0 vehitur, 1 proiecta */
                  f32  onus;         /* genua dum unda oneratur */
                  f32  ictus;        /* genua post casum */
                  f32  versura;      /* -1 .. 1 lenita */
                  f32  clivus;       /* gradus */
                  f32  facies;
                  f32  gyrus;
                  f32  tempus;
   StereometriaMatrix  delta[UNDA_POSITURAE_NODI];
   StereometriaMatrix  matrices[UNDA_POSITURAE_NODI];
};

/* tituli GLB emptorum, deinde figurarum domus (heros.h) */
hic_manens constans character* BRACHIA[LATERA][IV] = {
    { "upper_arm_l", "arm_l", "wing_l",
        "bracchium_sin" },
    { "upper_arm_r", "arm_r", "wing_r",
        "bracchium_dex" }
};
hic_manens constans character* BRACHIA_INFERIORA[LATERA][II] = {
    { "forearm_l", "antebracchium_sin" },
    { "forearm_r", "antebracchium_dex" }
};
hic_manens constans character* MANUS[LATERA][III] = {
    { "hand_l", "paw_l", "manus_sin" },
    { "hand_r", "paw_r", "manus_dex" }
};
hic_manens constans character* FEMORA[LATERA][III] = {
    { "thigh_l", "leg_l", "crus_sin" },
    { "thigh_r", "leg_r", "crus_dex" }
};
hic_manens constans character* TIBIAE[LATERA][II] = {
    { "shin_l", "tibia_sin" }, { "shin_r", "tibia_dex" }
};
hic_manens constans character* PEDES[LATERA][III] = {
    { "foot_l", "boot_l", "pes_sin" },
    { "foot_r", "boot_r", "pes_dex" }
};
hic_manens constans character* TRUNCI[] = {
    "torso", "chest", "body", "corpus"
};
hic_manens constans character* CAPITA[] = { "head", "neck", "caput" };


/* ==================================================
 * Artus invenire
 * ================================================== */

/* primus nodus cuius titulus in @optiones est, ordine optionum (ossa
 * ante reticula eiusdem tituli stant) */
interior s32
_invenire (
             constans Statua* s,
             constans chorda* tituli,
    constans character* constans* optiones,
                         i32  numerus)
{
    i32 k;
    i32 n;

    per (k = ZEPHYRUM; tituli && k < numerus; k++)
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

/* medium verticum omnium sub nodo, in spatio statuae */
interior b32
_medium_reticuli (
                constans Statua* s,
    constans StereometriaMatrix* q,
                            s32  radix,
             StereometriaVector* medium)
{
    f64 x        = 0.0;
    f64 y        = 0.0;
    f64 z        = 0.0;
    i32 numerus  = ZEPHYRUM;
    i32 n;

    per (n = ZEPHYRUM; n < s->nodorum; n++)
    {
        constans StatuaRete* r;
                        i32  k;

        si (   s->nodi[n].rete < ZEPHYRUM
            || !_sub_nodo(s, (s32)n, radix))
        {
            perge;
        }
        r = &s->retia[s->nodi[n].rete];
        per (k = r->pars_prima; k < r->pars_prima + r->partium; k++)
        {
            i32 j;

            per (j = ZEPHYRUM; j < s->partes[k].indicum; j++)
            {
                constans f32* v = s->positiones + (memoriae_index)III
                    * s->indices[s->partes[k].index_primus + j];
                StereometriaVector w =
                    stereometria_punctum_transformare(
                    q[n], stereometria_vector(v[ZEPHYRUM], v[I], v[II]),
                    NIHIL);

                x += (f64)w.x;
                y += (f64)w.y;
                z += (f64)w.z;
                numerus++;
            }
        }
    }
    si (numerus == ZEPHYRUM)
    {
        redde FALSUM;
    }
    *medium = stereometria_vector((f32)(x / (f64)numerus),
        (f32)(y / (f64)numerus), (f32)(z / (f64)numerus));
    redde VERUM;
}

/* @proximum: os ad quod artus tendit; -1 = medium reticuli */
interior Os
_os (
                constans Statua* s,
    constans StereometriaMatrix* q,
                            s32  nodus,
                            s32  proximum)
{
    StereometriaVector finis;
    StereometriaMatrix m;
                    Os o;

    o.nodus  = -I;
    o.ad     = stereometria_vector(0.0f, -1.0f, 0.0f);
    si (nodus < ZEPHYRUM)
    {
        redde o;
    }
    si (proximum >= ZEPHYRUM && _sub_nodo(s, proximum, nodus))
    {
        finis = _locus(&q[proximum]);
    }
    alioquin si (!_medium_reticuli(s, q, nodus, &finis))
    {
        redde o;
    }
    finis = stereometria_subtrahere(finis, _locus(&q[nodus]));
    si (stereometria_longitudo(finis) < 0.0001f)
    {
        redde o;
    }
    /* in spatium ossis: transposita partis rotationis (scala ossium
     * aequa est) */
    m         = q[nodus];
    o.ad      = stereometria_normalizare(stereometria_vector(
        m.e[ZEPHYRUM] * finis.x + m.e[I] * finis.y + m.e[II] * finis.z,
        m.e[IV] * finis.x + m.e[V] * finis.y + m.e[VI] * finis.z,
        m.e[VIII] * finis.x + m.e[IX] * finis.y + m.e[X] * finis.z));
    o.nodus = nodus;
    redde o;
}

interior f32
_signum (
    f32 v)
{
    redde v > 0.001f ? 1.0f : v < -0.001f ? -1.0f : 0.0f;
}

/* quadrupes: omnis nodus "leg_*" sub quo reticulum est et super quem
 * nullum crus */
interior vacuum
_crura_quadrupedis (
                   UndaPositura* p,
                constans chorda* tituli,
    constans StereometriaMatrix* q)
{
    constans Statua* s = p->statua;
                i32  n;

    per (n = ZEPHYRUM; tituli && n < s->nodorum
        && p->crurum < CRURA_MAXIMA; n++)
    {
        Artus a;
          i32 k;
          b32 sub = FALSUM;

        si (   tituli[n].mensura < V
            || memcmp(tituli[n].datum, "leg_", IV) != ZEPHYRUM)
        {
            perge;
        }
        per (k = ZEPHYRUM; k < p->crurum; k++)
        {
            sub = sub || _sub_nodo(s, (s32)n,
                p->crura[k].superius.nodus);
        }
        memset(&a, ZEPHYRUM, magnitudo(a));
        a.superius        = _os(s, q, (s32)n, -I);
        a.inferius.nodus  = -I;
        a.extremum        = -I;
        a.signum          = _signum(q[n].e[XII]);
        a.ante            = _signum(q[n].e[XIV]);
        /* ossa liberos habent; reticula eiusdem tituli sub ossibus
         * sunt */
        si (!sub && a.superius.nodus >= ZEPHYRUM)
        {
            p->crura[p->crurum++] = a;
        }
    }
    p->quadrupes = p->crurum > ZEPHYRUM;
}

UndaPositura*
unda_positura_creare (
    Piscina* piscina)
{
    UndaPositura* p = (UndaPositura*)piscina_conari_allocare(piscina,
        magnitudo(UndaPositura));

    si (p)
    {
        memset(p, ZEPHYRUM, magnitudo(*p));
        (vacuum)unda_posituram_personae(p, NIHIL, NIHIL);
    }
    redde p;
}

i32
unda_posituram_personae (
       UndaPositura* p,
    constans Statua* statua,
    constans chorda* tituli)
{
    StereometriaMatrix* q        = p->matrices;
                   i32  inventi  = ZEPHYRUM;
                   i32  n;

    p->statua     = statua && statua->nodorum <= UNDA_POSITURAE_NODI
        ? statua : NIHIL;
    p->crurum     = ZEPHYRUM;
    p->quadrupes  = FALSUM;
    p->truncus    = -I;
    p->caput      = -I;
    per (n = ZEPHYRUM; n < LATERA; n++)
    {
        p->brachia[n].superius.nodus = -I;
    }
    si (!p->statua || !tituli)
    {
        redde ZEPHYRUM;
    }
    statua_positura(statua, -I, 0.0f, q);
    p->truncus = _invenire(statua, tituli, TRUNCI,
        (i32)(magnitudo(TRUNCI) / magnitudo(TRUNCI[ZEPHYRUM])));
    p->caput = _invenire(statua, tituli, CAPITA,
        (i32)(magnitudo(CAPITA) / magnitudo(CAPITA[ZEPHYRUM])));
    per (n = ZEPHYRUM; n < LATERA; n++)
    {
          s32 superius  = _invenire(statua, tituli, BRACHIA[n], IV);
          s32 inferius  = _invenire(statua, tituli,
              BRACHIA_INFERIORA[n],
              II);
          s32  extremum  = _invenire(statua, tituli, MANUS[n], III);
        Artus* a         = &p->brachia[n];

        a->superius  = _os(statua, q, superius,
            inferius >= ZEPHYRUM ? inferius : extremum);
        a->inferius = _os(statua, q, inferius, extremum);
        a->extremum = -I;
        a->signum    = superius >= ZEPHYRUM
            ? _signum(q[superius].e[XII]) : 0.0f;
        inventi += a->superius.nodus >= ZEPHYRUM ? I : ZEPHYRUM;
    }
    per (n = ZEPHYRUM; n < LATERA; n++)
    {
          s32  superius  = _invenire(statua, tituli, FEMORA[n], III);
          s32  inferius  = _invenire(statua, tituli, TIBIAE[n], II);
          s32  extremum  = _invenire(statua, tituli, PEDES[n], III);
        Artus* a         = &p->crura[p->crurum];

        a->superius  = _os(statua, q, superius,
            inferius >= ZEPHYRUM ? inferius : extremum);
        a->inferius  = _os(statua, q, inferius, extremum);
        a->extremum  = extremum;
        a->ante      = 0.0f;
        si (a->superius.nodus >= ZEPHYRUM)
        {
            a->signum = _signum(q[superius].e[XII]);
            p->crurum++;
        }
    }
    si (p->crurum == ZEPHYRUM)
    {
        _crura_quadrupedis(p, tituli, q);
    }
    redde inventi + p->crurum;
}

f32
unda_positurae_pondus (
    constans UndaPositura* p)
{
    redde p->pondus;
}


/* ==================================================
 * Gradus
 * ================================================== */

interior f32
_lenire (
    f32 v,
    f32 meta,
    f32 celeritas,
    f32 dt)
{
    redde v + (meta - v)
        * (1.0f - (f32)exp(-(f64)(dt * celeritas)));
}

b32
unda_posituram_gradui (
          UndaPositura* p,
    constans UndaLusor* u,
                   f32  secundae)
{
    si (u->incepit)
    {
        p->ictus  = 0.6f;
        p->aer    = u->volat ? 1.0f : 0.0f;
    }
    si (u->descendit)
    {
        p->ictus = 1.0f;
    }
    si (u->vehitur)
    {
        p->facies  = u->facies;
        p->gyrus   = u->gyrus;
        p->clivus  = u->inclinatio;
    }
    p->tempus   += secundae;
    p->pondus   = _lenire(p->pondus, u->vehitur ? 1.0f : 0.0f,
        u->vehitur ? ORIENS : OCCIDENS, secundae);
    p->aer      = _lenire(p->aer, u->volat ? 1.0f : 0.0f, AERIS_LENITAS,
        secundae);
    p->onus     = _lenire(p->onus, u->vehitur ? u->onus : 0.0f,
        AERIS_LENITAS, secundae);
    p->ictus    = _lenire(p->ictus, 0.0f, ICTUS_LENITAS, secundae);
    p->versura  = _lenire(p->versura, u->vehitur && !u->volat
        ? u->versio : 0.0f, VERSIONIS_LENITAS, secundae);
    si (p->pondus < PONDUS_MINIMUM)
    {
        p->pondus = 0.0f;
    }
    redde p->pondus > 0.0f;
}


/* ==================================================
 * Habitus
 * ================================================== */

/* rotatio per partem @pondus ex directione @a in directionem @b */
interior StereometriaMatrix
_inter_directiones (
    StereometriaVector a,
    StereometriaVector b,
                   f32 pondus)
{
    StereometriaVector axis  = stereometria_crux(a, b);
                   f32 s     = stereometria_longitudo(axis);
                   f32 c     = stereometria_productum(a, b);

    si (s < 0.0001f)
    {
        /* idem, aut contrarium: circa z */
        si (c > 0.0f)
        {
            redde stereometria_identitas();
        }
        axis = stereometria_vector(0.0f, 0.0f, 1.0f);
    }
    redde stereometria_ex_trs(stereometria_vector(0.0f, 0.0f, 0.0f),
        stereometria_quaternio_ex_axe(axis,
            (f32)atan2((f64)s, (f64)c) * pondus),
        stereometria_vector(1.0f, 1.0f, 1.0f));
}

/* os in directionem vertere; -1: nihil. Delta nodi circa cardinem eius
 * fit, post deltam parentis */
interior vacuum
_circa (
          UndaPositura* p,
                   s32  nodus,
    StereometriaMatrix  rotatio)
{
    StereometriaVector c = _locus(&p->matrices[nodus]);

    p->delta[nodus] = stereometria_multiplicare(
        stereometria_translatio(c), stereometria_multiplicare(rotatio,
            stereometria_translatio(stereometria_vector(-c.x, -c.y,
                -c.z))));
}

/* matrices nodorum sub @radice (ipsa inclusa) per deltam eius */
interior vacuum
_applicare (
    UndaPositura* p,
             s32  radix)
{
    i32 n;

    per (n = ZEPHYRUM; n < p->statua->nodorum; n++)
    {
        si (_sub_nodo(p->statua, (s32)n, radix))
        {
            p->matrices[n] = stereometria_multiplicare(p->delta[radix],
                p->matrices[n]);
        }
    }
}

interior vacuum
_os_dirigere (
          UndaPositura* p,
           constans Os* o,
    StereometriaVector  meta,
                   f32  pondus)
{
    StereometriaVector nunc;

    si (o->nodus < ZEPHYRUM)
    {
        redde;
    }
    nunc = stereometria_normalizare(
        stereometria_directionem_transformare(p->matrices[o->nodus],
            o->ad));
    _circa(p, o->nodus, _inter_directiones(nunc,
        stereometria_normalizare(meta), pondus));
    _applicare(p, o->nodus);
}

interior vacuum
_nodum_vertere (
          UndaPositura* p,
                   s32  nodus,
                   f32  circa_y,
                   f32  circa_x)
{
    si (nodus < ZEPHYRUM)
    {
        redde;
    }
    _circa(p, nodus, stereometria_multiplicare(
        stereometria_rotatio_y(circa_y * STEREOMETRIA_PI / 180.0f),
        stereometria_rotatio_x(circa_x * STEREOMETRIA_PI / 180.0f)));
    _applicare(p, nodus);
}

/* pes planus: rotatio data redit, locus novus manet */
interior vacuum
_pedem_planare (
                   UndaPositura* p,
                            s32  nodus,
    constans StereometriaMatrix* data)
{
    StereometriaVector vetus;
    StereometriaVector novus;
                   i32 n;

    si (nodus < ZEPHYRUM)
    {
        redde;
    }
    vetus = _locus(&data[nodus]);
    novus = _locus(&p->matrices[nodus]);
    per (n = ZEPHYRUM; n < p->statua->nodorum; n++)
    {
        si (_sub_nodo(p->statua, (s32)n, nodus))
        {
            p->matrices[n]          = data[n];
            p->matrices[n].e[XII]   += novus.x - vetus.x;
            p->matrices[n].e[XIII]  += novus.y - vetus.y;
            p->matrices[n].e[XIV]   += novus.z - vetus.z;
        }
    }
}

/* pes crurum: extremum, aut finis cruris unici */
interior f32
_altitudo_pedis (
                 constans Artus* a,
    constans StereometriaMatrix* m,
                            f32  longitudo)
{
    StereometriaVector d;

    si (a->extremum >= ZEPHYRUM)
    {
        redde m[a->extremum].e[XIII];
    }
    d = stereometria_normalizare(stereometria_directionem_transformare(
        m[a->superius.nodus], a->superius.ad));
    redde m[a->superius.nodus].e[XIII] + d.y * longitudo;
}

interior StereometriaVector
_inter (
    f32 prius_x,
    f32 prius_y,
    f32 prius_z,
    f32 alter_x,
    f32 alter_y,
    f32 alter_z,
    f32 pars)
{
    redde stereometria_vector(prius_x + (alter_x - prius_x) * pars,
        prius_y + (alter_y - prius_y) * pars, prius_z + (alter_z
            - prius_z) * pars);
}

interior vacuum
_brachia_ponere (
    UndaPositura* p,
             f32  flexus)
{
    i32 n;

    per (n = ZEPHYRUM; n < LATERA; n++)
    {
        constans Artus* a = &p->brachia[n];
                   f32  s = a->signum;
        /* brachium prius in viam (x negativum) tendit; ambo librant */
                   f32 libra =
                       0.14f * (f32)sin((f64)(p->tempus * 2.6f))
                       + 0.06f * (f32)sin((f64)(p->tempus * 5.3f))
                       + 0.35f * p->versura;
                   f32 iactus = 0.25f * (f32)sin((f64)(p->tempus
                       * 15.0f + 2.0f * s));
        StereometriaVector meta = _inter(s, 0.12f + s * libra
            + 0.3f * flexus, s > 0.0f ? -0.25f : 0.2f,
            s * 0.75f, 0.9f + iactus, 0.1f, p->aer);

        _os_dirigere(p, &a->superius, meta, p->pondus);
        meta = _inter(s, 0.3f + s * libra + 0.3f * flexus,
            s > 0.0f ? 0.1f : 0.35f, s * 0.35f, 1.0f, 0.15f - iactus,
            p->aer);
        _os_dirigere(p, &a->inferius, meta, p->pondus);
    }
}

interior vacuum
_crura_ponere (
                   UndaPositura* p,
                            f32  flexus,
    constans StereometriaMatrix* data)
{
    f32 imum = 0.0f;
    i32 n;

    per (n = ZEPHYRUM; n < p->crurum; n++)
    {
          constans Artus* a = &p->crura[n];
                     f32  s = a->signum;
                     f32  iactus = 0.3f * (f32)sin((f64)(p->tempus
                         * 13.0f + 3.0f * (f32)n));
        StereometriaVector meta;
                       f32 longitudo = data[a->superius.nodus].e[XIII];
                       f32 d;

        si (p->quadrupes)
        {
            meta = _inter(s * (0.45f + 0.35f * flexus), -1.0f,
                a->ante * (0.35f + 0.35f * flexus), s * 0.5f, -0.8f,
                a->ante * 0.6f + iactus, p->aer);
        }
        alioquin si (a->inferius.nodus >= ZEPHYRUM)
        {
            meta = _inter(s * (0.62f + 0.4f * flexus),
                -0.8f + 0.3f * flexus, 0.38f + 0.3f * flexus,
                s * 0.4f, -0.7f, 0.45f + iactus, p->aer);
        }
        alioquin
        {
            meta = _inter(s * (0.55f + 0.45f * flexus), -0.85f, 0.05f,
                s * 0.4f, -0.8f, 0.2f + iactus, p->aer);
        }
        _os_dirigere(p, &a->superius, meta, p->pondus);
        meta = _inter(s * 0.12f, -1.0f, -0.3f - 0.35f * flexus,
            s * 0.1f, -0.7f, -0.6f + 0.5f * iactus, p->aer);
        _os_dirigere(p, &a->inferius, meta, p->pondus);
        si (p->aer < 0.5f)
        {
            _pedem_planare(p, a->extremum, data);
        }
        d = _altitudo_pedis(a, p->matrices, longitudo)
            - _altitudo_pedis(a, data, longitudo);
        imum = n == ZEPHYRUM || d < imum ? d : imum;
    }
    /* pedes infimi in terra manent: corpus subsidit */
    per (n = ZEPHYRUM; n < p->statua->nodorum; n++)
    {
        p->matrices[n].e[XIII] -= imum;
    }
}

vacuum
unda_posituram_locare (
          UndaPositura* p,
    constans UndaLusor* u,
          StatuaLocata* locata)
{
    StereometriaVector pes;
    StereometriaMatrix m;
                   f32 versio;
                   f32 gradus  = STEREOMETRIA_PI / 180.0f;
                   f32 w       = p->pondus;

    (vacuum)u;
    si (w <= 0.0f)
    {
        redde;
    }
    si (p->statua && p->statua == locata->statua && locata->matrices)
    {
        f32 arduum  = p->clivus > 45.0f ? (p->clivus - 45.0f) / 45.0f
            : 0.0f;
        f32 flexus  = 0.15f * p->versura * p->versura + 0.35f * arduum
            + 0.9f * p->ictus + 0.8f * p->onus
            + 0.05f * (f32)sin((f64)(p->tempus * 3.1f));
        f32 nutus   = 3.0f * (f32)sin((f64)(p->tempus * 2.1f));

        flexus = flexus > 1.0f ? 1.0f : flexus;
        memcpy(p->matrices, locata->matrices, p->statua->nodorum
            * magnitudo(StereometriaMatrix));
        si (!p->quadrupes)
        {
            /* truncus sine capite (fungus): pileus totus nutaret */
            f32 pars = p->caput < ZEPHYRUM ? 0.35f : 1.0f;

            _nodum_vertere(p, p->truncus, w * (-14.0f + nutus),
                w * pars * ((8.0f + 22.0f * flexus) * (1.0f - p->aer)
                    - 12.0f * p->aer));
            _nodum_vertere(p, p->caput, w * (-46.0f + nutus),
                w * (-6.0f * (1.0f - p->aer) + 14.0f * p->aer));
        }
        _brachia_ponere(p, flexus);
        _crura_ponere(p, flexus, locata->matrices);
        locata->matrices = p->matrices;
        locata->sphaerae = NIHIL;
    }
    /* corpus totum circa pedes: columna translationis locationis */
    versio  = (p->quadrupes ? VERSIO_QUADRUPEDIS : VERSIO_BIPEDIS) * w;
    pes     = _locus(&locata->locatio);
    m = stereometria_multiplicare(
        stereometria_rotatio_y(p->facies * gradus),
        stereometria_rotatio_x(-w * gradus * (
            unda_lusor_clivus_standi(p->clivus)
            * (1.0f - 0.6f * p->aer) + PRONUM)));
    m = stereometria_multiplicare(m, stereometria_ex_trs(
        stereometria_vector(0.0f, 0.0f, 0.0f),
        stereometria_quaternio_ex_axe(
            stereometria_vector(0.0f, 0.0f, 1.0f),
            -w * gradus * VERSURAE_CLIVUS * p->versura),
        stereometria_vector(1.0f, 1.0f, 1.0f)));
    m = stereometria_multiplicare(m,
        stereometria_rotatio_y((versio + w * p->gyrus - p->facies)
            * gradus));
    m = stereometria_multiplicare(stereometria_translatio(pes),
        stereometria_multiplicare(m, stereometria_translatio(
            stereometria_vector(-pes.x, -pes.y, -pes.z))));
    locata->locatio = stereometria_multiplicare(m, locata->locatio);
}
