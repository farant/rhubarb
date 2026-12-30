/* aliger_statua.c - vide aliger_statua.h */

#include "aliger_statua.h"

#include <math.h>
#include <string.h>

#define NODI_MAXIMI      CCLVI
#define SCALA            2.1f
#define NUTUS            0.10f     /* unitates: corpus cum alis */
#define IN_RADIANTES          (STEREOMETRIA_PI / 180.0f)
/* mensurae statuae, in unitatibus eius */
#define ALAE_CARDO_X     0.08f
#define ALAE_CARDO_Y     0.72f
#define CAPUT_Y          0.62f     /* cardo ansarum */
#define CAPUT_Z          0.34f
#define CAPITIS_CLIVUS   -20.0f
#define PEDALIUM_Y       0.24f
#define PEDALIUM_Z       0.10f
#define CAUDAE_Y         0.55f
#define CAUDAE_Z         -0.15f
#define SELLA_Y          0.56f
#define SELLA_Z          0.09f
#define ANSA_X           0.17f
#define ANSA_Y           0.70f
#define ANSA_Z           0.25f
#define MEDIUM_Y         0.5f      /* circa hoc in aere inclinatur */
/* motus */
#define ALAE_SURSUM      24.0f
#define ALAE_DEORSUM     40.0f
#define ALAE_TORSIO      11.0f
#define ALAE_TREMOR      1.2f
#define ALAE_VERSURA     6.0f
#define ANSAE_VERSIO     20.0f
#define CAUDAE_TORSIO    14.0f
#define CAUDAE_CLIVUS    0.45f     /* per gradum differentiae prorae */
#define AERIS_LENITAS    6.0f

nomen enumeratio {
    PARS_FIXA = ZEPHYRUM,
    PARS_ALA,
    PARS_FILUM,
    PARS_ANSA,          /* cum ansis vertitur */
    PARS_ROTA_PRIOR,
    PARS_ROTA_POSTERIOR,
    PARS_ROTULA,        /* dentata, cum pedalibus */
    PARS_BRACCHIOLUM,   /* pedalium */
    PARS_PEDALE,
    PARS_CAUDA
} ParsGenus;

nomen structura {
             ParsGenus genus;
                   i32 latus;        /* 0 = +x, 1 = -x */
    StereometriaVector radix;        /* fili */
    StereometriaVector finis;
} Pars;

structura AligerStatua {
    constans Statua* statua;
               Pars  partes[NODI_MAXIMI];
 StereometriaMatrix  quies[NODI_MAXIMI];
 StereometriaMatrix  matrices[NODI_MAXIMI];
 StereometriaMatrix  corpus;         /* rotatio et locus */
                f32  aer;
                f32  cauda;          /* gradus lenitus */
                f32  prora_prior;
                f32  tempus;
                f32  pedale;
                f32  versio_ansarum;
                f32  vis;
};

hic_manens constans structura {
    constans character* initium;
             ParsGenus  genus;
} TITULI[] = {
    { "wing_pivot_box", PARS_FIXA },
    { "wing_", PARS_ALA },
    { "rig_", PARS_FILUM },
    { "front_wheel", PARS_ROTA_PRIOR },
    { "front_axle", PARS_ANSA },
    { "front_fork", PARS_ANSA },
    { "head_tube", PARS_ANSA },
    { "handlebar", PARS_ANSA },
    { "rear_wheel", PARS_ROTA_POSTERIOR },
    { "rear_sprocket", PARS_ROTA_POSTERIOR },
    { "crank_gear", PARS_ROTULA },
    { "pedal_arm", PARS_BRACCHIOLUM },
    { "pedal", PARS_PEDALE },
    { "tail_", PARS_CAUDA }
};

interior b32
_incipit (
                chorda  t,
    constans character* initium)
{
    i32 n = (i32)strlen(initium);

    redde t.mensura >= n && memcmp(t.datum, initium, (size_t)n)
        == ZEPHYRUM;
}

/* fines fili: medium verticum quarum |x| minimum aut maximum est */
interior vacuum
_filum_metiri (
                constans Statua* s,
    constans StereometriaMatrix* m,
                            s32  rete,
                           Pars* pars)
{
    f32 minimus = 1000.0f;
    f32 maximus = -1000.0f;
    f32 numeri[II];
    i32 gradus;
    i32 k;
    i32 j;

    numeri[ZEPHYRUM]  = 0.0f;
    numeri[I]         = 0.0f;
    pars->radix       = stereometria_vector(0.0f, 0.0f, 0.0f);
    pars->finis       = pars->radix;
    si (rete < ZEPHYRUM)
    {
        redde;
    }
    per (gradus = ZEPHYRUM; gradus < II; gradus++)
    {
        constans StatuaRete* r = &s->retia[rete];

        per (k = r->pars_prima; k < r->pars_prima + r->partium; k++)
        {
            per (j = ZEPHYRUM; j < s->partes[k].indicum; j++)
            {
                constans f32* v = s->positiones + (memoriae_index)III
                    * s->indices[s->partes[k].index_primus + j];
                StereometriaVector w =
                    stereometria_punctum_transformare(*m,
                        stereometria_vector(v[ZEPHYRUM], v[I], v[II]),
                        NIHIL);
                f32 x = w.x < 0.0f ? -w.x : w.x;

                si (gradus == ZEPHYRUM)
                {
                    minimus = x < minimus ? x : minimus;
                    maximus = x > maximus ? x : maximus;
                }
                alioquin si (x < minimus + 0.02f)
                {
                    pars->radix = stereometria_addere(pars->radix, w);
                    numeri[ZEPHYRUM] += 1.0f;
                }
                alioquin si (x > maximus - 0.02f)
                {
                    pars->finis  = stereometria_addere(pars->finis, w);
                    numeri[I]    += 1.0f;
                }
            }
        }
    }
    si (numeri[ZEPHYRUM] > 0.0f && numeri[I] > 0.0f)
    {
        pars->radix = stereometria_scalare(pars->radix,
            1.0f / numeri[ZEPHYRUM]);
        pars->finis = stereometria_scalare(pars->finis,
            1.0f / numeri[I]);
    }
    alioquin
    {
        pars->genus = PARS_FIXA;
    }
}

AligerStatua*
aliger_statuam_creare (
             Piscina* piscina,
     constans Statua* statua,
     constans chorda* tituli)
{
    AligerStatua* p;
             i32  n;
             i32  k;

    si (   !statua || !tituli || statua->nodorum > NODI_MAXIMI)
    {
        redde NIHIL;
    }
    p = (AligerStatua*)piscina_conari_allocare(piscina,
        magnitudo(AligerStatua));
    si (!p)
    {
        redde NIHIL;
    }
    memset(p, ZEPHYRUM, magnitudo(*p));
    p->statua = statua;
    p->corpus = stereometria_identitas();
    statua_positura(statua, -I, 0.0f, p->quies);
    per (n = ZEPHYRUM; n < statua->nodorum; n++)
    {
          Pars* pars  = &p->partes[n];
        chorda  t     = tituli[n];

        /* "titulus~x": speculum, latus x negativum */
        pars->latus = t.mensura > II && t.datum[t.mensura - II] == '~'
            ? I : ZEPHYRUM;
        per (k = ZEPHYRUM; k < (i32)(magnitudo(TITULI)
            / magnitudo(TITULI[ZEPHYRUM])); k++)
        {
            si (_incipit(t, TITULI[k].initium))
            {
                pars->genus = TITULI[k].genus;
                frange;
            }
        }
        si (pars->genus == PARS_FILUM)
        {
            _filum_metiri(statua, &p->quies[n], statua->nodi[n].rete,
                pars);
        }
    }
    redde p;
}

interior f32
_pars_lenis (
    f32 celeritas,
    f32 dt)
{
    redde 1.0f - (f32)exp(-(f64)(celeritas * dt));
}

vacuum
aliger_statuam_gradui (
       AligerStatua* p,
    constans Aliger* a,
                f32  secundae)
{
    f32 meta;

    si (!(secundae > 0.0f))
    {
        redde;
    }
    p->tempus  += secundae;
    p->aer     += ((a->volat ? 1.0f : 0.0f) - p->aer)
        * _pars_lenis(AERIS_LENITAS, secundae);
    /* cauda proram praecedit */
    meta = a->volat ? (a->prora - p->prora_prior) / secundae
        * CAUDAE_CLIVUS : 0.0f;
    meta = meta > 22.0f ? 22.0f : meta < -22.0f ? -22.0f : meta;
    p->cauda += (meta - p->cauda) * _pars_lenis(8.0f, secundae);
    p->prora_prior = a->prora;
}


/* ==================================================
 * Matrices partium
 * ================================================== */

interior StereometriaMatrix
_circa (
    StereometriaVector cardo,
    StereometriaVector axis,
                   f32 gradus)
{
    redde stereometria_multiplicare(stereometria_translatio(cardo),
        stereometria_multiplicare(stereometria_ex_trs(
            stereometria_vector(0.0f, 0.0f, 0.0f),
            stereometria_quaternio_ex_axe(axis, gradus * IN_RADIANTES),
            stereometria_vector(1.0f, 1.0f, 1.0f)),
            stereometria_translatio(stereometria_vector(-cardo.x,
                -cardo.y, -cardo.z))));
}

/* ala: sursum positiva, eadem in utroque latere */
interior StereometriaMatrix
_ala (
    constans AligerStatua* p,
          constans Aliger* a,
                      i32  latus)
{
                   f64 phasis;
                   f32 unda;
                   f32 signum;
                   f32 sursum;
                   f32 torsio;
    StereometriaVector cardo;

    phasis  = (f64)(2.0f * STEREOMETRIA_PI * a->ictus);
    unda    = (f32)cos(phasis);
    signum  = latus == ZEPHYRUM ? 1.0f : -1.0f;
    cardo   = stereometria_vector(signum * ALAE_CARDO_X, ALAE_CARDO_Y,
        0.0f);

    sursum = a->alarum_vis * (unda > 0.0f ? ALAE_SURSUM * unda
        : ALAE_DEORSUM * unda);
    /* labens: aura leviter tremit; in versura ala interior cadit */
    sursum += p->aer * (1.0f - a->alarum_vis) * ALAE_TREMOR
        * (f32)sin((f64)(p->tempus * 5.0f + (f32)latus));
    sursum += p->aer * a->latus * ALAE_VERSURA * signum;
    /* deorsum iens frontem demittit */
    torsio = a->alarum_vis * ALAE_TORSIO * (f32)sin(phasis);
    redde stereometria_multiplicare(
        _circa(cardo, stereometria_vector(0.0f, 0.0f, 1.0f),
            signum * sursum),
        _circa(cardo, stereometria_vector(1.0f, 0.0f, 0.0f), torsio));
}

/* filum: radix manet, finis alam sequitur; medium lineare */
interior StereometriaMatrix
_filum (
                  constans Pars* f,
    constans StereometriaMatrix* ala)
{
    StereometriaVector prius  = stereometria_subtrahere(f->finis,
        f->radix);
    StereometriaVector novum  = stereometria_subtrahere(
        stereometria_punctum_transformare(*ala, f->finis, NIHIL),
        f->radix);
    StereometriaVector d = stereometria_subtrahere(novum, prius);
    StereometriaMatrix m = stereometria_identitas();
                   f32 q = stereometria_productum(prius, prius);

    si (q < 0.0001f)
    {
        redde m;
    }
    /* m = I + d * prius^T / |prius|^2: prius in novum fert, quod
     * filo transversum est manet */
    m.e[ZEPHYRUM]  += d.x * prius.x / q;
    m.e[I]         += d.y * prius.x / q;
    m.e[II]        += d.z * prius.x / q;
    m.e[IV]        += d.x * prius.y / q;
    m.e[V]         += d.y * prius.y / q;
    m.e[VI]        += d.z * prius.y / q;
    m.e[VIII]      += d.x * prius.z / q;
    m.e[IX]        += d.y * prius.z / q;
    m.e[X]         += d.z * prius.z / q;
    redde stereometria_multiplicare(stereometria_translatio(f->radix),
        stereometria_multiplicare(m, stereometria_translatio(
            stereometria_vector(-f->radix.x, -f->radix.y,
                -f->radix.z))));
}

interior StereometriaMatrix
_ansae (
    f32 versio)
{
    StereometriaVector axis = stereometria_vector(0.0f,
        (f32)cos((f64)(CAPITIS_CLIVUS * IN_RADIANTES)),
        (f32)sin((f64)(CAPITIS_CLIVUS * IN_RADIANTES)));

    redde _circa(stereometria_vector(0.0f, CAPUT_Y, CAPUT_Z), axis,
        versio);
}

/* ubi pedale @latus nunc sit: crura contraria */
interior StereometriaVector
_pedale (
    constans AligerStatua* p,
                      i32  latus)
{
    f64 r = (f64)((p->pedale + (latus == ZEPHYRUM ? 0.0f : 180.0f))
        * IN_RADIANTES);
    f32 y = -0.07f;
    f32 z = 0.02f;

    redde stereometria_vector(latus == ZEPHYRUM ? 0.12f : -0.12f,
        PEDALIUM_Y + y * (f32)cos(r) - z * (f32)sin(r),
        PEDALIUM_Z + y * (f32)sin(r) + z * (f32)cos(r));
}

interior vacuum
_partes_ponere (
       AligerStatua* p,
    constans Aliger* a)
{
    StereometriaMatrix alae[II];
    StereometriaMatrix ansae   = _ansae(p->versio_ansarum);
    StereometriaVector axis_x  = stereometria_vector(1.0f, 0.0f, 0.0f);
                   f32 rotae   = a->rotae / SCALA;
                   i32 n;

    alae[ZEPHYRUM]  = _ala(p, a, ZEPHYRUM);
    alae[I]         = _ala(p, a, I);
    per (n = ZEPHYRUM; n < p->statua->nodorum; n++)
    {
             constans Pars* f = &p->partes[n];
        StereometriaMatrix  m = stereometria_identitas();
        StereometriaVector  locus  = stereometria_vector(
            p->quies[n].e[XII], p->quies[n].e[XIII],
            p->quies[n].e[XIV]);

        commutatio (f->genus)
        {
            casus PARS_ALA:
                m = alae[f->latus];
                frange;
            casus PARS_FILUM:
                m = _filum(f, &alae[f->latus]);
                frange;
            casus PARS_ANSA:
                m = ansae;
                frange;
            casus PARS_ROTA_PRIOR:
                m = stereometria_multiplicare(ansae, _circa(locus,
                    axis_x, (f32)fmod((f64)(rotae / 0.14f), 6.283185307)
                        / IN_RADIANTES));
                frange;
            casus PARS_ROTA_POSTERIOR:
                m = _circa(locus, axis_x, (f32)fmod((f64)(rotae
                    / 0.21f), 6.283185307) / IN_RADIANTES);
                frange;
            casus PARS_ROTULA:
                m = _circa(locus, axis_x, p->pedale);
                frange;
            casus PARS_BRACCHIOLUM:
                m = _circa(stereometria_vector(0.0f, PEDALIUM_Y,
                    PEDALIUM_Z), axis_x, p->pedale
                    + (f->latus == ZEPHYRUM ? 0.0f : 180.0f));
                frange;
            casus PARS_PEDALE:
                m = stereometria_translatio(stereometria_subtrahere(
                    _pedale(p, f->latus), locus));
                frange;
            casus PARS_CAUDA:
                m = stereometria_multiplicare(
                    _circa(stereometria_vector(0.0f, CAUDAE_Y,
                        CAUDAE_Z), axis_x, p->cauda),
                    _circa(stereometria_vector(0.0f, CAUDAE_Y, 0.0f),
                        stereometria_vector(0.0f, 0.0f, 1.0f),
                        a->latus * CAUDAE_TORSIO));
                frange;
            casus PARS_FIXA:
            ordinarius:
                frange;
        }
        p->matrices[n] = stereometria_multiplicare(m, p->quies[n]);
    }
}

vacuum
aliger_statuam_locare (
       AligerStatua* p,
    constans Aliger* a,
                f32  y,
       StatuaLocata* locata)
{
                   f32 medium = MEDIUM_Y * SCALA * p->aer;
    StereometriaMatrix m;

    p->pedale          = a->pedale;
    p->vis             = a->quatit ? 1.0f : a->alarum_vis;
    p->versio_ansarum  = -a->latus * ANSAE_VERSIO;
    _partes_ponere(p, a);
    /* ictus deorsum corpus tollit: in pictura sola, via aequabilis */
    y -= NUTUS * p->aer * a->alarum_vis
        * (f32)cos((f64)(2.0f * STEREOMETRIA_PI * a->ictus));
    /* rotatio dextra: -x descendit; prora sursum: circa x negative */
    m = stereometria_multiplicare(
        stereometria_rotatio_y(a->facies * IN_RADIANTES),
        stereometria_rotatio_x(-a->prora * IN_RADIANTES));
    m = stereometria_multiplicare(m, _circa(
        stereometria_vector(0.0f, 0.0f, 0.0f),
        stereometria_vector(0.0f, 0.0f, 1.0f), a->volutatio));
    m = stereometria_multiplicare(m, stereometria_translatio(
        stereometria_vector(0.0f, -medium, 0.0f)));
    p->corpus = stereometria_multiplicare(stereometria_translatio(
        stereometria_vector(a->x, y + medium, a->z)), m);

    memset(locata, ZEPHYRUM, magnitudo(*locata));
    locata->statua    = p->statua;
    locata->matrices  = p->matrices;
    locata->locatio   = stereometria_multiplicare(p->corpus,
        stereometria_ex_trs(stereometria_vector(0.0f, 0.0f, 0.0f),
            stereometria_quaternio_identitas(),
            stereometria_vector(SCALA, SCALA, SCALA)));
}

interior StereometriaVector
_in_mundo (
    constans AligerStatua* p,
       StereometriaVector  v)
{
    redde stereometria_punctum_transformare(p->corpus,
        stereometria_scalare(v, SCALA), NIHIL);
}

vacuum
aliger_statuae_sedes (
    constans AligerStatua* p,
              SessorSedes* sedes)
{
    StereometriaMatrix ansae = _ansae(p->versio_ansarum);
                   i32 k;

    sedes->vehiculum  = p->corpus;
    sedes->sella      = _in_mundo(p, stereometria_vector(0.0f, SELLA_Y,
        SELLA_Z));
    per (k = ZEPHYRUM; k < II; k++)
    {
        StereometriaVector pes = _pedale(p, k);

        pes.y            += 0.02f;
        sedes->pedes[k]  = _in_mundo(p, pes);
        sedes->manus[k]  = _in_mundo(p,
            stereometria_punctum_transformare(ansae,
                stereometria_vector(k == ZEPHYRUM ? ANSA_X : -ANSA_X,
                    ANSA_Y, ANSA_Z), NIHIL));
    }
    sedes->pronum  = 8.0f + 6.0f * p->vis;
    sedes->nutus   = 5.0f * p->vis * (f32)sin((f64)(p->pedale
        * IN_RADIANTES));
}
