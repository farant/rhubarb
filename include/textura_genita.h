/*
 * textura_genita.h - texturae materiae ex numeris genitae
 * (project-specs/materiae-spec.md, gradus III)
 *
 * Ex paucis parametris et semine tres imagines quadratae eiusdem
 * mensurae fiunt, quae materiam physicam describunt (statua.h):
 *
 *   color     color superficiei (sRGB, ut textura coloris)
 *   normales  relevum: normalis in spatio tangente, viride SURSUM
 *             imaginis (StatuaMateria.tabula_normalium)
 *   physica   rubrum obscuratio, viride asperitas, caeruleum
 *             metallum (StatuaMateria.tabula_physica)
 *
 * REPETUNT: margo dexter sinistro et imus summo sine sutura
 * continuatur, ergo superficies quantavis (rupes, murus) tegi potest.
 *
 * EADEM UBIQUE: omnis ratio in numeris INTEGRIS fit (punctum fixum
 * XVI bitorum), sine functionibus mathematicis machinae. Petitio
 * eadem octetos eosdem reddit in omni machina et compilatore.
 *
 * Genera: lapis (saxum fractum cum rimis, stratis et grano).
 */

#ifndef TEXTURA_GENITA_H
#define TEXTURA_GENITA_H

/* <aedilis corpus="lib/textura_genita.c"/> */

#include "latina.h"
#include "piscina.h"
#include "imago_typus.h"

#define TEXTURA_GENITA_LATUS_MINIMUM   XVI
#define TEXTURA_GENITA_LATUS_MAXIMUM   DXII
#define TEXTURA_GENITA_PARAMETRA       IX

nomen enumeratio {
    TEXTURA_GENITA_LAPIS = ZEPHYRUM,
    TEXTURA_GENITA_GENERA
} TexturaGenitaGenus;

/* parametra lapidis; omnia 0 .. 1 */
nomen enumeratio {
    TEXTURA_LAPIS_SCALA = ZEPHYRUM,  /* 0 partes magnae .. 1 parvae */
    TEXTURA_LAPIS_ASPERITAS,         /* altitudo relevi */
    TEXTURA_LAPIS_RIMAE,             /* rimae inter fragmenta */
    TEXTURA_LAPIS_STRATA,            /* strata iacentia */
    TEXTURA_LAPIS_GRANUM,            /* granum minutum */
    TEXTURA_LAPIS_CLARITAS,          /* 0 obscurus .. 1 clarus */
    TEXTURA_LAPIS_CALOR,             /* 0 frigidus (caeruleus) ..
                                      * 1 calidus (arenaceus) */
    TEXTURA_LAPIS_MACULAE,           /* maculae lichenis */
    TEXTURA_LAPIS_NITOR              /* 0 hebes .. 1 politus */
} TexturaLapisParametrum;

nomen structura {
    i32 genus;      /* TEXTURA_GENITA_* */
    i32 latus;      /* pixela per latus: potentia binarii intra
                     * fines */
    i32 semen;
    f32 valores[TEXTURA_GENITA_PARAMETRA];  /* extra 0 .. 1 coguntur */
} TexturaGenitaPetitio;

nomen structura {
    Imago color;
    Imago normales;
    Imago physica;
} TexturaGenita;

nomen structura {
    constans character* titulus;      /* ASCII, sine spatiis */
    constans character* descriptio;   /* Anglice, pro tabella */
                   f32  initialis;
} TexturaGenitaParametrum;

/* titulus generis ("lapis"); NIHIL si genus ignotum */
constans character*
textura_genita_titulus (
    i32 genus);

/* genus ex titulo; -I si ignotum aut NIHIL */
s32
textura_genita_genus_invenire (
    constans character* titulus);

/* parametra generis (ordine indicum valorum); *numerus quot sint.
 * NIHIL et ZEPHYRUM si genus ignotum */
constans TexturaGenitaParametrum*
textura_genita_parametra (
    i32  genus,
    i32* numerus);

/* valores ordinarii generis, latus CCLVI, semen 0. Genus ignotum aut
 * petitio NIHIL: nihil fit */
vacuum
textura_genita_ordinaria (
                     i32  genus,
    TexturaGenitaPetitio* petitio);

/*
 * textura_genita_generare - tres imagines in piscina facere
 *
 * Redde: FALSUM si argumentum NIHIL, genus ignotum, latus non
 * potentia binarii aut extra fines, aut memoria deficit
 */
b32
textura_genita_generare (
    constans TexturaGenitaPetitio* petitio,
                          Piscina* piscina,
                    TexturaGenita* exitus);

#endif /* TEXTURA_GENITA_H */
