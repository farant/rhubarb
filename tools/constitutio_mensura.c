/* constitutio_mensura.c - pretium tabulae communis: lectio per ansam,
 * editio in memoria et cum actis, revocatio, onus X milium actorum,
 * tabula X milium recordorum. Tempus per clock().
 *
 * Usus: ./bin/aedilis tools/constitutio_mensura.c && bash
 *   build/aedilis/constitutio_mensura/struere.sh &&
 *   ./build/aedilis/constitutio_mensura/constitutio_mensura
 */
#include "latina.h"
#include "piscina.h"
#include "volumen.h"
#include "constitutio.h"
#include "constitutio_acta.h"
#include <stdio.h>
#include <string.h>
#include <time.h>

#define VALORES   500
#define LECTIONES 50000000
#define ACTA      10000
#define RECORDA   10000

interior duplex
_ms (
    clock_t initium)
{
    redde (duplex)(clock() - initium) * 1.0e3 / CLOCKS_PER_SEC;
}

interior chorda
_c (
    constans character* s)
{
    chorda c;

    c.datum    = (i8*)(memoriae_index)s;
    c.mensura  = (i32)strlen(s);
    redde c;
}

interior Constitutio*
_tabula (
    Piscina* p)
{
    ConstitutioDeclaratio  d[VALORES];
    ConstitutioDeclaratio  campi[VIII];
  ConstitutioGenusRecordi  g;
              Constitutio* t;
                character  tituli[VALORES][XVI];
                character  tituli_camporum[VIII][XVI];
                      i32  i;

    t = constitutio_creare(p);
    memset(d, ZEPHYRUM, magnitudo(d));
    memset(campi, ZEPHYRUM, magnitudo(campi));
    memset(&g, ZEPHYRUM, magnitudo(g));
    per (i = ZEPHYRUM; i < VALORES; i++)
    {
        sprintf(tituli[i], "m.v%u", (insignatus integer)i);
        d[i].titulus       = tituli[i];
        d[i].genus         = CONSTITUTIO_NUMERUS;
        d[i].praestitutum  = "0";
    }
    per (i = ZEPHYRUM; i < VIII; i++)
    {
        sprintf(tituli_camporum[i], "c%u", (insignatus integer)i);
        campi[i].titulus       = tituli_camporum[i];
        campi[i].genus         = CONSTITUTIO_NUMERUS;
        campi[i].praestitutum  = "0";
    }
    g.titulus   = "m.res";
    g.campi     = campi;
    g.camporum  = VIII;
    si (   !constitutio_modulum_instituere(t, "m", I, NIHIL)
        || !constitutio_valores_declarare(t, "m", d, VALORES, NIHIL)
        || !constitutio_genus_declarare(t, "m", &g, NIHIL))
    {
        redde NIHIL;
    }
    redde t;
}

interior vacuum
_editiones (
    Constitutio* t,
            i32  n)
{
    ConstitutioAuctor a;
            character titulus[XVI];
                  i32 i;

    a.auctor        = _c("Fran");
    a.additamentum  = _c("");
    per (i = ZEPHYRUM; i < n; i++)
    {
        sprintf(titulus, "m.v%u", (insignatus integer)(i % VALORES));
        a.tempus = (s64)i;
        si (!constitutio_ponere(t, CONSTITUTIO_MANUS, &a, titulus,
                constitutio_valor_numerus((s32)i + I), NIHIL))
        {
            imprimere("EDITIO RECUSATA\n");
        }
    }
}

s32
principale (vacuum)
{
              Piscina* p;
              Volumen* volumen;
          Constitutio* t;
      ConstitutioActa* acta;
      ConstitutioGrex* g;
    ConstitutioAuctor  a;
              clock_t  initium;
               duplex  tempus;
            character  id[XXXII];
            character  campus[XVI];
                  i32  ansae[VALORES];
                  i32  stratum;
                  i32  i;
                  i32  k;
        volatilis s32  vorago;
                  s32  summa;

    p = piscina_generare_dynamicum("constitutio_mensura", CCLVI * M);
    t = _tabula(p);
    si (!t)
    {
        redde I;
    }
    per (i = ZEPHYRUM; i < VALORES; i++)
    {
        sprintf(campus, "m.v%u", (insignatus integer)i);
        ansae[i] = constitutio_ansa(t, campus, CONSTITUTIO_NUMERUS,
            NIHIL);
    }
    initium  = clock();
    summa    = ZEPHYRUM;
    per (i = ZEPHYRUM; i < LECTIONES; i++)
    {
        summa ^= constitutio_numerus(t, ansae[i % VALORES]);
    }
    vorago  = summa;
    (vacuum)vorago;
    tempus  = _ms(initium);
    imprimere("lectio per ansam:        %8.2f ns (cum ansula)\n",
        tempus * 1.0e6 / LECTIONES);
    initium = clock();
    _editiones(t, ACTA);
    imprimere("editio in memoria:       %8.2f us\n",
        _ms(initium) * 1.0e3 / ACTA);
    constitutio_destruere(t);

    /* cum actis */
    t        = _tabula(p);
    volumen  = volumen_temporarium(p, "constitutio_mensura");
    acta     = constitutio_acta_aperire(t, CONSTITUTIO_MANUS, volumen,
        NIHIL, p, NIHIL);
    si (!acta)
    {
        redde I;
    }
    initium = clock();
    _editiones(t, ACTA);
    imprimere("editio cum actis:        %8.2f us (checkpoints inclusis)"
        "\n", _ms(initium) * 1.0e3 / ACTA);
    initium = clock();
    per (i = ZEPHYRUM; i < X; i++)
    {
        (vacuum)constitutio_acta_revocare(acta);
    }
    imprimere("revocatio (X milia):     %8.2f ms\n", _ms(initium) / X);
    initium = clock();
    per (i = ZEPHYRUM; i < X; i++)
    {
        (vacuum)constitutio_acta_reficere(acta);
    }
    imprimere("refectio:                %8.2f ms\n", _ms(initium) / X);
    constitutio_acta_claudere(acta);
    initium  = clock();
    acta     = constitutio_acta_aperire(t, CONSTITUTIO_MANUS, volumen,
        NIHIL, p, NIHIL);
    imprimere("onus X milium actorum:   %8.2f ms (cum checkpoint), "
        "%u acta\n", _ms(initium),
        (insignatus integer)constitutio_acta_numerus(acta));
    initium  = clock();
    i        = (i32)constitutio_acta_probare(acta, NIHIL);
    imprimere("onus ex nihilo:          %8.2f ms (sana: %u)\n",
        _ms(initium), (insignatus integer)i);
    constitutio_acta_claudere(acta);
    volumen_claudere(volumen);
    constitutio_destruere(t);

    /* recorda */
    t        = _tabula(p);
    stratum  = constitutio_stratum_generatoris(t, "m", NIHIL);
    initium  = clock();
    constitutio_fasciculum_incipere(t);
    per (i = ZEPHYRUM; i < RECORDA; i++)
    {
        sprintf(id, "m:r:%u", (insignatus integer)i);
        (vacuum)constitutio_strato_recordum_addere(t, stratum, "m.res",
            _c(id), NIHIL);
        per (k = ZEPHYRUM; k < VIII; k++)
        {
            sprintf(campus, "c%u", (insignatus integer)k);
            (vacuum)constitutio_strato_campum_ponere(t, stratum,
                "m.res", _c(id), campus,
                constitutio_valor_numerus((s32)(i + k)), NIHIL);
        }
    }
    constitutio_fasciculum_finire(t);
    imprimere("X milia recorda, VIII campi: %8.2f ms, %u nexus\n",
        _ms(initium), (insignatus integer)constitutio_census(t).nexus);
    a.auctor        = _c("Fran");
    a.additamentum  = _c("");
    a.tempus        = I;
    initium         = clock();
    per (i = ZEPHYRUM; i < M; i++)
    {
        sprintf(id, "m:r:%u", (insignatus integer)(i * VII));
        g = constitutio_gregem_incipere(t, CONSTITUTIO_MANUS, &a, p);
        constitutio_grex_campum_ponere(g, _c(id), "c3",
            constitutio_valor_numerus(-5));
        (vacuum)constitutio_gregem_committere(g, NIHIL);
    }
    imprimere("editio campi in ea:      %8.2f us\n",
        _ms(initium) * 1.0e3 / M);
    initium = clock();
    i       = xar_numerus(constitutio_recorda(t, constitutio_genus(t,
        "m.res", NIHIL), p));
    imprimere("enumeratio per id:       %8.2f ms (%u)\n", _ms(initium),
        (insignatus integer)i);
    initium = clock();
    constitutio_stratum_vacare(t, stratum);
    imprimere("stratum vacatum:         %8.2f ms\n", _ms(initium));
    constitutio_destruere(t);
    piscina_destruere(p);
    redde ZEPHYRUM;
}
