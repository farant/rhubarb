/* ambulator_constitutio.c - tabula communis ambulatoris; caput
 * include/ambulator_constitutio.h
 */

#include "ambulator_constitutio.h"
#include "aura_constitutio.h"
#include "cadentia_constitutio.h"
#include "grex_constitutio.h"
#include "constitutio_lectio.h"
#include "filum.h"

#include <stdio.h>
#include <string.h>

/* locus lineae ultimae "... desunt" */
#define CAUDA_RESPONSI  LXIV

interior vacuum
_vitium_addere (
                    Xar* vitia,
                Piscina* piscina,
     constans character* praefixum,
     constans character* causa)
{
    character textus[CONSTITUTIO_CAUSA_MENSURA * II];

    sprintf(textus, "%.200s: %.255s", praefixum, causa);
    *(chorda*)xar_addere(vitia) = chorda_ex_literis(textus, piscina);
}

/* additamenta lecta HOC CURSU activare. Postulatum post dependens
 * lectum esse potest: iteratur dum aliquid proficit */
interior b32
_additamenta_activare (
    AmbulatorConstitutio* a,
                     Xar* instituta,
                     Xar* vitia)
{
    ConstitutioInstitutum* x;
         ConstitutioCausa  causa;
                      b32  profecit  = VERUM;
                      b32  bene      = FALSUM;
                      i32  i;

    dum (profecit && !bene)
    {
        profecit  = FALSUM;
        bene      = VERUM;
        per (i = ZEPHYRUM; i < xar_numerus(instituta); i++)
        {
            x = (ConstitutioInstitutum*)xar_obtinere(instituta, i);
            si (!x->est_additamentum)
            {
                perge;
            }
            si (constitutio_additamentum_hoc_cursu_ponere(a->tabula,
                    chorda_ut_cstr(x->titulus, a->piscina), VERUM,
                    &causa))
            {
                x->est_additamentum  = FALSUM;
                profecit             = VERUM;
                perge;
            }
            bene = FALSUM;
        }
    }
    per (i = ZEPHYRUM; !bene && i < xar_numerus(instituta); i++)
    {
        x = (ConstitutioInstitutum*)xar_obtinere(instituta, i);
        si (   x->est_additamentum
            && !constitutio_additamentum_hoc_cursu_ponere(a->tabula,
                chorda_ut_cstr(x->titulus, a->piscina), VERUM, &causa))
        {
            _vitium_addere(vitia, a->piscina, x->via, causa.textus);
        }
    }
    redde bene;
}

interior b32
_plagulas_onerare (
                      AmbulatorConstitutio* a,
     constans AmbulatorConstitutioOptiones* optiones,
                                       Xar* vitia)
{
    ConstitutioPlagula* plagulae;
                   Xar* vitia_lectionis;
                   Xar* instituta;
                   b32  bene = VERUM;
                   i32  i;

    si (optiones->viarum == ZEPHYRUM)
    {
        redde VERUM;
    }
    plagulae = (ConstitutioPlagula*)piscina_allocare(a->piscina,
        (memoriae_index)optiones->viarum * magnitudo(*plagulae));
    per (i = ZEPHYRUM; i < optiones->viarum; i++)
    {
        plagulae[i].via     = optiones->viae[i];
        plagulae[i].textus  = filum_legere_totum(optiones->viae[i],
            a->piscina);
        si (plagulae[i].textus.mensura == ZEPHYRUM)
        {
            _vitium_addere(vitia, a->piscina, optiones->viae[i],
                "plagula legi non potest aut vacua est");
            bene = FALSUM;
        }
    }
    si (!bene)
    {
        redde FALSUM;
    }
    bene = constitutio_plagulas_instituere(a->tabula, plagulae,
        optiones->viarum, a->piscina, &vitia_lectionis, &instituta);
    per (i = ZEPHYRUM; i < xar_numerus(vitia_lectionis); i++)
    {
        *(chorda*)xar_addere(vitia) =
            *(chorda*)xar_obtinere(vitia_lectionis, i);
    }
    redde bene && _additamenta_activare(a, instituta, vitia);
}

/* acta deesse possunt: ludus sine editionibus currit, causa dicitur */
interior vacuum
_acta_aperire (
     AmbulatorConstitutio* a,
       constans character* via,
                      Xar* vitia)
{
    ConstitutioCausa causa;

    si (!via)
    {
        redde;
    }
    strcpy(causa.textus, "volumen aperiri non potest");
    a->volumen = volumen_aperire_aut_creare(a->piscina, via);
    si (a->volumen)
    {
        a->acta = constitutio_acta_aperire(a->tabula,
            CONSTITUTIO_MANUS, a->volumen, NIHIL, a->piscina, &causa);
    }
    si (!a->acta)
    {
        _vitium_addere(vitia, a->piscina, via, causa.textus);
    }
}

b32
ambulator_constitutionem_creare (
                          AmbulatorConstitutio*  a,
         constans AmbulatorConstitutioOptiones*  optiones,
                                       Piscina*  piscina,
                                           Xar** vitia)
{
    ConstitutioCausa causa;

    memset(a, ZEPHYRUM, magnitudo(*a));
    a->piscina   = piscina;
    a->aura      = aura_mores_ordinarii();
    a->oves      = grex_mores_ovium();
    a->cadentia  = cadentia_mores_ordinarii();
    *vitia       = xar_creare(piscina, (i32)magnitudo(chorda));
    a->tabula    = constitutio_creare(piscina);
    si (!a->tabula)
    {
        _vitium_addere(*vitia, piscina, "tabula", "memoria deest");
        redde FALSUM;
    }
    si (!aura_constitutio_instituere(a->tabula, &a->aura, &causa))
    {
        _vitium_addere(*vitia, piscina, "aura", causa.textus);
        redde FALSUM;
    }
    si (!grex_constitutio_instituere(a->tabula, &a->oves, &causa))
    {
        _vitium_addere(*vitia, piscina, "grex", causa.textus);
        redde FALSUM;
    }
    si (!cadentia_constitutio_instituere(a->tabula, &a->cadentia,
            &causa))
    {
        _vitium_addere(*vitia, piscina, "cadentia", causa.textus);
        redde FALSUM;
    }
    si (!_plagulas_onerare(a, optiones, *vitia))
    {
        redde FALSUM;
    }
    _acta_aperire(a, optiones->via_editionum, *vitia);
    (vacuum)constitutio_ligata_scribere(a->tabula, VERUM);
    redde VERUM;
}

vacuum
ambulator_constitutionem_destruere (
    AmbulatorConstitutio* a)
{
    si (a->acta)
    {
        constitutio_acta_claudere(a->acta);
        a->acta = NIHIL;
    }
    si (a->volumen)
    {
        volumen_claudere(a->volumen);
        a->volumen = NIHIL;
    }
    si (a->tabula)
    {
        constitutio_destruere(a->tabula);
        a->tabula = NIHIL;
    }
}

i32
ambulator_constitutionem_applicare (
    AmbulatorConstitutio* a)
{
    AuraMores aura;
    GrexMores oves;
          i32 scripti;

    a->aura_mutata   = FALSUM;
    a->oves_mutatae  = FALSUM;
    si (!a->tabula)
    {
        redde ZEPHYRUM;
    }
    aura     = a->aura;
    oves     = a->oves;
    scripti  = constitutio_ligata_scribere(a->tabula, FALSUM);
    a->aura_mutata = memcmp(&aura, &a->aura, magnitudo(aura))
        != ZEPHYRUM;
    a->oves_mutatae = memcmp(&oves, &a->oves, magnitudo(oves))
        != ZEPHYRUM;
    redde scripti;
}


/* ==================================================
 * Rogationes
 * ================================================== */

/* lineas quae @praefixo incipiunt transcribere, dum locus est */
interior vacuum
_lineas_dare (
                 chorda  textus,
     constans character* praefixum,
              character* responsum,
                    i32  capacitas)
{
    i32 longitudo  = (i32)strlen(praefixum);
    i32 usus       = ZEPHYRUM;
    i32 desunt     = ZEPHYRUM;
    i32 i          = ZEPHYRUM;

    dum (i < textus.mensura)
    {
        constans character* linea = (constans character*)textus.datum
            + i;
                       i32 mensura = ZEPHYRUM;

        dum (   i + mensura < textus.mensura
             && linea[mensura] != '\n')
        {
            mensura++;
        }
        i += mensura + I;
        si (   mensura < longitudo
            || memcmp(linea, praefixum, (size_t)longitudo) != ZEPHYRUM)
        {
            perge;
        }
        si (   desunt > ZEPHYRUM
            || usus + mensura + I + CAUDA_RESPONSI > capacitas)
        {
            desunt++;
            perge;
        }
        memcpy(responsum + usus, linea, (size_t)mensura);
        usus               += mensura;
        responsum[usus++]  = '\n';
    }
    responsum[usus] = '\0';
    si (desunt > ZEPHYRUM)
    {
        sprintf(responsum + usus,
            "... lineae %u desunt: praefixum da\n",
            (insignatus integer)desunt);
    }
    alioquin si (usus == ZEPHYRUM)
    {
        sprintf(responsum, "error: nihil sub hoc praefixo\n");
    }
}

interior vacuum
_valorem_describere (
     AmbulatorConstitutio* a,
                      i32  ansa,
                character* responsum,
                      i32  capacitas,
                  Piscina* piscina)
{
    ConstitutioDescriptio d;
         ConstitutioValor v = constitutio_valor_ansae(a->tabula, ansa);
                character textus[MMXLVIII];
                   chorda nunc;
                   chorda praestitutum;
                   chorda minimum;
                   chorda maximum;

    si (!constitutio_describere(a->tabula, ansa, &d))
    {
        sprintf(responsum, "error: valor describi non potest\n");
        redde;
    }
    nunc          = constitutio_valorem_scribere(&v, piscina);
    praestitutum  = constitutio_valorem_scribere(&d.praestitutum,
        piscina);
    minimum       = d.forma.habet_minimum
        ? constitutio_valorem_scribere(&d.forma.minimum, piscina)
        : chorda_ex_literis("-", piscina);
    maximum       = d.forma.habet_maximum
        ? constitutio_valorem_scribere(&d.forma.maximum, piscina)
        : chorda_ex_literis("-", piscina);
    sprintf(textus, "%.*s = %.*s\ngenus %s\npraestitutum %.*s\n"
        "fines %.*s %.*s\n%.*s\n",
        (integer)(d.titulus.mensura), (character*)d.titulus.datum,
        (integer)(nunc.mensura > CCLVI ? CCLVI : nunc.mensura),
        (character*)nunc.datum,
        constitutio_genus_titulus(d.forma.genus),
        (integer)(praestitutum.mensura > CCLVI ? CCLVI
            : praestitutum.mensura), (character*)praestitutum.datum,
        (integer)minimum.mensura, (character*)minimum.datum,
        (integer)maximum.mensura, (character*)maximum.datum,
        (integer)(d.descriptio.mensura > DXII ? DXII
            : d.descriptio.mensura), (character*)d.descriptio.datum);
    _lineas_dare(chorda_ex_literis(textus, piscina), "", responsum,
        capacitas);
}

b32
ambulator_constitutionem_rogare (
    AmbulatorConstitutio* a,
      constans character* linea,
               character* responsum,
                     i32  capacitas)
{
    ConstitutioCausa  causa;
             Piscina* piscina;
                 b32  explica = strncmp(linea, "explica ", VIII)
                     == ZEPHYRUM;
                 b32 omnia   = strcmp(linea, "valores") == ZEPHYRUM
                     || strncmp(linea, "valores ", VIII) == ZEPHYRUM;
                 i32 ansa;

    si (   !a->tabula
        || (!explica && !omnia
            && strncmp(linea, "valor ", VI) != ZEPHYRUM))
    {
        redde FALSUM;
    }
    piscina = piscina_generare_dynamicum("ambulator_rogatio", 65536);
    si (!piscina)
    {
        sprintf(responsum, "error: memoria deest\n");
        redde VERUM;
    }
    si (omnia)
    {
        _lineas_dare(constitutio_tabulam_scribere(a->tabula, piscina),
            linea[VII] == ' ' ? linea + VIII : "", responsum,
            capacitas);
    }
    alioquin
    {
        ansa = constitutio_ansa(a->tabula,
            linea + (explica ? VIII : VI), CONSTITUTIO_NULLUM, &causa);
        si (ansa == ZEPHYRUM)
        {
            sprintf(responsum, "error: %s\n", causa.textus);
        }
        alioquin si (explica)
        {
            _lineas_dare(constitutio_explicationem_scribere(a->tabula,
                ansa, piscina), "", responsum, capacitas);
        }
        alioquin
        {
            _valorem_describere(a, ansa, responsum, capacitas,
                piscina);
        }
    }
    piscina_destruere(piscina);
    redde VERUM;
}
