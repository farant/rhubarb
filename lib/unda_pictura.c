/* unda_pictura.c - vide unda_pictura.h */

#include "unda_pictura.h"
#include "sors.h"
#include "statua_structor.h"
#include "stereometria.h"

#include <math.h>
#include <string.h>

#define FORMAE            III
#define INTERVALLUM       0.6f      /* unitates viae inter glebas */
#define SECTIO_PICTA      0.25f     /* minor glebas non iacit */
#define ANTE              1.1f      /* glebae ante undam surgunt */
#define SURGENDI_TEMPUS   0.10f
#define MANENDI_TEMPUS    0.09f
#define CADENDI_TEMPUS    0.34f
#define PROFUNDUM         1.5f      /* unde surgunt, quo recidunt */
/* saxum longum quo persona stat */
#define SAXI_ANULI        VII
#define SAXI_LATERA       VIII
#define SAXI_ORTUS        9.0f      /* pars per s: surgit, mergitur */
#define SAXI_OCCASUS      3.5f
#define SAXI_PROFUNDUM    3.2f
#define GLEBAE_ELATIO     0.45f     /* pars altitudinis pedum */
/* crista ubi unda finitur */
#define GLEBAE_SUMMUM     0.85f     /* scala 1 */
#define GLEBAE_INFRA      0.15f     /* summum infra pedes manet */
#define GLEBAE_DEMISSIO   1.35f     /* maxima: ora super terram exstat */

#define CRISTAE_GLEBAE    VII
#define CRISTAE_TEMPUS    7.0f
#define CRISTAE_SALTUS    1.5f      /* post saltum */
#define CRISTAE_AQUAE     0.35f
#define CRISTAE_CADENDI   1.2f
#define CRISTAE_SCALA     1.7f
/* crista inter oculum et personam minuitur. Gleba (vide _glebam_struere)
 * fere ovum est: semiaxes et medium eius, scala 1 */
#define OVI_LATUS         1.9f
#define OVI_ALTUM         1.3f
#define OVI_LONGUM        1.1f
#define OVI_MEDIUM_Y      -0.2f
#define OVI_MEDIUM_Z      -0.35f
#define CRISTAE_CLAUSA    1.25f     /* semiaxes: intra nihil pingitur */
#define CRISTAE_APERTA    2.0f      /* ultra tota exstat */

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
          b32 cristae;      /* altior pedibus esse licet */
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
       constans Statua* saxa[UNDA_SOLUM_GENERA];
    StereometriaMatrix* saxorum_matrices[UNDA_SOLUM_GENERA];
             UndaSolum  saxi_genus;
                   f32  saxi_eminet;    /* 0 sub terra .. 1 */
    StereometriaVector  saxi_locus;     /* summum sub pedibus */
                   f32  saxi_facies;
                   f32  saxi_inclinatio;
                 Gleba  glebae[UNDA_GLEBAE_MAXIMAE];
                   i32  proxima;
                   b32  spectatur;
    StereometriaVector  oculus;
    StereometriaVector  persona;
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

/* saxum longum, semisepultum: summum planum in y 0 sub pedibus, rostrum
 * ante eminet et paulum surgit, alvus alte sub terram it */
interior constans Statua*
_saxum_struere (
      Piscina* piscina,
    UndaSolum  genus)
{
    /* z, semilatitudo, summum, imum */
    hic_manens constans f32 ANULI[SAXI_ANULI][IV] = {
        { -1.9f, 0.18f, -0.75f, -1.3f }, { -1.35f, 0.62f, -0.22f,
            -2.6f },
        { -0.5f, 0.86f, 0.0f, -3.0f }, { 0.55f, 0.84f, 0.0f, -3.0f },
        { 1.5f, 0.66f, 0.1f, -2.3f }, { 2.35f, 0.42f, 0.24f, -1.2f },
        { 2.95f, 0.1f, 0.3f, -0.15f }
    };
    /* circuitus: x pars semilatitudinis, y pars inter imum et summum */
    hic_manens constans f32 CIRCUITUS[SAXI_LATERA][II] = {
        { -0.62f, 1.0f }, { 0.62f, 1.0f }, { 1.0f, 0.8f }, { 0.95f,
            0.45f },
        { 0.4f, 0.0f }, { -0.4f, 0.0f }, { -0.95f, 0.45f }, { -1.0f,
            0.8f }
    };
    StereometriaVector  v[SAXI_ANULI][SAXI_LATERA];
    StereometriaVector  intus  = stereometria_vector(0.0f, -0.6f, 0.4f);
        StatuaStructor* s      = statua_structor_creare(piscina);
                  Sors  sors;
                   s32  corpus;
                   s32  summum;
                   i32  a;
                   i32  k;

    si (!s)
    {
        redde NIHIL;
    }
    sors_seminare(&sors, CCXI, ZEPHYRUM);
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
    per (a = ZEPHYRUM; a < SAXI_ANULI; a++)
    {
        per (k = ZEPHYRUM; k < SAXI_LATERA; k++)
        {
            constans f32* q      = ANULI[a];
                     f32  t      = CIRCUITUS[k][I];
                     f32  asper  = k < II ? 0.05f : 0.22f;

            v[a][k] = stereometria_vector(
                CIRCUITUS[k][ZEPHYRUM] * q[I]
                    * (0.92f + 0.2f * sors_f32(&sors)),
                q[III] + (q[II] - q[III]) * t
                    + asper * (sors_f32(&sors) - 0.5f),
                q[ZEPHYRUM] + asper * (sors_f32(&sors) - 0.5f));
        }
    }
    per (a = ZEPHYRUM; a + I < SAXI_ANULI; a++)
    {
        per (k = ZEPHYRUM; k < SAXI_LATERA; k++)
        {
            i32 q        = (k + I) % SAXI_LATERA;
            s32 materia  = k == ZEPHYRUM || k == I
                || k == SAXI_LATERA - I ? summum : corpus;

            statua_structor_triangulum(s, materia, v[a][k], v[a][q],
                v[a + I][q], intus, NIHIL);
            statua_structor_triangulum(s, materia, v[a][k],
                v[a + I][q], v[a + I][k], intus, NIHIL);
        }
    }
    per (k = I; k + I < SAXI_LATERA; k++)
    {
        statua_structor_triangulum(s, corpus, v[ZEPHYRUM][ZEPHYRUM],
            v[ZEPHYRUM][k], v[ZEPHYRUM][k + I], intus, NIHIL);
        statua_structor_triangulum(s, corpus,
            v[SAXI_ANULI - I][ZEPHYRUM], v[SAXI_ANULI - I][k],
            v[SAXI_ANULI - I][k + I], intus, NIHIL);
    }
    redde statua_structor_finire(s);
}

/* matrices quietis statuae; NIHIL si memoria deficit */
interior StereometriaMatrix*
_matrices_quietis (
            Piscina* piscina,
    constans Statua* s)
{
    StereometriaMatrix* m = s ? (StereometriaMatrix*)
        piscina_conari_allocare(piscina, ((memoriae_index)s->nodorum
            + I)
            * magnitudo(StereometriaMatrix)) : NIHIL;

    si (m)
    {
        statua_positura(s, -I, 0.0f, m);
    }
    redde m;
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

            p->matrices[g][f]  = _matrices_quietis(piscina, s);
            p->statuae[g][f]   = s;
            si (!p->matrices[g][f])
            {
                redde NIHIL;
            }
        }
        p->saxa[g] = _saxum_struere(piscina, (UndaSolum)g);
        p->saxorum_matrices[g] = _matrices_quietis(piscina,
            p->saxa[g]);
        si (!p->saxorum_matrices[g])
        {
            redde NIHIL;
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

    p->proxima  = (p->proxima + I) % UNDA_GLEBAE_MAXIMAE;
    g->vivit    = VERUM;
    g->cristae  = FALSUM;
    g->genus    = genus;
    g->forma    = sors_intra(&p->sors, FORMAE);
    g->x        = u->x + s_x * ante * (f32)cos(c) + s_z * dextrorsum;
    /* cum pedibus: glebae altius surgunt ubi unda altius fert */
    g->y           = u->libra + ante * (f32)sin(c)
        + GLEBAE_ELATIO * u->mores.altitudo * (f32)cos(c);
    g->z           = u->z + s_z * ante * (f32)cos(c) - s_x * dextrorsum;
    g->facies      = u->facies + 24.0f * (sors_f32(&p->sors) - 0.5f);
    g->inclinatio  = u->inclinatio;
    g->scala       = (0.9f + 0.25f * sors_f32(&p->sors))
        * (1.0f + 0.4f * u->festinatio);
    g->tempus  = 0.0f;
    g->manet   = MANENDI_TEMPUS;
    g->cadit   = CADENDI_TEMPUS;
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

        g->cristae  = VERUM;
        g->facies   = u->facies + 34.0f * t
            + 10.0f * (sors_f32(&p->sors) - 0.5f);
        g->scala   = CRISTAE_SCALA * (1.0f - 0.45f * a)
            * (0.9f + 0.2f * sors_f32(&p->sors));
        g->tempus  = -0.06f * a;
        g->manet   = genus == UNDA_SOLUM_AQUA ? CRISTAE_AQUAE
            : u->desiluit ? CRISTAE_SALTUS : CRISTAE_TEMPUS;
        g->cadit   = CRISTAE_CADENDI;
    }
}

/* saxum sub pedibus: dum unda terram tangit cum ea it; proiecta aut
 * finita ubi est manet et mergitur. Redde: videtur */
interior b32
_saxum_curare (
           UndaPictura* p,
    constans UndaLusor* u,
             UndaSolum  genus,
                   f32  dt)
{
    b32 fert   = u->vehitur && !u->volat;
    f64 r      = (f64)(u->facies * STEREOMETRIA_PI / 180.0f);
    f64 c      = (f64)(u->inclinatio * STEREOMETRIA_PI / 180.0f);
    f32 retro  = -(f32)sin(c) * u->mores.altitudo;

    si (fert)
    {
        p->saxi_genus  = genus;
        p->saxi_locus  = stereometria_vector(
            u->x + (f32)sin(r) * retro,
            u->libra + (f32)cos(c) * u->mores.altitudo,
            u->z + (f32)cos(r) * retro);
        p->saxi_facies      = u->facies;
        p->saxi_inclinatio  = unda_lusor_clivus_standi(u->inclinatio);
        p->saxi_eminet      += SAXI_ORTUS * dt;
        p->saxi_eminet      = p->saxi_eminet > 1.0f ? 1.0f
            : p->saxi_eminet;
        redde VERUM;
    }
    p->saxi_eminet -= SAXI_OCCASUS * dt;
    p->saxi_eminet = p->saxi_eminet < 0.0f ? 0.0f : p->saxi_eminet;
    redde p->saxi_eminet > 0.0f;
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
            si (u->sectio > SECTIO_PICTA || u->sectio < -SECTIO_PICTA)
            {
                /* foras, a versura aversa */
                  f32  latus = u->sectio > 0.0f ? -1.0f : 1.0f;
                Gleba* g     = _glebam_addere(p, u, genus, latus * (1.2f
                    + 0.5f * sors_f32(&p->sors)), -0.4f);

                g->facies  += latus * 40.0f;
                g->scala   *= 0.7f + 0.5f * latus * -u->sectio;
            }
        }
        vivunt = VERUM;
    }
    alioquin
    {
        p->via = u->via;
    }
    si (u->erumpit && !u->volat)
    {
        /* utrimque terra exilit */
        per (k = ZEPHYRUM; k < IV; k++)
        {
              f32  latus = k & I ? 1.0f : -1.0f;
            Gleba* g = _glebam_addere(p, u, genus, latus * (1.7f
                + 0.5f * (f32)(k >> I)), 0.4f - 1.1f * (f32)(k >> I));

            g->facies  += latus * 30.0f;
            g->scala   *= 1.3f;
        }
        vivunt = VERUM;
    }
    si (u->finita && (u->desiluit || !u->volat))
    {
        _cristam_addere(p, u, genus);
        vivunt = VERUM;
    }
    redde _saxum_curare(p, u, genus, secundae) || vivunt;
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

/* quantum demittenda sit gleba ne supra pedes emineat: in descensu
 * glebae a tergo altiores sunt et personam oculo celarent */
interior f32
_demissio (
    constans UndaPictura* p,
          constans Gleba* g)
{
    f32 d;

    si (g->cristae)
    {
        redde 0.0f;
    }
    d = g->y + GLEBAE_SUMMUM * g->scala + GLEBAE_INFRA
        - p->saxi_locus.y;
    redde d < 0.0f ? 0.0f : d > GLEBAE_DEMISSIO ? GLEBAE_DEMISSIO : d;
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

/* punctum mundi in ovo glebae: superficies eius ab origine I distat */
interior StereometriaVector
_in_ovo (
         constans Gleba* g,
     StereometriaMatrix  ad_glebam,
     StereometriaVector  punctum)
{
    StereometriaVector v = stereometria_punctum_transformare(ad_glebam,
        stereometria_vector(punctum.x - g->x, punctum.y - g->y,
            punctum.z - g->z), NIHIL);

    redde stereometria_vector(v.x / (g->scala * OVI_LATUS),
        (v.y / g->scala - OVI_MEDIUM_Y) / OVI_ALTUM,
        (v.z / g->scala - OVI_MEDIUM_Z) / OVI_LONGUM);
}

/* quanta pars glebae cristae exstare licet: linea ab oculo ad personam
 * libera maneat, et oculus ipse extra glebam. Gleba ultra personam
 * nihil celat */
interior f32
_apertura (
    constans UndaPictura* p,
          constans Gleba* g)
{
    StereometriaMatrix ad_glebam;
    StereometriaVector o;
    StereometriaVector v;
                   f32 longa;
                   f32 t;
                   f32 d;

    si (!p->spectatur || !g->cristae)
    {
        redde 1.0f;
    }
    ad_glebam = stereometria_multiplicare(
        stereometria_rotatio_x(g->inclinatio * STEREOMETRIA_PI
            / 180.0f),
        stereometria_rotatio_y(-g->facies * STEREOMETRIA_PI / 180.0f));
    o      = _in_ovo(g, ad_glebam, p->oculus);
    v      = stereometria_subtrahere(_in_ovo(g, ad_glebam, p->persona),
        o);
    longa  = (f32)sqrt((f64)(v.x * v.x + v.y * v.y + v.z * v.z));
    /* via ab oculo ad locum medio glebae proximum */
    t      = longa > 0.001f
        ? -(o.x * v.x + o.y * v.y + o.z * v.z) / longa : 0.0f;
    d      = t > longa ? t - longa : 0.0f;
    t      = t < 0.0f || !(longa > 0.001f) ? 0.0f
        : (t > longa ? longa : t) / longa;
    o      = stereometria_addere(o, stereometria_scalare(v, t));
    d      += (f32)sqrt((f64)(o.x * o.x + o.y * o.y + o.z * o.z));
    d      = (d - CRISTAE_CLAUSA) / (CRISTAE_APERTA - CRISTAE_CLAUSA);
    redde d < 0.0f ? 0.0f : d > 1.0f ? 1.0f : d;
}

vacuum
unda_picturam_spectare (
           UndaPictura* p,
    StereometriaVector  oculus,
    StereometriaVector  persona)
{
    p->spectatur  = VERUM;
    p->oculus     = oculus;
    p->persona    = persona;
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
                    f32  mensura;
     StereometriaMatrix  scala;

        e = g->vivit ? _eminentia(g) : 0.0f;
        /* minuitur, non demittitur: crista post saltum in aere pendere
         * potest, ubi demissa in lineam caderet */
        mensura = e > 0.0f ? g->scala * _apertura(p, g) : 0.0f;
        si (mensura <= 0.01f)
        {
            perge;
        }
        scala              = stereometria_identitas();
        scala.e[ZEPHYRUM]  = mensura;
        scala.e[V]         = mensura;
        scala.e[X]         = mensura;
        scala.e[XIII]      = -(1.0f - e) * PROFUNDUM * g->scala;
        l.statua           = p->statuae[g->genus][g->forma];
        l.matrices         = p->matrices[g->genus][g->forma];
        l.sphaerae         = NIHIL;
        l.locatio   = stereometria_multiplicare(
            stereometria_translatio(stereometria_vector(g->x,
                g->y - _demissio(p, g), g->z)),
                stereometria_multiplicare(_clivus(g->facies,
                    g->inclinatio), scala));
        n += statua_locatae_seriem_addere(index, &l, I);
    }
    si (p->saxi_eminet > 0.0f)
    {
        StatuaLocata l;
                 f32 e = 1.0f - p->saxi_eminet;

        l.statua    = p->saxa[p->saxi_genus];
        l.matrices  = p->saxorum_matrices[p->saxi_genus];
        l.sphaerae  = NIHIL;
        l.locatio   = stereometria_multiplicare(
            stereometria_translatio(p->saxi_locus),
            stereometria_multiplicare(_clivus(p->saxi_facies,
                p->saxi_inclinatio), stereometria_translatio(
                stereometria_vector(0.0f, -e * e * SAXI_PROFUNDUM,
                    0.0f))));
        n += statua_locatae_seriem_addere(index, &l, I);
    }
    redde n;
}

vacuum
unda_picturam_purgare (
    UndaPictura* p)
{
    memset(p->glebae, ZEPHYRUM, magnitudo(p->glebae));
    p->saxi_eminet = 0.0f;
}
