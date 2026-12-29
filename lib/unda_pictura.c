/* unda_pictura.c - vide unda_pictura.h */

#include "unda_pictura.h"
#include "sors.h"
#include "statua_structor.h"
#include "stereometria.h"

#include <math.h>
#include <string.h>

#define FORMAE            III
#define INTERVALLUM       0.6f      /* unitates viae inter glebas */
#define ANTE              1.1f      /* glebae ante undam surgunt */
#define SURGENDI_TEMPUS   0.10f
#define MANENDI_TEMPUS    0.09f
#define CADENDI_TEMPUS    0.34f
#define PROFUNDUM         1.5f      /* unde surgunt, quo recidunt */
#define CORPORIS_CLIVUS   0.4f      /* persona minus quam terra
                                     * inclinatur */
#define CORPORIS_VERSIO   58.0f     /* gradus: in latus versa stat, ut
                                     * qui tabula undas secat */
#define CORPORIS_PRONUM   -9.0f     /* paulum in viam nutat */
/* crista ubi unda finitur */
#define CRISTAE_GLEBAE    VII
#define CRISTAE_TEMPUS    7.0f
#define CRISTAE_SALTUS    1.5f      /* post saltum */
#define CRISTAE_AQUAE     0.35f
#define CRISTAE_CADENDI   1.2f
#define CRISTAE_SCALA     1.7f

/* corpus glebae et summum eius (sRGB) */
hic_manens constans f32 COLORES[UNDA_SOLUM_GENERA][II][III] = {
    { { 112.0f, 82.0f, 58.0f }, { 146.0f, 112.0f, 80.0f } },
    { { 196.0f, 170.0f, 122.0f }, { 224.0f, 204.0f, 160.0f } },
    { { 104.0f, 102.0f, 100.0f }, { 142.0f, 140.0f, 136.0f } },
    { { 196.0f, 210.0f, 226.0f }, { 240.0f, 244.0f, 250.0f } },
    { { 52.0f, 112.0f, 150.0f }, { 138.0f, 190.0f, 212.0f } },
    { { 106.0f, 78.0f, 54.0f }, { 104.0f, 130.0f, 62.0f } }
};

nomen structura {
          b32 vivit;
    UndaSolum genus;
          i32 forma;
          f32 x;
          f32 y;
          f32 z;
          f32 facies;
          f32 inclinatio;
          f32 scala;
          f32 tempus;       /* ex quo surgit; negativum: exspectat */
          f32 manet;
          f32 cadit;
} Gleba;

structura UndaPictura {
       constans Statua* statuae[UNDA_SOLUM_GENERA][FORMAE];
    StereometriaMatrix* matrices[UNDA_SOLUM_GENERA][FORMAE];
                 Gleba  glebae[UNDA_GLEBAE_MAXIMAE];
                   i32  proxima;
                   f32  via;            /* ubi gleba ultima surrexit */
                  Sors  sors;
};


/* ==================================================
 * Formae
 * ================================================== */

/* tabula terrae ante curvata: dorsum longum quo persona stat, frons
 * praerupta. @versio: gradus circa y */
interior vacuum
_tabulam_addere (
    StatuaStructor* s,
               s32  corpus,
               s32  summum,
               f32  x,
               f32  z,
               f32  latitudo,
               f32  altitudo,
               f32  versio,
              Sors* sors)
{
    /* retro imum, ante imum, ante summum, retro summum */
    hic_manens constans f32 LINEA[IV][II] = {
        { -1.3f, -1.4f }, { 0.25f, -1.4f }, { 0.6f, 1.0f },
        { 0.05f, 0.9f }
    };
    StereometriaVector v[IV][II];
    StereometriaVector intus;
    StereometriaMatrix m = stereometria_multiplicare(
        stereometria_translatio(stereometria_vector(x, 0.0f, z)),
        stereometria_rotatio_y(versio * STEREOMETRIA_PI / 180.0f));
    i32 k;
    i32 n;

    per (k = ZEPHYRUM; k < IV; k++)
    {
        per (n = ZEPHYRUM; n < II; n++)
        {
            f32 latus  = (n ? 1.0f : -1.0f) * latitudo
                * (k < II ? 1.0f : 0.72f)
                * (0.8f + 0.4f * sors_f32(sors));
            f32 y      = k < II ? LINEA[k][I]
                : LINEA[k][I] * altitudo
                    * (0.78f + 0.4f * sors_f32(sors));

            v[k][n] = stereometria_punctum_transformare(m,
                stereometria_vector(latus, y, LINEA[k][ZEPHYRUM]
                    + 0.18f * (sors_f32(sors) - 0.5f)), NIHIL);
        }
    }
    intus = stereometria_punctum_transformare(m,
        stereometria_vector(0.0f, -0.3f, 0.0f), NIHIL);
    /* facies per circuitum: retro (II: dorsum), ante, summum */
    per (k = I; k < IV; k++)
    {
        i32 q        = (k + I) % IV;
        s32 materia  = k == I ? corpus : summum;

        statua_structor_triangulum(s, materia, v[k][ZEPHYRUM], v[k][I],
            v[q][I], intus, NIHIL);
        statua_structor_triangulum(s, materia, v[k][ZEPHYRUM], v[q][I],
            v[q][ZEPHYRUM], intus, NIHIL);
    }
    per (n = ZEPHYRUM; n < II; n++)
    {
        statua_structor_triangulum(s, corpus, v[ZEPHYRUM][n], v[I][n],
            v[II][n], intus, NIHIL);
        statua_structor_triangulum(s, corpus, v[ZEPHYRUM][n], v[II][n],
            v[III][n], intus, NIHIL);
    }
}

interior constans Statua*
_glebam_struere (
      Piscina* piscina,
    UndaSolum  genus,
          i32  forma)
{
    StatuaStructor* s = statua_structor_creare(piscina);
              Sors  sors;
               s32  corpus;
               s32  summum;
               i32  n;

    si (!s)
    {
        redde NIHIL;
    }
    sors_seminare(&sors, (i64)(C + forma), ZEPHYRUM);
    corpus = statua_structor_materia(s, COLORES[genus][ZEPHYRUM][
        ZEPHYRUM], COLORES[genus][ZEPHYRUM][I],
        COLORES[genus][ZEPHYRUM][II], FALSUM);
    summum = statua_structor_materia(s, COLORES[genus][I][ZEPHYRUM],
        COLORES[genus][I][I], COLORES[genus][I][II], FALSUM);
    (vacuum)statua_structor_materia_nivalis(s, corpus, FALSUM);
    (vacuum)statua_structor_materia_nivalis(s, summum, FALSUM);
    si (genus == UNDA_SOLUM_AQUA)
    {
        (vacuum)statua_structor_materiam_polire(s, corpus, 0.8f, 0.0f);
    }
    _tabulam_addere(s, corpus, summum, 0.0f, 0.0f, 0.75f, 0.85f,
        10.0f * (sors_f32(&sors) - 0.5f), &sors);
    per (n = ZEPHYRUM; n < II; n++)
    {
        f32 latus = n ? 1.0f : -1.0f;

        _tabulam_addere(s, corpus, summum, latus
            * (0.95f + 0.25f * sors_f32(&sors)), -0.35f, 0.5f, 0.5f
            + 0.45f * sors_f32(&sors), latus * (18.0f + 14.0f
            * sors_f32(&sors)), &sors);
    }
    redde statua_structor_finire(s);
}

UndaPictura*
unda_pictura_creare (
    Piscina* piscina)
{
    UndaPictura* p = (UndaPictura*)piscina_conari_allocare(piscina,
        magnitudo(UndaPictura));
            i32 g;
            i32 f;

    si (!p)
    {
        redde NIHIL;
    }
    memset(p, ZEPHYRUM, magnitudo(*p));
    sors_seminare(&p->sors, LXXVII, ZEPHYRUM);
    per (g = ZEPHYRUM; g < UNDA_SOLUM_GENERA; g++)
    {
        per (f = ZEPHYRUM; f < FORMAE; f++)
        {
            constans Statua* s = _glebam_struere(piscina, (UndaSolum)g,
                f);

            si (!s)
            {
                redde NIHIL;
            }
            p->matrices[g][f] = (StereometriaMatrix*)
                piscina_conari_allocare(piscina,
                    ((memoriae_index)s->nodorum + I)
                        * magnitudo(StereometriaMatrix));
            si (!p->matrices[g][f])
            {
                redde NIHIL;
            }
            statua_positura(s, -I, 0.0f, p->matrices[g][f]);
            p->statuae[g][f] = s;
        }
    }
    redde p;
}


/* ==================================================
 * Gradus
 * ================================================== */

/* gleba in (dextrorsum, ante) ab unda, in plano clivi eius */
interior Gleba*
_glebam_addere (
           UndaPictura* p,
    constans UndaLusor* u,
             UndaSolum  genus,
                   f32  dextrorsum,
                   f32  ante)
{
    Gleba* g    = &p->glebae[p->proxima];
      f64  r    = (f64)(u->facies * STEREOMETRIA_PI / 180.0f);
      f64  c    = (f64)(u->inclinatio * STEREOMETRIA_PI / 180.0f);
      f32  s_x  = (f32)sin(r);
      f32  s_z  = (f32)cos(r);

    p->proxima     = (p->proxima + I) % UNDA_GLEBAE_MAXIMAE;
    g->vivit       = VERUM;
    g->genus       = genus;
    g->forma       = sors_intra(&p->sors, FORMAE);
    g->x           = u->x + s_x * ante * (f32)cos(c) + s_z * dextrorsum;
    g->y           = u->y + ante * (f32)sin(c);
    g->z           = u->z + s_z * ante * (f32)cos(c) - s_x * dextrorsum;
    g->facies      = u->facies + 24.0f * (sors_f32(&p->sors) - 0.5f);
    g->inclinatio  = u->inclinatio;
    g->scala       = 0.9f + 0.25f * sors_f32(&p->sors);
    g->tempus      = 0.0f;
    g->manet       = MANENDI_TEMPUS;
    g->cadit       = CADENDI_TEMPUS;
    redde g;
}

/* arcus glebarum maiorum ante locum ubi unda finita est */
interior vacuum
_cristam_addere (
           UndaPictura* p,
    constans UndaLusor* u,
             UndaSolum  genus)
{
    i32 k;

    per (k = ZEPHYRUM; k < CRISTAE_GLEBAE; k++)
    {
          f32  t = (f32)k / (f32)(CRISTAE_GLEBAE - I) * 2.0f - 1.0f;
          f32  a = t < 0.0f ? -t : t;
        Gleba* g = _glebam_addere(p, u, genus, t * 4.2f,
            2.4f - 1.5f * a * a);

        g->facies  = u->facies + 34.0f * t
            + 10.0f * (sors_f32(&p->sors) - 0.5f);
        g->scala   = CRISTAE_SCALA * (1.0f - 0.45f * a)
            * (0.9f + 0.2f * sors_f32(&p->sors));
        g->tempus  = -0.06f * a;
        g->manet   = genus == UNDA_SOLUM_AQUA ? CRISTAE_AQUAE
            : u->desiluit ? CRISTAE_SALTUS : CRISTAE_TEMPUS;
        g->cadit   = CRISTAE_CADENDI;
    }
}

b32
unda_picturam_gradui (
           UndaPictura* p,
    constans UndaLusor* u,
             UndaSolum  genus,
                   f32  secundae)
{
    b32 vivunt = FALSUM;
    i32 k;

    per (k = ZEPHYRUM; k < UNDA_GLEBAE_MAXIMAE; k++)
    {
        Gleba* g = &p->glebae[k];

        si (!g->vivit)
        {
            perge;
        }
        g->tempus += secundae;
        si (g->tempus > SURGENDI_TEMPUS + g->manet + g->cadit)
        {
            g->vivit = FALSUM;
            perge;
        }
        vivunt = VERUM;
    }
    si (u->incepit || u->via < p->via)
    {
        p->via = u->via - INTERVALLUM;
    }
    si (u->vehitur && !u->volat)
    {
        /* per gradum paucae: unda celerior rarior fit */
        si (u->via - p->via > III * INTERVALLUM)
        {
            p->via = u->via - III * INTERVALLUM;
        }
        dum (u->via - p->via >= INTERVALLUM)
        {
            p->via += INTERVALLUM;
            (vacuum)_glebam_addere(p, u, genus,
                0.7f * (sors_f32(&p->sors) - 0.5f),
                ANTE - (u->via - p->via));
        }
        vivunt = VERUM;
    }
    alioquin
    {
        p->via = u->via;
    }
    si (u->finita && (u->desiluit || !u->volat))
    {
        _cristam_addere(p, u, genus);
        vivunt = VERUM;
    }
    redde vivunt;
}


/* ==================================================
 * Locatio
 * ================================================== */

/* quanta pars extra solum est, 0 .. 1; erumpens paulum transilit */
interior f32
_eminentia (
    constans Gleba* g)
{
    f32 t = g->tempus;

    si (t <= 0.0f)
    {
        redde 0.0f;
    }
    si (t < SURGENDI_TEMPUS)
    {
        t = 1.0f - t / SURGENDI_TEMPUS;
        redde 1.0f - t * t * t;
    }
    t -= SURGENDI_TEMPUS + g->manet;
    si (t <= 0.0f)
    {
        redde 1.0f;
    }
    t /= g->cadit;
    redde t >= 1.0f ? 0.0f : 1.0f - t * t;
}

/* clivus loci: +z ante, @inclinatio gradus sursum */
interior StereometriaMatrix
_clivus (
    f32 facies,
    f32 inclinatio)
{
    redde stereometria_multiplicare(
        stereometria_rotatio_y(facies * STEREOMETRIA_PI / 180.0f),
        stereometria_rotatio_x(-inclinatio * STEREOMETRIA_PI / 180.0f));
}

i32
unda_picturam_locare (
    constans UndaPictura* p,
           StatuaLocatae* index)
{
    i32 n = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < UNDA_GLEBAE_MAXIMAE; k++)
    {
         constans Gleba* g = &p->glebae[k];
           StatuaLocata  l;
                    f32  e;
     StereometriaMatrix  scala;

        e = g->vivit ? _eminentia(g) : 0.0f;
        si (e <= 0.0f)
        {
            perge;
        }
        scala              = stereometria_identitas();
        scala.e[ZEPHYRUM]  = g->scala;
        scala.e[V]         = g->scala;
        scala.e[X]         = g->scala;
        scala.e[XIII]      = -(1.0f - e) * PROFUNDUM * g->scala;
        l.statua           = p->statuae[g->genus][g->forma];
        l.matrices         = p->matrices[g->genus][g->forma];
        l.sphaerae         = NIHIL;
        l.locatio   = stereometria_multiplicare(
            stereometria_translatio(stereometria_vector(g->x, g->y,
                g->z)), stereometria_multiplicare(_clivus(g->facies,
                    g->inclinatio), scala));
        n += statua_locatae_seriem_addere(index, &l, I);
    }
    redde n;
}

vacuum
unda_picturam_corpori (
    constans UndaLusor* u,
          StatuaLocata* locata)
{
    StereometriaVector pes;
    StereometriaMatrix m;

    si (!u->vehitur)
    {
        redde;
    }
    /* circa pedes: columna translationis locationis */
    pes = stereometria_vector(locata->locatio.e[XII],
        locata->locatio.e[XIII], locata->locatio.e[XIV]);
    m = stereometria_multiplicare(_clivus(u->facies, u->inclinatio
        * CORPORIS_CLIVUS + CORPORIS_PRONUM), stereometria_rotatio_y(
        (CORPORIS_VERSIO - u->facies) * STEREOMETRIA_PI / 180.0f));
    m = stereometria_multiplicare(stereometria_translatio(pes),
        stereometria_multiplicare(m, stereometria_translatio(
            stereometria_vector(-pes.x, -pes.y, -pes.z))));
    locata->locatio = stereometria_multiplicare(m, locata->locatio);
}

vacuum
unda_picturam_purgare (
    UndaPictura* p)
{
    memset(p->glebae, ZEPHYRUM, magnitudo(p->glebae));
}
