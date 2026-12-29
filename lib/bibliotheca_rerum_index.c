/* bibliotheca_rerum_index.c - index rerum et iudicium eius; caput
 * include/bibliotheca_rerum_index.h
 */
#include "bibliotheca_rerum_index.h"
#include "chorda_aedificator.h"
#include "filum.h"
#include "internamentum.h"
#include "iter_directoria.h"
#include "sigillum.h"
#include "stml.h"

#include <string.h>

#define CAPSA_OCTETI  65536
#define PROFUNDITAS_MAXIMA  XVI


/* ==================================================
 * Lectio indicis
 * ================================================== */

interior chorda
_iunctae (
    constans character* prior,
                chorda  media,
    constans character* ultima,
               Piscina* piscina)
{
    ChordaAedificator* a = chorda_aedificator_creare(piscina, CXXVIII);

    chorda_aedificator_appendere_literis(a, prior);
    chorda_aedificator_appendere_chorda(a, media);
    chorda_aedificator_appendere_literis(a, ultima);
    redde chorda_aedificator_finire(a);
}

interior chorda
_via_rei (
     chorda  collectio,
     chorda  via,
    Piscina* piscina)
{
    ChordaAedificator* a = chorda_aedificator_creare(piscina, CXXVIII);

    chorda_aedificator_appendere_chorda(a, collectio);
    chorda_aedificator_appendere_literis(a, "/");
    chorda_aedificator_appendere_chorda(a, via);
    redde chorda_aedificator_finire(a);
}

/* attributum necessarium et non vacuum */
interior b32
_attributum (
              StmlNodus* nodus,
     constans character* titulus,
                 chorda* valor,
                Piscina* piscina,
                 chorda* causa)
{
    chorda* v = stml_attributum_capere(nodus, titulus);

    si (v == NIHIL || v->mensura == ZEPHYRUM)
    {
        *causa = _iunctae("attributum abest: ",
            chorda_ex_literis(titulus, piscina), "", piscina);
        redde FALSUM;
    }
    *valor = *v;
    redde VERUM;
}

/* via relativa quae directorium suum non exit: partes vacuae, "." et
 * ".." et '\' et ':' recusantur */
interior b32
_via_tuta (
    chorda via)
{
    i32 initium = ZEPHYRUM;
    i32 i;

    per (i = ZEPHYRUM; i <= via.mensura; i++)
    {
        si (i == via.mensura || via.datum[i] == '/')
        {
            i32 n = i - initium;

            si (   n == ZEPHYRUM
                || (n == I && via.datum[initium] == '.')
                || (n == II && via.datum[initium] == '.'
                    && via.datum[initium + I] == '.'))
            {
                redde FALSUM;
            }
            initium = i + I;
        }
        alioquin si (via.datum[i] == '\\' || via.datum[i] == ':')
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior b32
_sigillum_validum (
    chorda sigillum)
{
    i32 i;

    si (sigillum.mensura != SIGILLUM_HEX_MENSURA - I)
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < sigillum.mensura; i++)
    {
        i8 c = sigillum.datum[i];

        si (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f')))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior b32
_collectio_nota (
    constans IndexRerum* index,
                 chorda  titulus)
{
    i32 i;

    per (i = ZEPHYRUM; i < xar_numerus(index->collectiones); i++)
    {
        si (chorda_aequalis(*(chorda*)xar_obtinere(index->collectiones,
                i), titulus))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior constans ResInscripta*
_rem_quaerere (
    constans IndexRerum* index,
                 chorda  collectio,
                 chorda  via)
{
    i32 i;

    per (i = ZEPHYRUM; i < xar_numerus(index->res); i++)
    {
        constans ResInscripta* r = (constans ResInscripta*)
            xar_obtinere(index->res, i);

        si (   chorda_aequalis(r->collectio, collectio)
            && chorda_aequalis(r->via, via))
        {
            redde r;
        }
    }
    redde NIHIL;
}

interior b32
_rem_legere (
    IndexRerum* index,
     StmlNodus* nodus,
       Piscina* piscina,
        chorda* causa)
{
    ResInscripta  r;
    ResInscripta* sedes;
          chorda  mensura;
          chorda  exemplar;

    memset(&r, ZEPHYRUM, magnitudo(r));
    si (   !_attributum(nodus, "titulus", &r.titulus, piscina, causa)
        || !_attributum(nodus, "genus", &r.genus, piscina, causa)
        || !_attributum(nodus, "collectio", &r.collectio, piscina,
               causa)
        || !_attributum(nodus, "via", &r.via, piscina, causa)
        || !_attributum(nodus, "mensura", &mensura, piscina, causa)
        || !_attributum(nodus, "sigillum", &r.sigillum, piscina, causa)
        || !_attributum(nodus, "fons", &r.fons, piscina, causa)
        || !_attributum(nodus, "auctor", &r.auctor, piscina, causa)
        || !_attributum(nodus, "licentia", &r.licentia, piscina, causa)
        || !_attributum(nodus, "redistributio", &r.redistributio,
               piscina, causa)
        || !_attributum(nodus, "derivatio", &r.derivatio, piscina,
               causa)
        || !_attributum(nodus, "exemplar", &exemplar, piscina, causa))
    {
        redde FALSUM;
    }
    r.exemplar = chorda_aequalis_literis(exemplar, "verum");
    si (!chorda_ut_s64(mensura, &r.mensura) || r.mensura < 0)
    {
        *causa = _iunctae("mensura prava: ", mensura, "", piscina);
        redde FALSUM;
    }
    si (!_sigillum_validum(r.sigillum))
    {
        *causa = _iunctae("sigillum pravum: ", r.sigillum, "", piscina);
        redde FALSUM;
    }
    si (!_collectio_nota(index, r.collectio))
    {
        *causa = _iunctae("collectio ignota: ", r.collectio, "",
            piscina);
        redde FALSUM;
    }
    si (!_via_tuta(r.via))
    {
        *causa = _iunctae("via collectionem exit: ", r.via, "",
            piscina);
        redde FALSUM;
    }
    si (_rem_quaerere(index, r.collectio, r.via) != NIHIL)
    {
        *causa = _iunctae("res bis inscripta: ", r.via, "", piscina);
        redde FALSUM;
    }
    sedes   = (ResInscripta*)xar_addere(index->res);
    *sedes  = r;
    redde VERUM;
}

IndexRerum*
index_rerum_legere (
      chorda  textus,
     Piscina* piscina,
      chorda* causa)
{
    StmlResultus  r;
      IndexRerum* index;
             i32  i;

    r = stml_legere(textus, piscina, internamentum_creare(piscina));
    si (   !r.successus || r.elementum_radix == NIHIL
        || !chorda_aequalis_literis(*r.elementum_radix->titulus,
               "bibliotheca"))
    {
        *causa = chorda_ex_literis(
            "index STML non est aut radix non <bibliotheca>", piscina);
        redde NIHIL;
    }
    index = (IndexRerum*)piscina_allocare(piscina, magnitudo(*index));
    index->collectiones = xar_creare(piscina, (i32)magnitudo(chorda));
    index->res           = xar_creare(piscina,
        (i32)magnitudo(ResInscripta));
    per (i = ZEPHYRUM; i < stml_numerus_liberorum(r.elementum_radix);
        i++)
    {
        StmlNodus* n = stml_liberum_ad_indicem(r.elementum_radix, i);
           chorda  titulus;

        si (n->genus != STML_NODUS_ELEMENTUM)
        {
            perge;
        }
        si (chorda_aequalis_literis(*n->titulus, "collectio"))
        {
            si (!_attributum(n, "titulus", &titulus, piscina, causa))
            {
                redde NIHIL;
            }
            si (!_via_tuta(titulus))
            {
                *causa = _iunctae("collectio prava: ", titulus, "",
                    piscina);
                redde NIHIL;
            }
            *(chorda*)xar_addere(index->collectiones) = titulus;
        }
        alioquin si (chorda_aequalis_literis(*n->titulus, "res"))
        {
            si (!_rem_legere(index, n, piscina, causa))
            {
                redde NIHIL;
            }
        }
        alioquin
        {
            *causa = _iunctae("elementum ignotum: ", *n->titulus, "",
                piscina);
            redde NIHIL;
        }
    }
    redde index;
}


/* ==================================================
 * Iudicium
 * ================================================== */

interior vacuum
_vitium (
               Xar* vitia,
    ResVitiumGenus  genus,
            chorda  via,
            chorda  causa)
{
    ResVitium* v = (ResVitium*)xar_addere(vitia);

    v->genus  = genus;
    v->via    = via;
    v->causa  = causa;
}

/* SHA-256 plagulae per partes; FALSUM si legi non potest */
interior b32
_plagulam_sigillare (
    constans character* via,
             character* hex,
               Piscina* piscina)
{
      FilumOctetorumLector* lector = filum_octeti_aperire(via, piscina);
         SigillumContextus  contextus;
                  Sigillum  sigillum;
                        i8* capsa;
                       s32  n;

    si (lector == NIHIL)
    {
        redde FALSUM;
    }
    capsa = (i8*)piscina_allocare(piscina, CAPSA_OCTETI);
    sigillum_incipere(&contextus);
    dum ((n = filum_octeti_legere(lector, capsa, CAPSA_OCTETI)) > 0)
    {
        sigillum_addere(&contextus, capsa, (memoriae_index)n);
    }
    filum_octeti_claudere(lector);
    sigillum = sigillum_finire(&contextus);
    sigillum_hex(&sigillum, hex);
    redde n == 0;
}

interior vacuum
_rem_iudicare (
    constans ResInscripta* r,
       constans character* radix,
                      Xar* vitia,
                  Piscina* piscina)
{
       character hex[SIGILLUM_HEX_MENSURA];
          chorda relativa = _via_rei(r->collectio, r->via, piscina);
          chorda plena    = _via_rei(chorda_ex_literis(radix, piscina),
              relativa, piscina);
       character* via      = chorda_ut_cstr(plena, piscina);
         Piscina* fugax;

    si (!filum_existit(via))
    {
        _vitium(vitia, RES_ABEST, relativa, chorda_ex_literis(
            r->exemplar ? "res primaria: ex apographo restitue"
                : "refici potest: vide derivationem", piscina));
        redde;
    }
    si ((s64)filum_mensura(via) != r->mensura)
    {
        _vitium(vitia, RES_MUTATA, relativa, chorda_ex_literis(
            "mensura alia", piscina));
        redde;
    }
    fugax = piscina_generare_dynamicum("res_sigillum",
        CAPSA_OCTETI * II);
    si (!_plagulam_sigillare(via, hex, fugax))
    {
        _vitium(vitia, RES_MUTATA, relativa, chorda_ex_literis(
            "legi non potest", piscina));
    }
    alioquin si (!chorda_aequalis_literis(r->sigillum, hex))
    {
        _vitium(vitia, RES_MUTATA, relativa, chorda_ex_literis(
            "sigillum aliud", piscina));
    }
    piscina_destruere(fugax);
}

/* plagulae sub RADIX/collectio/sub quas index non nominat */
interior vacuum
_non_inscripta (
    constans IndexRerum* index,
     constans character* radix,
                 chorda  collectio,
                 chorda  sub,
                    i32  profunditas,
                    Xar* vitia,
                Piscina* piscina)
{
     DirectoriumIterator* iterator;
    DirectoriumIntroitus* x;
                  chorda  via;

    via = _via_rei(chorda_ex_literis(radix, piscina), collectio,
        piscina);
    si (sub.mensura > ZEPHYRUM)
    {
        via = _via_rei(via, sub, piscina);
    }
    si (profunditas >= PROFUNDITAS_MAXIMA)
    {
        _vitium(vitia, RES_NON_INSCRIPTA, _via_rei(collectio, sub,
            piscina), chorda_ex_literis(
            "nimis profunda: non ambulata", piscina));
        redde;
    }
    iterator = directorium_iterator_aperire(chorda_ut_cstr(via,
        piscina),
        piscina);
    si (iterator == NIHIL)
    {
        redde;     /* collectio abest: res eius iam ABEST dicuntur */
    }
    dum ((x = directorium_iterator_proximum(iterator)) != NIHIL)
    {
        chorda relativa;

        si (   directorium_titulus_systematis(x->titulus)
            || chorda_aequalis_literis(x->titulus, ".")
            || chorda_aequalis_literis(x->titulus, ".."))
        {
            perge;
        }
        relativa = sub.mensura > ZEPHYRUM
            ? _via_rei(sub, x->titulus, piscina)
            : chorda_transcribere(x->titulus, piscina);
        si (x->genus == INTROITUS_DIRECTORIUM && !x->est_nexus)
        {
            _non_inscripta(index, radix, collectio, relativa,
                profunditas + I, vitia, piscina);
        }
        alioquin si (_rem_quaerere(index, collectio, relativa)
                     == NIHIL)
        {
            _vitium(vitia, RES_NON_INSCRIPTA, _via_rei(collectio,
                relativa, piscina), chorda_ex_literis(
                "index eam non nominat", piscina));
        }
    }
    directorium_iterator_claudere(iterator);
}

Xar*
index_rerum_iudicare (
    constans IndexRerum* index,
     constans character* radix,
                Piscina* piscina,
                 chorda* causa)
{
       Xar* vitia;
    chorda  vacua;
       i32  i;

    si (!filum_directorium_existit(radix))
    {
        *causa = _iunctae("radix abest: ", chorda_ex_literis(radix,
            piscina), "", piscina);
        redde NIHIL;
    }
    vacua.datum    = NIHIL;
    vacua.mensura  = ZEPHYRUM;
    vitia          = xar_creare(piscina, (i32)magnitudo(ResVitium));
    per (i = ZEPHYRUM; i < xar_numerus(index->res); i++)
    {
        _rem_iudicare((constans ResInscripta*)xar_obtinere(index->res,
            i), radix, vitia, piscina);
    }
    per (i = ZEPHYRUM; i < xar_numerus(index->collectiones); i++)
    {
        _non_inscripta(index, radix, *(chorda*)xar_obtinere(
            index->collectiones, i), vacua, ZEPHYRUM, vitia, piscina);
    }
    redde vitia;
}

constans character*
res_vitii_titulus (
    ResVitiumGenus genus)
{
    commutatio (genus)
    {
        casus RES_ABEST:
            redde "ABEST";
        casus RES_MUTATA:
            redde "MUTATA";
        casus RES_NON_INSCRIPTA:
        ordinarius:
            redde "NON INSCRIPTA";
    }
}
