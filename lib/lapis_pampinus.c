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

/* areolae faciei extra tractus litterae */
interior Areolae*
_rete_facere (
                  Piscina* piscina,
   constans DuctusLittera* littera,
                      i64  semen)
{
    hic_manens constans f64 FACIES[VIII] = {
        1.5, 2.5, 107.5, 2.5, 107.5, 108.5, 1.5, 108.5
    };
    AreolaeForma* forma = areolae_formam_creare(piscina);
    AreolaeMores  mores;
             f64  q[(PUNCTA_TRACTUS + VI) * IV];
             i32  k;

    si (   !forma || !areolae_ambitum_addere(forma, FACIES, IV,
        AREOLAE_ADDIT))
    {
        redde NIHIL;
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
                redde NIHIL;
            }
        }
    }
    mores         = areolae_mores_ordinarii(semen, AREOLAE_FACIEI);
    mores.graves  = GRAVES;
    redde areolae_facere(piscina, forma, &mores);
}

interior Pampinus*
_vites_facere (
             Piscina* piscina,
    constans Areolae* rete,
                 i64  semen)
{
    PampinusMores mores = pampinus_mores_ordinarii(semen + I);

    mores.crassitudo   = CRASSITUDO;
    mores.intervallum  = INTERVALLUM;
    redde pampinus_facere(piscina, rete, &mores);
}

b32
lapis_pampinum_caelare (
                  Piscina* piscina,
              LapisFacies* facies,
   constans DuctusLittera* littera,
                      i64  semen)
{
     Areolae* rete = _rete_facere(piscina, littera, semen);
    Pampinus* p = rete ? _vites_facere(piscina, rete, semen) : NIHIL;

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

/* lineae solae, sine opere quo factae sunt */
interior Pampinus*
_vites_transcribere (
              Piscina* piscina,
    constans Pampinus* p)
{
    Pampinus* q = (Pampinus*)piscina_allocare_ordinatum(piscina,
        magnitudo(Pampinus), VIII);
         i32 k;

    si (!q)
    {
        redde NIHIL;
    }
    *q         = *p;
    q->lineae  = (PampinusLinea*)piscina_allocare_ordinatum(piscina,
        (p->numerus + I) * magnitudo(PampinusLinea), VIII);
    si (!q->lineae)
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < p->numerus; k++)
    {
        memoriae_index moles =
            p->lineae[k].numerus * II * magnitudo(f64);

        q->lineae[k]         = p->lineae[k];
        q->lineae[k].puncta  = (f64*)piscina_allocare_ordinatum(piscina,
            moles + magnitudo(f64), VIII);
        si (!q->lineae[k].puncta)
        {
            redde NIHIL;
        }
        memcpy(q->lineae[k].puncta, p->lineae[k].puncta, moles);
    }
    redde q;
}

/* locus litterae inter servatas; RUNAE: nullus */
interior i32
_locus (
    i32 runa)
{
    redde runa < LAPIS_PAMPINUS_RUNA_PRIMA
        || runa - LAPIS_PAMPINUS_RUNA_PRIMA >= LAPIS_PAMPINUS_RUNAE
        ? LAPIS_PAMPINUS_RUNAE : runa - LAPIS_PAMPINUS_RUNA_PRIMA;
}

/* littera nova: opus prioris, si quid manet, relinquitur */
interior vacuum
_ornare (
                    vacuum* datum,
               LapisFacies* facies,
    constans DuctusLittera* littera)
{
    LapisPampinus* o      = (LapisPampinus*)datum;
              i32  locus  = _locus(littera->runa);

    o->gradus = ZEPHYRUM;
    si (   locus == LAPIS_PAMPINUS_RUNAE
        || !lapis_pampinus_litterae(littera->runa, o->pars))
    {
        redde;
    }
    si (o->vites[locus])
    {
        _pampinum_incidere(facies, o->vites[locus]);
        redde;
    }
    o->littera  = littera;
    o->gradus   = I;
}

b32
lapis_pampinum_curare (
    LapisPampinus* o)
{
    i32 locus;
    i64 semen;

    si (o->gradus == ZEPHYRUM)
    {
        redde VERUM;
    }
    locus = _locus(o->littera->runa);
    semen = (i64)o->littera->runa + SEMEN;
    si (o->gradus == I)
    {
        piscina_vacare(o->piscina);
        o->rete    = _rete_facere(o->piscina, o->littera, semen);
        o->gradus  = o->rete ? II : ZEPHYRUM;
    }
    alioquin si (o->gradus == II)
    {
        Pampinus* p = _vites_facere(o->piscina, o->rete, semen);

        o->vites[locus] = p ? _vites_transcribere(o->servata,
            p) : NIHIL;
        o->gradus = o->vites[locus] ? III : ZEPHYRUM;
    }
    alioquin
    {
        _pampinum_incidere(o->facies, o->vites[locus]);
        o->gradus = ZEPHYRUM;
    }
    redde o->gradus == ZEPHYRUM;
}

b32
lapis_pampinum_ligare (
    LapisPampinus* o,
      LapisFacies* facies)
{
    memset(o, ZEPHYRUM, magnitudo(*o));
    o->piscina  = piscina_generare_dynamicum("lapis.pampinus",
        (memoriae_index)CCLVI * MXXIV);
    o->servata  = piscina_generare_dynamicum("lapis.pampinus.servata",
        (memoriae_index)LXIV * MXXIV);
    si (!o->piscina || !o->servata)
    {
        lapis_pampinum_solvere(o);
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
    si (o->facies)
    {
        lapis_faciei_ornamentum_ponere(o->facies, NIHIL, NIHIL);
    }
    si (o->piscina)
    {
        piscina_destruere(o->piscina);
    }
    si (o->servata)
    {
        piscina_destruere(o->servata);
    }
    memset(o, ZEPHYRUM, magnitudo(*o));
}
