/* scidularium_opera.c - vide caput */

#include "scidularium_opera.h"
#include "flatura.h"
#include "imago.h"
#include "scidularium_imago.h"
#include "scidularium_materia.h"
#include <string.h>

#define PISCINA_OPERIS   ((memoriae_index)IV * M * M)
#define ORNAMENTI_LATUS  DXII     /* cellae campi */

/* caput ingressus; octeti fontium deinceps sequuntur */
nomen structura {
    ScidulariumPetitio petitio;
                   i32 mensurae[SCIDULARII_OPERIS_FONTES];
} Ingressus;

interior b32
_plagulam_legere (
      constans i8* octeti,
              i32  mensura,
          Piscina* piscina,
            Imago* exitus)
{
    ImagoFructus fructus;

    si (mensura == ZEPHYRUM)
    {
        redde FALSUM;
    }
    fructus = imago_caricare_ex_memoria(octeti, mensura, piscina);
    *exitus = fructus.imago;
    redde fructus.successus;
}

/* typarium quadratum a Frano datum in cellam ornamentorum, medium.
 * Redde: causam si pictura inepta est */
interior constans character*
_ornamentum_ponere (
    constans Imago* imago,
             Imago* campus,
               i32  cella,
           Piscina* piscina)
{
    TypariumOptiones o;
            Typarium t;
                 i32 latus;
                 i32 x;
                 i32 y;

    memset(&o, ZEPHYRUM, magnitudo(o));
    /* pictura lata tota cellam intrat */
    o.altitudo = imago->latitudo > imago->altitudo ? ORNAMENTI_LATUS
        * imago->altitudo / imago->latitudo : ORNAMENTI_LATUS;
    o.grana = 1.0f;
    si (!typarium_facere(imago, &o, piscina, &t))
    {
        redde t.causa;
    }
    latus = t.imago.latitudo > t.imago.altitudo ? t.imago.latitudo
        : t.imago.altitudo;
    per (y = ZEPHYRUM; y < ORNAMENTI_LATUS; y++)
    {
        per (x = ZEPHYRUM; x < ORNAMENTI_LATUS; x++)
        {
            i8* meta = campus->pixela + (y * campus->latitudo + cella
                * ORNAMENTI_LATUS + x) * IV;
            i32 u = x * latus / ORNAMENTI_LATUS;
            i32 v = y * latus / ORNAMENTI_LATUS;

            /* angulus in angulo manet, flos in medio */
            si (cella != ZEPHYRUM)
            {
                u = u + t.imago.latitudo / II - latus / II;
                v = v + t.imago.altitudo / II - latus / II;
            }
            si (u < t.imago.latitudo && v < t.imago.altitudo)
            {
                memcpy(meta, t.imago.pixela + (v * t.imago.latitudo + u)
                    * IV, IV);
            }
            alioquin
            {
                memset(meta, ZEPHYRUM, IV);
            }
        }
    }
    redde NIHIL;
}

interior vacuum
_ornamenta_facere (
         constans Imago* imagines,
           constans b32* adest,
                Piscina* piscina,
     ScidulariumFructus* f)
{
    Imago tectura;
    Imago campus;
      i32 k;

    si (   !scidularium_ornamenta_pingere(piscina, &tectura)
        || !typarium_ex_tectura(&tectura, piscina, &campus))
    {
        redde;
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        constans character* causa = adest[k] ? _ornamentum_ponere(
            &imagines[k], &campus, k, piscina) : NIHIL;

        si (causa)
        {
            f->causa = causa;
        }
    }
    f->imago = campus;
}

interior vacuum
_typarium_secare (
                constans Imago* imago,
     constans TypariumOptiones* optiones,
                       Piscina* piscina,
            ScidulariumFructus* f)
{
    Typarium t;

    si (typarium_facere(imago, optiones, piscina, &t))
    {
        f->imago = t.imago;
    }
    alioquin
    {
        f->causa = t.causa;
    }
}

interior vacuum*
_opus (
               constans vacuum* ingressus,
                       Piscina* piscina,
    constans OpificisContextus* contextus)
{
      constans Ingressus* i = (constans Ingressus*)ingressus;
             constans i8* octeti = (constans i8*)ingressus
                 + magnitudo(Ingressus);
      ScidulariumFructus* f = (ScidulariumFructus*)
          piscina_conari_allocare_ordinatum(piscina,
              magnitudo(ScidulariumFructus), VIII);
      ScidulariumMateria m;
                   Imago imagines[SCIDULARII_OPERIS_FONTES];
                     b32 adest[SCIDULARII_OPERIS_FONTES];
                     i32 k;

    (vacuum)contextus;
    si (!f)
    {
        redde NIHIL;
    }
    memset(f, ZEPHYRUM, magnitudo(*f));
    memset(&m, ZEPHYRUM, magnitudo(m));
    memset(imagines, ZEPHYRUM, magnitudo(imagines));
    per (k = ZEPHYRUM; k < SCIDULARII_OPERIS_FONTES; k++)
    {
        adest[k] = i->petitio.genus != SCIDULARII_OPUS_TITULI
            && _plagulam_legere(octeti, i->mensurae[k], piscina,
                &imagines[k]);
        octeti += i->mensurae[k];
    }
    commutatio (i->petitio.genus)
    {
        casus SCIDULARII_OPUS_FRONTIS:
        {
            si (adest[ZEPHYRUM])
            {
                f->imago = scidulae_picturam_aptare(
                    &imagines[ZEPHYRUM], i->petitio.latitudo, piscina);
            }
            frange;
        }
        casus SCIDULARII_OPUS_UMBRAE:
        {
            si (adest[ZEPHYRUM])
            {
                f->imago = scidulae_umbram_aptare(&imagines[ZEPHYRUM],
                    i->petitio.latitudo, piscina);
            }
            frange;
        }
        casus SCIDULARII_OPUS_TYPARII:
        {
            si (adest[ZEPHYRUM])
            {
                _typarium_secare(&imagines[ZEPHYRUM],
                    &i->petitio.typarium, piscina, f);
            }
            frange;
        }
        casus SCIDULARII_OPUS_CHARTAE:
        {
            f->imago = imagines[ZEPHYRUM];
            frange;
        }
        casus SCIDULARII_OPUS_MENSAE:
        {
            si (   adest[ZEPHYRUM] && scidularium_materiam_componere(
                piscina, &imagines[ZEPHYRUM], adest[I] ? &imagines[I]
                    : NIHIL, adest[II] ? &imagines[II] : NIHIL, &m))
            {
                f->imago     = m.color;
                f->normales  = m.normales;
            }
            frange;
        }
        casus SCIDULARII_OPUS_ORNAMENTORUM:
        {
            _ornamenta_facere(imagines, adest, piscina, f);
            frange;
        }
        casus SCIDULARII_OPUS_TITULI:
        {
            Imago tectura;

            tectura.latitudo = i->petitio.latitudo;
            tectura.altitudo = i->petitio.altitudo;
            tectura.pixela    = (i8*)piscina_conari_allocare(piscina,
                i->mensurae[ZEPHYRUM]);
            si (tectura.pixela)
            {
                memcpy(tectura.pixela, (constans i8*)ingressus
                    + magnitudo(Ingressus), i->mensurae[ZEPHYRUM]);
                si (!typarium_ex_tectura(&tectura, piscina, &f->imago))
                {
                    f->imago.pixela = NIHIL;
                }
            }
            frange;
        }
        casus SCIDULARII_OPUS_CORII:
        {
            si (!scidularium_corium_generare(piscina, &f->imago))
            {
                f->imago.pixela = NIHIL;
            }
            frange;
        }
        casus SCIDULARII_OPUS_LIGNI:
        casus SCIDULARII_OPUS_TOFI:
        {
            si (i->petitio.genus == SCIDULARII_OPUS_LIGNI
                ? scidularium_lignum_generare(piscina, &m)
                : scidularium_tofum_generare(piscina, &m))
            {
                f->imago     = m.color;
                f->normales  = m.normales;
            }
            frange;
        }
        ordinarius:
        {
            frange;
        }
    }
    redde f;
}

vacuum
scidularium_opera_initiare (vacuum)
{
    (vacuum)flatura_crc32((constans i8*)"", ZEPHYRUM);
}

OpificisTessera
scidularium_opus_mittere (
                       Opifices* opifices,
    constans ScidulariumPetitio* petitio,
                constans chorda  fontes[SCIDULARII_OPERIS_FONTES],
                        Piscina* officina)
{
     memoriae_index  n = magnitudo(Ingressus);
          Ingressus* i;
                 i8* octeti;
                i32  k;

    per (k = ZEPHYRUM; k < SCIDULARII_OPERIS_FONTES; k++)
    {
        n += fontes[k].mensura;
    }
    i = (Ingressus*)piscina_conari_allocare_ordinatum(officina, n,
        VIII);
    si (!i)
    {
        redde ZEPHYRUM;
    }
    memset(i, ZEPHYRUM, magnitudo(*i));
    i->petitio  = *petitio;
    octeti      = (i8*)i + magnitudo(Ingressus);
    per (k = ZEPHYRUM; k < SCIDULARII_OPERIS_FONTES; k++)
    {
        i->mensurae[k] = fontes[k].mensura;
        si (fontes[k].mensura > ZEPHYRUM)
        {
            memcpy(octeti, fontes[k].datum, fontes[k].mensura);
            octeti += fontes[k].mensura;
        }
    }
    redde opifices_mittere(opifices, _opus, i, n, PISCINA_OPERIS);
}
