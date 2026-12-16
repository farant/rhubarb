/* moderamen_stml.c - ModeramenCaptum[] <-> STML (moderamen_stml.h) */
#include "latina.h"
#include "moderamen_stml.h"
#include "stml.h"
#include <string.h>

/* ordo = ModeramenNotitiaGenus - I */
hic_manens constans character* tituli_generum[] = {
    "conexa", "seiuncta", "mutata"
};
#define GENERA_NUMERUS  III

/* ordo = ModeramenFamilia */
hic_manens constans character* tituli_familiarum[] = {
    "ignota", "xbox", "playstation", "nintendo", "alia"
};
#define FAMILIAE_NUMERUS  V


/* ==================================================
 * SCRIBERE
 * ================================================== */

interior vacuum
_attr_numerus (
              StmlNodus* n,
                Piscina* p,
    InternamentumChorda* in,
     constans character* t,
                    s64  v)
{
    stml_attributum_addere_chorda(n, p, in, t, chorda_ex_s64(v, p));
}

/* '%', '"' et octeti regiminis (< 0x20, 0x7F) -> %XX */
interior vacuum
_attr_titulus (
                      StmlNodus* n,
                        Piscina* p,
            InternamentumChorda* in,
    constans ModeramenIdentitas* q)
{
    constans character* hex = "0123456789ABCDEF";
             character  textus[MODERAMEN_TITULI_MAXIMI * III + I];
                   i32  longitudo  = q->tituli_longitudo;
                   i32  scripti    = ZEPHYRUM;
                   i32  k;

    si (longitudo > MODERAMEN_TITULI_MAXIMI)
    {
        longitudo = MODERAMEN_TITULI_MAXIMI;
    }
    per (k = ZEPHYRUM; k < longitudo; k++)
    {
        i32 c = (i32)(insignatus character)q->titulus[k];

        si (c == '%' || c == '"' || c < 0x20 || c == 0x7F)
        {
            textus[scripti++] = '%';
            textus[scripti++] = hex[(c >> IV) & 0x0F];
            textus[scripti++] = hex[c & 0x0F];
        } alioquin
        {
            textus[scripti++] = q->titulus[k];
        }
    }
    textus[scripti] = '\0';
    /* valor vacuus in STML scribi non potest: titulus vacuus
     * attributum omittit */
    si (scripti > ZEPHYRUM)
    { stml_attributum_addere(n, p, in, "titulus", textus);
    }
}

interior vacuum
_attr_lectio (
                   StmlNodus* n,
                     Piscina* p,
         InternamentumChorda* in,
    constans ModeramenLectio* l)
{
    _attr_numerus(n, p, in, "bullae", (s64)l->bullae);
    _attr_numerus(n, p, in, "sinister_x", (s64)l->sinister_x);
    _attr_numerus(n, p, in, "sinister_y", (s64)l->sinister_y);
    _attr_numerus(n, p, in, "dexter_x", (s64)l->dexter_x);
    _attr_numerus(n, p, in, "dexter_y", (s64)l->dexter_y);
    _attr_numerus(n, p, in, "trahens_sinister",
        (s64)l->trahens_sinister);
    _attr_numerus(n, p, in, "trahens_dexter", (s64)l->trahens_dexter);
}

chorda
moderamen_scribere_stml (
           constans Xar* capta,
                Piscina* piscina,
    InternamentumChorda* intern,
                    b32  pulchrum)
{
    StmlNodus* radix;
       chorda  vacua;
          i32  numerus;
          i32  k;

    vacua.datum    = NIHIL;
    vacua.mensura  = ZEPHYRUM;
    si (capta == NIHIL || piscina == NIHIL || intern == NIHIL)
    {
        redde vacua;
    }
    radix    = stml_elementum_creare(piscina, intern,
        "moderamen_index");
    numerus  = xar_numerus(capta);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        constans ModeramenCaptum* c =
            (constans ModeramenCaptum*)xar_obtinere(capta, k);
                       StmlNodus* n;
                             i32  genus = (i32)c->genus;

        si (genus < I || genus > GENERA_NUMERUS)
        {
            redde vacua;
        }
        n = stml_elementum_creare(piscina, intern, "captum");
        stml_attributum_addere(n, piscina, intern, "genus",
            tituli_generum[genus - I]);
        _attr_numerus(n, piscina, intern, "tempus", c->tempus_ms);
        _attr_numerus(n, piscina, intern, "manubrium",
            (s64)c->manubrium);
        si (c->genus == MODERAMEN_NOTITIA_CONEXA)
        {
            i32 familia = (i32)c->identitas.familia;

            si (familia >= FAMILIAE_NUMERUS)
            {
                redde vacua;
            }
            stml_attributum_addere(n, piscina, intern, "familia",
                tituli_familiarum[familia]);
            _attr_titulus(n, piscina, intern, &c->identitas);
            si (c->identitas.signum_adest)
            {
                _attr_numerus(n, piscina, intern, "signum",
                    (s64)c->identitas.signum);
            }
        }
        si (c->genus != MODERAMEN_NOTITIA_SEIUNCTA)
        {
            _attr_lectio(n, piscina, intern, &c->lectio);
        }
        stml_liberum_addere(radix, n);
    }
    redde stml_scribere(radix, piscina, pulchrum);
}


/* ==================================================
 * LEGERE
 * ================================================== */

/* attributum necessarium, numericum, intra fines */
interior b32
_numerus (
    constans StmlNodus* n,
    constans character* t,
                   s64  minimus,
                   s64  maximus,
                   s64* v)
{
    chorda* c = stml_attributum_capere(n, t);

    si (c == NIHIL || !chorda_ut_s64(*c, v))
    {
        redde FALSUM;
    }
    redde *v >= minimus && *v <= maximus;
}

/* index tituli in tabula; FALSUM si attributum abest aut ignotum */
interior b32
_index_tituli (
     constans StmlNodus*  n,
     constans character*  t,
     constans character** tabula,
                    i32   numerus,
                    i32*  index)
{
    chorda* c = stml_attributum_capere(n, t);
       i32  k;

    si (c == NIHIL)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (chorda_aequalis_literis(*c, tabula[k]))
        {
            *index = k;
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* cifra hexadecimalis; -1 si non est */
interior s32
_hex (
    i32 c)
{
    si (c >= '0' && c <= '9')
    {
        redde (s32)(c - '0');
    }
    si (c >= 'A' && c <= 'F')
    {
        redde (s32)(c - 'A' + X);
    }
    si (c >= 'a' && c <= 'f')
    {
        redde (s32)(c - 'a' + X);
    }
    redde -1;
}

interior b32
_titulum_legere (
    constans StmlNodus* n,
    ModeramenIdentitas* q)
{
    chorda* c      = stml_attributum_capere(n, "titulus");
       i32  lecti  = ZEPHYRUM;
       i32  k;

    /* attributum absens = titulus vacuus (q iam nullum) */
    si (c == NIHIL)
    { redde VERUM;
    }
    per (k = ZEPHYRUM; k < (i32)c->mensura; k++)
    { i32 octetus = (i32)c->datum[k];

        si (octetus == '%')
        {
            s32 altus;
            s32 imus_hex;

            si (k + II >= (i32)c->mensura)
            {
                redde FALSUM;
            }
            altus     = _hex((i32)c->datum[k + I]);
            imus_hex  = _hex((i32)c->datum[k + II]);
            si (altus < ZEPHYRUM || imus_hex < ZEPHYRUM)
            {
                redde FALSUM;
            }
            octetus  = (i32)(altus * XVI + imus_hex);
            k        += II;
        }
        si (lecti >= MODERAMEN_TITULI_MAXIMI)
        {
            redde FALSUM;
        }
        q->titulus[lecti++] = (character)octetus;
    }
    q->tituli_longitudo = lecti;
    redde VERUM;
}

interior b32
_lectionem_legere (
    constans StmlNodus* n,
       ModeramenLectio* l)
{
    s64 minimus = -(s64)MODERAMEN_AXIS_MAXIMUS;
    s64 maximus = (s64)MODERAMEN_AXIS_MAXIMUS;
    s64 bullae;
    s64 sx;
    s64 sy;
    s64 dx;
    s64 dy;
    s64 ts;
    s64 td;

    si (   !_numerus(n, "bullae", ZEPHYRUM, (s64)0xFFFFFFFF, &bullae)
        || !_numerus(n, "sinister_x", minimus, maximus, &sx)
        || !_numerus(n, "sinister_y", minimus, maximus, &sy)
        || !_numerus(n, "dexter_x", minimus, maximus, &dx)
        || !_numerus(n, "dexter_y", minimus, maximus, &dy)
        || !_numerus(n, "trahens_sinister", ZEPHYRUM,
            (s64)MODERAMEN_TRAHENS_MAXIMUS, &ts)
        || !_numerus(n, "trahens_dexter", ZEPHYRUM,
            (s64)MODERAMEN_TRAHENS_MAXIMUS, &td))
    {
        redde FALSUM;
    }
    l->bullae            = (i32)bullae;
    l->sinister_x        = (s16)sx;
    l->sinister_y        = (s16)sy;
    l->dexter_x          = (s16)dx;
    l->dexter_y          = (s16)dy;
    l->trahens_sinister  = (i8)ts;
    l->trahens_dexter    = (i8)td;
    redde VERUM;
}

/* c iam nullum */
interior b32
_captum_legere (
    constans StmlNodus* n,
       ModeramenCaptum* c)
{
    chorda* tempus = stml_attributum_capere(n, "tempus");
       s64  manubrium;
       i32  index;

    si (!_index_tituli(n, "genus", tituli_generum, GENERA_NUMERUS,
        &index))
    {
        redde FALSUM;
    }
    c->genus = (ModeramenNotitiaGenus)(index + I);
    si (tempus == NIHIL || !chorda_ut_s64(*tempus, &c->tempus_ms))
    {
        redde FALSUM;
    }
    si (!_numerus(n, "manubrium", ZEPHYRUM, (s64)0xFFFFFFFF,
        &manubrium))
    {
        redde FALSUM;
    }
    c->manubrium = (i32)manubrium;
    si (c->genus == MODERAMEN_NOTITIA_SEIUNCTA)
    {
        redde VERUM;
    }
    si (!_lectionem_legere(n, &c->lectio))
    {
        redde FALSUM;
    }
    si (c->genus == MODERAMEN_NOTITIA_CONEXA)
    {
        chorda* signum = stml_attributum_capere(n, "signum");

        si (!_index_tituli(n, "familia", tituli_familiarum,
            FAMILIAE_NUMERUS, &index))
        {
            redde FALSUM;
        }
        c->identitas.familia = (ModeramenFamilia)index;
        si (!_titulum_legere(n, &c->identitas))
        {
            redde FALSUM;
        }
        si (signum != NIHIL)
        {
            s64 valor;

            si (!chorda_ut_s64(*signum, &valor))
            {
                redde FALSUM;
            }
            c->identitas.signum_adest  = VERUM;
            c->identitas.signum        = (i64)valor;
        }
    }
    redde VERUM;
}

Xar*
moderamen_legere_stml (
     constans character* cstr,
                Piscina* piscina,
    InternamentumChorda* intern)
{
    StmlResultus  res;
             Xar* index;
       StmlNodus* n;

    si (cstr == NIHIL || piscina == NIHIL || intern == NIHIL)
    {
        redde NIHIL;
    }
    res = stml_legere_ex_literis(cstr, piscina, intern);
    si (   !res.successus || !res.elementum_radix
        || res.elementum_radix->titulus == NIHIL
        || !chorda_aequalis_literis(*res.elementum_radix->titulus,
            "moderamen_index"))
    {
        redde NIHIL;
    }
    index  = xar_creare(piscina, (i32)magnitudo(ModeramenCaptum));
    n      = stml_primus_liberum(res.elementum_radix);
    dum (n)
    {
        si (n->genus == STML_NODUS_ELEMENTUM)
        {
            ModeramenCaptum* c;

            si (   n->titulus == NIHIL
                || !chorda_aequalis_literis(*n->titulus, "captum"))
            {
                redde NIHIL;
            }
            c = (ModeramenCaptum*)xar_addere(index);
            memset(c, ZEPHYRUM, magnitudo(ModeramenCaptum));
            si (!_captum_legere(n, c))
            {
                redde NIHIL;
            }
        }
        n = stml_frater_proximus(n);
    }
    redde index;
}
