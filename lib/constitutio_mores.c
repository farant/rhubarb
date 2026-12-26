/* constitutio_mores.c - mores moduli in tabulam communem; caput
 * include/constitutio_mores.h
 */

#include "constitutio_mores.h"
#include "piscina.h"

#include <string.h>

/* valorem in structura legere. FALSUM si genus hic non tractatur */
interior b32
_locum_legere (
    constans ConstitutioMos* mos,
            constans vacuum* sedes,
           ConstitutioValor* valor,
             memoriae_index* mensura)
{
    constans i8* locus = (constans i8*)sedes + mos->locus;
            b32  veritas;
            s32  numerus;
            f32  fractus;

    commutatio (mos->genus)
    {
        casus CONSTITUTIO_VERITAS:
            memcpy(&veritas, locus, magnitudo(veritas));
            *valor    = constitutio_valor_veritas(veritas);
            *mensura  = magnitudo(veritas);
            redde VERUM;
        casus CONSTITUTIO_NUMERUS:
        casus CONSTITUTIO_FIXUS:
            memcpy(&numerus, locus, magnitudo(numerus));
            *valor = mos->genus == CONSTITUTIO_FIXUS
                ? constitutio_valor_fixus(numerus)
                : constitutio_valor_numerus(numerus);
            *mensura = magnitudo(numerus);
            redde VERUM;
        casus CONSTITUTIO_FRACTUS:
            memcpy(&fractus, locus, magnitudo(fractus));
            *valor    = constitutio_valor_fractus(fractus);
            *mensura  = magnitudo(fractus);
            redde VERUM;
        casus CONSTITUTIO_NULLUM:
        casus CONSTITUTIO_TEXTUS:
        casus CONSTITUTIO_REFERENTIA:
        casus CONSTITUTIO_ELECTIO:
        ordinarius:
            redde FALSUM;
    }
}

/* declarationes ex tabula et structura; piscina ad tempus */
interior b32
_declarare (
                Constitutio* tabula,
         constans character* possessor,
    constans ConstitutioMos* mores,
                        i32  numerus,
            constans vacuum* sedes,
                    Piscina* piscina,
           ConstitutioCausa* causa)
{
    ConstitutioDeclaratio* d;
         ConstitutioValor  valor;
           memoriae_index  mensura;
                      i32  i;

    d = (ConstitutioDeclaratio*)piscina_allocare(piscina,
        (memoriae_index)numerus * magnitudo(*d));
    memset(d, ZEPHYRUM, (memoriae_index)numerus * magnitudo(*d));
    per (i = ZEPHYRUM; i < numerus; i++)
    {
        si (!_locum_legere(&mores[i], sedes, &valor, &mensura))
        {
            redde constitutio_recusare(causa,
                "%: genus % moris esse non potest",
                chorda_ex_literis(mores[i].titulus, piscina),
                chorda_ex_literis(constitutio_genus_titulus(
                    mores[i].genus), piscina),
                chorda_ex_literis("", piscina));
        }
        d[i].titulus  = mores[i].titulus;
        d[i].genus    = mores[i].genus;
        d[i].praestitutum  = chorda_ut_cstr(
            constitutio_valorem_scribere(&valor, piscina), piscina);
        d[i].minimum     = mores[i].minimum;
        d[i].maximum     = mores[i].maximum;
        d[i].gradus      = mores[i].gradus;
        d[i].descriptio  = mores[i].descriptio;
    }
    redde constitutio_valores_declarare(tabula, possessor, d, numerus,
        causa);
}

b32
constitutio_mores_instituere (
                Constitutio* tabula,
         constans character* possessor,
                        i32  versio,
    constans ConstitutioMos* mores,
                        i32  numerus,
                     vacuum* sedes,
           ConstitutioCausa* causa)
{
             Piscina* piscina;
    ConstitutioValor  valor;
      memoriae_index  mensura;
                 b32  bene;
                 i32  i;

    piscina = piscina_generare_dynamicum("constitutio_mores", 16384);
    si (!piscina)
    {
        redde FALSUM;
    }
    bene = constitutio_modulum_instituere(tabula, possessor, versio,
            causa)
        && _declarare(tabula, possessor, mores, numerus, sedes,
            piscina, causa);
    piscina_destruere(piscina);
    per (i = ZEPHYRUM; bene && i < numerus; i++)
    {
        bene = _locum_legere(&mores[i], sedes, &valor, &mensura)
            && constitutio_ligare(tabula,
                constitutio_ansa(tabula, mores[i].titulus,
                    mores[i].genus, causa),
                (i8*)sedes + mores[i].locus, mensura, causa);
    }
    redde bene;
}
