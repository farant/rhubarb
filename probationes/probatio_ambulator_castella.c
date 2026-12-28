/* probatio_ambulator_castella.c - castella in ludo: situs proximus,
 * cellae et muri dum ambulatur, regiones, castellum unum, nullum
 *
 * Quae cella quem situm habeat inter machinas differre potest:
 * proprietates exiguntur, non loci certi. */

#include "latina.h"
#include "credo.h"
#include "ambulator_silva.h"
#include "ambulator_castella.h"
#include <string.h>

/* dimissiones numerare */
interior vacuum
_dimissa (
             vacuum* contextus,
    constans Statua* statua)
{
    (vacuum)statua;
    (*(i32*)contextus)++;
}

interior TerrenumRegio
_regio (vacuum)
{
    redde ambulator_regio(VII, TERRENUM_PLAGA_PINETUM);
}

interior vacuum
_sectio_nulla (
    CredoContextus* c)
{
    AmbulatorCastella  k;
            Arboretum* arbores = (Arboretum*)piscina_allocare(
                c->piscina, magnitudo(Arboretum));
         StatuaLocata l;
            character r[CCLVI * II];

    arboretum_initiare(arbores, AMBULATOR_SPECIES,
        AMBULATOR_SPECIERUM);
    ambulator_castella_initiare(&k, c->piscina, arbores, ZEPHYRUM,
        NIHIL, NIHIL);

    CREDO_GRADUS("sine castellis omnia tacent");
    ambulator_castella_opera_dare(&k, I);
    CREDO_FALSUM (ambulator_castella_cellas_curare(&k, I, 0.0f, 0.0f,
        0.0f, 0.0f, NIHIL, ZEPHYRUM));
    CREDO_FALSUM (ambulator_castella_muros_curare(&k, I, 0.0f, 0.0f,
        0.0f, 0.0f));
    ambulator_castella_longe_curare(&k, NIHIL, 0.0f, 0.0f);
    CREDO_AEQUALIS_I32 (ambulator_castella_longe_locare(&k, &l, I),
        ZEPHYRUM);
    ambulator_castella_describere(&k, 0.0f, 0.0f, r, magnitudo(r));
    CREDO_VERUM (strcmp(r, "situs 0\n") == ZEPHYRUM);
}

interior vacuum
_sectio_situs (
    CredoContextus* c)
{
      TerrenumRegio  regio = _regio();
      TerrenumRegio  ovium;
      TerrenumRegio  soni;
      TerrenumRegio* regiones[II];
  AmbulatorCastella  k;
          Arboretum* arbores = (Arboretum*)piscina_allocare(c->piscina,
              magnitudo(Arboretum));
   TerrenumTesserae* tesserae;
                i32  dimissae  = ZEPHYRUM;
                s64  x         = ZEPHYRUM;
                s64  z         = ZEPHYRUM;
          character  r[MXXIV * II];

    arboretum_initiare(arbores, AMBULATOR_SPECIES,
        AMBULATOR_SPECIERUM);
    CREDO_GRADUS("situs proximus initio invenitur");
    CREDO_NECESSE (ambulator_castella_proximum(&regio, 128.0f, 128.0f,
        &x, &z));

    CREDO_GRADUS("situs prope initium muros suos statim habet");
    ambulator_castella_initiare(&k, c->piscina, arbores, ZEPHYRUM,
        _dimissa, &dimissae);
    ambulator_castella_situs_parare(&k, &regio, (f32)x, (f32)z);
    CREDO_VERUM (castella_situs_index_numerus(k.situs) > ZEPHYRUM);
    ambulator_castella_describere(&k, (f32)x, (f32)z, r, magnitudo(r));
    CREDO_VERUM (strstr(r, " muri") != NIHIL);

    tesserae = terrenum_tesserae_creare(&regio, I, I, c->piscina);
    CREDO_NECESSE (tesserae != NIHIL);
    ambulator_castella_tesseris_dare(&k, tesserae);
    ambulator_castella_opera_dare(&k, I);

    CREDO_GRADUS("procul ambulans: copia mutatur, regiones sequuntur");
    ovium               = _regio();
    soni                = _regio();
    regiones[ZEPHYRUM]  = &ovium;
    regiones[I]         = &soni;
    CREDO_FALSUM (ambulator_castella_cellas_curare(&k, I, (f32)x,
        (f32)z, (f32)x, (f32)z, regiones, II));
    CREDO_VERUM (ambulator_castella_cellas_curare(&k, I,
        (f32)x + 4096.0f, (f32)z, (f32)x + 4096.0f, (f32)z, regiones,
        II));
    CREDO_VERUM (memcmp(ovium.formae, soni.formae,
        magnitudo(ovium.formae)) == ZEPHYRUM);

    CREDO_GRADUS("cellae dimissae: statuae hospiti nuntiantur");
    CREDO_AEQUALIS_I32 (dimissae, ZEPHYRUM);
    (vacuum)ambulator_castella_muros_curare(&k, I, (f32)x + 4096.0f,
        (f32)z, (f32)x + 4096.0f, (f32)z);
    CREDO_VERUM (dimissae > ZEPHYRUM);

    terrenum_tesserae_destruere(tesserae);
    castella_situs_index_destruere(k.situs);
}

interior vacuum
_sectio_unum (
    CredoContextus* c)
{
                TerrenumRegio  regio = _regio();
            AmbulatorCastella  k;
  AmbulatorCastellumPraecepta  p;
                    Arboretum* arbores = (Arboretum*)piscina_allocare(
                        c->piscina, magnitudo(Arboretum));

    arboretum_initiare(arbores, AMBULATOR_SPECIES,
        AMBULATOR_SPECIERUM);
    ambulator_castella_initiare(&k, c->piscina, arbores, ZEPHYRUM,
        NIHIL, NIHIL);
    p.semen      = III;
    p.genus      = -I;
    p.aetas      = X;
    p.lapis      = ZEPHYRUM;
    p.distantia  = CXX;
    p.initium_x  = 128.0f;
    p.initium_z  = 128.0f;

    CREDO_GRADUS("distantia data: centrum septentrionem versus");
    CREDO_NECESSE (ambulator_castella_unum_ponere(&k, &p, &regio));
    CREDO_VERUM (k.castellum->numerus > ZEPHYRUM);
    CREDO_VERUM (k.castellum->x == 128.0f);
    CREDO_VERUM (k.castellum->z == 8.0f);
    CREDO_VERUM (k.situs == NIHIL);

    CREDO_GRADUS("ante portam: initium extra radium murorum");
    p.distantia  = -I;
    regio        = _regio();
    CREDO_NECESSE (ambulator_castella_unum_ponere(&k, &p, &regio));
    CREDO_VERUM (k.castellum->x != 128.0f || k.castellum->z != 128.0f);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "nulla", _sectio_nulla, NIHIL, NIHIL, NIHIL, NIHIL },
    { "situs", _sectio_situs, NIHIL, NIHIL, NIHIL, NIHIL },
    { "unum", _sectio_unum, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ambulator_castella", SECTIONES);
}
