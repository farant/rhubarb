/* harena_hypogeum_pictura.c - vide harena_hypogeum_pictura.h */

#include "harena_hypogeum_pictura.h"
#include "fauces_pictura.h"
#include "partes_hypogei.h"
#include "sors.h"
#include "statua_structor.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define PI                3.14159265f
#define OCULI_GYRUS       45.0f     /* idem ac harena_pictura.c */
#define SOLA_VARIA        III
#define MURI_VARII        III
#define PALLIA            VI        /* themata, colore bis */
#define MURI_ALTITUDO     1.5f
#define MURI_IMUM         (-1.0f)   /* infra tesseras */
#define DEMISSIO          1.15f     /* murus propinquus: 0.35 manet */
#define DEMISSIO_GRADUS   0.14f
#define MURI_LONGITUDO    44        /* quartae: angulos columnae tenent */
#define MURI_CURTI        14        /* quartae: ab ostio ad angulum */
#define MURI_CURTI_MEDIUM 3.75f
#define SOLI_IMUM         (-10)     /* quartae */
#define PULPITI_IMUM      (-18)     /* quartae: HIATUS_IMUM */
#define MOLIS_VISAE       5         /* quartae: humilior quam capsa */
#define THEMATA           III       /* cella, cisterna, caverna */
#define ORNATUS_VARII     VIII      /* ad muros, sine corpore */
#define PORTAE_LAPSUS     1.9f
#define PORTAE_TEMPUS     0.7f
#define RUDERUM_ORTUS     1.6f      /* secundae quibus tolluntur */
#define FORMAE_PARTIUM    512       /* mensurae et pallia diversa */
#define HIATUS_IMUM       (-4.5f)
#define LACUS_COLUMNAE    8         /* cellae: craticula cum margine */
#define LACUS_ORDINES     7
#define LACUS_LATUS       12.0f
#define LACUS_VARII       III
#define ANULI_MENSURAE    X         /* formae, minima ad maximam */
#define ANULORUM_LOCI     IV
#define ANULORUM_GRADUS   66        /* vita anuli */
#define COLUMNAE_DEMERSIO 0.62f     /* bases sub aqua latent */
#define COLUMNAE_X        (HYPOGEUM_COLUMNAE + I)
#define COLUMNAE_Z        (HYPOGEUM_ORDINES + I)

/* cella, cisterna, caverna; deinde eaedem colore altero */
hic_manens constans f32 COLORES[PALLIA][III] = {
    { 0.62f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f },
    { 1.0f, 0.72f, 1.25f },
    { 0.84f, 0.94f, 1.0f },
    { 1.0f, 0.95f, 0.85f }
};

hic_manens constans PartesThema THEMA_PARTIUM[THEMATA] = {
    PARTES_CELLA, PARTES_CISTERNA, PARTES_CAVERNA
};

nomen structura {
        constans Statua* statua;
     StereometriaMatrix* matrices;
} Forma;

/* pars cubiculi iam structa: genus, mensura, pallium eadem */
nomen structura {
    HypogeumPars pars;            /* sine loco */
             i32 pallium;
           Forma forma;
} FormaPartis;

/* varietas index ipse est: paria et imparia colore differunt */
hic_manens constans PartisGenus ORNATUS[THEMATA][ORNATUS_VARII] = {
    { PARS_FUNGI, PARS_FUNGI, PARS_CRYSTALLI, PARS_CRYSTALLI,
        PARS_FILICES, PARS_FILICES, PARS_OSSA, PARS_RUDERA },
    { PARS_AMPHORAE, PARS_AMPHORAE, PARS_FILICES, PARS_FILICES,
        PARS_RUDERA, PARS_OSSA, PARS_CRYSTALLI, PARS_FUNGI },
    { PARS_FUNGI, PARS_FUNGI, PARS_CRYSTALLI, PARS_CRYSTALLI,
        PARS_FILICES, PARS_FILICES, PARS_OSSA, PARS_RUDERA }
};

nomen structura {
    f32 x;
    f32 z;
    i32 gradus;                   /* residui; 0: vacat */
} AnulusAquae;

structura HarenaHypogeumPictura {
                    Piscina* piscina;
                      Forma  fundus;
                      Forma  sola[PALLIA][SOLA_VARIA];
                      Forma  demersum[PALLIA];
                      Forma  muri[THEMATA][MURI_VARII];
                      Forma  muri_curti[THEMATA][II];
                      Forma  ostium[THEMATA];
                      Forma  columna[THEMATA];
                      Forma  soli_partes[THEMATA][II]; /* circa foramen */
                      Forma  lacus[LACUS_VARII];
                      Forma  micae;              /* lux in aqua */
                      Forma  nymphaeae[II];
                      Forma  columnae_lacus[II]; /* integra, fracta */
                      Forma  ornatus[THEMATA][ORNATUS_VARII];
                      Forma  lucernae;
                      Forma  lucernae_ostii;
                      Forma  porta;
                      Forma  clavis;
                      Forma  scala;
                      Forma  trochlea;
                      Forma  corbis;
                      Forma  rudera;
                      Forma  ara[THEMATA];
                      Forma  arae_lux;
                      Forma  arca;
                      Forma  arca_aperta;
                      Forma  amuletum;
                      Forma  dolium;
                      Forma  dolium_ardens;
                      Forma  scintilla;
                FormaPartis  partes[FORMAE_PARTIUM];
                        i32  partium;
                      Forma  anuli[ANULI_MENSURAE];
                AnulusAquae  anuli_vivi[ANULORUM_LOCI];
                        i32  anulus_proximus;
    constans HarenaHypogeum* h;
                        f32  demissi[HARENA_HYPOGEUM_MURI];
                        f32  axis_x;        /* signum: ab oculo */
                        f32  axis_z;
};


/* ==================================================
 * Formae
 * ================================================== */

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}

interior b32
_formare (
    Piscina* piscina,
     Statua* statua,
      Forma* forma)
{
    si (!statua)
    {
        redde FALSUM;
    }
    forma->statua    = statua;
    forma->matrices  = (StereometriaMatrix*)piscina_allocare_ordinatum(
        piscina, statua->nodorum * magnitudo(StereometriaMatrix), VIII);
    si (!forma->matrices)
    {
        redde FALSUM;
    }
    statua_positura(statua, -I, 0.0f, forma->matrices);
    redde VERUM;
}

interior b32
_finire (
           Piscina* piscina,
    StatuaStructor* s,
             Forma* forma)
{
    redde _formare(piscina, statua_structor_finire(s), forma);
}

interior i32
_thema (
    i32 pallium)
{
    redde pallium % THEMATA;
}

/* themata per sola quae DESUPER videntur vertuntur: e ternis solis
 * secundum a latere luditur (harena_descensus) et numerum non mutat.
 * Ergo I cella, III cisterna, IV caverna, VI cella ... */
interior i32
_pallium (
    constans HarenaHypogeum* h)
{
    i32 index = h->solum.profunditas > ZEPHYRUM
        ? (i32)(h->solum.profunditas - I) : ZEPHYRUM;

    redde (index / III * II + (index % III ? I : ZEPHYRUM)) % PALLIA;
}

interior b32
_aquosum (
    i32 pallium)
{
    redde THEMA_PARTIUM[_thema(pallium)] == PARTES_CISTERNA;
}

/* ex partes_hypogei; mensurae in quartis */
interior b32
_ex_partibus (
    HarenaHypogeumPictura* p,
                      i32  thema,
              PartisGenus  genus,
                      i32  longitudo,
                      i32  latitudo,
                      s32  imum,
                      s32  summum,
                      i32  varietas,
                    Forma* forma)
{
    PartisForma  f = partes_hypogei_forma(genus);
         Statua* statua;

    f.longitudo  = longitudo;
    f.latitudo   = latitudo;
    f.imum       = imum;
    f.summum     = summum;
    f.varietas   = varietas;
    statua       = partes_hypogei_struere(p->piscina,
        THEMA_PARTIUM[thema], &f);
    si (statua && (genus == PARS_SOLUM || genus == PARS_AQUA))
    {
        /* lusor qui foramen est (harena_fauces.h): puteus et per
         * aquam infra solum patet */
        fauces_solum_aperire(statua);
    }
    redde _formare(p->piscina, statua, forma);
}

/* materia quae ipsa lucet: post finem ponitur */
interior vacuum
_accendere (
    Forma* forma,
      s32  materia)
{
    forma->statua->materiae[materia].emissiva = VERUM;
}

/* vertices communes, colores materiarum multiplicati */
interior b32
_pallium_dare (
           Piscina* piscina,
    constans Forma* prima,
             Forma* nova,
      constans f32* color)
{
    Statua* s = (Statua*)piscina_allocare_ordinatum(piscina,
        magnitudo(*s), VIII);
       i32 k;
       i32 j;

    si (!s)
    {
        redde FALSUM;
    }
    *s           = *prima->statua;
    s->materiae  = (StatuaMateria*)piscina_allocare_ordinatum(piscina,
        s->materiarum * magnitudo(StatuaMateria), VIII);
    si (!s->materiae)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < s->materiarum; k++)
    {
        s->materiae[k] = prima->statua->materiae[k];
        per (j = ZEPHYRUM; j < III && !s->materiae[k].emissiva; j++)
        {
            s->materiae[k].color[j] *= color[j];
        }
    }
    nova->statua    = s;
    nova->matrices  = prima->matrices;
    redde VERUM;
}

interior vacuum
_colores (
    StatuaStructor* s,
              Sors* sors,
               s32* materiae,
               i32  numerus,
               f32  r,
               f32  g,
               f32  b)
{
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        f32 u = 0.86f + sors_f32(sors) * 0.28f;

        materiae[k] = statua_structor_materia(s, r * u, g * u, b * u,
            FALSUM);
    }
}

/* solum circa scalam deorsum; caverna tesseras suas aliunde habet */
interior b32
_solum_struere (
    HarenaHypogeumPictura* p,
                    Forma* forma,
                      i32  semen,
                      b32  tessellatum)
{
    StatuaStructor* s = statua_structor_creare(p->piscina);
              Sors  sors;
               s32  solum[VI];
               s32  lapis[II];
               s32  filum;
               s32  imum;
               i32  k;
               s32  x;
               s32  z;

    sors_seminare(&sors, (i64)semen, ZEPHYRUM);
    _colores(s, &sors, solum, VI, 74.0f, 92.0f, 100.0f);
    _colores(s, &sors, lapis, II, 112.0f, 122.0f, 138.0f);
    filum  = statua_structor_materia(s, 96.0f, 214.0f, 226.0f, FALSUM);
    imum   = statua_structor_materia(s, 14.0f, 20.0f, 28.0f, FALSUM);
    per (z = -VI; tessellatum && z < VI; z++)
    {
        per (x = -VI; x < VI; x++)
        {
            f32 h = sors_f32(&sors) * 0.03f;

            si (x >= -I && x < I && z >= -I && z < I)
            {
                perge;
            }
            statua_structor_capsa(s, solum[sors_intra(&sors, VI)],
                _v((f32)x + 0.5f, -0.2f, (f32)z + 0.5f),
                _v(0.95f, 0.17f + h, 0.95f));
        }
    }
    /* gradus ab oculo recedentes descendunt */
    per (k = ZEPHYRUM; k < IV; k++)
    {
        statua_structor_capsa(s, lapis[k % II], _v(0.0f, -1.4f,
            p->axis_z * ((f32)k * 0.5f - 0.75f)), _v(2.0f,
            1.15f - (f32)k * 0.28f, 0.5f));
    }
    statua_structor_capsa(s, imum, _v(0.0f, -1.4f,
        p->axis_z * 1.02f), _v(2.0f, 1.2f, 0.04f));
    statua_structor_capsa(s, imum, _v(p->axis_x * 1.02f, -1.4f,
        0.0f), _v(0.04f, 1.2f, 2.0f));
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 a = k % II ? 1.12f : -1.12f;
        f32 b = k / II ? 1.12f : -1.12f;

        statua_structor_capsa(s, lapis[I], _v(a, 0.0f, b),
            _v(0.28f, 0.42f, 0.28f));
        statua_structor_gleba(s, filum, _v(a, 0.55f, b),
            _v(0.12f, 0.16f, 0.12f), 0.1f, k + I);
    }
    /* rimae lucentes a foramine */
    per (k = ZEPHYRUM; k < X; k++)
    {
        f32 angulus  = (f32)k * 0.628f + sors_f32(&sors) * 0.4f;
        f32 radius   = 1.7f;
        i32 j;

        per (j = ZEPHYRUM; j < IV; j++)
        {
            f32 l = 0.35f + sors_f32(&sors) * 0.3f;

            statua_structor_capsa(s, filum, _v(radius
                * (f32)cos((f64)angulus), -0.02f, radius
                * (f32)sin((f64)angulus)), _v(j % II ? l : 0.05f,
                0.045f, j % II ? 0.05f : l));
            radius   += l * 0.8f;
            angulus  += (sors_f32(&sors) - 0.5f) * 0.35f;
        }
    }
    si (!_finire(p->piscina, s, forma))
    {
        redde FALSUM;
    }
    _accendere(forma, filum);
    redde VERUM;
}

/* lucernae a latere +z muri */
interior b32
_lucernas_struere (
    HarenaHypogeumPictura* p,
                    Forma* forma,
                      f32  distantia)
{
    StatuaStructor* s = statua_structor_creare(p->piscina);
               s32  ferrum = statua_structor_materia(s, 70.0f, 78.0f,
                   92.0f, FALSUM);
               s32 lux = statua_structor_materia(s, 255.0f, 196.0f,
                   110.0f, FALSUM);
               i32 k;

    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 u = k ? distantia : -distantia;

        statua_structor_capsa(s, ferrum, _v(u, 0.75f, 0.62f),
            _v(0.3f, 0.12f, 0.3f));
        statua_structor_gleba(s, lux, _v(u, 1.05f, 0.62f),
            _v(0.13f, 0.2f, 0.13f), 0.15f, k + I);
    }
    si (!_finire(p->piscina, s, forma))
    {
        redde FALSUM;
    }
    _accendere(forma, lux);
    redde VERUM;
}

interior b32
_res_struere (
    HarenaHypogeumPictura* p)
{
    StatuaStructor* s;
               s32  a;
               s32  b;
               s32  c;
               i32  k;

    /* fundus: obscurum late circum */
    s = statua_structor_creare(p->piscina);
    a = statua_structor_materia(s, 22.0f, 34.0f, 42.0f, FALSUM);
    statua_structor_capsa(s, a, _v(0.0f, HIATUS_IMUM - 1.0f, 0.0f),
        _v(140.0f, 1.0f, 140.0f));
    si (!_finire(p->piscina, s, &p->fundus))
    {
        redde FALSUM;
    }

    /* porta: clatri cum sera aurea, latitudo ostii secundum x */
    s = statua_structor_creare(p->piscina);
    a = statua_structor_materia(s, 92.0f, 74.0f, 58.0f, FALSUM);
    b = statua_structor_materia(s, 240.0f, 190.0f, 74.0f, FALSUM);
    c = statua_structor_materia(s, 20.0f, 20.0f, 24.0f, FALSUM);
    per (k = ZEPHYRUM; k < VII; k++)
    {
        statua_structor_capsa(s, a, _v(((f32)k - 3.0f) * 0.44f, 0.0f,
            0.0f), _v(0.14f, 1.62f, 0.14f));
    }
    statua_structor_capsa(s, a, _v(0.0f, 0.3f, 0.0f), _v(3.0f, 0.16f,
        0.2f));
    statua_structor_capsa(s, a, _v(0.0f, 1.25f, 0.0f), _v(3.0f, 0.16f,
        0.2f));
    statua_structor_capsa(s, b, _v(0.0f, 0.55f, 0.0f), _v(0.62f, 0.56f,
        0.36f));
    statua_structor_capsa(s, c, _v(0.0f, 0.7f, 0.0f), _v(0.12f, 0.26f,
        0.4f));
    si (!_finire(p->piscina, s, &p->porta))
    {
        redde FALSUM;
    }

    /* clavis: anulus, hasta, dentes; medium in origine */
    s = statua_structor_creare(p->piscina);
    a = statua_structor_materia(s, 255.0f, 206.0f, 84.0f, FALSUM);
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        f32 angulus = (f32)k * PI * 0.25f;

        statua_structor_capsa(s, a, _v(0.2f * (f32)cos((f64)angulus),
            0.3f + 0.2f * (f32)sin((f64)angulus), 0.0f),
            _v(0.16f, 0.14f, 0.13f));
    }
    statua_structor_capsa(s, a, _v(0.0f, -0.55f, 0.0f), _v(0.12f, 0.75f,
        0.12f));
    statua_structor_capsa(s, a, _v(0.15f, -0.52f, 0.0f), _v(0.22f,
        0.12f, 0.12f));
    statua_structor_capsa(s, a, _v(0.12f, -0.28f, 0.0f), _v(0.16f,
        0.1f, 0.12f));
    si (!_finire(p->piscina, s, &p->clavis))
    {
        redde FALSUM;
    }
    _accendere(&p->clavis, a);

    /* scala sursum: unde lusor venit */
    s = statua_structor_creare(p->piscina);
    a = statua_structor_materia(s, 118.0f, 130.0f, 148.0f, FALSUM);
    b = statua_structor_materia(s, 98.0f, 109.0f, 127.0f, FALSUM);
    per (k = ZEPHYRUM; k < V; k++)
    {
        statua_structor_capsa(s, k % II ? a : b, _v(0.0f, -0.05f,
            p->axis_z * ((f32)k - 2.0f) * 0.48f), _v(2.1f,
            0.05f + (f32)(k + I) * 0.34f, 0.48f));
    }
    statua_structor_capsa(s, b, _v(-1.12f, -0.05f, 0.0f),
        _v(0.16f, 0.4f, 2.4f));
    statua_structor_capsa(s, b, _v(1.12f, -0.05f, 0.0f),
        _v(0.16f, 0.4f, 2.4f));
    si (!_finire(p->piscina, s, &p->scala))
    {
        redde FALSUM;
    }

    /* circulus sacelli nondum adhibiti */
    s = statua_structor_creare(p->piscina);
    a = statua_structor_materia(s, 255.0f, 214.0f, 120.0f, FALSUM);
    per (k = ZEPHYRUM; k < XII; k++)
    {
        f32 angulus = (f32)k * PI / 6.0f;

        statua_structor_capsa(s, a, _v(1.85f * (f32)cos((f64)angulus),
            0.0f, 1.85f * (f32)sin((f64)angulus)), _v(0.16f, 0.05f,
            0.16f));
    }
    si (!_finire(p->piscina, s, &p->arae_lux))
    {
        redde FALSUM;
    }
    _accendere(&p->arae_lux, a);

    /* arca clausa, deinde aperta */
    per (k = ZEPHYRUM; k < II; k++)
    {
        s = statua_structor_creare(p->piscina);
        a = statua_structor_materia(s, 146.0f, 88.0f, 48.0f, FALSUM);
        b = statua_structor_materia(s, 240.0f, 190.0f, 74.0f, FALSUM);
        c = statua_structor_materia(s, 34.0f, 22.0f, 18.0f, FALSUM);
        statua_structor_capsa(s, a, _v(0.0f, 0.0f, 0.0f), _v(1.4f,
            0.6f, 0.9f));
        statua_structor_capsa(s, b, _v(-0.5f, 0.0f, 0.0f), _v(0.14f,
            0.62f, 0.94f));
        statua_structor_capsa(s, b, _v(0.5f, 0.0f, 0.0f), _v(0.14f,
            0.62f, 0.94f));
        si (k)
        {
            statua_structor_capsa(s, c, _v(0.0f, 0.55f, 0.0f), _v(1.2f,
                0.07f, 0.7f));
            statua_structor_capsa(s, a, _v(0.0f, 0.6f, -p->axis_z
                * -0.42f), _v(1.4f, 0.8f, 0.14f));
        }
        alioquin
        {
            statua_structor_capsa(s, a, _v(0.0f, 0.62f, 0.0f), _v(1.46f,
                0.3f, 0.96f));
            statua_structor_capsa(s, b, _v(-0.5f, 0.62f, 0.0f),
                _v(0.14f, 0.32f, 1.0f));
            statua_structor_capsa(s, b, _v(0.5f, 0.62f, 0.0f), _v(0.14f,
                0.32f, 1.0f));
            statua_structor_capsa(s, b, _v(0.0f, 0.48f, 0.0f), _v(0.26f,
                0.28f, 1.06f));
        }
        si (!_finire(p->piscina, s, k ? &p->arca_aperta : &p->arca))
        {
            redde FALSUM;
        }
    }

    /* amuletum: gemma in circulo aureo */
    s = statua_structor_creare(p->piscina);
    a = statua_structor_materia(s, 255.0f, 206.0f, 84.0f, FALSUM);
    b = statua_structor_materia(s, 110.0f, 235.0f, 190.0f, FALSUM);
    per (k = ZEPHYRUM; k < X; k++)
    {
        f32 angulus = (f32)k * PI * 0.2f;

        statua_structor_capsa(s, a, _v(0.3f * (f32)cos((f64)angulus),
            0.3f * (f32)sin((f64)angulus), 0.0f), _v(0.16f, 0.14f,
            0.12f));
    }
    statua_structor_gleba(s, b, _v(0.0f, 0.07f, 0.0f), _v(0.17f, 0.2f,
        0.14f), 0.1f, IV);
    si (!_finire(p->piscina, s, &p->amuletum))
    {
        redde FALSUM;
    }
    _accendere(&p->amuletum, b);

    /* dolium: octogonum ex capsis binis; alterum candet */
    per (k = ZEPHYRUM; k < II; k++)
    {
        s32 gradus;

        s = statua_structor_creare(p->piscina);
        a = statua_structor_materia(s, k ? 255.0f : 176.0f,
            k ? 170.0f : 62.0f, k ? 120.0f : 44.0f, FALSUM);
        b = statua_structor_materia(s, 84.0f, 78.0f, 80.0f, FALSUM);
        c = statua_structor_materia(s, 238.0f, 214.0f, 150.0f, FALSUM);
        per (gradus = ZEPHYRUM; gradus < V; gradus++)
        {
            f32 l = gradus == II ? 0.94f : (gradus % II ? 0.92f
                : 0.8f);
            s32 materia  = gradus % II ? b : a;
            f32 y        = (f32)gradus * 0.2f;

            statua_structor_capsa(s, materia, _v(0.0f, y, 0.0f), _v(l,
                0.2f, l * 0.5f));
            statua_structor_capsa(s, materia, _v(0.0f, y, 0.0f), _v(l
                * 0.5f, 0.2f, l));
            statua_structor_capsa(s, materia, _v(0.0f, y, 0.0f), _v(l
                * 0.8f, 0.2f, l * 0.8f));
        }
        statua_structor_capsa(s, c, _v(0.0f, 1.0f, 0.0f), _v(0.1f,
            0.26f, 0.1f));
        si (!_finire(p->piscina, s, k ? &p->dolium_ardens
            : &p->dolium))
        {
            redde FALSUM;
        }
        si (k)
        {
            _accendere(&p->dolium_ardens, a);
        }
    }
    s = statua_structor_creare(p->piscina);
    a = statua_structor_materia(s, 255.0f, 188.0f, 70.0f, FALSUM);
    statua_structor_capsa(s, a, _v(0.0f, 0.0f, 0.0f), _v(0.2f, 0.06f,
        0.2f));
    si (!_finire(p->piscina, s, &p->scintilla))
    {
        redde FALSUM;
    }
    _accendere(&p->scintilla, a);

    /* rudera super scalam deorsum */
    /* rudera super scalam deorsum */
    s = statua_structor_creare(p->piscina);
    a = statua_structor_materia(s, 128.0f, 134.0f, 144.0f, FALSUM);
    b = statua_structor_materia(s, 100.0f, 107.0f, 120.0f, FALSUM);
    c = statua_structor_materia(s, 82.0f, 88.0f, 101.0f, FALSUM);
    statua_structor_capsa(s, c, _v(0.0f, -0.4f, 0.0f), _v(1.9f, 0.62f,
        1.9f));
    statua_structor_capsa(s, a, _v(-0.42f, 0.1f, 0.3f), _v(0.95f, 0.7f,
        1.1f));
    statua_structor_capsa(s, b, _v(0.5f, 0.1f, 0.42f), _v(0.8f, 0.45f,
        0.9f));
    statua_structor_capsa(s, b, _v(-0.3f, 0.1f, -0.6f), _v(1.2f, 0.55f,
        0.6f));
    statua_structor_capsa(s, a, _v(0.55f, 0.1f, -0.45f), _v(0.75f, 0.9f,
        0.7f));
    statua_structor_gleba(s, c, _v(-0.35f, 0.9f, 0.15f), _v(0.36f,
        0.28f, 0.34f), 0.2f, III);
    statua_structor_gleba(s, a, _v(0.75f, 0.35f, 0.95f), _v(0.28f, 0.3f,
        0.26f), 0.2f, V);
    si (!_finire(p->piscina, s, &p->rudera))
    {
        redde FALSUM;
    }

    /* corbis lapidum in fune: sursum deorsum, cum trochlea movetur */
    s = statua_structor_creare(p->piscina);
    a = statua_structor_materia(s, 150.0f, 104.0f, 62.0f, FALSUM);
    b = statua_structor_materia(s, 120.0f, 128.0f, 142.0f, FALSUM);
    statua_structor_capsa(s, a, _v(0.0f, 0.0f, 0.0f), _v(0.72f, 0.42f,
        0.72f));
    statua_structor_gleba(s, b, _v(0.0f, 0.46f, 0.0f), _v(0.3f, 0.2f,
        0.3f), 0.2f, II);
    si (!_finire(p->piscina, s, &p->corbis))
    {
        redde FALSUM;
    }

    /* trochlea: tignum, rota, funis */
    s = statua_structor_creare(p->piscina);
    a = statua_structor_materia(s, 122.0f, 86.0f, 56.0f, FALSUM);
    b = statua_structor_materia(s, 186.0f, 160.0f, 118.0f, FALSUM);
    c = statua_structor_materia(s, 96.0f, 104.0f, 118.0f, FALSUM);
    statua_structor_capsa(s, a, _v(0.0f, -0.05f, 0.0f), _v(1.6f, 0.3f,
        1.6f));
    statua_structor_capsa(s, a, _v(-0.68f, 0.2f, 0.0f), _v(0.18f, 2.0f,
        0.18f));
    statua_structor_capsa(s, a, _v(0.68f, 0.2f, 0.0f), _v(0.18f, 2.0f,
        0.18f));
    statua_structor_capsa(s, a, _v(0.0f, 2.15f, 0.0f), _v(1.7f, 0.2f,
        0.22f));
    statua_structor_capsa(s, c, _v(0.0f, 1.72f, 0.0f), _v(0.42f, 0.42f,
        0.16f));
    statua_structor_capsa(s, b, _v(0.0f, 0.25f, 0.0f), _v(0.07f, 1.6f,
        0.07f));
    redde _finire(p->piscina, s, &p->trochlea);
}

/* pars una, medio in origine; mensuras capsae servat. MOLES humilior
 * quam capsa: quid post eam sit videndum est. PONS secundum x fit, et
 * _partes_locare eum vertit */
interior b32
_partem_struere (
    HarenaHypogeumPictura* p,
    constans HypogeumPars* pars,
                      i32  thema,
                      i32  varietas,
                    Forma* forma)
{
    i32 l = (i32)pars->latitudo;
    i32 w = (i32)pars->profunditas;

    commutatio (pars->genus)
    {
        casus HYPOGEUM_PARS_PONS:
            redde _ex_partibus(p, thema, PARS_PONS, l > w ? l : w,
                l > w ? w : l, ZEPHYRUM, ZEPHYRUM, varietas, forma);
        casus HYPOGEUM_PARS_COLUMNA:
            redde _ex_partibus(p, thema, PARS_COLUMNA, IV, IV, ZEPHYRUM,
                IX, varietas, forma);
        casus HYPOGEUM_PARS_MOLES:
            redde _ex_partibus(p, thema, PARS_MOLES, l, w, -I,
                MOLIS_VISAE, varietas, forma);
        casus HYPOGEUM_PARS_PULPITUM:
            redde _ex_partibus(p, thema, PARS_SUGGESTUS, l, w,
                pars->imum < ZEPHYRUM ? PULPITI_IMUM : ZEPHYRUM,
                pars->summum, varietas, forma);
        ordinarius:
            redde _ex_partibus(p, thema, PARS_SOLUM, l, w, SOLI_IMUM,
                ZEPHYRUM, varietas, forma);
    }
}

/* NIHIL si nondum structa */
interior constans Forma*
_formam_partis (
    constans HarenaHypogeumPictura* p,
             constans HypogeumPars* pars,
                               i32  pallium)
{
    i32 k;

    per (k = ZEPHYRUM; k < p->partium; k++)
    {
        constans FormaPartis* f = &p->partes[k];

        si (   f->pallium == pallium && f->pars.genus == pars->genus
            && f->pars.latitudo == pars->latitudo
            && f->pars.profunditas == pars->profunditas
            && f->pars.summum == pars->summum)
        {
            redde &f->forma;
        }
    }
    redde NIHIL;
}

/* genera quae ex mensura struuntur; solum plenum formam suam habet */
interior b32
_struitur (
    constans HypogeumPars* pars)
{
    redde pars->genus < HYPOGEUM_PARS_ARA
        && !(pars->genus == HYPOGEUM_PARS_SOLUM
            && pars->latitudo == HYPOGEUM_LATUS * HYPOGEUM_QUARTAE
            && pars->profunditas == HYPOGEUM_LATUS * HYPOGEUM_QUARTAE);
}

/* lacus in quo cisterna stat: aqua, micae, nymphaeae, columnae */
interior b32
_lacum_struere (
    HarenaHypogeumPictura* p)
{
    StatuaStructor* s = statua_structor_creare(p->piscina);
              Sors  sors;
               s32  lux;
               i32  k;

    per (k = ZEPHYRUM; k < LACUS_VARII; k++)
    {
        si (!_ex_partibus(p, I, PARS_AQUA, 48, 48, ZEPHYRUM, IV, k,
            &p->lacus[k]))
        {
            redde FALSUM;
        }
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        si (!_ex_partibus(p, I, PARS_NYMPHAEAE, IV, IV, ZEPHYRUM, IV, k,
            &p->nymphaeae[k]))
        {
            redde FALSUM;
        }
    }
    per (k = ZEPHYRUM; k < ANULI_MENSURAE; k++)
    {
        StatuaStructor* a = statua_structor_creare(p->piscina);
                   f32  r = 0.35f + (f32)k * 0.2f;
                   f32  c = 0.07f - (f32)k * 0.005f;
                   i32  j;

        lux = statua_structor_materia(a, 176.0f, 232.0f, 230.0f,
            FALSUM);
        per (j = ZEPHYRUM; j < XVI; j++)
        {
                           f32 u = (f32)j * PI * 0.125f;
                           f32 w = u + PI * 0.125f;
                           f32 y = PARTES_AQUAE_LIBRA + 0.03f;
            StereometriaVector q[IV];

            q[ZEPHYRUM] = _v(r * (f32)cos((f64)u), y, r
                * (f32)sin((f64)u));
            q[I] = _v(r * (f32)cos((f64)w), y, r * (f32)sin((f64)w));
            q[II] = _v((r + c) * (f32)cos((f64)w), y, (r + c)
                * (f32)sin((f64)w));
            q[III] = _v((r + c) * (f32)cos((f64)u), y, (r + c)
                * (f32)sin((f64)u));
            statua_structor_triangulum(a, lux, q[ZEPHYRUM], q[I], q[II],
                _v(0.0f, y - 9.0f, 0.0f), NIHIL);
            statua_structor_triangulum(a, lux, q[ZEPHYRUM], q[II],
                q[III], _v(0.0f, y - 9.0f, 0.0f), NIHIL);
        }
        si (!_finire(p->piscina, a, &p->anuli[k]))
        {
            redde FALSUM;
        }
        _accendere(&p->anuli[k], lux);
    }
    sors_seminare(&sors, (i64)LI, ZEPHYRUM);
    lux = statua_structor_materia(s, 138.0f, 214.0f, 214.0f, FALSUM);
    per (k = ZEPHYRUM; k < IX; k++)
    {
        statua_structor_capsa(s, lux, _v((sors_f32(&sors)
            - 0.5f) * 11.0f,
            PARTES_AQUAE_LIBRA - 0.05f, (sors_f32(&sors) - 0.5f)
            * 11.0f), _v(0.3f + sors_f32(&sors) * 0.5f, 0.02f, 0.05f));
    }
    si (!_finire(p->piscina, s, &p->micae))
    {
        redde FALSUM;
    }
    _accendere(&p->micae, lux);
    redde _ex_partibus(p, I, PARS_COLUMNA, IV, IV, ZEPHYRUM, IX, III,
            &p->columnae_lacus[ZEPHYRUM])
        && _ex_partibus(p, I, PARS_STALAGMITAE, IV, IV, ZEPHYRUM, IV,
            III, &p->columnae_lacus[I]);
}

/* ante picturam, non in ea: memoria tum permanet */
interior vacuum
_partes_parare (
    HarenaHypogeumPictura* p,
  constans HarenaHypogeum* h)
{
    HypogeumPars partes[HYPOGEUM_PARTES_MAXIMAE];
             i32 pallium = _pallium(h);
             s32 numerus;
             s32 j;
             s32 k;

    per (k = ZEPHYRUM; k < h->solum.cubiculorum; k++)
    {
        numerus = hypogeum_partes(&h->solum, k, partes);
        per (j = ZEPHYRUM; j < numerus; j++)
        {
            FormaPartis* f = &p->partes[p->partium];
                  Forma  prima;

            si (   !_struitur(&partes[j])
                || p->partium >= FORMAE_PARTIUM
                || _formam_partis(p, &partes[j], pallium))
            {
                perge;
            }
            f->pars     = partes[j];
            f->pallium  = pallium;
            si (   _partem_struere(p, &partes[j], _thema(pallium),
                    p->partium, &prima)
                && _pallium_dare(p->piscina, &prima, &f->forma,
                    COLORES[pallium]))
            {
                p->partium++;
            }
        }
    }
}

HarenaHypogeumPictura*
harena_hypogeum_pictura_creare (
    Piscina* piscina)
{
    HarenaHypogeumPictura* p;
       StereometriaVector  axis;
                      i32  j;
                      i32  k;

    p = (HarenaHypogeumPictura*)piscina_allocare_ordinatum(piscina,
        magnitudo(*p), VIII);
    si (!p)
    {
        redde NIHIL;
    }
    memset(p, ZEPHYRUM, magnitudo(*p));
    p->piscina  = piscina;
    axis        = statua_oculi_axis(OCULI_GYRUS, 0.0f);
    p->axis_x   = axis.x > 0.0f ? 1.0f : -1.0f;
    p->axis_z   = axis.z > 0.0f ? 1.0f : -1.0f;
    per (j = ZEPHYRUM; j < PALLIA; j++)
    {
        Forma prima;

        per (k = ZEPHYRUM; k < SOLA_VARIA; k++)
        {
            si (   !_ex_partibus(p, _thema(j), PARS_SOLUM,
                    HYPOGEUM_LATUS * HYPOGEUM_QUARTAE, HYPOGEUM_LATUS
                    * HYPOGEUM_QUARTAE, SOLI_IMUM, ZEPHYRUM, k, &prima)
                || !_pallium_dare(piscina, &prima, &p->sola[j][k],
                    COLORES[j]))
            {
                redde NIHIL;
            }
        }
        si (   !_solum_struere(p, &prima, XL, !_thema(j))
            || !_pallium_dare(piscina, &prima, &p->demersum[j],
                COLORES[j]))
        {
            redde NIHIL;
        }
    }
    per (j = ZEPHYRUM; j < THEMATA; j++)
    {
        per (k = ZEPHYRUM; k < MURI_VARII; k++)
        {
            si (!_ex_partibus(p, j, PARS_MURUS, MURI_LONGITUDO, IV,
                ZEPHYRUM, VI, k, &p->muri[j][k]))
            {
                redde NIHIL;
            }
        }
        per (k = ZEPHYRUM; k < II; k++)
        {
            si (!_ex_partibus(p, j, PARS_MURUS, MURI_CURTI, IV,
                ZEPHYRUM, VI, k + MURI_VARII, &p->muri_curti[j][k]))
            {
                redde NIHIL;
            }
        }
        si (   !_ex_partibus(p, j, PARS_OSTIUM, XVI, IV, ZEPHYRUM, VI,
                ZEPHYRUM, &p->ostium[j])
            || !_ex_partibus(p, j, PARS_ANGULUS, IV, IV, ZEPHYRUM, VI,
                ZEPHYRUM, &p->columna[j])
            || !_ex_partibus(p, j, PARS_ARA, VIII, VI, ZEPHYRUM, IV,
                ZEPHYRUM, &p->ara[j]))
        {
            redde NIHIL;
        }
    }
    per (j = ZEPHYRUM; j < THEMATA; j++)
    {
        per (k = ZEPHYRUM; k < ORNATUS_VARII; k++)
        {
            si (!_ex_partibus(p, j, ORNATUS[j][k], IV, IV, ZEPHYRUM, IV,
                k,
                &p->ornatus[j][k]))
            {
                redde NIHIL;
            }
        }
    }
    per (j = I; j < THEMATA; j++)
    {
        si (   !_ex_partibus(p, j, PARS_SOLUM, 48, XX, SOLI_IMUM,
                ZEPHYRUM, ZEPHYRUM, &p->soli_partes[j][ZEPHYRUM])
            || !_ex_partibus(p, j, PARS_SOLUM, XX, VIII, SOLI_IMUM,
                ZEPHYRUM, ZEPHYRUM, &p->soli_partes[j][I]))
        {
            redde NIHIL;
        }
    }
    si (   !_lacum_struere(p)
        || !_lucernas_struere(p, &p->lucernae, 2.9f)
        || !_lucernas_struere(p, &p->lucernae_ostii, 3.4f)
        || !_res_struere(p))
    {
        redde NIHIL;
    }
    redde p;
}


/* ==================================================
 * Gradus
 * ================================================== */

/* cubiculum muri ab oculo ultra murum, aut citra */
interior s32
_ultra (
    constans HarenaHypogeumPictura* p,
              constans HarenaMurus* m)
{
    redde (m->secundum_x ? p->axis_z : p->axis_x) > 0.0f ? m->b : m->a;
}

interior s32
_citra (
    constans HarenaHypogeumPictura* p,
              constans HarenaMurus* m)
{
    redde (m->secundum_x ? p->axis_z : p->axis_x) > 0.0f ? m->a : m->b;
}

interior f32
_meta_demissionis (
    constans HarenaHypogeumPictura* p,
           constans HarenaHypogeum* h,
                               i32  index)
{
    HarenaMurus m = harena_hypogeum_murus(h, index);

    s32 ultra      = _ultra(p, &m);

    /* cubicula sine persona NULLUM sunt, ut ultra muros externos */
    redde m.adest && (ultra == h->cubiculum || (ultra
        != HARENA_HYPOGEUM_NULLUM && ultra == h->cubiculum_socii))
        ? 1.0f : 0.0f;
}

vacuum
harena_hypogeum_picturam_incipere (
     HarenaHypogeumPictura* p,
   constans HarenaHypogeum* h)
{
    i32 k;

    p->h = h;
    memset(p->anuli_vivi, ZEPHYRUM, magnitudo(p->anuli_vivi));
    _partes_parare(p, h);
    per (k = ZEPHYRUM; k < HARENA_HYPOGEUM_MURI; k++)
    {
        p->demissi[k] = _meta_demissionis(p, h, k);
    }
}

vacuum
harena_hypogeum_picturam_gradui (
     HarenaHypogeumPictura* p,
   constans HarenaHypogeum* h)
{
    i32 k;

    p->h = h;
    per (k = ZEPHYRUM; k < HARENA_HYPOGEUM_MURI; k++)
    {
        p->demissi[k] += (_meta_demissionis(p, h, k) - p->demissi[k])
            * DEMISSIO_GRADUS;
    }
    per (k = ZEPHYRUM; k < ANULORUM_LOCI; k++)
    {
        si (p->anuli_vivi[k].gradus > ZEPHYRUM)
        {
            p->anuli_vivi[k].gradus--;
        }
    }
}

b32
harena_hypogeum_aquosum (
    constans HarenaHypogeum* h)
{
    redde _aquosum(_pallium(h));
}

vacuum
harena_hypogeum_anulos_ponere (
    HarenaHypogeumPictura* p,
                      f32  x,
                      f32  z)
{
    AnulusAquae* a = &p->anuli_vivi[p->anulus_proximus];

    a->x                = x;
    a->z                = z;
    a->gradus           = ANULORUM_GRADUS;
    p->anulus_proximus  = (p->anulus_proximus + I) % ANULORUM_LOCI;
}


/* ==================================================
 * Locatio
 * ================================================== */

interior vacuum
_locare (
     StatuaLocatae* index,
    constans Forma* forma,
               f32  x,
               f32  y,
               f32  z,
               f32  angulus)
{
    StatuaLocata l;

    memset(&l, ZEPHYRUM, magnitudo(l));
    l.statua    = forma->statua;
    l.matrices  = forma->matrices;
    l.locatio   = stereometria_multiplicare(stereometria_translatio(
        _v(x, y, z)), stereometria_rotatio_y(angulus));
    (vacuum)statua_locatae_addere(index, &l);
}

interior vacuum
_muros_locare (
    HarenaHypogeumPictura* p,
            StatuaLocatae* index)
{
    constans HarenaHypogeum* h = p->h;
                        b32  anguli[COLUMNAE_X][COLUMNAE_Z];
                        f32  demissio[COLUMNAE_X][COLUMNAE_Z];
                        i32  j;
                        i32  k;
                        i32  thema;

    thema = _thema(_pallium(h));
    memset(anguli, ZEPHYRUM, magnitudo(anguli));
    memset(demissio, ZEPHYRUM, magnitudo(demissio));
    per (k = ZEPHYRUM; k < HARENA_HYPOGEUM_MURI; k++)
    {
        HarenaMurus m = harena_hypogeum_murus(h, k);
                f32 y = -DEMISSIO * p->demissi[k];
                /* frons +z formae ad oculum */
                f32 angulus = m.secundum_x
                    ? (p->axis_z > 0.0f ? PI : 0.0f)
                    : -p->axis_x * PI * 0.5f;

        si (   !m.adest || (!harena_hypogeum_patet(h, m.a)
            && !harena_hypogeum_patet(h, m.b)))
        {
            perge;
        }
        si (!m.amplum)
        {
            _locare(index, m.ostium ? &p->ostium[thema]
                : &p->muri[thema][k % MURI_VARII], m.x, y, m.z,
                angulus);
            per (j = ZEPHYRUM; m.ostium && j < II; j++)
            {
                f32 u = j ? MURI_CURTI_MEDIUM : -MURI_CURTI_MEDIUM;

                _locare(index, &p->muri_curti[thema][(j + k) % II], m.x
                    + (m.secundum_x ? u : 0.0f), y, m.z + (m.secundum_x
                        ? 0.0f : u), angulus);
            }
        }
        si (   !m.amplum && harena_hypogeum_patet(h, _citra(p, &m))
            && p->demissi[k] < 0.5f)
        {
            _locare(index, m.ostium ? &p->lucernae_ostii : &p->lucernae,
                m.x, y, m.z, angulus);
        }
        si (m.porta && h->portae_tempus < PORTAE_TEMPUS)
        {
            f32 pars = h->portae_tempus / PORTAE_TEMPUS;

            _locare(index, &p->porta, m.x, -PORTAE_LAPSUS * pars * pars,
                m.z, angulus);
        }
        /* in medio aulae magnae columna nulla est */
        per (j = ZEPHYRUM; !m.amplum && j < II; j++)
        {
            f32 u = j ? 6.0f : -6.0f;
            s32 x = (s32)floor((f64)((m.x + (m.secundum_x ? u : 0.0f)
                + 24.0f) / HARENA_HYPOGEUM_LATUS + 0.5f));
            s32 z = (s32)floor((f64)((m.z + (m.secundum_x ? 0.0f : u)
                + 18.0f) / HARENA_HYPOGEUM_LATUS + 0.5f));

            anguli[x][z] = VERUM;
            si (p->demissi[k] > demissio[x][z])
            {
                demissio[x][z] = p->demissi[k];
            }
        }
    }
    per (k = ZEPHYRUM; k < COLUMNAE_X; k++)
    {
        per (j = ZEPHYRUM; j < COLUMNAE_Z; j++)
        {
            si (anguli[k][j])
            {
                _locare(index, &p->columna[thema], (f32)k
                    * HARENA_HYPOGEUM_LATUS - 24.0f, -DEMISSIO
                    * demissio[k][j], (f32)j * HARENA_HYPOGEUM_LATUS
                    - 18.0f, 0.0f);
            }
        }
    }
}

/* pulpitum aut moles super locum (x, z) stat */
interior b32
_tectum (
    constans HypogeumPars* partes,
                      s32  numerus,
                      f32  x,
                      f32  z)
{
    s32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        f32 u = x - (f32)partes[k].x * 0.25f;
        f32 w = z - (f32)partes[k].z * 0.25f;

        si (   (partes[k].genus == HYPOGEUM_PARS_PULPITUM
                || partes[k].genus == HYPOGEUM_PARS_MOLES)
            && (f32)fabs((f64)u) < (f32)partes[k].latitudo * 0.125f
                + 0.6f
            && (f32)fabs((f64)w) < (f32)partes[k].profunditas * 0.125f
                + 0.6f)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* nulla pars prope (x, z): aqua aut hiatus */
interior b32
_in_hiatu (
    constans HypogeumPars* partes,
                      s32  numerus,
                      f32  x,
                      f32  z)
{
    s32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        f32 u = x - (f32)partes[k].x * 0.25f;
        f32 w = z - (f32)partes[k].z * 0.25f;

        si (   (f32)fabs((f64)u) < (f32)partes[k].latitudo * 0.125f
                + 0.85f
            && (f32)fabs((f64)w) < (f32)partes[k].profunditas * 0.125f
                + 0.85f)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior f32
_fluctus (
    f32 mundi,
    f32 initium)
{
    redde (f32)sin((f64)(mundi * 1.3f + initium));
}

interior vacuum
_nymphaeas_locare (
    HarenaHypogeumPictura* p,
            StatuaLocatae* index,
                      i32  quis,
                      f32  x,
                      f32  z,
                      f32  mundi)
{
    _locare(index, &p->nymphaeae[quis % II], x, 0.02f * _fluctus(mundi,
        0.0f), z, (f32)quis * 1.7f + 0.05f * _fluctus(mundi * 0.4f,
        (f32)quis));
}

/* aqua sub toto solo; ubi cubiculum nullum est columnae stant */
interior vacuum
_lacum_locare (
    HarenaHypogeumPictura* p,
            StatuaLocatae* index,
                      f32  mundi)
{
    constans HarenaHypogeum* h = p->h;
                        i32  j;
                        i32  k;

    /* duo anuli concentrici, interior serior */
    per (k = ZEPHYRUM; k < ANULORUM_LOCI * II; k++)
    {
        constans AnulusAquae* a      = &p->anuli_vivi[k / II];
                         i32  aetas  = ANULORUM_GRADUS - a->gradus;
                         i32  mora   = k % II ? XX : ZEPHYRUM;

        si (a->gradus > ZEPHYRUM && aetas >= mora)
        {
            i32 m = (aetas - mora) * ANULI_MENSURAE / ANULORUM_GRADUS;

            _locare(index, &p->anuli[m], a->x, 0.0f, a->z, 0.0f);
        }
    }
    per (k = ZEPHYRUM; k < LACUS_COLUMNAE * LACUS_ORDINES; k++)
    {
        i32 columna  = k % LACUS_COLUMNAE;
        i32 ordo     = k / LACUS_COLUMNAE;
        f32 x        = ((f32)columna - (f32)(LACUS_COLUMNAE - I) * 0.5f)
            * LACUS_LATUS;
        f32 z        = ((f32)ordo - (f32)(LACUS_ORDINES - I) * 0.5f)
            * LACUS_LATUS;
        b32 vacua    = VERUM;
        s32 c;

        _locare(index, &p->lacus[k % LACUS_VARII], x, 0.02f
            * _fluctus(mundi, 0.0f), z, (f32)(k % IV) * PI * 0.5f);
        si (   columna == ZEPHYRUM || columna == LACUS_COLUMNAE - I
            || ordo    == ZEPHYRUM || ordo == LACUS_ORDINES - I)
        {
            perge;
        }
        per (j = ZEPHYRUM; j < III; j++)
        {
            _locare(index, &p->micae, x, 0.055f * _fluctus(mundi,
                (f32)(j * II + k)), z, (f32)(k + j) * PI * 0.5f);
        }
        per (c = ZEPHYRUM; c < h->solum.cubiculorum; c++)
        {
            f32 u;
            f32 w;

            harena_hypogeum_medium(h, c, &u, &w);
            vacua = vacua && ((f32)fabs((f64)(u - x)) > 1.0f
                || (f32)fabs((f64)(w - z)) > 1.0f);
        }
        per (j = ZEPHYRUM; vacua && j < IV; j++)
        {
            f32 u = j % II ? 3.0f : -3.0f;
            f32 w = j / II ? 3.0f : -3.0f;

            _locare(index, &p->columnae_lacus[(k * III + j) % V
                == ZEPHYRUM ? I : ZEPHYRUM], x + u, -COLUMNAE_DEMERSIO,
                z + w, (f32)(k + j) * PI * 0.5f);
        }
        per (j = ZEPHYRUM; vacua && j < II; j++)
        {
            _nymphaeas_locare(p, index, k + j, x + (j ? 1.1f : -4.6f), z
                + (f32)((k * V + j * III) % VII) - 3.0f, mundi);
        }
    }
}

interior vacuum
_partes_locare (
    HarenaHypogeumPictura* p,
            StatuaLocatae* index,
                      s32  cubiculum,
                      i32  pallium,
                      f32  mundi)
{
    constans HarenaHypogeum* h = p->h;
               HypogeumPars  partes[HYPOGEUM_PARTES_MAXIMAE];
                        s32  numerus = hypogeum_partes(&h->solum,
                            cubiculum, partes);
                        f32 medium_x;
                        f32 medium_z;
                        s32 k;

    harena_hypogeum_medium(h, cubiculum, &medium_x, &medium_z);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        constans HypogeumPars* pars  = &partes[k];
               constans Forma* f     = NIHIL;
                          f32  x     = medium_x + (f32)pars->x * 0.25f;
                          f32  z     = medium_z + (f32)pars->z * 0.25f;

        commutatio (pars->genus)
        {
            casus HYPOGEUM_PARS_ARA:
                f = &p->ara[_thema(pallium)];
                si (!h->sacellum)
                {
                    _locare(index, &p->arae_lux, x, 0.0f, z, 0.0f);
                }
                frange;
            casus HYPOGEUM_PARS_ARCA:
                f = h->thesaurus ? &p->arca_aperta : &p->arca;
                frange;
            casus HYPOGEUM_PARS_MERCES:
                si (!h->merces)
                {
                    _locare(index, &p->amuletum, x, (f32)pars->summum
                        * 0.25f + 0.85f + 0.1f * (f32)sin((f64)(mundi
                        * 2.6f)), z, mundi * 1.8f);
                }
                frange;
            casus HYPOGEUM_PARS_DOLIUM:       /* ex h->dolia */
                frange;
            casus HYPOGEUM_PARS_SOLUM:
            casus HYPOGEUM_PARS_PONS:
            casus HYPOGEUM_PARS_PULPITUM:
            casus HYPOGEUM_PARS_COLUMNA:
            casus HYPOGEUM_PARS_MOLES:
            ordinarius:
                si (_struitur(pars))
                {
                    f = _formam_partis(p, pars, pallium);
                }
                alioquin si (cubiculum != h->solum.demersum)
                {
                    f = &p->sola[pallium][(i32)cubiculum % SOLA_VARIA];
                }
                frange;
        }
        si (f)
        {
            _locare(index, f, x, 0.0f, z, pars->genus
                == HYPOGEUM_PARS_PONS && pars->profunditas
                > pars->latitudo ? PI * 0.5f : 0.0f);
        }
    }
    per (k = ZEPHYRUM; _aquosum(pallium) && k < IX; k++)
    {
        f32 u     = ((f32)(k % III) - 1.0f) * 3.4f;
        f32 w     = ((f32)(k / III) - 1.0f) * 3.4f;
        i32 quis  = (i32)(cubiculum * V + k * III);

        si (quis % IV && _in_hiatu(partes, numerus, u, w))
        {
            _nymphaeas_locare(p, index, quis, medium_x + u, medium_z
                + w,
                mundi);
        }
    }
    /* ornatus corpus non habet: ad muros cubiculi pleni, quisque ex
     * solo et cubiculo certus; locus unus aut alter vacat */
    per (k = ZEPHYRUM; k < IV
        && !_struitur(&partes[ZEPHYRUM]); k++)
    {
        f32 u = k % II ? 4.9f : -4.9f;
        f32 w = k / II ? 3.3f : -3.3f;
        i32 quis  = (i32)(cubiculum * VII + k * V + h->solum.profunditas
            * III) % (ORNATUS_VARII + IV);

        si (quis >= ORNATUS_VARII || _tectum(partes, numerus, u, w))
        {
            perge;
        }
        _locare(index, &p->ornatus[_thema(pallium)][quis], medium_x
            + u, 0.0f, medium_z + w, (f32)(cubiculum + k));
    }
}

/* motum: ut corpus iacet; forma a fundo incipit, corpus a medio */
interior vacuum
_dolium_locare (
            StatuaLocatae* index,
           constans Forma* forma,
    constans HarenaDolium* d,
                      f32  angulus)
{
    StatuaLocata l;

    si (!d->motum)
    {
        _locare(index, forma, d->x, 0.0f, d->z, angulus);
        redde;
    }
    memset(&l, ZEPHYRUM, magnitudo(l));
    l.statua    = forma->statua;
    l.matrices  = forma->matrices;
    l.locatio   = stereometria_multiplicare(stereometria_ex_trs(
        d->situs.positio, d->situs.versio, _v(1.0f, 1.0f, 1.0f)),
        stereometria_multiplicare(stereometria_translatio(_v(0.0f,
        -HARENA_DOLII_DIMIDIUM, 0.0f)),
        stereometria_rotatio_y(angulus)));
    (vacuum)statua_locatae_addere(index, &l);
}

/* ardentis candor celerius micat quo propior finis; circulus in solo
 * monstrat quo vis perveniat */
interior vacuum
_dolia_locare (
    HarenaHypogeumPictura* p,
            StatuaLocatae* index,
                      f32  mundi)
{
    constans HarenaHypogeum* h = p->h;
                        i32  j;
                        i32  k;

    per (k = ZEPHYRUM; k < h->doliorum; k++)
    {
        constans HarenaDolium* d = &h->dolia[k];
                          b32  candet;

        si (   d->status == HARENA_DOLIUM_ABEST
            || !harena_hypogeum_patet(h, d->cubiculum))
        {
            perge;
        }
        candet = d->status == HARENA_DOLIUM_ARDET
            && (d->mora / (d->mora > XXX ? VIII : III)) % II
                == ZEPHYRUM;
        _dolium_locare(index, candet ? &p->dolium_ardens : &p->dolium,
            d, (f32)k * 0.7f);
        si (d->status != HARENA_DOLIUM_ARDET)
        {
            perge;
        }
        _locare(index, &p->scintilla, d->x, d->situs.positio.y + 0.72f,
            d->z, mundi * 9.0f);
        per (j = ZEPHYRUM; j < XX; j++)
        {
            f32 angulus = (f32)j * PI * 0.1f + mundi * 0.5f;

            _locare(index, &p->scintilla, d->x + h->dolii_radius
                * (f32)cos((f64)angulus), 0.02f, d->z + h->dolii_radius
                * (f32)sin((f64)angulus), -angulus);
        }
    }
}

vacuum
harena_hypogeum_locare (
           vacuum* datum,
    StatuaLocatae* index,
              f32  mundi)
{
      HarenaHypogeumPictura* p = (HarenaHypogeumPictura*)datum;
    constans HarenaHypogeum* h = p->h;
                        s32  k;
                        f32  x;
                        f32  z;

    si (!h)
    {
        redde;
    }
    _locare(index, &p->fundus, 0.0f, 0.0f, 0.0f, 0.0f);
    si (_aquosum(_pallium(h)))
    {
        _lacum_locare(p, index, mundi);
    }
    per (k = ZEPHYRUM; k < h->solum.cubiculorum; k++)
    {
        i32 pallium = _pallium(h);

        si (!harena_hypogeum_patet(h, k))
        {
            perge;
        }
        harena_hypogeum_medium(h, k, &x, &z);
        si (k == h->solum.demersum)
        {
            _locare(index, &p->demersum[pallium], x, 0.0f, z, 0.0f);
            si (_thema(pallium))
            {
                _locare(index,
                    &p->soli_partes[_thema(pallium)][ZEPHYRUM], x, 0.0f,
                    z - 3.5f, 0.0f);
                _locare(index,
                    &p->soli_partes[_thema(pallium)][ZEPHYRUM], x, 0.0f,
                    z + 3.5f, PI);
                _locare(index, &p->soli_partes[_thema(pallium)][I], x
                    - 3.5f, 0.0f, z,
                    0.0f);
                _locare(index, &p->soli_partes[_thema(pallium)][I], x
                    + 3.5f, 0.0f, z,
                    PI);
            }
        }
        _partes_locare(p, index, k, pallium, mundi);
        si (k == h->solum.scala)
        {
            _locare(index, &p->scala, x, 0.0f, z, 0.0f);
        }
        si (k == h->solum.trochlea)
        {
            _locare(index, &p->trochlea, x, 0.0f, z, 0.0f);
            _locare(index, &p->corbis, x, h->trochlea ? 0.3f
                + 0.45f * (1.0f - (f32)cos((f64)(h->trochleae_tempus
                    * 1.8f))) : 0.3f, z, 0.0f);
        }
        si (   k == h->solum.demersum && (!h->trochlea
            || h->trochleae_tempus < RUDERUM_ORTUS))
        {
            f32 t = h->trochlea ? h->trochleae_tempus / RUDERUM_ORTUS
                : 0.0f;

            _locare(index, &p->rudera, x, t * t * 12.0f, z, 0.0f);
        }
        si (k == h->solum.clavis && !h->clavis)
        {
            _locare(index, &p->clavis, x, 0.95f
                + 0.1f * (f32)sin((f64)(mundi * 2.6f)), z,
                mundi * 1.8f);
        }
    }
    _dolia_locare(p, index, mundi);
    _muros_locare(p, index);
}
