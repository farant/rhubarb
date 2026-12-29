/* bibliothecae.c - lineae #include -> plagulae .c interpreti
 * onerandae (vide bibliothecae.h; officina-bibliothecae-spec.md). */

#include "postulata_posix.h"
#include "officina_systema_windows.h"
#include "bibliothecae.h"
#include "aedilis.h"
#include "aedilis_silva.h"
#include "chorda_aedificator.h"
#include "filum.h"
#include "iter_directoria.h"

#include <stdio.h>
#include <string.h>
#ifndef _WIN32
#include <unistd.h>
#endif

#define DIRECTORIUM_SCOPI "build/bibliothecae_scopi"

/* varians quae ONERATUR: corpora hospitis (M6 2b.1). In Windows
 * x_windows.c, alibi x_posix.c - eadem electio quam aedificatio
 * nativa hospitis facit (bin/aedilis --varians) */
#ifdef _WIN32
#define VARIANS_ONERIS "windows"
#else
#define VARIANS_ONERIS "posix"
#endif
#define VIA_MAXIMA           1024
#define CAPSA_INDICIS        65536

structura Bibliothecae {
                Piscina* piscina;
              character* radix;
    AedilisConfiguratio* configuratio;
           AedilisSilva* extractor;
     constans character* varians;   /* "posix" | "windows" */
};

/* scopus quisque via nova PER PROCESSUM, non per resolutorem:
 * resolutores duo eodem processu vias easdem aliter rescriberent
 * (et reliquias alterius delerent - planta 'scopus relictus') */
hic_manens i32 numerator_scopi = ZEPHYRUM;


/* ==================================================
 * causae
 * ================================================== */

interior vacuum
_causam_ponere (
               Piscina* piscina,
                chorda* causa_out,
    constans character* textus)
{
    si (causa_out != NIHIL)
    {
        *causa_out = chorda_ex_literis(textus, piscina);
    }
}

/* "<caput>" aut "(scopus)" si caput vacuum (annotatio, regula) */
interior vacuum
_caput_appendere (
    ChordaAedificator* a,
               chorda  caput)
{
    si (caput.mensura == ZEPHYRUM)
    {
        chorda_aedificator_appendere_literis(a, "(scopus)");
    }
    alioquin
    {
        chorda_aedificator_appendere_chorda(a, caput);
    }
}


/* ==================================================
 * creatio
 * ================================================== */

Bibliothecae*
bibliothecae_creare (
               Piscina* piscina,
    constans character* radix,
                chorda* causa_out)
{
    Bibliothecae* b;
       character  via_stml[VIA_MAXIMA];

    si (   piscina            == NIHIL || radix == NIHIL
        || strlen(radix) + XX >= magnitudo(via_stml))
    {
        _causam_ponere(piscina, causa_out,
            "bibliothecae: radix invalida");
        redde NIHIL;
    }
    b = (Bibliothecae*)piscina_allocare(piscina,
        magnitudo(Bibliothecae));
    si (b == NIHIL)
    {
        redde NIHIL;
    }
    memset(b, ZEPHYRUM, magnitudo(Bibliothecae));
    b->piscina = piscina;
    b->varians = VARIANS_ONERIS;
    b->radix   = chorda_ut_cstr(chorda_ex_literis(radix, piscina),
        piscina);
    sprintf(via_stml, "%s/aedilis.stml", radix);
    b->configuratio = aedilis_configurationem_legere(piscina,
        via_stml, causa_out);
    si (b->configuratio == NIHIL)
    {
        redde NIHIL;
    }
    b->extractor = aedilis_silva_creare(piscina, b->configuratio,
        NIHIL, NIHIL, NIHIL);
    si (b->extractor == NIHIL)
    {
        _causam_ponere(piscina, causa_out,
            "bibliothecae: extractor silvae parari nequit");
        redde NIHIL;
    }
    redde b;
}


/* ==================================================
 * resolutio: derivatio bina + index negationis
 * ================================================== */

/* caput implementationem CONVENTIONIS (include/x.h -> lib/x_*)
 * in fructu habet? Obiecta per annotationem corporis non numerantur:
 * fenestra.h corpus fenestra_textus.c fert, sed implementatio eius
 * vera (fenestra_macos.m) sub posix nulla est. */
interior b32
_fons_conventionis (
    constans AedilisFructus* fructus,
                     chorda  caput)
{
    i32 k;

    per (k = ZEPHYRUM; k < xar_numerus(fructus->obiecta); k++)
    {
        AedilisObiectum* o = (AedilisObiectum*)xar_obtinere(
            fructus->obiecta, k);

        si (   o->origo == AEDILIS_ORIGO_DERIVATUM
            && chorda_aequalis(o->caput, caput))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior b32
_viam_addere (
         Xar* viae,
      chorda  via)
{
       i32  k;
    chorda* novum;

    per (k = ZEPHYRUM; k < xar_numerus(viae); k++)
    {
        si (chorda_aequalis(*(chorda*)xar_obtinere(viae, k), via))
        {
            redde VERUM;
        }
    }
    novum = (chorda*)xar_addere(viae);
    si (novum == NIHIL)
    {
        redde FALSUM;
    }
    *novum = via;
    redde VERUM;
}

interior b32
_est_m (
    chorda via)
{
    redde via.mensura >= II
        && via.datum[via.mensura - II] == (i8)'.'
        && via.datum[via.mensura - I] == (i8)'m';
}

/* recusatio "<caput> solum implementationem macOS habet (<via>)" */
interior vacuum
_recusare_macos (
            Piscina* piscina,
             chorda* causa_out,
    AedilisObiectum* o)
{
    ChordaAedificator* a = chorda_aedificator_creare(piscina, CXXVIII);

    _caput_appendere(a, o->caput);
    chorda_aedificator_appendere_literis(a,
        " solum implementationem macOS habet (");
    chorda_aedificator_appendere_chorda(a, o->via);
    chorda_aedificator_appendere_literis(a,
        ") - machinula Objective-C non currit");
    si (causa_out != NIHIL)
    {
        *causa_out = chorda_aedificator_finire(a);
    }
}

/* Implementatio macOS SOLA capitis: 'include/x.h' -> 'lib/x_macos.m'
 * (alibi idem directorium), si in arbore exstat. Quaestio ARBORIS
 * est, non hospitis (M6 I.5): olim derivatio altera sub hospite
 * currente eam detegebat - in Linux nullum .m videbat et fenestra.h
 * tacite sine implementatione accipiebatur. */
interior b32
_viam_macos_solam (
    constans Bibliothecae* b,
                   chorda  caput,
                  Piscina* piscina,
                   chorda* via_out)
{
    character relativa[VIA_MAXIMA];
    character plena[VIA_MAXIMA];
          s32 limes = -I;
          s32 finis = (s32)caput.mensura;
          s32 k;

    per (k = ZEPHYRUM; k < finis; k++)
    {
        si (caput.datum[k] == (i8)'/')
        {
            limes = k;
        }
    }
    si (   finis < II
        || caput.datum[finis - II] != (i8)'.'
        || caput.datum[finis - I]  != (i8)'h'
        || strlen(b->radix) + (memoriae_index)caput.mensura + XXXII
            >= magnitudo(plena))
    {
        redde FALSUM;
    }
    si (limes == VII && memcmp(caput.datum, "include", VII) == ZEPHYRUM)
    {
        sprintf(relativa, "lib/%.*s_macos.m", (int)(finis - limes
            - III),
            (constans character*)caput.datum + limes + I);
    }
    alioquin
    {
        sprintf(relativa, "%.*s%.*s_macos.m", (int)(limes + I),
            (constans character*)caput.datum,
            (int)(finis - limes - III),
            (constans character*)caput.datum + limes + I);
    }
    sprintf(plena, "%s/%s", b->radix, relativa);
    si (!filum_existit(plena))
    {
        redde FALSUM;
    }
    *via_out = chorda_transcribere(chorda_ex_literis(relativa, piscina),
        piscina);
    redde VERUM;
}

/* Modus MUNDI (M5b I.7): fons qui onerari nequit (vendor, .m,
 * nimis magnus, absens) clausuram NON frangit - praeteritur et in
 * indice semel nominatur ("via: causa brevis"). Caput CUIUS corpus
 * praeteritum est FRACTUM notatur (semel, cum causa plena prima):
 * fontes eius nusquam in mundum intrant - codex domus cuius data aut
 * implementatio deest vocatus decipulam NOMINATAM dat, non lectionem
 * symboli absentis (vitium sine nomine, ruina). Paria (via, caput)
 * omnium clausurarum colliguntur; mundus in fine cribratur. NIHIL =
 * modus clamosus (ex_textu, ex_via). Omnia in piscina mundi. */
nomen structura {
        Xar* index;           /* chorda "via: causa brevis" */
    Piscina* piscina;
        Xar* capita_fracta;   /* chorda "include/x.h" */
        Xar* causae_fractae;  /* chorda, causa plena (par priori) */
        Xar* viae_parium;     /* chorda */
        Xar* capita_parium;   /* chorda; mensura 0 = sine capite */
} MundusCribrum;

interior b32
_caput_fractum (
    constans MundusCribrum* p,
                    chorda  caput)
{
    i32 k;

    per (k = ZEPHYRUM; k < xar_numerus(p->capita_fracta); k++)
    {
        si (chorda_aequalis(*(chorda*)xar_obtinere(p->capita_fracta,
                k), caput))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior vacuum
_praeterire (
           MundusCribrum* p,
                  chorda  via,
      constans character* nota,
                  chorda  caput,
                  chorda* causa_plena)
{
    ChordaAedificator* a = chorda_aedificator_creare(p->piscina,
        CXXVIII);
               chorda linea;

    chorda_aedificator_appendere_chorda(a, via);
    chorda_aedificator_appendere_literis(a, ": ");
    chorda_aedificator_appendere_literis(a, nota);
    linea = chorda_aedificator_finire(a);
    (vacuum)_viam_addere(p->index, linea);
    si (   causa_plena != NIHIL && caput.mensura > ZEPHYRUM
        && !_caput_fractum(p, caput))
    {
        chorda* novum_caput  = (chorda*)xar_addere(p->capita_fracta);
        chorda* nova_causa   = (chorda*)xar_addere(p->causae_fractae);

        si (novum_caput != NIHIL && nova_causa != NIHIL)
        {
            *novum_caput = chorda_transcribere(caput, p->piscina);
            *nova_causa  = chorda_transcribere(*causa_plena,
                p->piscina);
        }
    }
}

/* par (via, caput) obiecti onerabilis, sine duplicatis */
interior b32
_par_addere (
    MundusCribrum* p,
           chorda  via,
           chorda  caput)
{
       i32  k;
    chorda* nova_via;
    chorda* novum_caput;

    per (k = ZEPHYRUM; k < xar_numerus(p->viae_parium); k++)
    {
        si (   chorda_aequalis(*(chorda*)xar_obtinere(p->viae_parium,
                   k), via)
            && chorda_aequalis(*(chorda*)xar_obtinere(
                   p->capita_parium, k), caput))
        {
            redde VERUM;
        }
    }
    nova_via     = (chorda*)xar_addere(p->viae_parium);
    novum_caput  = (chorda*)xar_addere(p->capita_parium);
    si (nova_via == NIHIL || novum_caput == NIHIL)
    {
        redde FALSUM;
    }
    *nova_via = chorda_transcribere(via, p->piscina);
    si (caput.mensura > ZEPHYRUM)
    {
        *novum_caput = chorda_transcribere(caput, p->piscina);
    }
    alioquin
    {
        novum_caput->datum    = NIHIL;
        novum_caput->mensura  = ZEPHYRUM;
    }
    redde VERUM;
}

b32
bibliothecae_variantem_ponere (
          Bibliothecae* b,
    constans character* varians)
{
    si (b == NIHIL || varians == NIHIL)
    {
        redde FALSUM;
    }
    si (strcmp(varians, "posix") == ZEPHYRUM)
    {
        b->varians = "posix";
        redde VERUM;
    }
    si (strcmp(varians, "windows") == ZEPHYRUM)
    {
        b->varians = "windows";
        redde VERUM;
    }
    redde FALSUM;
}

/* scopus radici relativus; prima (NIHIL licet) = via fructus prima;
 * cribrum NIHIL = modus clamosus. In modo mundi causa_out
 * non-NIHIL esse debet (causae plenae per eam transeunt). */
interior Xar*
_resolvere (
            Bibliothecae* b,
      constans character* scopus,
      constans character* prima,
                 Piscina* piscina,
                  chorda* causa_out,
           MundusCribrum* cribrum)
{
    AedilisFructus* onus;
               Xar* viae;
               i32  k;

    onus = aedilis_derivare(piscina, b->configuratio, scopus,
        b->varians, aedilis_silva_extrahere, b->extractor, causa_out);
    si (onus == NIHIL)
    {
        redde NIHIL;
    }

    /* I. capita quorum implementatio sola .m est: in onere (posix)
     * caput sine implementatione conventionis, et x_macos.m in
     * arbore (_viam_macos_solam - idem in omni hospite) */
    per (k = ZEPHYRUM; k < xar_numerus(onus->capita); k++)
    {
           AedilisCaput* caput = (AedilisCaput*)xar_obtinere(
               onus->capita, k);
        AedilisObiectum solum;

        memset(&solum, ZEPHYRUM, magnitudo(solum));
        si (   !_fons_conventionis(onus, caput->via)
            && _viam_macos_solam(b, caput->via, piscina, &solum.via))
        {
            solum.caput = caput->via;
            _recusare_macos(piscina, causa_out, &solum);
            si (cribrum == NIHIL)
            {
                redde NIHIL;
            }
            _praeterire(cribrum, solum.via,
                "implementatio macOS (Objective-C)", solum.caput,
                causa_out);
        }
    }

    /* II. capita citata nusquam inventa */
    si (xar_numerus(onus->inresolutae) > ZEPHYRUM)
    {
        ChordaAedificator* a = chorda_aedificator_creare(piscina,
            LXIV);

        chorda_aedificator_appendere_literis(a, "caput non inventum: ");
        chorda_aedificator_appendere_chorda(a,
            *(chorda*)xar_obtinere(onus->inresolutae, ZEPHYRUM));
        si (causa_out != NIHIL)
        {
            *causa_out = chorda_aedificator_finire(a);
        }
        redde NIHIL;
    }

    /* III. fontes vendoris (modus mundi: omnes praeteriti) */
    per (k = ZEPHYRUM;
         cribrum != NIHIL && k < xar_numerus(onus->vendores); k++)
    {
        chorda vacua;

        vacua.datum    = NIHIL;
        vacua.mensura  = ZEPHYRUM;
        _praeterire(cribrum,
            ((AedilisVendor*)xar_obtinere(onus->vendores, k))->fons,
            "fons vendoris", vacua, NIHIL);
    }
    si (   cribrum == NIHIL
        && xar_numerus(onus->vendores) > ZEPHYRUM)
    {
        AedilisVendor* v = (AedilisVendor*)xar_obtinere(onus->vendores,
            ZEPHYRUM);
        ChordaAedificator* a = chorda_aedificator_creare(piscina,
            LXIV);

        chorda_aedificator_appendere_literis(a,
            "fons vendoris non interpretatur: ");
        chorda_aedificator_appendere_chorda(a, v->fons);
        si (causa_out != NIHIL)
        {
            *causa_out = chorda_aedificator_finire(a);
        }
        redde NIHIL;
    }

    /* IV. obiecta oneris: absens, .m, magnitudo */
    viae = xar_creare(piscina, (i32)magnitudo(chorda));
    si (viae == NIHIL)
    {
        redde NIHIL;
    }
    si (   prima != NIHIL
        && !_viam_addere(viae, chorda_ex_literis(prima, piscina)))
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < xar_numerus(onus->obiecta); k++)
    {
           AedilisObiectum* o = (AedilisObiectum*)xar_obtinere(
               onus->obiecta, k);
                 character  plena[VIA_MAXIMA];
            memoriae_index  mensura;
         ChordaAedificator* a;

        si (o->absens)
        {
            a = chorda_aedificator_creare(piscina, LXIV);
            chorda_aedificator_appendere_literis(a,
                "obiectum absens (generatum nondum?): ");
            chorda_aedificator_appendere_chorda(a, o->via);
            chorda_aedificator_appendere_literis(a, ", inclusum per ");
            _caput_appendere(a, o->caput);
            si (causa_out != NIHIL)
            {
                *causa_out = chorda_aedificator_finire(a);
            }
            si (cribrum == NIHIL)
            {
                redde NIHIL;
            }
            _praeterire(cribrum, o->via, "obiectum absens",
                o->caput, causa_out);
            perge;
        }
        si (_est_m(o->via))
        {
            _recusare_macos(piscina, causa_out, o);
            si (cribrum == NIHIL)
            {
                redde NIHIL;
            }
            _praeterire(cribrum, o->via,
                "implementatio macOS (Objective-C)", o->caput,
                causa_out);
            perge;
        }
        si (strlen(b->radix) + o->via.mensura + II >= magnitudo(plena))
        {
            _causam_ponere(piscina, causa_out,
                "bibliothecae: via nimis longa");
            redde NIHIL;
        }
        sprintf(plena, "%s/%.*s", b->radix, (int)o->via.mensura,
            (constans character*)o->via.datum);
        mensura = filum_mensura(plena);
        si (mensura > (memoriae_index)BIBLIOTHECAE_MENSURA_MAXIMA)
        {
            character numerus[XXXII];

            sprintf(numerus, "%lu", (unsigned long)mensura);
            a = chorda_aedificator_creare(piscina, CXXVIII);
            chorda_aedificator_appendere_chorda(a, o->via);
            chorda_aedificator_appendere_literis(a, " nimis magna (");
            chorda_aedificator_appendere_literis(a, numerus);
            chorda_aedificator_appendere_literis(a,
                " octeti > 4194304), inclusa per ");
            _caput_appendere(a, o->caput);
            si (causa_out != NIHIL)
            {
                *causa_out = chorda_aedificator_finire(a);
            }
            si (cribrum == NIHIL)
            {
                redde NIHIL;
            }
            {
                character nota[LXIV];

                sprintf(nota, "nimis magna (%s octeti > 4194304)",
                    numerus);
                _praeterire(cribrum, o->via, nota, o->caput,
                    causa_out);
            }
            perge;
        }
        si (!_viam_addere(viae, o->via))
        {
            redde NIHIL;
        }
        si (   cribrum != NIHIL
            && !_par_addere(cribrum, o->via, o->caput))
        {
            redde NIHIL;
        }
    }
    redde viae;
}

interior Xar*
_ex_textu_cum (
       Bibliothecae* b,
             chorda  textus,
            Piscina* piscina,
             chorda* causa_out,
      MundusCribrum* cribrum)
{
    character  directorium[VIA_MAXIMA];
    character  relativa[VIA_MAXIMA];
    character  plena[VIA_MAXIMA];
          Xar* viae;

    si (b == NIHIL || piscina == NIHIL)
    {
        redde NIHIL;
    }
    si (strlen(b->radix) + C >= magnitudo(plena))
    {
        _causam_ponere(piscina, causa_out,
            "bibliothecae: radix nimis longa");
        redde NIHIL;
    }
    sprintf(directorium, "%s/%s", b->radix, DIRECTORIUM_SCOPI);
    si (!filum_directorium_creare_si_necesse(directorium))
    {
        _causam_ponere(piscina, causa_out,
            "bibliothecae: directorium scoporum creari nequit");
        redde NIHIL;
    }
    sprintf(relativa, "%s/scopus_%ld_%lu.c", DIRECTORIUM_SCOPI,
        (long)getpid(), (unsigned long)numerator_scopi);
    numerator_scopi++;
    sprintf(plena, "%s/%s", b->radix, relativa);
    si (!filum_scribere(plena, textus))
    {
        _causam_ponere(piscina, causa_out,
            "bibliothecae: scopus scribi nequit");
        redde NIHIL;
    }
    viae = _resolvere(b, relativa, NIHIL, piscina, causa_out,
        cribrum);
    (vacuum)filum_delere(plena);
    redde viae;
}

Xar*
bibliothecae_ex_textu (
     Bibliothecae* b,
           chorda  textus,
          Piscina* piscina,
           chorda* causa_out)
{
    redde _ex_textu_cum(b, textus, piscina, causa_out, NIHIL);
}

Xar*
bibliothecae_ex_via (
          Bibliothecae* b,
    constans character* via,
               Piscina* piscina,
                chorda* causa_out)
{
    si (b == NIHIL || via == NIHIL || piscina == NIHIL)
    {
        redde NIHIL;
    }
    redde _resolvere(b, via, via, piscina, causa_out, NIHIL);
}


/* ==================================================
 * mundus totus: clausura posix omnium capitum include/
 * ================================================== */

interior s32
_chordas_comparare (
    constans vacuum* a,
    constans vacuum* b)
{
    redde (s32)chorda_comparare(*(constans chorda*)a,
        *(constans chorda*)b);
}

/* "include/<caput>: <causa>" in omissa */
interior vacuum
_omissum_addere (
          Xar* omissa,
      Piscina* piscina,
       chorda  caput,
       chorda  causa)
{
    ChordaAedificator* a = chorda_aedificator_creare(piscina, CXXVIII);
               chorda* novum;

    chorda_aedificator_appendere_literis(a, "include/");
    chorda_aedificator_appendere_chorda(a, caput);
    chorda_aedificator_appendere_literis(a, ": ");
    chorda_aedificator_appendere_chorda(a, causa);
    novum = (chorda*)xar_addere(omissa);
    si (novum != NIHIL)
    {
        *novum = chorda_aedificator_finire(a);
    }
}

Xar*
bibliothecae_mundum_totum (
     Bibliothecae*  b,
          Piscina*  piscina,
              Xar** omissa_out,
              Xar** praeterita_out,
           chorda*  causa_out)
{
                 character  directorium[VIA_MAXIMA];
       DirectoriumIterator* iter;
      DirectoriumIntroitus* e;
                       Xar* viae;
                       Xar* omissa;
                       Xar* capita;
                       Xar* praeterita;
             MundusCribrum  cribrum;
                       i32  k;

    si (b == NIHIL || piscina == NIHIL)
    {
        redde NIHIL;
    }
    si (strlen(b->radix) + XVI >= magnitudo(directorium))
    {
        _causam_ponere(piscina, causa_out,
            "bibliothecae: radix nimis longa");
        redde NIHIL;
    }
    viae        = xar_creare(piscina, (i32)magnitudo(chorda));
    omissa      = xar_creare(piscina, (i32)magnitudo(chorda));
    capita      = xar_creare(piscina, (i32)magnitudo(chorda));
    praeterita  = xar_creare(piscina, (i32)magnitudo(chorda));
    si (   viae       == NIHIL || omissa == NIHIL || capita == NIHIL
        || praeterita == NIHIL)
    {
        redde NIHIL;
    }
    cribrum.index    = praeterita;
    cribrum.piscina  = piscina;
    cribrum.capita_fracta   = xar_creare(piscina,
        (i32)magnitudo(chorda));
    cribrum.causae_fractae  = xar_creare(piscina,
        (i32)magnitudo(chorda));
    cribrum.viae_parium     = xar_creare(piscina,
        (i32)magnitudo(chorda));
    cribrum.capita_parium   = xar_creare(piscina,
        (i32)magnitudo(chorda));
    si (   cribrum.capita_fracta  == NIHIL
        || cribrum.causae_fractae == NIHIL
        || cribrum.viae_parium    == NIHIL
        || cribrum.capita_parium  == NIHIL)
    {
        redde NIHIL;
    }

    /* capita include/ *.h (ordine alphabetico: omissa quoque
     * determinata) */
    sprintf(directorium, "%s/include", b->radix);
    iter = directorium_iterator_aperire(directorium, piscina);
    si (iter == NIHIL)
    {
        _causam_ponere(piscina, causa_out,
            "bibliothecae: include/ legi nequit");
        redde NIHIL;
    }
    dum ((e = directorium_iterator_proximum(iter)) != NIHIL)
    {
        chorda* novum;

        si (   e->genus != INTROITUS_FILUM || e->titulus.mensura < III
            || e->titulus.datum[e->titulus.mensura - II] != (i8)'.'
            || e->titulus.datum[e->titulus.mensura - I] != (i8)'h')
        {
            perge;
        }
        novum = (chorda*)xar_addere(capita);
        si (novum == NIHIL)
        {
            directorium_iterator_claudere(iter);
            redde NIHIL;
        }
        *novum = chorda_transcribere(e->titulus, piscina);
    }
    directorium_iterator_claudere(iter);
    si (xar_numerus(capita) > I)
    {
        xar_ordinare(capita, _chordas_comparare);
    }

    /* derivatio per caput in piscina temporaria: arbores aedilis
     * cum ea pereunt, viae solae in piscinam vocantis transcribuntur
     * (extractor tamen parsuras per viam in b->piscina servat) */
    per (k = ZEPHYRUM; k < xar_numerus(capita); k++)
    {
             chorda  caput = *(chorda*)xar_obtinere(capita, k);
            Piscina* temporaria;
  ChordaAedificator* textus;
             chorda  causa;
                Xar* clausura;

        temporaria = piscina_generare_dynamicum("mundus_totus",
            65536);
        si (temporaria == NIHIL)
        {
            redde NIHIL;
        }
        textus = chorda_aedificator_creare(temporaria, LXIV);
        chorda_aedificator_appendere_literis(textus, "#include \"");
        chorda_aedificator_appendere_chorda(textus, caput);
        chorda_aedificator_appendere_literis(textus, "\"\n");
        causa.datum    = NIHIL;
        causa.mensura  = ZEPHYRUM;
        clausura = _ex_textu_cum(b, chorda_aedificator_finire(textus),
            temporaria, &causa, &cribrum);
        si (clausura == NIHIL)
        {
            /* caput nusquam inventum citat: clausura tota tollitur */
            _omissum_addere(omissa, piscina, caput, causa);
        }
        piscina_destruere(temporaria);
    }

    /* capita fracta omissa nominantur ("<caput>: causa plena") */
    per (k = ZEPHYRUM; k < xar_numerus(cribrum.capita_fracta); k++)
    {
        ChordaAedificator* a = chorda_aedificator_creare(piscina,
            CXXVIII);
                   chorda* novum;

        chorda_aedificator_appendere_chorda(a,
            *(chorda*)xar_obtinere(cribrum.capita_fracta, k));
        chorda_aedificator_appendere_literis(a, ": ");
        chorda_aedificator_appendere_chorda(a,
            *(chorda*)xar_obtinere(cribrum.causae_fractae, k));
        novum = (chorda*)xar_addere(omissa);
        si (novum == NIHIL)
        {
            redde NIHIL;
        }
        *novum = chorda_aedificator_finire(a);
    }
    si (xar_numerus(omissa) > I)
    {
        xar_ordinare(omissa, _chordas_comparare);
    }

    /* cribrum: fons capitis fracti nusquam intrat */
    per (k = ZEPHYRUM; k < xar_numerus(cribrum.viae_parium); k++)
    {
        chorda caput_paris = *(chorda*)xar_obtinere(
            cribrum.capita_parium, k);

        si (   caput_paris.mensura > ZEPHYRUM
            && _caput_fractum(&cribrum, caput_paris))
        {
            perge;
        }
        si (!_viam_addere(viae, *(chorda*)xar_obtinere(
                cribrum.viae_parium, k)))
        {
            redde NIHIL;
        }
    }
    si (xar_numerus(viae) > I)
    {
        xar_ordinare(viae, _chordas_comparare);
    }
    si (omissa_out != NIHIL)
    {
        *omissa_out = omissa;
    }
    si (xar_numerus(praeterita) > I)
    {
        xar_ordinare(praeterita, _chordas_comparare);
    }
    si (praeterita_out != NIHIL)
    {
        *praeterita_out = praeterita;
    }
    redde viae;
}


/* ==================================================
 * sedes functionis ex indice symbolorum
 * ================================================== */

interior b32
_incipit (
                chorda  s,
    constans character* praefixum)
{
    memoriae_index m = strlen(praefixum);

    redde s.mensura >= m && memcmp(s.datum, praefixum, m) == ZEPHYRUM;
}

interior b32
_terminatur (
                chorda  s,
    constans character* suffixum)
{
    memoriae_index m = strlen(suffixum);

    redde s.mensura >= m
        && memcmp(s.datum + s.mensura - m, suffixum, m) == ZEPHYRUM;
}

/* linea indicis: "<functio>\tsedes\tfunctio\t<via>\t..." -> via
 * capitis (include/x.h) aut corporis (lib/x.c) colligitur */
interior vacuum
_lineam_iudicare (
              i8* linea,
             s32  mensura,
     constans i8* praefixum,
             s32  mensura_praefixi,
         Piscina* piscina,
             Xar* capita,
             Xar* corpora)
{
    chorda via;
       s32 finis;

    si (   mensura <= mensura_praefixi
        || memcmp(linea, praefixum, (memoriae_index)mensura_praefixi)
            != ZEPHYRUM)
    {
        redde;
    }
    finis = mensura_praefixi;
    dum (finis < mensura && linea[finis] != (i8)'\t')
    {
        finis++;
    }
    via = chorda_ex_buffer(linea + mensura_praefixi,
        (i32)(finis - mensura_praefixi));
    si (_incipit(via, "include/") && _terminatur(via, ".h"))
    {
        (vacuum)_viam_addere(capita, chorda_transcribere(via, piscina));
    }
    alioquin si (_incipit(via, "lib/") && _terminatur(via, ".c"))
    {
        (vacuum)_viam_addere(corpora, chorda_transcribere(via,
            piscina));
    }
}

interior vacuum
_candidatos_nominare (
    ChordaAedificator* a,
                  Xar* viae)
{
    i32 k;

    per (k = ZEPHYRUM; k < xar_numerus(viae); k++)
    {
        chorda_aedificator_appendere_literis(a, k == ZEPHYRUM ? " "
            : ", ");
        chorda_aedificator_appendere_chorda(a,
            *(chorda*)xar_obtinere(viae, k));
    }
}

BibliothecaeSedes
bibliothecae_sedem_quaerere (
    constans character* via_indicis,
    constans character* functio,
               Piscina* piscina,
                chorda* via_out,
                chorda* causa_out)
{
     FilumOctetorumLector* lector;
                       i8* capsa;
                       i8* praefixum;
                      s32  mensura_praefixi;
                      s32  retenti = ZEPHYRUM;
                      Xar* capita;
                      Xar* corpora;
                      Xar* electi;

    si (via_indicis == NIHIL || functio == NIHIL || piscina == NIHIL)
    {
        redde BIBLIOTHECAE_SEDES_IGNOTA;
    }
    capita   = xar_creare(piscina, (i32)magnitudo(chorda));
    corpora  = xar_creare(piscina, (i32)magnitudo(chorda));
    capsa   = (i8*)piscina_allocare(piscina,
        (memoriae_index)(II * CAPSA_INDICIS));
    /* "<functio>\tsedes\tfunctio\t" = functio + XV octeti */
    praefixum = (i8*)piscina_allocare(piscina,
        (memoriae_index)strlen(functio) + XVI);
    si (   capita    == NIHIL || corpora == NIHIL || capsa == NIHIL
        || praefixum == NIHIL)
    {
        redde BIBLIOTHECAE_SEDES_IGNOTA;
    }
    sprintf((character*)praefixum, "%s\tsedes\tfunctio\t", functio);
    mensura_praefixi  = (s32)strlen((character*)praefixum);
    lector            = filum_octeti_aperire(via_indicis, piscina);
    si (lector == NIHIL)
    {
        _causam_ponere(piscina, causa_out,
            "index symbolorum absens (./silva/nexus.sh -renovare)");
        redde BIBLIOTHECAE_SEDES_IGNOTA;
    }
    /* per partes: capsa = [retenti (linea fracta)][lecti] */
    per (;;)
    {
        s32 lecti;
        s32 initium = ZEPHYRUM;
        s32 k;

        lecti = filum_octeti_legere(lector, capsa + retenti,
            (i32)CAPSA_INDICIS);
        si (lecti < ZEPHYRUM)
        {
            frange;
        }
        si (lecti == ZEPHYRUM)
        {
            si (retenti > ZEPHYRUM)
            {
                _lineam_iudicare(capsa, retenti, praefixum,
                    mensura_praefixi, piscina, capita, corpora);
            }
            frange;
        }
        lecti += retenti;
        per (k = ZEPHYRUM; k < lecti; k++)
        {
            si (capsa[k] == (i8)'\n')
            {
                _lineam_iudicare(capsa + initium, k - initium,
                    praefixum, mensura_praefixi, piscina, capita,
                    corpora);
                initium = k + I;
            }
        }
        retenti = lecti - initium;
        si (retenti >= (s32)CAPSA_INDICIS)
        {
            retenti = ZEPHYRUM;   /* linea immanis: omittitur */
        }
        alioquin si (retenti > ZEPHYRUM)
        {
            memmove(capsa, capsa + initium, (memoriae_index)retenti);
        }
    }
    filum_octeti_claudere(lector);

    /* caput unum vincit (corpora variantium sub eo licent); sine
     * capite corpus unum */
    electi = xar_numerus(capita) > ZEPHYRUM ? capita : corpora;
    si (xar_numerus(electi) == ZEPHYRUM)
    {
        _causam_ponere(piscina, causa_out,
            "functio in indice non inventa");
        redde BIBLIOTHECAE_SEDES_IGNOTA;
    }
    si (xar_numerus(electi) > I)
    {
        ChordaAedificator* a = chorda_aedificator_creare(piscina,
            CXXVIII);

        chorda_aedificator_appendere_literis(a, "functio ambigua:");
        _candidatos_nominare(a, electi);
        si (causa_out != NIHIL)
        {
            *causa_out = chorda_aedificator_finire(a);
        }
        redde BIBLIOTHECAE_SEDES_AMBIGUA;
    }
    si (via_out != NIHIL)
    {
        *via_out = *(chorda*)xar_obtinere(electi, ZEPHYRUM);
    }
    redde BIBLIOTHECAE_SEDES_INVENTA;
}
