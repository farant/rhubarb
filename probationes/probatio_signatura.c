/* probatio_signatura.c - signatura cursus: eadem idem dant, differentia
 * in parte sua et in summa apparet */
#include "latina.h"
#include "credo.h"
#include "signatura.h"
#include <stdio.h>
#include <string.h>

hic_manens constans character* constans PARTES[] = { "a", "b" };

/* quadra tria; @mutatum: quadrum cuius pars b alia est (ultra:
 * nullum) */
interior vacuum
_cursus (
    Signatura* s,
          i32  mutatum)
{
    i32 k;

    signatura_incipere(s, PARTES, II);
    per (k = ZEPHYRUM; k < III; k++)
    {
        i32 a = k * VII;
        i32 b = k == mutatum ? C : k;

        signatura_quadrum_incipere(s);
        signatura_addere(s, ZEPHYRUM, &a, magnitudo(a));
        signatura_addere(s, I, &b, magnitudo(b));
        signatura_quadrum_claudere(s);
    }
}

interior vacuum
_sectio_cursus (
    CredoContextus* c)
{
    Signatura a;
    Signatura b;

    (vacuum)c;
    CREDO_GRADUS("cursus idem");
    _cursus(&a, C);
    _cursus(&b, C);
    CREDO_AEQUALIS_I32(a.quadra, III);
    CREDO_AEQUALIS_I32(a.summa, b.summa);

    CREDO_GRADUS("quadrum medium: partes ultimae eaedem, summa non");
    _cursus(&b, I);
    CREDO_AEQUALIS_I32(a.friationes[ZEPHYRUM], b.friationes[ZEPHYRUM]);
    CREDO_AEQUALIS_I32(a.friationes[I], b.friationes[I]);
    CREDO_VERUM(a.summa != b.summa);

    CREDO_GRADUS("quadrum ultimum: pars b sola");
    _cursus(&b, II);
    CREDO_AEQUALIS_I32(a.friationes[ZEPHYRUM], b.friationes[ZEPHYRUM]);
    CREDO_VERUM(a.friationes[I] != b.friationes[I]);
    CREDO_VERUM(a.summa != b.summa);
}

interior vacuum
_sectio_friatio (
    CredoContextus* c)
{
    Signatura a;
    Signatura b;

    (vacuum)c;
    CREDO_GRADUS("FNV-1a: valores noti, etiam per partes additi");
    signatura_incipere(&a, PARTES, II);
    signatura_addere(&a, ZEPHYRUM, "a", I);
    CREDO_AEQUALIS_I32(a.friationes[ZEPHYRUM], 0xE40C292Cu);
    signatura_quadrum_incipere(&a);
    signatura_addere(&a, ZEPHYRUM, "foo", III);
    signatura_addere(&a, ZEPHYRUM, "bar", III);
    CREDO_AEQUALIS_I32(a.friationes[ZEPHYRUM], 0xBF9CF968u);

    CREDO_GRADUS("pars ignota et datum NIHIL nihil mutant");
    b = a;
    signatura_addere(&a, II, "x", I);
    signatura_addere(&a, C, "x", I);
    signatura_addere(&a, I, NIHIL, IV);
    CREDO_VERUM(memcmp(&a, &b, magnitudo(a)) == ZEPHYRUM);
}

interior vacuum
_sectio_linea (
    CredoContextus* c)
{
    hic_manens constans character* constans LONGI[] = {
        "abcdefghijklmnopqrstuvwxyz", "b", "c", "d", "e", "f", "g",
        "h", "i" };
    Signatura s;
    character linea[SIGNATURAE_LINEA];
    character exspectata[SIGNATURAE_LINEA];

    (vacuum)c;
    CREDO_GRADUS("forma lineae");
    _cursus(&s, C);
    CREDO_VERUM(signatura_scribere(&s, linea, magnitudo(linea)));
    sprintf(exspectata, "quadrum 3 a %08lX b %08lX summa %08lX",
        (insignatus longus)s.friationes[ZEPHYRUM],
        (insignatus longus)s.friationes[I],
        (insignatus longus)s.summa);
    CREDO_LITERAE_AEQUALES(linea, exspectata);

    CREDO_GRADUS("capacitas minor recusatur");
    CREDO_FALSUM(signatura_scribere(&s, linea, C));
    CREDO_LITERAE_AEQUALES(linea, "");

    CREDO_GRADUS("partes nimis multae et titulus longus deciduntur");
    signatura_incipere(&s, LONGI, IX);
    CREDO_AEQUALIS_I32(s.partium, SIGNATURAE_PARTES);
    CREDO_VERUM(signatura_scribere(&s, linea, magnitudo(linea)));
    CREDO_VERUM(strstr(linea, "abcdefghijklmnopqrstuvwx ") != NIHIL);
    CREDO_VERUM(strstr(linea, " h ") != NIHIL);
    CREDO_VERUM(strstr(linea, " i ") == NIHIL);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "cursus", _sectio_cursus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "friatio", _sectio_friatio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "linea", _sectio_linea, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("signatura", SECTIONES);
}
