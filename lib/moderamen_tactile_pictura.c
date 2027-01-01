/* moderamen_tactile_pictura.c - vide moderamen_tactile_pictura.h */

#include "moderamen_tactile_pictura.h"
#include "chorda.h"
#include "delineare_mandata.h"
#include "tabula_pixelorum.h"
#include <math.h>
#include <string.h>

#define MARGO_LATITUDO   1.6f       /* puncta */
#define GLOBUS_RADIUS    25.0f
#define TITULI_PARS      0.82f      /* latitudinis bullae */
#define TITULI_ALTITUDO  0.35f      /* altitudinis bullae */
#define TITULI_SCALA     IV

b32
moderamen_tactile_picturam_initiare (
    ModeramenTactilePictura* p,
                    Pictrix* pictrix)
{
    memset(p, ZEPHYRUM, magnitudo(*p));
    p->parata = lamina_initiare(&p->fons, pictrix);
    redde p->parata;
}

interior vacuum
_vacare (
    ModeramenTactilePictura* p)
{
    i32 k;

    per (k = ZEPHYRUM; k < MODERAMEN_TACTILE_BULLAE; k++)
    {
        lamina_vacare(&p->solutae[k]);
        lamina_vacare(&p->pressae[k]);
        p->solutae[k]  = p->fons;
        p->pressae[k]  = p->fons;
    }
    lamina_vacare(&p->anulus);
    lamina_vacare(&p->globus);
    p->anulus  = p->fons;
    p->globus  = p->fons;
    p->bullae  = NIHIL;
}

vacuum
moderamen_tactile_picturam_solvere (
    ModeramenTactilePictura* p)
{
    si (!p->parata)
    {
        redde;
    }
    _vacare(p);
    lamina_solvere(&p->fons);
    p->parata = FALSUM;
}

interior f32
_intra (
    f32 v)
{
    redde v < 0.0f ? 0.0f : v > 1.0f ? 1.0f : v;
}

/* pars coloris unius (VIII bitus a @bitus) inter a et b */
interior i32
_miscere (
    i32 a,
    i32 b,
    i32 bitus,
    f32 pars)
{
    f32 va = (f32)((a >> bitus) & 0xFFu);
    f32 vb = (f32)((b >> bitus) & 0xFFu);

    redde (i32)(va + (vb - va) * pars + 0.5f) << bitus;
}

/* pilula (latus 0: circulus) lenis, margine circumdata */
interior TabulaPixelorum*
_pilulam_pingere (
    Piscina* piscina,
        f32  radius,
        f32  latus,
        f32  crassum,
        i32  color,
        i32  margo)
{
                i32  l = (i32)((radius + latus) * 2.0f + 2.5f);
                i32  a = (i32)(radius * 2.0f + 2.5f);
    TabulaPixelorum* t = tabula_pixelorum_creare_nuda(piscina, l, a);
                i32  i;
                i32  j;

    si (!t)
    {
        redde NIHIL;
    }
    per (j = ZEPHYRUM; j < a; j++)
    {
        per (i = ZEPHYRUM; i < l; i++)
        {
            f32 x = (f32)fabs((f64)((f32)i + 0.5f - (f32)l * 0.5f))
                - latus;
            f32 y = (f32)j + 0.5f - (f32)a * 0.5f;
            f32 intus;
            f32 in_margine;
            i32 mixtus;
            f32 alpha;

            x           = x > 0.0f ? x : 0.0f;
            intus       = radius - (f32)sqrt((f64)(x * x + y * y));
            in_margine  = _intra(crassum - intus + 0.5f);
            mixtus      = _miscere(color, margo, ZEPHYRUM, in_margine)
                | _miscere(color, margo, VIII, in_margine)
                | _miscere(color, margo, XVI, in_margine);
            alpha       = (f32)(_miscere(color, margo, XXIV,
                in_margine) >> XXIV) * _intra(intus + 0.5f);
            t->pixela[j * t->latitudo + i] = mixtus
                | ((i32)(alpha + 0.5f) << XXIV);
        }
    }
    redde t;
}

/* linea una media circa @y */
interior vacuum
_lineam_scribere (
       TabulaPixelorum* t,
    constans character* textus,
                   i32  longitudo,
                   i32  y,
                   i32  scala,
                   i32  color,
               Piscina* piscina)
{
    character linea[XXXII];
          i32 latitudo;

    longitudo = longitudo < XXXI ? longitudo : XXXI;
    memcpy(linea, textus, (memoriae_index)longitudo);
    linea[longitudo] = '\0';
    latitudo = (longitudo * VI - I) * scala;
    si (longitudo == ZEPHYRUM || latitudo > t->latitudo)
    {
        redde;
    }
    tabula_pixelorum_pingere_chordam_scalatam(t, (t->latitudo
        - latitudo) / II, y, chorda_ex_literis(linea, piscina), color,
        scala);
}

/* linea altera (post '\n') dimidio fere minor est */
interior vacuum
_titulum_scribere (
                 TabulaPixelorum* t,
    constans ModeramenTactileBulla* b,
                             f32  densitas,
                             i32  color,
                         Piscina* piscina)
{
    constans character* altera   = strchr(b->titulus, '\n');
                   i32  prima    = altera ? (i32)(altera - b->titulus)
                       : (i32)strlen(b->titulus);
                   f32  campus   = (b->radius + b->latus) * 2.0f
                       * densitas * TITULI_PARS;
                   f32  altum    = b->radius * 2.0f * densitas
                       * TITULI_ALTITUDO;
                   i32  scala    = TITULI_SCALA;
                   i32  minor;
                   i32  tota;
                   i32  y;

    dum (   scala > I && ((f32)(prima * VI * scala) > campus
         || (f32)(VIII * scala) > altum))
    {
        scala--;
    }
    minor  = scala > I ? scala - I : I;
    tota   = VIII * scala + (altera ? VIII * minor : ZEPHYRUM);
    y      = t->altitudo > tota ? (t->altitudo - tota) / II : ZEPHYRUM;
    _lineam_scribere(t, b->titulus, prima, y, scala, color, piscina);
    si (altera)
    {
        _lineam_scribere(t, altera + I, (i32)strlen(altera + I),
            y + VIII * scala + minor, minor, color, piscina);
    }
}

interior vacuum
_in_laminam (
                    Lamina* l,
    constans TabulaPixelorum* t,
                   Piscina* officina)
{
    si (t)
    {
        (vacuum)lamina_renovare(l, t, ZEPHYRUM, ZEPHYRUM, t->latitudo,
            t->altitudo, officina);
    }
}

interior vacuum
_renovare (
      ModeramenTactilePictura* p,
    constans ModeramenTactile* m,
                          f32  densitas,
                      Piscina* officina)
{
    f32 crassum  = MARGO_LATITUDO * densitas;
    i32 albus    = RGBA(CCLV, CCLV, CCLV, CXC);
    i32 k;

    _vacare(p);
    per (k = ZEPHYRUM; k < m->numerus; k++)
    {
        constans ModeramenTactileBulla* b = &m->bullae[k];
                       TabulaPixelorum* t;

        t = _pilulam_pingere(officina, b->radius * densitas, b->latus
            * densitas, crassum, b->color, albus);
        si (t)
        {
            _titulum_scribere(t, b, densitas, RGB(CCLV, CCLV, CCLV),
                officina);
        }
        _in_laminam(&p->solutae[k], t, officina);
        t = _pilulam_pingere(officina, b->radius * densitas, b->latus
            * densitas, crassum, RGBA(CCL, CCXLV, CCXXV, CC), albus);
        si (t)
        {
            _titulum_scribere(t, b, densitas, RGB(XX, XXVI, XXXVIII),
                officina);
        }
        _in_laminam(&p->pressae[k], t, officina);
    }
    _in_laminam(&p->anulus, _pilulam_pingere(officina,
        BACULUS_DIGITI_RADIUS * densitas, 0.0f, crassum,
        RGBA(XX, XXVI, XXXVIII, XC), RGBA(CCLV, CCLV, CCLV, CL)),
        officina);
    _in_laminam(&p->globus, _pilulam_pingere(officina, GLOBUS_RADIUS
        * densitas, 0.0f, crassum, RGBA(CCLV, CCLV, CCLV, CXXX),
        RGBA(CCLV, CCLV, CCLV, CC)), officina);
}

/* medium in punctis; lamina semper tota intra schirmum */
interior vacuum
_ponere (
    constans ModeramenTactilePictura* p,
                            Lamina* l,
                               f32  x,
                               f32  y,
                               f32  densitas)
{
    f32 sx  = x * densitas - (f32)l->latitudo * 0.5f;
    f32 sy  = y * densitas - (f32)l->altitudo * 0.5f;
    f32 mx  = (f32)p->latitudo - (f32)l->latitudo;
    f32 my  = (f32)p->altitudo - (f32)l->altitudo;

    si (!lamina_plena(l) || mx < 0.0f || my < 0.0f)
    {
        redde;
    }
    sx = sx < 0.0f ? 0.0f : sx > mx ? mx : sx;
    sy = sy < 0.0f ? 0.0f : sy > my ? my : sy;
    lamina_locare(l, (i32)sx, (i32)sy);
    lamina_pingere(l);
}

vacuum
moderamen_tactile_picturam_pingere (
      ModeramenTactilePictura* p,
    constans ModeramenTactile* m,
                          i32  latitudo,
                          i32  altitudo,
                      Piscina* officina)
{
    i32 pl = ZEPHYRUM;
    i32 pa = ZEPHYRUM;
    f32 densitas;
    i32 k;

    si (!p->parata || latitudo == ZEPHYRUM || altitudo == ZEPHYRUM)
    {
        redde;
    }
    pictrix_magnitudo(p->fons.pictrix, &pl, &pa);
    si (pl == ZEPHYRUM || pa == ZEPHYRUM)
    {
        redde;
    }
    densitas = (f32)pl / (f32)latitudo;
    si (   p->bullae != m->bullae || p->numerus != m->numerus
        || p->latitudo != pl || p->altitudo != pa)
    {
        PiscinaNotatio nota = piscina_notare(officina);

        _renovare(p, m, densitas, officina);
        piscina_reficere(officina, nota);
        p->bullae    = m->bullae;
        p->numerus   = m->numerus;
        p->latitudo  = pl;
        p->altitudo  = pa;
    }
    per (k = ZEPHYRUM; k < m->numerus; k++)
    {
        f32 x;
        f32 y;

        si (m->latentes & ((i32)I << k))
        {
            perge;
        }
        moderamen_tactile_locus(&m->bullae[k], latitudo, altitudo, &x,
            &y);
        _ponere(p, moderamen_tactile_pressa(m, k) ? &p->pressae[k]
            : &p->solutae[k], x, y, densitas);
    }
    si (m->sinister.tentus)
    {
        _ponere(p, &p->anulus, m->sinister.medium_x,
            m->sinister.medium_y, densitas);
        _ponere(p, &p->globus, m->sinister.x, m->sinister.y, densitas);
    }
    alioquin si (!(m->latentes & MODERAMEN_TACTILE_BACULUS_LATET))
    {
        _ponere(p, &p->anulus, TACTILE_BACULI_X, (f32)altitudo
            - TACTILE_BACULI_Y, densitas);
        _ponere(p, &p->globus, TACTILE_BACULI_X, (f32)altitudo
            - TACTILE_BACULI_Y, densitas);
    }
    /* ubi petatur: globus sub digito qui intendit */
    si (m->dexter.tentus && m->dexter.tractus)
    {
        _ponere(p, &p->globus, m->dexter.x, m->dexter.y, densitas);
    }
}
