/* lapis_pampinus.c - vide lapis_pampinus.h */

#include "lapis_pampinus.h"
#include "areolae.h"
#include "mathematica.h"
#include "pampinus.h"
#include "sors.h"
#include <string.h>

#define AREOLAE_FACIEI    92
#define GRAVES            0.06
#define CRASSITUDO        0.13
#define INTERVALLUM       0.09
#define LITTERAE_RADIUS   5.4      /* unitates: quam prope vites eant */
#define PUNCTA_TRACTUS    240
#define SEMEN             MMXXVI

/* tractus latus factus: latus sinistrum, finis rotundus, dextrum,
 * finis rotundus */
interior i32
_tractum_dilatare (
    constans DuctusTractus* t,
                       f64  radius,
                       f64* q)
{
    i32 n = ZEPHYRUM;
    i32 latus;
    i32 k;
    i32 j;

    per (latus = ZEPHYRUM; latus < II; latus++)
    {
        f64 angulus  = 0.0;
        f32 x        = 0.0f;
        f32 y        = 0.0f;

        per (k = ZEPHYRUM; k < t->numerus; k++)
        {
            i32 hic   = latus ? t->numerus - I - k : k;
            i32 ante  = latus ? hic + I : hic - I;
            i32 post  = latus ? hic - I : hic + I;
            f32 ax;
            f32 ay;
            f32 bx;
            f32 by;
            f64 s;
            f64 c;

            ductus_punctum(t, hic, &x, &y);
            ductus_punctum(t, k ? ante : hic, &ax, &ay);
            ductus_punctum(t, k + I < t->numerus ? post : hic, &bx,
                &by);
            angulus = mathematica_arcus_tangens((f64)(by - ay),
                (f64)(bx - ax));
            mathematica_sinus_cosinus(angulus, &s, &c);
            q[n * II]      = (f64)x + s * radius;
            q[n * II + I]  = (f64)y - c * radius;
            n++;
        }
        per (j = I; j < VI; j++)
        {
            f64 s;
            f64 c;

            mathematica_sinus_cosinus(angulus
                + (f64)j * 3.14159265358979
                / 6.0, &s, &c);
            q[n * II]      = (f64)x + s * radius;
            q[n * II + I]  = (f64)y - c * radius;
            n++;
        }
    }
    redde n;
}

interior vacuum
_pampinum_incidere (
          LapisFacies* f,
    constans Pampinus* p)
{
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < p->numerus; k++)
    {
        constans PampinusLinea* l      = &p->lineae[k];
                           i32  finis  = l->clausa ? l->numerus
                               : l->numerus - I;

        per (j = ZEPHYRUM; j < finis; j++)
        {
            i32 b       = (j + I) % l->numerus;
            f32 radius  = 0.42f;
            f32 alta    = 0.62f;

            si (l->genus == PAMPINUS_CAULIS)
            {
                f64 t = (f64)j / (f64)l->numerus;

                radius  = (f32)((l->prima + (l->ultima - l->prima) * t)
                    * 0.5);
                radius  = radius < 0.5f ? 0.5f : radius;
                alta    = 1.0f;
            }
            alioquin si (l->genus == PAMPINUS_NERVUS)
            {
                radius  = 0.32f;
                alta    = 0.45f;
            }
            lapis_faciem_caelare(f, (f32)l->puncta[j * II],
                (f32)l->puncta[j * II + I], (f32)l->puncta[b * II],
                (f32)l->puncta[b * II + I], radius, alta);
        }
    }
}

b32
lapis_pampinum_caelare (
                  Piscina* piscina,
              LapisFacies* facies,
   constans DuctusLittera* littera,
                      i64  semen)
{
    hic_manens constans f64 FACIES[VIII] = {
        1.5, 2.5, 107.5, 2.5, 107.5, 108.5, 1.5, 108.5
    };
     AreolaeForma* forma = areolae_formam_creare(piscina);
     AreolaeMores  mores;
    PampinusMores  vitis;
          Areolae* rete;
         Pampinus* p;
              f64  q[(PUNCTA_TRACTUS + VI) * IV];
              i32  k;

    si (   !forma || !areolae_ambitum_addere(forma, FACIES, IV,
        AREOLAE_ADDIT))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < littera->numerus; k++)
    {
        constans DuctusTractus* t = &ductus_tractus[littera->primus
            + k];

        si (t->numerus <= PUNCTA_TRACTUS)
        {
            i32 n = _tractum_dilatare(t, LITTERAE_RADIUS, q);

            si (!areolae_ambitum_addere(forma, q, n, AREOLAE_TOLLIT))
            {
                redde FALSUM;
            }
        }
    }
    mores         = areolae_mores_ordinarii(semen, AREOLAE_FACIEI);
    mores.graves  = GRAVES;
    rete          = areolae_facere(piscina, forma, &mores);
    si (!rete)
    {
        redde FALSUM;
    }
    vitis              = pampinus_mores_ordinarii(semen + I);
    vitis.crassitudo   = CRASSITUDO;
    vitis.intervallum  = INTERVALLUM;
    p                  = pampinus_facere(piscina, rete, &vitis);
    si (!p)
    {
        redde FALSUM;
    }
    _pampinum_incidere(facies, p);
    redde VERUM;
}

b32
lapis_pampinus_litterae (
    i32 runa,
    f32 pars)
{
    Sors s;

    sors_seminare(&s, (i64)runa * 2654435761u + SEMEN, ZEPHYRUM);
    redde (b32)(sors_f64(&s) < (f64)pars);
}

interior vacuum
_ornare (
                    vacuum* datum,
               LapisFacies* facies,
    constans DuctusLittera* littera)
{
    LapisPampinus* o = (LapisPampinus*)datum;

    si (!lapis_pampinus_litterae(littera->runa, o->pars))
    {
        redde;
    }
    piscina_vacare(o->piscina);
    (vacuum)lapis_pampinum_caelare(o->piscina, facies, littera,
        (i64)littera->runa + SEMEN);
}

b32
lapis_pampinum_ligare (
    LapisPampinus* o,
      LapisFacies* facies)
{
    memset(o, ZEPHYRUM, magnitudo(*o));
    o->piscina = piscina_generare_dynamicum("lapis.pampinus",
        (memoriae_index)CCLVI * MXXIV);
    si (!o->piscina)
    {
        redde FALSUM;
    }
    o->facies = facies;
    lapis_faciei_ornamentum_ponere(facies, _ornare, o);
    redde VERUM;
}

vacuum
lapis_pampinum_solvere (
    LapisPampinus* o)
{
    si (o->piscina)
    {
        lapis_faciei_ornamentum_ponere(o->facies, NIHIL, NIHIL);
        piscina_destruere(o->piscina);
        o->piscina = NIHIL;
    }
}
