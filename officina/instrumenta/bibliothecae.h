/* bibliothecae.h - quae plagulae .c interpreti onerandae sint, ex
 * lineis #include codicis ipsius (officina-bibliothecae-spec.md).
 *
 * #include = declaratio: clausura per aedilem (veritas
 * aedificationis domus), numquam index manu factus. Textus in
 * scopum temporarium scribitur (build/bibliothecae_scopi/; via
 * numquam iterata, quia extractor per viam meminit; deletur in omni
 * reditu) et bis derivatur: varians "posix" = quod oneratur;
 * praelatio configurationis = detectio capitum solum macOS.
 *
 * RECUSATIO CLAMOSA (NIHIL + causa, nullus fructus partialis):
 *   - caput cuius implementatio sola .m est (fons et caput nominati)
 *   - caput nusquam inventum
 *   - fons vendoris; obiectum absens
 *   - fons supra BIBLIOTHECAE_MENSURA_MAXIMA (e.g. amalgama silvae)
 * Capita systematis (<stdio.h>) nihil onerant: machinula libc
 * praebet. */

#ifndef BIBLIOTHECAE_H
#define BIBLIOTHECAE_H

#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "xar.h"

#define BIBLIOTHECAE_MENSURA_MAXIMA 4194304   /* = interpretare */

nomen structura Bibliothecae Bibliothecae;

/* radix = radix repositorii (aedilis.stml ibi legitur). NIHIL +
 * causa si configuratio aut extractor parari nequit. */
Bibliothecae*
bibliothecae_creare (
               Piscina* piscina,
    constans character* radix,
                chorda* causa_out);

/* VARIANS ONERIS (M6 2b.1): quae corpora onerentur - "posix"
 * (x_posix.c) aut "windows" (x_windows.c). Ordinaria = hospes
 * aedificationis (Windows: "windows"; alibi "posix"), eadem electio
 * quam aedificatio nativa hospitis facit. Titulus alius recusatur
 * (FALSUM, varians manet). Probationes hac varientem FIGUNT ut in
 * omni hospite idem iudicent. */
b32
bibliothecae_variantem_ponere (
          Bibliothecae* b,
    constans character* varians);

/* textus = C cuius lineae #include bibliothecas declarant (turnus,
 * directivae scripti, "#include \"x.h\"\n" synthetica). Reddit Xar
 * de chorda: viae radici relativae ("lib/chorda.c"), ordine
 * derivationis, sine duplicatis; vacuum si nihil onerandum. */
Xar*
bibliothecae_ex_textu (
     Bibliothecae* b,
           chorda  textus,
          Piscina* piscina,
           chorda* causa_out);

/* via = fons .c radici relativus; fructus ipsam viam PRIMAM
 * continet, deinde clausuram eius. */
Xar*
bibliothecae_ex_via (
          Bibliothecae* b,
    constans character* via,
               Piscina* piscina,
                chorda* causa_out);

/* Mundus totus (cursor; interpretare cum functio in indice ignota):
 * pro omni capite include/ *.h, clausura variantis "posix" per
 * bibliothecae_ex_textu - una implementatio per caput, ergo
 * testa_android.c et *_macos.c numquam intrant.
 *
 * CODEX DOMUS SUPER VENDOREM MANET (M5b I.7): fons qui onerari
 * nequit (vendor, .m, supra MENSURA_MAXIMA, absens) clausuram NON
 * frangit - PRAETERITUR et in *praeterita_out semel nominatur
 * ("vendor/sqlite3.c: fons vendoris"); fontes domus eiusdem
 * clausurae manent (vocatio in fontem praeteritum = decipula
 * nominata). In *omissa_out ("include/x.h: causa") caput stat cuius
 * corpus IPSIUS praeteritum est (fenestra.h -> .m, biblia.h -> data
 * nimis magna): fontes capitis talis NUSQUAM in mundum intrant,
 * etiam per clausuram capitis alterius (codex domus sine datis aut
 * implementatione sua symbolum absens legeret - vitium sine nomine;
 * sic vocatus decipulam nominatam dat). Ibidem caput quod caput
 * nusquam inventum citat (clausura eius tota tollitur). Capita
 * sine implementatione (latina.h)
 * nihil addunt nec omittuntur. Fructus: Xar de chorda, viae .c
 * radici relativae, sine duplicatis; tres indices ordine
 * alphabetico (determinismus). NIHIL + causa solum si include/
 * legi nequit. */
Xar*
bibliothecae_mundum_totum (
     Bibliothecae*  b,
          Piscina*  piscina,
              Xar** omissa_out,
              Xar** praeterita_out,
           chorda*  causa_out);

nomen enumeratio {
    BIBLIOTHECAE_SEDES_INVENTA = 0,
    BIBLIOTHECAE_SEDES_IGNOTA,     /* index absens aut functio
                                    * non in eo */
    BIBLIOTHECAE_SEDES_AMBIGUA
} BibliothecaeSedes;

/* Domus functionis ex indice symbolorum (forma build/nexus.tsv:
 * titulus \t sedes \t functio \t via ...). Solae sedes sub include/
 * et lib/; include/x.h et lib/x.c = familia una (caput praefertur
 * in via_out). AMBIGUA: causa candidatos nominat. */
BibliothecaeSedes
bibliothecae_sedem_quaerere (
    constans character* via_indicis,
    constans character* functio,
               Piscina* piscina,
                chorda* via_out,
                chorda* causa_out);

#endif
