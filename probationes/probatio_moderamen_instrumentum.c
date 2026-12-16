/* probatio_moderamen_instrumentum.c - pars pura instrumenti
 * (moderamen_instrumentum.h)
 *
 * linea: quid pro notitia quaque imprimatur. signa: signa stabilia
 * numeris parvis substituta. tempora: tempora a nihilo.
 */
#include "latina.h"
#include "piscina.h"
#include "xar.h"
#include "moderamen.h"
#include "moderamen_introitus.h"
#include "moderamen_instrumentum.h"
#include "credo.h"
#include <string.h>

interior i32
_bit (
    i32 bulla)
{
    redde (i32)I << bulla;
}

interior ModeramenNotitia
_notitia (
    ModeramenNotitiaGenus genus,
                      i32 sedes,
                      s64 tempus)
{
    ModeramenNotitia n;

    memset(&n, ZEPHYRUM, magnitudo(n));
    n.genus      = genus;
    n.sedes      = sedes;
    n.tempus_ms  = tempus;
    redde n;
}

interior ModeramenIdentitas
_identitas (
      ModeramenFamilia  familia,
    constans character* titulus)
{
    ModeramenIdentitas id;

    memset(&id, ZEPHYRUM, magnitudo(id));
    id.familia           = familia;
    id.tituli_longitudo  = (i32)strlen(titulus);
    memcpy(id.titulus, titulus, strlen(titulus));
    redde id;
}

interior ModeramenCaptum*
_addere (
                      Xar* capta,
    ModeramenNotitiaGenus  genus,
                      s64  tempus)
{
    ModeramenCaptum* c = (ModeramenCaptum*)xar_addere(capta);

    memset(c, ZEPHYRUM, magnitudo(*c));
    c->genus      = genus;
    c->tempus_ms  = tempus;
    redde c;
}

interior ModeramenCaptum*
_signare (
    ModeramenCaptum* c,
                i64  signum)
{
    c->identitas.signum_adest  = VERUM;
    c->identitas.signum        = signum;
    redde c;
}

interior ModeramenCaptum*
_captum (
    Xar* capta,
    i32  k)
{
    redde (ModeramenCaptum*)xar_obtinere(capta, k);
}

interior vacuum
_sectio_linea (
    CredoContextus* c)
{
      ModeramenNotitia n;
    ModeramenIdentitas id;
             character linea[MODERAMEN_LINEA_MAXIMA];
                   i32 longitudo;
                   i32 k;

    (vacuum)c;
    /* conexa: familia et titulus; tempus minus initium */
    n          = _notitia(MODERAMEN_NOTITIA_CONEXA, ZEPHYRUM,
        (s64)6332);
    id         = _identitas(MODERAMEN_FAMILIA_XBOX, "Xbox One");
    longitudo  = moderamen_instrumentum_linea(&n, &id, (s64)5000,
        linea);
    CREDO_VERUM (strcmp(linea,
        "[  1332] sedes 0 CONEXA xbox 'Xbox One'") == ZEPHYRUM);
    CREDO_AEQUALIS_I32 (longitudo, (i32)strlen(linea));
    /* lectio conexae non imprimitur */
    n.lectio.bullae = _bit(MODERAMEN_BULLA_INFERA);
    (vacuum)moderamen_instrumentum_linea(&n, &id, (s64)5000, linea);
    CREDO_VERUM (strcmp(linea,
        "[  1332] sedes 0 CONEXA xbox 'Xbox One'") == ZEPHYRUM);
    /* familiae omnes; sedes alia */
    n   = _notitia(MODERAMEN_NOTITIA_CONEXA, III, (s64)ZEPHYRUM);
    id  = _identitas(MODERAMEN_FAMILIA_PLAYSTATION, "p");
    (vacuum)moderamen_instrumentum_linea(&n, &id, (s64)ZEPHYRUM,
        linea);
    CREDO_VERUM (strcmp(linea,
        "[     0] sedes 3 CONEXA playstation 'p'") == ZEPHYRUM);
    id = _identitas(MODERAMEN_FAMILIA_NINTENDO, "p");
    (vacuum)moderamen_instrumentum_linea(&n, &id, (s64)ZEPHYRUM,
        linea);
    CREDO_VERUM (strcmp(linea,
        "[     0] sedes 3 CONEXA nintendo 'p'") == ZEPHYRUM);
    id = _identitas(MODERAMEN_FAMILIA_ALIA, "p");
    (vacuum)moderamen_instrumentum_linea(&n, &id, (s64)ZEPHYRUM,
        linea);
    CREDO_VERUM (strcmp(linea,
        "[     0] sedes 3 CONEXA alia 'p'") == ZEPHYRUM);
    id = _identitas(MODERAMEN_FAMILIA_IGNOTA, "p");
    (vacuum)moderamen_instrumentum_linea(&n, &id, (s64)ZEPHYRUM,
        linea);
    CREDO_VERUM (strcmp(linea,
        "[     0] sedes 3 CONEXA ignota 'p'") == ZEPHYRUM);
    /* familia extra enumerationem: ignota */
    id.familia = (ModeramenFamilia)XCIX;
    (vacuum)moderamen_instrumentum_linea(&n, &id, (s64)ZEPHYRUM,
        linea);
    CREDO_VERUM (strcmp(linea,
        "[     0] sedes 3 CONEXA ignota 'p'") == ZEPHYRUM);
    /* titulus vacuus: familia sola */
    id = _identitas(MODERAMEN_FAMILIA_XBOX, "");
    (vacuum)moderamen_instrumentum_linea(&n, &id, (s64)ZEPHYRUM,
        linea);
    CREDO_VERUM (strcmp(linea,
        "[     0] sedes 3 CONEXA xbox") == ZEPHYRUM);
    /* identitas NIHIL: verbum solum */
    longitudo = moderamen_instrumentum_linea(&n, NIHIL,
        (s64)ZEPHYRUM, linea);
    CREDO_VERUM (strcmp(linea, "[     0] sedes 3 CONEXA")
        == ZEPHYRUM);
    CREDO_AEQUALIS_I32 (longitudo, (i32)strlen(linea));
    /* signa regiminis in titulo '?' fiunt; octeti alti manent */
    id = _identitas(MODERAMEN_FAMILIA_ALIA,
        "a\nb\x1f" "c\x7f" "d\xc3\xa9 e");
    (vacuum)moderamen_instrumentum_linea(&n, &id, (s64)ZEPHYRUM,
        linea);
    CREDO_VERUM (strcmp(linea,
        "[     0] sedes 3 CONEXA alia 'a?b?c?d\xc3\xa9 e'")
        == ZEPHYRUM);
    /* titulus plenus LXIV octetorum sine NUL */
    id = _identitas(MODERAMEN_FAMILIA_ALIA, "");
    memset(id.titulus, 'z', MODERAMEN_TITULI_MAXIMI);
    id.tituli_longitudo = MODERAMEN_TITULI_MAXIMI;
    longitudo = moderamen_instrumentum_linea(&n, &id, (s64)ZEPHYRUM,
        linea);
    CREDO_AEQUALIS_I32 (longitudo, (i32)strlen(
        "[     0] sedes 3 CONEXA alia ''") + MODERAMEN_TITULI_MAXIMI);
    CREDO_VERUM (linea[longitudo - I] == '\'');
    CREDO_VERUM (linea[longitudo - II] == 'z');
    /* tituli longitudo mendax (ultra maximum): ad maximum secatur */
    id.tituli_longitudo = M;
    CREDO_AEQUALIS_I32 (moderamen_instrumentum_linea(&n, &id,
        (s64)ZEPHYRUM, linea), longitudo);

    /* seiuncta */
    n = _notitia(MODERAMEN_NOTITIA_SEIUNCTA, I, (s64)16495);
    longitudo = moderamen_instrumentum_linea(&n, NIHIL,
        (s64)ZEPHYRUM, linea);
    CREDO_VERUM (strcmp(linea, "[ 16495] sedes 1 SEIUNCTA")
        == ZEPHYRUM);
    CREDO_AEQUALIS_I32 (longitudo, (i32)strlen(linea));
    /* identitas in seiuncta neglegitur */
    id = _identitas(MODERAMEN_FAMILIA_XBOX, "p");
    (vacuum)moderamen_instrumentum_linea(&n, &id, (s64)ZEPHYRUM,
        linea);
    CREDO_VERUM (strcmp(linea, "[ 16495] sedes 1 SEIUNCTA")
        == ZEPHYRUM);

    /* mutata: nulla bulla */
    n = _notitia(MODERAMEN_NOTITIA_MUTATA, ZEPHYRUM, (s64)1469);
    longitudo = moderamen_instrumentum_linea(&n, NIHIL,
        (s64)ZEPHYRUM, linea);
    CREDO_VERUM (strcmp(linea,
        "[  1469] sedes 0 -                 S      0      0"
        "  D      0      0  T   0   0") == ZEPHYRUM);
    CREDO_AEQUALIS_I32 (longitudo, (i32)strlen(linea));
    /* mutata: bullae duae, axes extremi, trahentes */
    n.lectio.bullae            = _bit(MODERAMEN_BULLA_INFERA)
        | _bit(MODERAMEN_BULLA_TRAHENS_DEXTER);
    n.lectio.sinister_x        = (s16)-32767;
    n.lectio.sinister_y        = (s16)32767;
    n.lectio.dexter_x          = (s16)-5;
    n.lectio.dexter_y          = (s16)1234;
    n.lectio.trahens_sinister  = (i8)VII;
    n.lectio.trahens_dexter    = (i8)CCLV;
    longitudo = moderamen_instrumentum_linea(&n, NIHIL,
        (s64)ZEPHYRUM, linea);
    CREDO_VERUM (strcmp(linea,
        "[  1469] sedes 0 A+TD              S -32767  32767"
        "  D     -5   1234  T   7 255") == ZEPHYRUM);
    CREDO_AEQUALIS_I32 (longitudo, (i32)strlen(linea));
    /* identitas in mutata neglegitur */
    (vacuum)moderamen_instrumentum_linea(&n, &id, (s64)ZEPHYRUM,
        linea);
    CREDO_VERUM (strncmp(linea, "[  1469] sedes 0 A+TD   ", XXIV)
        == ZEPHYRUM);
    /* nomina omnia ordine bullarum; campus longior non secatur */
    memset(&n.lectio, ZEPHYRUM, magnitudo(n.lectio));
    n.lectio.bullae = _bit(MODERAMEN_BULLAE_NOTAE) - I;
    (vacuum)moderamen_instrumentum_linea(&n, NIHIL, (s64)ZEPHYRUM,
        linea);
    CREDO_VERUM (strcmp(linea,
        "[  1469] sedes 0 A+B+X+Y+US+UD+TS+TD+SEL+INI+BS+BD+Csu+Cde"
        "+Csi+Cdx+DOM S      0      0  D      0      0  T   0   0")
        == ZEPHYRUM);
    /* bulla quaeque sola nomen suum habet */
    {
        hic_manens constans character* constans NOMINA[] = {
            "A", "B", "X", "Y", "US", "UD", "TS", "TD", "SEL", "INI",
            "BS", "BD", "Csu", "Cde", "Csi", "Cdx", "DOM"
        };

        per (k = ZEPHYRUM; k < (i32)MODERAMEN_BULLAE_NOTAE; k++)
        {
            i32 n_longitudo = (i32)strlen(NOMINA[k]);

            n.lectio.bullae = _bit(k);
            (vacuum)moderamen_instrumentum_linea(&n, NIHIL,
                (s64)ZEPHYRUM, linea);
            CREDO_VERUM (strncmp(linea + XVII, NOMINA[k],
                (size_t)n_longitudo) == ZEPHYRUM);
            CREDO_VERUM (linea[XVII + n_longitudo] == ' ');
            /* campus ad XVII suppletus: 'S' in loco eodem */
            CREDO_VERUM (linea[XVII + XVIII] == 'S');
        }
    }
    /* bullae ultra notas: Ek */
    n.lectio.bullae = _bit(XVII) | ((i32)I << XXXI);
    (vacuum)moderamen_instrumentum_linea(&n, NIHIL, (s64)ZEPHYRUM,
        linea);
    CREDO_VERUM (strncmp(linea, "[  1469] sedes 0 E17+E31           S",
        XXXVI) == ZEPHYRUM);
    /* omnes XXXII bullae: linea intra maximum manet */
    n.lectio.bullae      = 0xFFFFFFFF;
    n.tempus_ms          = ((s64)I << LXI);
    n.sedes              = 0xFFFFFFFF;
    n.lectio.sinister_x  = (s16)-32768;
    n.lectio.sinister_y  = (s16)-32768;
    n.lectio.dexter_x    = (s16)-32768;
    n.lectio.dexter_y    = (s16)-32768;
    longitudo = moderamen_instrumentum_linea(&n, NIHIL,
        -((s64)I << LXI), linea);
    CREDO_VERUM (longitudo < (i32)MODERAMEN_LINEA_MAXIMA);
    CREDO_AEQUALIS_I32 (longitudo, (i32)strlen(linea));
    CREDO_VERUM (strstr(linea, "+E30+E31 S -32768 -32768") != NIHIL);
    /* tempus ante initium: negativum imprimitur */
    n = _notitia(MODERAMEN_NOTITIA_SEIUNCTA, ZEPHYRUM, (s64)V);
    (vacuum)moderamen_instrumentum_linea(&n, NIHIL, (s64)XII, linea);
    CREDO_VERUM (strcmp(linea, "[    -7] sedes 0 SEIUNCTA")
        == ZEPHYRUM);

    /* mala: linea vacua, 0 */
    strcpy(linea, "vetus");
    n.genus = (ModeramenNotitiaGenus)ZEPHYRUM;
    CREDO_AEQUALIS_I32 (moderamen_instrumentum_linea(&n, NIHIL,
        (s64)ZEPHYRUM, linea), ZEPHYRUM);
    CREDO_VERUM (linea[ZEPHYRUM] == '\0');
    strcpy(linea, "vetus");
    n.genus = (ModeramenNotitiaGenus)IV;
    CREDO_AEQUALIS_I32 (moderamen_instrumentum_linea(&n, NIHIL,
        (s64)ZEPHYRUM, linea), ZEPHYRUM);
    CREDO_VERUM (linea[ZEPHYRUM] == '\0');
    strcpy(linea, "vetus");
    CREDO_AEQUALIS_I32 (moderamen_instrumentum_linea(NIHIL, NIHIL,
        (s64)ZEPHYRUM, linea), ZEPHYRUM);
    CREDO_VERUM (linea[ZEPHYRUM] == '\0');
    n.genus = MODERAMEN_NOTITIA_SEIUNCTA;
    CREDO_AEQUALIS_I32 (moderamen_instrumentum_linea(&n, NIHIL,
        (s64)ZEPHYRUM, NIHIL), ZEPHYRUM);
}

interior vacuum
_sectio_signa (
    CredoContextus* c)
{
                Xar* capta = xar_creare(c->piscina,
                    (i32)magnitudo(ModeramenCaptum));
                i64 magnum = ((i64)0xFEDCBA98 << XXXII)
                    | (i64)0x76543210;
    ModeramenCaptum ante;

    /* vacuum et NIHIL: nihil fit */
    moderamen_instrumentum_signa_substituere(capta, c->piscina);
    moderamen_instrumentum_signa_substituere(NIHIL, c->piscina);
    CREDO_AEQUALIS_I32 (xar_numerus(capta), ZEPHYRUM);

    /* 0: magnum; 1: sine signo; 2: signum II (numerus parvus
     * verus, non confundendus cum substituto); 3: magnum iterum;
     * 4: mutata sine signo; 5: signum 0 praesens; 6: II iterum */
    _signare(_addere(capta, MODERAMEN_NOTITIA_CONEXA, (s64)I),
        magnum);
    _addere(capta, MODERAMEN_NOTITIA_CONEXA, (s64)II);
    _signare(_addere(capta, MODERAMEN_NOTITIA_CONEXA, (s64)III),
        (i64)II);
    _signare(_addere(capta, MODERAMEN_NOTITIA_CONEXA, (s64)IV),
        magnum);
    _addere(capta, MODERAMEN_NOTITIA_MUTATA, (s64)V)->lectio.bullae
        = VII;
    _signare(_addere(capta, MODERAMEN_NOTITIA_CONEXA, (s64)VI),
        (i64)ZEPHYRUM);
    _signare(_addere(capta, MODERAMEN_NOTITIA_CONEXA, (s64)VII),
        (i64)II);
    ante = *_captum(capta, I);

    moderamen_instrumentum_signa_substituere(capta, c->piscina);
    CREDO_AEQUALIS_I32 (xar_numerus(capta), VII);
    CREDO_VERUM (_captum(capta, ZEPHYRUM)->identitas.signum
        == (i64)I);
    CREDO_VERUM (_captum(capta, ZEPHYRUM)->identitas.signum_adest);
    CREDO_VERUM (_captum(capta, II)->identitas.signum == (i64)II);
    CREDO_VERUM (_captum(capta, III)->identitas.signum == (i64)I);
    CREDO_VERUM (_captum(capta, V)->identitas.signum == (i64)III);
    CREDO_VERUM (_captum(capta, V)->identitas.signum_adest);
    CREDO_VERUM (_captum(capta, VI)->identitas.signum == (i64)II);
    /* sine signo: octeti iidem */
    CREDO_VERUM (memcmp(_captum(capta, I), &ante, magnitudo(ante))
        == ZEPHYRUM);
    CREDO_VERUM (!_captum(capta, IV)->identitas.signum_adest);
    CREDO_VERUM (_captum(capta, IV)->identitas.signum
        == (i64)ZEPHYRUM);
    CREDO_AEQUALIS_I32 (_captum(capta, IV)->lectio.bullae, VII);
    /* cetera capti non tanguntur */
    CREDO_VERUM (_captum(capta, III)->tempus_ms == (s64)IV);

    /* signum 'non adest' cum valore reliquo: non numeratur */
    xar_vacare(capta);
    _addere(capta, MODERAMEN_NOTITIA_CONEXA, (s64)I)->identitas.signum
        = magnum;
    _signare(_addere(capta, MODERAMEN_NOTITIA_CONEXA, (s64)II),
        (i64)XLII);
    moderamen_instrumentum_signa_substituere(capta, c->piscina);
    CREDO_VERUM (_captum(capta, ZEPHYRUM)->identitas.signum
        == magnum);
    CREDO_VERUM (_captum(capta, I)->identitas.signum == (i64)I);

    /* piscina NIHIL: nihil mutatur (signa celari non possunt,
     * vocans videt quia signum manet) */
    xar_vacare(capta);
    _signare(_addere(capta, MODERAMEN_NOTITIA_CONEXA, (s64)I),
        magnum);
    moderamen_instrumentum_signa_substituere(capta, NIHIL);
    CREDO_VERUM (_captum(capta, ZEPHYRUM)->identitas.signum
        == magnum);
}

interior vacuum
_sectio_tempora (
    CredoContextus* c)
{
    Xar* capta = xar_creare(c->piscina,
        (i32)magnitudo(ModeramenCaptum));

    moderamen_instrumentum_tempora_reducere(capta);
    moderamen_instrumentum_tempora_reducere(NIHIL);
    CREDO_AEQUALIS_I32 (xar_numerus(capta), ZEPHYRUM);

    _addere(capta, MODERAMEN_NOTITIA_CONEXA, (s64)123456789);
    _addere(capta, MODERAMEN_NOTITIA_MUTATA, (s64)123456805)
        ->lectio.bullae = V;
    _addere(capta, MODERAMEN_NOTITIA_SEIUNCTA, (s64)123457689);
    moderamen_instrumentum_tempora_reducere(capta);
    CREDO_VERUM (_captum(capta, ZEPHYRUM)->tempus_ms
        == (s64)ZEPHYRUM);
    CREDO_VERUM (_captum(capta, I)->tempus_ms == (s64)XVI);
    CREDO_VERUM (_captum(capta, II)->tempus_ms == (s64)CM);
    CREDO_AEQUALIS_I32 (_captum(capta, I)->lectio.bullae, V);
    /* iterum: nihil mutat */
    moderamen_instrumentum_tempora_reducere(capta);
    CREDO_VERUM (_captum(capta, I)->tempus_ms == (s64)XVI);
    CREDO_VERUM (_captum(capta, II)->tempus_ms == (s64)CM);

    /* primum negativum: omnia sursum */
    xar_vacare(capta);
    _addere(capta, MODERAMEN_NOTITIA_CONEXA, (s64)-X);
    _addere(capta, MODERAMEN_NOTITIA_SEIUNCTA, (s64)V);
    moderamen_instrumentum_tempora_reducere(capta);
    CREDO_VERUM (_captum(capta, ZEPHYRUM)->tempus_ms
        == (s64)ZEPHYRUM);
    CREDO_VERUM (_captum(capta, I)->tempus_ms == (s64)XV);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "linea", _sectio_linea, NIHIL, NIHIL, NIHIL, NIHIL },
    { "signa", _sectio_signa, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tempora", _sectio_tempora, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("moderamen_instrumentum", SECTIONES);
}
