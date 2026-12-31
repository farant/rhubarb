/* oppidum_cedens.c - vide include/oppidum_cedens.h */
#include "oppidum_cedens.h"
#include "mundus_oculi_situs.h"
#include "oppidum_rete.h"
#include <math.h>

#define PUNCTA_LINEAE     XLVIII
#define SUBGRUNDA_VIAE    2.0f     /* ante facies: tectum officinae */
#define SUBGRUNDA_LATERIS 0.25f    /* taeniae; ultra: paries vicini */
/* PARIES PROPINQUUS: radii per schirmam; domus quae prope oculum partem
 * magnam tegit cedit etsi personam ipsam non celat */
#define RADII_LATITUDO    IX
#define RADII_ALTITUDO    V
#define RADII_GRADUS      0.3f
#define RADII_LONGITUDO   3.0f
#define SEMI_CAMPUS       0.5f     /* tangens; schirma XVI ad IX */
#define PARS_CEDENDI      0.34f    /* incipit */
#define PARS_MANENDI      0.2f     /* iam cedens pergit */
#define DOMUS_VISAE       VIII
#define SUPRA_SOLUM       0.25f
#define PRAEDICTIONES     III
#define PRAEDICTIO        0.13f    /* secundae inter praedictiones */
#define MOTUS_MAXIMUS     40.0f    /* ultra: sectio, non motus */

interior f32
_mundi (
    s32 valor,
    f32 origo)
{
    redde (f32)valor / (f32)OPPIDUM_UNITAS + origo;
}

/* domus cuius punctum mundi est, subgrundis computatis; -I nulla */
interior s32
_domus_puncti (
    constans OppidumLocus* locus,
                      f32  x,
                      f32  z)
{
    hic_manens constans f32 GRADUS[V][II] = { { 0.0f, 0.0f },
        { 1.2f, 0.0f }, { -1.2f, 0.0f }, { 0.0f, 1.2f },
        { 0.0f, -1.2f } };
    i32 k;

    per (k = ZEPHYRUM; k < V; k++)
    {
        StereometriaVector p = oppidum_loci_in_oppidum(locus,
            stereometria_vector(x + GRADUS[k][ZEPHYRUM], 0.0f, z
                + GRADUS[k][I]));
        s32 index = oppidum_in_aedificio(locus->oppidum, (s32)(p.x
            * (f32)OPPIDUM_UNITAS), (s32)(p.z * (f32)OPPIDUM_UNITAS));

        si (index >= ZEPHYRUM)
        {
            redde index;
        }
    }
    redde -I;
}

/* domum petere: locus suus, aut vacuus, aut nullus */
interior vacuum
_domum_signare (
    OppidumCedentes* c,
                b32* petita,
                s32  index)
{
    i32 k;
    i32 vacuus = OPPIDUM_CEDENTES;

    per (k = ZEPHYRUM; k < OPPIDUM_CEDENTES; k++)
    {
        si (c->vires[k] > 0.0f && c->indices[k] == index)
        {
            petita[k] = VERUM;
            redde;
        }
        si (!(c->vires[k] > 0.0f) && vacuus == OPPIDUM_CEDENTES)
        {
            vacuus = k;
        }
    }
    si (vacuus < OPPIDUM_CEDENTES)
    {
        c->indices[vacuus]  = index;
        c->vires[vacuus]    = 0.0001f;
        petita[vacuus]      = VERUM;
    }
}

interior f32
_ad_finem (
    f32 vis,
    b32 crescit,
    f32 secundae)
{
    vis += crescit ? secundae / OPPIDUM_CEDENTIS_ORTUS
        : -secundae / OPPIDUM_CEDENTIS_REDITUS;
    redde vis < 0.0f ? 0.0f : vis > 1.0f ? 1.0f : vis;
}

/* domus propinquas quae magnam schirmae partem tegunt petere. Oculus ad
 * scopum (d) spectat */
interior vacuum
_propinquas_signare (
          OppidumCedentes* c,
    constans OppidumLocus* locus,
     constans MundusSolum* solum,
       StereometriaVector  oculus,
       StereometriaVector  d,
                      s32  propria,
                      b32* petita)
{
    s32 indices[DOMUS_VISAE];
    s32 numeri[DOMUS_VISAE];
    s32 visae = ZEPHYRUM;
    f32 plana = (f32)sqrt((f64)(d.x * d.x + d.z * d.z)) + 0.001f;
    f32 longa = (f32)sqrt((f64)(plana * plana + d.y * d.y));
    f32 finis = longa * 0.7f < RADII_LONGITUDO ? longa * 0.7f
        : RADII_LONGITUDO;
    s32 a;
    s32 b;
    s32 n;
    s32 k;

    d.x /= longa;
    d.y /= longa;
    d.z /= longa;
    per (a = ZEPHYRUM; a < RADII_LATITUDO; a++)
    {
        per (b = ZEPHYRUM; b < RADII_ALTITUDO; b++)
        {
            f32 u = (((f32)a + 0.5f) / (f32)RADII_LATITUDO * 2.0f
                - 1.0f) * SEMI_CAMPUS * 16.0f / 9.0f;
            f32 v = (((f32)b + 0.5f) / (f32)RADII_ALTITUDO * 2.0f
                - 1.0f) * SEMI_CAMPUS;
            /* dextrorsum (-z, 0, x) / plana; sursum ex utroque */
            f32 h_x = d.x * longa / plana;
            f32 h_z = d.z * longa / plana;
            f32 r_x = d.x - h_z * u - h_x * d.y * v;
            f32 r_y = d.y + plana / longa * v;
            f32 r_z = d.z + h_x * u - h_z * d.y * v;

            per (n = I; (f32)n * RADII_GRADUS < finis; n++)
            {
                f32 t = (f32)n * RADII_GRADUS;
                f32 x = oculus.x + r_x * t;
                f32 z = oculus.z + r_z * t;
                f32 y = 0.0f;
                s32 index;

                si (   !mundus_solum_summum(solum, x, z, &y)
                    || oculus.y + r_y * t >= y)
                {
                    perge;
                }
                index = _domus_puncti(locus, x, z);
                per (k = ZEPHYRUM; k < visae && indices[k] != index;
                    k++)
                {
                }
                si (   index >= ZEPHYRUM && index != propria
                    && k < DOMUS_VISAE)
                {
                    si (k == visae)
                    {
                        indices[k]  = index;
                        numeri[k]   = ZEPHYRUM;
                        visae++;
                    }
                    numeri[k]++;
                }
                frange;
            }
        }
    }
    per (k = ZEPHYRUM; k < visae; k++)
    {
        f32 limen = PARS_CEDENDI;
        i32 i;

        per (i = ZEPHYRUM; i < OPPIDUM_CEDENTES; i++)
        {
            si (c->vires[i] > 0.0f && c->indices[i] == indices[k])
            {
                limen = PARS_MANENDI;
            }
        }
        si ((f32)numeri[k] > limen * (f32)(RADII_LATITUDO
            * RADII_ALTITUDO))
        {
            _domum_signare(c, petita, indices[k]);
        }
    }
}

/* motum oculi et personae notare; sectio motum delet */
interior vacuum
_motum_notare (
          OppidumCedentes* c,
       StereometriaVector  oculus,
    constans MundusCorpus* corpus,
                      f32  secundae)
{
    f32 loci[VI];
    f32 pondus = secundae / 0.08f;
    b32 sectio = !c->notus;
    i32 k;

    loci[ZEPHYRUM]  = oculus.x;
    loci[I]         = oculus.y;
    loci[II]        = oculus.z;
    loci[III]       = corpus->x;
    loci[IV]        = corpus->y;
    loci[V]         = corpus->z;
    si (!(secundae > 0.0f))
    {
        redde;
    }
    pondus = pondus > 1.0f ? 1.0f : pondus;
    per (k = ZEPHYRUM; k < VI; k++)
    {
        f32 v = (loci[k] - c->priora[k]) / secundae;

        sectio = sectio || v > MOTUS_MAXIMUS || v < -MOTUS_MAXIMUS;
    }
    per (k = ZEPHYRUM; k < VI; k++)
    {
        c->motus[k] = sectio ? 0.0f : c->motus[k] + ((loci[k]
            - c->priora[k]) / secundae - c->motus[k]) * pondus;
        c->priora[k] = loci[k];
    }
    c->notus = VERUM;
}

vacuum
oppidum_cedentes_curare (
          OppidumCedentes* c,
    constans OppidumLocus* locus,
     constans MundusSolum* solum,
       StereometriaVector  oculus,
    constans MundusCorpus* corpus,
                      f32  altitudo,
                      f32  secundae)
{
                   b32 petita[OPPIDUM_CEDENTES];
                   b32 ceterum = FALSUM;
                   s32 propria;
                   s32 linea;
                   s32 gradus;
    StereometriaVector p;
                   i32 k;

    si (!c || !locus || !locus->oppidum || !solum || !corpus)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < OPPIDUM_CEDENTES; k++)
    {
        petita[k] = FALSUM;
    }
    p = oppidum_loci_in_oppidum(locus, stereometria_vector(corpus->x,
        corpus->y, corpus->z));
    propria = oppidum_in_aedificio(locus->oppidum, (s32)(p.x
        * (f32)OPPIDUM_UNITAS), (s32)(p.z * (f32)OPPIDUM_UNITAS));
    _motum_notare(c, oculus, corpus, secundae);
    /* nunc (lineae tres), deinde praedictiones (una) */
    per (gradus = -I; gradus <= I + PRAEDICTIONES; gradus++)
    {
        f32 mox    = gradus > I ? (f32)(gradus - I) * PRAEDICTIO : 0.0f;
        f32 o_x    = oculus.x + c->motus[ZEPHYRUM] * mox;
        f32 o_y    = oculus.y + c->motus[I] * mox;
        f32 o_z    = oculus.z + c->motus[II] * mox;
        f32 c_x    = corpus->x + c->motus[III] * mox;
        f32 c_z    = corpus->z + c->motus[V] * mox;
        f32 d_x    = c_x - o_x;
        f32 d_z    = c_z - o_z;
        f32 longa  = (f32)sqrt((f64)(d_x * d_x + d_z * d_z)) + 0.001f;
        f32 meta_x;
        f32 meta_y;
        f32 meta_z;
        f32 prior = o_y;

        linea   = gradus > I ? ZEPHYRUM : gradus;
        meta_x  = c_x - d_z / longa * 0.3f * (f32)linea;
        meta_z  = c_z + d_x / longa * 0.3f * (f32)linea;
        meta_y  = corpus->y + c->motus[IV] * mox + altitudo
            * MUNDUS_OCULI_SCOPUS;

        per (k = ZEPHYRUM; k < PUNCTA_LINEAE; k++)
        {
            f32 u    = (f32)k / (f32)PUNCTA_LINEAE;
            f32 x    = o_x + (meta_x - o_x) * u;
            f32 z    = o_z + (meta_z - o_z) * u;
            f32 alt  = o_y + (meta_y - o_y) * u;
            f32 y    = 0.0f;
            s32 index;

            si (   !(mundus_solum_summum(solum, x, z, &y) && alt < y)
                && !(mundus_solum_lamina(solum, x, z, &y)
                    && (prior < y) != (alt < y)))
            {
                prior = alt;
                perge;
            }
            prior = alt;
            index = _domus_puncti(locus, x, z);
            si (index >= ZEPHYRUM && index != propria)
            {
                _domum_signare(c, petita, index);
            }
            alioquin si (gradus <= I)
            {
                ceterum = VERUM;
            }
        }
    }
    _propinquas_signare(c, locus, solum, oculus,
        stereometria_vector(corpus->x - oculus.x, corpus->y + altitudo
            * MUNDUS_OCULI_SCOPUS - oculus.y, corpus->z - oculus.z),
        propria, petita);
    per (k = ZEPHYRUM; k < OPPIDUM_CEDENTES; k++)
    {
        c->vires[k] = _ad_finem(c->vires[k], petita[k], secundae);
    }
    c->ceterum = _ad_finem(c->ceterum, ceterum, secundae);
}

b32
oppidum_cedentem_describere (
    constans OppidumCedentes* c,
       constans OppidumLocus* locus,
                         i32  k,
                         f32* anguli,
                         f32* planum)
{
    constans OppidumAedificium* a;
                           f32  x[IV];
                           f32  z[IV];
                           f32  via_x;
                           f32  via_z;
                           f32  latus_x;
                           f32  latus_z;
                           f32  longa;
                           f32  summum;
                           f32  imum;
                           f32  clivus;
                           f32  area = 0.0f;
                           s32  n;

    si (   !c || !locus || !locus->oppidum || !anguli || !planum
        || k >= OPPIDUM_CEDENTES || !(c->vires[k] > 0.0f))
    {
        redde FALSUM;
    }
    a = &locus->oppidum->aedificia[c->indices[k]];
    per (n = ZEPHYRUM; n < IV; n++)
    {
        f32 p[III];

        oppidum_retis_locus(locus, a->x[n], ZEPHYRUM, a->z[n], p);
        x[n] = p[ZEPHYRUM];
        z[n] = p[II];
    }
    /* ab via superiore ad inferiorem; a sinistro ad dextrum */
    via_x    = (x[II] + x[III] - x[ZEPHYRUM] - x[I]) * 0.5f;
    via_z    = (z[II] + z[III] - z[ZEPHYRUM] - z[I]) * 0.5f;
    longa    = (f32)sqrt((f64)(via_x * via_x + via_z * via_z)) + 0.001f;
    via_x    /= longa;
    via_z    /= longa;
    latus_x  = x[I] + x[II] - x[ZEPHYRUM] - x[III];
    latus_z  = z[I] + z[II] - z[ZEPHYRUM] - z[III];
    summum   = (f32)sqrt((f64)(latus_x * latus_x + latus_z * latus_z))
        + 0.001f;
    latus_x /= summum;
    latus_z /= summum;
    per (n = ZEPHYRUM; n < IV; n++)
    {
        f32 v = n < II ? -SUBGRUNDA_VIAE : SUBGRUNDA_VIAE;
        f32 l = n == ZEPHYRUM || n == III ? -SUBGRUNDA_LATERIS
            : SUBGRUNDA_LATERIS;

        anguli[n * II]      = x[n] + via_x * v + latus_x * l;
        anguli[n * II + I]  = z[n] + via_z * v + latus_z * l;
    }
    per (n = ZEPHYRUM; n < IV; n++)
    {
        s32 m = ((n + I) & III) * II;

        area += anguli[n * II] * anguli[m + I] - anguli[m]
            * anguli[n * II + I];
    }
    si (area < 0.0f)
    {
        /* circuitus vertitur: 0 I II III fit I 0 III II, ut latera
         * secundum et quartum maneant (umbrator ea ita legit) */
        per (n = ZEPHYRUM; n < II; n++)
        {
            f32 t;

            t               = anguli[n];
            anguli[n]       = anguli[n + II];
            anguli[n + II]  = t;
            t               = anguli[n + IV];
            anguli[n + IV]  = anguli[n + VI];
            anguli[n + VI]  = t;
        }
    }
    summum            = _mundi(a->limen_superum, locus->libra);
    imum              = _mundi(a->limen_inferum, locus->libra);
    clivus            = (imum - summum) / longa;
    planum[ZEPHYRUM]  = via_x * clivus;
    planum[I]         = via_z * clivus;
    planum[II]        = summum + SUPRA_SOLUM - clivus * ((x[ZEPHYRUM]
        + x[I]) * 0.5f * via_x + (z[ZEPHYRUM] + z[I]) * 0.5f * via_z);
    redde VERUM;
}
