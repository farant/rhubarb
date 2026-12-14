/* horologium.c - bin/horologium: tempus nunc et arithmetica
 * intervallorum (horologium_instrumentum.h). Locum 'perl
 * -MTime::HiRes' et 'bc' in scriptis suitarum tenet - instrumentum
 * domus, ne scripta ab instrumentis externis pendeant.
 *
 *   bin/horologium nunc [-ms]
 *   bin/horologium differentia A B...
 *   bin/horologium minor A B          (exitus 0 si A < B, I si non)
 *   bin/horologium quotiens A B [N]
 *
 * 'nunc' horologium MONOTONUM legit (fenestra_tempus: pulsus per
 * frequentiam), ab initio arbitrario: ad INTERVALLA valet, tempus
 * civile non est. Horologium systematis totius est, ergo valores a
 * processibus diversis lecti inter se conferri possunt.
 *
 * Exitus: 0 bene; I 'minor' negat; II usus.
 *
 * Aedificatio: ./tools/horologium_struere.sh -> bin/horologium. */
/* plagula provenientiae (fabrica T7): '-provenientia' respondetur */
/* <aedilis obiectum="build/fabrica/provenientia/horologium.c"/> */
#include "latina.h"
#include "fenestra_tempus.h"
#include "horologium_instrumentum.h"
#include "provenientia.h"
#include <stdio.h>
#include <string.h>

externus constans ProvenientiaRelatio provenientia_horologium;

/* pulsus -> microsecundae, integris solis (residuum * 10^6 in i64
 * manet dum frequentia < 10^12) */
interior s64
_tempus_nunc (vacuum)
{
    i64 pulsus;
    i64 frequentia;
    i64 valor;

    pulsus      = fenestra_tempus_obtinere_pulsus();
    frequentia  = (i64)fenestra_tempus_obtinere_frequentiam();
    si (frequentia == ZEPHYRUM)
    {
        redde ZEPHYRUM;
    }
    valor = (pulsus / frequentia) * (i64)M * (i64)M
          + ((pulsus % frequentia) * (i64)M * (i64)M) / frequentia;
    redde (s64)valor;
}

s32
principale (
      integer   argc,
    character** argv)
{
    constans character* causa;
             character  exitus[HOROLOGIUM_EXITUS_MAXIMUS];
                   s32  status;
        memoriae_index  longitudo;

    si (provenientia_respondere((s32)argc, argv,
            &provenientia_horologium))
    {
        redde ZEPHYRUM;
    }
    status = horologium_instrumentum_exsequi(argc - I,
        (constans character* constans*)(argv + I), _tempus_nunc(),
        exitus, &causa);
    si (status == HOROLOGIUM_INSTRUMENTUM_USUS)
    {
        fprintf(stderr, "horologium: %s\n"
            "usus: horologium nunc [-ms]\n"
            "      horologium differentia A B...\n"
            "      horologium minor A B\n"
            "      horologium quotiens A B [N]\n",
            causa != NIHIL ? causa : "usus");
        redde status;
    }
    longitudo = strlen(exitus);
    si (   longitudo > ZEPHYRUM
        && fwrite(exitus, (memoriae_index)I, longitudo, stdout)
           != longitudo)
    {
        fprintf(stderr, "horologium: emissio defecit\n");
        redde HOROLOGIUM_INSTRUMENTUM_USUS;
    }
    redde status;
}
