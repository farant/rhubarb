/* silva.h - Silva: C89 parsing substrate (public interface)
 *
 * MANU SCRIPTUM, vanilla C89 (spec-v2 par 11.1 / S43): nullum
 * vestigium latina.h hic - hospes qui variabiles "si", "per",
 * "character" declarat sine damno compilat (probatio pollutionis
 * hospitis id perpetuo imponit).
 *
 * Hoc caput possidet OMNES typos publicos: amalgamator unitates
 * typedef eiusdem tituli ex capitibus internis demittit (CADENDA),
 * ergo definitio quaeque in silva.c SEMEL existit - discrepantia
 * inter hoc caput et corpora compilationem ipsam frangit (deriva
 * se-corrigens). Latin type spellings map as: i8=unsigned char,
 * i32=unsigned int, s32=int, s64=long long, b32=int,
 * memoriae_index=size_t, chorda=SilvaChorda (NOT NUL-terminated!).
 *
 * API surface (M1, walking skeleton): parse pipeline (praeprocessor
 * incluso), oraculum + resolutio, byte-exact emission, sceletum
 * grammar tables. Generated per-genus accessors and deeper query
 * surfaces arrive with the C89 grammar (M2).
 */

#ifndef SILVA_H
#define SILVA_H

#include <stddef.h>  /* size_t */


/* ==================================================
 * Substratum vendicatum (renominatum): piscina, chorda, xar
 * ================================================== */

typedef struct SilvaPiscina SilvaPiscina;  /* arena memoriae (opaca) */

/* Chorda: mensura + datum, NON NUL-terminata */
typedef struct SilvaChorda {
     unsigned int  mensura;
    unsigned char* datum;
} SilvaChorda;

/* Xar: tabula crescens sine reallocatione (monstratores elementorum
 * stabiles trans additiones). Transparens: hospes per
 * silva_xar_numerus/obtinere legit. */
#define SILVA_XAR_MAXIMUS_SEGMENTORUM 64   /* tabula magna; ordinaria 24 */
typedef struct SilvaXar {
    unsigned int  numerus_elementorum;
    unsigned int  magnitudo_elementi;
    unsigned int  magnitudo_primi;
    unsigned int  numerus_segmentorum;
    unsigned int  capacitas_totalis;
    unsigned int  vexilla;
    unsigned int  segmenta_maxima;   /* fines tabulae (XXIV | LXIV) */
    unsigned int  mensura_tabulae;   /* tabula currens: 2, deinde fines */
    SilvaPiscina* piscina;
    void**        segmenta;          /* -> segmenta_inlinea, aut tabula
                                      * plena (segmento tertio petito) */
    void*         segmenta_inlinea[2];
} SilvaXar;

/* Vacare: cursor ad initium, ALVEI RETENTI (nullum unmap) - reusus
 * trans opera (percursus: piscinae per plagulam sine tumultu mmap) */
void
silva_piscina_vacare (
    SilvaPiscina* piscina);
SilvaPiscina*
silva_piscina_generare_dynamicum (
    const char* titulus,
        size_t  mensura_alvei_initia);
void
silva_piscina_destruere (
    SilvaPiscina* piscina);

/* Telemetria arenae (additiones I): octeti in usu + apex usus -
 * hospites longaevi (saltuarius LRU) mensurare possunt */
size_t
silva_piscina_summa_usus (
    const SilvaPiscina* piscina);
size_t
silva_piscina_summa_apex_usus (
    const SilvaPiscina* piscina);

unsigned int
silva_xar_numerus (
    const SilvaXar* xar);
void*
silva_xar_obtinere (
    const SilvaXar* xar,
      unsigned int  index);


/* ==================================================
 * Lexema (token) - genus, origo, contractus unificatus
 * ================================================== */

typedef enum {
    SILVA_LEX_EOF = 0,
    SILVA_LEX_OCTETUS_IGNOTUS,
    SILVA_LEX_STRING_IMPERFECTUM,
    SILVA_LEX_CHARACTER_IMPERFECTUM,
    SILVA_LEX_IDENTIFICATOR,
    SILVA_LEX_INTEGER,
    SILVA_LEX_FLOAT,
    SILVA_LEX_CHARACTER_LIT,
    SILVA_LEX_STRING_LIT,
    SILVA_LEX_AUTO,
    SILVA_LEX_BREAK,
    SILVA_LEX_CASE,
    SILVA_LEX_CHAR,
    SILVA_LEX_CONST,
    SILVA_LEX_CONTINUE,
    SILVA_LEX_DEFAULT,
    SILVA_LEX_DO,
    SILVA_LEX_DOUBLE,
    SILVA_LEX_ELSE,
    SILVA_LEX_ENUM,
    SILVA_LEX_EXTERN,
    SILVA_LEX_FLOAT_KW,
    SILVA_LEX_FOR,
    SILVA_LEX_GOTO,
    SILVA_LEX_IF,
    SILVA_LEX_INT,
    SILVA_LEX_LONG,
    SILVA_LEX_REGISTER,
    SILVA_LEX_RETURN,
    SILVA_LEX_SHORT,
    SILVA_LEX_SIGNED,
    SILVA_LEX_SIZEOF,
    SILVA_LEX_STATIC,
    SILVA_LEX_STRUCT,
    SILVA_LEX_SWITCH,
    SILVA_LEX_TYPEDEF,
    SILVA_LEX_UNION,
    SILVA_LEX_UNSIGNED,
    SILVA_LEX_VOID,
    SILVA_LEX_VOLATILE,
    SILVA_LEX_WHILE,
    SILVA_LEX_QUADRA_APERTA,
    SILVA_LEX_QUADRA_CLAUSA,
    SILVA_LEX_PAREN_APERTA,
    SILVA_LEX_PAREN_CLAUSA,
    SILVA_LEX_BRACE_APERTA,
    SILVA_LEX_BRACE_CLAUSA,
    SILVA_LEX_PUNCTUM,
    SILVA_LEX_SAGITTA,
    SILVA_LEX_INCREMENTUM,
    SILVA_LEX_DECREMENTUM,
    SILVA_LEX_AMPERSAND,
    SILVA_LEX_STAR,
    SILVA_LEX_PLUS,
    SILVA_LEX_MINUS,
    SILVA_LEX_TILDE,
    SILVA_LEX_EXCLAMATIO,
    SILVA_LEX_SOLIDUS,
    SILVA_LEX_PERCENTUM,
    SILVA_LEX_SINISTRORSUM,
    SILVA_LEX_DEXTRORSUM,
    SILVA_LEX_MINOR,
    SILVA_LEX_MAIOR,
    SILVA_LEX_MINOR_AEQUALIS,
    SILVA_LEX_MAIOR_AEQUALIS,
    SILVA_LEX_AEQUALIS_AEQUALIS,
    SILVA_LEX_NON_AEQUALIS,
    SILVA_LEX_CARET,
    SILVA_LEX_BARRA,
    SILVA_LEX_ET_ET,
    SILVA_LEX_VEL_VEL,
    SILVA_LEX_QUAESTIO,
    SILVA_LEX_COLON,
    SILVA_LEX_SEMICOLON,
    SILVA_LEX_ELLIPSIS,
    SILVA_LEX_ASSIGNATIO,
    SILVA_LEX_STAR_ASSIGNATIO,
    SILVA_LEX_SOLIDUS_ASSIGNATIO,
    SILVA_LEX_PERCENTUM_ASSIGNATIO,
    SILVA_LEX_PLUS_ASSIGNATIO,
    SILVA_LEX_MINUS_ASSIGNATIO,
    SILVA_LEX_SINISTRORSUM_ASSIGNATIO,
    SILVA_LEX_DEXTRORSUM_ASSIGNATIO,
    SILVA_LEX_AMPERSAND_ASSIGNATIO,
    SILVA_LEX_CARET_ASSIGNATIO,
    SILVA_LEX_BARRA_ASSIGNATIO,
    SILVA_LEX_COMMA,
    SILVA_LEX_CANCELLUM,
    SILVA_LEX_CANCELLUM_CANCELLUM,
    SILVA_LEX_SPATIA,
    SILVA_LEX_TABULAE,
    SILVA_LEX_NOVA_LINEA,
    SILVA_LEX_CONTINUATIO,
    SILVA_LEX_COMMENTUM_CLAUSUM,
    SILVA_LEX_COMMENTUM_LINEA,
    SILVA_LEX_NUMERUS_GENERUM
} SilvaLexemaGenus;

#define SILVA_STANDARD_C89       0
#define SILVA_STANDARD_C99       1
#define SILVA_STANDARD_EXTENSIO  2

/* Caecatio (hideset, Prosser) - lista immutabilis cauda-communis */
typedef struct SilvaCaecatio SilvaCaecatio;
struct SilvaCaecatio {
      SilvaChorda* titulus;
    SilvaCaecatio* cauda;
};

/* Origo - provenientia ut unio signata; FONS nihil fert */
typedef enum {
    SILVA_ORIGO_FONS = 0,
    SILVA_ORIGO_EXPANSIO,
    SILVA_ORIGO_PASTA,
    SILVA_ORIGO_CHORDA,
    SILVA_ORIGO_API
} SilvaOrigoGenus;

typedef struct SilvaToken SilvaToken;

typedef struct SilvaOrigo {
    SilvaOrigoGenus genus;
    union {
        struct {
               SilvaToken* corpus;
               SilvaToken* invocatio;
              SilvaChorda* nomen_macro;
            SilvaCaecatio* caecatio;
        } expansio;
        struct {
               SilvaToken* sinister;
               SilvaToken* dexter;
               SilvaToken* invocatio;
              SilvaChorda* nomen_macro;
            SilvaCaecatio* caecatio;
        } pasta;
        struct {
             SilvaToken* primus;
            SilvaChorda* nomen_macro;
        } stringificatio;
        struct {
            SilvaChorda* nomen_macro;
        } api;
    } datum;
} SilvaOrigo;

/* SilvaToken EST MateriaToken (phasis V, T7b/T13b): forma communis
 * substrati materiae. Campi C89 (origo, longitudo, standard,
 * scissurae, initium_lineae) in CAUDA post lexema vivunt - per
 * accessores silva_token_* SOLOS leguntur (infra); trivia quoque
 * (silva_token_ante/_post). genus = SilvaLexemaGenus ut int. */
struct SilvaToken {
         SilvaChorda  valor;          /* visus in textum fontis */
         SilvaToken** spatia_ante;    /* series exacta; NULL si nulla */
         SilvaToken** spatia_post;
        unsigned int  numerus_ante;
        unsigned int  numerus_post;
                 int  genus;          /* SilvaLexemaGenus */
                 int  byte_offset;    /* -1 si syntheticum */
        unsigned int  linea;          /* 1-basata */
        unsigned int  columna;        /* 1-basata */
                 int  fons_index;
        unsigned int  vexilla;        /* interna substrati */
};


/* ==================================================
 * Lexatio + auxilia lexematum (additiones I)
 * ================================================== */

/* Lexare fontem: SilvaXar de SilvaToken* (EOF ultimo), trivia
 * (commenta, spatia) tokenis attachata in spatia_ante/spatia_post.
 * CONTRACTUS VITAE: FONS NON COPIATUR - valores lexematum in
 * textum fontis spectant, ergo textus vivere debet quamdiu
 * lexemata vivunt (arena eadem consulto). fons_index tokenis
 * inscribitur; 0 licet pro usu solitario. */
SilvaXar*
silva_lexare (
    SilvaPiscina* piscina,
      const char* fons,
    unsigned int  mensura,
             int  fons_index);

/* Fluxus crudus: lexemata vera ET trivia INTERPOSITA, ordine
 * fontis - pro pictoribus (omnis octetus classificatus in
 * ordine). Idem contractus vitae. */
SilvaXar*
silva_lexare_cruda (
    SilvaPiscina* piscina,
      const char* fons,
    unsigned int  mensura,
             int  fons_index);

/* Catena originis: radix (maiorum FONS/API), profunditas
 * (generatio expansionis; 0 = fons), estne stratum 0 */
SilvaToken*
silva_token_radix (
    SilvaToken* token);
unsigned int
silva_token_profunditas (
    SilvaToken* token);
int
silva_token_est_fons (
    SilvaToken* token);

/* Accessores campi C89 (phasis V, T7a - sutura): omnis usus extra
 * silvam per hos transit; repraesentatio lexematis mutari potest.
 * Origo MUTABILIS per monstratorem quamquam lexema constans. */
SilvaLexemaGenus
silva_token_genus (
    const SilvaToken* token);   /* genus ut enumeratio (campus int) */
SilvaOrigo*
silva_token_origo (
    const SilvaToken* token);
unsigned int
silva_token_longitudo (
    const SilvaToken* token);
void
silva_token_longitudo_ponere (
      SilvaToken* token,
    unsigned int  longitudo);
unsigned char
silva_token_standard (
    const SilvaToken* token);
void
silva_token_standard_ponere (
       SilvaToken* token,
    unsigned char  standard);
SilvaXar*
silva_token_scissurae (
    const SilvaToken* token);
void
silva_token_scissurae_ponere (
    SilvaToken* token,
      SilvaXar* scissurae);
int
silva_token_initium_lineae (
    const SilvaToken* token);
void
silva_token_initium_lineae_ponere (
    SilvaToken* token,
            int  valor);
unsigned int
silva_token_ante_numerus (
    const SilvaToken* token);
SilvaToken*
silva_token_ante (
    const SilvaToken* token,
         unsigned int  index);
unsigned int
silva_token_post_numerus (
    const SilvaToken* token);
SilvaToken*
silva_token_post (
    const SilvaToken* token,
         unsigned int  index);
int
silva_token_ante_addere (
    SilvaPiscina* piscina,
      SilvaToken* token,
      SilvaToken* trivium);
int
silva_token_post_addere (
    SilvaPiscina* piscina,
      SilvaToken* token,
      SilvaToken* trivium);
void
silva_token_ante_vacare (
    SilvaToken* token);
void
silva_token_post_vacare (
    SilvaToken* token);

/* Tituli generum (tabellae originis, debugging) */
const char*
silva_lexema_genus_nomen (
    SilvaLexemaGenus genus);
const char*
silva_origo_genus_nomen (
    SilvaOrigoGenus genus);


/* ==================================================
 * Nodus + valor signatus (codex ut basis datorum)
 * ================================================== */

typedef enum {
    SILVA_LOCUS_NODUS = 0,
    SILVA_LOCUS_TOKEN,
    SILVA_LOCUS_LISTA_NODUS,
    SILVA_LOCUS_LISTA_TOKEN,
    SILVA_LOCUS_LISTA_MIXTA,
    SILVA_LOCUS_INDEX,
    SILVA_LOCUS_REFERENTIA,          /* nodus alius, non possessus */
    SILVA_LOCUS_NUMERUS_SPECIERUM
} SilvaLocusSpecies;

typedef enum {
    SILVA_VALOR_NIHIL = 0,
    SILVA_VALOR_NODUS,
    SILVA_VALOR_TOKEN,
    SILVA_VALOR_LISTA,
    SILVA_VALOR_INDEX,
    SILVA_VALOR_REFERENTIA           /* scopus REFERENTIA (nodus) */
} SilvaValorGenus;

typedef struct SilvaNodus SilvaNodus;
typedef struct SilvaValor SilvaValor;

/* Prospectus listae: {repositorium, mensura} - repositorium commune,
 * mensura PROSPECTUS est veritas (numquam xar numerus directus) */
typedef struct SilvaListaProspectus {
        SilvaXar* xar;
    unsigned int  mensura;
} SilvaListaProspectus;

struct SilvaValor {
    SilvaValorGenus genus;
    union {
                  SilvaNodus* nodus;
                  SilvaToken* token;
        SilvaListaProspectus  lista;
                         int  index;
    } datum;
};

struct SilvaNodus {
             int  genus;            /* index in registro generum */
    unsigned int  numerus_locorum;
      SilvaValor* loci;             /* ordine layout */
      SilvaNodus* pater;            /* post commissionem */
};

/* Functiones substrati (phasis V, T13b): corpora in materia vivunt,
 * symbola silva_materia_*; nomina silva_* per macra manent. */
#define silva_valor_lista_numerus silva_materia_valor_lista_numerus
#define silva_valor_lista_obtinere silva_materia_valor_lista_obtinere
#define silva_nodus_liberi silva_materia_nodus_liberi

unsigned int
silva_materia_valor_lista_numerus (
    SilvaValor lista);
SilvaValor*
silva_materia_valor_lista_obtinere (
      SilvaValor lista,
    unsigned int index);

/* Liberi nodales (NODUS loci + elementa NODUS listarum, ordine
 * locorum): SilvaXar de SilvaNodus* (additiones I) */
SilvaXar*
silva_materia_nodus_liberi (
        SilvaPiscina* piscina,
    const SilvaNodus* nodus);

/* Extensio fontis (LEGATUS chunk 0): min/max octetorum super
 * lexemata subarboris in fonte dato, per radicem originis
 * (synthetica omissa). *minimum initia < 0, *maximum initia 0;
 * *minimum manet < 0 si nihil inventum. */
void
silva_valor_extensionem (
    SilvaValor  valor,
           int  fons_index,
           int* minimum,
           int* maximum);
void
silva_nodus_extensionem (
    const SilvaNodus* nodus,
                 int  fons_index,
                 int* minimum,
                 int* maximum);

/* Variantia linearum (1-basata; exitus intus zerantur; linea_a==0
 * post reditum = nihil inventum; finis = columna+longitudo,
 * approximatio uni-linearis). */
void
silva_nodus_extensionem_lineis (
    const SilvaNodus* nodus,
                 int  fons_index,
        unsigned int* linea_a,
        unsigned int* columna_a,
        unsigned int* linea_b,
        unsigned int* columna_b);

/* Puritas fontis: 1 si lexemata subarboris OMNIA origine FONS
 * (stratum 0 - nihil expansum). fons_index >= 0 = plagulae datae;
 * < 0 = quaelibet. Subarbor sine lexematis = 1 (vacue). */
int
silva_valor_est_fons_purus (
    SilvaValor valor,
           int fons_index);
int
silva_nodus_est_fons_purus (
    const SilvaNodus* nodus,
                 int  fons_index);

/* Geometria fida: 1 si sedes fontis (per radicem originis)
 * lexematum subarboris DISTINCTAE - expansio 1:1 fida manet,
 * expansio 1:N lexemata plura ad sedem invocationis unam collabit
 * (extensiones verisimiles sed degeneres). Radix synthetica
 * (byte_offset < 0) = 0 statim; lexemata plagularum aliarum
 * omissa; lexema IDEM bis visum (bracchia ambigua) collapsus non
 * est - identitas comparatur. */
int
silva_valor_geometria_fida (
    SilvaPiscina* piscina,
      SilvaValor  valor,
             int  fons_index);
int
silva_nodus_geometria_fida (
        SilvaPiscina* piscina,
    const SilvaNodus* nodus,
                 int  fons_index);

/* Commentarium ducens: bloccus commentorum "arcte-supra" nodum
 * (contiguus, sine linea vacua inter finem eius et nodum; linea
 * vacua intra bloccum = pars superior cadit). Extenta BYTES in
 * fonte dato, radice originis soluta (declarationes macris
 * initiatae: invocatio trivia fert). Redde 1 si praesens. */
typedef struct
{
             int initium;   /* BYTES in fons; -1 = absens */
             int finis;     /* exclusive; -1 = absens */
    unsigned int linea;     /* 1-basata (commenti primi) */
} SilvaCommentariumVista;

int
silva_commentarium_ducens (
          const SilvaNodus* nodus,
                       int  fons_index,
    SilvaCommentariumVista* vista);


/* ==================================================
 * Tabulae coctae (generatae - contractus stabilis)
 * ================================================== */

typedef enum {
    SILVA_TAB_ACTIO_ERRARE = 0,
    SILVA_TAB_ACTIO_TRANSPONERE,
    SILVA_TAB_ACTIO_REDUCERE,
    SILVA_TAB_ACTIO_ACCIPERE,
    SILVA_TAB_ACTIO_RECUPERARE
} SilvaTabActioGenus;

typedef struct SilvaTabActio {
             int terminalis;   /* -1 = $ */
             int actio;        /* SilvaTabActioGenus */
             int valor;
    unsigned int pretium;
} SilvaTabActio;

typedef struct SilvaTabGoto {
    int non_terminalis;
    int status_novus;
} SilvaTabGoto;

typedef struct SilvaTabStatus {
    unsigned int actiones_offset;
    unsigned int actiones_numerus;
    unsigned int goto_offset;
    unsigned int goto_numerus;
} SilvaTabStatus;

typedef struct SilvaTabSymbolum {
          const char* titulus;
    SilvaLexemaGenus  genus_lexematis;
                 int  est_terminale;
} SilvaTabSymbolum;

typedef struct SilvaTabProductio {
             int  sinistrum;
    unsigned int  longitudo;
      const char* id;
} SilvaTabProductio;

/* Cella praelata (<praelatio>): conflictus in tabulis DECLARATE
 * resolutus - categoria census (M2c) */
typedef struct SilvaTabPraelata {
    int status;             /* status cellae */
    int terminalis;         /* index symboli terminalis */
    int actio_retenta;      /* SilvaTabActioGenus retentum */
    int productio_remota;   /* index productionis remotae */
} SilvaTabPraelata;

typedef struct SilvaTabLocus {
    const char* titulus;
           int  species;       /* SilvaLocusSpecies */
} SilvaTabLocus;

typedef struct SilvaTabGenus {
      const char* titulus;
    unsigned int  loci_offset;
    unsigned int  loci_numerus;
} SilvaTabGenus;

typedef struct SilvaRegistrumCoctum {
    const SilvaTabGenus* genera;
           unsigned int  numerus_generum;
    const SilvaTabLocus* loci;
           unsigned int  numerus_locorum;
} SilvaRegistrumCoctum;

typedef struct SilvaTabulaCocta {
     const SilvaTabSymbolum* symbola;
               unsigned int  numerus_symbolorum;
               unsigned int  numerus_terminalium;
    const SilvaTabProductio* productiones;
               unsigned int  numerus_productionum;
       const SilvaTabStatus* status;
               unsigned int  numerus_statuum;
        const SilvaTabActio* actiones;
               unsigned int  numerus_actionum;
         const SilvaTabGoto* goto_introitus;
               unsigned int  numerus_goto;
                        int  initium_index;
                        int  productio_augmentata;
                        int  numerus_conflictuum;
                 const int*  actiones_index;   /* indices densi (2026-09-02); NULL licet */
                 const int*  goto_index;
} SilvaTabulaCocta;

/* Subscriptiones generatae (constructor + fabrica ambigui) */
typedef SilvaValor (*SilvaGLRConstructor)(SilvaPiscina* piscina,
    int productio, const SilvaValor* valores);
typedef SilvaValor (*SilvaGLRFabricaAmbigui)(SilvaPiscina* piscina,
    SilvaValor interpretationes, int canonica);


/* ==================================================
 * Oraculum + resolutio
 * ================================================== */

typedef struct SilvaOraculum SilvaOraculum;

SilvaOraculum*
silva_oraculum_creare (
    SilvaPiscina* piscina);
int
silva_oraculum_typum_addere (
    SilvaOraculum* oraculum,
      SilvaChorda  titulus);
int
silva_oraculum_typum_addere_literis (
    SilvaOraculum* oraculum,
       const char* titulus);
int
silva_oraculum_typum_novit (
    const SilvaOraculum* oraculum,
            SilvaChorda  titulus);

/* Oraculum POSITIONALE (M2b): typus a SITU declarationis visibilis
 * (byte_offset lexematis nominis; 0 = praeoneratus, ubique
 * visibilis - addere sine situ = situs 0). typedef POST usum
 * ambiguitatem priorem non solvit. Situs primus servatur. */
int
silva_oraculum_typum_addere_situ (
    SilvaOraculum* oraculum,
      SilvaChorda  titulus,
              int  situs);
int
silva_oraculum_situs_typi (
    const SilvaOraculum* oraculum,
            SilvaChorda  titulus,
                    int* situs_out);

/* Responsa stipata oraculi vacare - voca ante
 * silva_recanonicare/indecisa_numerare pro statu recenti
 * (fistula bis-analysans: augere -> vacare -> recanonicare;
 * M1a A: declaratio deerat, functio iam exsistebat) */
void
silva_oraculum_responsa_vacare (
    SilvaOraculum* oraculum);

typedef struct SilvaResolutioResponsum {
           int  victor;        /* index interpretationis; -1 ignotum */
    SilvaToken* discriminans;  /* NULL licet */
} SilvaResolutioResponsum;

typedef void (*SilvaResolutor)(const SilvaNodus* ambiguum,
    const SilvaOraculum* oraculum, void* datum_resolutoris,
    SilvaResolutioResponsum* responsum);

typedef enum {
    SILVA_RESOLUTIO_COLLAPSUS = 0,
    SILVA_RESOLUTIO_RECANONICATA
} SilvaResolutioGenus;

typedef struct SilvaResolutioEventum {
    SilvaResolutioGenus  genus;
             SilvaNodus* sedes;
                    int  victor;
                    int  genus_victoris;
             SilvaToken* discriminans;
} SilvaResolutioEventum;

typedef struct SilvaCommissio {
      SilvaValor  radix;
        SilvaXar* ambigui;        /* SilvaNodus* superstites */
        SilvaXar* resolutiones;   /* SilvaResolutioEventum */
             int  genus_ambigui;
    unsigned int  locus_interpretationum;
    unsigned int  locus_canonicae;
} SilvaCommissio;

unsigned int
silva_recanonicare (
         SilvaCommissio* commissio,
    const SilvaOraculum* oraculum,
         SilvaResolutor  resolutor,
                   void* datum_resolutoris);


/* ==================================================
 * Praeprocessor (expansio) - contextus praeparabilis
 * ================================================== */

typedef struct SilvaExpansio SilvaExpansio;

SilvaExpansio*
silva_expansio_creare (
    SilvaPiscina* piscina);
int
silva_fons_addere (
    SilvaExpansio* exp,
       const char* via,
              int  est_syntheticus);
int
silva_includendum_praebere (
    SilvaExpansio* exp,
       const char* via,
       const char* textus,
     unsigned int  mensura);
int
silva_macro_addere (
    SilvaExpansio* exp,
       const char* titulus,
       const char* corpus);
int
silva_macro_functio_addere (
    SilvaExpansio*  exp,
       const char*  titulus,
       const char** parametra,
       const char*  corpus);


/* ==================================================
 * Contextus hospitis (Phase 7) - receptum diu vivens:
 * fines (limina dura; 0 = infinitum; sub finibus arbor
 * completa manet et octetim exacte reconstruitur),
 * intermissio (pergere - monotona sit: semel falsum,
 * semper falsum), lexica (definitiones ante fontem -
 * latina compilata via silva_contextus_latinam_addere),
 * praebenda (includenda)
 * ================================================== */

typedef struct SilvaFines {
    unsigned int lexemata;                /* fluxus expansus max */
    unsigned int generationes;
    unsigned int profunditas_includendi;
    unsigned int profunditas_regionum;
    unsigned int frons;                   /* frons GSS max */
} SilvaFines;

typedef int (*SilvaPergereFunctio)(void* datum);

typedef struct SilvaContextusPlagula {
      const char* via;
      const char* textus;
    unsigned int  mensura;
} SilvaContextusPlagula;

typedef struct SilvaContextus SilvaContextus;

struct SilvaContextus {
           SilvaPiscina* piscina;
             SilvaFines  fines;
    SilvaPergereFunctio  pergere;          /* NULL = numquam rogare */
                   void* pergere_datum;
           unsigned int  passus_pergendi;  /* intervallum lexematum */
               SilvaXar* lexica;           /* SilvaContextusPlagula */
               SilvaXar* praebenda;        /* SilvaContextusPlagula */
};

SilvaContextus*
silva_contextus_creare (
    SilvaPiscina* piscina);
int
silva_contextus_lexicon_addere (
    SilvaContextus* contextus,
        const char* via,
        const char* textus,
      unsigned int  mensura);
int
silva_contextus_latinam_addere (
    SilvaContextus* contextus);
int
silva_contextus_praebere (
    SilvaContextus* contextus,
        const char* via,
        const char* textus,
      unsigned int  mensura);
void
silva_contextus_pergere_ponere (
         SilvaContextus* contextus,
    SilvaPergereFunctio  pergere,
                   void* datum,
           unsigned int  passus);

/* Textus latina.h compilatus (GENERATUM ex include/latina.h) */
extern const char         silva_latina_textus[];
extern const unsigned int silva_latina_mensura;


/* ==================================================
 * Gubernator (fistula tota) + fructus
 * ================================================== */

/* Uncus praecommissionis (M2b): gubernator eum (si non-NULL)
 * ante commissionem vocat, radice nondum commissa (pater absens -
 * lectio sola); datum = datum_resolutoris. Sedes registrationis
 * typorum c89. */
typedef void (*SilvaPraecommissio)(SilvaValor radix, void* datum);

typedef struct SilvaGrammatica {
        const SilvaTabulaCocta* tabula;
    const SilvaRegistrumCoctum* tabularium;
           SilvaGLRConstructor  constructor;
        SilvaGLRFabricaAmbigui  fabrica;
            SilvaPraecommissio  praecommissio;  /* NULL licet */
} SilvaGrammatica;

typedef struct SilvaParsura {
               int  successus;
    SilvaCommissio* commissio;
        SilvaToken* lexema_finis;   /* EOF - trivia caudae */
          SilvaXar* lexemata;       /* fluxus expansus */
     SilvaExpansio* expansio;       /* NULL in ingressu lexematum */
          SilvaXar* directivae;     /* lineae consumptae; NULL */
               int  fons_princeps;  /* NB non 0 post praebere! */
      unsigned int  numerus_errorum;
      unsigned int  numerus_segmentorum;
      unsigned int  fusiones;
      unsigned int  transmutationes;
      unsigned int  transmutationes_negatae;
      unsigned int  eventa_marginis_novi;
      unsigned int  frons_maxima;
               int  est_intermissa;   /* pergere falsum; arbor tamen
                                       * completa (cauda = ERROR) */
             int  expansio_decisa;  /* expansio trunca (limen) */
             int  fines_tactae;     /* quilibet limen tactus */
    unsigned int  segmenta_ultra_limen;
    unsigned int  regiones_textae;  /* regiones in arborem textae */
    unsigned int  regiones_omissae; /* degradatae (limes transgressus) */
        SilvaXar* strata;           /* per-generation streams (Xar of
                                       * SilvaXar* of SilvaToken*), one per
                                       * MUTATING expansion generation;
                                       * NULL if nothing ever expanded.
                                       * strata[last] ALIASES lexemata.
                                       * Layer view = [as-written] +
                                       * strata[] (additiones II) */
    double ms_lexandi;       /* phase clocks (ms), 2026-09-02 */
    double ms_expandendi;
    double ms_glr;
    double ms_committendi;

    /* Mortes (T15): SilvaXar de SilvaMors (interna) - una per nodum
     * ERROR; NULL si nullus. Campi novi post eum: offsets priores
     * manent. */
    SilvaXar* mortes;

    /* Lineae directivae notandae (item V b): SilvaXar de int, indices
     * in directivae; NULL = omnes legendae. ULTIMUS campus. */
    SilvaXar* directivae_notandae;
} SilvaParsura;

SilvaParsura*
silva_parsare (
             SilvaPiscina* piscina,
               const char* titulus_fontis,
               const char* fons,
             unsigned int  mensura,
    const SilvaGrammatica* grammatica,
      const SilvaOraculum* oraculum,
           SilvaResolutor  resolutor,
                     void* datum_resolutoris);

SilvaParsura*
silva_parsare_cum_expansione (
             SilvaPiscina* piscina,
            SilvaExpansio* expansio,
               const char* titulus_fontis,
               const char* fons,
             unsigned int  mensura,
    const SilvaGrammatica* grammatica,
      const SilvaOraculum* oraculum,
           SilvaResolutor  resolutor,
                     void* datum_resolutoris);

SilvaParsura*
silva_parsare_cum_contextu (
             SilvaPiscina* piscina,
     const SilvaContextus* contextus,
               const char* titulus_fontis,
               const char* fons,
             unsigned int  mensura,
    const SilvaGrammatica* grammatica,
      const SilvaOraculum* oraculum,
           SilvaResolutor  resolutor,
                     void* datum_resolutoris);

SilvaParsura*
silva_lexemata_parsare (
             SilvaPiscina* piscina,
           const SilvaXar* lexemata,
    const SilvaGrammatica* grammatica,
      const SilvaOraculum* oraculum,
           SilvaResolutor  resolutor,
                     void* datum_resolutoris);

/* Mortes syntaxis in TEXTUM - UNA SEDES FORMAE (silva-migratio
 * T19b-1): examen, legati, briar hanc vocant. Humanus: 'via:linea:
 * columna: [violatio] causa' + excerptum ('hic coepit' / 'hic
 * exspectatur'); machina (non-zephyrum): TSV examinis. Mors sine
 * loco -> summarium 'nodi erroris (syntaxis) N'. fons/mensura =
 * textus fontis principalis (excerpta). mappatio NULL = identitas;
 * lineae ordinum ET excerpti mappantur (briar: textus silvae ->
 * linea .thistle). *linea_prima (NULL licet) = linea mappata
 * mortis locatae primae (0 si nulla). Plagula sine errore ->
 * chorda vacua. */
typedef unsigned int (*SilvaLineaMappatio)(void* datum,
                                           unsigned int linea);
SilvaChorda
silva_mortes_scribere (
               SilvaPiscina* piscina,
                 const char* via,
          const SilvaParsura* parsura,
    const SilvaRegistrumCoctum* tabularium,
                 const char* fons,
                unsigned int  mensura,
                         int  machina,
          SilvaLineaMappatio  mappatio,
                       void* datum,
                unsigned int* linea_prima);


/* ==================================================
 * Expansio: reading windows (additiones II) - SilvaExpansio stays
 * OPAQUE; these slim vistas are the cathedral-time contract
 * (internal shapes remain free). Ramus index = conditio_id - 1
 * (flat table). Extents are BYTE offsets into the fons text.
 * ================================================== */

typedef enum {
    SILVA_RAMUS_IF = 0,
    SILVA_RAMUS_IFDEF,
    SILVA_RAMUS_IFNDEF,
    SILVA_RAMUS_ELIF,
    SILVA_RAMUS_ELSE
} SilvaRamusGenus;

typedef struct {
    const SilvaChorda* via;
                  int  fons_ex;
                  int  fons_ad;           /* -1 = unresolved */
                  int  est_praetermissa;
                  int  est_angulata;      /* angle form vs quoted */
} SilvaInclusioVista;

typedef struct {
    SilvaRamusGenus genus;
                int est_sumptum;
                int est_numquam;       /* #if 0 idiom */
                int corpus_initium;    /* BYTES in fons; -1 empty */
                int corpus_finis;      /* exclusive; -1 empty */
                int fons_index;
       unsigned int linea;
} SilvaRamusVista;

typedef struct {
    const SilvaChorda* titulus;
                  int  est_functio;
                  int  fons_index;
         unsigned int  linea;
                  int  corpus_initium;  /* BYTES in fons (first body
                                         * token); -1 = empty/api */
    int corpus_finis;    /* exclusive; -1 = empty */
} SilvaMacroVista;

unsigned int
silva_fontes_numerus (
    const SilvaExpansio* exp);
/* NULL if out of range; synthetic fontes return their title */
const SilvaChorda*
silva_fons_via (
    const SilvaExpansio* exp,
                    int  fons_index);
unsigned int
silva_inclusiones_numerus (
    const SilvaExpansio* exp);
/* Catena inclusionum AD fontem datum: viae ab radice ad
 * includentem proximum (" > " separatae; fons ipse exclusus).
 * 0 = radix ipse / ignotus / spatium deficiens (buffer vacuus). */
unsigned int
silva_inclusionis_catena_scribere (
    const SilvaExpansio* exp,
                    int  fons_index,
                   char* buffer,
           unsigned int  capacitas);

int
silva_inclusio_vista (
    const SilvaExpansio* exp,
           unsigned int  index,
     SilvaInclusioVista* vista_out);
unsigned int
silva_rami_numerus (
    const SilvaExpansio* exp);
int
silva_ramus_vista (
    const SilvaExpansio* exp,
           unsigned int  index,
        SilvaRamusVista* vista_out);
/* Definitions AS RECORDED (the journal is the product: #undef does
 * not erase history); O(acta) per call */
unsigned int
silva_macros_numerus (
    const SilvaExpansio* exp);
int
silva_macro_vista (
    const SilvaExpansio* exp,
           unsigned int  index,
        SilvaMacroVista* vista_out);
/* Retained-token windows (01KYX2DSKK follow-up): macro BODIES and
 * omitted-branch laminae hold REAL lexed tokens (exact positions) -
 * these open them to tools. Indices match silva_macro_vista /
 * silva_ramus_vista. 0/NULL out of bounds or api/taken. */
unsigned int
silva_macro_corpus_numerus (
    const SilvaExpansio* exp,
           unsigned int  index);
SilvaToken*
silva_macro_corpus_lexema (
    const SilvaExpansio* exp,
           unsigned int  index,
           unsigned int  lexema_index);
unsigned int
silva_ramus_lexemata_numerus (
    const SilvaExpansio* exp,
           unsigned int  index);
SilvaToken*
silva_ramus_lexema_crudum (
    const SilvaExpansio* exp,
           unsigned int  index,
           unsigned int  lexema_index);


/* ==================================================
 * Scriptura (emissio octetim exacta)
 * ================================================== */

typedef struct SilvaScriptura {
                 int  successus;
         SilvaChorda  textus;
          const char* causa;    /* diagnostica statica; NULL si bene */
    const SilvaNodus* sedes;    /* nodus fracturae; NULL licet */
} SilvaScriptura;

SilvaScriptura
silva_scribere_valorem (
                  SilvaPiscina* piscina,
                    SilvaValor  valor,
    const SilvaRegistrumCoctum* tabularium,
           const SilvaExpansio* expansio);
SilvaScriptura
silva_scribere_nodum (
                  SilvaPiscina* piscina,
              const SilvaNodus* nodus,
    const SilvaRegistrumCoctum* tabularium,
           const SilvaExpansio* expansio);
SilvaScriptura
silva_scribere_fontem (
                  SilvaPiscina* piscina,
            const SilvaParsura* parsura,
    const SilvaRegistrumCoctum* tabularium,
                           int  fons_index);

/* (superficies sceleti retracta M2d Chunk B: grammatica c89 est
 * grammatica UNA amalgamae; sceletum in fontes/ manet ut fixum
 * generatoris) */


/* ==================================================
 * Grammatica C89 (M2, crescens per M2a..M2d) - expressiones
 * integrae cum familia furcarum typedef (localiter AMBIGUUS,
 * spina canonica; oraculum ad commissionem aut per
 * silva_recanonicare vertit). Nomina generum et locorum:
 * silva/grammatica/genera-c89.md (DECISUS) - genera per titulum
 * kebab-case in SILVA_C89_REGISTRUM ("conversio",
 * "folium-chorda", "magnitudo-typi"...).
 * ================================================== */

extern const SilvaTabulaCocta     SILVA_C89_TABULA;
extern const SilvaRegistrumCoctum SILVA_C89_REGISTRUM;

/* Cellae praelatae grammaticae c89 (census: superficies
 * interrogabilis - codex est basis datorum) */
extern const SilvaTabPraelata     SILVA_C89_PRAELATAE[];

/* Regio GENERATA (silva/generare.sh eam scribit - inter signa NE
 * MANU EDITES; cetera capitis manu scripta manent) */
/* >>> GENERATUM (silva_coquere): superficies publica SILVA_C89 >>> */
/* Genera nodorum (GENERATA - constantes compilationis; custos
 * communis: copia interna in amalgamato cadit) */
#ifndef SILVA_C89_GENERA_CUSTOS
#define SILVA_C89_GENERA_CUSTOS
enum {
    SILVA_C89_GENUS_DEFINITIO_FUNCTIONIS = 0,
    SILVA_C89_GENUS_SENTENTIA_VACUA = 1,
    SILVA_C89_GENUS_CORPUS = 2,
    SILVA_C89_GENUS_SI = 3,
    SILVA_C89_GENUS_DUM = 4,
    SILVA_C89_GENUS_FAC_DUM = 5,
    SILVA_C89_GENUS_PER = 6,
    SILVA_C89_GENUS_PER_CLAUSULA = 7,
    SILVA_C89_GENUS_COMMUTATIO = 8,
    SILVA_C89_GENUS_CASUS = 9,
    SILVA_C89_GENUS_ORDINARIUS = 10,
    SILVA_C89_GENUS_TITULATUM = 11,
    SILVA_C89_GENUS_SALTA = 12,
    SILVA_C89_GENUS_FRANGE = 13,
    SILVA_C89_GENUS_PERGE = 14,
    SILVA_C89_GENUS_REDDE = 15,
    SILVA_C89_GENUS_DECLARATIO = 16,
    SILVA_C89_GENUS_TYPUS_NOMINATUS = 17,
    SILVA_C89_GENUS_TYPUS_PRIMITIVUS = 18,
    SILVA_C89_GENUS_DECLARATOR_INITIATUS = 19,
    SILVA_C89_GENUS_CONGERIES = 20,
    SILVA_C89_GENUS_STRUCTURA = 21,
    SILVA_C89_GENUS_UNIO = 22,
    SILVA_C89_GENUS_MEMBRUM = 23,
    SILVA_C89_GENUS_CAMPUS = 24,
    SILVA_C89_GENUS_ENUMERATIO = 25,
    SILVA_C89_GENUS_ENUMERATOR = 26,
    SILVA_C89_GENUS_DECLARATOR_MONSTRATOR = 27,
    SILVA_C89_GENUS_DECLARATOR_TITULUS = 28,
    SILVA_C89_GENUS_PARENTHESIS = 29,
    SILVA_C89_GENUS_DECLARATOR_ACIEI = 30,
    SILVA_C89_GENUS_DECLARATOR_FUNCTIONIS = 31,
    SILVA_C89_GENUS_PARAMETRUM = 32,
    SILVA_C89_GENUS_SENTENTIA_EXPRESSIONIS = 33,
    SILVA_C89_GENUS_VIRGULA = 34,
    SILVA_C89_GENUS_ASSIGNATIO = 35,
    SILVA_C89_GENUS_TERNARIUS = 36,
    SILVA_C89_GENUS_BINARIUM = 37,
    SILVA_C89_GENUS_CONVERSIO = 38,
    SILVA_C89_GENUS_UNARIUM = 39,
    SILVA_C89_GENUS_MAGNITUDO_EXPRESSIONIS = 40,
    SILVA_C89_GENUS_MAGNITUDO_TYPI = 41,
    SILVA_C89_GENUS_SPECIES_TYPI = 42,
    SILVA_C89_GENUS_DECLARATOR_ABSTRACTUS = 43,
    SILVA_C89_GENUS_SUBSCRIPTIO = 44,
    SILVA_C89_GENUS_VOCATIO = 45,
    SILVA_C89_GENUS_ACCESSUS = 46,
    SILVA_C89_GENUS_POSTCREMENTUM = 47,
    SILVA_C89_GENUS_FOLIUM_IDENTIFICATOR = 48,
    SILVA_C89_GENUS_FOLIUM_INTEGER = 49,
    SILVA_C89_GENUS_FOLIUM_FLUITANS = 50,
    SILVA_C89_GENUS_FOLIUM_CHARACTER = 51,
    SILVA_C89_GENUS_FOLIUM_CHORDA = 52,
    SILVA_C89_GENUS_ERROR = 53,
    SILVA_C89_GENUS_AMBIGUUS = 54,
    SILVA_C89_GENUS_CONDITIONALIS = 55,
    SILVA_C89_GENUS_RAMUS_SUMPTUS = 56,
    SILVA_C89_GENUS_RAMUS_OMISSUS = 57
};
#endif /* SILVA_C89_GENERA_CUSTOS */

/* Accessores locorum (GENERATI - unus per locum; nodus NULL aut
 * generis alieni -> valor generis SILVA_VALOR_NIHIL) */
SilvaValor silva_c89_definitio_functionis_specificatores(const SilvaNodus* nodus);
SilvaValor silva_c89_definitio_functionis_declarator(const SilvaNodus* nodus);
SilvaValor silva_c89_definitio_functionis_declarationes_kr(const SilvaNodus* nodus);
SilvaValor silva_c89_definitio_functionis_corpus(const SilvaNodus* nodus);
SilvaValor silva_c89_sententia_vacua_tok_terminator(const SilvaNodus* nodus);
SilvaValor silva_c89_corpus_tok_aperta(const SilvaNodus* nodus);
SilvaValor silva_c89_corpus_elementa(const SilvaNodus* nodus);
SilvaValor silva_c89_corpus_tok_clausa(const SilvaNodus* nodus);
SilvaValor silva_c89_si_tok_verbum(const SilvaNodus* nodus);
SilvaValor silva_c89_si_tok_apertum(const SilvaNodus* nodus);
SilvaValor silva_c89_si_conditio(const SilvaNodus* nodus);
SilvaValor silva_c89_si_tok_clausum(const SilvaNodus* nodus);
SilvaValor silva_c89_si_consequens(const SilvaNodus* nodus);
SilvaValor silva_c89_si_tok_alioquin(const SilvaNodus* nodus);
SilvaValor silva_c89_si_alioquin(const SilvaNodus* nodus);
SilvaValor silva_c89_dum_tok_verbum(const SilvaNodus* nodus);
SilvaValor silva_c89_dum_tok_apertum(const SilvaNodus* nodus);
SilvaValor silva_c89_dum_conditio(const SilvaNodus* nodus);
SilvaValor silva_c89_dum_tok_clausum(const SilvaNodus* nodus);
SilvaValor silva_c89_dum_corpus(const SilvaNodus* nodus);
SilvaValor silva_c89_fac_dum_tok_fac(const SilvaNodus* nodus);
SilvaValor silva_c89_fac_dum_corpus(const SilvaNodus* nodus);
SilvaValor silva_c89_fac_dum_tok_dum(const SilvaNodus* nodus);
SilvaValor silva_c89_fac_dum_tok_apertum(const SilvaNodus* nodus);
SilvaValor silva_c89_fac_dum_conditio(const SilvaNodus* nodus);
SilvaValor silva_c89_fac_dum_tok_clausum(const SilvaNodus* nodus);
SilvaValor silva_c89_fac_dum_tok_terminator(const SilvaNodus* nodus);
SilvaValor silva_c89_per_tok_verbum(const SilvaNodus* nodus);
SilvaValor silva_c89_per_tok_apertum(const SilvaNodus* nodus);
SilvaValor silva_c89_per_clausula(const SilvaNodus* nodus);
SilvaValor silva_c89_per_tok_clausum(const SilvaNodus* nodus);
SilvaValor silva_c89_per_corpus(const SilvaNodus* nodus);
SilvaValor silva_c89_per_clausula_initium(const SilvaNodus* nodus);
SilvaValor silva_c89_per_clausula_tok_terminator_i(const SilvaNodus* nodus);
SilvaValor silva_c89_per_clausula_conditio(const SilvaNodus* nodus);
SilvaValor silva_c89_per_clausula_tok_terminator_ii(const SilvaNodus* nodus);
SilvaValor silva_c89_per_clausula_passus(const SilvaNodus* nodus);
SilvaValor silva_c89_commutatio_tok_verbum(const SilvaNodus* nodus);
SilvaValor silva_c89_commutatio_tok_apertum(const SilvaNodus* nodus);
SilvaValor silva_c89_commutatio_discrimen(const SilvaNodus* nodus);
SilvaValor silva_c89_commutatio_tok_clausum(const SilvaNodus* nodus);
SilvaValor silva_c89_commutatio_corpus(const SilvaNodus* nodus);
SilvaValor silva_c89_casus_tok_verbum(const SilvaNodus* nodus);
SilvaValor silva_c89_casus_valor(const SilvaNodus* nodus);
SilvaValor silva_c89_casus_tok_colon(const SilvaNodus* nodus);
SilvaValor silva_c89_casus_sententiae(const SilvaNodus* nodus);
SilvaValor silva_c89_ordinarius_tok_verbum(const SilvaNodus* nodus);
SilvaValor silva_c89_ordinarius_tok_colon(const SilvaNodus* nodus);
SilvaValor silva_c89_ordinarius_sententiae(const SilvaNodus* nodus);
SilvaValor silva_c89_titulatum_tok_titulus(const SilvaNodus* nodus);
SilvaValor silva_c89_titulatum_tok_colon(const SilvaNodus* nodus);
SilvaValor silva_c89_titulatum_sententia(const SilvaNodus* nodus);
SilvaValor silva_c89_salta_tok_verbum(const SilvaNodus* nodus);
SilvaValor silva_c89_salta_tok_destinatio(const SilvaNodus* nodus);
SilvaValor silva_c89_salta_tok_terminator(const SilvaNodus* nodus);
SilvaValor silva_c89_frange_tok_verbum(const SilvaNodus* nodus);
SilvaValor silva_c89_frange_tok_terminator(const SilvaNodus* nodus);
SilvaValor silva_c89_perge_tok_verbum(const SilvaNodus* nodus);
SilvaValor silva_c89_perge_tok_terminator(const SilvaNodus* nodus);
SilvaValor silva_c89_redde_tok_verbum(const SilvaNodus* nodus);
SilvaValor silva_c89_redde_valor(const SilvaNodus* nodus);
SilvaValor silva_c89_redde_tok_terminator(const SilvaNodus* nodus);
SilvaValor silva_c89_declaratio_specificatores(const SilvaNodus* nodus);
SilvaValor silva_c89_declaratio_declaratores(const SilvaNodus* nodus);
SilvaValor silva_c89_declaratio_tok_terminator(const SilvaNodus* nodus);
SilvaValor silva_c89_typus_nominatus_tok_titulus(const SilvaNodus* nodus);
SilvaValor silva_c89_typus_primitivus_tok_verba(const SilvaNodus* nodus);
SilvaValor silva_c89_declarator_initiatus_declarator(const SilvaNodus* nodus);
SilvaValor silva_c89_declarator_initiatus_tok_operator(const SilvaNodus* nodus);
SilvaValor silva_c89_declarator_initiatus_initiator(const SilvaNodus* nodus);
SilvaValor silva_c89_congeries_tok_aperta(const SilvaNodus* nodus);
SilvaValor silva_c89_congeries_elementa(const SilvaNodus* nodus);
SilvaValor silva_c89_congeries_tok_clausa(const SilvaNodus* nodus);
SilvaValor silva_c89_structura_tok_verbum(const SilvaNodus* nodus);
SilvaValor silva_c89_structura_tok_titulus(const SilvaNodus* nodus);
SilvaValor silva_c89_structura_tok_aperta(const SilvaNodus* nodus);
SilvaValor silva_c89_structura_membra(const SilvaNodus* nodus);
SilvaValor silva_c89_structura_tok_clausa(const SilvaNodus* nodus);
SilvaValor silva_c89_unio_tok_verbum(const SilvaNodus* nodus);
SilvaValor silva_c89_unio_tok_titulus(const SilvaNodus* nodus);
SilvaValor silva_c89_unio_tok_aperta(const SilvaNodus* nodus);
SilvaValor silva_c89_unio_membra(const SilvaNodus* nodus);
SilvaValor silva_c89_unio_tok_clausa(const SilvaNodus* nodus);
SilvaValor silva_c89_membrum_specificatores(const SilvaNodus* nodus);
SilvaValor silva_c89_membrum_declaratores(const SilvaNodus* nodus);
SilvaValor silva_c89_membrum_tok_terminator(const SilvaNodus* nodus);
SilvaValor silva_c89_campus_declarator(const SilvaNodus* nodus);
SilvaValor silva_c89_campus_tok_colon(const SilvaNodus* nodus);
SilvaValor silva_c89_campus_latitudo(const SilvaNodus* nodus);
SilvaValor silva_c89_enumeratio_tok_verbum(const SilvaNodus* nodus);
SilvaValor silva_c89_enumeratio_tok_titulus(const SilvaNodus* nodus);
SilvaValor silva_c89_enumeratio_tok_aperta(const SilvaNodus* nodus);
SilvaValor silva_c89_enumeratio_enumeratores(const SilvaNodus* nodus);
SilvaValor silva_c89_enumeratio_tok_clausa(const SilvaNodus* nodus);
SilvaValor silva_c89_enumerator_tok_titulus(const SilvaNodus* nodus);
SilvaValor silva_c89_enumerator_tok_operator(const SilvaNodus* nodus);
SilvaValor silva_c89_enumerator_valor(const SilvaNodus* nodus);
SilvaValor silva_c89_declarator_monstrator_tok_stella(const SilvaNodus* nodus);
SilvaValor silva_c89_declarator_monstrator_qualificatores(const SilvaNodus* nodus);
SilvaValor silva_c89_declarator_monstrator_internum(const SilvaNodus* nodus);
SilvaValor silva_c89_declarator_titulus_tok_titulus(const SilvaNodus* nodus);
SilvaValor silva_c89_parenthesis_tok_apertum(const SilvaNodus* nodus);
SilvaValor silva_c89_parenthesis_internum(const SilvaNodus* nodus);
SilvaValor silva_c89_parenthesis_tok_clausum(const SilvaNodus* nodus);
SilvaValor silva_c89_declarator_aciei_internum(const SilvaNodus* nodus);
SilvaValor silva_c89_declarator_aciei_tok_apertum(const SilvaNodus* nodus);
SilvaValor silva_c89_declarator_aciei_mensura(const SilvaNodus* nodus);
SilvaValor silva_c89_declarator_aciei_tok_clausum(const SilvaNodus* nodus);
SilvaValor silva_c89_declarator_functionis_internum(const SilvaNodus* nodus);
SilvaValor silva_c89_declarator_functionis_tok_apertum(const SilvaNodus* nodus);
SilvaValor silva_c89_declarator_functionis_parametra(const SilvaNodus* nodus);
SilvaValor silva_c89_declarator_functionis_tok_clausum(const SilvaNodus* nodus);
SilvaValor silva_c89_parametrum_specificatores(const SilvaNodus* nodus);
SilvaValor silva_c89_parametrum_declarator(const SilvaNodus* nodus);
SilvaValor silva_c89_sententia_expressionis_expressio(const SilvaNodus* nodus);
SilvaValor silva_c89_sententia_expressionis_tok_terminator(const SilvaNodus* nodus);
SilvaValor silva_c89_virgula_sinister(const SilvaNodus* nodus);
SilvaValor silva_c89_virgula_tok_operator(const SilvaNodus* nodus);
SilvaValor silva_c89_virgula_dexter(const SilvaNodus* nodus);
SilvaValor silva_c89_assignatio_sinister(const SilvaNodus* nodus);
SilvaValor silva_c89_assignatio_tok_operator(const SilvaNodus* nodus);
SilvaValor silva_c89_assignatio_dexter(const SilvaNodus* nodus);
SilvaValor silva_c89_ternarius_conditio(const SilvaNodus* nodus);
SilvaValor silva_c89_ternarius_tok_quaestio(const SilvaNodus* nodus);
SilvaValor silva_c89_ternarius_verum(const SilvaNodus* nodus);
SilvaValor silva_c89_ternarius_tok_colon(const SilvaNodus* nodus);
SilvaValor silva_c89_ternarius_falsum(const SilvaNodus* nodus);
SilvaValor silva_c89_binarium_sinister(const SilvaNodus* nodus);
SilvaValor silva_c89_binarium_tok_operator(const SilvaNodus* nodus);
SilvaValor silva_c89_binarium_dexter(const SilvaNodus* nodus);
SilvaValor silva_c89_conversio_tok_apertum(const SilvaNodus* nodus);
SilvaValor silva_c89_conversio_typus(const SilvaNodus* nodus);
SilvaValor silva_c89_conversio_tok_clausum(const SilvaNodus* nodus);
SilvaValor silva_c89_conversio_internum(const SilvaNodus* nodus);
SilvaValor silva_c89_unarium_tok_operator(const SilvaNodus* nodus);
SilvaValor silva_c89_unarium_internum(const SilvaNodus* nodus);
SilvaValor silva_c89_magnitudo_expressionis_tok_verbum(const SilvaNodus* nodus);
SilvaValor silva_c89_magnitudo_expressionis_internum(const SilvaNodus* nodus);
SilvaValor silva_c89_magnitudo_typi_tok_verbum(const SilvaNodus* nodus);
SilvaValor silva_c89_magnitudo_typi_tok_apertum(const SilvaNodus* nodus);
SilvaValor silva_c89_magnitudo_typi_typus(const SilvaNodus* nodus);
SilvaValor silva_c89_magnitudo_typi_tok_clausum(const SilvaNodus* nodus);
SilvaValor silva_c89_species_typi_specificatores(const SilvaNodus* nodus);
SilvaValor silva_c89_species_typi_declarator(const SilvaNodus* nodus);
SilvaValor silva_c89_declarator_abstractus_tok_stella(const SilvaNodus* nodus);
SilvaValor silva_c89_declarator_abstractus_qualificatores(const SilvaNodus* nodus);
SilvaValor silva_c89_declarator_abstractus_internum(const SilvaNodus* nodus);
SilvaValor silva_c89_subscriptio_basis(const SilvaNodus* nodus);
SilvaValor silva_c89_subscriptio_tok_apertum(const SilvaNodus* nodus);
SilvaValor silva_c89_subscriptio_index(const SilvaNodus* nodus);
SilvaValor silva_c89_subscriptio_tok_clausum(const SilvaNodus* nodus);
SilvaValor silva_c89_vocatio_functio(const SilvaNodus* nodus);
SilvaValor silva_c89_vocatio_tok_apertum(const SilvaNodus* nodus);
SilvaValor silva_c89_vocatio_argumenta(const SilvaNodus* nodus);
SilvaValor silva_c89_vocatio_tok_clausum(const SilvaNodus* nodus);
SilvaValor silva_c89_accessus_basis(const SilvaNodus* nodus);
SilvaValor silva_c89_accessus_tok_operator(const SilvaNodus* nodus);
SilvaValor silva_c89_accessus_tok_titulus(const SilvaNodus* nodus);
SilvaValor silva_c89_postcrementum_internum(const SilvaNodus* nodus);
SilvaValor silva_c89_postcrementum_tok_operator(const SilvaNodus* nodus);
SilvaValor silva_c89_folium_identificator_tok_valor(const SilvaNodus* nodus);
SilvaValor silva_c89_folium_integer_tok_valor(const SilvaNodus* nodus);
SilvaValor silva_c89_folium_fluitans_tok_valor(const SilvaNodus* nodus);
SilvaValor silva_c89_folium_character_tok_valor(const SilvaNodus* nodus);
SilvaValor silva_c89_folium_chorda_tok_valor(const SilvaNodus* nodus);
SilvaValor silva_c89_error_tokens(const SilvaNodus* nodus);
SilvaValor silva_c89_ambiguus_interpretationes(const SilvaNodus* nodus);
SilvaValor silva_c89_ambiguus_canonica(const SilvaNodus* nodus);
SilvaValor silva_c89_conditionalis_rami(const SilvaNodus* nodus);
SilvaValor silva_c89_conditionalis_finis(const SilvaNodus* nodus);
SilvaValor silva_c89_ramus_sumptus_directiva(const SilvaNodus* nodus);
SilvaValor silva_c89_ramus_sumptus_contentum(const SilvaNodus* nodus);
SilvaValor silva_c89_ramus_sumptus_conditio_id(const SilvaNodus* nodus);
SilvaValor silva_c89_ramus_omissus_directiva(const SilvaNodus* nodus);
SilvaValor silva_c89_ramus_omissus_cruda(const SilvaNodus* nodus);
SilvaValor silva_c89_ramus_omissus_conditio_id(const SilvaNodus* nodus);
/* <<< GENERATUM (silva_coquere): finis superficiei publicae SILVA_C89 <<< */

SilvaValor
silva_c89_construere (
        SilvaPiscina* piscina,
                 int  productio,
    const SilvaValor* valores);
SilvaValor
silva_c89_ambiguum_fabricare (
    SilvaPiscina* piscina,
      SilvaValor  interpretationes,
             int  canonica);


/* ==================================================
 * Anima semantica c89 (M2b, simulatio X): saltatio oraculi.
 * silva_c89_parsare = vocatio una (registratio typedef per
 * uncum praecommissionis + resolutor verus ad commissionem +
 * politica spinae canonicae post). oraculum NULL licet (vacuum
 * intus); oraculum datum typos plagulae ACCIPIT.
 * ================================================== */

extern const SilvaGrammatica SILVA_C89_GRAMMATICA;

SilvaParsura*
silva_c89_parsare (
     SilvaPiscina* piscina,
       const char* via,
       const char* fons,
     unsigned int  mensura,
    SilvaOraculum* oraculum);

/* Eadem cum contextu hospitis (lexica latina, includenda
 * praebita) - grammatica c89 expansione pascitur (M2d). Typi
 * lexici praeonerantur: plagulae lexicae standalone parsantur
 * oraculo dato ante fontem principalem - typedefs earum
 * registrantur ('i8 * t;' declaratio fit, non ambiguum) */
SilvaParsura*
silva_c89_parsare_cum_contextu (
            SilvaPiscina* piscina,
    const SilvaContextus* contextus,
              const char* via,
              const char* fons,
            unsigned int  mensura,
           SilvaOraculum* oraculum);

/* Resolutor verus (filtrum combinationis X10 + oraculum
 * positionale X3 + retentio ignotorum) - pro machinatione
 * propria (silva_parsare/silva_recanonicare directis) */
void
silva_c89_resolutor (
           const SilvaNodus* ambiguum,
        const SilvaOraculum* oraculum,
                       void* datum,
    SilvaResolutioResponsum* responsum);

/* Registratio typorum radice (etiam intra ramos sumptos;
 * elementa ambigua praetermissa) */
void
silva_c89_typos_registrare (
       SilvaValor  radix,
    SilvaOraculum* oraculum);

/* Lexema tituli declaratoris (catena persecuta; NULL si
 * abstractus) - ambulator vistae declarationum */
SilvaToken*
silva_c89_declaratoris_titulus (
    const SilvaNodus* declarator);

/* Politica canonicae super superstites; numerum versorum reddit */
unsigned int
silva_c89_politicam_imponere (
    SilvaCommissio* commissio,
     SilvaOraculum* oraculum);

/* Vista declarationum: ordines TOC (unus per declaratorem; nudae
 * per tag; rami sumpti visitantur; ambigua per spinam canonicam) */
typedef struct SilvaDeclaratioVista {
    const char* genus;    /* titulus generis (kebab, e registro) */
    SilvaChorda titulus;  /* nomen; mensura 0 = anonymum */
    int         linea;
    int         situs;    /* byte_offset */
    int est_typedef;          /* TYPEDEF in specificatoribus */
    int fons_index;           /* plagula lexematis tituli; -1 si
                               * abest (filtrum fons_princeps) */
} SilvaDeclaratioVista;

unsigned int
silva_c89_declarationes_numerus (
    const SilvaParsura* parsura);
int
silva_c89_declaratio_vista (
      const SilvaParsura* parsura,
            unsigned int  index,
    SilvaDeclaratioVista* vista);

/* Subscriptio functionis (M2c): specificatores + declarator
 * octetim ex arbore (sine corpore) - textus ordinis TOC.
 * Ordo vistae ad indicem definitio-functionis sit. */
SilvaScriptura
silva_c89_functionis_subscriptio (
          SilvaPiscina* piscina,
    const SilvaParsura* parsura,
          unsigned int  index);


/* ==================================================
 * Quaestio (QA+QB+QC): selectores CSS-similes super arbores
 * commissas (consilium: project-specs/silva-quaestio-design.md,
 * DECISUS). Tags = tituli generum registri (kebab); combinatores
 * spatium (descendens) et > (filius); unio virgula; * universalis.
 * Tag/locus/pseudo ignotum aut selector malformatus = NULL + causa
 * (fractura CLARA). Ambigua: descensus per lectionem canonicam
 * solam (:lectiones aperit omnes); involucrum ipsum congruibile
 * (tag "ambiguus" aut :ambiguum); nodi ERROR congruibiles (tag
 * "error"). Arbores COMMISSAE exspectantur (pater fixus).
 * ================================================== */

typedef struct SilvaQuaestio SilvaQuaestio;  /* compilata (opaca) */

/* Tabula pseudo-classium usoris (QC, opaca) - impletur ANTE
 * compilationem (pseudo ignotum in compilatione = fractura) */
typedef struct SilvaQuaestioPseudoRegistrum
    SilvaQuaestioPseudoRegistrum;

/* Functio pseudo-classis usoris: nodus sub probatione + argumentum
 * (chorda vacua si sine parenthesibus) + datum registrationis.
 * Non-zephyrum = congruit. */
typedef int (*SilvaQuaestioPseudoFunctio)(const SilvaNodus* nodus,
    SilvaChorda argumentum, void* datum);

/* Captura ligata (QB): gradus catenae congruentis cum $nomine -
 * gradus OMNES ligantur, non subiectum solum */
typedef struct SilvaQuaestioCaptura {
         SilvaChorda  titulus;
    const SilvaNodus* nodus;
} SilvaQuaestioCaptura;

typedef struct SilvaQuaestioResultatum {
    const SilvaNodus* nodus;    /* subiectum congruens */
            SilvaXar* capturae; /* SilvaQuaestioCaptura (valore);
                                 * NULL = catena sine capturis */
} SilvaQuaestioResultatum;

/* Selector -> quaestio compilata (reusabilis trans arbores).
 * Superficies QA+QB+QC: tags, *, spatium, >, virgula, +/~
 * (fratres), [locus op "valor"] (= ^= $= *= et exsistentia; locus
 * PER GENUS; compositum cum tag = validatio compilationis), $nomen
 * (capturae), pseudo-classes: :primus/:ultimus (sine lista
 * continente = filius solus = AMBO), :habet(sel) (descendens
 * congruens - catena intra subarborem confinata), :non(sel),
 * :vocat(f)/:definit(x)/:utitur(x)/:reddit (semantici - CONTINET;
 * genera per nomen, grammaticae absens = numquam congruit),
 * :ambiguum, :lectiones, :sumptus/:omissus. NULL + *causa_out
 * (litterae staticae; NULL licet) si malformatus aut nomen
 * ignotum. */
SilvaQuaestio*
silva_quaestio_compilare (
                  SilvaPiscina*  piscina,
    const SilvaRegistrumCoctum*  tabularium,
                    const char*  selector,
                    const char** causa_out);

/* Ut compilare, sed pseudo-classes usoris ex tabula data agnoscit
 * (registro NULL = nativae solae; functiones in quaestionem
 * copiantur). */
SilvaQuaestio*
silva_quaestio_compilare_cum_registro (
                          SilvaPiscina*  piscina,
            const SilvaRegistrumCoctum*  tabularium,
    const SilvaQuaestioPseudoRegistrum*  registro,
                            const char*  selector,
                            const char** causa_out);

/* Tabulam pseudo-classium vacuam creare. */
SilvaQuaestioPseudoRegistrum*
silva_quaestio_registrum_creare (
    SilvaPiscina* piscina);

/* Pseudo-classem usoris registrare. Zephyrum: argumentum NULL,
 * titulus vacuus/litteris non-tag, aut nomen nativum obumbraret.
 * Titulus idem iterum = renovatio (non-zephyrum). */
int
silva_quaestio_registrare (
    SilvaQuaestioPseudoRegistrum* registro,
                      const char* titulus,
      SilvaQuaestioPseudoFunctio  functio,
                            void* datum);

/* Omnes nodi congruentes sub radice (commissio->radix directa).
 * SilvaXar de SilvaQuaestioResultatum (valore) in piscinam. */
SilvaXar*
silva_quaestio_exsequi (
    const SilvaQuaestio* quaestio,
             SilvaValor  radix,
           SilvaPiscina* piscina);

/* Nodusne unus catenae alicui congruit (maiores per patrem)? */
int
silva_quaestio_congruit (
    const SilvaQuaestio* quaestio,
       const SilvaNodus* nodus);


/* ==================================================
 * Quaestiones nominatae: bibliotheca selectorum commissa
 * (silva/quaestiones.stml; parcum 01KXPV9FPK, 2026-07-31).
 * Entria divitia: titulus + gradus (oculi|invarians) + selector
 * cum $parametris declaratis + causa obligatoria. Validatio in
 * legere - plagula tota valida aut NULL + culpa nominata (selector
 * compilatur per specimen, parametra <-> $loci utrimque, invarians
 * = zero parametra, tituli unici). Substitutio contextu
 * discriminata: valores attributorum citati + argumentum pseudo
 * integrum ($capturae post tagum intactae). Invarians = selector
 * qui ZERO congruentias reddere debet (custodia structuralis;
 * percursus = ./silva/quaestio.sh -invariantia, oculi solum).
 * ================================================== */

typedef enum {
    SILVA_QUAESTIONES_OCULI = 0,  /* relatio - numquam porta */
    SILVA_QUAESTIONES_INVARIANS   /* zero congruentiae = TENET */
} SilvaQuaestionesGradus;

/* Quaestio nominata: unum entrium bibliothecae (lectum, validatum) */
typedef struct SilvaQuaestioNominata {
    SilvaChorda  titulus;
            int  gradus;      /* SilvaQuaestionesGradus */
    SilvaChorda  selector;    /* textus crudus cum $parametris */
       SilvaXar* parametra;   /* SilvaChorda (valore) - declarata */
    SilvaChorda  causa;
} SilvaQuaestioNominata;

/* Argumentum pro parare: par titulus->valor */
typedef struct SilvaQuaestionesArgumentum {
    SilvaChorda titulus;
    SilvaChorda valor;
} SilvaQuaestionesArgumentum;

/* Bibliotheca lecta. tabularium/registro hic servantur - registro
 * per compilationes posteriores (parare) legitur, ergo bibliothecam
 * supervivere debet. */
typedef struct SilvaQuaestiones {
                              SilvaXar* nominatae;
            const SilvaRegistrumCoctum* tabularium;
    const SilvaQuaestioPseudoRegistrum* registro;
} SilvaQuaestiones;

/* Bibliothecam ex chorda legere et TOTAM validare. NULL +
 * *culpa_out (in piscinam formata, entrium nominans) in fractura
 * QUALIBET. registro NULL = pseudo nativae solae. */
SilvaQuaestiones*
silva_quaestiones_legere (
                          SilvaPiscina* piscina,
            const SilvaRegistrumCoctum* tabularium,
    const SilvaQuaestioPseudoRegistrum* registro,
                           SilvaChorda  fons,
                           SilvaChorda* culpa_out);

unsigned int
silva_quaestiones_numerus (
    const SilvaQuaestiones* bibliotheca);

/* Ad indicem; NULL = extra fines */
const SilvaQuaestioNominata*
silva_quaestiones_ad_indicem (
    const SilvaQuaestiones* bibliotheca,
              unsigned int  index);

/* Per titulum; NULL = absens */
const SilvaQuaestioNominata*
silva_quaestiones_invenire (
    const SilvaQuaestiones* bibliotheca,
                const char* titulus);

/* Argumenta in selectorem texere et compilare. argumenta = series
 * PLANA (monstrator + numerus; NULL/0 = nulla) - non Xar, ut
 * hospites (quibus Xar legendus solum est) eam aedificare possint.
 * Fracturae nominatae: argumentum absens/ignotum/iteratum, valor
 * illicitus ('"' '(' ')' vetiti), compilatio. Fructus reusabilis
 * trans arbores. */
SilvaQuaestio*
silva_quaestiones_parare (
                        SilvaPiscina* piscina,
              const SilvaQuaestiones* bibliotheca,
         const SilvaQuaestioNominata* nominata,
    const SilvaQuaestionesArgumentum* argumenta,
                        unsigned int  numerus_argumentorum,
                         SilvaChorda* culpa_out);


/* ==================================================
 * Semantica C89 (M0a): typi + scopi + forma + index — tabulae
 * parallelae super arbores commissas (consilium:
 * project-specs/silva-semantica-design.md DECISUS). Ansa typi =
 * monstrator UNUS: derivati internantur (aequalitas monstratorum
 * EST identitas), tags nominales. Forma arm64 LP64 Apple
 * (long double = 8; long long = extensio recepta — s64!),
 * VERIFICATA contra clang per haruspicem (4,801 assertiones).
 * Diagnostica venenata: TYPUS_C89_ERROR absorbet sine cascata.
 * ================================================== */

typedef enum {
    TYPUS_C89_PRIMITIVUS = 0,
    TYPUS_C89_MONSTRATOR,
    TYPUS_C89_ACIES,
    TYPUS_C89_FUNCTIO,
    TYPUS_C89_STRUCTURA,
    TYPUS_C89_UNIO,
    TYPUS_C89_ENUMERATUS,
    TYPUS_C89_QUALIFICATUS,
    TYPUS_C89_ERROR
} TypusC89Genus;

typedef enum {
    PRIMITIVUM_VACUUM = 0,
    PRIMITIVUM_CHARACTER,
    PRIMITIVUM_CHARACTER_SIGNATUM,
    PRIMITIVUM_CHARACTER_INSIGNATUM,
    PRIMITIVUM_BREVIS,
    PRIMITIVUM_BREVIS_INSIGNATUM,
    PRIMITIVUM_INTEGER,
    PRIMITIVUM_INTEGER_INSIGNATUM,
    PRIMITIVUM_LONGUS,
    PRIMITIVUM_LONGUS_INSIGNATUM,
    PRIMITIVUM_LONGUS_LONGUS,
    PRIMITIVUM_LONGUS_LONGUS_INSIGNATUM,
    PRIMITIVUM_FLUITANS,
    PRIMITIVUM_DUPLEX,
    PRIMITIVUM_DUPLEX_LONGUS,
    PRIMITIVUM_NUMERUS
} TypusC89Primitivum;

/* Forma hospitis: quae de typis C ab hospite pendent (cetera in
 * tribus hospitibus domus eadem). */
typedef struct {
    unsigned int magnitudo_longi;            /* sizeof(long) */
    unsigned int magnitudo_duplicis_longi;   /* sizeof(long double) */
    int          primitivum_magnitudinis;    /* size_t */
    int          primitivum_differentiae;    /* ptrdiff_t */
} SilvaFormaHospitis;

#define QUALIS_CONSTANS   1
#define QUALIS_VOLATILIS  2

typedef struct TypusC89 TypusC89;

typedef struct {
     SilvaChorda  titulus;      /* copia; mensura 0 = anonymum */
        TypusC89* typus;
    unsigned int  offset;       /* octeti; a forma computatus */
             int  est_campus;   /* bitfield (forma tag parcata) */
} TypusC89Membrum;

struct TypusC89 {
    int genus;                 /* TypusC89Genus */
    int ex_systemate;          /* provenientia (haruspex) */

             int forma_computata;
             int in_computatione;
    unsigned int magnitudo_octetorum;
    unsigned int ordinatio;

    union {
        int primitivum;        /* TypusC89Primitivum */
        struct {
            TypusC89* internum;
        } monstrator;
        struct {
            TypusC89* elementum;
                 int  numerus;      /* -1 = incompleta */
        } acies;
        struct {
                TypusC89*  reditus;
                TypusC89** parametra;
            unsigned int   numerus_parametrorum;
                     int   est_variadica;
                     int   est_prototypata;
        } functio;
        struct {
                 SilvaChorda  titulus;
                         int  completa;
             TypusC89Membrum* membra;
                unsigned int  numerus_membrorum;
            const SilvaNodus* declarans;
                         int  habet_campos;
        } tag;
        struct {
                 SilvaChorda  titulus;
                         int  completa;
            const SilvaNodus* declarans;
        } enumeratus;
        struct {
                TypusC89* internum;
            unsigned int  quales;
        } qualificatus;
    } datum;
};

typedef enum {
    SYMBOLUM_VARIABILE = 0,
    SYMBOLUM_FUNCTIO,
    SYMBOLUM_TYPEDEF,
    SYMBOLUM_CONSTANS,
    SYMBOLUM_PARAMETRUM
} SemanticaSymbolumGenus;

#define REPOSITIO_STATICA   1
#define REPOSITIO_EXTERNA   2
#define REPOSITIO_AUTOMATA  4
#define REPOSITIO_REGISTRI  8

/* SYMBOLA = REGISTRATIONES, NON ENTIA (acta sunt fructus):
 * declaratio quaeque symbolum PROPRIUM registrat - prototypus +
 * definitio eiusdem functionis = symbola DUO, quodque cum declarans
 * suo. Enumeratio (symbolum_per_indicem) OMNIA reddit; consumptor
 * qui "ens" vult registrationes plicet, definitione praelata -
 * probatio: silva_c89_definitio_functionis_corpus(declarans)
 * generis alieni SILVA_VALOR_NIHIL reddit. */
typedef struct {
             int  genus;        /* SemanticaSymbolumGenus */
     SilvaChorda  titulus;
        TypusC89* typus;
       long long  valor;        /* CONSTANS solum */
    unsigned int  repositio;
    unsigned int  profunditas;  /* 0 = scopus fili */
             int  ex_systemate;
             int  est_implicitum; /* extern int implicitum
                                       * synthetizatum (M0b C) */
    const SilvaNodus* declarans;    /* implicitis: sedes vocationis */
          SilvaToken* lexema;
                 int  usus;         /* resolutio symbolum invenit
                                     * (codices 69/70) */
} SemanticaSymbolum;

/* Examen (M4a chunk A): severitas + codices diagnosticorum.
 * INFRA = lacuna instrumentorum, numquam iudicium (verdicta ordines
 * INFRA excludunt, ut provisionales). */
typedef enum {
    EXAMEN_VIOLATIO = 0,
    EXAMEN_SUSPECTUM,
    EXAMEN_DOMESTICUM,
    EXAMEN_INFRA
} ExamenSeveritas;

/* Codex stabilis per nuntium - ordo tabulae internae; NE INSERE -
 * adde ante NUMERUS (stabilitas pro vecte differentiali). */
typedef enum {
    EXAMEN_CODEX_REDECLARATIO_GENERIS = 0,
    EXAMEN_CODEX_TAG_SINE_CORPORE,
    EXAMEN_CODEX_ENUMERATIO_SINE_CORPORE,
    EXAMEN_CODEX_ENUMERATOR_NON_CONSTANS,
    EXAMEN_CODEX_TYPUS_NOMINATUS_IGNOTUS,   /* INFRA: LEXICON_DEEST */
    EXAMEN_CODEX_ERROR_IN_SPECIFICATORIBUS,
    EXAMEN_CODEX_SPECIFICATORES_MIXTI,
    EXAMEN_CODEX_MULTISET_PRIMITIVORUM,
    EXAMEN_CODEX_MENSURA_ACIEI,
    EXAMEN_CODEX_ERROR_IN_DECLARATORE,
    EXAMEN_CODEX_GENUS_DECLARATORIS,        /* INFRA: cautela */
    EXAMEN_CODEX_SPECIES_TYPI_EXSPECTATA,
    EXAMEN_CODEX_DECLARATIONES_KR,          /* INFRA: parca */
    EXAMEN_CODEX_CYCLUS_FORMAE,
    EXAMEN_CODEX_FORMA_ACIEI_INCOMPLETAE,
    EXAMEN_CODEX_FORMA_FUNCTIONIS,
    EXAMEN_CODEX_CAMPI_PARCATI,             /* INFRA: parca */
    EXAMEN_CODEX_CHORDA_LATA,               /* INFRA: parca */
    EXAMEN_CODEX_FUGA_INVALIDA,
    EXAMEN_CODEX_LITTERALE_INVALIDUM,
    EXAMEN_CODEX_IDENTIFICATOR_IGNOTUS,
    EXAMEN_CODEX_TYPEDEF_IN_EXPRESSIONE,
    EXAMEN_CODEX_TYPEDEF_VOCATUM,
    EXAMEN_CODEX_OPERANDUM_UNARII,
    EXAMEN_CODEX_OPERANDUM_TILDE,
    EXAMEN_CODEX_DEIECTIO_NON_MONSTRATORIS,
    EXAMEN_CODEX_CREMENTUM_NON_SCALARE,
    EXAMEN_CODEX_MULTIPLICATIVA,
    EXAMEN_CODEX_OPERANDA_NON_INTEGRALIA,
    EXAMEN_CODEX_ADDITIVA_INCOMPATIBILIA,
    EXAMEN_CODEX_SUBTRACTIONIS_INCOMPATIBILIA,
    EXAMEN_CODEX_MOTUS_NON_INTEGRALIA,
    EXAMEN_CODEX_COMPARATIO_INCOMPATIBILIUM,
    EXAMEN_CODEX_BRACCHIA_TERNARII,
    EXAMEN_CODEX_SUBSCRIPTIO_NON_MONSTRATORIS,
    EXAMEN_CODEX_VOCATUS_NON_FUNCTIO,
    EXAMEN_CODEX_SAGITTA_NON_MONSTRATORIS,
    EXAMEN_CODEX_ACCESSUS_NON_STRUCTURAE,
    EXAMEN_CODEX_ACCESSUS_INCOMPLETAE,
    EXAMEN_CODEX_MEMBRUM_IGNOTUM,
    EXAMEN_CODEX_ELISIO_UNCORUM,            /* INFRA: parca */
    /* chunk B (relatio compatibilitatis) - flagrant a chunk C */
    EXAMEN_CODEX_ASSIGNATIO_INCOMPATIBILIS,
    EXAMEN_CODEX_MONSTRATORES_INCOMPATIBILES,
    EXAMEN_CODEX_QUALES_ABIECTI,
    EXAMEN_CODEX_MONSTRATOR_INTEGER,
    /* chunk C (sedes) */
    EXAMEN_CODEX_ASSIGNATIO_NON_LOCUS,
    EXAMEN_CODEX_LOCUS_IMMUTABILIS,
    EXAMEN_CODEX_NUMERUS_ARGUMENTORUM,
    EXAMEN_CODEX_REDDE_CUM_VALORE_IN_VACUO,
    EXAMEN_CODEX_REDDE_SINE_VALORE,     /* SUSPECTUM: legale C89 */
    EXAMEN_CODEX_CONDICIO_NON_SCALARIS,
    EXAMEN_CODEX_VOCATIO_IMPLICITA,     /* SUSPECTUM: est_implicitum */
    EXAMEN_CODEX_REDECLARATIO_INCOMPATIBILIS,
    /* macro domesticum in capite alieno (vendor) expansum -
     * SUSPECTUM; causa in piscina structa (nominat omnia) */
    EXAMEN_CODEX_MACRO_DOMESTICUM_IN_ALIENO,
    /* conversio signi implicita valores non servans (murus
     * i32-insignatus) - DOMESTICUM (legale C89, vexilla domus
     * reiciunt); causa in piscina structa (typos ambos nominat) */
    EXAMEN_CODEX_CONVERSIO_SIGNI,
    /* gradus severi (TOLERA): analysis stricta supra oraculum -
     * suppressibilis commentario "TOLERA CONVERSIO_SIGNI_SEVERA:
     * causa" (linea eadem/praecedens, causa obligatoria); IRRITUM
     * = suppressio quae nihil absorbet aut sine causa */
    EXAMEN_CODEX_CONVERSIO_SIGNI_SEVERA,
    EXAMEN_CODEX_TOLERA_IRRITUM,
    /* comparationes (phasis II): SIGNORUM = paritas -Wsign-compare;
     * VANA = tautologica contra zephyrum (typus communis insignatus
     * aut intervallum sanum; per macra videt - ZEPHYRUM),
     * TOLERA-suppressibilis */
    EXAMEN_CODEX_COMPARATIO_SIGNORUM,
    EXAMEN_CODEX_COMPARATIO_VANA,
    /* CHORDA_NUDA = chorda.datum ad lectorem C sine limite (chorda
     * non terminatur NUL - regula domus); TOLERA-suppressibilis */
    EXAMEN_CODEX_CHORDA_NUDA,
    /* SIGNUM_FORMATI = %u cum argumento signato (clang tacet;
     * directio %d-cum-insignato DECRETO exempta - involutio
     * negativa visibilis diagnostica); TOLERA-suppressibilis */
    EXAMEN_CODEX_SIGNUM_FORMATI,
    /* SENTINELLA_INSIGNATA = redde constantis negativae (per casus)
     * e functione insignata; TOLERA-suppressibilis */
    EXAMEN_CODEX_SENTINELLA_INSIGNATA,
    /* COMPARATIO_DEGRADATA = X <= 0 / 0 >= X insignati (== 0 fit);
     * DORMIT usque ad analysim fluxus (CFG gradus 2) */
    EXAMEN_CODEX_COMPARATIO_DEGRADATA,
    /* FLUXUS-0: SEMITA_SINE_REDDITU = paritas -Wreturn-type (margo
     * CADIT fonte attingibili, functio non vacua); CASUS_LAPSUS /
     * SENTENTIA_INATTINGIBILIS tractibus posterioribus reservati;
     * FRANGE_EXTRA_CONTEXTUM / SALTA_AD_TITULUM_IGNOTUM = VIOLATIO
     * (paritas erroris clang) */
    EXAMEN_CODEX_SEMITA_SINE_REDDITU,
    EXAMEN_CODEX_CASUS_LAPSUS,
    EXAMEN_CODEX_SENTENTIA_INATTINGIBILIS,
    EXAMEN_CODEX_FRANGE_EXTRA_CONTEXTUM,
    EXAMEN_CODEX_SALTA_AD_TITULUM_IGNOTUM,
    /* ANGUSTATIO = latitudo angustior eiusdem signi (paritas
     * -Wconversion directione latitudinis); VARIABILIS/PARAMETRUM
     * INUTILE = paritas -Wunused-variable/-parameter */
    EXAMEN_CODEX_ANGUSTATIO,
    EXAMEN_CODEX_VARIABILIS_INUTILIS,
    EXAMEN_CODEX_PARAMETRUM_INUTILE,
    EXAMEN_CODEX_LECTIO_ININITIATA,
    EXAMEN_CODEX_ININITIATA_QUANDOCUMQUE,
    EXAMEN_CODEX_ININITIATA_FORSITAN,
    EXAMEN_CODEX_ANNOTATIO_MALFORMATA,
    EXAMEN_CODEX_NID_DUPLICATUM,
    EXAMEN_CODEX_IDENTITAS_INVALIDA,
    EXAMEN_CODEX_CONTRACTUS_VIOLATUS,
    EXAMEN_CODEX_CONTRACTUS_STALUS,
    EXAMEN_CODEX_CONTRACTUS_ABSENS,
    EXAMEN_CODEX_SUBTRACTIO_COMPARATA,
    EXAMEN_CODEX_CONTRACTUS_INTERVALLI_VIOLATUS,
    EXAMEN_CODEX_SIGNATUM_COMMIXTUM,
    EXAMEN_CODEX_IDENTIFICATOR_RESERVATUS,
    EXAMEN_CODEX_IDENTIFICATOR_ALIENUS,
    EXAMEN_CODEX_POSTULATA_DESUNT,
    EXAMEN_CODEX_VERNACULUM_ADHIBITUM,
    EXAMEN_CODEX_OBSOLETUM_ADHIBITUM,
    EXAMEN_CODEX_PORTABILE_VIOLATUM,
    /* 89/90 (2026-09-01): standarda aliena, declaratio post sententiam */
    EXAMEN_CODEX_STANDARDUM_ALIENUM,
    EXAMEN_CODEX_DECLARATIO_POST_SENTENTIAM,
    /* 91 (2026-09-25, silva-migratio T17b): extensio compilatoris
     * (__attribute__) in codice domus - violatio suppressibilis */
    EXAMEN_CODEX_EXTENSIO_COMPILATORIS,
    /* 92-95 (2026-10-10, credo II T7): mores credo - status non
     * purgatus, sectio sine assertione, suita mutata (violatio domus),
     * titulus manu impressus (domesticum) */
    EXAMEN_CODEX_CREDO_STATUS_NON_PURGATUS,
    EXAMEN_CODEX_CREDO_SECTIO_SINE_ASSERTIONE,
    EXAMEN_CODEX_CREDO_SUITA_MUTATA,
    EXAMEN_CODEX_CREDO_TITULUS_IMPRESSUS,
    /* 96 (2026-10-14, spec canalis-lectionum): vocatio IO cruda
     * extra canalem lectionum (filum) - violatio domus; debita per
     * silva_c89_semantica_debita_applicare ad domesticum */
    EXAMEN_CODEX_CANALIS_PRAETERITUS,
    /* 97 (2026-10-24, fabrica-8): scriptura cruda extra canalem
     * lectionum (remove, unlink, rename, mkdir, rmdir, chmod, symlink,
     * utime; fopen modo 'w'/'a'/'+') - sine debitis */
    EXAMEN_CODEX_SCRIPTURA_PRAETERITA,
    EXAMEN_CODEX_NUMERUS
} ExamenCodex;

/* Licentia assignationis (iudicium directionale 6.3.16.1) */
typedef enum {
    EXAMEN_LICET = 0,          /* nulla conversio (typi identici) */
    EXAMEN_LICET_CONVERSIO,    /* licita cum conversione ad finem */
    EXAMEN_VETITUM             /* violatio - codex_out dicit quae */
} ExamenLicentia;

/* Diagnosticum v2 (M4a chunk A): positio materializata tempore
 * additionis; vita viae = vita parsurae ambulationis. */
typedef struct {
    const SilvaNodus* nodus;        /* NULL licet */
          const char* causa;        /* litterae staticae (ex tabula);
                                     * MACRO_DOMESTICUM_IN_ALIENO in
                                     * piscina struit (nominat) */
             int codex;        /* ExamenCodex */
             int severitas;    /* ExamenSeveritas */
             int provisionale; /* sub AMBIGUO retento */
     SilvaChorda via;          /* radicis; vacua si ignota */
    unsigned int linea;        /* 1-basata; 0 si ignota */
    unsigned int columna;      /* 1-basata; 0 si ignota */
    unsigned int longitudo;    /* octeti lexematis primi
                                     * (radicis); 0 si ignota */
    int fons_index;   /* fons radicis (catena:
                                     * silva_inclusionis_catena_
                                     * scribere); -1 ignotus */
    const SilvaNodus* socius;       /* sedes cognata; NULL licet */
} SemanticaDiagnosticum;

typedef struct SilvaSemantica SilvaSemantica;   /* opaca */

/* Forma hospitis nominati ("macos", "linux", "windows"); NULL si
 * ignotus aut nomen NULL. */
const SilvaFormaHospitis*
silva_c89_forma_hospitis (
    const char* hospes);

/* Formam ponit sub qua semanticae POSTHAC creatae typant (status
 * processus unus; semantica creata copiam suam servat). NULL =
 * hospes nativus, qui et sine vocatione valet. 0: hospes ignotus,
 * forma prior manet. */
int
silva_c89_formam_hospitis_ponere (
    const char* hospes);

/* Analysis totius fili super arborem commissam (ordine fontis,
 * registra-ante-usum; rami sumpti; canonica ambiguorum; K&R
 * parca). Numquam ruit. */
SilvaSemantica*
silva_c89_semantica_analysare (
          SilvaPiscina* piscina,
    const SilvaParsura* parsura);

/* Ut supra, symbola systematis prius harvestata (systema =
 * parsura systema_c89.h; NULL licet = simplex) */
SilvaSemantica*
silva_c89_semantica_analysare_cum_systemate (
          SilvaPiscina* piscina,
    const SilvaParsura* parsura,
    const SilvaParsura* systema);

/* Debita canalis (codex 96): textus = 'via<TAB>causa' per lineam
 * ('#' commentarium, './' ignoratur); via inscripta -> 96 ad
 * domesticum. Reddit non-nihil si inscripta. Purum. */
#define SILVA_VIA_DEBITORUM_CANALIS \
    "silva/probationes/fixa/examinis/canalis_debita.tsv"
int
silva_c89_semantica_debita_applicare (
          SilvaSemantica* sem,
     const SilvaChorda* via,
     const SilvaChorda* textus);

/* Symbola in oraculum fundere (typedef -> typi; cetera ->
 * NON-typi, oraculum trivalens) - praeoneratio et clausura */
unsigned int
silva_c89_semantica_oraculum_augere (
    const SilvaSemantica* sem,
           SilvaOraculum* oraculum);

/* Quot ambigua retenta adhuc INDECISA (voca
 * silva_oraculum_responsa_vacare ante pro statu recenti) */
unsigned int
silva_c89_ambigua_indecisa_numerare (
    const SilvaCommissio* commissio,
     const SilvaOraculum* oraculum);

/* Clausura (M0b DECISUS 2, emendatum 2026-11-04): analysis prima ->
 * symbola in oraculum -> recanonicare -> secunda SOLUM si aliquid
 * versum (analysis pura: prima EST analysis post ultimum
 * recanonicare). PROBANS: secunda semper, signa collata ubi nihil
 * versum (discrepantiae != 0 = analysis non pura). oraculum NULL =
 * analysis una; fructus NULL licet. Formulam ne transcribas. */
typedef enum {
    SILVA_CLAUSURA_ORDINARIA = 0,
    SILVA_CLAUSURA_PROBANS
} SilvaClausuraModus;

#define SILVA_DISCREPANTIA_NODI         1
#define SILVA_DISCREPANTIA_SYMBOLA      2
#define SILVA_DISCREPANTIA_DIAGNOSTICA  4

typedef struct {
    unsigned int versae;          /* lectiones canonicae versae */
    int          clausa;          /* clausura acta */
    int          secunda;         /* analysis secunda acta */
    unsigned int discrepantiae;   /* SILVA_DISCREPANTIA_* */
} SilvaClausuraFructus;

SilvaSemantica*
silva_c89_semantica_analysare_clausa (
            SilvaPiscina* piscina,
      const SilvaParsura* parsura,
      const SilvaParsura* systema,
           SilvaOraculum* oraculum,
                      int modus,
    SilvaClausuraFructus* fructus);

/* Quaestio symboli (a scopo fili post analysem) */
SemanticaSymbolum*
silva_c89_symbolum_invenire (
    SilvaSemantica* sem,
       SilvaChorda  titulus);

/* Index: omnia symbola creata (cum profunditate) - saltuarius
 * saltus typorum = consumptor primus nominatus */
unsigned int
silva_c89_symbola_numerus (
    const SilvaSemantica* sem);
const SemanticaSymbolum*
silva_c89_symbolum_per_indicem (
    const SilvaSemantica* sem,
            unsigned int  index);

/* Relatio compatibilitatis C89 6.1.2.6 (examen chunk B) - pura,
 * symmetrica; ERROR absorbet; tags nominales; enum <-> int. */
int
silva_c89_typi_compatibiles (
    TypusC89* a,
    TypusC89* b);

/* Iudicium directionale assignationis (6.3.16.1; etiam initiator
 * scalaris/argumentum prototypatum/redde). Reddit ExamenLicentia;
 * sub VETITO codex_out (NULL licet) codicem violationis fert. */
int
silva_c89_assignationem_iudicare (
      SilvaSemantica* sem,
    const SilvaNodus* nodus_valoris,
            TypusC89* finis,
            TypusC89* valoris,
                 int* codex_out);

/* Tabula codicum quaerenda (causa + severitas per codicem) */
const char*
silva_c89_codicis_causa (
    int codex);
int
silva_c89_codicis_severitas (
    int codex);

unsigned int
silva_c89_diagnostica_numerus (
    const SilvaSemantica* sem);
const SemanticaDiagnosticum*
silva_c89_diagnosticum_per_indicem (
    const SilvaSemantica* sem,
            unsigned int  index);

/* Forma pigra: VERUM si magnitudo/ordinatio (et offsets) validae */
int
silva_c89_formam_computare (
    SilvaSemantica* sem,
          TypusC89* typus);

/* Singuli primitivi (aequalitas monstratorum = identitas) */
TypusC89*
silva_c89_typus_primitivum (
    SilvaSemantica* sem,
               int  primitivum);


/* ==================================================
 * Typatio expressionum (M0b) - tabula parallela nodus ->
 * {typus naturalis, typus conversus}: naturalis = typus proprius
 * SINE lapsu (acies manet acies - sizeof rectum); conversus =
 * conversio scopo applicata (lapsus/UAC/assignatio/argumentum/
 * reditus) aut NIHIL. Quaestiones canonicae-consciae (involucrum
 * ambiguum aut lectionem des, idem redditur). NB typatio RELATIVA
 * CANONICAE est: post recanonicare analysim NOVAM fac (percursus
 * bis analysat). Contractus demissionis officinae.
 * ================================================== */

const TypusC89*
silva_c89_typus_expressionis (
    const SilvaSemantica* sem,
        const SilvaNodus* nodus);
/* NIHIL = nulla conversio scopo applicata */
const TypusC89*
silva_c89_conversio_expressionis (
    const SilvaSemantica* sem,
        const SilvaNodus* nodus);
unsigned int
silva_c89_typationes_numerus (
    const SilvaSemantica* sem);

/* Redditor typorum (LEGATUS chunk 0): typus -> textus latinus
 * C-stili in buffer datum (NUL appenso). Functiones = signatura
 * "reditus(parametra)"; acies = "T[n]" / "T[]"; aggregata anonyma
 * = "<anonyma>" (typedef tag anonymum baptizat titulo suo). Redde
 * octetos scriptos; 0 = irreddibilis (error / spatium deficiens)
 * - buffer tunc vacuus. */
unsigned int
silva_c89_typum_scribere (
    const TypusC89* t,
              char* buffer,
      unsigned int  capacitas);


/* ==================================================
 * Exporta demissionis (M1a Chunk A; officina-m1-spec §II)
 * ================================================== */

/* Symbolum sedis usus (folium-identificator aut vocatus
 * vocationis, etiam implicitus). Canonicae-conscia et RELATIVA
 * CANONICAE ut typatio. NIHIL si non resoluta. */
const SemanticaSymbolum*
silva_c89_symbolum_nodi (
    const SilvaSemantica* sem,
        const SilvaNodus* nodus);
unsigned int
silva_c89_nexus_numerus (
    const SilvaSemantica* sem);

/* Expressio constans integralis C89 -> valor (VERUM si constans).
 * folium-integer/-character, constantes enumerorum, unarium,
 * binarium, ternarius, conversio, magnitudo-typi/-expressionis. */
int
silva_c89_constans_aestimare (
      SilvaSemantica* sem,
    const SilvaNodus* expressio,
           long long* valor_out);

/* Octeti chordae litteralis DECODATI (fugae solutae, fragmenta
 * adiacentia coniuncta) in piscinam datam. SINE nullo terminali -
 * materia data (acies.numerus = octeti + 1; nullum ex typo).
 * FALSUM: L-chorda (parca), fuga invalida, nodus non chorda. */
int
silva_c89_chorda_decodere (
        SilvaPiscina* piscina,
    const SilvaNodus* nodus,
         SilvaChorda* octeti_out);


/* ==================================================
 * Annotationes STML (stratum identitatis et intentionis)
 *
 * Commentarium cuius contentum primum non-spatium tag STML apertum
 * est ANNOTATIO est - collectum, purgatum (decoratio ' * ' exuta),
 * per stml_legere parsatum, unitati supremae affixum. Ancoratum
 * quod parsare nequit in fructu MANET (parsata falsum + positiones)
 * - numquam tacite prosa. Subcopia stml LEGENDI hic exposita;
 * scriptio/mutatio stml intra silva.c manent.
 * ================================================== */

/* internamentum praenuntiatum (opacum; creare + tradere) */
typedef struct SilvaInternamentumChorda SilvaInternamentumChorda;

SilvaInternamentumChorda*
silva_internamentum_creare (
    SilvaPiscina* piscina);

typedef enum {
    STML_NODUS_DOCUMENTUM   = 1,
    STML_NODUS_ELEMENTUM    = 2,
    STML_NODUS_TEXTUS       = 3,
    STML_NODUS_COMMENTUM    = 4,
    STML_NODUS_PROCESSIO    = 5,
    STML_NODUS_DOCTYPE      = 6,
    STML_NODUS_TRANSCLUSIO  = 7
} SilvaStmlNodusGenus;

typedef enum {
    STML_CAPTIO_NIHIL       = 0,
    STML_CAPTIO_ANTE        = 1,
    STML_CAPTIO_RETRO       = 2,
    STML_CAPTIO_FARCIMEN    = 3
} SilvaStmlCaptioDirectio;

typedef enum {
    STML_SUCCESSUS                   = 0,
    STML_ERROR_MEMORIA               = 1,
    STML_ERROR_SYNTAXIS              = 2,
    STML_ERROR_TAG_NON_CLAUSUM       = 3,
    STML_ERROR_TAG_IMPROPRIE        = 4,
    STML_ERROR_ATTRIBUTUM            = 5,
    STML_ERROR_VACUUM_INPUT          = 6,
    STML_ERROR_CAPTIO                = 7,
    /* recusationes '<tag\>' (spec triviae §1.4) - causa in
     * result.error nominatur */
    STML_ERROR_MULTILINEA            = 8
} SilvaStmlStatus;

typedef struct {
    SilvaChorda* titulus;    /* internata */
    SilvaChorda* valor;      /* internata ("true" pro boolean) */
    SilvaChorda* spatia_ante; /* trivia intra tagum (§1.6): spatium
                               * ante attributum; NIHIL = unicum
                               * canonicum */
} SilvaStmlAttributum;

typedef struct SilvaStmlNodus {
    SilvaStmlNodusGenus  genus;
            SilvaChorda* titulus;     /* elementorum */
            SilvaChorda* valor;       /* textus/commenti/PI */
               SilvaXar* attributa;   /* SilvaStmlAttributum */
               SilvaXar* liberi;      /* SilvaStmlNodus* */
    struct SilvaStmlNodus*  parens;
    unsigned int linea;       /* linea fontis, 1-basata;
                                          * 0 = non e parsatione */
    unsigned int positus_initium; /* extensio octetorum
                                          * [initium, finis) in fonte
                                          * PARSATO: tag aperiens
                                          * usque post claudens; 0/0
                                          * si non e parsatione */
               unsigned int positus_finis;
                        int crudus;
    SilvaStmlCaptioDirectio captio_directio;
               unsigned int captio_numerus;
                        int clausura_anonyma; /* clausum per </> -
                                               * scriptor formam
                                               * authoris servat */
            int  fragmentum;
    SilvaChorda* fragmentum_id;
    SilvaChorda* augmentum_clavis; /* '<% &clavis;>' -
                                               * clavis VERBATIM
                                               * sigillata; NIHIL =
                                               * elementum
                                               * ordinarium */
    SilvaChorda* attributum_titulus; /* '<@titulus=>' -
                                               * elementum attributi
                                               * (par. 6.3): titulus
                                               * '@' geritur, nomen
                                               * attributi HIC;
                                               * NIHIL = elementum
                                               * ordinarium; vacuum
                                               * = sepulcrum */

    /* TRIVIA (spec triviae §1): valor est sensus, spatium album
     * dispositio iuxta eum lata. NIHIL = nullum. Lex possessoris
     * §1.2: cursus inter nodos per primam '\n' INCLUSIVE prioris
     * est (post), residuum sequentis (ante). Scriptor fidelis
     * verbatim reassuit. */
    SilvaChorda* spatia_ante;
    SilvaChorda* spatia_post;
    SilvaChorda* spatia_clausurae; /* interius ante tag
                                               * claudens; documento
                                               * cauda plagulae */
    SilvaChorda* spatia_intra_tagum; /* ante '>' (§1.6) */

    /* '<tag\>' (§1.4): lineae novae contentum, dedentatio in
     * parsatione, praefixum in 'indentatio' conditum */
            int  multilinea;
    SilvaChorda* indentatio;
} SilvaStmlNodus;

typedef struct {
                int  successus;
     SilvaStmlNodus* radix;
     SilvaStmlNodus* elementum_radix;
    SilvaStmlStatus  status;
       unsigned int  linea_erroris;
       unsigned int  columna_erroris;
        SilvaChorda  error;
                int  crlf_canonicalizatum; /* '\r\n' -> '\n' in
                                            * introitu factum (§3) */
} SilvaStmlResultus;

SilvaStmlResultus
silva_stml_legere (
                 SilvaChorda  input,
                SilvaPiscina* piscina,
    SilvaInternamentumChorda* intern);
SilvaStmlNodus*
silva_stml_invenire_liberum (
    SilvaStmlNodus* nodus,
        const char* titulus);
SilvaChorda*
silva_stml_attributum_capere (
    const SilvaStmlNodus* nodus,
              const char* titulus);
int
silva_stml_attributum_habet (
    const SilvaStmlNodus* nodus,
              const char* titulus);
SilvaChorda
silva_stml_textus_internus (
    SilvaStmlNodus* nodus,
      SilvaPiscina* piscina);
unsigned int
silva_stml_numerus_liberorum (
    SilvaStmlNodus* nodus);
SilvaStmlNodus*
silva_stml_liberum_ad_indicem (
    SilvaStmlNodus* nodus,
      unsigned int  index);

/* DISTRIBUTIO (proiectio contenti secunda, 2026-08-27): involucra
 * (elementa nominata quorum liberi fragmenta anonyma sunt) in
 * fratres typo involucri dissolvuntur; attributa descendunt
 * (item-vincit; sepulcrum '<@x=/>' delet); mixtura = vitium.
 * Arbor originalis intacta - proiectio clonat. */
typedef enum {
    STML_DISTRIBUTIO_BENE    = 0,
    STML_DISTRIBUTIO_MIXTA   = 1,  /* anonymi/nominati mixti */
    STML_DISTRIBUTIO_MEMORIA = 2
} SilvaStmlDistributioVitium;

typedef struct {
                           int  successus;
                SilvaStmlNodus* radix_distributa; /* arbor NOVA */
    SilvaStmlDistributioVitium  vitium;
                  unsigned int  linea;    /* liberi peccantis */
                   SilvaChorda  titulus;  /* involucri peccantis */
} SilvaStmlDistributioResultus;

SilvaStmlDistributioResultus
silva_stml_distribuere (
              SilvaStmlNodus* radix,
                SilvaPiscina* piscina,
    SilvaInternamentumChorda* intern);

typedef enum {
    SILVA_ANNOTATIO_SUPRA = 0,   /* supra unitatem sequentem */
    SILVA_ANNOTATIO_INTERIOR,    /* intra unitatem continentem */
    SILVA_ANNOTATIO_PLAGULA      /* scopus plagulae */
} SilvaAnnotatioModus;

typedef struct {
     SilvaChorda textus;          /* corpus purgatum */
     SilvaChorda crudum;          /* octeti pleni delimitatoribus */
             int fons_index;
    unsigned int linea;          /* 1-basata */
    unsigned int columna;
             int byte_offset;

    SilvaAnnotatioModus  modus;
       const SilvaNodus* unitas;  /* NIHIL = PLAGULA */

                int  parsata;
     SilvaStmlNodus* documentum; /* radix documenti */
     SilvaStmlNodus* arbor;      /* elementum primum; NIHIL fractum */
    SilvaStmlStatus  status;
       unsigned int  linea_erroris;   /* intra textum purgatum */
       unsigned int  columna_erroris;
        SilvaChorda  error;
} SilvaAnnotatio;

/* Xar de SilvaAnnotatio (per valorem), ordo fluminis; intern NIHIL
 * licet. Unitates: Xar de SilvaNodus*, ordo fontis. */
SilvaXar*
silva_annotationes_colligere (
                SilvaPiscina* piscina,
          const SilvaParsura* parsura,
    SilvaInternamentumChorda* intern);
SilvaXar*
silva_annotationes_unitates (
          SilvaPiscina* piscina,
    const SilvaParsura* parsura);


/* ==================================================
 * Arbor: parse trees <-> canonical STML (M1)
 *
 * Trees project to STML documents and load back. Node genus is the
 * element tag verbatim, a locus is a wrapper element, lexemes take a
 * "lex-" prefix (the namespaces are NOT disjoint - "assignatio" is
 * both a node genus and a lexeme genus).
 *
 * Positions are NEVER written: the envelope carries an anchor and
 * everything else is derived at load. A canonical document must not
 * be able to lie.
 *
 * M1 LIMIT: a token whose origin is not FONS (i.e. produced by macro
 * expansion) is REFUSED by the writer, mirroring silva_scribere's
 * expansion boundary. Serialising it faithfully needs its origo
 * chain, which references tokens that are not in the tree; that pool
 * is M2. The refusal is loud and named, never a silent omission.
 * ================================================== */

#define SILVA_ARBOR_SIGILLI_LONGITUDO 8
#define SILVA_ARBOR_TAG_CAPACITAS     64
#define SILVA_ARBOR_VIA_CAPACITAS     256

/* Registry seal: FNV-1a over genera + loci, 8 lowercase hex digits.
 * TOTAL rather than a sample - the registry struct is exactly two
 * arrays plus their counts, so walking both covers all of it. A
 * document carries its seal; the loader REFUSES on mismatch, because
 * a tree judged by the wrong vocabulary is a lie. */
SilvaChorda
silva_arbor_sigillum (
                  SilvaPiscina* piscina,
    const SilvaRegistrumCoctum* tabularium);

/* Name lookups. The locus lookup is genus-SCOPED and must be: locus
 * names are not globally unique ("corpus" is a locus of
 * definitio-functionis but not of the genus "corpus"). Returns -1 if
 * unknown. Titles are NOT NUL-terminated - a length is required. */
int
silva_arbor_genus_index (
    const SilvaRegistrumCoctum* tabularium,
                    const char* titulus,
                  unsigned int  mensura);
int
silva_arbor_locus_index (
    const SilvaRegistrumCoctum* tabularium,
                           int  genus_index,
                    const char* titulus,
                  unsigned int  mensura);

/* Fixed spelling of a lexeme genus ("auto", "[", "->"); NULL when the
 * genus carries a VARIABLE spelling (identifiers, literals, trivia)
 * and the value must therefore be carried in the document. */
const char*
silva_arbor_orthographia (
    SilvaLexemaGenus genus);
int
silva_arbor_valor_portandus (
    SilvaLexemaGenus genus);

/* Lexeme tag mangling: "lex-" + lowercase name, '_' -> '-'. Writes
 * NUL-terminated; returns the length written, or 0 on bad genus or
 * insufficient capacity. The reverse runs the forward mangling and
 * compares, so the two directions cannot drift. */
unsigned int
silva_arbor_lexema_tag (
    SilvaLexemaGenus  genus,
                char* buffer,
        unsigned int  capacitas);
SilvaLexemaGenus
silva_arbor_lexema_ex_tag (
      const char* tag,
    unsigned int  mensura);

/* Where a silva value landed in the EMITTED document: byte extent
 * [initium, finis) of ITS element (opening tag through closing).
 * The document itself deliberately carries no positions (sedes
 * derivatae); this table is how a consumer maps tree values to
 * document bytes without re-deriving the writer's layout.
 * clavis is the same SilvaNodus* / SilvaToken* the caller already
 * holds in the parse tree (est_lexema selects which). A shared
 * lexeme appears ONCE - its definition site; transclusions point,
 * they do not repeat. Locus wrappers and trivia are not recorded:
 * values, not document furniture. First consumer: the laboratorium
 * inspector (0032). */
typedef struct SilvaArborSedes {
      const void* clavis;      /* SilvaNodus* or SilvaToken* */
             int  est_lexema;
    unsigned int  initium;     /* byte offset, INCLUSIVE */
    unsigned int  finis;       /* byte offset, EXCLUSIVE */
} SilvaArborSedes;

/* Compression census - the writer measures its own coverage (a
 * dead template family leaves VALID uncompressed output: byte
 * gates stay green, only size grows - so presence is asserted,
 * never pinned counts). */
typedef struct SilvaArborCensusCompressionis {
    unsigned int spatia_vocationes;    /* <<#@post/ante-spatia>> */
    unsigned int folia_formae;         /* '@m-' head definitions */
    unsigned int folia_vocationes;     /* '@m-' call sites */
    unsigned int parametra_visa;       /* <parametrum> candidates */
    unsigned int parametra_compressa;  /* family matches */
} SilvaArborCensusCompressionis;

/* Writer result - same shape as SilvaScriptura (loud failure: a
 * static causa plus the offending node, never a silent omission). */
typedef struct SilvaArborScriptura {
                 int  successus;
         SilvaChorda  textus;   /* STML bytes; empty on failure */
          const char* causa;    /* static diagnostic; NULL if well */
    const SilvaNodus* sedes;    /* failing node; NULL permitted */

    /* Sedes table (SilvaXar of SilvaArborSedes), in write order
     * (post-order of closing). Filled by scribere_parsuram; NULL
     * on failure AND from the subtree writer - a NAMED privation,
     * door open when a consumer pulls. */
    SilvaXar* sedes_valorum;

    /* Filled by scribere_parsuram; zeroed by the subtree writer
     * (subtree documents carry no definition head). */
    SilvaArborCensusCompressionis census;
} SilvaArborScriptura;

/* grammatica is a PARAMETER, not derived: the registry cannot name
 * itself (there is no version or identity field anywhere in the
 * tables). The seal distinguishes grammars cryptographically; this
 * name is for humans.
 * expansio is REQUIRED - the fons table lives on it and a bare node
 * cannot resolve fons_index. intern may be NULL (lazily created). */
SilvaArborScriptura
silva_arbor_scribere_nodum (
                  SilvaPiscina* piscina,
              const SilvaNodus* nodus,
    const SilvaRegistrumCoctum* tabularium,
                    const char* grammatica,
           const SilvaExpansio* expansio,
      SilvaInternamentumChorda* intern);

/* Comparison mode. What a position MEANS depends on where the tree
 * came from, so the caller says which question is being asked:
 *   STRUCTURALIS - positions ignored. A transform that MOVES a
 *                  subtree leaves the same tree.
 *   FIDELITAS    - positions compared. Round-trip mode: the document
 *                  carries no positions, so this is what verifies the
 *                  derivation.
 * PROVENANCE (sourced vs synthetic) is compared in BOTH modes: it is
 * a structural fact about the token, not a coordinate. */
typedef enum SilvaArborComparatioModus {
    SILVA_ARBOR_COMPARATIO_STRUCTURALIS = 0,
    SILVA_ARBOR_COMPARATIO_FIDELITAS
} SilvaArborComparatioModus;

/* The FIRST divergence, named. A bare boolean is useless in a gate
 * over a corpus - it turns every failure into a manual bisect. */
typedef struct SilvaArborDifferentia {
          const char* campus;    /* diverging field; NULL if equal */
    const SilvaNodus* nodus_a;
    const SilvaNodus* nodus_b;
    const SilvaToken* lexema_a;  /* NULL unless lexical */
    const SilvaToken* lexema_b;
                 int  locus;     /* -1 if not applicable */
                 int  index;     /* -1 if not applicable */
                char  via[SILVA_ARBOR_VIA_CAPACITAS];  /* genus.locus trail */
} SilvaArborDifferentia;

/* Non-zero if equal. differentia may be NULL.
 * pater is compared by NULLITY and for INTERIOR nodes only: the
 * parentage of the comparison roots lies outside the comparison.
 * DELIBERATELY BLIND to nothing in particular - see the M1 gate's
 * header for what the two round-trip oracles do and do not cover. */
int
silva_arbor_aequalis (
             const SilvaNodus* a,
             const SilvaNodus* b,
    SilvaArborComparatioModus  modus,
        SilvaArborDifferentia* differentia);

/* Reader failure: a static causa plus the DOCUMENT LINE. A fault
 * without a line is a hunt, not a diagnostic. */
typedef struct SilvaArborVitium {
      const char* causa;   /* NULL if well */
    unsigned int  linea;   /* 1-based; 0 if unknown */
} SilvaArborVitium;

/* Validates BEFORE building: envelope, grammatica, SEAL, every genus
 * and locus known, locus species vs content, value present iff the
 * genus is variable-spelling. Builds through the checked path, and
 * polices LISTA_MIXTA element kinds itself.
 * Returns NULL plus a named vitium on refusal. A document with no
 * anchor is legitimate - that is an AUTHORED tree, and it keeps line
 * structure while leaving coordinates unset. */
SilvaNodus*
silva_arbor_legere (
                  SilvaPiscina* piscina,
      SilvaInternamentumChorda* intern,
                   SilvaChorda  textus,
    const SilvaRegistrumCoctum* tabularium,
                    const char* grammatica,
              SilvaArborVitium* vitium);

/* WHOLE-FILE serialization (M2). The node surface above projects a
 * SUBTREE; this projects an entire SilvaParsura, which additionally
 * carries everything living OUTSIDE the node tree: consumed directive
 * lines, conditional regions with their untaken arms, the EOF token's
 * trailing trivia, the fons index->path table, function-like macro
 * invocation extents, and invocations whose expansion produced no
 * tokens at all.
 *
 * The round trip
 *     parse -> scribere_parsuram -> legere_parsuram -> scribere_fontem
 * reproduces the source file BYTE FOR BYTE. Verified over 232 files
 * (78 plain C + 154 latinized), matching what silva's own emitter
 * achieves without STML in the loop.
 *
 * fons_index selects WHICH file to project: a parse spans its whole
 * include closure, and the document describes one file of it - pass
 * parsura->fons_princeps for the main source. The document therefore
 * carries only that file's directives, which is why comparing whole-
 * parse totals against a loaded document is comparing unlike things.
 *
 * intern may be NULL (lazily created). */
SilvaArborScriptura
silva_arbor_scribere_parsuram (
                  SilvaPiscina* piscina,
            const SilvaParsura* parsura,
    const SilvaRegistrumCoctum* tabularium,
                    const char* grammatica,
                           int  fons_index,
      SilvaInternamentumChorda* intern);

SilvaParsura*
silva_arbor_legere_parsuram (
                  SilvaPiscina* piscina,
      SilvaInternamentumChorda* intern,
                   SilvaChorda  textus,
    const SilvaRegistrumCoctum* tabularium,
                    const char* grammatica,
              SilvaArborVitium* vitium);

/* Parsura comparison, same two modes as silva_arbor_aequalis. Names
 * the FIRST divergence rather than returning a bare boolean: over a
 * corpus, an unnamed failure is a manual bisect. */
int
silva_arbor_parsurae_aequales (
           const SilvaParsura* a,
           const SilvaParsura* b,
    SilvaArborComparatioModus  modus,
        SilvaArborDifferentia* differentia);

/* ==================================================
 * Host lexicon (silva/fontes/silva_lexicon_hospitis.h)
 * ================================================== */

/* The host this binary was built for: "macos", "linux", "windows". */
const char*
silva_lexicon_hospes_nativus (
    void);

/* Path of the host's supplement from the repository root
 * ("silva/fontes/systema_linux.h",
 * "silva/fontes/systema_posix_windows.h"); NULL = the host has none
 * (macos: the common text stands whole). A composed text ends with
 * an absence mark, <absentia capita="a.h,b.h"/> in a comment, when
 * the supplement calls any section absent. */
const char*
silva_lexicon_hospitis_via (
    const char* hospes);

/* Path of the host's supplement to silva/fontes/systema_c89.h
 * ("silva/fontes/systema_c89_linux.h", "..._windows.h"); NULL = none
 * (macos) or unknown host. Composed by the same function. */
const char*
silva_lexicon_hospitis_via_c89 (
    const char* hospes);

/* Compose the common system text (silva/fontes/systema_posix.h) with
 * a host supplement, section by section, in the common text's order.
 * A section matches by title (caput= or semper=) AND occurrence
 * number. 'hospitis' NULL returns 'commune' itself. NULL = error,
 * 'causa' names the section. '*nondum' receives the count of
 * sections not yet examined (may be NULL). */
const char*
silva_lexicon_hospitis_componere (
    SilvaPiscina* piscina,
      const char* commune,
    unsigned int  mensura_communis,
      const char* hospitis,
    unsigned int  mensura_hospitis,
    unsigned int* mensura_out,
    unsigned int* nondum,
            char* causa,
    unsigned int  capacitas_causae);

#endif /* SILVA_H */
