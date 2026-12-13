/* horologium_instrumentum.c - vide horologium_instrumentum.h */
#include "horologium_instrumentum.h"
#include <string.h>

#define DIGITI_INTEGRI_MAXIMI  XI
#define DIGITI_FRACTIONIS      VI
#define MICROSECUNDAE_PER_SECUNDAM     ((s64)M * (s64)M)

b32
horologium_numerum_legere (
    constans character* textus,
                   s64* valor)
{
    constans character* cursor;
                   s64  integra;
                   s64  fractio;
               integer  digiti_integri;
               integer  digiti_fractionis;
                   b32  negativus;

    si (textus == NIHIL || valor == NIHIL)
    {
        redde FALSUM;
    }
    cursor     = textus;
    negativus  = FALSUM;
    si (*cursor == '-' || *cursor == '+')
    {
        negativus = (*cursor == '-');
        cursor++;
    }
    integra         = ZEPHYRUM;
    digiti_integri  = ZEPHYRUM;
    dum (*cursor >= '0' && *cursor <= '9')
    {
        si (digiti_integri >= DIGITI_INTEGRI_MAXIMI)
        {
            redde FALSUM;
        }
        integra = integra * (s64)X + (s64)(*cursor - '0');
        digiti_integri++;
        cursor++;
    }
    fractio            = ZEPHYRUM;
    digiti_fractionis  = ZEPHYRUM;
    si (*cursor == '.')
    {
        cursor++;
        dum (*cursor >= '0' && *cursor <= '9')
        {
            si (digiti_fractionis < DIGITI_FRACTIONIS)
            {
                fractio = fractio * (s64)X + (s64)(*cursor - '0');
            }
            digiti_fractionis++;
            cursor++;
        }
    }
    si (   *cursor != '\0' || (digiti_integri == ZEPHYRUM
                            && digiti_fractionis == ZEPHYRUM))
    {
        redde FALSUM;
    }
    dum (digiti_fractionis < DIGITI_FRACTIONIS)
    {
        fractio *= (s64)X;
        digiti_fractionis++;
    }
    *valor = integra * MICROSECUNDAE_PER_SECUNDAM + fractio;
    si (negativus)
    {
        *valor = -*valor;
    }
    redde VERUM;
}

/* digitos numeri non negativi scribit; reddit longitudinem */
interior integer
_digitos_scribere (
          s64  valor,
      integer  latitudo,
    character* alveus)
{
    character inversi[XXXII];
      integer numerus;
      integer index;

    numerus = ZEPHYRUM;
    fac
    {
        inversi[numerus++] =
            (character)('0' + (integer)(valor % (s64)X));
        valor /= (s64)X;
    } dum (valor > ZEPHYRUM && numerus < XXXII);
    dum (numerus < latitudo && numerus < XXXII)
    {
        inversi[numerus++] = '0';
    }
    per (index = ZEPHYRUM; index < numerus; index++)
    {
        alveus[index] = inversi[numerus - I - index];
    }
    redde numerus;
}

vacuum
horologium_numerum_scribere (
          s64  valor,
      integer  decimales,
    character* alveus)
{
    integer locus;
    integer gradus;
        s64 fractio;

    si (decimales < ZEPHYRUM)
    {
        decimales = ZEPHYRUM;
    }
    si (decimales > DIGITI_FRACTIONIS)
    {
        decimales = DIGITI_FRACTIONIS;
    }
    locus = ZEPHYRUM;
    si (valor < ZEPHYRUM)
    {
        valor            = -valor;
        alveus[locus++]  = '-';
    }
    locus += _digitos_scribere(valor / MICROSECUNDAE_PER_SECUNDAM, I,
        alveus + locus);
    si (decimales > ZEPHYRUM)
    {
        fractio = valor % MICROSECUNDAE_PER_SECUNDAM;
        per (gradus = decimales; gradus < DIGITI_FRACTIONIS; gradus++)
        {
            fractio /= (s64)X;
        }
        alveus[locus++] = '.';
        locus += _digitos_scribere(fractio, decimales, alveus + locus);
    }
    alveus[locus] = '\0';
}

interior s32
_usus (
    constans character** causa,
    constans character*  nuntius)
{
    *causa = nuntius;
    redde HOROLOGIUM_INSTRUMENTUM_USUS;
}

/* textum scriptum linea nova finit */
interior vacuum
_lineam_finire (
    character* exitus)
{
    memoriae_index longitudo;

    longitudo              = strlen(exitus);
    exitus[longitudo]      = '\n';
    exitus[longitudo + I]  = '\0';
}

interior s32
_nunc (
                        integer   numerus,
    constans character* constans* verba,
                            s64   tempus_nunc,
                      character*  exitus,
            constans character**  causa)
{
    si (numerus == I)
    {
        horologium_numerum_scribere(tempus_nunc, DIGITI_FRACTIONIS,
            exitus);
        _lineam_finire(exitus);
        redde HOROLOGIUM_INSTRUMENTUM_BENE;
    }
    si (numerus == II && strcmp(verba[I], "-ms") == ZEPHYRUM)
    {
        /* millisecundae integrae: valor / M, sine fractione */
        horologium_numerum_scribere((tempus_nunc / (s64)M)
            * MICROSECUNDAE_PER_SECUNDAM, ZEPHYRUM, exitus);
        _lineam_finire(exitus);
        redde HOROLOGIUM_INSTRUMENTUM_BENE;
    }
    redde _usus(causa, "nunc: argumenta non apta");
}

interior s32
_differentia (
                        integer   numerus,
    constans character* constans* verba,
                      character*  exitus,
            constans character**  causa)
{
    integer index;
        s64 summa;
        s64 valor;

    si (numerus < III)
    {
        redde _usus(causa, "differentia: duo numeri saltem");
    }
    si (!horologium_numerum_legere(verba[I], &summa))
    {
        redde _usus(causa, "differentia: numerus malus");
    }
    per (index = II; index < numerus; index++)
    {
        si (!horologium_numerum_legere(verba[index], &valor))
        {
            redde _usus(causa, "differentia: numerus malus");
        }
        summa -= valor;
    }
    horologium_numerum_scribere(summa, DIGITI_FRACTIONIS, exitus);
    _lineam_finire(exitus);
    redde HOROLOGIUM_INSTRUMENTUM_BENE;
}

interior s32
_minor (
                        integer   numerus,
    constans character* constans* verba,
            constans character**  causa)
{
    s64 sinister;
    s64 dexter;

    si (numerus != III)
    {
        redde _usus(causa, "minor: duo numeri");
    }
    si (   !horologium_numerum_legere(verba[I], &sinister)
        || !horologium_numerum_legere(verba[II], &dexter))
    {
        redde _usus(causa, "minor: numerus malus");
    }
    redde sinister < dexter ? HOROLOGIUM_INSTRUMENTUM_BENE
                            : HOROLOGIUM_INSTRUMENTUM_NON;
}

interior s32
_quotiens (
                        integer   numerus,
    constans character* constans* verba,
                      character*  exitus,
            constans character**  causa)
{
    integer decimales;
    integer gradus;
        s64 dividendus;
        s64 divisor;
        s64 quotus;
        s64 residuum;
        b32 negativus;

    si (numerus != III && numerus != IV)
    {
        redde _usus(causa, "quotiens: duo numeri et digiti");
    }
    si (   !horologium_numerum_legere(verba[I], &dividendus)
        || !horologium_numerum_legere(verba[II], &divisor))
    {
        redde _usus(causa, "quotiens: numerus malus");
    }
    si (divisor == ZEPHYRUM)
    {
        redde _usus(causa, "quotiens: divisor zephyrum");
    }
    decimales = I;
    si (numerus == IV)
    {
        si (   verba[III][ZEPHYRUM] < '0' || verba[III][ZEPHYRUM] > '6'
            || verba[III][I] != '\0')
        {
            redde _usus(causa, "quotiens: digiti 0..6");
        }
        decimales = (integer)(verba[III][ZEPHYRUM] - '0');
    }
    negativus = (dividendus < ZEPHYRUM) != (divisor < ZEPHYRUM);
    si (dividendus < ZEPHYRUM)
    {
        dividendus = -dividendus;
    }
    si (divisor < ZEPHYRUM)
    {
        divisor = -divisor;
    }
    /* divisio longa: quotus in microsecundis, digitus post digitum
     * (residuum < divisor < 10^17, ergo residuum * X in s64 manet) */
    quotus    = (dividendus / divisor) * MICROSECUNDAE_PER_SECUNDAM;
    residuum  = dividendus % divisor;
    per (gradus = ZEPHYRUM; gradus < DIGITI_FRACTIONIS; gradus++)
    {
            s64 pondus;
        integer reliqui;

        residuum  *= (s64)X;
        pondus    = I;
        per (reliqui = gradus + I; reliqui < DIGITI_FRACTIONIS;
             reliqui++)
        {
            pondus *= (s64)X;
        }
        quotus    += (residuum / divisor) * pondus;
        residuum  = residuum % divisor;
    }
    /* signum solum si quid scribendum manet: "-0.0" non scribitur */
    horologium_numerum_scribere(quotus, decimales, exitus);
    si (negativus && strspn(exitus, "0.") != strlen(exitus))
    {
        memmove(exitus + I, exitus, strlen(exitus) + I);
        exitus[ZEPHYRUM] = '-';
    }
    _lineam_finire(exitus);
    redde HOROLOGIUM_INSTRUMENTUM_BENE;
}

s32
horologium_instrumentum_exsequi (
                        integer   numerus,
    constans character* constans* verba,
                            s64   tempus_nunc,
                      character*  exitus,
            constans character**  causa)
{
    exitus[ZEPHYRUM]  = '\0';
    *causa            = NIHIL;
    si (numerus < I)
    {
        redde _usus(causa, "verbum deest");
    }
    si (strcmp(verba[ZEPHYRUM], "nunc") == ZEPHYRUM)
    {
        redde _nunc(numerus, verba, tempus_nunc, exitus, causa);
    }
    si (strcmp(verba[ZEPHYRUM], "differentia") == ZEPHYRUM)
    {
        redde _differentia(numerus, verba, exitus, causa);
    }
    si (strcmp(verba[ZEPHYRUM], "minor") == ZEPHYRUM)
    {
        redde _minor(numerus, verba, causa);
    }
    si (strcmp(verba[ZEPHYRUM], "quotiens") == ZEPHYRUM)
    {
        redde _quotiens(numerus, verba, exitus, causa);
    }
    redde _usus(causa, "verbum ignotum");
}
