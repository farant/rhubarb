/* json.c - bin/json: valorem ex JSON legere, objectum condere
 * (json_instrumentum.h). Locum 'jq' in uncis tenet - instrumentum
 * domus, ne unci ab instrumento externo pendeant.
 *
 *   bin/json legere <via> [-ordinarium <textus>]   < introitus
 *   bin/json condere <clavis=valor>...
 *
 * 'legere' JSON totum ex introitu ordinario legit (usque ad
 * JSON_INTROITUS_MAXIMUS). Exitus: 0 bene; I defectus (JSON
 * invalidum, par malum, introitus nimis magnus); II usus.
 *
 * Aedificatio: ./tools/json_struere.sh -> bin/json. */
/* plagula provenientiae (fabrica T7): '-provenientia' respondetur */
/* <aedilis obiectum="build/fabrica/provenientia/json.c"/> */
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "json_instrumentum.h"
#include "provenientia.h"
#include <stdio.h>
#include <string.h>

#define JSON_INTROITUS_MAXIMUS  ((memoriae_index)(XVI * MXXIV * MXXIV))

externus constans ProvenientiaRelatio provenientia_json;

interior vacuum
_usus (vacuum)
{
    fprintf(stderr,
        "usus: json legere <via> [-ordinarium <textus>]  < introitus\n"
        "      json condere <clavis=valor>...\n");
}

/* introitus totus; FALSUM si limes exceditur */
interior b32
_introitum_legere (
     chorda* introitus,
    Piscina* piscina)
{
         character* alveus;
    memoriae_index  n;
    memoriae_index  r;

    alveus = (character*)piscina_allocare(piscina,
        JSON_INTROITUS_MAXIMUS + I);
    si (alveus == NIHIL)
    {
        redde FALSUM;
    }
    n = ZEPHYRUM;
    dum (n < JSON_INTROITUS_MAXIMUS + I)
    {
        r = fread(alveus + n, (memoriae_index)I,
            JSON_INTROITUS_MAXIMUS + I - n, stdin);
        si (r == ZEPHYRUM)
        {
            frange;
        }
        n += r;
    }
    si (n > JSON_INTROITUS_MAXIMUS)
    {
        redde FALSUM;
    }
    introitus->datum    = (i8*)alveus;
    introitus->mensura  = (i32)n;
    redde VERUM;
}

interior s32
_finire (
                   s32  status,
                chorda  exitus,
                chorda  causa,
    constans character* verbum,
               Piscina* piscina)
{
    si (status != JSON_INSTRUMENTUM_BENE)
    {
        fprintf(stderr, "json %s: %.*s\n", verbum,
            (integer)causa.mensura,
            (constans character*)causa.datum);
    }
    alioquin si (   exitus.mensura > ZEPHYRUM
                 && fwrite(exitus.datum, (memoriae_index)I,
                        (memoriae_index)exitus.mensura, stdout)
                    != (memoriae_index)exitus.mensura)
    {
        fprintf(stderr, "json %s: emissio defecit\n", verbum);
        status = JSON_INSTRUMENTUM_DEFECTUS;
    }
    piscina_destruere(piscina);
    redde status;
}

s32
principale (
      integer   argc,
    character** argv)
{
    Piscina* piscina;
     chorda  exitus;
     chorda  causa;
        s32  status;

    si (provenientia_respondere((s32)argc, argv, &provenientia_json))
    {
        redde ZEPHYRUM;
    }
    si (argc < II)
    {
        _usus();
        redde JSON_INSTRUMENTUM_USUS;
    }
    si (strcmp(argv[I], "legere") == ZEPHYRUM)
    {
        constans character* ordinarium;
                    chorda  introitus;

        ordinarium = NIHIL;
        si (argc == V && strcmp(argv[III], "-ordinarium") == ZEPHYRUM)
        {
            ordinarium = argv[IV];
        }
        alioquin si (argc != III)
        {
            _usus();
            redde JSON_INSTRUMENTUM_USUS;
        }
        piscina = piscina_generare_dynamicum("json",
            (memoriae_index)(LXIV * MXXIV));
        si (!_introitum_legere(&introitus, piscina))
        {
            fprintf(stderr, "json legere: introitus nimis magnus\n");
            piscina_destruere(piscina);
            redde JSON_INSTRUMENTUM_DEFECTUS;
        }
        status = json_instrumentum_legere(introitus, argv[II],
            ordinarium, &exitus, &causa, piscina);
        redde _finire(status, exitus, causa, "legere", piscina);
    }
    si (strcmp(argv[I], "condere") == ZEPHYRUM)
    {
        piscina = piscina_generare_dynamicum("json",
            (memoriae_index)(LXIV * MXXIV));
        status = json_instrumentum_condere(argc - II,
            (constans character* constans*)(argv + II), &exitus,
            &causa, piscina);
        redde _finire(status, exitus, causa, "condere", piscina);
    }
    _usus();
    redde JSON_INSTRUMENTUM_USUS;
}
