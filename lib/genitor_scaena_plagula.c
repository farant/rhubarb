/* genitor_scaena_plagula.c - vide genitor_scaena_plagula.h */
#include "genitor_scaena_plagula.h"
#include "genitores.h"
#include "internamentum.h"
#include "stml.h"
#include "xar.h"
#include <stdio.h>
#include <string.h>

hic_manens constans character* constans LICITA_MUNDI[] = {
    "titulus", "latus", "tumuli", "semen", "tempus", NIHIL
};
hic_manens constans character* constans LICITA_VACUI[] = {
    "x", "z", "radius", NIHIL
};
hic_manens constans character* constans LICITA_REI[] = {
    "genitor", "x", "z", "obstaculum", "forma", NIHIL
};
hic_manens constans character* constans LICITA_SPARSIONIS[] = {
    "genitor", "numerus", "formae", "x", "z", "radius", "spatium",
    "semen", "obstaculum", "forma", NIHIL
};
hic_manens constans character* constans LICITA_PARAMETRI[] = {
    "titulus", "valor", "dispersio", NIHIL
};

/* Redde semper FALSUM: 'redde _recusare(...)' */
interior b32
_recusare (
    GenitorScaenaPlagula* p,
      constans StmlNodus* nodus,
      constans character* quid,
      constans character* res)
{
    character elementum[XXXII];

    elementum[ZEPHYRUM] = '\0';
    si (nodus && nodus->titulus)
    {
        sprintf(elementum, "%.*s", nodus->titulus->mensura > XXX
            ? XXX : (integer)nodus->titulus->mensura,
            (constans character*)nodus->titulus->datum);
    }
    sprintf(p->causa, "line %d: <%.30s> %.80s%s%.40s%s",
        nodus ? (integer)nodus->linea : ZEPHYRUM, elementum, quid,
        res ? " '" : "", res ? res : "", res ? "'" : "");
    redde FALSUM;
}

interior b32
_elementum_est (
    constans StmlNodus* nodus,
    constans character* titulus)
{
    redde nodus && nodus->genus == STML_NODUS_ELEMENTUM
        && nodus->titulus
        && chorda_aequalis_literis(*nodus->titulus, titulus);
}

interior b32
_attributa_licita (
             GenitorScaenaPlagula* p,
               constans StmlNodus* nodus,
    constans character* constans* licita)
{
    i32 numerus = nodus->attributa ? xar_numerus(nodus->attributa)
        : ZEPHYRUM;
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        constans StmlAttributum* a =
            (constans StmlAttributum*)xar_obtinere(nodus->attributa,
                k);
                             b32 notum = FALSUM;

        per (j = ZEPHYRUM; a && a->titulus && licita[j]; j++)
        {
            si (chorda_aequalis_literis(*a->titulus, licita[j]))
            {
                notum = VERUM;
                frange;
            }
        }
        si (!notum)
        {
            character titulus[XLIV];

            titulus[ZEPHYRUM] = '\0';
            si (a && a->titulus)
            {
                sprintf(titulus, "%.*s", a->titulus->mensura > XL
                    ? XL : (integer)a->titulus->mensura,
                    (constans character*)a->titulus->datum);
            }
            redde _recusare(p, nodus, "has an unknown attribute",
                titulus);
        }
    }
    redde VERUM;
}

/* numerus intra [minimum, maximum]; absens: valor ordinarius */
interior b32
_numerus (
    GenitorScaenaPlagula* p,
      constans StmlNodus* nodus,
      constans character* titulus,
                     f32  absens,
                     f32  minimum,
                     f32  maximum,
                     f32* exitus)
{
    constans chorda* valor   = stml_attributum_capere(nodus, titulus);
                f64  lectus  = 0.0;

    *exitus = absens;
    si (!valor)
    {
        redde VERUM;
    }
    si (   !chorda_ut_f64(*valor, &lectus) || !(lectus >= (f64)minimum)
        || !(lectus <= (f64)maximum))
    {
        redde _recusare(p, nodus,
            "has a value that is not a number in range, attribute",
            titulus);
    }
    *exitus = (f32)lectus;
    redde VERUM;
}

/* textus attributi in alveum; FALSUM si absens aut vacuum */
interior b32
_textus (
    constans StmlNodus* nodus,
    constans character* titulus,
             character* alveus,
                   i32  capacitas)
{
    constans chorda* valor = stml_attributum_capere(nodus, titulus);
                i32  n;

    alveus[ZEPHYRUM] = '\0';
    si (!valor || valor->mensura == ZEPHYRUM)
    {
        redde FALSUM;
    }
    n = valor->mensura < capacitas - I ? valor->mensura
        : capacitas - I;
    memcpy(alveus, valor->datum, (memoriae_index)n);
    alveus[n] = '\0';
    redde VERUM;
}

/* <par> regulae: valor et dispersio fixa */
interior b32
_parametra_legere (
    GenitorScaenaPlagula* p,
      constans StmlNodus* nodus,
                     i32  index,
                     b32  sparsio)
{
    GenitorScaenaRegula* r = &p->descriptio.regulae[index];
                    i32  liberi = nodus->liberi
                        ? xar_numerus(nodus->liberi) : ZEPHYRUM;
                    i32 k;

    per (k = ZEPHYRUM; k < liberi; k++)
    {
                              StmlNodus** locus;
                     constans StmlNodus*  liber;
             constans GenitorParametrum*  par;
                              character   titulus[LXIV];
                                    s32   q;
                                    f32   valor;
                                    f32   dispersio;

        locus = (StmlNodus**)xar_obtinere(nodus->liberi, k);
        liber = locus ? *locus : NIHIL;
        si (!liber || liber->genus != STML_NODUS_ELEMENTUM)
        {
            perge;
        }
        si (!_elementum_est(liber, "par"))
        {
            redde _recusare(p, liber,
                "is not allowed here (only <par>)",
                NIHIL);
        }
        si (!_attributa_licita(p, liber, LICITA_PARAMETRI))
        {
            redde FALSUM;
        }
        si (!_textus(liber, "titulus", titulus, LXIV))
        {
            redde _recusare(p, liber, "needs the attribute", "titulus");
        }
        q = genitor_parametrum_invenire(r->genitor, titulus);
        si (q < ZEPHYRUM)
        {
            redde _recusare(p, liber, "names an unknown parameter",
                titulus);
        }
        par = &r->genitor->parametra[q];
        si (   !_numerus(p, liber, "valor", r->petitio.valores[q],
                par->minimum, par->maximum, &valor)
            || !_numerus(p, liber, "dispersio", 0.0f, 0.0f,
                (par->maximum - par->minimum) * 0.5f, &dispersio))
        {
            redde FALSUM;
        }
        si (dispersio > 0.0f && !sparsio)
        {
            redde _recusare(p, liber,
                "has a spread, which only a <sparsio> can use", NIHIL);
        }
        r->petitio.valores[q]  = valor;
        r->dispersiones[q]     = dispersio;
        p->fixa[index][q]      = VERUM;
    }
    redde VERUM;
}

interior b32
_regulam_legere (
    GenitorScaenaPlagula* p,
      constans StmlNodus* nodus,
                     b32  sparsio)
{
    GenitorScaenaDescriptio* d = &p->descriptio;
        GenitorScaenaRegula* r;
                  character  titulus[LXIV];
                        f32  numerus  = 1.0f;
                        f32  formae   = 1.0f;
                        f32  semen    = 0.0f;
                        f32  forma;
                        f32  dimidium = GENITOR_SCAENA_LATUS_MAXIMUM;

    si (d->regularum >= GENITOR_SCAENA_REGULAE_MAXIMAE)
    {
        redde _recusare(p, nodus, "is one rule too many (at most 8)",
            NIHIL);
    }
    si (!_attributa_licita(p, nodus, sparsio ? LICITA_SPARSIONIS
        : LICITA_REI))
    {
        redde FALSUM;
    }
    r = &d->regulae[d->regularum];
    memset(r, ZEPHYRUM, magnitudo(*r));
    si (!_textus(nodus, "genitor", titulus, LXIV))
    {
        redde _recusare(p, nodus, "needs the attribute", "genitor");
    }
    r->genitor = genitores_invenire(titulus);
    si (!r->genitor)
    {
        redde _recusare(p, nodus, "names an unknown generator",
            titulus);
    }
    genitor_petitio_ordinaria(r->genitor, &r->petitio);
    si (   !_numerus(p, nodus, "x", 0.0f, -dimidium, dimidium,
            &r->centrum_x)
        || !_numerus(p, nodus, "z", 0.0f, -dimidium, dimidium,
            &r->centrum_z)
        || !_numerus(p, nodus, "obstaculum", 0.35f, 0.0f, 8.0f,
            &r->obstaculum)
        || !_numerus(p, nodus, "forma", (f32)d->regularum, 0.0f,
            1000.0f, &forma))
    {
        redde FALSUM;
    }
    si (sparsio)
    {
        si (   !_numerus(p, nodus, "numerus", 20.0f, 1.0f,
                (f32)GENITOR_SCAENA_RES_MAXIMAE, &numerus)
            || !_numerus(p, nodus, "formae", 6.0f, 1.0f,
                (f32)GENITOR_SCAENA_FORMAE_MAXIMAE, &formae)
            || !_numerus(p, nodus, "radius", 12.0f, 0.5f, dimidium,
                &r->radius)
            || !_numerus(p, nodus, "spatium", 4.0f, 0.0f, 64.0f,
                &r->spatium)
            || !_numerus(p, nodus, "semen", 7.0f, 0.0f,
                (f32)GENITOR_SEMEN_MAXIMUM, &semen))
        {
            redde FALSUM;
        }
    }
    r->numerus                     = (i32)numerus;
    r->formae                      = (i32)formae;
    r->semen                       = (i32)semen;
    p->formae_semen[d->regularum]  = (i32)forma;
    r->petitio.semen               = (i32)forma;
    si (!_parametra_legere(p, nodus, d->regularum, sparsio))
    {
        redde FALSUM;
    }
    d->regularum++;
    redde VERUM;
}

b32
genitor_scaena_plagula_legere (
                  chorda  textus,
                 Piscina* piscina,
    GenitorScaenaPlagula* plagula)
{
    GenitorScaenaDescriptio* d;
               StmlResultus  r;
         constans StmlNodus* radix;
                        f32  tempus;
                        f32  semen;
                        i32  liberi;
                        i32  k;
                        b32  vacuum_visum = FALSUM;

    si (!plagula)
    {
        redde FALSUM;
    }
    memset(plagula, ZEPHYRUM, magnitudo(*plagula));
    d = &plagula->descriptio;
    si (!piscina)
    {
        redde _recusare(plagula, NIHIL, "no memory", NIHIL);
    }
    r = stml_legere(textus, piscina, internamentum_creare(piscina));
    si (!r.successus || !r.elementum_radix)
    {
        sprintf(plagula->causa, "line %d: not valid STML: %.*s",
            r.successus ? ZEPHYRUM : (integer)r.linea_erroris,
            r.error.mensura > C ? C : (integer)r.error.mensura,
            r.error.mensura
                ? (constans character*)r.error.datum : "");
        redde FALSUM;
    }
    radix = r.elementum_radix;
    si (!_elementum_est(radix, "mundus"))
    {
        redde _recusare(plagula, radix,
            "is the root element; it must be <mundus>", NIHIL);
    }
    si (!_attributa_licita(plagula, radix, LICITA_MUNDI))
    {
        redde FALSUM;
    }
    si (!_textus(radix, "titulus", plagula->titulus,
        GENITOR_SCAENA_PLAGULA_TITULUS))
    {
        redde _recusare(plagula, radix, "needs the attribute",
            "titulus");
    }
    si (   !_numerus(plagula, radix, "latus", 64.0f,
            GENITOR_SCAENA_LATUS_MINIMUM, GENITOR_SCAENA_LATUS_MAXIMUM,
            &d->latus)
        || !_numerus(plagula, radix, "tumuli", 1.6f, 0.0f, 8.0f,
            &d->tumuli)
        || !_numerus(plagula, radix, "semen", 1.0f, 0.0f,
            (f32)GENITOR_SEMEN_MAXIMUM, &semen)
        || !_numerus(plagula, radix, "tempus", GENITOR_AESTAS, 0.0f,
            3.0f, &tempus))
    {
        redde FALSUM;
    }
    d->semen = (i32)semen;
    d->tempus_anni = (f32)(i32)(tempus + 0.5f);
    d->vacuum_x = 0.0f;
    d->vacuum_z = 7.0f;
    d->vacuum_radius = 4.0f;
    liberi = radix->liberi ? xar_numerus(radix->liberi) : ZEPHYRUM;
    per (k = ZEPHYRUM; k < liberi; k++)
    {
                StmlNodus** locus =
                    (StmlNodus**)xar_obtinere(radix->liberi, k);
        constans StmlNodus* liber = locus ? *locus : NIHIL;

        si (!liber || liber->genus != STML_NODUS_ELEMENTUM)
        {
            perge;
        }
        si (_elementum_est(liber, "vacuum"))
        {
            si (vacuum_visum)
            {
                redde _recusare(plagula, liber,
                    "appears twice (one clear spot only)", NIHIL);
            }
            vacuum_visum = VERUM;
            si (   !_attributa_licita(plagula, liber, LICITA_VACUI)
                || !_numerus(plagula, liber, "x", 0.0f,
                    -GENITOR_SCAENA_LATUS_MAXIMUM,
                    GENITOR_SCAENA_LATUS_MAXIMUM, &d->vacuum_x)
                || !_numerus(plagula, liber, "z", 7.0f,
                    -GENITOR_SCAENA_LATUS_MAXIMUM,
                    GENITOR_SCAENA_LATUS_MAXIMUM, &d->vacuum_z)
                || !_numerus(plagula, liber, "radius", 4.0f, 0.0f,
                    64.0f, &d->vacuum_radius))
            {
                redde FALSUM;
            }
        }
        alioquin si (_elementum_est(liber, "res"))
        {
            si (!_regulam_legere(plagula, liber, FALSUM))
            {
                redde FALSUM;
            }
        }
        alioquin si (_elementum_est(liber, "sparsio"))
        {
            si (!_regulam_legere(plagula, liber, VERUM))
            {
                redde FALSUM;
            }
        }
        alioquin
        {
            redde _recusare(plagula, liber,
                "is not known (use <vacuum>, <res>, <sparsio>)",
                NIHIL);
        }
    }
    redde VERUM;
}

vacuum
genitor_scaena_plagula_applicare (
    constans GenitorScaenaPlagula* plagula,
                 constans Genitor* g,
          constans GenitorPetitio* petitio,
                     constans f32* dispersiones,
          GenitorScaenaDescriptio* descriptio)
{
    i32 k;
    i32 q;

    si (!plagula || !descriptio)
    {
        redde;
    }
    *descriptio = plagula->descriptio;
    si (!g || !petitio)
    {
        redde;
    }
    descriptio->tempus_anni = genitor_tempus_cogere(
        petitio->tempus_anni);
    per (k = ZEPHYRUM; k < descriptio->regularum; k++)
    {
        GenitorScaenaRegula* r = &descriptio->regulae[k];

        si (r->genitor != g)
        {
            perge;
        }
        r->petitio.semen = petitio->semen + plagula->formae_semen[k];
        per (q = ZEPHYRUM; q < g->parametrorum
            && q < GENITOR_PARAMETRA_MAXIMA; q++)
        {
            si (plagula->fixa[k][q])
            {
                perge;
            }
            r->petitio.valores[q] = petitio->valores[q];
            si (r->radius > 0.0f && dispersiones)
            {
                r->dispersiones[q] = dispersiones[q];
            }
        }
    }
}
