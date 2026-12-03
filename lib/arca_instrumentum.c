/* arca_instrumentum.c - vide arca_instrumentum.h */
#include "arca_instrumentum.h"
#include "internamentum.h"
#include "stml.h"
#include "filum.h"
#include "volumen.h"
#include "arca_anulus.h"
#include "arca_phrasis.h"
#include "arca_situla.h"
#include "arca_volumen.h"

#include <stdio.h>
#include <string.h>

#define INSTRUMENTI_PISCINA  (MXXIV * MXXIV)
#define VIA_INSTRUMENTI      MXXIV
#define VIA_CELATA           "(via celata)"
#define SIGNUM_CELANDI       "/.rhubarb/"

interior chorda
_l (
    constans character* litterae,
               Piscina* p)
{
    redde chorda_ex_literis(litterae, p);
}

interior chorda
_vacua (vacuum)
{
    chorda c;

    c.datum    = NIHIL;
    c.mensura  = ZEPHYRUM;
    redde c;
}


/* ==================================================
 * PROFILUM
 * ================================================== */

/* causa "profilum: <quid>[: <nominatum>]"; semper FALSUM */
interior b32
_recusare (
                chorda* causa,
               Piscina* p,
    constans character* quid,
                chorda  nominatum)
{
    ChordaAedificator* a = chorda_aedificator_creare(p, CXXVIII);

    chorda_aedificator_appendere_literis(a, "profilum: ");
    chorda_aedificator_appendere_literis(a, quid);
    si (nominatum.mensura > ZEPHYRUM)
    {
        chorda_aedificator_appendere_literis(a, ": ");
        chorda_aedificator_appendere_chorda(a, nominatum);
    }
    *causa = chorda_aedificator_finire(a);
    redde FALSUM;
}

interior b32
_titulus_inter (
                chorda   titulus,
    constans character** noti)
{
    i32 k;

    per (k = ZEPHYRUM; noti[k]; k++)
    {
        si (chorda_aequalis_literis(titulus, noti[k]))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* omne attributum nodi inter nota esse debet */
interior b32
_attributa_nota (
     constans StmlNodus*  nodus,
     constans character** noti,
                 chorda*  ignotum)
{
    i32 k;
    i32 n = nodus->attributa ? (i32)xar_numerus(nodus->attributa)
            : ZEPHYRUM;

    per (k = ZEPHYRUM; k < n; k++)
    {
        StmlAttributum* a = (StmlAttributum*)xar_obtinere(
                                nodus->attributa, k);

        si (!a->titulus || !_titulus_inter(*a->titulus, noti))
        {
            *ignotum = a->titulus ? *a->titulus : _vacua();
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* valor attributi; vacua si abest */
interior chorda
_attributum (
    constans StmlNodus* nodus,
    constans character* titulus)
{
    chorda* valor = stml_attributum_capere(nodus, titulus);

    redde valor ? *valor : _vacua();
}

/* via cum "~/" per domum expansa; NIHIL si "~/" sine domo */
interior constans character*
_viam_expandere (
                chorda  valor,
    constans character* domus,
               Piscina* p)
{
    ChordaAedificator* a;

    si (   valor.mensura < II || valor.datum[ZEPHYRUM] != '~'
        || valor.datum[I] != '/')
    {
        redde chorda_ut_cstr(valor, p);
    }
    si (!domus)
    {
        redde NIHIL;
    }
    a = chorda_aedificator_creare(p, CCLVI);
    chorda_aedificator_appendere_literis(a, domus);
    chorda_aedificator_appendere_chorda(a, chorda_sectio(valor, I,
        valor.mensura));
    redde chorda_ut_cstr(chorda_aedificator_finire(a), p);
}

interior b32
_identitas_bona (
    chorda identitas)
{
    i32 k;

    si (identitas.mensura != XXVI)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < identitas.mensura; k++)
    {
        character s = (character)identitas.datum[k];

        si (!((s >= '0' && s <= '9') || (s >= 'A' && s <= 'Z')))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

hic_manens constans character* ATTRIBUTA_ARCAE[] = {
    "horreum", "situla", "arca", "anulus", "opus", NIHIL
};

hic_manens constans character* ATTRIBUTA_VOLUMINIS[] = {
    "via", NIHIL
};

b32
arca_profilum_legere (
    constans character* via,
    constans character* domus,
          ArcaProfilum* profilum,
                chorda* causa,
               Piscina* piscina)
{
          chorda  textus;
    StmlResultus  r;
       StmlNodus* radix;
     FilumStatus  status;
          chorda  valor;
          chorda  ignotum;
             i32  k;
             i32  n;

    memset(profilum, ZEPHYRUM, magnitudo(*profilum));
    *causa = _vacua();
    textus = filum_legere_totum(via, piscina);
    si (textus.mensura == ZEPHYRUM)
    {
        redde _recusare(causa, piscina, "filum legi nequit", _vacua());
    }
    r = stml_legere(textus, piscina, internamentum_creare(piscina));
    si (!r.successus || !r.elementum_radix)
    {
        redde _recusare(causa, piscina, "non STML", _vacua());
    }
    radix = r.elementum_radix;
    si (   !radix->titulus || !chorda_aequalis_literis(*radix->titulus,
        "arca"))
    {
        redde _recusare(causa, piscina, "radix non 'arca'", _vacua());
    }
    si (!_attributa_nota(radix, ATTRIBUTA_ARCAE, &ignotum))
    {
        redde _recusare(causa, piscina, "attributum ignotum", ignotum);
    }
    profilum->horreum  = _attributum(radix, "horreum");
    profilum->situla   = _attributum(radix, "situla");
    profilum->arca     = _attributum(radix, "arca");
    si (profilum->horreum.mensura == ZEPHYRUM)
    {
        redde _recusare(causa, piscina, "attributum deest", _l(
            "horreum", piscina));
    }
    si (profilum->situla.mensura == ZEPHYRUM)
    {
        redde _recusare(causa, piscina, "attributum deest", _l("situla",
            piscina));
    }
    si (   profilum->arca.mensura > ZEPHYRUM && !_identitas_bona(
        profilum->arca))
    {
        redde _recusare(causa, piscina,
            "arca: identitas XXVI signorum (0-9 A-Z) esse debet",
            _vacua());
    }

    valor = _attributum(radix, "opus");
    si (valor.mensura == ZEPHYRUM)
    {
        redde _recusare(causa, piscina, "attributum deest", _l("opus",
            piscina));
    }
    profilum->opus = _viam_expandere(valor, domus, piscina);
    si (!profilum->opus)
    {
        redde _recusare(causa, piscina, "opus: ~ sine domo expandi"
            " nequit", _vacua());
    }
    si (!filum_directorium_existit(profilum->opus))
    {
        redde _recusare(causa, piscina, "opus: directorium non"
            " exsistit", _vacua());
    }

    valor = _attributum(radix, "anulus");
    si (valor.mensura == ZEPHYRUM)
    {
        si (profilum->arca.mensura == ZEPHYRUM)
        {
            redde _recusare(causa, piscina, "nec anulus nec arca datur",
                _vacua());
        }
    }
    alioquin
    {
        profilum->anulus = _viam_expandere(valor, domus, piscina);
        si (!profilum->anulus)
        {
            redde _recusare(causa, piscina, "anulus: ~ sine domo"
                " expandi nequit", _vacua());
        }
        si (filum_status(profilum->anulus, &status))
        {
            si (!status.est_filum)
            {
                redde _recusare(causa, piscina, "anulus: non filum"
                    " regulare", _vacua());
            }
            si ((status.modus & 077) != ZEPHYRUM)
            {
                redde _recusare(causa, piscina, "anulus: filum modi"
                    " 0600 esse debet", _vacua());
            }
        }
    }

    profilum->volumina  = xar_creare(piscina, magnitudo(chorda));
    n                   =
        radix->liberi ? (i32)xar_numerus(radix->liberi)
        : ZEPHYRUM;
    per (k = ZEPHYRUM; k < n; k++)
    {
                 StmlNodus* liber = *(StmlNodus**)xar_obtinere(
                                        radix->liberi, k);
        constans character* expansa;
                    chorda* locus;

        si (liber->genus != STML_NODUS_ELEMENTUM)
        {
            perge;
        }
        si (!liber->titulus || !chorda_aequalis_literis(*liber->titulus,
            "volumen"))
        {
            redde _recusare(causa, piscina, "elementum ignotum",
                liber->titulus ? *liber->titulus : _vacua());
        }
        si (!_attributa_nota(liber, ATTRIBUTA_VOLUMINIS, &ignotum))
        {
            redde _recusare(causa, piscina, "volumen: attributum"
                " ignotum", ignotum);
        }
        valor = _attributum(liber, "via");
        si (valor.mensura == ZEPHYRUM)
        {
            redde _recusare(causa, piscina, "volumen: attributum deest",
                _l("via", piscina));
        }
        expansa = _viam_expandere(valor, domus, piscina);
        si (!expansa)
        {
            redde _recusare(causa, piscina, "volumen: ~ sine domo"
                " expandi nequit", _vacua());
        }
        locus   = (chorda*)xar_addere(profilum->volumina);
        *locus  = _l(expansa, piscina);
    }
    redde VERUM;
}


/* ==================================================
 * LINEAE
 * ================================================== */

interior vacuum
_caput_lineae (
     ChordaAedificator* a,
    constans character* mandatum,
                chorda  subiectum)
{
    chorda_aedificator_appendere_literis(a, "arca ");
    chorda_aedificator_appendere_literis(a, mandatum);
    chorda_aedificator_appendere_character(a, ' ');
    chorda_aedificator_appendere_chorda(a, subiectum);
    chorda_aedificator_appendere_literis(a, ": ");
}

interior vacuum
_terminum_appendere (
        ChordaAedificator* a,
    constans ArcaTerminus* terminus)
{
    character numeri[LXIV];

    sprintf(numeri, "%08lu-%016ld-%016ld", (insignatus longus)
        terminus->k, (longus)terminus->m, (longus)terminus->b);
    chorda_aedificator_appendere_literis(a, numeri);
}

chorda
arca_relationem_formare (
      constans character* mandatum,
                  chorda  subiectum,
    constans ArcaRelatio* relatio,
                 Piscina* piscina)
{
    ChordaAedificator* a = chorda_aedificator_creare(piscina, CCLVI);
            character  numeri[CCLVI];

    _caput_lineae(a, mandatum, subiectum);
    sprintf(numeri, "segmenta %lu acta %ld massae %lu (iam %lu) octeti"
        " %lu imago %d finis ", (insignatus longus)relatio->segmenta,
        (longus)relatio->acta, (insignatus longus)relatio->massae,
        (insignatus longus)relatio->massae_iam, (insignatus longus)
        relatio->octeti, relatio->imago ? I : ZEPHYRUM);
    chorda_aedificator_appendere_literis(a, numeri);
    _terminum_appendere(a, &relatio->finis);
    redde chorda_aedificator_finire(a);
}

chorda
arca_inspectionem_formare (
                    chorda  replica,
    constans ArcaInspectio* inspectio,
                       s64  comparata,
                       i32  vitia,
                   Piscina* piscina)
{
    ChordaAedificator* a = chorda_aedificator_creare(piscina, CCLVI);
            character  numeri[CCLVI];

    _caput_lineae(a, "verify", replica);
    chorda_aedificator_appendere_literis(a, "incarnatio ");
    chorda_aedificator_appendere_chorda(a, inspectio->incarnatio);
    sprintf(numeri, " segmenta %lu massae %lu imagines %lu specimen %lu"
        " acta ", (insignatus longus)inspectio->segmenta,
        (insignatus longus)inspectio->massae, (insignatus longus)
        inspectio->imagines, (insignatus longus)inspectio->specimen);
    chorda_aedificator_appendere_literis(a, numeri);
    si (comparata < ZEPHYRUM)
    {
        chorda_aedificator_appendere_character(a, '-');
    }
    alioquin
    {
        sprintf(numeri, "%ld", (longus)comparata);
        chorda_aedificator_appendere_literis(a, numeri);
    }
    sprintf(numeri, " vitia %lu finis ", (insignatus longus)vitia);
    chorda_aedificator_appendere_literis(a, numeri);
    _terminum_appendere(a, &inspectio->finis);
    redde chorda_aedificator_finire(a);
}

interior vacuum
_aetatem_appendere (
     ChordaAedificator* a,
    constans character* titulus,
    constans character* nullum,
           MomentumSec  momentum,
           MomentumSec  nunc)
{
    character numeri[LXIV];

    chorda_aedificator_appendere_literis(a, titulus);
    si (momentum == ZEPHYRUM)
    {
        chorda_aedificator_appendere_literis(a, nullum);
        redde;
    }
    sprintf(numeri, "%ld s", nunc > momentum ? (longus)(nunc - momentum)
        : (longus)ZEPHYRUM);
    chorda_aedificator_appendere_literis(a, numeri);
}

chorda
arca_statum_formare (
                 chorda  replica,
    constans ArcaStatus* status,
            MomentumSec  nunc,
                Piscina* piscina)
{
    ChordaAedificator* a = chorda_aedificator_creare(piscina, CCLVI);
            character  numeri[LXIV];

    _caput_lineae(a, "status", replica);
    chorda_aedificator_appendere_literis(a, "incarnatio ");
    chorda_aedificator_appendere_chorda(a, status->incarnatio);
    chorda_aedificator_appendere_literis(a, " finis ");
    _terminum_appendere(a, &status->finis);
    _aetatem_appendere(a, " segmentum ", "nullum",
        status->segmentum_novissimum, nunc);
    _aetatem_appendere(a, " imago ", "nulla", status->imago_novissima,
        nunc);
    sprintf(numeri, " claves %lu", (insignatus longus)
        status->claves_versio);
    chorda_aedificator_appendere_literis(a, numeri);
    redde chorda_aedificator_finire(a);
}

interior b32
_spatium (
    i8 octetus)
{
    redde octetus == ' ' || octetus == '\n' || octetus == '\r'
        || octetus == '\t';
}

chorda
arca_defectum_formare (
    constans character* mandatum,
                chorda  subiectum,
                chorda  causa,
               Piscina* piscina)
{
    ChordaAedificator* a = chorda_aedificator_creare(piscina, CCLVI);
               chorda  celandum = _l(SIGNUM_CELANDI, piscina);
                  i32  k = ZEPHYRUM;

    _caput_lineae(a, mandatum, subiectum);
    chorda_aedificator_appendere_literis(a, "DEFECTUS");
    dum (k < causa.mensura)
    {
        chorda verbum;
           i32 initium;

        dum (k < causa.mensura && _spatium(causa.datum[k]))
        {
            k++;
        }
        initium = k;
        dum (k < causa.mensura && !_spatium(causa.datum[k]))
        {
            k++;
        }
        si (k == initium)
        {
            frange;
        }
        verbum = chorda_sectio(causa, initium, k);
        chorda_aedificator_appendere_character(a, ' ');
        si (chorda_continet(verbum, celandum))
        {
            chorda_aedificator_appendere_literis(a, VIA_CELATA);
        }
        alioquin
        {
            chorda_aedificator_appendere_chorda(a, verbum);
        }
    }
    redde chorda_aedificator_finire(a);
}


/* ==================================================
 * MANDATA
 * ================================================== */

interior vacuum
_lineam (
    ChordaAedificator* a,
               chorda  linea)
{
    chorda_aedificator_appendere_chorda(a, linea);
    chorda_aedificator_appendere_character(a, '\n');
}

interior s32
_defectus (
      ArcaInstrumentum* instrumentum,
    constans character* mandatum,
                chorda  subiectum,
                chorda  causa,
               Piscina* p)
{
    _lineam(instrumentum->exitus, arca_defectum_formare(mandatum,
        subiectum, causa, p));
    redde ARCA_EXITUS_DEFECTUS;
}

interior vacuum
_monitum (
      ArcaInstrumentum* instrumentum,
    constans character* mandatum,
    constans character* quid)
{
    chorda_aedificator_appendere_literis(instrumentum->monita, "arca ");
    chorda_aedificator_appendere_literis(instrumentum->monita,
        mandatum);
    chorda_aedificator_appendere_literis(instrumentum->monita, ": ");
    chorda_aedificator_appendere_literis(instrumentum->monita, quid);
    chorda_aedificator_appendere_character(instrumentum->monita, '\n');
}

/* pars ultima viae (lineae vias totas non ferunt) */
interior chorda
_titulus_viae (
    constans character* via,
               Piscina* p)
{
    constans character* cauda = strrchr(via, '/');

    redde _l(cauda ? cauda + I : via, p);
}

/* situlam ex profilo componere. Filum anuli exsistens legitur
 * (*anulus_adest); aliter 'arca' profili identitatem dat et
 * s->anulus NIHIL manet. Vocator anulum delet. */
interior b32
_situlam_parare (
    ArcaInstrumentum* instrumentum,
          ArcaAnulus* anulus,
                 b32* anulus_adest,
          ArcaSitula* s,
              chorda* causa,
             Piscina* p)
{
    constans ArcaProfilum* profilum = instrumentum->profilum;

    memset(s, ZEPHYRUM, magnitudo(*s));
    memset(anulus, ZEPHYRUM, magnitudo(*anulus));
    *anulus_adest  = FALSUM;
    s->horreum     = instrumentum->horreum;
    s->situla      = profilum->situla;
    s->opus        = profilum->opus;
    si (profilum->anulus && filum_existit(profilum->anulus))
    {
        si (!arca_anulum_ex_filo(profilum->anulus, anulus))
        {
            *causa = _l("anulus legi nequit (filum regulare modi 0600"
                " esse debet)", p);
            redde FALSUM;
        }
        s->arca = _l(anulus->arca, p);
        si (   profilum->arca.mensura > ZEPHYRUM
            && !chorda_aequalis(profilum->arca, s->arca))
        {
            arca_anulum_delere(anulus);
            *causa = _l("arca profili et arca anuli differunt", p);
            redde FALSUM;
        }
        *anulus_adest  = VERUM;
        s->anulus      = anulus;
        redde VERUM;
    }
    si (profilum->arca.mensura == ZEPHYRUM)
    {
        *causa = _l("anulus abest et profilum arcam non nominat", p);
        redde FALSUM;
    }
    s->arca = profilum->arca;
    redde VERUM;
}

s32
arca_instrumentum_condere (
    ArcaInstrumentum* instrumentum,
           character* phrasis_exitus,
             Piscina* piscina)
{
    constans ArcaProfilum* profilum = instrumentum->profilum;
               ArcaAnulus  anulus;
                   chorda  causa = _vacua();
                   chorda  arca;

    phrasis_exitus[ZEPHYRUM] = '\0';
    si (!profilum->anulus)
    {
        redde _defectus(instrumentum, "init", _l("-", piscina), _l(
            "profilum anulum non nominat", piscina), piscina);
    }
    si (profilum->arca.mensura > ZEPHYRUM)
    {
        redde _defectus(instrumentum, "init", profilum->arca, _l(
            "profilum arcam iam nominat: init arcam NOVAM condit",
            piscina), piscina);
    }
    si (!arca_claves_condere(instrumentum->horreum, profilum->situla,
        profilum->anulus, phrasis_exitus, &causa, piscina))
    {
        memset(phrasis_exitus, ZEPHYRUM, ARCA_PHRASIS_MENSURA);
        redde _defectus(instrumentum, "init", _l("-", piscina), causa,
            piscina);
    }
    si (!arca_anulum_ex_filo(profilum->anulus, &anulus))
    {
        memset(phrasis_exitus, ZEPHYRUM, ARCA_PHRASIS_MENSURA);
        redde _defectus(instrumentum, "init", _l("-", piscina), _l(
            "anulus scriptus relegi nequit", piscina), piscina);
    }
    arca = _l(anulus.arca, piscina);
    arca_anulum_delere(&anulus);
    chorda_aedificator_appendere_literis(instrumentum->exitus,
        "arca init ");
    chorda_aedificator_appendere_chorda(instrumentum->exitus, arca);
    chorda_aedificator_appendere_literis(instrumentum->exitus,
        ": claves 1\n");
    redde ARCA_EXITUS_BENE;
}

/* volumen unum sub sera sigillare (et, si iubetur, imaginem ponere) */
interior s32
_volumen_sigillare (
      ArcaInstrumentum* instrumentum,
            ArcaSitula* s,
    constans character* mandatum,
                   b32  imago,
                chorda  via_voluminis,
               Piscina* p)
{
                Piscina* pv = piscina_generare_dynamicum(
                                 "arca_instrumentum",
                                 INSTRUMENTI_PISCINA);
     constans character* via = chorda_ut_cstr(via_voluminis, pv);
              character  comes[VIA_INSTRUMENTI];
              FilumSera* sera  = NIHIL;
                Volumen* v     = NIHIL;
            ArcaRelatio  relatio;
                 chorda  causa      = _vacua();
                 chorda  subiectum  = _titulus_viae(via, pv);
                    s32  exitus     = ARCA_EXITUS_BENE;
                    b32  bene;

    memset(&relatio, ZEPHYRUM, magnitudo(relatio));
    si (strlen(via) + XVI >= VIA_INSTRUMENTI)
    {
        exitus = _defectus(instrumentum, mandatum, subiectum, _l(
            "via voluminis nimis longa", pv), p);
    }
    alioquin si (!filum_existit(via))
    {
        exitus = _defectus(instrumentum, mandatum, subiectum, _l(
            "volumen abest", pv), p);
    }
    alioquin
    {
        sprintf(comes, "%s.arca.sera", via);
        sera = filum_seram_capere(comes, ZEPHYRUM, pv);
        si (!sera)
        {
            exitus = _defectus(instrumentum, mandatum, subiectum, _l(
                "sera occupata: cursus alius hoc volumen sigillat", pv),
                p);
        }
    }
    si (sera)
    {
        v = volumen_aperire(pv, via);
        si (!v)
        {
            exitus = _defectus(instrumentum, mandatum, subiectum, _l(
                "volumen aperiri nequit", pv), p);
        }
    }
    si (v)
    {
        subiectum = volumen_replica(v);
        sprintf(comes, "%s.arca", via);
        bene = arca_volumen_sigillare(s, v, comes, &relatio, &causa,
            pv);
        si (bene && imago && !relatio.imago)
        {
            bene = arca_volumen_imaginem_sigillare(s, v, &relatio,
                &causa, pv);
        }
        si (bene)
        {
            _lineam(instrumentum->exitus, arca_relationem_formare(
                mandatum, subiectum, &relatio, p));
        }
        alioquin
        {
            exitus = _defectus(instrumentum, mandatum, subiectum, causa,
                p);
        }
        volumen_claudere(v);
    }
    filum_seram_liberare(sera);
    piscina_destruere(pv);
    redde exitus;
}

interior s32
_volumina_sigillare (
      ArcaInstrumentum* instrumentum,
    constans character* mandatum,
                   b32  imago,
               Piscina* p)
{
    constans ArcaProfilum* profilum = instrumentum->profilum;
               ArcaAnulus  anulus;
               ArcaSitula  s;
                   chorda  causa = _vacua();
                      b32  anulus_adest;
                      s32  exitus = ARCA_EXITUS_BENE;
                      i32  k;
                      i32  n = profilum->volumina
                               ? (i32)xar_numerus(profilum->volumina)
                               : ZEPHYRUM;

    si (!_situlam_parare(instrumentum, &anulus, &anulus_adest, &s,
        &causa, p))
    {
        redde _defectus(instrumentum, mandatum, _l("-", p), causa, p);
    }
    si (!anulus_adest)
    {
        redde _defectus(instrumentum, mandatum, _l("-", p), _l(
            "anulus abest: sigillatio claves poscit", p), p);
    }
    si (n == ZEPHYRUM)
    {
        arca_anulum_delere(&anulus);
        redde _defectus(instrumentum, mandatum, _l("-", p), _l(
            "profilum nullum volumen nominat", p), p);
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        si (_volumen_sigillare(instrumentum, &s, mandatum, imago,
            *(chorda*)xar_obtinere(profilum->volumina, k), p)
            != ARCA_EXITUS_BENE)
        {
            exitus = ARCA_EXITUS_DEFECTUS;
        }
    }
    arca_anulum_delere(&anulus);
    redde exitus;
}

s32
arca_instrumentum_sigillare (
    ArcaInstrumentum* instrumentum,
             Piscina* piscina)
{
    redde _volumina_sigillare(instrumentum, "seal", FALSUM, piscina);
}

s32
arca_instrumentum_imaginem (
    ArcaInstrumentum* instrumentum,
             Piscina* piscina)
{
    redde _volumina_sigillare(instrumentum, "snapshot", VERUM, piscina);
}

s32
arca_instrumentum_restituere (
       ArcaInstrumentum* instrumentum,
                 chorda  replica,
     constans character* via_exitus,
                 chorda  incarnatio,
                    b32  sine_imagine,
                 chorda  phrasis,
                Piscina* piscina)
{
    constans ArcaProfilum* profilum = instrumentum->profilum;
               ArcaAnulus  anulus;
               ArcaSitula  s;
              ArcaRelatio  relatio;
                   chorda  causa = _vacua();
                      b32  anulus_adest;
                      i32  versio  = ZEPHYRUM;
                      i32  summa   = ZEPHYRUM;
                      b32  bene;

    si (!_situlam_parare(instrumentum, &anulus, &anulus_adest, &s,
        &causa, piscina))
    {
        redde _defectus(instrumentum, "restore", replica, causa,
            piscina);
    }
    si (!anulus_adest)
    {
        si (phrasis.mensura == ZEPHYRUM)
        {
            redde _defectus(instrumentum, "restore", replica, _l(
                "anulus abest: phrasis ex introitu poscitur", piscina),
                piscina);
        }
        si (!arca_claves_aperire(instrumentum->horreum,
            profilum->situla, s.arca, phrasis, &anulus, &versio, &summa,
            &causa, piscina))
        {
            arca_anulum_delere(&anulus);
            redde _defectus(instrumentum, "restore", replica, causa,
                piscina);
        }
        s.anulus = &anulus;
        si (versio < summa)
        {
            character numerus[XXXII];

            chorda_aedificator_appendere_literis(instrumentum->monita,
                "arca restore: ");
            chorda_aedificator_appendere_chorda(instrumentum->monita,
                s.arca);
            sprintf(numerus, "/claves/%lu", (insignatus longus)summa);
            chorda_aedificator_appendere_literis(instrumentum->monita,
                numerus);
            chorda_aedificator_appendere_literis(instrumentum->monita,
                " hac phrasi non aperitur (phrasis recentior exstat,"
                " aut obiectum laesum est); versio vetustior aperta:"
                " magistrae recentiores deesse possunt; filum anuli"
                " non scribitur\n");
        }
        alioquin si (profilum->anulus)
        {
            _monitum(instrumentum, "restore", arca_anulum_in_filum(
                &anulus, profilum->anulus)
                ? "filum anuli scriptum (0600)"
                : "filum anuli scribi nequit");
        }
    }
    memset(&relatio, ZEPHYRUM, magnitudo(relatio));
    bene = sine_imagine
        ? arca_volumen_restituere_sine_imagine(&s, replica, incarnatio,
            via_exitus, &relatio, &causa, piscina)
        : arca_volumen_restituere(&s, replica, incarnatio, via_exitus,
            &relatio, &causa, piscina);
    arca_anulum_delere(&anulus);
    si (!bene)
    {
        si (   !sine_imagine
            && chorda_continet(causa, _l("imago", piscina)))
        {
            _monitum(instrumentum, "restore",
                "imago adhiberi non potuit: restore ... -sine-imagine"
                " volumen ex segmentis solis restituit");
        }
        redde _defectus(instrumentum, "restore", replica, causa,
            piscina);
    }
    _lineam(instrumentum->exitus, arca_relationem_formare("restore",
        replica, &relatio, piscina));
    si (relatio.imago)
    {
        _monitum(instrumentum, "restore",
            "tabulae extra acta (apparatus, membra, signa pulsus) ut"
            " in imagine adhibita redeunt: quae post imaginem"
            " inscripta sunt iterum inscribenda");
    }
    redde ARCA_EXITUS_BENE;
}

/* vitia in monita; numerus eorum */
interior i32
_vitia_scribere (
    ArcaInstrumentum* instrumentum,
                 Xar* vitia)
{
    i32 k;
    i32 n = vitia ? (i32)xar_numerus(vitia) : ZEPHYRUM;

    per (k = ZEPHYRUM; k < n; k++)
    {
        ArcaVitium* vitium = (ArcaVitium*)xar_obtinere(vitia, k);

        chorda_aedificator_appendere_literis(instrumentum->monita,
            "vitium ");
        chorda_aedificator_appendere_chorda(instrumentum->monita,
            vitium->titulus);
        chorda_aedificator_appendere_literis(instrumentum->monita,
            ": ");
        chorda_aedificator_appendere_chorda(instrumentum->monita,
            vitium->vitium);
        chorda_aedificator_appendere_character(instrumentum->monita,
            '\n');
    }
    redde n;
}

/* replica una: vivum NIHIL = sine comparatione actorum */
interior s32
_replicam_verificare (
    ArcaInstrumentum* instrumentum,
          ArcaSitula* s,
              chorda  replica,
                 i32  specimen,
             Volumen* praesens,
             Volumen* vivum,
             Piscina* pv,
             Piscina* p)
{
    ArcaInspectio  inspectio;
              Xar* vitia         = NIHIL;
              Xar* differentiae  = NIHIL;
           chorda  causa         = _vacua();
              s64  comparata     = -I;
              i32  n;

    memset(&inspectio, ZEPHYRUM, magnitudo(inspectio));
    si (!arca_volumen_verificare(s, replica, specimen, &inspectio,
        &vitia, &causa, pv))
    {
        redde _defectus(instrumentum, "verify", replica, causa, p);
    }
    si (   vivum && !arca_volumen_acta_comparare(s, vivum, &comparata,
        &differentiae, &causa, pv))
    {
        (vacuum)_vitia_scribere(instrumentum, vitia);
        redde _defectus(instrumentum, "verify", replica, causa, p);
    }
    n = _vitia_scribere(instrumentum, vitia);
    n += _vitia_scribere(instrumentum, differentiae);
    /* verificatio NOVISSIMAM situlae inspicit; volumen vivum aliam
     * gerere potest (restitutum nondum sigillatum, aut incarnatio
     * recentior ab alio posita): tunc rivus inspectus non est is
     * quem volumen vivum scribit */
    si (   praesens
        && !chorda_aequalis(arca_volumen_incarnatio(praesens,
        pv), inspectio.incarnatio))
    {
        chorda_aedificator_appendere_literis(instrumentum->monita,
            "arca verify: volumen vivum incarnationem ");
        chorda_aedificator_appendere_chorda(instrumentum->monita,
            arca_volumen_incarnatio(praesens, pv));
        chorda_aedificator_appendere_literis(instrumentum->monita,
            " gerit, situla novissimam ");
        chorda_aedificator_appendere_chorda(instrumentum->monita,
            inspectio.incarnatio);
        chorda_aedificator_appendere_literis(instrumentum->monita,
            " tenet (haec inspecta est et ordinarie restituitur)\n");
        n++;
    }
    _lineam(instrumentum->exitus, arca_inspectionem_formare(replica,
        &inspectio, comparata, n, p));
    redde n > ZEPHYRUM ? ARCA_EXITUS_DEFECTUS : ARCA_EXITUS_BENE;
}

s32
arca_instrumentum_verificare (
    ArcaInstrumentum* instrumentum,
              chorda  replica,
                 i32  specimen,
                 b32  acta,
             Piscina* piscina)
{
    constans ArcaProfilum* profilum = instrumentum->profilum;
               ArcaAnulus  anulus;
               ArcaSitula  s;
                   chorda  causa = _vacua();
                      b32  anulus_adest;
                      s32  exitus = ARCA_EXITUS_BENE;
                      i32  k;
                      i32  n = profilum->volumina
                               ? (i32)xar_numerus(profilum->volumina)
                               : ZEPHYRUM;

    si (replica.mensura > ZEPHYRUM && acta)
    {
        redde ARCA_EXITUS_USUS;
    }
    si (!_situlam_parare(instrumentum, &anulus, &anulus_adest, &s,
        &causa, piscina))
    {
        redde _defectus(instrumentum, "verify", _l("-", piscina), causa,
            piscina);
    }
    si (!anulus_adest)
    {
        redde _defectus(instrumentum, "verify", _l("-", piscina), _l(
            "anulus abest: verificatio claves poscit", piscina),
            piscina);
    }
    si (replica.mensura > ZEPHYRUM)
    {
        Piscina* pv = piscina_generare_dynamicum("arca_instrumentum",
                          INSTRUMENTI_PISCINA);

        exitus = _replicam_verificare(instrumentum, &s, replica,
            specimen, NIHIL, NIHIL, pv, piscina);
        piscina_destruere(pv);
        arca_anulum_delere(&anulus);
        redde exitus;
    }
    si (n == ZEPHYRUM)
    {
        arca_anulum_delere(&anulus);
        redde _defectus(instrumentum, "verify", _l("-", piscina), _l(
            "profilum nullum volumen nominat", piscina), piscina);
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
                   Piscina* pv = piscina_generare_dynamicum(
                                    "arca_instrumentum",
                                    INSTRUMENTI_PISCINA);
        constans character* via = chorda_ut_cstr(*(chorda*)xar_obtinere(
                                      profilum->volumina, k), pv);
                   Volumen* v = filum_existit(via) ? volumen_aperire(pv,
                                    via) : NIHIL;

        si (!v)
        {
            exitus = _defectus(instrumentum, "verify", _titulus_viae(
                via, pv), _l("volumen aperiri nequit", pv), piscina);
        }
        alioquin
        {
            si (_replicam_verificare(instrumentum, &s, volumen_replica(
                v), specimen, v, acta ? v : NIHIL, pv, piscina)
                != ARCA_EXITUS_BENE)
            {
                exitus = ARCA_EXITUS_DEFECTUS;
            }
            volumen_claudere(v);
        }
        piscina_destruere(pv);
    }
    arca_anulum_delere(&anulus);
    redde exitus;
}

interior s32
_replicae_statum (
    ArcaInstrumentum* instrumentum,
          ArcaSitula* s,
              chorda  replica,
             Piscina* pv,
             Piscina* p)
{
    ArcaStatus status;
        chorda causa = _vacua();

    memset(&status, ZEPHYRUM, magnitudo(status));
    si (!arca_volumen_status(s, replica, &status, &causa, pv))
    {
        redde _defectus(instrumentum, "status", replica, causa, p);
    }
    _lineam(instrumentum->exitus, arca_statum_formare(replica, &status,
        instrumentum->nunc, p));
    redde ARCA_EXITUS_BENE;
}

s32
arca_instrumentum_statum (
    ArcaInstrumentum* instrumentum,
              chorda  replica,
             Piscina* piscina)
{
    constans ArcaProfilum* profilum = instrumentum->profilum;
               ArcaAnulus  anulus;
               ArcaSitula  s;
                   chorda  causa = _vacua();
                      b32  anulus_adest;
                      s32  exitus = ARCA_EXITUS_BENE;
                      i32  k;
                      i32  n = profilum->volumina
                               ? (i32)xar_numerus(profilum->volumina)
                               : ZEPHYRUM;

    si (!_situlam_parare(instrumentum, &anulus, &anulus_adest, &s,
        &causa, piscina))
    {
        redde _defectus(instrumentum, "status", _l("-", piscina), causa,
            piscina);
    }
    /* status solum enumerat: claves non adhibentur */
    arca_anulum_delere(&anulus);
    s.anulus = NIHIL;
    si (replica.mensura > ZEPHYRUM)
    {
        Piscina* pv = piscina_generare_dynamicum("arca_instrumentum",
                          INSTRUMENTI_PISCINA);

        exitus = _replicae_statum(instrumentum, &s, replica, pv,
            piscina);
        piscina_destruere(pv);
        redde exitus;
    }
    si (n == ZEPHYRUM)
    {
        redde _defectus(instrumentum, "status", _l("-", piscina), _l(
            "profilum nullum volumen nominat", piscina), piscina);
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
                   Piscina* pv = piscina_generare_dynamicum(
                                    "arca_instrumentum",
                                    INSTRUMENTI_PISCINA);
        constans character* via = chorda_ut_cstr(*(chorda*)xar_obtinere(
                                      profilum->volumina, k), pv);
                   Volumen* v = filum_existit(via) ? volumen_aperire(pv,
                                    via) : NIHIL;

        si (!v)
        {
            exitus = _defectus(instrumentum, "status", _titulus_viae(
                via, pv), _l("volumen aperiri nequit", pv), piscina);
        }
        alioquin
        {
            si (_replicae_statum(instrumentum, &s, volumen_replica(v),
                pv, piscina) != ARCA_EXITUS_BENE)
            {
                exitus = ARCA_EXITUS_DEFECTUS;
            }
            volumen_claudere(v);
        }
        piscina_destruere(pv);
    }
    redde exitus;
}

/* identitas arcae ex filo anuli profili; vacua si legi nequit */
interior chorda
_arca_ex_anulo (
    constans ArcaProfilum* profilum,
                  Piscina* p)
{
    ArcaAnulus anulus;
        chorda arca = _vacua();

    si (   profilum->anulus && arca_anulum_ex_filo(profilum->anulus,
        &anulus))
    {
        arca = _l(anulus.arca, p);
    }
    arca_anulum_delere(&anulus);
    redde arca;
}

interior vacuum
_lineam_clavium (
      ArcaInstrumentum* instrumentum,
    constans character* mandatum,
                chorda  arca,
                   i32  versio)
{
    character numeri[LXIV];

    _caput_lineae(instrumentum->exitus, mandatum, arca);
    sprintf(numeri, "claves %lu\n", (insignatus longus)versio);
    chorda_aedificator_appendere_literis(instrumentum->exitus, numeri);
}

s32
arca_instrumentum_magistram (
    ArcaInstrumentum* instrumentum,
              chorda  phrasis,
             Piscina* piscina)
{
    constans ArcaProfilum* profilum = instrumentum->profilum;
                   chorda  arca = _arca_ex_anulo(profilum, piscina);
                   chorda  causa = _vacua();
                      i32  versio = ZEPHYRUM;

    si (arca.mensura == ZEPHYRUM)
    {
        redde _defectus(instrumentum, "rotate", _l("-", piscina), _l(
            "anulus abest aut legi nequit", piscina), piscina);
    }
    si (!arca_claves_magistram_addere(instrumentum->horreum,
        profilum->situla, profilum->anulus, phrasis, &versio, &causa,
        piscina))
    {
        redde _defectus(instrumentum, "rotate", arca, causa, piscina);
    }
    _lineam_clavium(instrumentum, "rotate", arca, versio);
    redde ARCA_EXITUS_BENE;
}

s32
arca_instrumentum_phrasim (
    ArcaInstrumentum* instrumentum,
           character* phrasis_exitus,
             Piscina* piscina)
{
    constans ArcaProfilum* profilum = instrumentum->profilum;
                   chorda  arca = _arca_ex_anulo(profilum, piscina);
                   chorda  causa = _vacua();
                      i32  versio = ZEPHYRUM;

    phrasis_exitus[ZEPHYRUM] = '\0';
    si (arca.mensura == ZEPHYRUM)
    {
        redde _defectus(instrumentum, "phrase", _l("-", piscina), _l(
            "anulus abest aut legi nequit", piscina), piscina);
    }
    si (!arca_claves_phrasim_mutare(instrumentum->horreum,
        profilum->situla, profilum->anulus, phrasis_exitus, &versio,
        &causa, piscina))
    {
        memset(phrasis_exitus, ZEPHYRUM, ARCA_PHRASIS_MENSURA);
        redde _defectus(instrumentum, "phrase", arca, causa, piscina);
    }
    _lineam_clavium(instrumentum, "phrase", arca, versio);
    _monitum(instrumentum, "phrase",
        "phrasis vetus versiones clavium veteres adhuc aperit: kit"
        " vetus non revocatur");
    redde ARCA_EXITUS_BENE;
}
