/* genitor_scaena_plagula.c - vide genitor_scaena_plagula.h */
#include "genitor_scaena_plagula.h"
#include "genitor_lectio.h"
#include "internamentum.h"
#include "stml.h"
#include "xar.h"
#include <stdio.h>
#include <string.h>

hic_manens constans character* constans LICITA_MUNDI[] = {
    "titulus", "latus", "tumuli", "semen", "tempus", "nix", NIHIL
};
hic_manens constans character* constans LICITA_VACUI[] = {
    "x", "z", "radius", NIHIL
};
hic_manens constans character* constans LICITA_REI[] = {
    "genitor", "electum", "x", "z", "obstaculum", "forma", NIHIL
};
hic_manens constans character* constans LICITA_SPARSIONIS[] = {
    "genitor", "numerus", "formae", "x", "z", "radius", "spatium",
    "semen", "obstaculum", "forma", "electum", NIHIL
};

interior b32
_regulam_legere (
         constans Genitores* genitores,
       GenitorScaenaPlagula* p,
         constans StmlNodus* nodus,
                        b32  sparsio,
    GenitorElectumQuaesitor  quaesitor,
                     vacuum* ctx)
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
        redde genitor_lectio_recusare(p->causa, nodus,
            "is one rule too many (at most 8)",
            NIHIL);
    }
    si (!genitor_lectio_attributa_licita(p->causa, nodus,
        sparsio ? LICITA_SPARSIONIS
        : LICITA_REI))
    {
        redde FALSUM;
    }
    r = &d->regulae[d->regularum];
    memset(r, ZEPHYRUM, magnitudo(*r));
    si (!genitor_lectio_textus(nodus, "genitor", titulus, LXIV))
    {
        redde genitor_lectio_recusare(p->causa, nodus,
            "needs the attribute", "genitor");
    }
    r->genitor = genitores_invenire(genitores, titulus);
    si (!r->genitor)
    {
        redde genitor_lectio_recusare(p->causa, nodus,
            "names an unknown generator",
            titulus);
    }
    genitor_petitio_ordinaria(r->genitor, &r->petitio);
    si (   !genitor_lectio_numerus(p->causa, nodus, "x", 0.0f,
        -dimidium, dimidium,
            &r->centrum_x)
        || !genitor_lectio_numerus(p->causa, nodus, "z", 0.0f,
        -dimidium, dimidium,
            &r->centrum_z)
        || !genitor_lectio_numerus(p->causa, nodus, "obstaculum", 0.35f,
        0.0f, 8.0f,
            &r->obstaculum)
        || !genitor_lectio_numerus(p->causa, nodus, "forma",
        (f32)d->regularum, 0.0f,
            1000.0f, &forma))
    {
        redde FALSUM;
    }
    si (sparsio)
    {
        si (   !genitor_lectio_numerus(p->causa, nodus, "numerus",
            20.0f, 1.0f,
                (f32)GENITOR_SCAENA_RES_MAXIMAE, &numerus)
            || !genitor_lectio_numerus(p->causa, nodus, "formae", 6.0f,
            1.0f,
                (f32)GENITOR_SCAENA_FORMAE_MAXIMAE, &formae)
            || !genitor_lectio_numerus(p->causa, nodus, "radius", 12.0f,
            0.5f, dimidium,
                &r->radius)
            || !genitor_lectio_numerus(p->causa, nodus, "spatium", 4.0f,
            0.0f, 64.0f,
                &r->spatium)
            || !genitor_lectio_numerus(p->causa, nodus, "semen", 7.0f,
            0.0f,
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
    /* electum: omnia parametra figit (et semen); <par> post eum
     * singula superscribit */
    si (genitor_lectio_textus(nodus, "electum", titulus, LXIV))
    {
        GenitorElectum e;
                   i32 q;

        si (!quaesitor)
        {
            redde genitor_lectio_recusare(p->causa, nodus,
                "names a favourite, but none can be looked up here:",
                titulus);
        }
        si (!quaesitor(ctx, genitores, r->genitor, titulus, &e))
        {
            redde genitor_lectio_recusare(p->causa, nodus,
                "names an unknown or unreadable favourite", titulus);
        }
        per (q = ZEPHYRUM; q < genitor_parametra_numerus(r->genitor)
            && q < GENITOR_PARAMETRA_MAXIMA; q++)
        {
            r->petitio.valores[q]       = e.petitio.valores[q];
            r->dispersiones[q]          = sparsio ? e.dispersiones[q]
                : 0.0f;
            p->fixa[d->regularum][q]    = VERUM;
        }
        /* forma data semini electi additur; absens: semen ipsum */
        r->petitio.semen = e.petitio.semen
            + (stml_attributum_capere(nodus, "forma") ? (i32)forma
                : ZEPHYRUM);
        p->formae_semen[d->regularum]  = r->petitio.semen;
        p->semen_fixum[d->regularum]   = VERUM;
    }
    si (!genitor_lectio_parametra(p->causa, nodus, r->genitor,
        &r->petitio, r->dispersiones, p->fixa[d->regularum], sparsio))
    {
        redde FALSUM;
    }
    d->regularum++;
    redde VERUM;
}

b32
genitor_scaena_plagula_legere (
         constans Genitores* genitores,
                     chorda  textus,
                    Piscina* piscina,
    GenitorElectumQuaesitor  quaesitor,
                     vacuum* ctx,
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
        redde genitor_lectio_recusare(plagula->causa, NIHIL,
            "no memory", NIHIL);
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
    si (!genitor_lectio_elementum_est(radix, "mundus"))
    {
        redde genitor_lectio_recusare(plagula->causa, radix,
            "is the root element; it must be <mundus>", NIHIL);
    }
    si (!genitor_lectio_attributa_licita(plagula->causa, radix,
        LICITA_MUNDI))
    {
        redde FALSUM;
    }
    si (!genitor_lectio_textus(radix, "titulus", plagula->titulus,
        GENITOR_SCAENA_PLAGULA_TITULUS))
    {
        redde genitor_lectio_recusare(plagula->causa, radix,
            "needs the attribute",
            "titulus");
    }
    si (   !genitor_lectio_numerus(plagula->causa, radix, "latus",
        64.0f,
            GENITOR_SCAENA_LATUS_MINIMUM, GENITOR_SCAENA_LATUS_MAXIMUM,
            &d->latus)
        || !genitor_lectio_numerus(plagula->causa, radix, "tumuli",
        1.6f, 0.0f, 8.0f,
            &d->tumuli)
        || !genitor_lectio_numerus(plagula->causa, radix, "semen", 1.0f,
        0.0f,
            (f32)GENITOR_SEMEN_MAXIMUM, &semen)
        || !genitor_lectio_numerus(plagula->causa, radix, "tempus",
        GENITOR_AESTAS, 0.0f,
            3.0f, &tempus)
        || !genitor_lectio_numerus(plagula->causa, radix, "nix",
            0.0f, 0.0f, 1.0f, &d->nix))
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
        si (genitor_lectio_elementum_est(liber, "vacuum"))
        {
            si (vacuum_visum)
            {
                redde genitor_lectio_recusare(plagula->causa, liber,
                    "appears twice (one clear spot only)", NIHIL);
            }
            vacuum_visum = VERUM;
            si (   !genitor_lectio_attributa_licita(plagula->causa,
                liber, LICITA_VACUI)
                || !genitor_lectio_numerus(plagula->causa, liber, "x",
                0.0f,
                    -GENITOR_SCAENA_LATUS_MAXIMUM,
                    GENITOR_SCAENA_LATUS_MAXIMUM, &d->vacuum_x)
                || !genitor_lectio_numerus(plagula->causa, liber, "z",
                7.0f,
                    -GENITOR_SCAENA_LATUS_MAXIMUM,
                    GENITOR_SCAENA_LATUS_MAXIMUM, &d->vacuum_z)
                || !genitor_lectio_numerus(plagula->causa, liber,
                "radius", 4.0f, 0.0f,
                    64.0f, &d->vacuum_radius))
            {
                redde FALSUM;
            }
        }
        alioquin si (genitor_lectio_elementum_est(liber, "res"))
        {
            si (!_regulam_legere(genitores, plagula, liber, FALSUM,
                quaesitor, ctx))
            {
                redde FALSUM;
            }
        }
        alioquin si (genitor_lectio_elementum_est(liber, "sparsio"))
        {
            si (!_regulam_legere(genitores, plagula, liber, VERUM,
                quaesitor, ctx))
            {
                redde FALSUM;
            }
        }
        alioquin
        {
            redde genitor_lectio_recusare(plagula->causa, liber,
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
        si (!plagula->semen_fixum[k])
        {
            r->petitio.semen = petitio->semen
                + plagula->formae_semen[k];
        }
        per (q = ZEPHYRUM; q < genitor_parametra_numerus(g)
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
