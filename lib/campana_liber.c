/* campana_liber.c - vide campana_liber.h */

#include "campana_liber.h"
#include "stml.h"
#include "xar.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>

nomen structura {
               Piscina* piscina;
    CampanaLibriVitium* vitium;
} Lector;

/* attributum numericum: ubi scribatur, et fines eius */
nomen structura {
    constans character* titulus;
        memoriae_index  offset;
                   f32  imum;
                   f32  summum;
                   b32  necesse;
} Campus;

#define CAMPUS(structura_eius, titulus, imum, summum, necesse) \
    { #titulus, offsetof(structura_eius, titulus), imum, summum, \
      necesse }

hic_manens constans Campus PARTIS[] = {
    CAMPUS(CampanaPars, ratio, 0.01f, 100.0f, VERUM),
    CAMPUS(CampanaPars, vis, 0.0f, 10.0f, VERUM),
    CAMPUS(CampanaPars, mora, 0.001f, 200.0f, VERUM)
};

hic_manens constans Campus FORMAE[] = {
    CAMPUS(CampanaForma, tonus, 1.0f, 20000.0f, VERUM),
    CAMPUS(CampanaForma, diametrum, 0.01f, 10.0f, VERUM),
    CAMPUS(CampanaForma, pondus, 0.0f, 20000.0f, FALSUM)
};

hic_manens constans Campus MORUM[] = {
    CAMPUS(CampanaMores, tonus, 20.0f, 12000.0f, FALSUM),
    CAMPUS(CampanaMores, diametrum, 0.01f, 10.0f, FALSUM),
    CAMPUS(CampanaMores, crassitudo, 0.2f, 5.0f, FALSUM),
    CAMPUS(CampanaMores, duritia, 0.0f, 1.0f, FALSUM),
    CAMPUS(CampanaMores, inaequalitas, 0.0f, 50.0f, FALSUM),
    CAMPUS(CampanaMores, fissura, 0.0f, 1.0f, FALSUM),
    CAMPUS(CampanaMores, resonantia, 0.01f, 10.0f, FALSUM)
};

hic_manens constans Campus LIBRI[] = {
    CAMPUS(CampanaLibriCampana, amplitudo, 0.0f, 1.0f, FALSUM)
};

#define NUMERUS_CAMPORUM(t)  ((i32)(magnitudo(t) / magnitudo((t)[0])))

interior b32
_recusare (
                Lector* l,
                   i32  linea,
    constans character* causa,
                chorda  quid)
{
    si (l->vitium)
    {
        i32 n = quid.mensura > XL ? XL : quid.mensura;

        l->vitium->linea = linea;
        sprintf(l->vitium->causa, "%.70s: %.*s", causa, (integer)n,
            n ? (constans character*)quid.datum : "");
    }
    redde FALSUM;
}

interior constans Campus*
_campum_invenire (
    constans Campus* campi,
                i32  numerus,
             chorda  titulus)
{
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (chorda_aequalis_literis(titulus, campi[k].titulus))
        {
            redde &campi[k];
        }
    }
    redde NIHIL;
}

interior b32
_campos_legere (
                Lector* l,
    constans StmlNodus* nodus,
       constans Campus* campi,
                   i32  numerus,
                vacuum* fructus)
{
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        chorda* c = stml_attributum_capere(nodus, campi[k].titulus);
           f64  v;
           f32  f;

        si (!c)
        {
            si (campi[k].necesse)
            {
                redde _recusare(l, nodus->linea, "attribute missing",
                    chorda_ex_literis(campi[k].titulus, l->piscina));
            }
            perge;
        }
        si (   !chorda_ut_f64(*c, &v)
            || !(   v >= (f64)campi[k].imum
                 && v <= (f64)campi[k].summum))
        {
            redde _recusare(l, nodus->linea, "number out of range", *c);
        }
        f = (f32)v;
        memcpy((character*)fructus + campi[k].offset, &f, magnitudo(f));
    }
    redde VERUM;
}

/* attributum quod nec campus nec verbum notum est */
interior b32
_attributa_probare (
                Lector* l,
    constans StmlNodus* nodus,
       constans Campus* campi,
                   i32  numerus,
                   b32  campana)
{
    i32 n = nodus->attributa ? xar_numerus(nodus->attributa) : ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        constans StmlAttributum* a = (constans StmlAttributum*)
            xar_obtinere(nodus->attributa, k);

        si (   _campum_invenire(campi, numerus, *a->titulus)
            || (   campi != PARTIS
                && chorda_aequalis_literis(*a->titulus, "titulus"))
            || (   campana
                && (   chorda_aequalis_literis(*a->titulus, "forma")
                    || chorda_aequalis_literis(*a->titulus, "semen")
                    || chorda_aequalis_literis(*a->titulus,
                        "amplitudo"))))
        {
            perge;
        }
        redde _recusare(l, nodus->linea, "attribute not known",
            *a->titulus);
    }
    redde VERUM;
}

interior b32
_titulum_legere (
                Lector*  l,
    constans StmlNodus*  nodus,
             character** titulus)
{
    chorda* c = stml_attributum_capere(nodus, "titulus");

    si (!c || c->mensura == ZEPHYRUM)
    {
        redde _recusare(l, nodus->linea, "titulus missing in",
            *nodus->titulus);
    }
    *titulus = chorda_ut_cstr(*c, l->piscina);
    redde *titulus != NIHIL;
}

interior b32
_formam_legere (
                Lector* l,
    constans StmlNodus* nodus,
          CampanaLiber* liber)
{
    CampanaForma* f;
             i32  n = nodus->liberi ? xar_numerus(nodus->liberi)
                 : ZEPHYRUM;
             i32 k;

    si (liber->formarum >= CAMPANAE_LIBRI_FORMAE)
    {
        redde _recusare(l, nodus->linea, "too many", *nodus->titulus);
    }
    f = &liber->formae[liber->formarum];
    si (   !_titulum_legere(l, nodus,
            &liber->formarum_tituli[liber->formarum])
        || !_attributa_probare(l, nodus, FORMAE,
            NUMERUS_CAMPORUM(FORMAE), FALSUM)
        || !_campos_legere(l, nodus, FORMAE, NUMERUS_CAMPORUM(FORMAE),
            f))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        constans StmlNodus* p = *(StmlNodus**)
            xar_obtinere(nodus->liberi, k);

        si (p->genus != (i8)STML_NODUS_ELEMENTUM)
        {
            perge;
        }
        si (!chorda_aequalis_literis(*p->titulus, "pars"))
        {
            redde _recusare(l, p->linea, "expected <pars>",
                *p->titulus);
        }
        si (f->numerus >= CAMPANAE_PARTES)
        {
            redde _recusare(l, p->linea, "too many", *p->titulus);
        }
        si (   !_attributa_probare(l, p, PARTIS,
                NUMERUS_CAMPORUM(PARTIS), FALSUM)
            || !_campos_legere(l, p, PARTIS, NUMERUS_CAMPORUM(PARTIS),
                &f->partes[f->numerus]))
        {
            redde FALSUM;
        }
        f->numerus++;
    }
    si (f->numerus == ZEPHYRUM)
    {
        redde _recusare(l, nodus->linea, "no <pars> in",
            *nodus->titulus);
    }
    liber->formarum++;
    redde VERUM;
}

interior b32
_campanam_legere (
                Lector* l,
    constans StmlNodus* nodus,
          CampanaLiber* liber)
{
    CampanaLibriCampana* c;
           CampanaMores  mores  = campanae_mores_ordinarii();
                 chorda* forma;
                 chorda* semen;
                    i32  k;

    si (liber->campanarum >= CAMPANAE_LIBRI_MAXIMAE)
    {
        redde _recusare(l, nodus->linea, "too many", *nodus->titulus);
    }
    c             = &liber->campanae[liber->campanarum];
    c->amplitudo  = 1.0f;
    mores.tonus   = 0.0f;
    mores.semen   = (i64)liber->campanarum + I;
    si (   !_titulum_legere(l, nodus, &c->titulus)
        || !_attributa_probare(l, nodus, MORUM, NUMERUS_CAMPORUM(MORUM),
            VERUM)
        || !_campos_legere(l, nodus, MORUM, NUMERUS_CAMPORUM(MORUM),
            &mores)
        || !_campos_legere(l, nodus, LIBRI, NUMERUS_CAMPORUM(LIBRI), c))
    {
        redde FALSUM;
    }
    si (campana_libri_invenire(liber, c->titulus))
    {
        redde _recusare(l, nodus->linea, "name used twice",
            *stml_attributum_capere(nodus, "titulus"));
    }
    semen = stml_attributum_capere(nodus, "semen");
    si (semen)
    {
        f64 v;

        si (!chorda_ut_f64(*semen, &v) || !(v >= 0.0 && v < 1.0e9))
        {
            redde _recusare(l, nodus->linea, "number expected", *semen);
        }
        mores.semen = (i64)v;
    }
    forma = stml_attributum_capere(nodus, "forma");
    si (!forma)
    {
        redde _recusare(l, nodus->linea, "forma missing in",
            *nodus->titulus);
    }
    per (k = ZEPHYRUM; k < liber->formarum; k++)
    {
        si (chorda_aequalis_literis(*forma, liber->formarum_tituli[k]))
        {
            frange;
        }
    }
    si (k == liber->formarum)
    {
        redde _recusare(l, nodus->linea, "no such forma", *forma);
    }
    si (!campana_parare(&c->campana, &liber->formae[k], &mores))
    {
        redde _recusare(l, nodus->linea,
            "tonus or diametrum missing in",
            *nodus->titulus);
    }
    liber->campanarum++;
    redde VERUM;
}

CampanaLiber*
campana_librum_legere (
                 chorda  textus,
                Piscina* piscina,
    InternamentumChorda* intern,
     CampanaLibriVitium* vitium)
{
    StmlResultus  r;
    CampanaLiber* liber;
          Lector  l;
             i32  n;
             i32  k;

    l.piscina  = piscina;
    l.vitium   = vitium;
    si (vitium)
    {
        memset(vitium, ZEPHYRUM, magnitudo(*vitium));
    }
    r = stml_legere(textus, piscina, intern);
    si (!r.successus || !r.elementum_radix)
    {
        (vacuum)_recusare(&l, r.linea_erroris, "not valid STML",
            r.error);
        redde NIHIL;
    }
    si (!chorda_aequalis_literis(*r.elementum_radix->titulus,
        "campanae"))
    {
        (vacuum)_recusare(&l, r.elementum_radix->linea,
            "expected <campanae>", *r.elementum_radix->titulus);
        redde NIHIL;
    }
    liber = (CampanaLiber*)piscina_allocare(piscina, magnitudo(*liber));
    si (!liber)
    {
        redde NIHIL;
    }
    memset(liber, ZEPHYRUM, magnitudo(*liber));
    n = r.elementum_radix->liberi
        ? xar_numerus(r.elementum_radix->liberi) : ZEPHYRUM;
    per (k = ZEPHYRUM; k < n; k++)
    {
        constans StmlNodus* nodus = *(StmlNodus**)
            xar_obtinere(r.elementum_radix->liberi, k);
                       b32 bene;

        si (nodus->genus != (i8)STML_NODUS_ELEMENTUM)
        {
            perge;
        }
        si (chorda_aequalis_literis(*nodus->titulus, "forma"))
        {
            bene = _formam_legere(&l, nodus, liber);
        }
        alioquin si (chorda_aequalis_literis(*nodus->titulus,
                     "campana"))
        {
            bene = _campanam_legere(&l, nodus, liber);
        }
        alioquin
        {
            bene = _recusare(&l, nodus->linea, "element not known",
                *nodus->titulus);
        }
        si (!bene)
        {
            redde NIHIL;
        }
    }
    redde liber;
}

constans CampanaLibriCampana*
campana_libri_invenire (
    constans CampanaLiber* liber,
       constans character* titulus)
{
    i32 k;

    per (k = ZEPHYRUM; k < liber->campanarum; k++)
    {
        si (strcmp(liber->campanae[k].titulus, titulus) == ZEPHYRUM)
        {
            redde &liber->campanae[k];
        }
    }
    redde NIHIL;
}
