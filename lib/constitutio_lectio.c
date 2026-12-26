/* constitutio_lectio.c - plagulae modulorum et additamentorum; caput
 * include/constitutio_lectio.h
 */

#include "constitutio_lectio.h"
#include "canon.h"
#include "constitutio_canon.h"
#include "internamentum.h"
#include "stml.h"

#include <stdio.h>
#include <string.h>

/* cursus unius oneris */
nomen structura {
            Constitutio* tabula;
                Piscina* piscina;
    InternamentumChorda* intern;
                  Canon* canon;
                    Xar* vitia;       /* chorda */
} Onus;

nomen structura {
    constans character* via;
             StmlNodus* radix;        /* NIHIL: omittitur */
    constans character* titulus;
                   b32  est_additamentum;
                   b32  vitiatum;
} Lecta;

interior vacuum
_vitium_addere (
                   Onus* onus,
     constans character* via,
                    s32  linea,
                 chorda  causa)
{
    character* textus;
          i32  mensura;

    mensura = (i32)strlen(via) + XVI;
    textus = (character*)piscina_allocare(onus->piscina,
        (memoriae_index)(mensura + causa.mensura + I));
    sprintf(textus, "%s:%d: %.*s", via, (integer)linea,
        (integer)causa.mensura, (constans character*)causa.datum);
    *(chorda*)xar_addere(onus->vitia) = chorda_ex_literis(textus,
        onus->piscina);
}

interior chorda
_attributum (
             StmlNodus* n,
    constans character* titulus)
{
    chorda* v;
    chorda  vacua;

    v              = stml_attributum_capere(n, titulus);
    vacua.datum    = NIHIL;
    vacua.mensura  = ZEPHYRUM;
    redde v ? *v : vacua;
}

/* NIHIL si abest */
interior constans character*
_literae (
                  Onus* onus,
             StmlNodus* n,
    constans character* titulus)
{
    chorda* v;

    v = stml_attributum_capere(n, titulus);
    redde v ? chorda_ut_cstr(*v, onus->piscina) : NIHIL;
}

interior i32
_versio (
    StmlNodus* n)
{
    i32 v;

    redde chorda_ut_i32(_attributum(n, "versio"), &v) ? v : I;
}

interior b32
_verum (
             StmlNodus* n,
    constans character* titulus)
{
    redde chorda_aequalis_literis(_attributum(n, titulus), "verum");
}

/* textum legere et canone iudicare; radix NIHIL si malus */
interior vacuum
_plagulam_legere (
                           Onus* onus,
    constans ConstitutioPlagula* plagula,
                          Lecta* lecta)
{
    StmlResultus  r;
     CanonVitium* v;
             Xar* cv;
       character  nuntius[DXII];
             i32  i;

    memset(lecta, ZEPHYRUM, magnitudo(Lecta));
    lecta->via = plagula->via;
    r = stml_legere(plagula->textus, onus->piscina, onus->intern);
    si (!r.successus || !r.elementum_radix)
    {
        _vitium_addere(onus, plagula->via, (s32)r.linea_erroris,
            r.error);
        redde;
    }
    /* canon radicem unam solam nominare potest, nobis duae sunt */
    si (   !chorda_aequalis_literis(*r.elementum_radix->titulus,
        "modulus")
        && !chorda_aequalis_literis(*r.elementum_radix->titulus,
            "additamentum"))
    {
        _vitium_addere(onus, plagula->via,
            (s32)r.elementum_radix->linea, chorda_ex_literis(
            "radix nec modulus nec additamentum est", onus->piscina));
        redde;
    }
    cv = canon_iudicare(onus->canon, r.radix, onus->piscina);
    per (i = ZEPHYRUM; i < xar_numerus(cv); i++)
    {
        v = (CanonVitium*)xar_obtinere(cv, i);
        sprintf(nuntius, "<%.64s> %.128s %.128s", v->elementum
            ? chorda_ut_cstr(*v->elementum, onus->piscina) : "",
            canon_nuntius(v->genus), v->detail
            ? chorda_ut_cstr(*v->detail, onus->piscina) : "");
        _vitium_addere(onus, plagula->via,
            v->nodus ? (s32)v->nodus->linea : ZEPHYRUM,
            chorda_ex_literis(nuntius, onus->piscina));
    }
    si (xar_numerus(cv) > ZEPHYRUM)
    {
        redde;
    }
    lecta->radix    = r.elementum_radix;
    lecta->titulus  = _literae(onus, lecta->radix, "titulus");
    lecta->est_additamentum  = chorda_aequalis_literis(
        *lecta->radix->titulus, "additamentum");
}

/* vitium narrare; additamentum institutum vitiare */
interior vacuum
_vitiare (
                         Onus* onus,
                        Lecta* lecta,
                    StmlNodus* n,
    constans ConstitutioCausa* causa)
{
    ConstitutioCausa cum_linea;

    _vitium_addere(onus, lecta->via, (s32)n->linea,
        chorda_ex_literis(causa->textus, onus->piscina));
    si (lecta->est_additamentum && !lecta->vitiatum)
    {
        sprintf(cum_linea.textus, "%.60s:%d: %.180s", lecta->via,
            (integer)n->linea, causa->textus);
        constitutio_additamentum_vitiare(onus->tabula, lecta->titulus,
            &cum_linea);
    }
    lecta->vitiatum = VERUM;
}

interior ConstitutioDeclaratio
_declaratio (
         Onus* onus,
    StmlNodus* n)
{
    ConstitutioDeclaratio d;

    d.titulus       = _literae(onus, n, "titulus");
    d.genus         = constitutio_genus_ex_titulo(_attributum(n,
        "genus"));
    d.praestitutum  = _literae(onus, n, "praestitutum");
    d.minimum       = _literae(onus, n, "minimum");
    d.maximum       = _literae(onus, n, "maximum");
    d.gradus        = _literae(onus, n, "gradus");
    d.optiones      = _literae(onus, n, "optiones");
    d.descriptio    = _literae(onus, n, "descriptio");
    d.veteres       = _literae(onus, n, "veteres");
    d.versio        = _versio(n);
    d.progreditur   = _verum(n, "progreditur");
    redde d;
}

interior ConstitutioDeclaratio*
_declarationes (
         Onus* onus,
    StmlNodus* parens,
          i32* numerus)
{
    ConstitutioDeclaratio* d;
                      Xar* l;
                      i32  i;

    l = stml_invenire_omnes_liberos(parens, "declaratio",
        onus->piscina);
    *numerus = xar_numerus(l);
    d = (ConstitutioDeclaratio*)piscina_allocare(onus->piscina,
        (memoriae_index)(*numerus + I)
        * magnitudo(ConstitutioDeclaratio));
    per (i = ZEPHYRUM; i < *numerus; i++)
    {
        d[i] = _declaratio(onus, *(StmlNodus**)xar_obtinere(l, i));
    }
    redde d;
}

interior b32
_instituere (
                Onus* onus,
               Lecta* lecta,
    ConstitutioCausa* causa)
{
    ConstitutioAdditamentum  a;
      ConstitutioPostulatum* p;
                  StmlNodus* n;
                        Xar* l;
                        i32  i;

    si (!lecta->est_additamentum)
    {
        redde constitutio_modulum_instituere(onus->tabula,
            lecta->titulus, _versio(lecta->radix), causa);
    }
    l = stml_invenire_omnes_liberos(lecta->radix, "postulatum",
        onus->piscina);
    p = (ConstitutioPostulatum*)piscina_allocare(onus->piscina,
        (memoriae_index)(xar_numerus(l) + I)
        * magnitudo(ConstitutioPostulatum));
    per (i = ZEPHYRUM; i < xar_numerus(l); i++)
    {
        n             = *(StmlNodus**)xar_obtinere(l, i);
        p[i].titulus  = _literae(onus, n, "titulus");
        p[i].versio   = _versio(n);
    }
    a.titulus       = lecta->titulus;
    a.versio        = _versio(lecta->radix);
    a.descriptio    = _literae(onus, lecta->radix, "descriptio");
    a.postulata     = p;
    a.postulatorum  = xar_numerus(l);
    redde constitutio_additamentum_instituere(onus->tabula, &a, causa);
}

interior vacuum
_declarare (
     Onus* onus,
    Lecta* lecta)
{
    ConstitutioGenusRecordi  g;
      ConstitutioDeclaratio* d;
           ConstitutioCausa  causa;
                  StmlNodus* n;
                        Xar* l;
                        i32  numerus;
                        i32  i;

    d = _declarationes(onus, lecta->radix, &numerus);
    si (!constitutio_valores_declarare(onus->tabula, lecta->titulus, d,
            numerus, &causa))
    {
        _vitiare(onus, lecta, lecta->radix, &causa);
    }
    l = stml_invenire_omnes_liberos(lecta->radix, "genus",
        onus->piscina);
    per (i = ZEPHYRUM; i < xar_numerus(l); i++)
    {
        n              = *(StmlNodus**)xar_obtinere(l, i);
        g.titulus      = _literae(onus, n, "titulus");
        g.descriptio   = _literae(onus, n, "descriptio");
        g.veteres      = _literae(onus, n, "veteres");
        g.progreditur  = _verum(n, "progreditur");
        g.campi        = _declarationes(onus, n, &g.camporum);
        si (!constitutio_genus_declarare(onus->tabula, lecta->titulus,
                &g, &causa))
        {
            _vitiare(onus, lecta, n, &causa);
        }
    }
}

/* dicta "pone" intra "recordum" aut "muta" */
interior vacuum
_campos_ponere (
                  Onus* onus,
                 Lecta* lecta,
                   i32  stratum,
             StmlNodus* recordum,
    constans character* genus,
                chorda  id)
{
    ConstitutioCausa  causa;
           StmlNodus* n;
                 Xar* l;
                 i32  i;

    l = stml_invenire_omnes_liberos(recordum, "pone", onus->piscina);
    per (i = ZEPHYRUM; i < xar_numerus(l) && !lecta->vitiatum; i++)
    {
        n = *(StmlNodus**)xar_obtinere(l, i);
        si (!constitutio_strato_campum_ponere(onus->tabula, stratum,
                genus, id, _literae(onus, n, "titulus"),
                constitutio_valor_crudus(_attributum(n, "valor")),
                &causa))
        {
            _vitiare(onus, lecta, n, &causa);
        }
    }
}

interior vacuum
_dicta_ponere (
     Onus* onus,
    Lecta* lecta)
{
      ConstitutioCausa  causa;
             StmlNodus* n;
    constans character* genus;
                chorda  id;
                   i32  stratum;
                   i32  i;
                   b32  sanum;

    stratum = constitutio_stratum_additamenti(onus->tabula,
        lecta->titulus, NIHIL);
    per (i = ZEPHYRUM; i < stml_numerus_liberorum(lecta->radix)
        && !lecta->vitiatum; i++)
    {
        n = stml_liberum_ad_indicem(lecta->radix, i);
        si (!n || n->genus != STML_NODUS_ELEMENTUM)
        {
            perge;
        }
        genus  = _literae(onus, n, "genus");
        id     = _attributum(n, "id");
        sanum  = VERUM;
        si (chorda_aequalis_literis(*n->titulus, "pone"))
        {
            sanum = constitutio_strato_valorem_ponere(onus->tabula,
                stratum, _literae(onus, n, "titulus"),
                constitutio_valor_crudus(_attributum(n, "valor")),
                &causa);
        }
        alioquin si (chorda_aequalis_literis(*n->titulus, "recordum"))
        {
            sanum = constitutio_strato_recordum_addere(onus->tabula,
                stratum, genus, id, &causa) != ZEPHYRUM;
            si (sanum)
            {
                _campos_ponere(onus, lecta, stratum, n, genus, id);
            }
        }
        alioquin si (chorda_aequalis_literis(*n->titulus, "muta"))
        {
            _campos_ponere(onus, lecta, stratum, n, genus, id);
        }
        alioquin si (chorda_aequalis_literis(*n->titulus, "remove"))
        {
            sanum = constitutio_strato_recordum_removere(onus->tabula,
                stratum, genus, id, &causa);
        }
        si (!sanum)
        {
            _vitiare(onus, lecta, n, &causa);
        }
    }
}

b32
constitutio_plagulas_instituere (
                    Constitutio*  tabula,
    constans ConstitutioPlagula*  plagulae,
                            i32   numerus,
                        Piscina*  piscina,
                            Xar** vitia,
                            Xar** instituta)
{
    ConstitutioInstitutum* institutum;
         ConstitutioCausa  causa;
                    Lecta* lectae;
                     Onus  onus;
                   chorda  causa_canonis;
                      i32  i;

    onus.tabula   = tabula;
    onus.piscina  = piscina;
    onus.intern   = internamentum_creare(piscina);
    onus.vitia    = xar_creare(piscina, (i32)magnitudo(chorda));
    onus.canon    = canon_legere(constitutio_canon_textus(piscina),
        piscina, onus.intern, &causa_canonis);
    si (vitia)
    {
        *vitia = onus.vitia;
    }
    si (instituta)
    {
        *instituta = xar_creare(piscina,
            (i32)magnitudo(ConstitutioInstitutum));
    }
    si (!onus.canon)
    {
        _vitium_addere(&onus, "constitutio.canon", ZEPHYRUM,
            causa_canonis);
        redde FALSUM;
    }
    lectae = (Lecta*)piscina_allocare(piscina,
        (memoriae_index)(numerus + I) * magnitudo(Lecta));

    constitutio_fasciculum_incipere(tabula);
    per (i = ZEPHYRUM; i < numerus; i++)
    {
        _plagulam_legere(&onus, &plagulae[i], &lectae[i]);
        si (lectae[i].radix && !_instituere(&onus, &lectae[i], &causa))
        {
            /* possessor alius hoc nomen iam tenet: eum ne tetigeris */
            _vitium_addere(&onus, lectae[i].via,
                (s32)lectae[i].radix->linea,
                chorda_ex_literis(causa.textus, piscina));
            lectae[i].radix = NIHIL;
        }
    }
    per (i = ZEPHYRUM; i < numerus; i++)
    {
        si (lectae[i].radix)
        {
            _declarare(&onus, &lectae[i]);
        }
    }
    per (i = ZEPHYRUM; i < numerus; i++)
    {
        si (lectae[i].radix && lectae[i].est_additamentum)
        {
            _dicta_ponere(&onus, &lectae[i]);
        }
    }
    constitutio_fasciculum_finire(tabula);
    per (i = ZEPHYRUM; instituta && i < numerus; i++)
    {
        si (lectae[i].radix)
        {
            institutum = (ConstitutioInstitutum*)xar_addere(*instituta);
            institutum->titulus = chorda_ex_literis(lectae[i].titulus,
                piscina);
            institutum->via               = lectae[i].via;
            institutum->est_additamentum  = lectae[i].est_additamentum;
            institutum->sanum             = !lectae[i].vitiatum;
        }
    }
    redde xar_numerus(onus.vitia) == ZEPHYRUM;
}

b32
constitutio_plagulas_onerare (
                    Constitutio*  tabula,
    constans ConstitutioPlagula*  plagulae,
                            i32   numerus,
                        Piscina*  piscina,
                            Xar** vitia)
{
    redde constitutio_plagulas_instituere(tabula, plagulae, numerus,
        piscina, vitia, NIHIL);
}
