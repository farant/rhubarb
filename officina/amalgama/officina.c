/* officina.c - GENERATUM (amalgamator) - NE MANU EDITES
 *
 * Medulla (IR registrorum) + forma textualis + demissio in
 * plagula una (SQLite modo). DEPENDENTIA EXTERNA UNICA:
 * silva.h (officina a silva pendet EX ARCHITECTURA) -
 * compila cum -I<radix>/silva/amalgama et conecte silva.c.
 * Fons veritatis: officina/fontes/ + bibliothecae vendicatae
 * in lib/. Regenerare: officina/amalgamare.sh
 */

#include "silva.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <pthread.h>
#include <libkern/OSCacheControl.h>
#include <math.h>
#include <time.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <signal.h>
#include <dirent.h>
#include <setjmp.h>
#include <stddef.h>
#include <sys/ucontext.h>

/* ================= officina.h (verbatim) ================= */
/* officina.h - Medulla: IR registrorum linearis (interfacies publica)
 *
 * MANU SCRIPTUM, C89 vanilla - definitiones latinae numquam trans
 * limitem publicum transeunt. Structurae PELLUCIDAE: campi ordine
 * EXACTO fontium (definitiones hae solae in TU amalgamato - deriva
 * compilationem frangit). Vocabularium SIGNATUM:
 * officina/vocabularium-medullae.md.
 *
 * Regulae typorum domus: i32 = unsigned int EXACTE, s32 = int,
 * s64 = long long, f64 = double, b32 = int, chorda = OfficinaChorda
 * (mensura + datum, NON NUL-terminata).
 *
 * Provenientia: instructiones origo (SilvaNodus*) ferunt; hospites
 * qui silva.h quoque includunt eundem tag vident.
 */

#ifndef OFFICINA_H
#define OFFICINA_H

#include <stddef.h>
#include <stdio.h>   /* FILE (machinula_ansam_ponere M4b) */

struct SilvaNodus;   /* provenientia; silva.h eundem tag possidet */

/* ==================================================
 * Piscina (arena vendicata) - creare et destruere solum
 * ================================================== */

typedef struct OfficinaPiscina OfficinaPiscina;

OfficinaPiscina* officina_piscina_generare_dynamicum(
    const char* titulus, size_t mensura_alvei_initia);
void officina_piscina_destruere(OfficinaPiscina* piscina);

/* ==================================================
 * Chorda (visus octetorum, NON NUL-terminatus) + Xar (tabula)
 * ================================================== */

typedef struct OfficinaChorda {
    unsigned int   mensura;
    unsigned char* datum;
} OfficinaChorda;

/* PELLUCIDA - campi ordine EXACTO include/xar.h (definitio haec
 * sola in TU amalgamato); segmenta duo prima in capite inscripta,
 * tabula plena pigre (2026-10-21, TABULA CRESCENS), sine titulo */
typedef struct OfficinaXar {
    unsigned int  numerus_elementorum;
    unsigned int  magnitudo_elementi;
    unsigned int  magnitudo_primi;
    unsigned int  numerus_segmentorum;
    unsigned int  capacitas_totalis;
    unsigned int  vexilla;
    unsigned int  segmenta_maxima;   /* fines tabulae (XXIV | LXIV) */
    unsigned int  mensura_tabulae;   /* tabula currens: 2, deinde fines */
    OfficinaPiscina* piscina;
    void**        segmenta;          /* -> segmenta_inlinea, aut tabula
                                      * plena (segmento tertio petito) */
    void*         segmenta_inlinea[2];
} OfficinaXar;

unsigned int officina_xar_numerus(const OfficinaXar* xar);
void* officina_xar_obtinere(const OfficinaXar* xar,
    unsigned int index);
void* officina_xar_obtinere_s(const OfficinaXar* xar, int index);

/* ==================================================
 * Typi operationum (suffixa: conventio domus i/s/f)
 * ================================================== */

typedef enum {
    MEDULLA_TYPUS_I8 = 0,
    MEDULLA_TYPUS_I16,
    MEDULLA_TYPUS_I32,
    MEDULLA_TYPUS_I64,
    MEDULLA_TYPUS_S8,
    MEDULLA_TYPUS_S16,
    MEDULLA_TYPUS_S32,
    MEDULLA_TYPUS_S64,
    MEDULLA_TYPUS_F32,
    MEDULLA_TYPUS_F64,
    MEDULLA_TYPUS_NUMERUS
} MedullaTypus;

#define MEDULLA_TYPUS_NIHIL (-1)

/* typus in limine vocationis (M5 B4): scalaris = MedullaTypus;
 * aggregatum valore = AGGREGATUM + magnitudo_octetorum (> 0) +
 * hfa_typus (F32/F64 si HFA, NIHIL aliter); est_reditus =
 * parametrum %reditus. Scalaria: magnitudo 0, hfa NIHIL. typus
 * NIHIL = ignotus (medulla_operanda_addere). */
#define MEDULLA_TYPUS_AGGREGATUM MEDULLA_TYPUS_NUMERUS
typedef struct {
    int          typus;
    unsigned int magnitudo_octetorum;
    int          hfa_typus;
    int          est_reditus;
} MedullaTypusLiminis;

/* ==================================================
 * Operationes (vocabularium-medullae.md - SIGNATUM)
 * ================================================== */

typedef enum {
    MEDULLA_OP_MOVERE = 0,
    MEDULLA_OP_ADDERE,
    MEDULLA_OP_SUBTRAHERE,
    MEDULLA_OP_MULTIPLICARE,
    MEDULLA_OP_DIVIDERE,
    MEDULLA_OP_RESIDUUM,
    MEDULLA_OP_NEGARE,
    MEDULLA_OP_ET,
    MEDULLA_OP_VEL,
    MEDULLA_OP_AUT,
    MEDULLA_OP_COMPLEMENTUM,
    MEDULLA_OP_SINISTRORSUM,
    MEDULLA_OP_DEXTRORSUM,
    MEDULLA_OP_AEQUALIS,
    MEDULLA_OP_INAEQUALIS,
    MEDULLA_OP_MINOR,
    MEDULLA_OP_MINOR_AEQUALIS,
    MEDULLA_OP_MAIOR,
    MEDULLA_OP_MAIOR_AEQUALIS,
    MEDULLA_OP_EXTENDERE,
    MEDULLA_OP_AMPUTARE,
    MEDULLA_OP_FLUITARE,
    MEDULLA_OP_INTEGRARE,
    MEDULLA_OP_DILATARE,
    MEDULLA_OP_ARTARE,
    MEDULLA_OP_LEGERE,
    MEDULLA_OP_SCRIBERE,
    MEDULLA_OP_ARCA,
    MEDULLA_OP_LOCUS,
    MEDULLA_OP_COPIA,
    MEDULLA_OP_SALIRE,
    MEDULLA_OP_RAMUS,
    MEDULLA_OP_REDDE,
    MEDULLA_OP_VOCARE,
    MEDULLA_OP_SISTERE,
    MEDULLA_OP_NUMERUS
} MedullaOp;

/* ==================================================
 * Operandum (signatum, 16 octeti)
 * ================================================== */

typedef enum {
    MEDULLA_OPERANDUM_NIHIL = 0,
    MEDULLA_OPERANDUM_REGISTRUM,
    MEDULLA_OPERANDUM_IMMEDIATUM,
    MEDULLA_OPERANDUM_IMMEDIATUM_F,
    MEDULLA_OPERANDUM_SYMBOLUM,
    MEDULLA_OPERANDUM_BLOCCUS,
    MEDULLA_OPERANDUM_CAUSA
} MedullaOperandumGenus;

typedef struct {
    int genus;
    union {
        int       index;
        long long immediatum;
        double    immediatum_f;
    } datum;
} MedullaOperandum;

/* ==================================================
 * Instructio (origo semper fertur - provenientia est merx)
 * ================================================== */

typedef struct {
    int op;
    int typus;                    /* MEDULLA_TYPUS_NIHIL licet */
    int typus_secundus;           /* conversiones: typus=FONS,
                                   * typus_secundus=FINIS */
    int destinatio;               /* index registri; -1 nulla */
    int extra_index;              /* vocare: argumenta in stiva */
    int extra_numerus;
    int argumenta_fixa;           /* vocare: numerus fixus
                                   * (variadica); -1 non variadica */
    MedullaOperandum a;
    MedullaOperandum b;
    MedullaOperandum c;
    const struct SilvaNodus* origo;
} MedullaInstructio;

/* ==================================================
 * Bloccus / functio / datum / modulus (pellucida)
 * ================================================== */

typedef struct {
    OfficinaChorda titulus;
    OfficinaXar*   instructiones;   /* MedullaInstructio valore */
    int            terminatus;
} MedullaBloccus;

typedef struct {
    int                 index;    /* registri */
    int                 typus;    /* registri (aggregata: i64) */
    MedullaTypusLiminis limen;    /* typus in signatura */
} MedullaParametrum;

typedef struct {
    OfficinaChorda titulus;
    int            typus_reditus; /* MEDULLA_TYPUS_NIHIL = vacuum */
    int            est_variadica;
    OfficinaXar*   parametra;     /* MedullaParametrum valore */
    OfficinaXar*   blocci;        /* MedullaBloccus valore */
    OfficinaXar*   registra;      /* OfficinaChorda valore */
    OfficinaXar*   operanda;      /* MedullaOperandum valore */
    OfficinaXar*   operanda_typi; /* MedullaTypusLiminis valore,
                                   * parallelum stivae */
    const struct SilvaNodus* origo;
} MedullaFunctio;

typedef enum {
    MEDULLA_SYMBOLUM_EXTERNUM = 0,
    MEDULLA_SYMBOLUM_FUNCTIO,
    MEDULLA_SYMBOLUM_DATUM
} MedullaSymbolumGenus;

typedef struct {
    OfficinaChorda titulus;
    int            genus;
    int            index;         /* -1 externum */
    int            signatura;     /* in signaturae; -1 nulla */
} MedullaSymbolum;

/* signatura functionis declaratae: textus pro EXTERNIS scribit */
typedef struct {
    int          typus_reditus;   /* MEDULLA_TYPUS_NIHIL = vacuum */
    int          est_variadica;
    OfficinaXar* parametra;       /* MedullaTypusLiminis valore */
} MedullaSignatura;

typedef struct {
    unsigned int offset;          /* locellus 8 octetorum */
    int          symbolum;
} MedullaRelocatio;

typedef struct {
    OfficinaChorda titulus;
    unsigned int   magnitudo_octetorum;
    unsigned int   ordinatio;
    unsigned char* imago;         /* zephyrum-pleni initio */
    OfficinaXar*   relocationes;  /* MedullaRelocatio valore */
    const struct SilvaNodus* origo;
} MedullaDatum;

typedef struct {
    OfficinaPiscina* piscina;
    OfficinaChorda   titulus;
    OfficinaXar*     functiones;  /* MedullaFunctio* */
    OfficinaXar*     data;        /* MedullaDatum* */
    OfficinaXar*     symbola;     /* MedullaSymbolum valore */
    OfficinaXar*     causae;      /* OfficinaChorda valore */
    OfficinaXar*     signaturae;  /* MedullaSignatura valore */
} MedullaModulus;

/* ==================================================
 * Fabrica
 * ================================================== */

MedullaModulus* medulla_modulum_creare(OfficinaPiscina* piscina,
    OfficinaChorda titulus);

int medulla_symbolum_internare(MedullaModulus* modulus,
    OfficinaChorda titulus);
const MedullaSymbolum* medulla_symbolum_obtinere(
    const MedullaModulus* modulus, int index);

int medulla_causam_internare(MedullaModulus* modulus,
    OfficinaChorda causa);
const OfficinaChorda* medulla_causam_obtinere(
    const MedullaModulus* modulus, int index);

MedullaFunctio* medulla_functionem_creare(MedullaModulus* modulus,
    OfficinaChorda titulus, int typus_reditus, int est_variadica);

int medulla_parametrum_addere(MedullaFunctio* functio,
    OfficinaChorda titulus, int typus);
int medulla_registrum_novum(MedullaFunctio* functio,
    OfficinaChorda titulus);
const OfficinaChorda* medulla_registrum_titulus(
    const MedullaFunctio* functio, int index);

int medulla_bloccum_creare(MedullaFunctio* functio,
    OfficinaChorda titulus);
MedullaBloccus* medulla_bloccum_obtinere(
    const MedullaFunctio* functio, int index);

int medulla_operanda_addere(MedullaFunctio* functio,
    const MedullaOperandum* operanda, int numerus);
/* idem cum typis (operanda_typi parallela; typi NULL non licet) */
int medulla_operanda_typata_addere(MedullaFunctio* functio,
    const MedullaOperandum* operanda, const MedullaTypusLiminis* typi,
    int numerus);
/* copia profunda -> index in signaturae; -1 si symbolum invalidum
 * aut signatura iam posita */
int medulla_signaturam_ponere(MedullaModulus* modulus, int symbolum,
    const MedullaSignatura* signatura);

MedullaOperandum medulla_op_nihil(void);
MedullaOperandum medulla_op_registrum(int index);
MedullaOperandum medulla_op_immediatum(long long valor);
MedullaOperandum medulla_op_immediatum_f(double valor);
MedullaOperandum medulla_op_symbolum(int index);
MedullaOperandum medulla_op_bloccum(int index);
MedullaOperandum medulla_op_causa(int index);

int medulla_emittere(MedullaFunctio* functio, int bloccus,
    const MedullaInstructio* instructio);

int medulla_op_terminator(int op);
int medulla_functio_terminata(const MedullaFunctio* functio);

MedullaDatum* medulla_datum_creare(MedullaModulus* modulus,
    OfficinaChorda titulus, unsigned int magnitudo_octetorum,
    unsigned int ordinatio);
int medulla_datum_scribere(MedullaDatum* datum, unsigned int offset,
    const unsigned char* octeti, unsigned int numerus);
int medulla_relocationem_addere(MedullaDatum* datum,
    unsigned int offset, int symbolum);

/* ==================================================
 * Forma textualis (quod scriptor evomit, canon est)
 * ================================================== */

const char* medulla_op_titulus(int op);
const char* medulla_typum_titulus(int typus);

OfficinaChorda medulla_textum_scribere(OfficinaPiscina* piscina,
    const MedullaModulus* modulus);

/* NIHIL + linea_erroris (1-basis; NULL licet) in errore */
MedullaModulus* medulla_textum_legere(OfficinaPiscina* piscina,
    OfficinaChorda textus, unsigned int* linea_erroris);

/* ==================================================
 * Lineae distillatae (M2a; proto-indicium M3)
 *
 * origo = CLAVIS OPACA (numquam dereferenda post liberationem
 * frontis). Distillatio: demissio_lineas_colligere infra.
 * ================================================== */

typedef struct {
    OfficinaPiscina* piscina;
    OfficinaXar*     viae;    /* OfficinaChorda valore */
    void*            lineae;  /* tabula interna (typus anonymus
                               * vendicatus - void* pellucide,
                               * exemplar Xar layout-exactum) */
} MedullaLineae;

MedullaLineae* medulla_lineas_creare(OfficinaPiscina* piscina);
int medulla_lineam_ponere(MedullaLineae* lineae,
    const struct SilvaNodus* origo, OfficinaChorda via,
    unsigned int linea);
/* via_out/linea_out NULL licent (probatio existentiae) */
int medulla_lineam_quaerere(const MedullaLineae* lineae,
    const struct SilvaNodus* origo, OfficinaChorda* via_out,
    unsigned int* linea_out);

/* ==================================================
 * Regio (M2a): memoria possessa machinulae
 *
 * UNA reservatio mmap magna cum BASI FIXA (determinismus);
 * areae globalia | stiva | acervus. Monstratores veri SUNT
 * monstratores machinulae. UNA regio uno tempore (figura).
 * ================================================== */

typedef struct Regio Regio;

Regio* regio_generare(OfficinaPiscina* piscina);
void regio_destruere(Regio* regio);

void* regio_basis(const Regio* regio);
size_t regio_magnitudo_tota(const Regio* regio);
int regio_continet(const Regio* regio, const void* locus);

void regio_custodiam_ponere(Regio* regio, int custodia);
int regio_custodia(const Regio* regio);

void* regio_globalia_allocare(Regio* regio,
    size_t magnitudo_octetorum, size_t ordinatio);
size_t regio_globalia_usus(const Regio* regio);

void* regio_stiva_initium(const Regio* regio);
size_t regio_stiva_magnitudo_octetorum(const Regio* regio);

void* regio_allocare(Regio* regio, size_t n);
int regio_liberare(Regio* regio, void* locus);
void* regio_reallocare(Regio* regio, void* locus, size_t n);

size_t regio_acervus_usus(const Regio* regio);
size_t regio_acervus_apex(const Regio* regio);
size_t regio_numerus_allocationum(const Regio* regio);
size_t regio_numerus_liberationum(const Regio* regio);

/* ==================================================
 * Conexio (M2a): nexor moduli medullae
 *
 * Tabula symbolorum globalis + translatio per modulum (moduli
 * IMMUTABILES); nectere mundum; decipulae pigrae (ruunt solum
 * si vocatae); descriptores 16-octetorum (inscriptio EST valor
 * monstratoris functionis; signum = commissura nativa M5);
 * relocatio ADDITIVA; cellae externae (ansae 0/1/2 + errno).
 * ================================================== */

typedef enum {
    CONEXIO_SYMBOLUM_IGNOTUM = 0,
    CONEXIO_SYMBOLUM_FUNCTIO,
    CONEXIO_SYMBOLUM_DATUM,
    CONEXIO_SYMBOLUM_CELLA,
    CONEXIO_SYMBOLUM_DECIPULA
} ConexioSymbolumGenus;

#define CONEXIO_SIGNUM_INTERPRETATUM 1
#define CONEXIO_SIGNUM_DECIPULA      2

typedef struct {
    long long signum;
    long long index;
} ConexioDescriptor;

typedef struct {
    OfficinaChorda titulus;
    int            genus;
    int            modulus_index;   /* -1 nullus */
    int            index_localis;   /* -1 */
    void*          sedes;
} ConexioSymbolum;

typedef struct {
    MedullaFunctio* functio;
    int             modulus_index;
} ConexioFunctioNexa;

typedef struct Conexio Conexio;

Conexio* conexio_creare(OfficinaPiscina* piscina, Regio* regio);
int conexio_modulum_addere(Conexio* conexio,
    MedullaModulus* modulus);
int conexio_nectere(Conexio* conexio);
const OfficinaChorda* conexio_querela(const Conexio* conexio);
const OfficinaChorda* conexio_querela_symbolum(
    const Conexio* conexio);

int conexio_symbolum_quaerere(const Conexio* conexio,
    OfficinaChorda titulus);
const ConexioSymbolum* conexio_symbolum_obtinere(
    const Conexio* conexio, int index);
unsigned int conexio_numerus_symbolorum(const Conexio* conexio);
void* conexio_sedes_quaerere(const Conexio* conexio,
    OfficinaChorda titulus);

int conexio_symbolum_globale(const Conexio* conexio,
    int modulus_index, int index_localis);
const ConexioFunctioNexa* conexio_functionem_obtinere(
    const Conexio* conexio, long long index);
unsigned int conexio_numerus_functionum(const Conexio* conexio);

unsigned int conexio_numerus_modulorum(const Conexio* conexio);
const MedullaModulus* conexio_modulum_obtinere(
    const Conexio* conexio, int index);

unsigned int conexio_numerus_datorum(const Conexio* conexio);
unsigned int conexio_numerus_cellarum(const Conexio* conexio);
unsigned int conexio_numerus_decipularum(const Conexio* conexio);
const OfficinaChorda* conexio_decipulam_obtinere(
    const Conexio* conexio, int index);

/* ==================================================
 * Machinula (M2b): interpres medullae
 *
 * Canonicum-in-scriptura; recordator volatus semper activus
 * (relatio halitus ad stderr); aedificata tabula statica interna
 * (series publica ad M4); exit = vexillum; sistere exsecutum =
 * halitus cum causa.
 * ================================================== */

typedef enum {
    MACHINULA_BENE = 0,
    MACHINULA_SISTERE,
    MACHINULA_DECIPULA,
    MACHINULA_VITIUM,
    MACHINULA_PAUSA,  /* punctum tactum - resumabile (pergere) */
    MACHINULA_RECUSATIO   /* aedilis in sessione recusatus (M4b) */
} MachinulaExitusGenus;

/* vexilla recusationum (M4b sessio) */
#define MACHINULA_RECUSARE_SCRIPTURAS  1
#define MACHINULA_RECUSARE_TEMPUS      2
#define MACHINULA_RECUSARE_INITUM      4
#define MACHINULA_RECUSARE_PROCESSUS   8   /* fork, waitpid, kill,
                                           * _exit, getpid (M5b I.3) */

typedef struct {
    int            genus;
    long long      codex;
    OfficinaChorda nuntius;
} MachinulaExitus;

typedef struct Machinula Machinula;

Machinula* machinula_creare(OfficinaPiscina* piscina,
    Conexio* conexio, Regio* regio);
void machinula_lineas_praebere(Machinula* machinula,
    int modulus_index, const MedullaLineae* lineae);
void machinula_ansam_ponere(Machinula* machinula, int ansa,
    FILE* plagula);
void machinula_recusationes_ponere(Machinula* machinula,
    unsigned int vexilla);
void machinula_ansas_claudere(Machinula* machinula);
/* M5b I.3: 1 in processu qui latus PROLIS fork interpretati est
 * (signum numquam purgatur; per machinulam, non per processum) */
int machinula_est_proles(const Machinula* machinula);
MachinulaExitus machinula_currere(Machinula* machinula,
    OfficinaChorda titulus_functionis);
unsigned long long machinula_numerus_instructionum(
    const Machinula* machinula);
unsigned long long machinula_numerus_op(const Machinula* machinula,
    int op);
unsigned long long machinula_numerus_vocationum(
    const Machinula* machinula);
unsigned long long machinula_numerus_aedificatorum(
    const Machinula* machinula);
size_t machinula_stiva_apex(const Machinula* machinula);

/* M3 chunk 4: gressus + puncta + inspectio (superficies vindicis).
 * aperire = status + tabulatum primum; gradus = instructio UNA;
 * pergere = usque ad halitum/pausam (genus redditur; resumptio ex
 * pausa punctum transit). Puncta: patching exemplaris congelati -
 * sedes (index functionis conexionis, index planus; indicium
 * easdem coordinatas dat). tabulatum_index: 0 = imum. */
int machinula_aperire(Machinula* machinula,
    OfficinaChorda titulus_functionis);
int machinula_gradus(Machinula* machinula);
int machinula_pergere(Machinula* machinula);
int machinula_punctum_ponere(Machinula* machinula,
    int functio_index, unsigned int instructio);
int machinula_punctum_tollere(Machinula* machinula,
    int functio_index, unsigned int instructio);
long long machinula_halitus_codex(const Machinula* machinula);
unsigned int machinula_tabulata_numerus(const Machinula* machinula);
int machinula_positionem_inspicere(const Machinula* machinula,
    unsigned int tabulatum_index, int* functio_index_out,
    unsigned int* instructio_out);
int machinula_registrum_legere(const Machinula* machinula,
    unsigned int tabulatum_index, unsigned int index_registri,
    unsigned long long* valor_out);
int machinula_anulum_inspicere(const Machinula* machinula,
    unsigned int retro_index, int* functio_index_out,
    unsigned int* instructio_out);

/* ==================================================
 * Demissio (M1b): arbor typata -> medulla
 *
 * Typi silvae TAG-SOLUM hic (officina.h sine silva.h manet);
 * vocatores silva.h includunt (idem tags). Praesumit sem
 * POST-FLIP (typatio canonicae-relativa; fistula bis-analysans
 * vocantis est). sem non-const: forma pigra + aestimator
 * tabulas per quaestionem mutant. Inlowerabilia -> sistere
 * causa classificata; numquam ruit.
 * ================================================== */

struct SilvaParsura;
struct SilvaSemantica;

MedullaModulus* demissio_currere(OfficinaPiscina* piscina,
    const struct SilvaParsura* parsura,
    struct SilvaSemantica* sem, OfficinaChorda titulus_moduli);

/* Distillatio linearum (M2a): DUM frons vivit (expansio
 * necessaria); post hanc arbores liberari possunt. */
MedullaLineae* demissio_lineas_colligere(OfficinaPiscina* piscina,
    const MedullaModulus* modulus,
    const struct SilvaParsura* parsura);

/* LEXICON OFFICINAE (M5b I.7): plagula ISO + '\n' + supplementum
 * POSIX + suffixum quod __ARM_FEATURE_SHA2 tollit (demissio ramum
 * portabilem sigilli capit; silva et examen lexicon suum servant).
 * Fructus NUL terminatur; *mensura_out sine NUL. */
#define OFFICINA_LEXICON_SUFFIXUM "\n#undef __ARM_FEATURE_SHA2\n"

char* officina_lexicon_componere(OfficinaPiscina* piscina,
    const char* iso, long mensura_iso, const char* posix,
    long mensura_posix, long* mensura_out);

/* ==================================================
 * Indicium (M3): forma debug plana - sectiones typatae, indices
 * i32, chorda-in-disco; coquitur tempore compilationis (dum
 * parsura vivit), functio_idx == index functionis conexionis.
 * Tabula linearum prorsum: acies macronum = introitus consecutivi
 * eodem indice instructionis, radix (invocatio) prima. Endian
 * hospitis, catena instrumentorum haec sola; versio dure reiecta.
 * ================================================== */

#define INDICIUM_MAGICA        "INDICIUM"
#define INDICIUM_VERSIO        1
#define INDICIUM_TYPUS_IGNOTUS (-2)

typedef enum {
    INDICIUM_SECTIO_CHORDAE_DATA = 0,
    INDICIUM_SECTIO_CHORDAE_OFFSETA,
    INDICIUM_SECTIO_VIAE,
    INDICIUM_SECTIO_MODULI,
    INDICIUM_SECTIO_FUNCTIONES,
    INDICIUM_SECTIO_LINEAE_INDICES,
    INDICIUM_SECTIO_LINEAE_RES,
    INDICIUM_SECTIO_RETRO_LINEAE,
    INDICIUM_SECTIO_RETRO_INTERVALLA,
    INDICIUM_SECTIO_RETRO_SITUS,
    INDICIUM_SECTIO_VARIABILIA,
    INDICIUM_SECTIO_NUMERUS
} IndiciumSectioGenus;

typedef struct {
    unsigned char magica[8];
    unsigned int  versio;
    unsigned int  numerus_sectionum;
} IndiciumCaput;

typedef struct {
    unsigned int offset;
    unsigned int magnitudo_octetorum;
} IndiciumSectio;

typedef struct {
    unsigned int titulus;
    unsigned int retro_lineae_primus;
    unsigned int retro_intervalla_primus;
    unsigned int retro_numerus;
} IndiciumVia;

typedef struct {
    unsigned int titulus;
} IndiciumModulus;

typedef struct {
    unsigned int titulus;
    unsigned int modulus;
    unsigned int instructiones_numerus;
    unsigned int lineae_indices_primus;
    unsigned int lineae_res_primus;
    unsigned int lineae_numerus;
    unsigned int variabilia_prima;
    unsigned int variabilia_numerus;
} IndiciumFunctio;

typedef struct {
    unsigned int via;
    unsigned int linea;
    unsigned int profunditas;
    unsigned int nomen_macro;
} IndiciumLinea;

typedef struct {
    unsigned int functio;
    unsigned int instructio;
} IndiciumSitus;

typedef struct {
    unsigned int titulus;
    unsigned int index_registri;
    int          typus_medulla;
    unsigned int typus_scriptus;
} IndiciumVariabile;

typedef struct IndiciumScriptor IndiciumScriptor;
typedef struct IndiciumLector IndiciumLector;

IndiciumScriptor* indicium_scriptor_creare(OfficinaPiscina* piscina);
int indicium_modulum_colligere(IndiciumScriptor* scriptor,
    const MedullaModulus* modulus,
    const struct SilvaParsura* parsura,
    struct SilvaSemantica* sem);
int indicium_scribere(IndiciumScriptor* scriptor,
    const Conexio* conexio, const char* via);

IndiciumLector* indicium_aperire(OfficinaPiscina* piscina,
    const char* via);
OfficinaChorda indicium_chorda(const IndiciumLector* lector,
    unsigned int index);
OfficinaChorda indicium_via_chorda(const IndiciumLector* lector,
    unsigned int via_index);
unsigned int indicium_functiones_numerus(
    const IndiciumLector* lector);
const IndiciumFunctio* indicium_functio(
    const IndiciumLector* lector, unsigned int index);
int indicium_functionem_quaerere(const IndiciumLector* lector,
    OfficinaChorda titulus);
unsigned int indicium_lineas_de_instructione(
    const IndiciumLector* lector, unsigned int functio_index,
    unsigned int instructio, const IndiciumLinea** acies_out);
unsigned int indicium_situs_de_linea(const IndiciumLector* lector,
    OfficinaChorda via, unsigned int linea,
    const IndiciumSitus** acies_out);
unsigned int indicium_variabilia_functionis(
    const IndiciumLector* lector, unsigned int functio_index,
    const IndiciumVariabile** acies_out);

/* numerus instructionum exemplaris congelati (pactum ambulationis
 * canonicae: == instructiones_numerus indicii) */
unsigned int machinula_numerus_instructionum_planarum(
    const Machinula* machinula, int functio_index);

#endif /* OFFICINA_H */

/* ================= ex include/latina.h ================= */
/* latina.h - Verba clavis C89 Latine reddita (lexicon domus) */
#ifndef LATINA_H
#define LATINA_H

#include <stddef.h>

#define character     char
#define brevis             short
#define integer         int
#define longus            long
#define fluitans        float
#define duplex            double

#define vacuum            void
#define signatus         signed
#define insignatus  unsigned
#define constans        const
#define volatilis        volatile
#define sponte            auto
#define registrum     register
#define staticus         static
#define    externus         extern

#define si                    if
#define alioquin        else
#define commutatio    switch
#define casus                case
#define ordinarius    default
#define per                    for
#define dum                 while
#define fac                 do
#define frange             break
#define perge             continue
#define salta                goto
#define redde                return

#define structura        struct
#define unio                 union
#define enumeratio     enum
#define nomen             typedef

#define magnitudo     sizeof

#define principale     main

#define NIHIL                NULL
#define VERUM             1
#define FALSUM             0

/* NUMERI ROMANI - GENERATUM ex numerus_romanus_scribere
 * (tools/latina_numeri.sh -scribere) - NE MANU MUTES; porta
 * 'generata' iudicat. Omnes ZEPHYRUM-MMMCMXCIX ordine: numerus
 * Romanus classicus ad MMMCMXCIX finit - maiores ut expressio
 * (vinculum ut '* M'): IV * M (4000), IV * MXXIV (4096); vide
 * numerus_romanus_exprimere. Omne numerale identificator
 * reservatus est: capita systematis ANTE latina.h includenda
 * (dns_util.h membra 'MD' et 'MX' habet). */
#define ZEPHYRUM         0
#define I                1
#define II               2
#define III              3
#define IV               4
#define V                5
#define VI               6
#define VII              7
#define VIII             8
#define IX               9
#define X                10
#define XI               11
#define XII              12
#define XIII             13
#define XIV              14
#define XV               15
#define XVI              16
#define XVII             17
#define XVIII            18
#define XIX              19
#define XX               20
#define XXI              21
#define XXII             22
#define XXIII            23
#define XXIV             24
#define XXV              25
#define XXVI             26
#define XXVII            27
#define XXVIII           28
#define XXIX             29
#define XXX              30
#define XXXI             31
#define XXXII            32
#define XXXIII           33
#define XXXIV            34
#define XXXV             35
#define XXXVI            36
#define XXXVII           37
#define XXXVIII          38
#define XXXIX            39
#define XL               40
#define XLI              41
#define XLII             42
#define XLIII            43
#define XLIV             44
#define XLV              45
#define XLVI             46
#define XLVII            47
#define XLVIII           48
#define XLIX             49
#define L                50
#define LI               51
#define LII              52
#define LIII             53
#define LIV              54
#define LV               55
#define LVI              56
#define LVII             57
#define LVIII            58
#define LIX              59
#define LX               60
#define LXI              61
#define LXII             62
#define LXIII            63
#define LXIV             64
#define LXV              65
#define LXVI             66
#define LXVII            67
#define LXVIII           68
#define LXIX             69
#define LXX              70
#define LXXI             71
#define LXXII            72
#define LXXIII           73
#define LXXIV            74
#define LXXV             75
#define LXXVI            76
#define LXXVII           77
#define LXXVIII          78
#define LXXIX            79
#define LXXX             80
#define LXXXI            81
#define LXXXII           82
#define LXXXIII          83
#define LXXXIV           84
#define LXXXV            85
#define LXXXVI           86
#define LXXXVII          87
#define LXXXVIII         88
#define LXXXIX           89
#define XC               90
#define XCI              91
#define XCII             92
#define XCIII            93
#define XCIV             94
#define XCV              95
#define XCVI             96
#define XCVII            97
#define XCVIII           98
#define XCIX             99
#define C                100
#define CI               101
#define CII              102
#define CIII             103
#define CIV              104
#define CV               105
#define CVI              106
#define CVII             107
#define CVIII            108
#define CIX              109
#define CX               110
#define CXI              111
#define CXII             112
#define CXIII            113
#define CXIV             114
#define CXV              115
#define CXVI             116
#define CXVII            117
#define CXVIII           118
#define CXIX             119
#define CXX              120
#define CXXI             121
#define CXXII            122
#define CXXIII           123
#define CXXIV            124
#define CXXV             125
#define CXXVI            126
#define CXXVII           127
#define CXXVIII          128
#define CXXIX            129
#define CXXX             130
#define CXXXI            131
#define CXXXII           132
#define CXXXIII          133
#define CXXXIV           134
#define CXXXV            135
#define CXXXVI           136
#define CXXXVII          137
#define CXXXVIII         138
#define CXXXIX           139
#define CXL              140
#define CXLI             141
#define CXLII            142
#define CXLIII           143
#define CXLIV            144
#define CXLV             145
#define CXLVI            146
#define CXLVII           147
#define CXLVIII          148
#define CXLIX            149
#define CL               150
#define CLI              151
#define CLII             152
#define CLIII            153
#define CLIV             154
#define CLV              155
#define CLVI             156
#define CLVII            157
#define CLVIII           158
#define CLIX             159
#define CLX              160
#define CLXI             161
#define CLXII            162
#define CLXIII           163
#define CLXIV            164
#define CLXV             165
#define CLXVI            166
#define CLXVII           167
#define CLXVIII          168
#define CLXIX            169
#define CLXX             170
#define CLXXI            171
#define CLXXII           172
#define CLXXIII          173
#define CLXXIV           174
#define CLXXV            175
#define CLXXVI           176
#define CLXXVII          177
#define CLXXVIII         178
#define CLXXIX           179
#define CLXXX            180
#define CLXXXI           181
#define CLXXXII          182
#define CLXXXIII         183
#define CLXXXIV          184
#define CLXXXV           185
#define CLXXXVI          186
#define CLXXXVII         187
#define CLXXXVIII        188
#define CLXXXIX          189
#define CXC              190
#define CXCI             191
#define CXCII            192
#define CXCIII           193
#define CXCIV            194
#define CXCV             195
#define CXCVI            196
#define CXCVII           197
#define CXCVIII          198
#define CXCIX            199
#define CC               200
#define CCI              201
#define CCII             202
#define CCIII            203
#define CCIV             204
#define CCV              205
#define CCVI             206
#define CCVII            207
#define CCVIII           208
#define CCIX             209
#define CCX              210
#define CCXI             211
#define CCXII            212
#define CCXIII           213
#define CCXIV            214
#define CCXV             215
#define CCXVI            216
#define CCXVII           217
#define CCXVIII          218
#define CCXIX            219
#define CCXX             220
#define CCXXI            221
#define CCXXII           222
#define CCXXIII          223
#define CCXXIV           224
#define CCXXV            225
#define CCXXVI           226
#define CCXXVII          227
#define CCXXVIII         228
#define CCXXIX           229
#define CCXXX            230
#define CCXXXI           231
#define CCXXXII          232
#define CCXXXIII         233
#define CCXXXIV          234
#define CCXXXV           235
#define CCXXXVI          236
#define CCXXXVII         237
#define CCXXXVIII        238
#define CCXXXIX          239
#define CCXL             240
#define CCXLI            241
#define CCXLII           242
#define CCXLIII          243
#define CCXLIV           244
#define CCXLV            245
#define CCXLVI           246
#define CCXLVII          247
#define CCXLVIII         248
#define CCXLIX           249
#define CCL              250
#define CCLI             251
#define CCLII            252
#define CCLIII           253
#define CCLIV            254
#define CCLV             255
#define CCLVI            256
#define CCLVII           257
#define CCLVIII          258
#define CCLIX            259
#define CCLX             260
#define CCLXI            261
#define CCLXII           262
#define CCLXIII          263
#define CCLXIV           264
#define CCLXV            265
#define CCLXVI           266
#define CCLXVII          267
#define CCLXVIII         268
#define CCLXIX           269
#define CCLXX            270
#define CCLXXI           271
#define CCLXXII          272
#define CCLXXIII         273
#define CCLXXIV          274
#define CCLXXV           275
#define CCLXXVI          276
#define CCLXXVII         277
#define CCLXXVIII        278
#define CCLXXIX          279
#define CCLXXX           280
#define CCLXXXI          281
#define CCLXXXII         282
#define CCLXXXIII        283
#define CCLXXXIV         284
#define CCLXXXV          285
#define CCLXXXVI         286
#define CCLXXXVII        287
#define CCLXXXVIII       288
#define CCLXXXIX         289
#define CCXC             290
#define CCXCI            291
#define CCXCII           292
#define CCXCIII          293
#define CCXCIV           294
#define CCXCV            295
#define CCXCVI           296
#define CCXCVII          297
#define CCXCVIII         298
#define CCXCIX           299
#define CCC              300
#define CCCI             301
#define CCCII            302
#define CCCIII           303
#define CCCIV            304
#define CCCV             305
#define CCCVI            306
#define CCCVII           307
#define CCCVIII          308
#define CCCIX            309
#define CCCX             310
#define CCCXI            311
#define CCCXII           312
#define CCCXIII          313
#define CCCXIV           314
#define CCCXV            315
#define CCCXVI           316
#define CCCXVII          317
#define CCCXVIII         318
#define CCCXIX           319
#define CCCXX            320
#define CCCXXI           321
#define CCCXXII          322
#define CCCXXIII         323
#define CCCXXIV          324
#define CCCXXV           325
#define CCCXXVI          326
#define CCCXXVII         327
#define CCCXXVIII        328
#define CCCXXIX          329
#define CCCXXX           330
#define CCCXXXI          331
#define CCCXXXII         332
#define CCCXXXIII        333
#define CCCXXXIV         334
#define CCCXXXV          335
#define CCCXXXVI         336
#define CCCXXXVII        337
#define CCCXXXVIII       338
#define CCCXXXIX         339
#define CCCXL            340
#define CCCXLI           341
#define CCCXLII          342
#define CCCXLIII         343
#define CCCXLIV          344
#define CCCXLV           345
#define CCCXLVI          346
#define CCCXLVII         347
#define CCCXLVIII        348
#define CCCXLIX          349
#define CCCL             350
#define CCCLI            351
#define CCCLII           352
#define CCCLIII          353
#define CCCLIV           354
#define CCCLV            355
#define CCCLVI           356
#define CCCLVII          357
#define CCCLVIII         358
#define CCCLIX           359
#define CCCLX            360
#define CCCLXI           361
#define CCCLXII          362
#define CCCLXIII         363
#define CCCLXIV          364
#define CCCLXV           365
#define CCCLXVI          366
#define CCCLXVII         367
#define CCCLXVIII        368
#define CCCLXIX          369
#define CCCLXX           370
#define CCCLXXI          371
#define CCCLXXII         372
#define CCCLXXIII        373
#define CCCLXXIV         374
#define CCCLXXV          375
#define CCCLXXVI         376
#define CCCLXXVII        377
#define CCCLXXVIII       378
#define CCCLXXIX         379
#define CCCLXXX          380
#define CCCLXXXI         381
#define CCCLXXXII        382
#define CCCLXXXIII       383
#define CCCLXXXIV        384
#define CCCLXXXV         385
#define CCCLXXXVI        386
#define CCCLXXXVII       387
#define CCCLXXXVIII      388
#define CCCLXXXIX        389
#define CCCXC            390
#define CCCXCI           391
#define CCCXCII          392
#define CCCXCIII         393
#define CCCXCIV          394
#define CCCXCV           395
#define CCCXCVI          396
#define CCCXCVII         397
#define CCCXCVIII        398
#define CCCXCIX          399
#define CD               400
#define CDI              401
#define CDII             402
#define CDIII            403
#define CDIV             404
#define CDV              405
#define CDVI             406
#define CDVII            407
#define CDVIII           408
#define CDIX             409
#define CDX              410
#define CDXI             411
#define CDXII            412
#define CDXIII           413
#define CDXIV            414
#define CDXV             415
#define CDXVI            416
#define CDXVII           417
#define CDXVIII          418
#define CDXIX            419
#define CDXX             420
#define CDXXI            421
#define CDXXII           422
#define CDXXIII          423
#define CDXXIV           424
#define CDXXV            425
#define CDXXVI           426
#define CDXXVII          427
#define CDXXVIII         428
#define CDXXIX           429
#define CDXXX            430
#define CDXXXI           431
#define CDXXXII          432
#define CDXXXIII         433
#define CDXXXIV          434
#define CDXXXV           435
#define CDXXXVI          436
#define CDXXXVII         437
#define CDXXXVIII        438
#define CDXXXIX          439
#define CDXL             440
#define CDXLI            441
#define CDXLII           442
#define CDXLIII          443
#define CDXLIV           444
#define CDXLV            445
#define CDXLVI           446
#define CDXLVII          447
#define CDXLVIII         448
#define CDXLIX           449
#define CDL              450
#define CDLI             451
#define CDLII            452
#define CDLIII           453
#define CDLIV            454
#define CDLV             455
#define CDLVI            456
#define CDLVII           457
#define CDLVIII          458
#define CDLIX            459
#define CDLX             460
#define CDLXI            461
#define CDLXII           462
#define CDLXIII          463
#define CDLXIV           464
#define CDLXV            465
#define CDLXVI           466
#define CDLXVII          467
#define CDLXVIII         468
#define CDLXIX           469
#define CDLXX            470
#define CDLXXI           471
#define CDLXXII          472
#define CDLXXIII         473
#define CDLXXIV          474
#define CDLXXV           475
#define CDLXXVI          476
#define CDLXXVII         477
#define CDLXXVIII        478
#define CDLXXIX          479
#define CDLXXX           480
#define CDLXXXI          481
#define CDLXXXII         482
#define CDLXXXIII        483
#define CDLXXXIV         484
#define CDLXXXV          485
#define CDLXXXVI         486
#define CDLXXXVII        487
#define CDLXXXVIII       488
#define CDLXXXIX         489
#define CDXC             490
#define CDXCI            491
#define CDXCII           492
#define CDXCIII          493
#define CDXCIV           494
#define CDXCV            495
#define CDXCVI           496
#define CDXCVII          497
#define CDXCVIII         498
#define CDXCIX           499
#define D                500
#define DI               501
#define DII              502
#define DIII             503
#define DIV              504
#define DV               505
#define DVI              506
#define DVII             507
#define DVIII            508
#define DIX              509
#define DX               510
#define DXI              511
#define DXII             512
#define DXIII            513
#define DXIV             514
#define DXV              515
#define DXVI             516
#define DXVII            517
#define DXVIII           518
#define DXIX             519
#define DXX              520
#define DXXI             521
#define DXXII            522
#define DXXIII           523
#define DXXIV            524
#define DXXV             525
#define DXXVI            526
#define DXXVII           527
#define DXXVIII          528
#define DXXIX            529
#define DXXX             530
#define DXXXI            531
#define DXXXII           532
#define DXXXIII          533
#define DXXXIV           534
#define DXXXV            535
#define DXXXVI           536
#define DXXXVII          537
#define DXXXVIII         538
#define DXXXIX           539
#define DXL              540
#define DXLI             541
#define DXLII            542
#define DXLIII           543
#define DXLIV            544
#define DXLV             545
#define DXLVI            546
#define DXLVII           547
#define DXLVIII          548
#define DXLIX            549
#define DL               550
#define DLI              551
#define DLII             552
#define DLIII            553
#define DLIV             554
#define DLV              555
#define DLVI             556
#define DLVII            557
#define DLVIII           558
#define DLIX             559
#define DLX              560
#define DLXI             561
#define DLXII            562
#define DLXIII           563
#define DLXIV            564
#define DLXV             565
#define DLXVI            566
#define DLXVII           567
#define DLXVIII          568
#define DLXIX            569
#define DLXX             570
#define DLXXI            571
#define DLXXII           572
#define DLXXIII          573
#define DLXXIV           574
#define DLXXV            575
#define DLXXVI           576
#define DLXXVII          577
#define DLXXVIII         578
#define DLXXIX           579
#define DLXXX            580
#define DLXXXI           581
#define DLXXXII          582
#define DLXXXIII         583
#define DLXXXIV          584
#define DLXXXV           585
#define DLXXXVI          586
#define DLXXXVII         587
#define DLXXXVIII        588
#define DLXXXIX          589
#define DXC              590
#define DXCI             591
#define DXCII            592
#define DXCIII           593
#define DXCIV            594
#define DXCV             595
#define DXCVI            596
#define DXCVII           597
#define DXCVIII          598
#define DXCIX            599
#define DC               600
#define DCI              601
#define DCII             602
#define DCIII            603
#define DCIV             604
#define DCV              605
#define DCVI             606
#define DCVII            607
#define DCVIII           608
#define DCIX             609
#define DCX              610
#define DCXI             611
#define DCXII            612
#define DCXIII           613
#define DCXIV            614
#define DCXV             615
#define DCXVI            616
#define DCXVII           617
#define DCXVIII          618
#define DCXIX            619
#define DCXX             620
#define DCXXI            621
#define DCXXII           622
#define DCXXIII          623
#define DCXXIV           624
#define DCXXV            625
#define DCXXVI           626
#define DCXXVII          627
#define DCXXVIII         628
#define DCXXIX           629
#define DCXXX            630
#define DCXXXI           631
#define DCXXXII          632
#define DCXXXIII         633
#define DCXXXIV          634
#define DCXXXV           635
#define DCXXXVI          636
#define DCXXXVII         637
#define DCXXXVIII        638
#define DCXXXIX          639
#define DCXL             640
#define DCXLI            641
#define DCXLII           642
#define DCXLIII          643
#define DCXLIV           644
#define DCXLV            645
#define DCXLVI           646
#define DCXLVII          647
#define DCXLVIII         648
#define DCXLIX           649
#define DCL              650
#define DCLI             651
#define DCLII            652
#define DCLIII           653
#define DCLIV            654
#define DCLV             655
#define DCLVI            656
#define DCLVII           657
#define DCLVIII          658
#define DCLIX            659
#define DCLX             660
#define DCLXI            661
#define DCLXII           662
#define DCLXIII          663
#define DCLXIV           664
#define DCLXV            665
#define DCLXVI           666
#define DCLXVII          667
#define DCLXVIII         668
#define DCLXIX           669
#define DCLXX            670
#define DCLXXI           671
#define DCLXXII          672
#define DCLXXIII         673
#define DCLXXIV          674
#define DCLXXV           675
#define DCLXXVI          676
#define DCLXXVII         677
#define DCLXXVIII        678
#define DCLXXIX          679
#define DCLXXX           680
#define DCLXXXI          681
#define DCLXXXII         682
#define DCLXXXIII        683
#define DCLXXXIV         684
#define DCLXXXV          685
#define DCLXXXVI         686
#define DCLXXXVII        687
#define DCLXXXVIII       688
#define DCLXXXIX         689
#define DCXC             690
#define DCXCI            691
#define DCXCII           692
#define DCXCIII          693
#define DCXCIV           694
#define DCXCV            695
#define DCXCVI           696
#define DCXCVII          697
#define DCXCVIII         698
#define DCXCIX           699
#define DCC              700
#define DCCI             701
#define DCCII            702
#define DCCIII           703
#define DCCIV            704
#define DCCV             705
#define DCCVI            706
#define DCCVII           707
#define DCCVIII          708
#define DCCIX            709
#define DCCX             710
#define DCCXI            711
#define DCCXII           712
#define DCCXIII          713
#define DCCXIV           714
#define DCCXV            715
#define DCCXVI           716
#define DCCXVII          717
#define DCCXVIII         718
#define DCCXIX           719
#define DCCXX            720
#define DCCXXI           721
#define DCCXXII          722
#define DCCXXIII         723
#define DCCXXIV          724
#define DCCXXV           725
#define DCCXXVI          726
#define DCCXXVII         727
#define DCCXXVIII        728
#define DCCXXIX          729
#define DCCXXX           730
#define DCCXXXI          731
#define DCCXXXII         732
#define DCCXXXIII        733
#define DCCXXXIV         734
#define DCCXXXV          735
#define DCCXXXVI         736
#define DCCXXXVII        737
#define DCCXXXVIII       738
#define DCCXXXIX         739
#define DCCXL            740
#define DCCXLI           741
#define DCCXLII          742
#define DCCXLIII         743
#define DCCXLIV          744
#define DCCXLV           745
#define DCCXLVI          746
#define DCCXLVII         747
#define DCCXLVIII        748
#define DCCXLIX          749
#define DCCL             750
#define DCCLI            751
#define DCCLII           752
#define DCCLIII          753
#define DCCLIV           754
#define DCCLV            755
#define DCCLVI           756
#define DCCLVII          757
#define DCCLVIII         758
#define DCCLIX           759
#define DCCLX            760
#define DCCLXI           761
#define DCCLXII          762
#define DCCLXIII         763
#define DCCLXIV          764
#define DCCLXV           765
#define DCCLXVI          766
#define DCCLXVII         767
#define DCCLXVIII        768
#define DCCLXIX          769
#define DCCLXX           770
#define DCCLXXI          771
#define DCCLXXII         772
#define DCCLXXIII        773
#define DCCLXXIV         774
#define DCCLXXV          775
#define DCCLXXVI         776
#define DCCLXXVII        777
#define DCCLXXVIII       778
#define DCCLXXIX         779
#define DCCLXXX          780
#define DCCLXXXI         781
#define DCCLXXXII        782
#define DCCLXXXIII       783
#define DCCLXXXIV        784
#define DCCLXXXV         785
#define DCCLXXXVI        786
#define DCCLXXXVII       787
#define DCCLXXXVIII      788
#define DCCLXXXIX        789
#define DCCXC            790
#define DCCXCI           791
#define DCCXCII          792
#define DCCXCIII         793
#define DCCXCIV          794
#define DCCXCV           795
#define DCCXCVI          796
#define DCCXCVII         797
#define DCCXCVIII        798
#define DCCXCIX          799
#define DCCC             800
#define DCCCI            801
#define DCCCII           802
#define DCCCIII          803
#define DCCCIV           804
#define DCCCV            805
#define DCCCVI           806
#define DCCCVII          807
#define DCCCVIII         808
#define DCCCIX           809
#define DCCCX            810
#define DCCCXI           811
#define DCCCXII          812
#define DCCCXIII         813
#define DCCCXIV          814
#define DCCCXV           815
#define DCCCXVI          816
#define DCCCXVII         817
#define DCCCXVIII        818
#define DCCCXIX          819
#define DCCCXX           820
#define DCCCXXI          821
#define DCCCXXII         822
#define DCCCXXIII        823
#define DCCCXXIV         824
#define DCCCXXV          825
#define DCCCXXVI         826
#define DCCCXXVII        827
#define DCCCXXVIII       828
#define DCCCXXIX         829
#define DCCCXXX          830
#define DCCCXXXI         831
#define DCCCXXXII        832
#define DCCCXXXIII       833
#define DCCCXXXIV        834
#define DCCCXXXV         835
#define DCCCXXXVI        836
#define DCCCXXXVII       837
#define DCCCXXXVIII      838
#define DCCCXXXIX        839
#define DCCCXL           840
#define DCCCXLI          841
#define DCCCXLII         842
#define DCCCXLIII        843
#define DCCCXLIV         844
#define DCCCXLV          845
#define DCCCXLVI         846
#define DCCCXLVII        847
#define DCCCXLVIII       848
#define DCCCXLIX         849
#define DCCCL            850
#define DCCCLI           851
#define DCCCLII          852
#define DCCCLIII         853
#define DCCCLIV          854
#define DCCCLV           855
#define DCCCLVI          856
#define DCCCLVII         857
#define DCCCLVIII        858
#define DCCCLIX          859
#define DCCCLX           860
#define DCCCLXI          861
#define DCCCLXII         862
#define DCCCLXIII        863
#define DCCCLXIV         864
#define DCCCLXV          865
#define DCCCLXVI         866
#define DCCCLXVII        867
#define DCCCLXVIII       868
#define DCCCLXIX         869
#define DCCCLXX          870
#define DCCCLXXI         871
#define DCCCLXXII        872
#define DCCCLXXIII       873
#define DCCCLXXIV        874
#define DCCCLXXV         875
#define DCCCLXXVI        876
#define DCCCLXXVII       877
#define DCCCLXXVIII      878
#define DCCCLXXIX        879
#define DCCCLXXX         880
#define DCCCLXXXI        881
#define DCCCLXXXII       882
#define DCCCLXXXIII      883
#define DCCCLXXXIV       884
#define DCCCLXXXV        885
#define DCCCLXXXVI       886
#define DCCCLXXXVII      887
#define DCCCLXXXVIII     888
#define DCCCLXXXIX       889
#define DCCCXC           890
#define DCCCXCI          891
#define DCCCXCII         892
#define DCCCXCIII        893
#define DCCCXCIV         894
#define DCCCXCV          895
#define DCCCXCVI         896
#define DCCCXCVII        897
#define DCCCXCVIII       898
#define DCCCXCIX         899
#define CM               900
#define CMI              901
#define CMII             902
#define CMIII            903
#define CMIV             904
#define CMV              905
#define CMVI             906
#define CMVII            907
#define CMVIII           908
#define CMIX             909
#define CMX              910
#define CMXI             911
#define CMXII            912
#define CMXIII           913
#define CMXIV            914
#define CMXV             915
#define CMXVI            916
#define CMXVII           917
#define CMXVIII          918
#define CMXIX            919
#define CMXX             920
#define CMXXI            921
#define CMXXII           922
#define CMXXIII          923
#define CMXXIV           924
#define CMXXV            925
#define CMXXVI           926
#define CMXXVII          927
#define CMXXVIII         928
#define CMXXIX           929
#define CMXXX            930
#define CMXXXI           931
#define CMXXXII          932
#define CMXXXIII         933
#define CMXXXIV          934
#define CMXXXV           935
#define CMXXXVI          936
#define CMXXXVII         937
#define CMXXXVIII        938
#define CMXXXIX          939
#define CMXL             940
#define CMXLI            941
#define CMXLII           942
#define CMXLIII          943
#define CMXLIV           944
#define CMXLV            945
#define CMXLVI           946
#define CMXLVII          947
#define CMXLVIII         948
#define CMXLIX           949
#define CML              950
#define CMLI             951
#define CMLII            952
#define CMLIII           953
#define CMLIV            954
#define CMLV             955
#define CMLVI            956
#define CMLVII           957
#define CMLVIII          958
#define CMLIX            959
#define CMLX             960
#define CMLXI            961
#define CMLXII           962
#define CMLXIII          963
#define CMLXIV           964
#define CMLXV            965
#define CMLXVI           966
#define CMLXVII          967
#define CMLXVIII         968
#define CMLXIX           969
#define CMLXX            970
#define CMLXXI           971
#define CMLXXII          972
#define CMLXXIII         973
#define CMLXXIV          974
#define CMLXXV           975
#define CMLXXVI          976
#define CMLXXVII         977
#define CMLXXVIII        978
#define CMLXXIX          979
#define CMLXXX           980
#define CMLXXXI          981
#define CMLXXXII         982
#define CMLXXXIII        983
#define CMLXXXIV         984
#define CMLXXXV          985
#define CMLXXXVI         986
#define CMLXXXVII        987
#define CMLXXXVIII       988
#define CMLXXXIX         989
#define CMXC             990
#define CMXCI            991
#define CMXCII           992
#define CMXCIII          993
#define CMXCIV           994
#define CMXCV            995
#define CMXCVI           996
#define CMXCVII          997
#define CMXCVIII         998
#define CMXCIX           999
#define M                1000
#define MI               1001
#define MII              1002
#define MIII             1003
#define MIV              1004
#define MV               1005
#define MVI              1006
#define MVII             1007
#define MVIII            1008
#define MIX              1009
#define MX               1010
#define MXI              1011
#define MXII             1012
#define MXIII            1013
#define MXIV             1014
#define MXV              1015
#define MXVI             1016
#define MXVII            1017
#define MXVIII           1018
#define MXIX             1019
#define MXX              1020
#define MXXI             1021
#define MXXII            1022
#define MXXIII           1023
#define MXXIV            1024
#define MXXV             1025
#define MXXVI            1026
#define MXXVII           1027
#define MXXVIII          1028
#define MXXIX            1029
#define MXXX             1030
#define MXXXI            1031
#define MXXXII           1032
#define MXXXIII          1033
#define MXXXIV           1034
#define MXXXV            1035
#define MXXXVI           1036
#define MXXXVII          1037
#define MXXXVIII         1038
#define MXXXIX           1039
#define MXL              1040
#define MXLI             1041
#define MXLII            1042
#define MXLIII           1043
#define MXLIV            1044
#define MXLV             1045
#define MXLVI            1046
#define MXLVII           1047
#define MXLVIII          1048
#define MXLIX            1049
#define ML               1050
#define MLI              1051
#define MLII             1052
#define MLIII            1053
#define MLIV             1054
#define MLV              1055
#define MLVI             1056
#define MLVII            1057
#define MLVIII           1058
#define MLIX             1059
#define MLX              1060
#define MLXI             1061
#define MLXII            1062
#define MLXIII           1063
#define MLXIV            1064
#define MLXV             1065
#define MLXVI            1066
#define MLXVII           1067
#define MLXVIII          1068
#define MLXIX            1069
#define MLXX             1070
#define MLXXI            1071
#define MLXXII           1072
#define MLXXIII          1073
#define MLXXIV           1074
#define MLXXV            1075
#define MLXXVI           1076
#define MLXXVII          1077
#define MLXXVIII         1078
#define MLXXIX           1079
#define MLXXX            1080
#define MLXXXI           1081
#define MLXXXII          1082
#define MLXXXIII         1083
#define MLXXXIV          1084
#define MLXXXV           1085
#define MLXXXVI          1086
#define MLXXXVII         1087
#define MLXXXVIII        1088
#define MLXXXIX          1089
#define MXC              1090
#define MXCI             1091
#define MXCII            1092
#define MXCIII           1093
#define MXCIV            1094
#define MXCV             1095
#define MXCVI            1096
#define MXCVII           1097
#define MXCVIII          1098
#define MXCIX            1099
#define MC               1100
#define MCI              1101
#define MCII             1102
#define MCIII            1103
#define MCIV             1104
#define MCV              1105
#define MCVI             1106
#define MCVII            1107
#define MCVIII           1108
#define MCIX             1109
#define MCX              1110
#define MCXI             1111
#define MCXII            1112
#define MCXIII           1113
#define MCXIV            1114
#define MCXV             1115
#define MCXVI            1116
#define MCXVII           1117
#define MCXVIII          1118
#define MCXIX            1119
#define MCXX             1120
#define MCXXI            1121
#define MCXXII           1122
#define MCXXIII          1123
#define MCXXIV           1124
#define MCXXV            1125
#define MCXXVI           1126
#define MCXXVII          1127
#define MCXXVIII         1128
#define MCXXIX           1129
#define MCXXX            1130
#define MCXXXI           1131
#define MCXXXII          1132
#define MCXXXIII         1133
#define MCXXXIV          1134
#define MCXXXV           1135
#define MCXXXVI          1136
#define MCXXXVII         1137
#define MCXXXVIII        1138
#define MCXXXIX          1139
#define MCXL             1140
#define MCXLI            1141
#define MCXLII           1142
#define MCXLIII          1143
#define MCXLIV           1144
#define MCXLV            1145
#define MCXLVI           1146
#define MCXLVII          1147
#define MCXLVIII         1148
#define MCXLIX           1149
#define MCL              1150
#define MCLI             1151
#define MCLII            1152
#define MCLIII           1153
#define MCLIV            1154
#define MCLV             1155
#define MCLVI            1156
#define MCLVII           1157
#define MCLVIII          1158
#define MCLIX            1159
#define MCLX             1160
#define MCLXI            1161
#define MCLXII           1162
#define MCLXIII          1163
#define MCLXIV           1164
#define MCLXV            1165
#define MCLXVI           1166
#define MCLXVII          1167
#define MCLXVIII         1168
#define MCLXIX           1169
#define MCLXX            1170
#define MCLXXI           1171
#define MCLXXII          1172
#define MCLXXIII         1173
#define MCLXXIV          1174
#define MCLXXV           1175
#define MCLXXVI          1176
#define MCLXXVII         1177
#define MCLXXVIII        1178
#define MCLXXIX          1179
#define MCLXXX           1180
#define MCLXXXI          1181
#define MCLXXXII         1182
#define MCLXXXIII        1183
#define MCLXXXIV         1184
#define MCLXXXV          1185
#define MCLXXXVI         1186
#define MCLXXXVII        1187
#define MCLXXXVIII       1188
#define MCLXXXIX         1189
#define MCXC             1190
#define MCXCI            1191
#define MCXCII           1192
#define MCXCIII          1193
#define MCXCIV           1194
#define MCXCV            1195
#define MCXCVI           1196
#define MCXCVII          1197
#define MCXCVIII         1198
#define MCXCIX           1199
#define MCC              1200
#define MCCI             1201
#define MCCII            1202
#define MCCIII           1203
#define MCCIV            1204
#define MCCV             1205
#define MCCVI            1206
#define MCCVII           1207
#define MCCVIII          1208
#define MCCIX            1209
#define MCCX             1210
#define MCCXI            1211
#define MCCXII           1212
#define MCCXIII          1213
#define MCCXIV           1214
#define MCCXV            1215
#define MCCXVI           1216
#define MCCXVII          1217
#define MCCXVIII         1218
#define MCCXIX           1219
#define MCCXX            1220
#define MCCXXI           1221
#define MCCXXII          1222
#define MCCXXIII         1223
#define MCCXXIV          1224
#define MCCXXV           1225
#define MCCXXVI          1226
#define MCCXXVII         1227
#define MCCXXVIII        1228
#define MCCXXIX          1229
#define MCCXXX           1230
#define MCCXXXI          1231
#define MCCXXXII         1232
#define MCCXXXIII        1233
#define MCCXXXIV         1234
#define MCCXXXV          1235
#define MCCXXXVI         1236
#define MCCXXXVII        1237
#define MCCXXXVIII       1238
#define MCCXXXIX         1239
#define MCCXL            1240
#define MCCXLI           1241
#define MCCXLII          1242
#define MCCXLIII         1243
#define MCCXLIV          1244
#define MCCXLV           1245
#define MCCXLVI          1246
#define MCCXLVII         1247
#define MCCXLVIII        1248
#define MCCXLIX          1249
#define MCCL             1250
#define MCCLI            1251
#define MCCLII           1252
#define MCCLIII          1253
#define MCCLIV           1254
#define MCCLV            1255
#define MCCLVI           1256
#define MCCLVII          1257
#define MCCLVIII         1258
#define MCCLIX           1259
#define MCCLX            1260
#define MCCLXI           1261
#define MCCLXII          1262
#define MCCLXIII         1263
#define MCCLXIV          1264
#define MCCLXV           1265
#define MCCLXVI          1266
#define MCCLXVII         1267
#define MCCLXVIII        1268
#define MCCLXIX          1269
#define MCCLXX           1270
#define MCCLXXI          1271
#define MCCLXXII         1272
#define MCCLXXIII        1273
#define MCCLXXIV         1274
#define MCCLXXV          1275
#define MCCLXXVI         1276
#define MCCLXXVII        1277
#define MCCLXXVIII       1278
#define MCCLXXIX         1279
#define MCCLXXX          1280
#define MCCLXXXI         1281
#define MCCLXXXII        1282
#define MCCLXXXIII       1283
#define MCCLXXXIV        1284
#define MCCLXXXV         1285
#define MCCLXXXVI        1286
#define MCCLXXXVII       1287
#define MCCLXXXVIII      1288
#define MCCLXXXIX        1289
#define MCCXC            1290
#define MCCXCI           1291
#define MCCXCII          1292
#define MCCXCIII         1293
#define MCCXCIV          1294
#define MCCXCV           1295
#define MCCXCVI          1296
#define MCCXCVII         1297
#define MCCXCVIII        1298
#define MCCXCIX          1299
#define MCCC             1300
#define MCCCI            1301
#define MCCCII           1302
#define MCCCIII          1303
#define MCCCIV           1304
#define MCCCV            1305
#define MCCCVI           1306
#define MCCCVII          1307
#define MCCCVIII         1308
#define MCCCIX           1309
#define MCCCX            1310
#define MCCCXI           1311
#define MCCCXII          1312
#define MCCCXIII         1313
#define MCCCXIV          1314
#define MCCCXV           1315
#define MCCCXVI          1316
#define MCCCXVII         1317
#define MCCCXVIII        1318
#define MCCCXIX          1319
#define MCCCXX           1320
#define MCCCXXI          1321
#define MCCCXXII         1322
#define MCCCXXIII        1323
#define MCCCXXIV         1324
#define MCCCXXV          1325
#define MCCCXXVI         1326
#define MCCCXXVII        1327
#define MCCCXXVIII       1328
#define MCCCXXIX         1329
#define MCCCXXX          1330
#define MCCCXXXI         1331
#define MCCCXXXII        1332
#define MCCCXXXIII       1333
#define MCCCXXXIV        1334
#define MCCCXXXV         1335
#define MCCCXXXVI        1336
#define MCCCXXXVII       1337
#define MCCCXXXVIII      1338
#define MCCCXXXIX        1339
#define MCCCXL           1340
#define MCCCXLI          1341
#define MCCCXLII         1342
#define MCCCXLIII        1343
#define MCCCXLIV         1344
#define MCCCXLV          1345
#define MCCCXLVI         1346
#define MCCCXLVII        1347
#define MCCCXLVIII       1348
#define MCCCXLIX         1349
#define MCCCL            1350
#define MCCCLI           1351
#define MCCCLII          1352
#define MCCCLIII         1353
#define MCCCLIV          1354
#define MCCCLV           1355
#define MCCCLVI          1356
#define MCCCLVII         1357
#define MCCCLVIII        1358
#define MCCCLIX          1359
#define MCCCLX           1360
#define MCCCLXI          1361
#define MCCCLXII         1362
#define MCCCLXIII        1363
#define MCCCLXIV         1364
#define MCCCLXV          1365
#define MCCCLXVI         1366
#define MCCCLXVII        1367
#define MCCCLXVIII       1368
#define MCCCLXIX         1369
#define MCCCLXX          1370
#define MCCCLXXI         1371
#define MCCCLXXII        1372
#define MCCCLXXIII       1373
#define MCCCLXXIV        1374
#define MCCCLXXV         1375
#define MCCCLXXVI        1376
#define MCCCLXXVII       1377
#define MCCCLXXVIII      1378
#define MCCCLXXIX        1379
#define MCCCLXXX         1380
#define MCCCLXXXI        1381
#define MCCCLXXXII       1382
#define MCCCLXXXIII      1383
#define MCCCLXXXIV       1384
#define MCCCLXXXV        1385
#define MCCCLXXXVI       1386
#define MCCCLXXXVII      1387
#define MCCCLXXXVIII     1388
#define MCCCLXXXIX       1389
#define MCCCXC           1390
#define MCCCXCI          1391
#define MCCCXCII         1392
#define MCCCXCIII        1393
#define MCCCXCIV         1394
#define MCCCXCV          1395
#define MCCCXCVI         1396
#define MCCCXCVII        1397
#define MCCCXCVIII       1398
#define MCCCXCIX         1399
#define MCD              1400
#define MCDI             1401
#define MCDII            1402
#define MCDIII           1403
#define MCDIV            1404
#define MCDV             1405
#define MCDVI            1406
#define MCDVII           1407
#define MCDVIII          1408
#define MCDIX            1409
#define MCDX             1410
#define MCDXI            1411
#define MCDXII           1412
#define MCDXIII          1413
#define MCDXIV           1414
#define MCDXV            1415
#define MCDXVI           1416
#define MCDXVII          1417
#define MCDXVIII         1418
#define MCDXIX           1419
#define MCDXX            1420
#define MCDXXI           1421
#define MCDXXII          1422
#define MCDXXIII         1423
#define MCDXXIV          1424
#define MCDXXV           1425
#define MCDXXVI          1426
#define MCDXXVII         1427
#define MCDXXVIII        1428
#define MCDXXIX          1429
#define MCDXXX           1430
#define MCDXXXI          1431
#define MCDXXXII         1432
#define MCDXXXIII        1433
#define MCDXXXIV         1434
#define MCDXXXV          1435
#define MCDXXXVI         1436
#define MCDXXXVII        1437
#define MCDXXXVIII       1438
#define MCDXXXIX         1439
#define MCDXL            1440
#define MCDXLI           1441
#define MCDXLII          1442
#define MCDXLIII         1443
#define MCDXLIV          1444
#define MCDXLV           1445
#define MCDXLVI          1446
#define MCDXLVII         1447
#define MCDXLVIII        1448
#define MCDXLIX          1449
#define MCDL             1450
#define MCDLI            1451
#define MCDLII           1452
#define MCDLIII          1453
#define MCDLIV           1454
#define MCDLV            1455
#define MCDLVI           1456
#define MCDLVII          1457
#define MCDLVIII         1458
#define MCDLIX           1459
#define MCDLX            1460
#define MCDLXI           1461
#define MCDLXII          1462
#define MCDLXIII         1463
#define MCDLXIV          1464
#define MCDLXV           1465
#define MCDLXVI          1466
#define MCDLXVII         1467
#define MCDLXVIII        1468
#define MCDLXIX          1469
#define MCDLXX           1470
#define MCDLXXI          1471
#define MCDLXXII         1472
#define MCDLXXIII        1473
#define MCDLXXIV         1474
#define MCDLXXV          1475
#define MCDLXXVI         1476
#define MCDLXXVII        1477
#define MCDLXXVIII       1478
#define MCDLXXIX         1479
#define MCDLXXX          1480
#define MCDLXXXI         1481
#define MCDLXXXII        1482
#define MCDLXXXIII       1483
#define MCDLXXXIV        1484
#define MCDLXXXV         1485
#define MCDLXXXVI        1486
#define MCDLXXXVII       1487
#define MCDLXXXVIII      1488
#define MCDLXXXIX        1489
#define MCDXC            1490
#define MCDXCI           1491
#define MCDXCII          1492
#define MCDXCIII         1493
#define MCDXCIV          1494
#define MCDXCV           1495
#define MCDXCVI          1496
#define MCDXCVII         1497
#define MCDXCVIII        1498
#define MCDXCIX          1499
#define MD               1500
#define MDI              1501
#define MDII             1502
#define MDIII            1503
#define MDIV             1504
#define MDV              1505
#define MDVI             1506
#define MDVII            1507
#define MDVIII           1508
#define MDIX             1509
#define MDX              1510
#define MDXI             1511
#define MDXII            1512
#define MDXIII           1513
#define MDXIV            1514
#define MDXV             1515
#define MDXVI            1516
#define MDXVII           1517
#define MDXVIII          1518
#define MDXIX            1519
#define MDXX             1520
#define MDXXI            1521
#define MDXXII           1522
#define MDXXIII          1523
#define MDXXIV           1524
#define MDXXV            1525
#define MDXXVI           1526
#define MDXXVII          1527
#define MDXXVIII         1528
#define MDXXIX           1529
#define MDXXX            1530
#define MDXXXI           1531
#define MDXXXII          1532
#define MDXXXIII         1533
#define MDXXXIV          1534
#define MDXXXV           1535
#define MDXXXVI          1536
#define MDXXXVII         1537
#define MDXXXVIII        1538
#define MDXXXIX          1539
#define MDXL             1540
#define MDXLI            1541
#define MDXLII           1542
#define MDXLIII          1543
#define MDXLIV           1544
#define MDXLV            1545
#define MDXLVI           1546
#define MDXLVII          1547
#define MDXLVIII         1548
#define MDXLIX           1549
#define MDL              1550
#define MDLI             1551
#define MDLII            1552
#define MDLIII           1553
#define MDLIV            1554
#define MDLV             1555
#define MDLVI            1556
#define MDLVII           1557
#define MDLVIII          1558
#define MDLIX            1559
#define MDLX             1560
#define MDLXI            1561
#define MDLXII           1562
#define MDLXIII          1563
#define MDLXIV           1564
#define MDLXV            1565
#define MDLXVI           1566
#define MDLXVII          1567
#define MDLXVIII         1568
#define MDLXIX           1569
#define MDLXX            1570
#define MDLXXI           1571
#define MDLXXII          1572
#define MDLXXIII         1573
#define MDLXXIV          1574
#define MDLXXV           1575
#define MDLXXVI          1576
#define MDLXXVII         1577
#define MDLXXVIII        1578
#define MDLXXIX          1579
#define MDLXXX           1580
#define MDLXXXI          1581
#define MDLXXXII         1582
#define MDLXXXIII        1583
#define MDLXXXIV         1584
#define MDLXXXV          1585
#define MDLXXXVI         1586
#define MDLXXXVII        1587
#define MDLXXXVIII       1588
#define MDLXXXIX         1589
#define MDXC             1590
#define MDXCI            1591
#define MDXCII           1592
#define MDXCIII          1593
#define MDXCIV           1594
#define MDXCV            1595
#define MDXCVI           1596
#define MDXCVII          1597
#define MDXCVIII         1598
#define MDXCIX           1599
#define MDC              1600
#define MDCI             1601
#define MDCII            1602
#define MDCIII           1603
#define MDCIV            1604
#define MDCV             1605
#define MDCVI            1606
#define MDCVII           1607
#define MDCVIII          1608
#define MDCIX            1609
#define MDCX             1610
#define MDCXI            1611
#define MDCXII           1612
#define MDCXIII          1613
#define MDCXIV           1614
#define MDCXV            1615
#define MDCXVI           1616
#define MDCXVII          1617
#define MDCXVIII         1618
#define MDCXIX           1619
#define MDCXX            1620
#define MDCXXI           1621
#define MDCXXII          1622
#define MDCXXIII         1623
#define MDCXXIV          1624
#define MDCXXV           1625
#define MDCXXVI          1626
#define MDCXXVII         1627
#define MDCXXVIII        1628
#define MDCXXIX          1629
#define MDCXXX           1630
#define MDCXXXI          1631
#define MDCXXXII         1632
#define MDCXXXIII        1633
#define MDCXXXIV         1634
#define MDCXXXV          1635
#define MDCXXXVI         1636
#define MDCXXXVII        1637
#define MDCXXXVIII       1638
#define MDCXXXIX         1639
#define MDCXL            1640
#define MDCXLI           1641
#define MDCXLII          1642
#define MDCXLIII         1643
#define MDCXLIV          1644
#define MDCXLV           1645
#define MDCXLVI          1646
#define MDCXLVII         1647
#define MDCXLVIII        1648
#define MDCXLIX          1649
#define MDCL             1650
#define MDCLI            1651
#define MDCLII           1652
#define MDCLIII          1653
#define MDCLIV           1654
#define MDCLV            1655
#define MDCLVI           1656
#define MDCLVII          1657
#define MDCLVIII         1658
#define MDCLIX           1659
#define MDCLX            1660
#define MDCLXI           1661
#define MDCLXII          1662
#define MDCLXIII         1663
#define MDCLXIV          1664
#define MDCLXV           1665
#define MDCLXVI          1666
#define MDCLXVII         1667
#define MDCLXVIII        1668
#define MDCLXIX          1669
#define MDCLXX           1670
#define MDCLXXI          1671
#define MDCLXXII         1672
#define MDCLXXIII        1673
#define MDCLXXIV         1674
#define MDCLXXV          1675
#define MDCLXXVI         1676
#define MDCLXXVII        1677
#define MDCLXXVIII       1678
#define MDCLXXIX         1679
#define MDCLXXX          1680
#define MDCLXXXI         1681
#define MDCLXXXII        1682
#define MDCLXXXIII       1683
#define MDCLXXXIV        1684
#define MDCLXXXV         1685
#define MDCLXXXVI        1686
#define MDCLXXXVII       1687
#define MDCLXXXVIII      1688
#define MDCLXXXIX        1689
#define MDCXC            1690
#define MDCXCI           1691
#define MDCXCII          1692
#define MDCXCIII         1693
#define MDCXCIV          1694
#define MDCXCV           1695
#define MDCXCVI          1696
#define MDCXCVII         1697
#define MDCXCVIII        1698
#define MDCXCIX          1699
#define MDCC             1700
#define MDCCI            1701
#define MDCCII           1702
#define MDCCIII          1703
#define MDCCIV           1704
#define MDCCV            1705
#define MDCCVI           1706
#define MDCCVII          1707
#define MDCCVIII         1708
#define MDCCIX           1709
#define MDCCX            1710
#define MDCCXI           1711
#define MDCCXII          1712
#define MDCCXIII         1713
#define MDCCXIV          1714
#define MDCCXV           1715
#define MDCCXVI          1716
#define MDCCXVII         1717
#define MDCCXVIII        1718
#define MDCCXIX          1719
#define MDCCXX           1720
#define MDCCXXI          1721
#define MDCCXXII         1722
#define MDCCXXIII        1723
#define MDCCXXIV         1724
#define MDCCXXV          1725
#define MDCCXXVI         1726
#define MDCCXXVII        1727
#define MDCCXXVIII       1728
#define MDCCXXIX         1729
#define MDCCXXX          1730
#define MDCCXXXI         1731
#define MDCCXXXII        1732
#define MDCCXXXIII       1733
#define MDCCXXXIV        1734
#define MDCCXXXV         1735
#define MDCCXXXVI        1736
#define MDCCXXXVII       1737
#define MDCCXXXVIII      1738
#define MDCCXXXIX        1739
#define MDCCXL           1740
#define MDCCXLI          1741
#define MDCCXLII         1742
#define MDCCXLIII        1743
#define MDCCXLIV         1744
#define MDCCXLV          1745
#define MDCCXLVI         1746
#define MDCCXLVII        1747
#define MDCCXLVIII       1748
#define MDCCXLIX         1749
#define MDCCL            1750
#define MDCCLI           1751
#define MDCCLII          1752
#define MDCCLIII         1753
#define MDCCLIV          1754
#define MDCCLV           1755
#define MDCCLVI          1756
#define MDCCLVII         1757
#define MDCCLVIII        1758
#define MDCCLIX          1759
#define MDCCLX           1760
#define MDCCLXI          1761
#define MDCCLXII         1762
#define MDCCLXIII        1763
#define MDCCLXIV         1764
#define MDCCLXV          1765
#define MDCCLXVI         1766
#define MDCCLXVII        1767
#define MDCCLXVIII       1768
#define MDCCLXIX         1769
#define MDCCLXX          1770
#define MDCCLXXI         1771
#define MDCCLXXII        1772
#define MDCCLXXIII       1773
#define MDCCLXXIV        1774
#define MDCCLXXV         1775
#define MDCCLXXVI        1776
#define MDCCLXXVII       1777
#define MDCCLXXVIII      1778
#define MDCCLXXIX        1779
#define MDCCLXXX         1780
#define MDCCLXXXI        1781
#define MDCCLXXXII       1782
#define MDCCLXXXIII      1783
#define MDCCLXXXIV       1784
#define MDCCLXXXV        1785
#define MDCCLXXXVI       1786
#define MDCCLXXXVII      1787
#define MDCCLXXXVIII     1788
#define MDCCLXXXIX       1789
#define MDCCXC           1790
#define MDCCXCI          1791
#define MDCCXCII         1792
#define MDCCXCIII        1793
#define MDCCXCIV         1794
#define MDCCXCV          1795
#define MDCCXCVI         1796
#define MDCCXCVII        1797
#define MDCCXCVIII       1798
#define MDCCXCIX         1799
#define MDCCC            1800
#define MDCCCI           1801
#define MDCCCII          1802
#define MDCCCIII         1803
#define MDCCCIV          1804
#define MDCCCV           1805
#define MDCCCVI          1806
#define MDCCCVII         1807
#define MDCCCVIII        1808
#define MDCCCIX          1809
#define MDCCCX           1810
#define MDCCCXI          1811
#define MDCCCXII         1812
#define MDCCCXIII        1813
#define MDCCCXIV         1814
#define MDCCCXV          1815
#define MDCCCXVI         1816
#define MDCCCXVII        1817
#define MDCCCXVIII       1818
#define MDCCCXIX         1819
#define MDCCCXX          1820
#define MDCCCXXI         1821
#define MDCCCXXII        1822
#define MDCCCXXIII       1823
#define MDCCCXXIV        1824
#define MDCCCXXV         1825
#define MDCCCXXVI        1826
#define MDCCCXXVII       1827
#define MDCCCXXVIII      1828
#define MDCCCXXIX        1829
#define MDCCCXXX         1830
#define MDCCCXXXI        1831
#define MDCCCXXXII       1832
#define MDCCCXXXIII      1833
#define MDCCCXXXIV       1834
#define MDCCCXXXV        1835
#define MDCCCXXXVI       1836
#define MDCCCXXXVII      1837
#define MDCCCXXXVIII     1838
#define MDCCCXXXIX       1839
#define MDCCCXL          1840
#define MDCCCXLI         1841
#define MDCCCXLII        1842
#define MDCCCXLIII       1843
#define MDCCCXLIV        1844
#define MDCCCXLV         1845
#define MDCCCXLVI        1846
#define MDCCCXLVII       1847
#define MDCCCXLVIII      1848
#define MDCCCXLIX        1849
#define MDCCCL           1850
#define MDCCCLI          1851
#define MDCCCLII         1852
#define MDCCCLIII        1853
#define MDCCCLIV         1854
#define MDCCCLV          1855
#define MDCCCLVI         1856
#define MDCCCLVII        1857
#define MDCCCLVIII       1858
#define MDCCCLIX         1859
#define MDCCCLX          1860
#define MDCCCLXI         1861
#define MDCCCLXII        1862
#define MDCCCLXIII       1863
#define MDCCCLXIV        1864
#define MDCCCLXV         1865
#define MDCCCLXVI        1866
#define MDCCCLXVII       1867
#define MDCCCLXVIII      1868
#define MDCCCLXIX        1869
#define MDCCCLXX         1870
#define MDCCCLXXI        1871
#define MDCCCLXXII       1872
#define MDCCCLXXIII      1873
#define MDCCCLXXIV       1874
#define MDCCCLXXV        1875
#define MDCCCLXXVI       1876
#define MDCCCLXXVII      1877
#define MDCCCLXXVIII     1878
#define MDCCCLXXIX       1879
#define MDCCCLXXX        1880
#define MDCCCLXXXI       1881
#define MDCCCLXXXII      1882
#define MDCCCLXXXIII     1883
#define MDCCCLXXXIV      1884
#define MDCCCLXXXV       1885
#define MDCCCLXXXVI      1886
#define MDCCCLXXXVII     1887
#define MDCCCLXXXVIII    1888
#define MDCCCLXXXIX      1889
#define MDCCCXC          1890
#define MDCCCXCI         1891
#define MDCCCXCII        1892
#define MDCCCXCIII       1893
#define MDCCCXCIV        1894
#define MDCCCXCV         1895
#define MDCCCXCVI        1896
#define MDCCCXCVII       1897
#define MDCCCXCVIII      1898
#define MDCCCXCIX        1899
#define MCM              1900
#define MCMI             1901
#define MCMII            1902
#define MCMIII           1903
#define MCMIV            1904
#define MCMV             1905
#define MCMVI            1906
#define MCMVII           1907
#define MCMVIII          1908
#define MCMIX            1909
#define MCMX             1910
#define MCMXI            1911
#define MCMXII           1912
#define MCMXIII          1913
#define MCMXIV           1914
#define MCMXV            1915
#define MCMXVI           1916
#define MCMXVII          1917
#define MCMXVIII         1918
#define MCMXIX           1919
#define MCMXX            1920
#define MCMXXI           1921
#define MCMXXII          1922
#define MCMXXIII         1923
#define MCMXXIV          1924
#define MCMXXV           1925
#define MCMXXVI          1926
#define MCMXXVII         1927
#define MCMXXVIII        1928
#define MCMXXIX          1929
#define MCMXXX           1930
#define MCMXXXI          1931
#define MCMXXXII         1932
#define MCMXXXIII        1933
#define MCMXXXIV         1934
#define MCMXXXV          1935
#define MCMXXXVI         1936
#define MCMXXXVII        1937
#define MCMXXXVIII       1938
#define MCMXXXIX         1939
#define MCMXL            1940
#define MCMXLI           1941
#define MCMXLII          1942
#define MCMXLIII         1943
#define MCMXLIV          1944
#define MCMXLV           1945
#define MCMXLVI          1946
#define MCMXLVII         1947
#define MCMXLVIII        1948
#define MCMXLIX          1949
#define MCML             1950
#define MCMLI            1951
#define MCMLII           1952
#define MCMLIII          1953
#define MCMLIV           1954
#define MCMLV            1955
#define MCMLVI           1956
#define MCMLVII          1957
#define MCMLVIII         1958
#define MCMLIX           1959
#define MCMLX            1960
#define MCMLXI           1961
#define MCMLXII          1962
#define MCMLXIII         1963
#define MCMLXIV          1964
#define MCMLXV           1965
#define MCMLXVI          1966
#define MCMLXVII         1967
#define MCMLXVIII        1968
#define MCMLXIX          1969
#define MCMLXX           1970
#define MCMLXXI          1971
#define MCMLXXII         1972
#define MCMLXXIII        1973
#define MCMLXXIV         1974
#define MCMLXXV          1975
#define MCMLXXVI         1976
#define MCMLXXVII        1977
#define MCMLXXVIII       1978
#define MCMLXXIX         1979
#define MCMLXXX          1980
#define MCMLXXXI         1981
#define MCMLXXXII        1982
#define MCMLXXXIII       1983
#define MCMLXXXIV        1984
#define MCMLXXXV         1985
#define MCMLXXXVI        1986
#define MCMLXXXVII       1987
#define MCMLXXXVIII      1988
#define MCMLXXXIX        1989
#define MCMXC            1990
#define MCMXCI           1991
#define MCMXCII          1992
#define MCMXCIII         1993
#define MCMXCIV          1994
#define MCMXCV           1995
#define MCMXCVI          1996
#define MCMXCVII         1997
#define MCMXCVIII        1998
#define MCMXCIX          1999
#define MM               2000
#define MMI              2001
#define MMII             2002
#define MMIII            2003
#define MMIV             2004
#define MMV              2005
#define MMVI             2006
#define MMVII            2007
#define MMVIII           2008
#define MMIX             2009
#define MMX              2010
#define MMXI             2011
#define MMXII            2012
#define MMXIII           2013
#define MMXIV            2014
#define MMXV             2015
#define MMXVI            2016
#define MMXVII           2017
#define MMXVIII          2018
#define MMXIX            2019
#define MMXX             2020
#define MMXXI            2021
#define MMXXII           2022
#define MMXXIII          2023
#define MMXXIV           2024
#define MMXXV            2025
#define MMXXVI           2026
#define MMXXVII          2027
#define MMXXVIII         2028
#define MMXXIX           2029
#define MMXXX            2030
#define MMXXXI           2031
#define MMXXXII          2032
#define MMXXXIII         2033
#define MMXXXIV          2034
#define MMXXXV           2035
#define MMXXXVI          2036
#define MMXXXVII         2037
#define MMXXXVIII        2038
#define MMXXXIX          2039
#define MMXL             2040
#define MMXLI            2041
#define MMXLII           2042
#define MMXLIII          2043
#define MMXLIV           2044
#define MMXLV            2045
#define MMXLVI           2046
#define MMXLVII          2047
#define MMXLVIII         2048
#define MMXLIX           2049
#define MML              2050
#define MMLI             2051
#define MMLII            2052
#define MMLIII           2053
#define MMLIV            2054
#define MMLV             2055
#define MMLVI            2056
#define MMLVII           2057
#define MMLVIII          2058
#define MMLIX            2059
#define MMLX             2060
#define MMLXI            2061
#define MMLXII           2062
#define MMLXIII          2063
#define MMLXIV           2064
#define MMLXV            2065
#define MMLXVI           2066
#define MMLXVII          2067
#define MMLXVIII         2068
#define MMLXIX           2069
#define MMLXX            2070
#define MMLXXI           2071
#define MMLXXII          2072
#define MMLXXIII         2073
#define MMLXXIV          2074
#define MMLXXV           2075
#define MMLXXVI          2076
#define MMLXXVII         2077
#define MMLXXVIII        2078
#define MMLXXIX          2079
#define MMLXXX           2080
#define MMLXXXI          2081
#define MMLXXXII         2082
#define MMLXXXIII        2083
#define MMLXXXIV         2084
#define MMLXXXV          2085
#define MMLXXXVI         2086
#define MMLXXXVII        2087
#define MMLXXXVIII       2088
#define MMLXXXIX         2089
#define MMXC             2090
#define MMXCI            2091
#define MMXCII           2092
#define MMXCIII          2093
#define MMXCIV           2094
#define MMXCV            2095
#define MMXCVI           2096
#define MMXCVII          2097
#define MMXCVIII         2098
#define MMXCIX           2099
#define MMC              2100
#define MMCI             2101
#define MMCII            2102
#define MMCIII           2103
#define MMCIV            2104
#define MMCV             2105
#define MMCVI            2106
#define MMCVII           2107
#define MMCVIII          2108
#define MMCIX            2109
#define MMCX             2110
#define MMCXI            2111
#define MMCXII           2112
#define MMCXIII          2113
#define MMCXIV           2114
#define MMCXV            2115
#define MMCXVI           2116
#define MMCXVII          2117
#define MMCXVIII         2118
#define MMCXIX           2119
#define MMCXX            2120
#define MMCXXI           2121
#define MMCXXII          2122
#define MMCXXIII         2123
#define MMCXXIV          2124
#define MMCXXV           2125
#define MMCXXVI          2126
#define MMCXXVII         2127
#define MMCXXVIII        2128
#define MMCXXIX          2129
#define MMCXXX           2130
#define MMCXXXI          2131
#define MMCXXXII         2132
#define MMCXXXIII        2133
#define MMCXXXIV         2134
#define MMCXXXV          2135
#define MMCXXXVI         2136
#define MMCXXXVII        2137
#define MMCXXXVIII       2138
#define MMCXXXIX         2139
#define MMCXL            2140
#define MMCXLI           2141
#define MMCXLII          2142
#define MMCXLIII         2143
#define MMCXLIV          2144
#define MMCXLV           2145
#define MMCXLVI          2146
#define MMCXLVII         2147
#define MMCXLVIII        2148
#define MMCXLIX          2149
#define MMCL             2150
#define MMCLI            2151
#define MMCLII           2152
#define MMCLIII          2153
#define MMCLIV           2154
#define MMCLV            2155
#define MMCLVI           2156
#define MMCLVII          2157
#define MMCLVIII         2158
#define MMCLIX           2159
#define MMCLX            2160
#define MMCLXI           2161
#define MMCLXII          2162
#define MMCLXIII         2163
#define MMCLXIV          2164
#define MMCLXV           2165
#define MMCLXVI          2166
#define MMCLXVII         2167
#define MMCLXVIII        2168
#define MMCLXIX          2169
#define MMCLXX           2170
#define MMCLXXI          2171
#define MMCLXXII         2172
#define MMCLXXIII        2173
#define MMCLXXIV         2174
#define MMCLXXV          2175
#define MMCLXXVI         2176
#define MMCLXXVII        2177
#define MMCLXXVIII       2178
#define MMCLXXIX         2179
#define MMCLXXX          2180
#define MMCLXXXI         2181
#define MMCLXXXII        2182
#define MMCLXXXIII       2183
#define MMCLXXXIV        2184
#define MMCLXXXV         2185
#define MMCLXXXVI        2186
#define MMCLXXXVII       2187
#define MMCLXXXVIII      2188
#define MMCLXXXIX        2189
#define MMCXC            2190
#define MMCXCI           2191
#define MMCXCII          2192
#define MMCXCIII         2193
#define MMCXCIV          2194
#define MMCXCV           2195
#define MMCXCVI          2196
#define MMCXCVII         2197
#define MMCXCVIII        2198
#define MMCXCIX          2199
#define MMCC             2200
#define MMCCI            2201
#define MMCCII           2202
#define MMCCIII          2203
#define MMCCIV           2204
#define MMCCV            2205
#define MMCCVI           2206
#define MMCCVII          2207
#define MMCCVIII         2208
#define MMCCIX           2209
#define MMCCX            2210
#define MMCCXI           2211
#define MMCCXII          2212
#define MMCCXIII         2213
#define MMCCXIV          2214
#define MMCCXV           2215
#define MMCCXVI          2216
#define MMCCXVII         2217
#define MMCCXVIII        2218
#define MMCCXIX          2219
#define MMCCXX           2220
#define MMCCXXI          2221
#define MMCCXXII         2222
#define MMCCXXIII        2223
#define MMCCXXIV         2224
#define MMCCXXV          2225
#define MMCCXXVI         2226
#define MMCCXXVII        2227
#define MMCCXXVIII       2228
#define MMCCXXIX         2229
#define MMCCXXX          2230
#define MMCCXXXI         2231
#define MMCCXXXII        2232
#define MMCCXXXIII       2233
#define MMCCXXXIV        2234
#define MMCCXXXV         2235
#define MMCCXXXVI        2236
#define MMCCXXXVII       2237
#define MMCCXXXVIII      2238
#define MMCCXXXIX        2239
#define MMCCXL           2240
#define MMCCXLI          2241
#define MMCCXLII         2242
#define MMCCXLIII        2243
#define MMCCXLIV         2244
#define MMCCXLV          2245
#define MMCCXLVI         2246
#define MMCCXLVII        2247
#define MMCCXLVIII       2248
#define MMCCXLIX         2249
#define MMCCL            2250
#define MMCCLI           2251
#define MMCCLII          2252
#define MMCCLIII         2253
#define MMCCLIV          2254
#define MMCCLV           2255
#define MMCCLVI          2256
#define MMCCLVII         2257
#define MMCCLVIII        2258
#define MMCCLIX          2259
#define MMCCLX           2260
#define MMCCLXI          2261
#define MMCCLXII         2262
#define MMCCLXIII        2263
#define MMCCLXIV         2264
#define MMCCLXV          2265
#define MMCCLXVI         2266
#define MMCCLXVII        2267
#define MMCCLXVIII       2268
#define MMCCLXIX         2269
#define MMCCLXX          2270
#define MMCCLXXI         2271
#define MMCCLXXII        2272
#define MMCCLXXIII       2273
#define MMCCLXXIV        2274
#define MMCCLXXV         2275
#define MMCCLXXVI        2276
#define MMCCLXXVII       2277
#define MMCCLXXVIII      2278
#define MMCCLXXIX        2279
#define MMCCLXXX         2280
#define MMCCLXXXI        2281
#define MMCCLXXXII       2282
#define MMCCLXXXIII      2283
#define MMCCLXXXIV       2284
#define MMCCLXXXV        2285
#define MMCCLXXXVI       2286
#define MMCCLXXXVII      2287
#define MMCCLXXXVIII     2288
#define MMCCLXXXIX       2289
#define MMCCXC           2290
#define MMCCXCI          2291
#define MMCCXCII         2292
#define MMCCXCIII        2293
#define MMCCXCIV         2294
#define MMCCXCV          2295
#define MMCCXCVI         2296
#define MMCCXCVII        2297
#define MMCCXCVIII       2298
#define MMCCXCIX         2299
#define MMCCC            2300
#define MMCCCI           2301
#define MMCCCII          2302
#define MMCCCIII         2303
#define MMCCCIV          2304
#define MMCCCV           2305
#define MMCCCVI          2306
#define MMCCCVII         2307
#define MMCCCVIII        2308
#define MMCCCIX          2309
#define MMCCCX           2310
#define MMCCCXI          2311
#define MMCCCXII         2312
#define MMCCCXIII        2313
#define MMCCCXIV         2314
#define MMCCCXV          2315
#define MMCCCXVI         2316
#define MMCCCXVII        2317
#define MMCCCXVIII       2318
#define MMCCCXIX         2319
#define MMCCCXX          2320
#define MMCCCXXI         2321
#define MMCCCXXII        2322
#define MMCCCXXIII       2323
#define MMCCCXXIV        2324
#define MMCCCXXV         2325
#define MMCCCXXVI        2326
#define MMCCCXXVII       2327
#define MMCCCXXVIII      2328
#define MMCCCXXIX        2329
#define MMCCCXXX         2330
#define MMCCCXXXI        2331
#define MMCCCXXXII       2332
#define MMCCCXXXIII      2333
#define MMCCCXXXIV       2334
#define MMCCCXXXV        2335
#define MMCCCXXXVI       2336
#define MMCCCXXXVII      2337
#define MMCCCXXXVIII     2338
#define MMCCCXXXIX       2339
#define MMCCCXL          2340
#define MMCCCXLI         2341
#define MMCCCXLII        2342
#define MMCCCXLIII       2343
#define MMCCCXLIV        2344
#define MMCCCXLV         2345
#define MMCCCXLVI        2346
#define MMCCCXLVII       2347
#define MMCCCXLVIII      2348
#define MMCCCXLIX        2349
#define MMCCCL           2350
#define MMCCCLI          2351
#define MMCCCLII         2352
#define MMCCCLIII        2353
#define MMCCCLIV         2354
#define MMCCCLV          2355
#define MMCCCLVI         2356
#define MMCCCLVII        2357
#define MMCCCLVIII       2358
#define MMCCCLIX         2359
#define MMCCCLX          2360
#define MMCCCLXI         2361
#define MMCCCLXII        2362
#define MMCCCLXIII       2363
#define MMCCCLXIV        2364
#define MMCCCLXV         2365
#define MMCCCLXVI        2366
#define MMCCCLXVII       2367
#define MMCCCLXVIII      2368
#define MMCCCLXIX        2369
#define MMCCCLXX         2370
#define MMCCCLXXI        2371
#define MMCCCLXXII       2372
#define MMCCCLXXIII      2373
#define MMCCCLXXIV       2374
#define MMCCCLXXV        2375
#define MMCCCLXXVI       2376
#define MMCCCLXXVII      2377
#define MMCCCLXXVIII     2378
#define MMCCCLXXIX       2379
#define MMCCCLXXX        2380
#define MMCCCLXXXI       2381
#define MMCCCLXXXII      2382
#define MMCCCLXXXIII     2383
#define MMCCCLXXXIV      2384
#define MMCCCLXXXV       2385
#define MMCCCLXXXVI      2386
#define MMCCCLXXXVII     2387
#define MMCCCLXXXVIII    2388
#define MMCCCLXXXIX      2389
#define MMCCCXC          2390
#define MMCCCXCI         2391
#define MMCCCXCII        2392
#define MMCCCXCIII       2393
#define MMCCCXCIV        2394
#define MMCCCXCV         2395
#define MMCCCXCVI        2396
#define MMCCCXCVII       2397
#define MMCCCXCVIII      2398
#define MMCCCXCIX        2399
#define MMCD             2400
#define MMCDI            2401
#define MMCDII           2402
#define MMCDIII          2403
#define MMCDIV           2404
#define MMCDV            2405
#define MMCDVI           2406
#define MMCDVII          2407
#define MMCDVIII         2408
#define MMCDIX           2409
#define MMCDX            2410
#define MMCDXI           2411
#define MMCDXII          2412
#define MMCDXIII         2413
#define MMCDXIV          2414
#define MMCDXV           2415
#define MMCDXVI          2416
#define MMCDXVII         2417
#define MMCDXVIII        2418
#define MMCDXIX          2419
#define MMCDXX           2420
#define MMCDXXI          2421
#define MMCDXXII         2422
#define MMCDXXIII        2423
#define MMCDXXIV         2424
#define MMCDXXV          2425
#define MMCDXXVI         2426
#define MMCDXXVII        2427
#define MMCDXXVIII       2428
#define MMCDXXIX         2429
#define MMCDXXX          2430
#define MMCDXXXI         2431
#define MMCDXXXII        2432
#define MMCDXXXIII       2433
#define MMCDXXXIV        2434
#define MMCDXXXV         2435
#define MMCDXXXVI        2436
#define MMCDXXXVII       2437
#define MMCDXXXVIII      2438
#define MMCDXXXIX        2439
#define MMCDXL           2440
#define MMCDXLI          2441
#define MMCDXLII         2442
#define MMCDXLIII        2443
#define MMCDXLIV         2444
#define MMCDXLV          2445
#define MMCDXLVI         2446
#define MMCDXLVII        2447
#define MMCDXLVIII       2448
#define MMCDXLIX         2449
#define MMCDL            2450
#define MMCDLI           2451
#define MMCDLII          2452
#define MMCDLIII         2453
#define MMCDLIV          2454
#define MMCDLV           2455
#define MMCDLVI          2456
#define MMCDLVII         2457
#define MMCDLVIII        2458
#define MMCDLIX          2459
#define MMCDLX           2460
#define MMCDLXI          2461
#define MMCDLXII         2462
#define MMCDLXIII        2463
#define MMCDLXIV         2464
#define MMCDLXV          2465
#define MMCDLXVI         2466
#define MMCDLXVII        2467
#define MMCDLXVIII       2468
#define MMCDLXIX         2469
#define MMCDLXX          2470
#define MMCDLXXI         2471
#define MMCDLXXII        2472
#define MMCDLXXIII       2473
#define MMCDLXXIV        2474
#define MMCDLXXV         2475
#define MMCDLXXVI        2476
#define MMCDLXXVII       2477
#define MMCDLXXVIII      2478
#define MMCDLXXIX        2479
#define MMCDLXXX         2480
#define MMCDLXXXI        2481
#define MMCDLXXXII       2482
#define MMCDLXXXIII      2483
#define MMCDLXXXIV       2484
#define MMCDLXXXV        2485
#define MMCDLXXXVI       2486
#define MMCDLXXXVII      2487
#define MMCDLXXXVIII     2488
#define MMCDLXXXIX       2489
#define MMCDXC           2490
#define MMCDXCI          2491
#define MMCDXCII         2492
#define MMCDXCIII        2493
#define MMCDXCIV         2494
#define MMCDXCV          2495
#define MMCDXCVI         2496
#define MMCDXCVII        2497
#define MMCDXCVIII       2498
#define MMCDXCIX         2499
#define MMD              2500
#define MMDI             2501
#define MMDII            2502
#define MMDIII           2503
#define MMDIV            2504
#define MMDV             2505
#define MMDVI            2506
#define MMDVII           2507
#define MMDVIII          2508
#define MMDIX            2509
#define MMDX             2510
#define MMDXI            2511
#define MMDXII           2512
#define MMDXIII          2513
#define MMDXIV           2514
#define MMDXV            2515
#define MMDXVI           2516
#define MMDXVII          2517
#define MMDXVIII         2518
#define MMDXIX           2519
#define MMDXX            2520
#define MMDXXI           2521
#define MMDXXII          2522
#define MMDXXIII         2523
#define MMDXXIV          2524
#define MMDXXV           2525
#define MMDXXVI          2526
#define MMDXXVII         2527
#define MMDXXVIII        2528
#define MMDXXIX          2529
#define MMDXXX           2530
#define MMDXXXI          2531
#define MMDXXXII         2532
#define MMDXXXIII        2533
#define MMDXXXIV         2534
#define MMDXXXV          2535
#define MMDXXXVI         2536
#define MMDXXXVII        2537
#define MMDXXXVIII       2538
#define MMDXXXIX         2539
#define MMDXL            2540
#define MMDXLI           2541
#define MMDXLII          2542
#define MMDXLIII         2543
#define MMDXLIV          2544
#define MMDXLV           2545
#define MMDXLVI          2546
#define MMDXLVII         2547
#define MMDXLVIII        2548
#define MMDXLIX          2549
#define MMDL             2550
#define MMDLI            2551
#define MMDLII           2552
#define MMDLIII          2553
#define MMDLIV           2554
#define MMDLV            2555
#define MMDLVI           2556
#define MMDLVII          2557
#define MMDLVIII         2558
#define MMDLIX           2559
#define MMDLX            2560
#define MMDLXI           2561
#define MMDLXII          2562
#define MMDLXIII         2563
#define MMDLXIV          2564
#define MMDLXV           2565
#define MMDLXVI          2566
#define MMDLXVII         2567
#define MMDLXVIII        2568
#define MMDLXIX          2569
#define MMDLXX           2570
#define MMDLXXI          2571
#define MMDLXXII         2572
#define MMDLXXIII        2573
#define MMDLXXIV         2574
#define MMDLXXV          2575
#define MMDLXXVI         2576
#define MMDLXXVII        2577
#define MMDLXXVIII       2578
#define MMDLXXIX         2579
#define MMDLXXX          2580
#define MMDLXXXI         2581
#define MMDLXXXII        2582
#define MMDLXXXIII       2583
#define MMDLXXXIV        2584
#define MMDLXXXV         2585
#define MMDLXXXVI        2586
#define MMDLXXXVII       2587
#define MMDLXXXVIII      2588
#define MMDLXXXIX        2589
#define MMDXC            2590
#define MMDXCI           2591
#define MMDXCII          2592
#define MMDXCIII         2593
#define MMDXCIV          2594
#define MMDXCV           2595
#define MMDXCVI          2596
#define MMDXCVII         2597
#define MMDXCVIII        2598
#define MMDXCIX          2599
#define MMDC             2600
#define MMDCI            2601
#define MMDCII           2602
#define MMDCIII          2603
#define MMDCIV           2604
#define MMDCV            2605
#define MMDCVI           2606
#define MMDCVII          2607
#define MMDCVIII         2608
#define MMDCIX           2609
#define MMDCX            2610
#define MMDCXI           2611
#define MMDCXII          2612
#define MMDCXIII         2613
#define MMDCXIV          2614
#define MMDCXV           2615
#define MMDCXVI          2616
#define MMDCXVII         2617
#define MMDCXVIII        2618
#define MMDCXIX          2619
#define MMDCXX           2620
#define MMDCXXI          2621
#define MMDCXXII         2622
#define MMDCXXIII        2623
#define MMDCXXIV         2624
#define MMDCXXV          2625
#define MMDCXXVI         2626
#define MMDCXXVII        2627
#define MMDCXXVIII       2628
#define MMDCXXIX         2629
#define MMDCXXX          2630
#define MMDCXXXI         2631
#define MMDCXXXII        2632
#define MMDCXXXIII       2633
#define MMDCXXXIV        2634
#define MMDCXXXV         2635
#define MMDCXXXVI        2636
#define MMDCXXXVII       2637
#define MMDCXXXVIII      2638
#define MMDCXXXIX        2639
#define MMDCXL           2640
#define MMDCXLI          2641
#define MMDCXLII         2642
#define MMDCXLIII        2643
#define MMDCXLIV         2644
#define MMDCXLV          2645
#define MMDCXLVI         2646
#define MMDCXLVII        2647
#define MMDCXLVIII       2648
#define MMDCXLIX         2649
#define MMDCL            2650
#define MMDCLI           2651
#define MMDCLII          2652
#define MMDCLIII         2653
#define MMDCLIV          2654
#define MMDCLV           2655
#define MMDCLVI          2656
#define MMDCLVII         2657
#define MMDCLVIII        2658
#define MMDCLIX          2659
#define MMDCLX           2660
#define MMDCLXI          2661
#define MMDCLXII         2662
#define MMDCLXIII        2663
#define MMDCLXIV         2664
#define MMDCLXV          2665
#define MMDCLXVI         2666
#define MMDCLXVII        2667
#define MMDCLXVIII       2668
#define MMDCLXIX         2669
#define MMDCLXX          2670
#define MMDCLXXI         2671
#define MMDCLXXII        2672
#define MMDCLXXIII       2673
#define MMDCLXXIV        2674
#define MMDCLXXV         2675
#define MMDCLXXVI        2676
#define MMDCLXXVII       2677
#define MMDCLXXVIII      2678
#define MMDCLXXIX        2679
#define MMDCLXXX         2680
#define MMDCLXXXI        2681
#define MMDCLXXXII       2682
#define MMDCLXXXIII      2683
#define MMDCLXXXIV       2684
#define MMDCLXXXV        2685
#define MMDCLXXXVI       2686
#define MMDCLXXXVII      2687
#define MMDCLXXXVIII     2688
#define MMDCLXXXIX       2689
#define MMDCXC           2690
#define MMDCXCI          2691
#define MMDCXCII         2692
#define MMDCXCIII        2693
#define MMDCXCIV         2694
#define MMDCXCV          2695
#define MMDCXCVI         2696
#define MMDCXCVII        2697
#define MMDCXCVIII       2698
#define MMDCXCIX         2699
#define MMDCC            2700
#define MMDCCI           2701
#define MMDCCII          2702
#define MMDCCIII         2703
#define MMDCCIV          2704
#define MMDCCV           2705
#define MMDCCVI          2706
#define MMDCCVII         2707
#define MMDCCVIII        2708
#define MMDCCIX          2709
#define MMDCCX           2710
#define MMDCCXI          2711
#define MMDCCXII         2712
#define MMDCCXIII        2713
#define MMDCCXIV         2714
#define MMDCCXV          2715
#define MMDCCXVI         2716
#define MMDCCXVII        2717
#define MMDCCXVIII       2718
#define MMDCCXIX         2719
#define MMDCCXX          2720
#define MMDCCXXI         2721
#define MMDCCXXII        2722
#define MMDCCXXIII       2723
#define MMDCCXXIV        2724
#define MMDCCXXV         2725
#define MMDCCXXVI        2726
#define MMDCCXXVII       2727
#define MMDCCXXVIII      2728
#define MMDCCXXIX        2729
#define MMDCCXXX         2730
#define MMDCCXXXI        2731
#define MMDCCXXXII       2732
#define MMDCCXXXIII      2733
#define MMDCCXXXIV       2734
#define MMDCCXXXV        2735
#define MMDCCXXXVI       2736
#define MMDCCXXXVII      2737
#define MMDCCXXXVIII     2738
#define MMDCCXXXIX       2739
#define MMDCCXL          2740
#define MMDCCXLI         2741
#define MMDCCXLII        2742
#define MMDCCXLIII       2743
#define MMDCCXLIV        2744
#define MMDCCXLV         2745
#define MMDCCXLVI        2746
#define MMDCCXLVII       2747
#define MMDCCXLVIII      2748
#define MMDCCXLIX        2749
#define MMDCCL           2750
#define MMDCCLI          2751
#define MMDCCLII         2752
#define MMDCCLIII        2753
#define MMDCCLIV         2754
#define MMDCCLV          2755
#define MMDCCLVI         2756
#define MMDCCLVII        2757
#define MMDCCLVIII       2758
#define MMDCCLIX         2759
#define MMDCCLX          2760
#define MMDCCLXI         2761
#define MMDCCLXII        2762
#define MMDCCLXIII       2763
#define MMDCCLXIV        2764
#define MMDCCLXV         2765
#define MMDCCLXVI        2766
#define MMDCCLXVII       2767
#define MMDCCLXVIII      2768
#define MMDCCLXIX        2769
#define MMDCCLXX         2770
#define MMDCCLXXI        2771
#define MMDCCLXXII       2772
#define MMDCCLXXIII      2773
#define MMDCCLXXIV       2774
#define MMDCCLXXV        2775
#define MMDCCLXXVI       2776
#define MMDCCLXXVII      2777
#define MMDCCLXXVIII     2778
#define MMDCCLXXIX       2779
#define MMDCCLXXX        2780
#define MMDCCLXXXI       2781
#define MMDCCLXXXII      2782
#define MMDCCLXXXIII     2783
#define MMDCCLXXXIV      2784
#define MMDCCLXXXV       2785
#define MMDCCLXXXVI      2786
#define MMDCCLXXXVII     2787
#define MMDCCLXXXVIII    2788
#define MMDCCLXXXIX      2789
#define MMDCCXC          2790
#define MMDCCXCI         2791
#define MMDCCXCII        2792
#define MMDCCXCIII       2793
#define MMDCCXCIV        2794
#define MMDCCXCV         2795
#define MMDCCXCVI        2796
#define MMDCCXCVII       2797
#define MMDCCXCVIII      2798
#define MMDCCXCIX        2799
#define MMDCCC           2800
#define MMDCCCI          2801
#define MMDCCCII         2802
#define MMDCCCIII        2803
#define MMDCCCIV         2804
#define MMDCCCV          2805
#define MMDCCCVI         2806
#define MMDCCCVII        2807
#define MMDCCCVIII       2808
#define MMDCCCIX         2809
#define MMDCCCX          2810
#define MMDCCCXI         2811
#define MMDCCCXII        2812
#define MMDCCCXIII       2813
#define MMDCCCXIV        2814
#define MMDCCCXV         2815
#define MMDCCCXVI        2816
#define MMDCCCXVII       2817
#define MMDCCCXVIII      2818
#define MMDCCCXIX        2819
#define MMDCCCXX         2820
#define MMDCCCXXI        2821
#define MMDCCCXXII       2822
#define MMDCCCXXIII      2823
#define MMDCCCXXIV       2824
#define MMDCCCXXV        2825
#define MMDCCCXXVI       2826
#define MMDCCCXXVII      2827
#define MMDCCCXXVIII     2828
#define MMDCCCXXIX       2829
#define MMDCCCXXX        2830
#define MMDCCCXXXI       2831
#define MMDCCCXXXII      2832
#define MMDCCCXXXIII     2833
#define MMDCCCXXXIV      2834
#define MMDCCCXXXV       2835
#define MMDCCCXXXVI      2836
#define MMDCCCXXXVII     2837
#define MMDCCCXXXVIII    2838
#define MMDCCCXXXIX      2839
#define MMDCCCXL         2840
#define MMDCCCXLI        2841
#define MMDCCCXLII       2842
#define MMDCCCXLIII      2843
#define MMDCCCXLIV       2844
#define MMDCCCXLV        2845
#define MMDCCCXLVI       2846
#define MMDCCCXLVII      2847
#define MMDCCCXLVIII     2848
#define MMDCCCXLIX       2849
#define MMDCCCL          2850
#define MMDCCCLI         2851
#define MMDCCCLII        2852
#define MMDCCCLIII       2853
#define MMDCCCLIV        2854
#define MMDCCCLV         2855
#define MMDCCCLVI        2856
#define MMDCCCLVII       2857
#define MMDCCCLVIII      2858
#define MMDCCCLIX        2859
#define MMDCCCLX         2860
#define MMDCCCLXI        2861
#define MMDCCCLXII       2862
#define MMDCCCLXIII      2863
#define MMDCCCLXIV       2864
#define MMDCCCLXV        2865
#define MMDCCCLXVI       2866
#define MMDCCCLXVII      2867
#define MMDCCCLXVIII     2868
#define MMDCCCLXIX       2869
#define MMDCCCLXX        2870
#define MMDCCCLXXI       2871
#define MMDCCCLXXII      2872
#define MMDCCCLXXIII     2873
#define MMDCCCLXXIV      2874
#define MMDCCCLXXV       2875
#define MMDCCCLXXVI      2876
#define MMDCCCLXXVII     2877
#define MMDCCCLXXVIII    2878
#define MMDCCCLXXIX      2879
#define MMDCCCLXXX       2880
#define MMDCCCLXXXI      2881
#define MMDCCCLXXXII     2882
#define MMDCCCLXXXIII    2883
#define MMDCCCLXXXIV     2884
#define MMDCCCLXXXV      2885
#define MMDCCCLXXXVI     2886
#define MMDCCCLXXXVII    2887
#define MMDCCCLXXXVIII   2888
#define MMDCCCLXXXIX     2889
#define MMDCCCXC         2890
#define MMDCCCXCI        2891
#define MMDCCCXCII       2892
#define MMDCCCXCIII      2893
#define MMDCCCXCIV       2894
#define MMDCCCXCV        2895
#define MMDCCCXCVI       2896
#define MMDCCCXCVII      2897
#define MMDCCCXCVIII     2898
#define MMDCCCXCIX       2899
#define MMCM             2900
#define MMCMI            2901
#define MMCMII           2902
#define MMCMIII          2903
#define MMCMIV           2904
#define MMCMV            2905
#define MMCMVI           2906
#define MMCMVII          2907
#define MMCMVIII         2908
#define MMCMIX           2909
#define MMCMX            2910
#define MMCMXI           2911
#define MMCMXII          2912
#define MMCMXIII         2913
#define MMCMXIV          2914
#define MMCMXV           2915
#define MMCMXVI          2916
#define MMCMXVII         2917
#define MMCMXVIII        2918
#define MMCMXIX          2919
#define MMCMXX           2920
#define MMCMXXI          2921
#define MMCMXXII         2922
#define MMCMXXIII        2923
#define MMCMXXIV         2924
#define MMCMXXV          2925
#define MMCMXXVI         2926
#define MMCMXXVII        2927
#define MMCMXXVIII       2928
#define MMCMXXIX         2929
#define MMCMXXX          2930
#define MMCMXXXI         2931
#define MMCMXXXII        2932
#define MMCMXXXIII       2933
#define MMCMXXXIV        2934
#define MMCMXXXV         2935
#define MMCMXXXVI        2936
#define MMCMXXXVII       2937
#define MMCMXXXVIII      2938
#define MMCMXXXIX        2939
#define MMCMXL           2940
#define MMCMXLI          2941
#define MMCMXLII         2942
#define MMCMXLIII        2943
#define MMCMXLIV         2944
#define MMCMXLV          2945
#define MMCMXLVI         2946
#define MMCMXLVII        2947
#define MMCMXLVIII       2948
#define MMCMXLIX         2949
#define MMCML            2950
#define MMCMLI           2951
#define MMCMLII          2952
#define MMCMLIII         2953
#define MMCMLIV          2954
#define MMCMLV           2955
#define MMCMLVI          2956
#define MMCMLVII         2957
#define MMCMLVIII        2958
#define MMCMLIX          2959
#define MMCMLX           2960
#define MMCMLXI          2961
#define MMCMLXII         2962
#define MMCMLXIII        2963
#define MMCMLXIV         2964
#define MMCMLXV          2965
#define MMCMLXVI         2966
#define MMCMLXVII        2967
#define MMCMLXVIII       2968
#define MMCMLXIX         2969
#define MMCMLXX          2970
#define MMCMLXXI         2971
#define MMCMLXXII        2972
#define MMCMLXXIII       2973
#define MMCMLXXIV        2974
#define MMCMLXXV         2975
#define MMCMLXXVI        2976
#define MMCMLXXVII       2977
#define MMCMLXXVIII      2978
#define MMCMLXXIX        2979
#define MMCMLXXX         2980
#define MMCMLXXXI        2981
#define MMCMLXXXII       2982
#define MMCMLXXXIII      2983
#define MMCMLXXXIV       2984
#define MMCMLXXXV        2985
#define MMCMLXXXVI       2986
#define MMCMLXXXVII      2987
#define MMCMLXXXVIII     2988
#define MMCMLXXXIX       2989
#define MMCMXC           2990
#define MMCMXCI          2991
#define MMCMXCII         2992
#define MMCMXCIII        2993
#define MMCMXCIV         2994
#define MMCMXCV          2995
#define MMCMXCVI         2996
#define MMCMXCVII        2997
#define MMCMXCVIII       2998
#define MMCMXCIX         2999
#define MMM              3000
#define MMMI             3001
#define MMMII            3002
#define MMMIII           3003
#define MMMIV            3004
#define MMMV             3005
#define MMMVI            3006
#define MMMVII           3007
#define MMMVIII          3008
#define MMMIX            3009
#define MMMX             3010
#define MMMXI            3011
#define MMMXII           3012
#define MMMXIII          3013
#define MMMXIV           3014
#define MMMXV            3015
#define MMMXVI           3016
#define MMMXVII          3017
#define MMMXVIII         3018
#define MMMXIX           3019
#define MMMXX            3020
#define MMMXXI           3021
#define MMMXXII          3022
#define MMMXXIII         3023
#define MMMXXIV          3024
#define MMMXXV           3025
#define MMMXXVI          3026
#define MMMXXVII         3027
#define MMMXXVIII        3028
#define MMMXXIX          3029
#define MMMXXX           3030
#define MMMXXXI          3031
#define MMMXXXII         3032
#define MMMXXXIII        3033
#define MMMXXXIV         3034
#define MMMXXXV          3035
#define MMMXXXVI         3036
#define MMMXXXVII        3037
#define MMMXXXVIII       3038
#define MMMXXXIX         3039
#define MMMXL            3040
#define MMMXLI           3041
#define MMMXLII          3042
#define MMMXLIII         3043
#define MMMXLIV          3044
#define MMMXLV           3045
#define MMMXLVI          3046
#define MMMXLVII         3047
#define MMMXLVIII        3048
#define MMMXLIX          3049
#define MMML             3050
#define MMMLI            3051
#define MMMLII           3052
#define MMMLIII          3053
#define MMMLIV           3054
#define MMMLV            3055
#define MMMLVI           3056
#define MMMLVII          3057
#define MMMLVIII         3058
#define MMMLIX           3059
#define MMMLX            3060
#define MMMLXI           3061
#define MMMLXII          3062
#define MMMLXIII         3063
#define MMMLXIV          3064
#define MMMLXV           3065
#define MMMLXVI          3066
#define MMMLXVII         3067
#define MMMLXVIII        3068
#define MMMLXIX          3069
#define MMMLXX           3070
#define MMMLXXI          3071
#define MMMLXXII         3072
#define MMMLXXIII        3073
#define MMMLXXIV         3074
#define MMMLXXV          3075
#define MMMLXXVI         3076
#define MMMLXXVII        3077
#define MMMLXXVIII       3078
#define MMMLXXIX         3079
#define MMMLXXX          3080
#define MMMLXXXI         3081
#define MMMLXXXII        3082
#define MMMLXXXIII       3083
#define MMMLXXXIV        3084
#define MMMLXXXV         3085
#define MMMLXXXVI        3086
#define MMMLXXXVII       3087
#define MMMLXXXVIII      3088
#define MMMLXXXIX        3089
#define MMMXC            3090
#define MMMXCI           3091
#define MMMXCII          3092
#define MMMXCIII         3093
#define MMMXCIV          3094
#define MMMXCV           3095
#define MMMXCVI          3096
#define MMMXCVII         3097
#define MMMXCVIII        3098
#define MMMXCIX          3099
#define MMMC             3100
#define MMMCI            3101
#define MMMCII           3102
#define MMMCIII          3103
#define MMMCIV           3104
#define MMMCV            3105
#define MMMCVI           3106
#define MMMCVII          3107
#define MMMCVIII         3108
#define MMMCIX           3109
#define MMMCX            3110
#define MMMCXI           3111
#define MMMCXII          3112
#define MMMCXIII         3113
#define MMMCXIV          3114
#define MMMCXV           3115
#define MMMCXVI          3116
#define MMMCXVII         3117
#define MMMCXVIII        3118
#define MMMCXIX          3119
#define MMMCXX           3120
#define MMMCXXI          3121
#define MMMCXXII         3122
#define MMMCXXIII        3123
#define MMMCXXIV         3124
#define MMMCXXV          3125
#define MMMCXXVI         3126
#define MMMCXXVII        3127
#define MMMCXXVIII       3128
#define MMMCXXIX         3129
#define MMMCXXX          3130
#define MMMCXXXI         3131
#define MMMCXXXII        3132
#define MMMCXXXIII       3133
#define MMMCXXXIV        3134
#define MMMCXXXV         3135
#define MMMCXXXVI        3136
#define MMMCXXXVII       3137
#define MMMCXXXVIII      3138
#define MMMCXXXIX        3139
#define MMMCXL           3140
#define MMMCXLI          3141
#define MMMCXLII         3142
#define MMMCXLIII        3143
#define MMMCXLIV         3144
#define MMMCXLV          3145
#define MMMCXLVI         3146
#define MMMCXLVII        3147
#define MMMCXLVIII       3148
#define MMMCXLIX         3149
#define MMMCL            3150
#define MMMCLI           3151
#define MMMCLII          3152
#define MMMCLIII         3153
#define MMMCLIV          3154
#define MMMCLV           3155
#define MMMCLVI          3156
#define MMMCLVII         3157
#define MMMCLVIII        3158
#define MMMCLIX          3159
#define MMMCLX           3160
#define MMMCLXI          3161
#define MMMCLXII         3162
#define MMMCLXIII        3163
#define MMMCLXIV         3164
#define MMMCLXV          3165
#define MMMCLXVI         3166
#define MMMCLXVII        3167
#define MMMCLXVIII       3168
#define MMMCLXIX         3169
#define MMMCLXX          3170
#define MMMCLXXI         3171
#define MMMCLXXII        3172
#define MMMCLXXIII       3173
#define MMMCLXXIV        3174
#define MMMCLXXV         3175
#define MMMCLXXVI        3176
#define MMMCLXXVII       3177
#define MMMCLXXVIII      3178
#define MMMCLXXIX        3179
#define MMMCLXXX         3180
#define MMMCLXXXI        3181
#define MMMCLXXXII       3182
#define MMMCLXXXIII      3183
#define MMMCLXXXIV       3184
#define MMMCLXXXV        3185
#define MMMCLXXXVI       3186
#define MMMCLXXXVII      3187
#define MMMCLXXXVIII     3188
#define MMMCLXXXIX       3189
#define MMMCXC           3190
#define MMMCXCI          3191
#define MMMCXCII         3192
#define MMMCXCIII        3193
#define MMMCXCIV         3194
#define MMMCXCV          3195
#define MMMCXCVI         3196
#define MMMCXCVII        3197
#define MMMCXCVIII       3198
#define MMMCXCIX         3199
#define MMMCC            3200
#define MMMCCI           3201
#define MMMCCII          3202
#define MMMCCIII         3203
#define MMMCCIV          3204
#define MMMCCV           3205
#define MMMCCVI          3206
#define MMMCCVII         3207
#define MMMCCVIII        3208
#define MMMCCIX          3209
#define MMMCCX           3210
#define MMMCCXI          3211
#define MMMCCXII         3212
#define MMMCCXIII        3213
#define MMMCCXIV         3214
#define MMMCCXV          3215
#define MMMCCXVI         3216
#define MMMCCXVII        3217
#define MMMCCXVIII       3218
#define MMMCCXIX         3219
#define MMMCCXX          3220
#define MMMCCXXI         3221
#define MMMCCXXII        3222
#define MMMCCXXIII       3223
#define MMMCCXXIV        3224
#define MMMCCXXV         3225
#define MMMCCXXVI        3226
#define MMMCCXXVII       3227
#define MMMCCXXVIII      3228
#define MMMCCXXIX        3229
#define MMMCCXXX         3230
#define MMMCCXXXI        3231
#define MMMCCXXXII       3232
#define MMMCCXXXIII      3233
#define MMMCCXXXIV       3234
#define MMMCCXXXV        3235
#define MMMCCXXXVI       3236
#define MMMCCXXXVII      3237
#define MMMCCXXXVIII     3238
#define MMMCCXXXIX       3239
#define MMMCCXL          3240
#define MMMCCXLI         3241
#define MMMCCXLII        3242
#define MMMCCXLIII       3243
#define MMMCCXLIV        3244
#define MMMCCXLV         3245
#define MMMCCXLVI        3246
#define MMMCCXLVII       3247
#define MMMCCXLVIII      3248
#define MMMCCXLIX        3249
#define MMMCCL           3250
#define MMMCCLI          3251
#define MMMCCLII         3252
#define MMMCCLIII        3253
#define MMMCCLIV         3254
#define MMMCCLV          3255
#define MMMCCLVI         3256
#define MMMCCLVII        3257
#define MMMCCLVIII       3258
#define MMMCCLIX         3259
#define MMMCCLX          3260
#define MMMCCLXI         3261
#define MMMCCLXII        3262
#define MMMCCLXIII       3263
#define MMMCCLXIV        3264
#define MMMCCLXV         3265
#define MMMCCLXVI        3266
#define MMMCCLXVII       3267
#define MMMCCLXVIII      3268
#define MMMCCLXIX        3269
#define MMMCCLXX         3270
#define MMMCCLXXI        3271
#define MMMCCLXXII       3272
#define MMMCCLXXIII      3273
#define MMMCCLXXIV       3274
#define MMMCCLXXV        3275
#define MMMCCLXXVI       3276
#define MMMCCLXXVII      3277
#define MMMCCLXXVIII     3278
#define MMMCCLXXIX       3279
#define MMMCCLXXX        3280
#define MMMCCLXXXI       3281
#define MMMCCLXXXII      3282
#define MMMCCLXXXIII     3283
#define MMMCCLXXXIV      3284
#define MMMCCLXXXV       3285
#define MMMCCLXXXVI      3286
#define MMMCCLXXXVII     3287
#define MMMCCLXXXVIII    3288
#define MMMCCLXXXIX      3289
#define MMMCCXC          3290
#define MMMCCXCI         3291
#define MMMCCXCII        3292
#define MMMCCXCIII       3293
#define MMMCCXCIV        3294
#define MMMCCXCV         3295
#define MMMCCXCVI        3296
#define MMMCCXCVII       3297
#define MMMCCXCVIII      3298
#define MMMCCXCIX        3299
#define MMMCCC           3300
#define MMMCCCI          3301
#define MMMCCCII         3302
#define MMMCCCIII        3303
#define MMMCCCIV         3304
#define MMMCCCV          3305
#define MMMCCCVI         3306
#define MMMCCCVII        3307
#define MMMCCCVIII       3308
#define MMMCCCIX         3309
#define MMMCCCX          3310
#define MMMCCCXI         3311
#define MMMCCCXII        3312
#define MMMCCCXIII       3313
#define MMMCCCXIV        3314
#define MMMCCCXV         3315
#define MMMCCCXVI        3316
#define MMMCCCXVII       3317
#define MMMCCCXVIII      3318
#define MMMCCCXIX        3319
#define MMMCCCXX         3320
#define MMMCCCXXI        3321
#define MMMCCCXXII       3322
#define MMMCCCXXIII      3323
#define MMMCCCXXIV       3324
#define MMMCCCXXV        3325
#define MMMCCCXXVI       3326
#define MMMCCCXXVII      3327
#define MMMCCCXXVIII     3328
#define MMMCCCXXIX       3329
#define MMMCCCXXX        3330
#define MMMCCCXXXI       3331
#define MMMCCCXXXII      3332
#define MMMCCCXXXIII     3333
#define MMMCCCXXXIV      3334
#define MMMCCCXXXV       3335
#define MMMCCCXXXVI      3336
#define MMMCCCXXXVII     3337
#define MMMCCCXXXVIII    3338
#define MMMCCCXXXIX      3339
#define MMMCCCXL         3340
#define MMMCCCXLI        3341
#define MMMCCCXLII       3342
#define MMMCCCXLIII      3343
#define MMMCCCXLIV       3344
#define MMMCCCXLV        3345
#define MMMCCCXLVI       3346
#define MMMCCCXLVII      3347
#define MMMCCCXLVIII     3348
#define MMMCCCXLIX       3349
#define MMMCCCL          3350
#define MMMCCCLI         3351
#define MMMCCCLII        3352
#define MMMCCCLIII       3353
#define MMMCCCLIV        3354
#define MMMCCCLV         3355
#define MMMCCCLVI        3356
#define MMMCCCLVII       3357
#define MMMCCCLVIII      3358
#define MMMCCCLIX        3359
#define MMMCCCLX         3360
#define MMMCCCLXI        3361
#define MMMCCCLXII       3362
#define MMMCCCLXIII      3363
#define MMMCCCLXIV       3364
#define MMMCCCLXV        3365
#define MMMCCCLXVI       3366
#define MMMCCCLXVII      3367
#define MMMCCCLXVIII     3368
#define MMMCCCLXIX       3369
#define MMMCCCLXX        3370
#define MMMCCCLXXI       3371
#define MMMCCCLXXII      3372
#define MMMCCCLXXIII     3373
#define MMMCCCLXXIV      3374
#define MMMCCCLXXV       3375
#define MMMCCCLXXVI      3376
#define MMMCCCLXXVII     3377
#define MMMCCCLXXVIII    3378
#define MMMCCCLXXIX      3379
#define MMMCCCLXXX       3380
#define MMMCCCLXXXI      3381
#define MMMCCCLXXXII     3382
#define MMMCCCLXXXIII    3383
#define MMMCCCLXXXIV     3384
#define MMMCCCLXXXV      3385
#define MMMCCCLXXXVI     3386
#define MMMCCCLXXXVII    3387
#define MMMCCCLXXXVIII   3388
#define MMMCCCLXXXIX     3389
#define MMMCCCXC         3390
#define MMMCCCXCI        3391
#define MMMCCCXCII       3392
#define MMMCCCXCIII      3393
#define MMMCCCXCIV       3394
#define MMMCCCXCV        3395
#define MMMCCCXCVI       3396
#define MMMCCCXCVII      3397
#define MMMCCCXCVIII     3398
#define MMMCCCXCIX       3399
#define MMMCD            3400
#define MMMCDI           3401
#define MMMCDII          3402
#define MMMCDIII         3403
#define MMMCDIV          3404
#define MMMCDV           3405
#define MMMCDVI          3406
#define MMMCDVII         3407
#define MMMCDVIII        3408
#define MMMCDIX          3409
#define MMMCDX           3410
#define MMMCDXI          3411
#define MMMCDXII         3412
#define MMMCDXIII        3413
#define MMMCDXIV         3414
#define MMMCDXV          3415
#define MMMCDXVI         3416
#define MMMCDXVII        3417
#define MMMCDXVIII       3418
#define MMMCDXIX         3419
#define MMMCDXX          3420
#define MMMCDXXI         3421
#define MMMCDXXII        3422
#define MMMCDXXIII       3423
#define MMMCDXXIV        3424
#define MMMCDXXV         3425
#define MMMCDXXVI        3426
#define MMMCDXXVII       3427
#define MMMCDXXVIII      3428
#define MMMCDXXIX        3429
#define MMMCDXXX         3430
#define MMMCDXXXI        3431
#define MMMCDXXXII       3432
#define MMMCDXXXIII      3433
#define MMMCDXXXIV       3434
#define MMMCDXXXV        3435
#define MMMCDXXXVI       3436
#define MMMCDXXXVII      3437
#define MMMCDXXXVIII     3438
#define MMMCDXXXIX       3439
#define MMMCDXL          3440
#define MMMCDXLI         3441
#define MMMCDXLII        3442
#define MMMCDXLIII       3443
#define MMMCDXLIV        3444
#define MMMCDXLV         3445
#define MMMCDXLVI        3446
#define MMMCDXLVII       3447
#define MMMCDXLVIII      3448
#define MMMCDXLIX        3449
#define MMMCDL           3450
#define MMMCDLI          3451
#define MMMCDLII         3452
#define MMMCDLIII        3453
#define MMMCDLIV         3454
#define MMMCDLV          3455
#define MMMCDLVI         3456
#define MMMCDLVII        3457
#define MMMCDLVIII       3458
#define MMMCDLIX         3459
#define MMMCDLX          3460
#define MMMCDLXI         3461
#define MMMCDLXII        3462
#define MMMCDLXIII       3463
#define MMMCDLXIV        3464
#define MMMCDLXV         3465
#define MMMCDLXVI        3466
#define MMMCDLXVII       3467
#define MMMCDLXVIII      3468
#define MMMCDLXIX        3469
#define MMMCDLXX         3470
#define MMMCDLXXI        3471
#define MMMCDLXXII       3472
#define MMMCDLXXIII      3473
#define MMMCDLXXIV       3474
#define MMMCDLXXV        3475
#define MMMCDLXXVI       3476
#define MMMCDLXXVII      3477
#define MMMCDLXXVIII     3478
#define MMMCDLXXIX       3479
#define MMMCDLXXX        3480
#define MMMCDLXXXI       3481
#define MMMCDLXXXII      3482
#define MMMCDLXXXIII     3483
#define MMMCDLXXXIV      3484
#define MMMCDLXXXV       3485
#define MMMCDLXXXVI      3486
#define MMMCDLXXXVII     3487
#define MMMCDLXXXVIII    3488
#define MMMCDLXXXIX      3489
#define MMMCDXC          3490
#define MMMCDXCI         3491
#define MMMCDXCII        3492
#define MMMCDXCIII       3493
#define MMMCDXCIV        3494
#define MMMCDXCV         3495
#define MMMCDXCVI        3496
#define MMMCDXCVII       3497
#define MMMCDXCVIII      3498
#define MMMCDXCIX        3499
#define MMMD             3500
#define MMMDI            3501
#define MMMDII           3502
#define MMMDIII          3503
#define MMMDIV           3504
#define MMMDV            3505
#define MMMDVI           3506
#define MMMDVII          3507
#define MMMDVIII         3508
#define MMMDIX           3509
#define MMMDX            3510
#define MMMDXI           3511
#define MMMDXII          3512
#define MMMDXIII         3513
#define MMMDXIV          3514
#define MMMDXV           3515
#define MMMDXVI          3516
#define MMMDXVII         3517
#define MMMDXVIII        3518
#define MMMDXIX          3519
#define MMMDXX           3520
#define MMMDXXI          3521
#define MMMDXXII         3522
#define MMMDXXIII        3523
#define MMMDXXIV         3524
#define MMMDXXV          3525
#define MMMDXXVI         3526
#define MMMDXXVII        3527
#define MMMDXXVIII       3528
#define MMMDXXIX         3529
#define MMMDXXX          3530
#define MMMDXXXI         3531
#define MMMDXXXII        3532
#define MMMDXXXIII       3533
#define MMMDXXXIV        3534
#define MMMDXXXV         3535
#define MMMDXXXVI        3536
#define MMMDXXXVII       3537
#define MMMDXXXVIII      3538
#define MMMDXXXIX        3539
#define MMMDXL           3540
#define MMMDXLI          3541
#define MMMDXLII         3542
#define MMMDXLIII        3543
#define MMMDXLIV         3544
#define MMMDXLV          3545
#define MMMDXLVI         3546
#define MMMDXLVII        3547
#define MMMDXLVIII       3548
#define MMMDXLIX         3549
#define MMMDL            3550
#define MMMDLI           3551
#define MMMDLII          3552
#define MMMDLIII         3553
#define MMMDLIV          3554
#define MMMDLV           3555
#define MMMDLVI          3556
#define MMMDLVII         3557
#define MMMDLVIII        3558
#define MMMDLIX          3559
#define MMMDLX           3560
#define MMMDLXI          3561
#define MMMDLXII         3562
#define MMMDLXIII        3563
#define MMMDLXIV         3564
#define MMMDLXV          3565
#define MMMDLXVI         3566
#define MMMDLXVII        3567
#define MMMDLXVIII       3568
#define MMMDLXIX         3569
#define MMMDLXX          3570
#define MMMDLXXI         3571
#define MMMDLXXII        3572
#define MMMDLXXIII       3573
#define MMMDLXXIV        3574
#define MMMDLXXV         3575
#define MMMDLXXVI        3576
#define MMMDLXXVII       3577
#define MMMDLXXVIII      3578
#define MMMDLXXIX        3579
#define MMMDLXXX         3580
#define MMMDLXXXI        3581
#define MMMDLXXXII       3582
#define MMMDLXXXIII      3583
#define MMMDLXXXIV       3584
#define MMMDLXXXV        3585
#define MMMDLXXXVI       3586
#define MMMDLXXXVII      3587
#define MMMDLXXXVIII     3588
#define MMMDLXXXIX       3589
#define MMMDXC           3590
#define MMMDXCI          3591
#define MMMDXCII         3592
#define MMMDXCIII        3593
#define MMMDXCIV         3594
#define MMMDXCV          3595
#define MMMDXCVI         3596
#define MMMDXCVII        3597
#define MMMDXCVIII       3598
#define MMMDXCIX         3599
#define MMMDC            3600
#define MMMDCI           3601
#define MMMDCII          3602
#define MMMDCIII         3603
#define MMMDCIV          3604
#define MMMDCV           3605
#define MMMDCVI          3606
#define MMMDCVII         3607
#define MMMDCVIII        3608
#define MMMDCIX          3609
#define MMMDCX           3610
#define MMMDCXI          3611
#define MMMDCXII         3612
#define MMMDCXIII        3613
#define MMMDCXIV         3614
#define MMMDCXV          3615
#define MMMDCXVI         3616
#define MMMDCXVII        3617
#define MMMDCXVIII       3618
#define MMMDCXIX         3619
#define MMMDCXX          3620
#define MMMDCXXI         3621
#define MMMDCXXII        3622
#define MMMDCXXIII       3623
#define MMMDCXXIV        3624
#define MMMDCXXV         3625
#define MMMDCXXVI        3626
#define MMMDCXXVII       3627
#define MMMDCXXVIII      3628
#define MMMDCXXIX        3629
#define MMMDCXXX         3630
#define MMMDCXXXI        3631
#define MMMDCXXXII       3632
#define MMMDCXXXIII      3633
#define MMMDCXXXIV       3634
#define MMMDCXXXV        3635
#define MMMDCXXXVI       3636
#define MMMDCXXXVII      3637
#define MMMDCXXXVIII     3638
#define MMMDCXXXIX       3639
#define MMMDCXL          3640
#define MMMDCXLI         3641
#define MMMDCXLII        3642
#define MMMDCXLIII       3643
#define MMMDCXLIV        3644
#define MMMDCXLV         3645
#define MMMDCXLVI        3646
#define MMMDCXLVII       3647
#define MMMDCXLVIII      3648
#define MMMDCXLIX        3649
#define MMMDCL           3650
#define MMMDCLI          3651
#define MMMDCLII         3652
#define MMMDCLIII        3653
#define MMMDCLIV         3654
#define MMMDCLV          3655
#define MMMDCLVI         3656
#define MMMDCLVII        3657
#define MMMDCLVIII       3658
#define MMMDCLIX         3659
#define MMMDCLX          3660
#define MMMDCLXI         3661
#define MMMDCLXII        3662
#define MMMDCLXIII       3663
#define MMMDCLXIV        3664
#define MMMDCLXV         3665
#define MMMDCLXVI        3666
#define MMMDCLXVII       3667
#define MMMDCLXVIII      3668
#define MMMDCLXIX        3669
#define MMMDCLXX         3670
#define MMMDCLXXI        3671
#define MMMDCLXXII       3672
#define MMMDCLXXIII      3673
#define MMMDCLXXIV       3674
#define MMMDCLXXV        3675
#define MMMDCLXXVI       3676
#define MMMDCLXXVII      3677
#define MMMDCLXXVIII     3678
#define MMMDCLXXIX       3679
#define MMMDCLXXX        3680
#define MMMDCLXXXI       3681
#define MMMDCLXXXII      3682
#define MMMDCLXXXIII     3683
#define MMMDCLXXXIV      3684
#define MMMDCLXXXV       3685
#define MMMDCLXXXVI      3686
#define MMMDCLXXXVII     3687
#define MMMDCLXXXVIII    3688
#define MMMDCLXXXIX      3689
#define MMMDCXC          3690
#define MMMDCXCI         3691
#define MMMDCXCII        3692
#define MMMDCXCIII       3693
#define MMMDCXCIV        3694
#define MMMDCXCV         3695
#define MMMDCXCVI        3696
#define MMMDCXCVII       3697
#define MMMDCXCVIII      3698
#define MMMDCXCIX        3699
#define MMMDCC           3700
#define MMMDCCI          3701
#define MMMDCCII         3702
#define MMMDCCIII        3703
#define MMMDCCIV         3704
#define MMMDCCV          3705
#define MMMDCCVI         3706
#define MMMDCCVII        3707
#define MMMDCCVIII       3708
#define MMMDCCIX         3709
#define MMMDCCX          3710
#define MMMDCCXI         3711
#define MMMDCCXII        3712
#define MMMDCCXIII       3713
#define MMMDCCXIV        3714
#define MMMDCCXV         3715
#define MMMDCCXVI        3716
#define MMMDCCXVII       3717
#define MMMDCCXVIII      3718
#define MMMDCCXIX        3719
#define MMMDCCXX         3720
#define MMMDCCXXI        3721
#define MMMDCCXXII       3722
#define MMMDCCXXIII      3723
#define MMMDCCXXIV       3724
#define MMMDCCXXV        3725
#define MMMDCCXXVI       3726
#define MMMDCCXXVII      3727
#define MMMDCCXXVIII     3728
#define MMMDCCXXIX       3729
#define MMMDCCXXX        3730
#define MMMDCCXXXI       3731
#define MMMDCCXXXII      3732
#define MMMDCCXXXIII     3733
#define MMMDCCXXXIV      3734
#define MMMDCCXXXV       3735
#define MMMDCCXXXVI      3736
#define MMMDCCXXXVII     3737
#define MMMDCCXXXVIII    3738
#define MMMDCCXXXIX      3739
#define MMMDCCXL         3740
#define MMMDCCXLI        3741
#define MMMDCCXLII       3742
#define MMMDCCXLIII      3743
#define MMMDCCXLIV       3744
#define MMMDCCXLV        3745
#define MMMDCCXLVI       3746
#define MMMDCCXLVII      3747
#define MMMDCCXLVIII     3748
#define MMMDCCXLIX       3749
#define MMMDCCL          3750
#define MMMDCCLI         3751
#define MMMDCCLII        3752
#define MMMDCCLIII       3753
#define MMMDCCLIV        3754
#define MMMDCCLV         3755
#define MMMDCCLVI        3756
#define MMMDCCLVII       3757
#define MMMDCCLVIII      3758
#define MMMDCCLIX        3759
#define MMMDCCLX         3760
#define MMMDCCLXI        3761
#define MMMDCCLXII       3762
#define MMMDCCLXIII      3763
#define MMMDCCLXIV       3764
#define MMMDCCLXV        3765
#define MMMDCCLXVI       3766
#define MMMDCCLXVII      3767
#define MMMDCCLXVIII     3768
#define MMMDCCLXIX       3769
#define MMMDCCLXX        3770
#define MMMDCCLXXI       3771
#define MMMDCCLXXII      3772
#define MMMDCCLXXIII     3773
#define MMMDCCLXXIV      3774
#define MMMDCCLXXV       3775
#define MMMDCCLXXVI      3776
#define MMMDCCLXXVII     3777
#define MMMDCCLXXVIII    3778
#define MMMDCCLXXIX      3779
#define MMMDCCLXXX       3780
#define MMMDCCLXXXI      3781
#define MMMDCCLXXXII     3782
#define MMMDCCLXXXIII    3783
#define MMMDCCLXXXIV     3784
#define MMMDCCLXXXV      3785
#define MMMDCCLXXXVI     3786
#define MMMDCCLXXXVII    3787
#define MMMDCCLXXXVIII   3788
#define MMMDCCLXXXIX     3789
#define MMMDCCXC         3790
#define MMMDCCXCI        3791
#define MMMDCCXCII       3792
#define MMMDCCXCIII      3793
#define MMMDCCXCIV       3794
#define MMMDCCXCV        3795
#define MMMDCCXCVI       3796
#define MMMDCCXCVII      3797
#define MMMDCCXCVIII     3798
#define MMMDCCXCIX       3799
#define MMMDCCC          3800
#define MMMDCCCI         3801
#define MMMDCCCII        3802
#define MMMDCCCIII       3803
#define MMMDCCCIV        3804
#define MMMDCCCV         3805
#define MMMDCCCVI        3806
#define MMMDCCCVII       3807
#define MMMDCCCVIII      3808
#define MMMDCCCIX        3809
#define MMMDCCCX         3810
#define MMMDCCCXI        3811
#define MMMDCCCXII       3812
#define MMMDCCCXIII      3813
#define MMMDCCCXIV       3814
#define MMMDCCCXV        3815
#define MMMDCCCXVI       3816
#define MMMDCCCXVII      3817
#define MMMDCCCXVIII     3818
#define MMMDCCCXIX       3819
#define MMMDCCCXX        3820
#define MMMDCCCXXI       3821
#define MMMDCCCXXII      3822
#define MMMDCCCXXIII     3823
#define MMMDCCCXXIV      3824
#define MMMDCCCXXV       3825
#define MMMDCCCXXVI      3826
#define MMMDCCCXXVII     3827
#define MMMDCCCXXVIII    3828
#define MMMDCCCXXIX      3829
#define MMMDCCCXXX       3830
#define MMMDCCCXXXI      3831
#define MMMDCCCXXXII     3832
#define MMMDCCCXXXIII    3833
#define MMMDCCCXXXIV     3834
#define MMMDCCCXXXV      3835
#define MMMDCCCXXXVI     3836
#define MMMDCCCXXXVII    3837
#define MMMDCCCXXXVIII   3838
#define MMMDCCCXXXIX     3839
#define MMMDCCCXL        3840
#define MMMDCCCXLI       3841
#define MMMDCCCXLII      3842
#define MMMDCCCXLIII     3843
#define MMMDCCCXLIV      3844
#define MMMDCCCXLV       3845
#define MMMDCCCXLVI      3846
#define MMMDCCCXLVII     3847
#define MMMDCCCXLVIII    3848
#define MMMDCCCXLIX      3849
#define MMMDCCCL         3850
#define MMMDCCCLI        3851
#define MMMDCCCLII       3852
#define MMMDCCCLIII      3853
#define MMMDCCCLIV       3854
#define MMMDCCCLV        3855
#define MMMDCCCLVI       3856
#define MMMDCCCLVII      3857
#define MMMDCCCLVIII     3858
#define MMMDCCCLIX       3859
#define MMMDCCCLX        3860
#define MMMDCCCLXI       3861
#define MMMDCCCLXII      3862
#define MMMDCCCLXIII     3863
#define MMMDCCCLXIV      3864
#define MMMDCCCLXV       3865
#define MMMDCCCLXVI      3866
#define MMMDCCCLXVII     3867
#define MMMDCCCLXVIII    3868
#define MMMDCCCLXIX      3869
#define MMMDCCCLXX       3870
#define MMMDCCCLXXI      3871
#define MMMDCCCLXXII     3872
#define MMMDCCCLXXIII    3873
#define MMMDCCCLXXIV     3874
#define MMMDCCCLXXV      3875
#define MMMDCCCLXXVI     3876
#define MMMDCCCLXXVII    3877
#define MMMDCCCLXXVIII   3878
#define MMMDCCCLXXIX     3879
#define MMMDCCCLXXX      3880
#define MMMDCCCLXXXI     3881
#define MMMDCCCLXXXII    3882
#define MMMDCCCLXXXIII   3883
#define MMMDCCCLXXXIV    3884
#define MMMDCCCLXXXV     3885
#define MMMDCCCLXXXVI    3886
#define MMMDCCCLXXXVII   3887
#define MMMDCCCLXXXVIII  3888
#define MMMDCCCLXXXIX    3889
#define MMMDCCCXC        3890
#define MMMDCCCXCI       3891
#define MMMDCCCXCII      3892
#define MMMDCCCXCIII     3893
#define MMMDCCCXCIV      3894
#define MMMDCCCXCV       3895
#define MMMDCCCXCVI      3896
#define MMMDCCCXCVII     3897
#define MMMDCCCXCVIII    3898
#define MMMDCCCXCIX      3899
#define MMMCM            3900
#define MMMCMI           3901
#define MMMCMII          3902
#define MMMCMIII         3903
#define MMMCMIV          3904
#define MMMCMV           3905
#define MMMCMVI          3906
#define MMMCMVII         3907
#define MMMCMVIII        3908
#define MMMCMIX          3909
#define MMMCMX           3910
#define MMMCMXI          3911
#define MMMCMXII         3912
#define MMMCMXIII        3913
#define MMMCMXIV         3914
#define MMMCMXV          3915
#define MMMCMXVI         3916
#define MMMCMXVII        3917
#define MMMCMXVIII       3918
#define MMMCMXIX         3919
#define MMMCMXX          3920
#define MMMCMXXI         3921
#define MMMCMXXII        3922
#define MMMCMXXIII       3923
#define MMMCMXXIV        3924
#define MMMCMXXV         3925
#define MMMCMXXVI        3926
#define MMMCMXXVII       3927
#define MMMCMXXVIII      3928
#define MMMCMXXIX        3929
#define MMMCMXXX         3930
#define MMMCMXXXI        3931
#define MMMCMXXXII       3932
#define MMMCMXXXIII      3933
#define MMMCMXXXIV       3934
#define MMMCMXXXV        3935
#define MMMCMXXXVI       3936
#define MMMCMXXXVII      3937
#define MMMCMXXXVIII     3938
#define MMMCMXXXIX       3939
#define MMMCMXL          3940
#define MMMCMXLI         3941
#define MMMCMXLII        3942
#define MMMCMXLIII       3943
#define MMMCMXLIV        3944
#define MMMCMXLV         3945
#define MMMCMXLVI        3946
#define MMMCMXLVII       3947
#define MMMCMXLVIII      3948
#define MMMCMXLIX        3949
#define MMMCML           3950
#define MMMCMLI          3951
#define MMMCMLII         3952
#define MMMCMLIII        3953
#define MMMCMLIV         3954
#define MMMCMLV          3955
#define MMMCMLVI         3956
#define MMMCMLVII        3957
#define MMMCMLVIII       3958
#define MMMCMLIX         3959
#define MMMCMLX          3960
#define MMMCMLXI         3961
#define MMMCMLXII        3962
#define MMMCMLXIII       3963
#define MMMCMLXIV        3964
#define MMMCMLXV         3965
#define MMMCMLXVI        3966
#define MMMCMLXVII       3967
#define MMMCMLXVIII      3968
#define MMMCMLXIX        3969
#define MMMCMLXX         3970
#define MMMCMLXXI        3971
#define MMMCMLXXII       3972
#define MMMCMLXXIII      3973
#define MMMCMLXXIV       3974
#define MMMCMLXXV        3975
#define MMMCMLXXVI       3976
#define MMMCMLXXVII      3977
#define MMMCMLXXVIII     3978
#define MMMCMLXXIX       3979
#define MMMCMLXXX        3980
#define MMMCMLXXXI       3981
#define MMMCMLXXXII      3982
#define MMMCMLXXXIII     3983
#define MMMCMLXXXIV      3984
#define MMMCMLXXXV       3985
#define MMMCMLXXXVI      3986
#define MMMCMLXXXVII     3987
#define MMMCMLXXXVIII    3988
#define MMMCMLXXXIX      3989
#define MMMCMXC          3990
#define MMMCMXCI         3991
#define MMMCMXCII        3992
#define MMMCMXCIII       3993
#define MMMCMXCIV        3994
#define MMMCMXCV         3995
#define MMMCMXCVI        3996
#define MMMCMXCVII       3997
#define MMMCMXCVIII      3998
#define MMMCMXCIX        3999
/* finis numerorum generatorum */

#define imprimere     printf
#define liberare         free
#define memoriae_allocare    malloc
#define exire                exit

#define interior         static
#define hic_manens     static
#define universalis static

#define FILUM FILE

nomen insignatus character    i8;
nomen insignatus brevis         i16;
nomen insignatus integer       i32;
nomen insignatus longus longus    i64;

nomen signatus character    s8;
nomen signatus brevis            s16;
nomen signatus integer         s32;
nomen signatus longus longus    s64;

nomen fluitans                  f32;
nomen duplex                         f64;

nomen integer                    b32;

nomen size_t                                 memoriae_index;

#endif /* LATINA_H */

/* ================= ex include/piscina.h ================= */
/* piscina.h - arena memoriae: liberatio tota semel (arena, pool) */
#ifndef PISCINA_H
#define PISCINA_H

/* PiscinaNotatio - nota pro mark/reset pattern
 * Captat statum piscinam ut postea reficere possit
 */
nomen structura OfficinaPiscinaNotatio {
            vacuum* alveus_nunc;   /* Index ad alveum currentem */
    memoriae_index  positus;       /* Offset in alveo */
} OfficinaPiscinaNotatio;

OfficinaPiscina*
officina_piscina_generare_dynamicum (
          constans character* piscinae_titulum,
              memoriae_index  mensura_alvei_initia);


/* ===============================================
 * Destructio
 * =============================================== */

vacuum
officina_piscina_destruere (
        OfficinaPiscina* piscina);


/* ===============================================
 * Allocatio - fatalis si fallit
 *
 * piscina_allocare ordinat ad PISCINA_ORDINATIO_ORDINARIA (VIII):
 * satis pro omni typo domus (indices, i64/s64, f64), sicut malloc.
 * Octeti soli (textus) arte stipari possunt per
 * piscina_allocare_ordinatum(piscina, mensura, I). Ante 2026-10-05
 * ordinatio ordinaria erat I: membra latiora non ordinata - mores
 * indefiniti in C, quos sanitas 'alignment' capit.
 * =============================================== */

#define PISCINA_ORDINATIO_ORDINARIA VIII

static vacuum*
officina_piscina_allocare (
                         OfficinaPiscina* piscina,
                  memoriae_index  mensura);

static vacuum*
officina_piscina_allocare_ordinatum (
                         OfficinaPiscina* piscina,
                  memoriae_index  mensura,
                  memoriae_index  ordinatio);


/* ===============================================
 * Ampliatio - allocationem augere sine copia (2026-10-21)
 *
 * piscina_conari_ampliare: allocationem 'datum' (mensura_vetus
 * octetorum EXACTE, ut allocata est) ad mensura_nova augere. Viae
 * duae:
 *   I.  allocatio ULTIMA alvei currentis et spatium suppetit: in
 *       loco augetur - redde idem 'datum'.
 *   II. allocatio SOLA alvei currentis (ab initio alvei usque ad
 *       finem usus), piscina dynamica: alveus ipse per realloc
 *       augetur - redde monstratorem fortasse MOTUM, contentis
 *       servatis.
 * Aliter NIHIL, allocatione intacta: vocans novam allocat et copiat,
 * ut antea. Numerus allocationum non crescit (allocatio eadem est).
 *
 * CUR: aedificator chordae duplicando crescit, et arena buffera
 * vetera numquam reddit - scriptura STML magna III.VI x textum
 * consumebat (materia/fontes/materia_arbor.worklog.md 2026-10-21).
 *
 * CAUTIO viae II: monstratores in 'datum' veterem post motum
 * PENDENT - memoria liberata est, non in arena servata. Solus
 * possessor allocationis eos tenere debet (aedificator: spectatio
 * valet solum usque ad mutationem proximam). Sub -DPISCINA_VENENUM=1
 * via II SEMPER movet et buffer vetus veneno implet ante
 * liberationem.
 * =============================================== */

static vacuum*
officina_piscina_conari_ampliare (
                         OfficinaPiscina* piscina,
                          vacuum* datum,
                  memoriae_index  mensura_vetus,
                  memoriae_index  mensura_nova);

#endif

/* ================= ex include/chorda.h ================= */
/* chorda.h - chorda: mensura + datum, SINE NUL (string slice) */
#ifndef CHORDA_H
#define CHORDA_H


/* ==================================================
 * Constructores
 * ================================================== */

static OfficinaChorda
officina_chorda_ex_literis (
                  constans character* litterae,
                             OfficinaPiscina* piscina);

static OfficinaChorda
officina_chorda_transcribere (
         OfficinaChorda  s,
        OfficinaPiscina* piscina);


/* ==================================================
 * Divisio
 * ================================================= */

nomen structura {
    OfficinaChorda* elementa;
       i32  numerus;
} OfficinaChordaFissioFructus;

static b32
officina_chorda_aequalis_literis (
                    OfficinaChorda  s,
        constans character* cstr);

static s32
officina_chorda_comparare (
        OfficinaChorda a,
        OfficinaChorda b);

#endif /* CHORDA_H */

/* ================= ex include/chorda_aedificator.h ================= */
/* chorda_aedificator.h - chordas accumulare (string builder) */
#ifndef CHORDA_AEDIFICATOR_H
#define CHORDA_AEDIFICATOR_H


/* ==================================================
 * ChordaAedificator - Accumulatio efficax chordarum
 *
 * Ad chordas aedificandas quando magnitudo finalis ignota.
 * Destinatus ad generationem texti structurati:
 * - INI/JSON/XML aedificatores (casus primarii)
 * - Formatatio diariorum
 * - Generatio texti ex structuris datorum
 *
 * EXEMPLUM:
 *   				   Piscina* p = piscina_generare_dynamicum("probatio", 4096);
 *   ChordaAedificator* a = chorda_aedificator_creare(p, 256);
 *
 *   chorda_aedificator_appendere_literis(a, "nomen");
 *   chorda_aedificator_appendere_character(a, ':');
 *   chorda_aedificator_appendere_integer(a, 42);
 *   chorda_aedificator_appendere_lineam_novam(a);
 *
 *   chorda fructus = chorda_aedificator_finire(a);
 *   piscina_destruere(p);
 *
 * PROPRIETATES:
 * - Crescentia automatica capacitatis (duplicatur quando plenus)
 * - Indentationis observatio (pro impressione pulchra)
 * - Effugium specificum formati (JSON effugium inclusum)
 * - Reutilizabilis per reset()
 * - Omnes allocationes ex Piscina data
 *
 * ================================================== */

nomen structura OfficinaChordaAedificator OfficinaChordaAedificator;


/* ==================================================
 * Creatio / Destructio
 * ================================================== */

static OfficinaChordaAedificator*
officina_chorda_aedificator_creare (
           OfficinaPiscina* piscina,
    memoriae_index  capacitas_initialis);


/* ==================================================
 * Appendere - Singularis Character
 * ================================================== */

static b32
officina_chorda_aedificator_appendere_character (
    OfficinaChordaAedificator* aedificator,
            character  c);


/* ==================================================
 * Appendere - Chordae (Chordae et C-chordae)
 * ================================================== */

static b32
officina_chorda_aedificator_appendere_literis (
     OfficinaChordaAedificator* aedificator,
    constans character* cstr);

static b32
officina_chorda_aedificator_appendere_chorda (
    OfficinaChordaAedificator* aedificator,
               OfficinaChorda  s);


/* ==================================================
 * Appendere - Numeri (Integri)
 * ================================================== */

static b32
officina_chorda_aedificator_appendere_s32 (
    OfficinaChordaAedificator* aedificator,
                  s32  n);

static b32
officina_chorda_aedificator_appendere_i32 (
    OfficinaChordaAedificator* aedificator,
                  i32  n);

/* appendere_repetita: appende characterem n vicibus
 * Utile ad padding vel indentationem */
static b32
officina_chorda_aedificator_appendere_repetita (
    OfficinaChordaAedificator* aedificator,
            character  c,
                  i32  numerus);

/* finire: converte aedificatorem ad chordam
 * Transfert dominium chordae accumulatae ad vocantem.
 * Aedificator destruitur post finire.
 * Vocans debet finaliter deallocare per piscinam. */
static OfficinaChorda
officina_chorda_aedificator_finire (
    OfficinaChordaAedificator* aedificator);


/* ==================================================
 * Constantae Configurationis
 * ================================================== */

/* CHORDA_AEDIFICATOR_INDENTATIO_SPATIA
 * Numerus spatiorum per gradum indentationis (typice 2 vel 4) */
#define CHORDA_AEDIFICATOR_INDENTATIO_SPATIA II


#endif /* CHORDA_AEDIFICATOR_H */

/* ================= ex include/friatio.h ================= */
/* friatio.h - functiones friationis (hash functions) */
#ifndef FRIATIO_H
#define FRIATIO_H


/* ==================================================
 * Friatio - Functiones Friationis (Hash Functions)
 *
 * "Friare" = to crumble, break into pieces
 * "Friatio" = the act of crumbling
 *
 * Continet:
 * - Functiones non-cryptographicae (pro tabulis dispersis)
 * - Functiones cryptographicae (pro UUIDs, checksums, etc.)
 * ================================================== */


/* ==================================================
 * Functiones Non-Cryptographicae (32-bit)
 *
 * Pro tabulis dispersis et distributione rapida.
 * NON securae pro cryptographia!
 * ================================================== */

/* FNV-1a (Fowler-Noll-Vo)
 * Rapida, bona distributio, simplex
 * Offset basis: 2166136261
 * Prime: 16777619
 */
static i32
officina_friatio_fnv1a (
    OfficinaChorda clavis);


/* ==================================================
 * SHA-1 (Secure Hash Algorithm 1)
 *
 * Cryptographica (sed OBSOLETA pro securitate!)
 * Producit 160 bits (20 bytes) digest
 * Usus: UUIDv5, checksums legacy, non pro securitate nova
 * ================================================== */

#define SHA1_DIGEST_MENSURA   XX    /* 20 bytes */
#define SHA1_BLOCK_MENSURA    LXIV  /* 64 bytes */


/* ==================================================
 * SHA-256 (Secure Hash Algorithm 256)
 *
 * Cryptographica moderna et secura
 * Producit 256 bits (32 bytes) digest
 * Usus: Securitas, integritas, signaturas digitales
 * ================================================== */

#define SHA256_DIGEST_MENSURA   XXXII  /* 32 bytes */
#define SHA256_BLOCK_MENSURA    LXIV   /* 64 bytes */


/* ==================================================
 * MD5 (RFC 1321)
 *
 * NON secura (collisiones notae) - numquam pro securitate!
 * Producit 128 bits (16 bytes) digest
 * Usus: Content-MD5 S3 (DeleteObjects), ETag partis unius
 *       (horreum-spec II.5)
 * ================================================== */

#define MD5_DIGEST_MENSURA   XVI   /* 16 bytes */

#endif /* FRIATIO_H */

/* ================= ex include/tabula_dispersa.h ================= */
/* tabula_dispersa.h - tabula friationis (hash table, map) */
#ifndef TABULA_DISPERSA_H
#define TABULA_DISPERSA_H


/* ===================================================
 * Tabula Dispersa - Tabula Friationis per Addressing Apertum
 * "Tabula: series plana, per friationes indexata"
 * ================================================== */

/* Status cuiusque sloti in tabula
 * "Status sloti" */
nomen enumeratio {
    SLOT_VACUUM    = 0, /* Slotus vacuus */
    SLOT_OCCUPATUM = 1, /* Clavis-valor par continens */
    SLOT_DELETUM   = 2  /* Deletum (tumulus) */
} SlotusStatus;


/* Genus functionis friationis
 * Clavis chordae capit, friationes i32 reddit */
nomen i32 (*TabulaFriatio)(OfficinaChorda clavis);


/* Genus functionis comparationis
 * 0 reddit si aequalis, <0 si a<b, >0 si a>b */
nomen s32 (*TabulaComparatio)(OfficinaChorda a, OfficinaChorda b);

nomen structura {
    SlotusStatus  status;
          OfficinaChorda  clavis;
          vacuum* valor;
             i32  hash_cachatum;
} Slotus;

/* Ipsa tabula friationis */
nomen structura {
              Slotus* sloti;
                 i32  capacitas;
                 i32  capacitas_mask;
                 i32  numerus;
                 i32  numerus_deletorum;
             OfficinaPiscina* piscina;
       TabulaFriatio  friatio;
    TabulaComparatio  comparatio;
                 f32  factor_maximus;
                 f32  factor_deletorum_maximus;
                 i32  collisiones_totales;
                 i32  distantia_maxima;
} OfficinaTabulaDispersa;

/* Iterator ad omnes introitus ambulandos */
nomen structura {
    OfficinaTabulaDispersa* tabula;
               i32  positus_currens;
} TabulaIterator;


/* ==================================================
 * Creatio
 * ================================================== */

static OfficinaTabulaDispersa*
officina_tabula_dispersa_creare (
             OfficinaPiscina* piscina,
                 i32  capacitas_initialis,
       TabulaFriatio  friatio,
    TabulaComparatio  comparatio);

/* Commoditas: crea cum comparatione chordae (signum) */
static OfficinaTabulaDispersa*
officina_tabula_dispersa_creare_chorda (
    OfficinaPiscina* piscina,
        i32  capacitas_initialis);


/* ==================================================
 * Insertio / Quaestio / Deletio
 * ================================================== */

/* Clavis-valor par inserere
 * VERUM reddit in successu, FALSUM in allocationis fractura
 * Valor existens renovat si clavis iam existit */

static b32
officina_tabula_dispersa_inserere (
    OfficinaTabulaDispersa* tabula,
            OfficinaChorda  clavis,
            vacuum* valor);


/* Clavis per quaestio
 * VERUM reddit et *valor_exitus statuit si inventum
 * FALSUM reddit si non inventum */
static b32
officina_tabula_dispersa_invenire (
    OfficinaTabulaDispersa*  tabula,
            OfficinaChorda   clavis,
            vacuum** valor_out);


/* =================================================
 * Statisticae / Diagnostica
 * ================================================== */

static f32
officina_tabula_dispersa_factor_oneris (
    OfficinaTabulaDispersa* tabula);

static f32
officina_tabula_dispersa_factor_deletorum (
    OfficinaTabulaDispersa* tabula);


/* =================================================
 * Functiones Friationis (in bibliotheca separata ideale)
 * ================================================== */

static i32
officina_tabula_friare_fnv1a (
    OfficinaChorda clavis);

#endif /* TABULA_DISPERSA_H */

/* ================= ex include/xar.h ================= */
/* xar.h - tabula crescens segmentata (growable array, vector)
 * "Codex Tabulae Exponentialis" - segmenta NON contigua: numquam
 * xar_obtinere(x, 0) ut tabulam planam lege
 *
 * Tabula crescens sine reallocatio
 *
 * PHILOSOPHIA:
 * - Segmenta duplicant magnitudinem: primi, primi, 2×primi, 4×primi, 8×primi...
 * - Duo prima segmenta eiusdem magnitudinis (optimizatio pro parvis tabulis)
 * - Elementa numquam movent (indices stabiles permanent)
 * - Omnia ex piscina allocata (destructio simplex)
 * - Algorithmus O(1) pro locatio indicis
 *
 * USUS:
 *   Xar* xar = xar_creare(piscina, sizeof(MeusTypus));
 *   MeusTypus* elem = xar_addere(xar);
 *   MeusTypus* get = xar_obtinere(xar, index);
 */

#ifndef XAR_H
#define XAR_H

/* Constantae (RP pars II, 2026-09-02: tabula segmentorum per xar
 * ALLOCATA, non in capite inscripta - caput DLXXVI -> XLVIII octeti;
 * primum IV, non XVI: ex XI M Xar triviorum in lib/stml.c X M unum
 * elementum tenebant, CXXVIII octeti pro VIII). Segmentum k primum x
 * 2^(k-1) tenet: tabula ordinaria XXIV segmenta = cum primo IV XXXIII M
 * elementa (primum x 2^XXIII); ultra fines REFUSIO
 * nominata (stderr, xar_addere NIHIL), numquam truncatio tacita -
 * xar_creare_magnum tabulam LXIV dat. */
#define XAR_SEGMENTA_ORDINARIA      XXIV    /* tabula ordinaria */
#define XAR_MAXIMUS_SEGMENTORUM     LXIV    /* tabula magna (xar_creare_magnum) */
#define XAR_PRIMUS_SEGMENTUM        IV      /* elementa in primo segmento */

/* TABULA CRESCENS (2026-10-21): segmenta duo prima in capite INSCRIPTA;
 * tabula plena (segmenta_maxima) ex piscina solum cum segmentum
 * tertium petitur. Proiectio STML plagulae toml LXX K: XCVI M Xar,
 * LIII M vacua, capita (CCXL octeti) LXV% arenae - nunc LXIV octeti. */
#define XAR_SEGMENTA_INLINEA        II

/* Vexilla */
#define XAR_VEXILLUM_ORDINARIUS     ZEPHYRUM    /* Ordinarius: memoria ad zephyrum */
#define XAR_VEXILLUM_SINE_ZEPHYRUM  I           /* Non zephyrum facere memoriam in allocatio */

/* XarIterator - Iterator pro ambulatione omnium elementorum
 */
nomen structura OfficinaXarIterator {
    constans structura OfficinaXar* xar;     /* Tabula iterata */
                              i32  index_currens;         /* Index currens */
                              i32  index_segmenti;        /* Segmentum currens */
                              i32  offset_in_segmento;    /* Offset in segmento */
                           vacuum* basis_segmenti;        /* Basis segmenti currentis */
                              i32  finis_segmenti;        /* Finis segmenti currentis */
} OfficinaXarIterator;

/* XarComparator - Index functionis pro comparationibus
 * Redde: -1 si a < b, 0 si a == b, +1 si a > b
 */
nomen s32 (*OfficinaXarComparator)(constans vacuum* a, constans vacuum* b);


/* ========================================================================
 * FUNCTIONES PRINCIPALES
 * ======================================================================== */

/* Xar Creare - Creare novum xar
 * "Genesis tabulae exponentialis"
 */
static OfficinaXar*
officina_xar_creare (
             OfficinaPiscina* piscina,
                 i32  magnitudo_elementi);

/* Xar Creare Cum Vexillis
 * "Creare cum omnibus optionibus"
 */
static OfficinaXar*
officina_xar_creare_cum_vexillis (
        OfficinaPiscina* piscina,
            i32  magnitudo_elementi,
            i32  magnitudo_primi,
            i32  vexilla);


/* ========================================================================
 * LOCATIO ET ACCESSUS
 * ======================================================================== */

/* Xar Obtinere - Obtinere elementum ad indicem
 * "Obtinere elementum ad indicem"
 *
 * Redde: Index ad elementum, vel NIHIL si invalidus
 */
vacuum*
officina_xar_obtinere (
        constans OfficinaXar* xar,
                 i32  index);

/* Xar Obtinere Signatum - Obtinere cum indice signato
 * "Pro iterationibus cum decrementis"
 *
 * Redde: Index ad elementum, vel NIHIL si invalidus vel negativus
 */
vacuum*
officina_xar_obtinere_s (
        constans OfficinaXar* xar,
                 s32  index);


/* ========================================================================
 * ADDITIO
 * ======================================================================== */

/* Xar Addere - Addere elementum ad finem
 * "Addere elementum ad finem"
 *
 * Redde: Index ad elementum novum, vel NIHIL si allocatio fracta
 */
static vacuum*
officina_xar_addere (
        OfficinaXar* xar);


/* ========================================================================
 * UTILITAS
 * ======================================================================== */

/* Xar Numerus - Obtinere numerum elementorum
 * "Obtinere numerum elementorum"
 */
i32
officina_xar_numerus (
        constans OfficinaXar* xar);

/* Xar Truncare - Truncare ad magnitudinem minorem
 * "Truncare ad magnitudinem minorem"
 */
static vacuum
officina_xar_truncare (
        OfficinaXar* xar,
        i32  numerus_novus);

/* Xar Copiare Ad Tabulam - Copiare elementa ad tabulam
 * "Copiare elementa ad tabulam"
 *
 * Redde: Numerus elementorum copiatorum
 */
static i32
officina_xar_copiare_ad_tabulam (
        constans OfficinaXar* xar,
              vacuum* destinatio,
                 i32  initium,
                 i32  numerus);


/* ========================================================================
 * REMOTIO
 * ======================================================================== */

/* Xar Removere Ultimum - Removere elementum ultimum
 * "Removere ultimum - O(1)"
 *
 * Redde: VERUM si successus, FALSUM si xar vacuum
 */
static b32
officina_xar_removere_ultimum (
        OfficinaXar* xar);

/* Xar Removere Cum Ultimo - Swap-remove O(1)
 * "Removere elementum ad indicem mutando cum ultimo"
 *
 * Nota: Non servat ordinem! Utile si ordo non refert.
 * Redde: VERUM si successus, FALSUM si index invalidus
 */
static b32
officina_xar_removere_cum_ultimo (
        OfficinaXar* xar,
        i32  index);

#endif /* XAR_H */

/* ================= ex include/postulata_posix.h ================= */
/* postulata_posix.h - postulata platformae pro superficie POSIX
 *
 * SUTURA praeprocessoris pura: interfacies portabilis, mores
 * per-platformam. glibc sub -std=c89 declarationes POSIX CELAT nisi
 * macro probationis proprietatum ante caput systematis primum
 * definitur; Darwin et musl ordinarie permissivi sunt. Sine hoc
 * capite plagula quaeque POSIX-utens in Linux glibc cadit
 * (tcp_posix.c: XX errores ex radicibus IV celatis - mensuratum).
 *
 * CUR _DEFAULT_SOURCE: sonda Docker 2026-08-03 (glibc 2.35 gcc 11.4;
 * musl 1.2.5 gcc 13.2; VI plagulae x V variantes - acta in actis
 * tabularii 01KYTGNA36) mensuravit: _DEFAULT_SOURCE omnia
 * macro-sanabilia in AMBABUS libc sanat et in Darwin nihil agit.
 * Variantes strictae PEIORES sunt, non aequales: _XOPEN_SOURCE 700
 * et _POSIX_C_SOURCE usleep RE-CELANT (XPG7 sustulit). Decretum
 * 01KZ3RYZWK: caput unum, non definitiones per plagulam.
 *
 * LEX (codex examinis 85 custodit): hoc caput inclusio PRIMA
 * plagulae POSIX-utentis sit - ante caput proprium, ante latina.h.
 * features.h glibc copiam SEMEL figit, primo tactu capitis systematis
 * cuiuslibet; latina.h stddef.h trahit, ergo "prima" ad litteram.
 *
 * Nomen _DEFAULT_SOURCE classis reservatae est (C89 7.1.3) -
 * REFERIMUS interruptorem glibc documentatum, non coinamus (eadem
 * licentia qua externa systematis referuntur).
 */

#ifndef POSTULATA_POSIX_H
#define POSTULATA_POSIX_H

#define _DEFAULT_SOURCE 1

#endif /* POSTULATA_POSIX_H */

/* ================= ex include/lectiones.h ================= */
/* lectiones.h - liber lectionum: quod processus legit, quaesivit,
 * exstare confirmavit, enumeravit, scripsit (fabrica slice 2).
 *
 * Variabilis ambitus FABRICA_LECTIONES viam plagulae nominat; absens =
 * nihil fit (nulla allocatio, nullus mos mutatus). Linea una per
 * eventum, '<littera>\t<via>\n', una vocatione write() cum O_APPEND -
 * filii paralleli lineas integras servant. Via ut data scribitur
 * (relativa manet relativa); fabrica postea sigillat.
 *
 * Hoc modulo SOLO linea libri scribitur: filum, via_existit,
 * iter_directoria et ansae directoriorum aedilis eum vocant. Ipse
 * open/write crudos adhibet - canalis est, non cliens canalis.
 */
#ifndef LECTIONES_H
#define LECTIONES_H

nomen enumeratio {
    LECTIO_LEGIT = 0,     /* 'L' plagula lecta */
    LECTIO_ABSENS,        /* 'A' quaesita, non inventa */
    LECTIO_EXSTAT,        /* 'X' exstare confirmata, non lecta */
    LECTIO_ENUMERAVIT,    /* 'D' directorium enumeratum */
    LECTIO_SCRIPSIT,      /* 'S' plagula scripta, deleta, mota */
    LECTIO_AMBITUS,       /* 'E' variabilis ambitus lecta */
    LECTIO_EXSECUTIO      /* 'P' programma exsecutum (exec): via =
                           * argv[0] ut datum, ANTE fork notatum.
                           * Liber completus est solum si programmata
                           * omnia domus sunt (lectiones ipsa notant) -
                           * alienum (sh, git, clang) scripturas suas
                           * non notat (iudicium per librum solum,
                           * consilium) */
} LectioGenus;

/* lineam unam appendere; nihil si variabilis absens aut via nimis
 * longa (linea numquam scinditur) */
static vacuum
lectiones_notare (
                 LectioGenus  genus,
          constans character* via);

/* FOPEN PER LIBRUM (fabrica plan 5 T5a) - fulcrum TRANSITORIUM pro
 * vocationibus stdio crudis quae manent (codex novus filum adhibet):
 * modus 'r'/'rb' (sine '+'): L si apertum, A si non; ceteri (w, a,
 * r+): S. Viae sub /dev/ (machinae: entropia, terminalia) NON
 * notantur - ingressus non sunt, et fabrica machinam sigillare nequit
 * (IGNOTUM: verdictum numquam reutile). */
static FILE*
lectiones_fopen (
    constans character* via,
    constans character* modus);

/* STAT PER LIBRUM: stat(2) idem; X si exstat, A si non (sub /dev/
 * nihil). Status per 'structura stat' (sys/stat.h vocantis). */
structura stat;
static integer
lectiones_stat (
    constans character* via,
       structura stat* status);

#endif /* LECTIONES_H */

/* ================= ex include/codificator_a64.h ================= */
/* codificator_a64.h - codificator instructionum A64 (AArch64).
 *
 * Instructio structa -> verbum XXXII bitorum. Nulla approximatio
 * tacita: forma, latitudo aut immediatum extra fines -> FALSUM.
 * Registrum XXXI: SP in ADD/SUB_IMM et in basi memoriae (rn),
 * aliter XZR/WZR.
 */
#ifndef CODIFICATOR_A64_H
#define CODIFICATOR_A64_H

/* formae; index stabilis (aurum.tsv eum nominat) */
nomen enumeratio {
    CODIFICATOR_A64_ADD_IMM = 0, CODIFICATOR_A64_SUB_IMM,
    CODIFICATOR_A64_SUBS_IMM,       /* cmp */
    CODIFICATOR_A64_ADD_REG, CODIFICATOR_A64_SUB_REG,
    CODIFICATOR_A64_ADDS_REG, CODIFICATOR_A64_SUBS_REG,
    CODIFICATOR_A64_AND_REG, CODIFICATOR_A64_ORR_REG,
    CODIFICATOR_A64_EOR_REG, CODIFICATOR_A64_ORN_REG,
    CODIFICATOR_A64_AND_IMM, CODIFICATOR_A64_ORR_IMM,
    CODIFICATOR_A64_EOR_IMM,        /* bitmask */
    CODIFICATOR_A64_LSLV, CODIFICATOR_A64_LSRV,
    CODIFICATOR_A64_ASRV,
    CODIFICATOR_A64_UBFM, CODIFICATOR_A64_SBFM,
                                    /* lsl/lsr/asr imm, sxt/uxt */
    CODIFICATOR_A64_MADD, CODIFICATOR_A64_MSUB,
    CODIFICATOR_A64_SDIV, CODIFICATOR_A64_UDIV,
    CODIFICATOR_A64_MOVZ, CODIFICATOR_A64_MOVK,
    CODIFICATOR_A64_MOVN,
    CODIFICATOR_A64_CSINC,          /* cset */
    CODIFICATOR_A64_CSEL,
    CODIFICATOR_A64_LDR_IMM, CODIFICATOR_A64_STR_IMM,
    CODIFICATOR_A64_LDRS_IMM,       /* ldrsb/ldrsh/ldrsw, ad X */
    CODIFICATOR_A64_LDR_REG, CODIFICATOR_A64_STR_REG,
    CODIFICATOR_A64_LDP, CODIFICATOR_A64_STP,
    CODIFICATOR_A64_LDR_FP_IMM, CODIFICATOR_A64_STR_FP_IMM,
    CODIFICATOR_A64_LDP_FP, CODIFICATOR_A64_STP_FP,
                                    /* s/d; d8-d15 servandi */
    CODIFICATOR_A64_ADR, CODIFICATOR_A64_ADRP,
    CODIFICATOR_A64_B, CODIFICATOR_A64_BL,
    CODIFICATOR_A64_B_COND,
    CODIFICATOR_A64_CBZ, CODIFICATOR_A64_CBNZ,
    CODIFICATOR_A64_BR, CODIFICATOR_A64_BLR,
    CODIFICATOR_A64_RET,
    CODIFICATOR_A64_FADD, CODIFICATOR_A64_FSUB,
    CODIFICATOR_A64_FMUL, CODIFICATOR_A64_FDIV,
    CODIFICATOR_A64_FNEG,
    CODIFICATOR_A64_FCMP, CODIFICATOR_A64_FCMP_ZERO,
    CODIFICATOR_A64_FMOV_REG, CODIFICATOR_A64_FMOV_IMM,
    CODIFICATOR_A64_FMOV_GEN,       /* x<->d, w<->s */
    CODIFICATOR_A64_FCVT,           /* s<->d */
    CODIFICATOR_A64_SCVTF, CODIFICATOR_A64_UCVTF,
    CODIFICATOR_A64_FCVTZS, CODIFICATOR_A64_FCVTZU,
    CODIFICATOR_A64_BRK,
    CODIFICATOR_A64_NUMERUS
} CodificatorA64Forma;

/* condiciones; valores = codices A64 */
nomen enumeratio {
    CODIFICATOR_A64_EQ = 0, CODIFICATOR_A64_NE,
    CODIFICATOR_A64_HS, CODIFICATOR_A64_LO,
    CODIFICATOR_A64_MI, CODIFICATOR_A64_PL,
    CODIFICATOR_A64_VS, CODIFICATOR_A64_VC,
    CODIFICATOR_A64_HI, CODIFICATOR_A64_LS,
    CODIFICATOR_A64_GE, CODIFICATOR_A64_LT,
    CODIFICATOR_A64_GT, CODIFICATOR_A64_LE,
    CODIFICATOR_A64_AL
} CodificatorA64Conditio;

/* modi LDP/STP (in campo translatio) */
nomen enumeratio {
    CODIFICATOR_A64_OFFSET = 0,     /* [rn, #imm] */
    CODIFICATOR_A64_ANTE,           /* [rn, #imm]! */
    CODIFICATOR_A64_POST            /* [rn], #imm */
} CodificatorA64Modus;

/* Campi per formam (praeter communia):
 *   UBFM/SBFM        immediatum = immr, translatio = imms
 *   *_IMM logicae    immediatum = exemplar bitorum crudum
 *   MOVZ/MOVK/MOVN   translatio = LSL (0, 16, 32, 48)
 *   FMOV_IMM         immediatum = imm8 (vide fmov_immediatum)
 *   FMOV_GEN         translatio 0: generale -> FP; I: FP -> generale
 *   FCVT             latitudo = destinationis
 *   SCVTF .. FCVTZU  latitudo = registri generalis, translatio =
 *                    registri FP (XXXII/LXIV)
 *   LDP/STP (+FP)    rd = Rt, rm = Rt2, rn = basis
 *   saltus, ADR      immediatum = distantia in octetis ab
 *                    instructione ipsa (ADRP: paginae * 4096)
 */
nomen structura {
    s32 forma;
    s32 latitudo;      /* XXXII/LXIV (W/X; S/D); in memoria:
                        * octeti (I/II/IV/VIII; FP IV/VIII) */
    s32 rd, rn, rm, ra;
    s64 immediatum;    /* imm/offset/saltus in octetis */
    s32 translatio;    /* quantitas LSL; LDP/STP: modus */
    s32 conditio;      /* CodificatorA64Conditio */
} CodificatorA64Instructio;

/* verbum unius instructionis; FALSUM si extra fines */
static b32
codificator_a64_codificare (
    constans CodificatorA64Instructio* instructio,
                                  i32* verbum_out);

/* algorithmi publici */

/* valor: exemplar bitorum crudum; FALSUM si non repraesentabile
 * (0 et ~0 numquam) */
static b32
codificator_a64_bitmask (
    i64  valor,
    s32  latitudo,
    i32* n_immr_imms_out);

/* FALSUM nisi valor imm8 exacte (+-(16..31)/16 * 2^(-3..4)) */
static b32
codificator_a64_fmov_immediatum (
    f64  valor,
    i32* imm8_out);

/* emissor cum notis saltuum */
nomen structura CodificatorA64 CodificatorA64;

static CodificatorA64*
codificator_a64_creare (
    OfficinaPiscina* piscina);

static b32
codificator_a64_emittere (
                       CodificatorA64* c,
    constans CodificatorA64Instructio* instructio);

static s32
codificator_a64_notam_creare (
    CodificatorA64* c);

static vacuum
codificator_a64_notam_ponere (
    CodificatorA64* c,
               s32  nota);

/* B, BL, B_COND, CBZ, CBNZ, ADR ad notam */
static b32
codificator_a64_saltum_emittere (
                       CodificatorA64* c,
    constans CodificatorA64Instructio* instructio,
                                  s32  nota);

/* notas resolvit; FALSUM + causa si nota non posita aut saltus
 * extra fines */
static b32
codificator_a64_finire (
    CodificatorA64* c,
            OfficinaChorda* causa_out);

static i32
codificator_a64_numerus (
    constans CodificatorA64* c);

static constans i32*
codificator_a64_verba (
    constans CodificatorA64* c);

#endif /* CODIFICATOR_A64_H */

/* ================= ex include/memoria_exsecutabilis.h ================= */
/* memoria_exsecutabilis.h - memoria in qua codex nativus scribitur
 * et exsequitur (W^X)
 *
 * Reservatio una ad inscriptionem optatam (MAP_JIT); scriptura per
 * filum aperitur, sigillatio scripturam claudit ET icache invalidat
 * uno vocamine (invalidatio oblivioni dari non potest). Inscriptio
 * optata non data -> refusio, numquam sedes tacite mota (officina:
 * codex inter se per 'bl' vocat, inscriptiones deterministicae).
 *
 * Implementatio: lib/memoria_exsecutabilis_macos.c - SOLA plagula
 * cum MAP_JIT, pthread_jit_write_protect_np, sys_icache_invalidate.
 * Stratum independentiae: caput sine systemate.
 */

#ifndef MEMORIA_EXSECUTABILIS_H
#define MEMORIA_EXSECUTABILIS_H

nomen structura MemoriaExsecutabilis MemoriaExsecutabilis;

/* Reservatio una ad inscriptio_optata (ZEPHYRUM = quaevis). NIHIL +
 * causa si systema aliam sedem dat (regio liberatur), si mmap
 * deficit, aut si mensura non multiplex paginae (XVI KiB). */
static MemoriaExsecutabilis*
memoria_exsecutabilis_reservare (
           OfficinaPiscina* piscina,
    memoriae_index  inscriptio_optata,
    memoriae_index  mensura_octetorum,
            OfficinaChorda* causa_out);

static vacuum*
memoria_exsecutabilis_basis (
    constans MemoriaExsecutabilis* m);

static memoriae_index
memoria_exsecutabilis_mensura (
    constans MemoriaExsecutabilis* m);

/* scriptura permissa - filo vocanti solum (status per filum). Filius
 * post fork statum parentis hereditat (apertum manet apertum,
 * sigillatum sigillatum). */
static vacuum
memoria_exsecutabilis_aperire (
    MemoriaExsecutabilis* m);

/* scriptura clausa + icache invalidata pro [offset, offset+mensura).
 * FALSUM si intervallum extra regionem (scriptura tamen clauditur,
 * nihil invalidatur). */
static b32
memoria_exsecutabilis_sigillare (
    MemoriaExsecutabilis* m,
          memoriae_index  offset,
          memoriae_index  mensura);

/* regio redditur systemati; m post hoc invalidus */
static vacuum
memoria_exsecutabilis_liberare (
    MemoriaExsecutabilis* m);

#endif /* MEMORIA_EXSECUTABILIS_H */

/* ================= ex officina/fontes/officina_medulla.h ================= */
/* officina_medulla.h - Medulla: IR registrorum linearis (M1a B)
 *
 * Vocabularium SIGNATUM: officina/vocabularium-medullae.md (DECISUS
 * 2026-07-09) - nomina operationum, suffixa typorum (.s/.i/.f =
 * conventio domus), sigilla (%/$/@). Consilium: officina-m1-spec.md
 * §II; complicationes simulatio-3 C2 (operanda signata + stiva
 * operandorum pro arietate vocare), C3 (origo SEMPER in memoria -
 * pignus visionis; forma textualis eam optionalem fert), C8
 * (MedullaDatum {imago, relocationes} a die primo).
 *
 * FIGURA: modulus = TU unum (conexio ad M2); functio = blocci
 * nominati (@) + registra virtualia nominata (%) + stiva
 * operandorum; instructiones VALORE in bloccis (xar segmentatum -
 * monstratores stabiles). Registra tenent verba 64-bit; TYPI IN
 * OPERATIONIBUS, non in registris. Referentiae per INDICES (blocci,
 * registra, symbola, causae) - textus eas nominibus reddit (C).
 *
 * Disciplina terminatorum: omnis bloccus uno terminatore finitur
 * (salire/ramus/redde/sistere) - medulla_emittere eam custodit.
 * Nulla probatio typorum hic: demissio annotationes semanticae
 * oboedit; lamina exsecutionis futura iudicat (sistere = sedes
 * eius exsecutionis).
 */

#ifndef OFFICINA_MEDULLA_H
#define OFFICINA_MEDULLA_H

/* provenientia - silva.h NON requiritur (tag solum; demissio
 * plena silva.h includet) */
structura SilvaNodus;

#define MEDULLA_TYPUS_NIHIL (-1)   /* operatio sine typo (salire...);
                                    * litera nuda: officina.h idem
                                    * verbatim definit (redefinitio
                                    * identica = custodia gratuita) */

/* typus argumenti/parametri in limine vocationis (B4). Scalaris:
 * typus = MedullaTypus. Aggregatum valore (operandum = inscriptio
 * copiae vocantis, ut hodie): typus = MEDULLA_TYPUS_AGGREGATUM,
 * magnitudo_octetorum > 0, hfa_typus = F32/F64 si 1-4 membra eiusdem
 * typi fluitantis, NIHIL aliter. est_reditus: parametrum %reditus
 * (C7 conventio) - dorsum id in x8 aut x0:x1 transfert (B5).
 * Scalaria: magnitudo_octetorum 0, hfa_typus NIHIL (forma normalis
 * - limina per membra comparantur). typus NIHIL = ignotus (fabrica
 * vetus medulla_operanda_addere; textus nudum scribit, lector
 * recusat). AGGREGATUM extra tabulas typorum: ante indicem
 * probandum. */
#define MEDULLA_TYPUS_AGGREGATUM MEDULLA_TYPUS_NUMERUS


/* ==================================================
 * Fabrica (interfacies prima - Eskil)
 * ================================================== */

MedullaModulus*
medulla_modulum_creare (
    OfficinaPiscina* piscina,
     OfficinaChorda  titulus);

/* Internare per titulum: idem titulus -> idem index. Novum =
 * EXTERNUM; functionem/datum_creare genus concretum ponit. */
s32
medulla_symbolum_internare (
    MedullaModulus* modulus,
            OfficinaChorda  titulus);
constans MedullaSymbolum*
medulla_symbolum_obtinere (
    constans MedullaModulus* modulus,
                        s32  index);

s32
medulla_causam_internare (
    MedullaModulus* modulus,
            OfficinaChorda  causa);
constans OfficinaChorda*
medulla_causam_obtinere (
    constans MedullaModulus* modulus,
                        s32  index);

/* NIHIL si titulus iam definitionem concretam habet */
MedullaFunctio*
medulla_functionem_creare (
    MedullaModulus* modulus,
            OfficinaChorda  titulus,
               s32  typus_reditus,
               b32  est_variadica);

/* -> index registri novi (parametra = registra prima) */
s32
medulla_parametrum_addere (
    MedullaFunctio* functio,
            OfficinaChorda  titulus,
               s32  typus);
/* titulus mensura 0 -> "tN" automaticum */
s32
medulla_registrum_novum (
    MedullaFunctio* functio,
            OfficinaChorda  titulus);
constans OfficinaChorda*
medulla_registrum_titulus (
    constans MedullaFunctio* functio,
                        s32  index);

s32
medulla_bloccum_creare (
    MedullaFunctio* functio,
            OfficinaChorda  titulus);
MedullaBloccus*
medulla_bloccum_obtinere (
    constans MedullaFunctio* functio,
                        s32  index);

/* argumenta vocationis in stivam -> index initii (extra_index).
 * Typi ignoti (limen NIHIL) - forma ante M5; demissio et lector
 * typatam adhibent. */
s32
medulla_operanda_addere (
               MedullaFunctio* functio,
    constans MedullaOperandum* operanda,
                          s32  numerus);
/* idem cum typis (operanda_typi parallela); typi NIHIL non licet
 * si numerus > 0 */
s32
medulla_operanda_typata_addere (
                  MedullaFunctio* functio,
       constans MedullaOperandum* operanda,
    constans MedullaTypusLiminis* typi,
                             s32  numerus);

/* signatura symboli (copia profunda in piscinam moduli) -> index
 * in modulus->signaturae; -I si symbolum invalidum aut signatura
 * iam posita (prima vincit - vocans probat) */
s32
medulla_signaturam_ponere (
               MedullaModulus* modulus,
                          s32  symbolum,
    constans MedullaSignatura* signatura);

/* fabricae operandorum (valore) */
MedullaOperandum
medulla_op_nihil (vacuum);
MedullaOperandum
medulla_op_registrum (
    s32 index);
MedullaOperandum
medulla_op_immediatum (
    s64 valor);
MedullaOperandum
medulla_op_immediatum_f (
    f64 valor);
MedullaOperandum
medulla_op_symbolum (
    s32 index);
MedullaOperandum
medulla_op_bloccum (
    s32 index);
MedullaOperandum
medulla_op_causa (
    s32 index);

/* Custos disciplinae: FALSUM si bloccus invalidus/terminatus, op
 * extra fines, aut destinatio registrum ignotum. Terminator
 * bloccum claudit. Instructio VALORE copiatur. */
b32
medulla_emittere (
                MedullaFunctio* functio,
                           s32  bloccus,
    constans MedullaInstructio* instructio);

b32
medulla_op_terminator (
    s32 op);
/* omnes blocci terminati et saltem unus */
b32
medulla_functio_terminata (
    constans MedullaFunctio* functio);

/* NIHIL si titulus iam definitionem concretam habet aut
 * magnitudo_octetorum < I. Imago allocatur et zephyrum-pletur. */
MedullaDatum*
medulla_datum_creare (
    MedullaModulus* modulus,
            OfficinaChorda  titulus,
               i32  magnitudo_octetorum,
               i32  ordinatio);
b32
medulla_datum_scribere (
    MedullaDatum* datum,
             i32  offset,
     constans i8* octeti,
             i32  numerus);
/* locellus relocationis = 8 octeti intra imaginem */
b32
medulla_relocationem_addere (
    MedullaDatum* datum,
             i32  offset,
             s32  symbolum);

MedullaLineae*
medulla_lineas_creare (
    OfficinaPiscina* piscina);
b32
medulla_lineam_ponere (
    MedullaLineae* lineae,
    constans structura SilvaNodus* origo,
    OfficinaChorda via,
    i32 linea);
/* via_out/linea_out NIHIL licent (probatio existentiae) */
b32
medulla_lineam_quaerere (
    constans MedullaLineae* lineae,
    constans structura SilvaNodus* origo,
    OfficinaChorda* via_out,
    i32* linea_out);

#endif /* OFFICINA_MEDULLA_H */

/* ================= ex officina/fontes/officina_medulla_textus.h ================= */
/* officina_medulla_textus.h - Forma textualis medullae (M1a C)
 *
 * QUOD SCRIPTOR EVOMIT, CANON EST (DECISUS interview Q5-Q8 +
 * chunk-C: fluitantia %.17g decimalia; commenta a lectore
 * praetermissa). Vectis M1a: dump(parse(t)) == t byte-idem pro
 * plagulis canonicis; plagulae commentatae vectem idempotentiae
 * habent (parse -> dump -> parse -> dump idem).
 *
 * Sigilla: % registrum, $ symbolum, @ bloccus, "..." causa,
 * nudum immediatum. Lector STRICTUS: forma canonica sola, praeter
 * lineas vacuas et commenta (;) quae praetermittuntur (plagulae
 * manu scriptae). Indentatio: spatia praecedentia praetermissa.
 */

#ifndef OFFICINA_MEDULLA_TEXTUS_H
#define OFFICINA_MEDULLA_TEXTUS_H

/* nomina signata (vocabularium-medullae.md) - fons unicus et
 * scriptoris et lectoris; NIHIL si extra fines */
constans character*
medulla_op_titulus (
    s32 op);
constans character*
medulla_typum_titulus (
    s32 typus);

OfficinaChorda
medulla_textum_scribere (
                    OfficinaPiscina* piscina,
    constans MedullaModulus* modulus);

/* NIHIL + linea_erroris (1-basis; NIHIL licet) in errore */
MedullaModulus*
medulla_textum_legere (
    OfficinaPiscina* piscina,
     OfficinaChorda  textus,
        i32* linea_erroris);

#endif /* OFFICINA_MEDULLA_TEXTUS_H */

/* ================= ex officina/fontes/officina_regio.h ================= */
/* officina_regio.h - Regio: memoria possessa machinulae (M2a)
 *
 * DECISUS (officina-m2-interview.md Q9/Q10 + diagnostica):
 * UNA reservatio mmap magna cum BASI FIXA (determinismus: cursus
 * identici -> monstratores identici -> vestigia differibilia; later
 * primus itineris-temporis v2). Paginae pigre committuntur (macOS
 * nativum) - reservatio gratis, pretium physicum = tactum solum.
 *
 * Monstratores veri SUNT monstratores machinulae (DECISUS 6 -
 * probatio_piscina identitatem monstratorum et ordinationem XVI
 * per valores veros asserit; ansae fictae corpus fallerent).
 *
 * TRES AREAE intra reservationem:
 *   globalia - collocatio conexionis (data, descriptores, cellae
 *              externae); cumulus simplex, numquam liberatur
 *   stiva    - arcae + tabulae registrorum machinulae (cursor
 *              machinulae est; regio fines solum praebet)
 *   acervus  - pons malloc/free/realloc (aedificata); allocator
 *              indicis liberi, bases >=XVI ordinatae SEMPER
 *              (piscina %XVI == 0 per valorem verum asserit),
 *              memoria INDETERMINATA manet (numquam zephyrum -
 *              custodia venenum recognoscibile ponit, non zerum)
 *
 * CUSTODIA (vexillum diagnosticum): venenum 0xAA in allocatione,
 * 0xDD in liberatione; probationes validitatis in liberare semper
 * (viles). Machinula regio_continet ad custodes legere/scribere
 * adhibet.
 *
 * UNA regio uno tempore (basis fixa) - figura, non defectus.
 */

#ifndef OFFICINA_REGIO_H
#define OFFICINA_REGIO_H


/* ==================================================
 * Vita
 * ================================================== */

/* Reservat aream ad basim fixam; NIHIL si basis non data est
 * (numquam basim aliam tacite accipit - determinismus ante
 * commodum). Structura moderaminis ex piscina. */
Regio*
regio_generare (
    OfficinaPiscina* piscina);
vacuum
regio_destruere (
    Regio* regio);


/* ==================================================
 * Fines + custodia
 * ================================================== */

vacuum*
regio_basis (
    constans Regio* regio);
memoriae_index
regio_magnitudo_tota (
    constans Regio* regio);
b32
regio_continet (
     constans Regio* regio,
    constans vacuum* locus);

vacuum
regio_custodiam_ponere (
    Regio* regio,
      b32  custodia);
b32
regio_custodia (
    constans Regio* regio);


/* ==================================================
 * Globalia (collocatio conexionis; cumulus, sine liberatione)
 * ================================================== */

/* ordinatio = potestas duorum (0 -> I); NIHIL si spatium deest */
vacuum*
regio_globalia_allocare (
             Regio* regio,
    memoriae_index  magnitudo_octetorum,
    memoriae_index  ordinatio);
memoriae_index
regio_globalia_usus (
    constans Regio* regio);


/* ==================================================
 * Stiva (fines pro machinula)
 * ================================================== */

vacuum*
regio_stiva_initium (
    constans Regio* regio);
memoriae_index
regio_stiva_magnitudo_octetorum (
    constans Regio* regio);


/* ==================================================
 * Acervus (pons malloc/free/realloc)
 * ================================================== */

/* n rotundatur ad XVI; fructus semper XVI-ordinatus; NIHIL si
 * spatium deest aut n == 0 */
vacuum*
regio_allocare (
             Regio* regio,
    memoriae_index  n);

/* FALSUM = monstrator alienus / iam liber / caput corruptum -
 * machinula halitum honestum ex hoc facit */
b32
regio_liberare (
     Regio* regio,
    vacuum* locus);

/* locus NIHIL -> allocare; contractio -> idem monstrator;
 * amplificatio -> novus + copia + liberatio veteris */
vacuum*
regio_reallocare (
             Regio* regio,
            vacuum* locus,
    memoriae_index  n);

/* census (numeratores diagnosticorum) */
memoriae_index
regio_acervus_usus (
    constans Regio* regio);
memoriae_index
regio_acervus_apex (
    constans Regio* regio);
memoriae_index
regio_numerus_allocationum (
    constans Regio* regio);
memoriae_index
regio_numerus_liberationum (
    constans Regio* regio);

#endif /* OFFICINA_REGIO_H */

/* ================= ex officina/fontes/officina_conexio.h ================= */
/* officina_conexio.h - Conexio: nexor moduli medullae (M2a)
 *
 * DECISUS (simulatio-4 C1-C6 + interview Q2/Q3):
 * - Tabula symbolorum GLOBALIS + ordinatio translationis per modulum
 *   (index localis -> index globalis). Moduli IMMUTABILES manent -
 *   nulla instructio rescribitur (1.15M instructiones intactae).
 * - NECTERE MUNDUM: omnes moduli bibliothecae + modulus probationis
 *   (manifesta per plagulam non existunt nec computari possunt -
 *   fundus-corpus). Symbola insoluta -> DECIPULAE pigrae (ruunt
 *   SOLUM SI vocata - sedes sisterae in commissura nexus).
 * - DESCRIPTORES: 16 octeti in globalibus regionis per functionem -
 *   inscriptio descriptoris EST valor monstratoris functionis
 *   (relocationes symbola functionum petere possunt - aureum
 *   statica.medulla). signum = commissura nativa M5.
 * - CELLAE externae: stdin/stdout/stderr (ansae opacae 0/1/2) +
 *   errno (0) - symbola data externa nota; pons aedificatorum eas
 *   curat (M2b).
 * - RELOCATIO ADDITIVA: locellus = inscriptio symboli + octeti
 *   priores locelli (addendum). Unus mechanismus: plana/membrum/
 *   elementum/functio.
 *
 * Ordo: creare -> modulum_addere (iterum) -> nectere -> quaerere.
 * Conflictus (definitio duplex) = fractura honesta cum querela.
 */

#ifndef OFFICINA_CONEXIO_H
#define OFFICINA_CONEXIO_H

/* signa descriptorum - numquam 0 (memoria zephyrata numquam
 * descriptor validus); M5 addet NATIVUM. AEDIFICATUM: machinula
 * decipulas notas in aedificata IN SITU rescribit (signum solum -
 * inscriptiones descriptorum, iam in relocationibus sarcitae,
 * immotae manent) */
#define CONEXIO_SIGNUM_INTERPRETATUM 1
#define CONEXIO_SIGNUM_DECIPULA      2
#define CONEXIO_SIGNUM_AEDIFICATUM   3
/* NATIVUM (M5 T6): index = inscriptio introitus codicis nativi;
 * machinula per officina_effugium vocat (machinula_nativum_ponere) */
#define CONEXIO_SIGNUM_NATIVUM       4


/* ==================================================
 * Vita + nexus
 * ================================================== */

Conexio*
conexio_creare (
    OfficinaPiscina* piscina,
      Regio* regio);

/* FALSUM: post nectere, aut definitio duplex (querela ponitur;
 * conexio post fracturam invalida) */
b32
conexio_modulum_addere (
           Conexio* conexio,
    MedullaModulus* modulus);

/* collocat data, descriptores, cellas, decipulas; relocationes
 * ADDITIVE sarcit. Decipulae NON sunt fracturae (numeratae +
 * nominatae). FALSUM = fractura vera (querela). */
b32
conexio_nectere (
    Conexio* conexio);

constans OfficinaChorda*
conexio_querela (
    constans Conexio* conexio);
/* symbolum querelae (mensura 0 si nullum) */
constans OfficinaChorda*
conexio_querela_symbolum (
    constans Conexio* conexio);


/* ==================================================
 * Quaestio (post nectere)
 * ================================================== */

/* -I si absens */
s32
conexio_symbolum_quaerere (
    constans Conexio* conexio,
              OfficinaChorda  titulus);
constans ConexioSymbolum*
conexio_symbolum_obtinere (
    constans Conexio* conexio,
                 s32  index);
i32
conexio_numerus_symbolorum (
    constans Conexio* conexio);

/* sedes per titulum; NIHIL si absens ($main -> descriptor) */
vacuum*
conexio_sedes_quaerere (
    constans Conexio* conexio,
              OfficinaChorda  titulus);

/* (modulus, index localis) -> index globalis; -I si invalidus */
s32
conexio_symbolum_globale (
    constans Conexio* conexio,
                 s32  modulus_index,
                 s32  index_localis);

constans ConexioFunctioNexa*
conexio_functionem_obtinere (
    constans Conexio* conexio,
                 s64  index);
i32
conexio_numerus_functionum (
    constans Conexio* conexio);

i32
conexio_numerus_modulorum (
    constans Conexio* conexio);
constans MedullaModulus*
conexio_modulum_obtinere (
    constans Conexio* conexio,
                 s32  index);


/* ==================================================
 * Census (vectis M2a: decipulae numeratae + nominatae)
 * ================================================== */

i32
conexio_numerus_datorum (
    constans Conexio* conexio);
i32
conexio_numerus_cellarum (
    constans Conexio* conexio);
i32
conexio_numerus_decipularum (
    constans Conexio* conexio);
constans OfficinaChorda*
conexio_decipulam_obtinere (
    constans Conexio* conexio,
                 s32  index);

#endif /* OFFICINA_CONEXIO_H */

/* ================= ex officina/fontes/officina_machinula.h ================= */
/* officina_machinula.h - Machinula: interpres medullae (M2b)
 *
 * DECISUS (officina-m2-interview.md):
 * - LATITUDO (Q4): canonicum-in-scriptura - omnis operatio verbum
 *   PLENUM 64-bit scribit, extensum per signum suffixi (movere.s32
 *   signum extendit, legere.i8 zephyrum); f64 = figura bitorum;
 *   f32 = figura 32-bit zephyrum-extensa. Lectiones registrorum
 *   verbum UT EST sumunt (productori creditur); immediata in
 *   lectione canonicantur. Pons variadicus verba plana legit.
 * - Dispensatio commutatione (C89 -pedantic goto computatum vetat;
 *   tectum ad M5).
 * - RECORDATOR VOLATUS SEMPER ACTIVUS (Q16): anulus figurarum
 *   (functio/index planus); relatio halitus in quovis exitu
 *   abnormali: positio + stiva vocationum + cauda anuli, cum
 *   via:linea per lineas distillatas, ad stderr (registra NON in
 *   relatione - inspectio per vindicem, M3; auditum milliarii
 *   commentum mendax correxit).
 * - Probatio stivae explicita in vocare (Q10): fractura = halitus
 *   honestus.
 * - Aedificata: tabula statica interna (Q11; series publica ad M4);
 *   OMNES vocationes per CANALEM UNUM (_aedificatum_vocare - sedes
 *   memoriae/reddendi v2 nominata, Q12). Ligatio: decipulae notae
 *   in AEDIFICATUM rescribuntur (signum solum, in situ).
 * - exit = vexillum halitus (sine longjmp); redde principalis =
 *   status processus.
 * - sistere exsecutum = halitus cum causa + positione (+relatio).
 *
 * Numeratores (diagnostica #5): per-operationem, vocationes,
 * aedificata, apex stivae - statio tabularum saltus his decernitur.
 */

#ifndef OFFICINA_MACHINULA_H
#define OFFICINA_MACHINULA_H

/* vexilla recusationum (M4b sessio: determinismus replicationis).
 * custos: officina.h amalgami eadem valoribus arabicis definit */
#ifndef MACHINULA_RECUSARE_SCRIPTURAS
#define MACHINULA_RECUSARE_SCRIPTURAS  I    /* fopen w/a, remove... */
#define MACHINULA_RECUSARE_TEMPUS      II   /* time/clock/gettimeofday,
                                             * nanosleep */
#define MACHINULA_RECUSARE_INITUM      IV   /* lectiones stdin */
#define MACHINULA_RECUSARE_PROCESSUS   VIII /* fork, waitpid, kill,
                                             * _exit, getpid (M5b I.3) */
#endif

/* ligat aedificata (decipulae notae -> AEDIFICATUM in situ) et
 * cellas (ansae/errno) capit; NIHIL si quid deest */
Machinula*
machinula_creare (
    OfficinaPiscina* piscina,
    Conexio* conexio,
      Regio* regio);

/* lineae distillatae pro relatione halitus (NIHIL licet - positio
 * tunc sine via:linea) */
vacuum
machinula_lineas_praebere (
                 Machinula* machinula,
                       s32  modulus_index,
    constans MedullaLineae* lineae);

/* M4b sessio: flumina norma redirigere (ansa 0/1/2; NIHIL =
 * flumen hospitis ordinarium restitutum). Sutura capturae actorum. */
vacuum
machinula_ansam_ponere (
    Machinula* machinula,
          s32  ansa,
         FILE* plagula);

/* M4b sessio: vexilla recusationum ponere (MACHINULA_RECUSARE_*;
 * 0 = omnia licita). Aedilis recusatus = halitus RECUSATIO. */
vacuum
machinula_recusationes_ponere (
    Machinula* machinula,
          i32  vexilla);

/* M5b I.3: VERUM in processu qui latus PROLIS fork interpretati est
 * (fork per hanc machinulam vocatum 0 reddidit). Signum numquam
 * purgatur - nec currere nec aperire id tollunt; proles prolis
 * etiam proles. Hospes eo utitur ut halitum in prole honeste finiat
 * (cursor, M5b I.4). Machinula ALTERA eiusdem processus signum non
 * habet. */
b32
machinula_est_proles (
    constans Machinula* machinula);

/* M5b I.2: etiam directoria per opendir aperta et relicta claudit. */
/* M4b: ansae 3+ (plagulae fopen programmatis) claudere - hygiene
 * demolitionis generationis (C6; fd non effluunt) */
vacuum
machinula_ansas_claudere (
    Machinula* machinula);

/* functionem nominatam currit (functio sine parametris aut
 * parametra zephyro implentur); status stivae/halitus purgatur -
 * currere iterabile, globalia region PERSISTUNT */
MachinulaExitus
machinula_currere (
    Machinula* machinula,
       OfficinaChorda  titulus_functionis);

/* M5 T6: functionem nominatam in signum NATIVUM vertit - vocationes
 * eius (directae et per monstratorem) ad introitum datum per
 * officina_effugium eunt; FALSUM si titulus ignotus aut non functio.
 * Vocans codicem ad introitum iam scripsit (officina_effugium_parare
 * + area). Argumenta ex typis loci vocationis per legem AAPCS64
 * Apple (integra in x, f32/f64 in d, ultra octavum classis in stiva
 * magnitudine naturali; aggregata et %reditus per legem B5,
 * aggregata fluitantia homogenea membratim in d); variadicae ->
 * halitus VITIUM nominans. Saltus aut vitium codicis nativi -> halitus VITIUM;
 * machinula post halitum iterum utilis. Functio principalis nativa:
 * aperire eam statim perficit (FALSUM, halitus BENE - non gradibilis). */
b32
machinula_nativum_ponere (
    Machinula* machinula,
       OfficinaChorda  titulus_functionis,
       vacuum* introitus);

/* M5 T7: functionem nominatam per dorsum nativum compilat et in
 * NATIVAM vertit (dorsum machinulae proprium, primo usu creatum;
 * officina_effugium paratur). FALSUM + causa nominata si dorsum
 * recusat - functio interpretata manet et currit ut ante. Iam
 * nativa: VERUM. Halitus codicis compilati (sistere, divisio) idem
 * ac interpretati sunt: genus, nuntius, positio inspecta.
 * Dorsum UNUM vivum per processum (area una): machinula altera
 * compilans codicem prioris superscribit. */
b32
machinula_nativum_compilare (
    Machinula* machinula,
       OfficinaChorda  titulus_functionis,
       OfficinaChorda* causa_out);

/* M5 T8: pons publicus (D11). Aedificata = functiones libc quas
 * machinula codici interpretato praebet. PURUM: pons statum
 * machinulae non tangit - dorsum functionem libc ipsam vocat
 * (inscriptio). Cum statu (malloc in regione, printf per ansas, errno
 * in cella, recusationes sessionis): dorsum machinula_pons_nativus
 * vocat. */
s32
machinula_aedificatum_quaerere (
    OfficinaChorda titulus);                 /* index; -I si ignotum */
b32
machinula_aedificatum_purum (
    s32 aedificatum);
vacuum*
machinula_aedificatum_inscriptio (
    s32 aedificatum);                /* purum: functio libc; NIHIL */
/* M5b I.1: aedificatum quod tabulata INTERPRETIS mutat (setjmp,
 * longjmp) - a codice nativo vocari non potest, ne per pontem
 * quidem; dorsum functionem vocantem recusat. */
b32
machinula_aedificatum_interpretis (
    s32 aedificatum);

/* pons: codex nativus aedificatum cum statu vocat - argumenta verba
 * canonica LXIV (f64 ut figura bitorum), pc et fp vocantis (halitus
 * positionem inde sumit). Machinula currens ex locello statico, quem
 * machinula ipsa circa omnem vocationem nativam ponit. */
s64
machinula_pons_nativus (
               s64  aedificatum,
      constans i64* argumenta,
               s64  numerus,
    memoriae_index  pc,
    memoriae_index  fp);
vacuum
machinula_nativum_machinulam_ponere (
    Machinula* machinula);

/* M3 chunk 4: gressus + puncta + inspectio (superficies vindicis).
 * aperire = status purgatus + tabulatum primum (VERUM si paratum);
 * gradus = instructio UNA (VERUM = pergendum); pergere = usque ad
 * halitum aut pausam, genus halitus redditur; resumptio ex pausa
 * punctum sub cursore transit (restitue-grade-repone). currere =
 * involucrum compatibile (aperire + pergere + relatio + exitus). */
b32
machinula_aperire (
    Machinula* machinula,
       OfficinaChorda  titulus_functionis);
b32
machinula_gradus (
    Machinula* machinula);
s32
machinula_pergere (
    Machinula* machinula);

/* puncta: patching exemplaris CONGELATI (proprium machinulae - IR
 * intactum; nullum pretium in via calida). Sedes = (index functionis
 * conexionis, index instructionis planus) - indicium easdem
 * coordinatas dat. */
b32
machinula_punctum_ponere (
    Machinula* machinula,
          s32  functio_index,
          i32  instructio);
b32
machinula_punctum_tollere (
    Machinula* machinula,
          s32  functio_index,
          i32  instructio);

/* inspectio (VM pausata): tabulatum_index 0 = imum,
 * numerus - I = cacumen */
s64
machinula_halitus_codex (
    constans Machinula* machinula);
i32
machinula_tabulata_numerus (
    constans Machinula* machinula);
b32
machinula_positionem_inspicere (
    constans Machinula* machinula,
                   i32  tabulatum_index,
                   s32* functio_index_out,
                   i32* instructio_out);
b32
machinula_registrum_legere (
    constans Machinula* machinula,
                   i32  tabulatum_index,
                   i32  index_registri,
                   i64* valor_out);
/* anulus volatus: retro_index 0 = novissima figura, crescens =
 * vetustior; FALSUM ultra caudam (tabula anuli vindicis) */
b32
machinula_anulum_inspicere (
    constans Machinula* machinula,
                   i32  retro_index,
                   s32* functio_index_out,
                   i32* instructio_out);

/* census */
i64
machinula_numerus_instructionum (
    constans Machinula* machinula);
i64
machinula_numerus_op (
    constans Machinula* machinula,
                   s32  op);
/* numerus instructionum in exemplari CONGELATO functionis (index =
 * index functionis conexionis; 0 si extra fines). Probatio figens
 * pacti ambulationis canonicae (M3): numerus indicii ex ambulatione
 * collectionis == hic ex ambulatione congelationis. */
i32
machinula_numerus_instructionum_planarum (
    constans Machinula* machinula,
                   s32  functio_index);
i64
machinula_numerus_vocationum (
    constans Machinula* machinula);
i64
machinula_numerus_aedificatorum (
    constans Machinula* machinula);
memoriae_index
machinula_stiva_apex (
    constans Machinula* machinula);

#endif /* OFFICINA_MACHINULA_H */

/* ================= ex officina/fontes/officina_demissio.h ================= */
/* officina_demissio.h - Demissio: arbor typata -> medulla (M1b)
 *
 * UNICUM domicilium ubi semantica C89 explicita fit: conversiones
 * annotatae (M0b {naturalis, conversus} - contractus CONGELATUS)
 * operationes conversionum visibiles fiunt; arithmetica monstratorum
 * per formas scalatur; && / || / ternarius in fluxum linearizantur.
 * NULLA probatio typorum hic - demissio annotationibus OBOEDIT
 * (lamina exsecutionis futura iudicat); numquam ruit - inlowerabilia
 * -> sistere cum causa classificata (postura tree-sitter).
 *
 * Silva TRANS AMALGAMA SOLUM (silva.h - officina a silva pendet EX
 * ARCHITECTURA; dependentia externa unica documentata). Praesumit
 * sem POST-FLIP (typatio canonicae-relativa; fistula bis-analysans
 * VOCANTIS est - fusor percursum exscribit).
 *
 * NB sem NON-constans: forma pigra (formam_computare) et aestimator
 * tabulas per quaestionem mutant (INTENTIO const dicebat -
 * emendatio, vide worklog).
 */

#ifndef OFFICINA_DEMISSIO_H
#define OFFICINA_DEMISSIO_H

/* Modulus ex TU uno (conexio ad M2). titulus_moduli = via fontis
 * ("lib/chorda.c") - praefixum staticorum internorum ex eo. */
MedullaModulus*
demissio_currere (
                  OfficinaPiscina* piscina,
    constans SilvaParsura* parsura,
           SilvaSemantica* sem,
                   OfficinaChorda  titulus_moduli);

/* Distillatio linearum (M2a): origo -> (via, linea) DUM frons vivit
 * (parsura->expansio necessaria pro viis fontium; nulla via publica
 * post liberationem). Post hanc arbores liberari possunt - clavis
 * origo opaca manet. Consumptor: recordator volatus (M2b);
 * proto-indicium (M3). */
MedullaLineae*
demissio_lineas_colligere (
                    OfficinaPiscina* piscina,
    constans MedullaModulus* modulus,
      constans SilvaParsura* parsura);

/* LEXICON OFFICINAE (M5b I.7): textus systematis quem oneratores
 * mundi (cursor, fusor, interpretare) silvae tradunt = plagula ISO
 * + '\n' + supplementum POSIX + OFFICINA_LEXICON_SUFFIXUM. Unus
 * locus pro tribus.
 *
 * Suffixum __ARM_FEATURE_SHA2 TOLLIT. Lexicon silvae id consulto
 * definit ut examen ramum vectorum iudicet (decretum Frani
 * 2026-10-20, include/postulata_neon.h); officina vectores ARMv8 non
 * interpretatur, ergo demissio ramum PORTABILEM capit (sigillum).
 * DIFFERENTIA NOMINATA: interpres SHA-256 portabile currit, binarium
 * clang vectorum. Silva et examen (et praeparator: legatus, vindex,
 * sessio) lexicon suum integrum servant.
 *
 * Fructus NUL terminatur; *mensura_out sine NUL. NIHIL si piscina
 * deficit aut argumentum NIHIL. */
#define OFFICINA_LEXICON_SUFFIXUM "\n#undef __ARM_FEATURE_SHA2\n"

character*
officina_lexicon_componere (
               OfficinaPiscina* piscina,
    constans character* iso,
                  long  mensura_iso,
    constans character* posix,
                  long  mensura_posix,
                  long* mensura_out);

#endif /* OFFICINA_DEMISSIO_H */

/* ================= ex officina/fontes/officina_medulla_fluxus.h ================= */
/* officina_medulla_fluxus.h - analyses medullae (M5 G24)
 *
 * Praedecessores, attingibilitas, ordo dorsi (RPO cum corporibus
 * ansarum contiguis), profunditas ansae, vita registrorum
 * (intervalla super positiones lineares). Consumptor primus: dorsum
 * nativum (M5 T7-T9).
 *
 * Analyses SOLUM LEGUNT: functio post medulla_fluxus_computare
 * octetim eadem est (pactum ambulationis canonicae,
 * officina_medulla.h). Ordo dorsi est VISUS, non reordinatio.
 *
 * Positiones: in ordine dorsi, binae per instructionem - 2k usus
 * (operanda legit), 2k+1 definitio (destinatio scribitur). Blocci
 * non attingibiles positiones non habent. Parametra in positione 0
 * definiuntur; registrum lectum ante omnem definitionem a positione 0
 * vivit (F13: tabula registrorum zephyris impleta). Intervallum =
 * [min, max] positionum ubi registrum vivit aut scribitur (sine
 * foraminibus in M5).
 */

#ifndef OFFICINA_MEDULLA_FLUXUS_H
#define OFFICINA_MEDULLA_FLUXUS_H

nomen structura MedullaFluxus MedullaFluxus;

/* Analyses SOLUM LEGUNT - functio post computare octetim eadem
 * (pactum ambulationis canonicae). NIHIL si functio sine bloccis. */
MedullaFluxus*
medulla_fluxus_computare (
                    OfficinaPiscina* piscina,
    constans MedullaFunctio* functio);

/* praedecessores blocci (ordine indicum crescente, sine duplicibus;
 * etiam ex bloccis non attingibilibus); reddit numerum */
s32
medulla_fluxus_praedecessores (
    constans MedullaFluxus*  f,
                       s32   bloccus,
              constans s32** indices_out);

b32
medulla_fluxus_attingibilis (
    constans MedullaFluxus* f,
                       s32  bloccus);

/* ordo dorsi: RPO bloccorum attingibilium, corporibus ansarum
 * contiguis; numerus_out */
constans s32*
medulla_fluxus_ordo (
    constans MedullaFluxus* f,
                       s32* numerus_out);

/* numerus ansarum naturalium bloccum continentium (0 extra ansas) */
s32
medulla_fluxus_profunditas_ansae (
    constans MedullaFluxus* f,
                       s32  bloccus);

/* positio linearis -> index planus (pactum); 0xFFFFFFFF si extra
 * fines */
i32
medulla_fluxus_index_planus (
    constans MedullaFluxus* f,
                       i32  positio);

/* intervallum vitae registri super positiones (multi-def et
 * iuncturae comprehensae); FALSUM si registrum numquam vivit */
b32
medulla_fluxus_intervallum (
    constans MedullaFluxus* f,
                       s32  index_registri,
                       i32* initium_out,
                       i32* finis_out);

/* VERUM si intervallum vocationem transit (vivit ante usum et post
 * definitionem vocationis; dorsum: registrum callee-saved) */
b32
medulla_fluxus_transit_vocationem (
    constans MedullaFluxus* f,
                       s32  index_registri);

#endif /* OFFICINA_MEDULLA_FLUXUS_H */

/* ================= ex officina/fontes/officina_effugium.h ================= */
/* officina_effugium.h - introitus in codicem nativum et effugium ex eo
 * (M5 T6; spec C7, D10, D12)
 *
 * Machinula functionem NATIVAM per trampolinum universale vocat:
 * argumenta AAPCS64 in registra et stivam ponuntur, functio vocatur,
 * x0:x1 et d0-d3 redduntur. Codex nativus qui pergere nequit
 * (divisio per zephyrum, fines) officina_effugium_salire vocat:
 * vocatio pendens statim cum EFFUGIUM_SALTUS redit, stiva nativa
 * relicta. Signum hardware in codice nativo (lectio per monstratorem
 * nullum, instructio illicita) idem facit cum EFFUGIUM_VITIUM;
 * processus supervivit. Area codicis una, ad inscriptionem fixam
 * (codex inter se per 'bl' vocat).
 *
 * Status processus globalis: parare semel, piscina propria permanens.
 */

#ifndef OFFICINA_EFFUGIUM_H
#define OFFICINA_EFFUGIUM_H

#define OFFICINA_NATIVUM_LOCUS   0x2FFFF0000000UL  /* F19 */
#define OFFICINA_NATIVUM_MENSURA 0x10000000UL

/* trampolinum [0, OFFICINA_EFFUGIUM_TRAMPOLINUM) areae occupat;
 * codex vocantium post id scribitur */
#define OFFICINA_EFFUGIUM_TRAMPOLINUM 0x1000UL

nomen enumeratio {
    EFFUGIUM_REDDITUM = 0,  /* functio rediit */
    EFFUGIUM_SALTUS,        /* officina_effugium_salire vocata */
    EFFUGIUM_VITIUM         /* signum hardware in codice nativo */
} EffugiumGenus;

nomen structura {
               s32 genus;
               s32 signum_systematis;  /* SIGSEGV... (VITIUM) */
               s64 codex;              /* SALTUS: causa */
    memoriae_index pc;                 /* VITIUM/SALTUS: positio */
    memoriae_index fp;
    memoriae_index lr;                 /* VITIUM: x30 (vocans, si
                                        * vitium ante tabulatum) */
    memoriae_index inscriptio_vitii;   /* VITIUM: si_addr */
               b32 stiva_exhausta;     /* VITIUM: inscriptio vitii
                                        * iuxta sp - stiva hospitis
                                        * exhausta */
               i64 x[II];              /* x0:x1 reditus */
               f64 d[IV];              /* d0-d3 reditus (HFA) */
} EffugiumFructus;

nomen structura {                      /* argumenta in AAPCS64 */
    i64  x[VIII];
    s32  numerus_x;
    f64  d[VIII];
    s32  numerus_d;
    i64* stiva;                        /* verba, iam ordinata */
    s32  numerus_stivae;
    i64  x8;                           /* sret > XVI octeti */
} EffugiumArgumenta;

/* aream reservat, trampolinum scribit et tractatorem signorum
 * (SIGSEGV, SIGBUS, SIGILL; stiva alterna) installat, semel (vocatio
 * altera nihil agit, VERUM); FALSUM + causa si quid dari nequit.
 * Signum extra aream aut sine vocatione pendente ad actionem priorem
 * it (catena). */
b32
officina_effugium_parare (
    OfficinaPiscina* piscina,
     OfficinaChorda* causa_out);

/* area codicis; NIHIL ante parare */
MemoriaExsecutabilis*
officina_effugium_area (vacuum);

/* quoties tractator signorum installatus est (I post parare, quoties
 * cumque vocatum) */
s32
officina_effugium_installationes (vacuum);

/* functionem ad introitum vocat; genus REDDITUM, SALTUS aut VITIUM */
EffugiumFructus
officina_effugium_vocare (
                        vacuum* introitus,
    constans EffugiumArgumenta* argumenta);

/* a codice nativo vocatur; numquam redit. Extra vocationem pendentem:
 * abortus processus (nullus locus ad quem redeat) */
vacuum
officina_effugium_salire (
               s64 codex,
    memoriae_index pc,
    memoriae_index fp);

#endif /* OFFICINA_EFFUGIUM_H */

/* ================= ex officina/fontes/officina_dorsum.h ================= */
/* officina_dorsum.h - dorsum nativum aarch64 (M5 T7: functiones
 * integrae; T8-T9 memoriam, vocationes ad hospitem et fluitantia
 * addunt)
 *
 * Functio medullae (index conexionis) in codicem A64 vertitur et in
 * aream exsecutabilem scribitur, ab OFFICINA_DORSUM_INITIUM sursum.
 * Machinula eam per officina_effugium vocat (machinula_nativum_ponere
 * aut machinula_nativum_compilare).
 *
 * Quod dorsum nondum emittit RECUSATUR nominatim (causa_out), numquam
 * tacite male vertitur; functio recusata interpretata manet.
 *
 * Halitus ex codice nativo (sistere, divisio per zephyrum, divisio
 * superfluens) per stipitem ad officina_effugium_salire eunt cum
 * codice OfficinaDorsumSaltus; positio per officina_dorsum_positio
 * ex pc invenitur.
 *
 * Dorsum UNUM vivum per aream: creare cursorem ad INITIUM reponit -
 * codex dorsi prioris superscribitur.
 */

#ifndef OFFICINA_DORSUM_H
#define OFFICINA_DORSUM_H

/* codex dorsi ab hoc offset areae (infra: trampolinum effugii et
 * codex manu scriptus probationum) */
#define OFFICINA_DORSUM_INITIUM 0x10000UL

/* codex quem stipes ad officina_effugium_salire fert:
 * (genus << 32) | index (causa sistendi; aliter zephyrus) */
nomen enumeratio {
    DORSUM_SALTUS_SISTERE = 1,
    DORSUM_SALTUS_DIVISIO_ZEPHYRUM,
    DORSUM_SALTUS_DIVISIO_SUPERFLUXUS,
    DORSUM_SALTUS_PONS,     /* aedificatum per pontem halitum posuit */
    DORSUM_SALTUS_INDIRECTA /* vocatio per descriptorem non nativum */
} OfficinaDorsumSaltus;

nomen structura OfficinaDorsum OfficinaDorsum;

/* NIHIL si area aut conexio deest */
OfficinaDorsum*
officina_dorsum_creare (
                 OfficinaPiscina* piscina,
        constans Conexio* conexio,
    MemoriaExsecutabilis* area);

/* functionem (index conexionis) et clausuram vocatorum compilat;
 * FALSUM + causa nominata (nihil in area mutatum quod vocari
 * possit). Iam compilata: VERUM, nihil agit. */
b32
officina_dorsum_compilare (
    OfficinaDorsum* d,
               s32  functio_index,
            OfficinaChorda* causa_out);

/* introitus functionis compilatae; NIHIL si non compilata */
vacuum*
officina_dorsum_introitus (
    constans OfficinaDorsum* d,
                        s32  functio_index);

/* pc -> (functio, index planus instructionis medullae cuius codex
 * pc continet; prologus = instructio prima); FALSUM extra codicem
 * dorsi */
b32
officina_dorsum_positio (
    constans OfficinaDorsum* d,
             memoriae_index  pc,
                        s32* functio_index_out,
                        i32* instructio_out);

/* VERUM si pc in duabus instructionibus primis functionis iacet (stp
 * x29,x30; mov x29,sp): tabulatum functionis nondum positum - x29
 * adhuc vocantis est et vocans ipse in x30 stat (vitium stivae
 * exhaustae in 'stp' ipso) */
b32
officina_dorsum_ante_tabulatum (
    constans OfficinaDorsum* d,
             memoriae_index  pc);

#endif /* OFFICINA_DORSUM_H */

/* ================= ex lib/piscina.c ================= */

#ifndef PISCINA_DEBUG
#define PISCINA_DEBUG FALSUM /* Muta ad VERUM pro imprimere debugging,
                              * vel -DPISCINA_DEBUG=1 in linea compilandi */
#endif

/* VENENUM (modus probandi, -DPISCINA_VENENUM=1): piscina_reficere
 * octetos liberatos PISCINA_OCTETUS_VENENI implet. Sine eo memoria
 * post refectionem valores veteres servat, et valor qui refectionem
 * superstat (vitium vitae) recte legi videtur - recensio polynomium-II
 * duo talia vitia plantata invenit quae suita ordinaria non videbat.
 * Porta: tools/venenum_probare.sh. */
#ifndef PISCINA_VENENUM
#define PISCINA_VENENUM FALSUM
#endif
#define PISCINA_OCTETUS_VENENI 0xA5


/* ===========================================================
 * Structura Alvei - allocatio singularis
 * =========================================================== */

nomen structura Alveus {
              vacuum* buffer;
      memoriae_index  capacitas;
      memoriae_index  offset;
    structura Alveus* sequens;
} Alveus;


/* ===========================================================
 * Structura Piscinae - regit alveos multiples
 * =========================================================== */

structura OfficinaPiscina {
            Alveus* primus;
            Alveus* nunc;
    memoriae_index  mensura_alvei_initia;
         character* titulus;
               b32  est_dynamicum;
        memoriae_index  maximus_usus;
    memoriae_index  usus_currens;           /* summa offsetuum, incrementalis */
    memoriae_index  numerus_allocationum;   /* historia, numquam minuitur */
};


/* ===========================================================
 * ADIUTORES INTERNI
 * =========================================================== */

#define MEMORIAE_INDEX_MAXIMUS \
    ((memoriae_index)~(memoriae_index)ZEPHYRUM)

/* Sedes allocationis in alveo: offset ad ordinationem promotus
 * (*ordinatus) et finis allocationis (*necessaria). FALSUM si
 * ordinatio nulla aut summa circumiret (parcum …1Q6158) - vocans ut
 * defectum tractat, nihil mutatum. Probatio per spatium RELIQUUM
 * (a > MAXIMUS - b), numquam per summam: summa insignata tacite
 * circumit et 'capit' falso dicit (offset retro, allocatio proxima
 * vivam superponebat). */
interior b32
_sedem_computare (
    memoriae_index  offset,
    memoriae_index  ordinatio,
    memoriae_index  mensura,
    memoriae_index* ordinatus,
    memoriae_index* necessaria)
{
    memoriae_index promotus;

    si (   ordinatio == ZEPHYRUM
        || ordinatio - I > MEMORIAE_INDEX_MAXIMUS - offset)
    {
        redde FALSUM;
    }
    promotus = offset + (ordinatio - I);
    promotus -= promotus % ordinatio;
    si (mensura > MEMORIAE_INDEX_MAXIMUS - promotus)
    {
        redde FALSUM;
    }
    *ordinatus   = promotus;
    *necessaria  = promotus + mensura;
    redde VERUM;
}

interior vacuum
_debug_imprimere (
    constans character* piscinae_titulum,
    constans character* operatio,
        memoriae_index  mensura)
{
    si (PISCINA_DEBUG)
    {
        imprimere("[PISCINA %s] %s: %lu bytes\n", piscinae_titulum,
                  operatio, (insignatus longus)mensura);
    }
}


/* ===========================================================
 * REGIO ALVEI
 * =========================================================== */

interior Alveus*
_alveus_nova (
    memoriae_index capacitas)
{
    Alveus* alveus = (Alveus*)memoriae_allocare(magnitudo(Alveus));
    si (!alveus) redde NIHIL;

    alveus->buffer = memoriae_allocare(capacitas);
    si (!alveus->buffer)
    {
        liberare(alveus);
        redde NIHIL;
    }

    alveus->capacitas  = capacitas;
    alveus->offset     = ZEPHYRUM;
    alveus->sequens    = NIHIL;

    redde alveus;
}

interior vacuum
_alveus_destruere (
        Alveus* alveus)
{
    si (!alveus) redde;

    si (alveus->buffer) liberare(alveus->buffer);
    liberare(alveus);
}

interior vacuum
_catena_alveus_destruere (
        Alveus* alveus)
{
    dum (alveus)
    {
        Alveus* sequens_temporalis = alveus->sequens;
        _alveus_destruere(alveus);
        alveus = sequens_temporalis;
    }
}


/* ===========================================================
 * ALLOCATIO FUNDAMENTALIS LOGICA
 * =========================================================== */

/* petitio quae circumiret (aut ordinatio nulla): ut defectus -
 * fatalis exit, conari NIHIL; piscina intacta */
interior vacuum*
_exundatio (
    constans OfficinaPiscina* piscina,
      memoriae_index  mensura,
                 b32  fatalis)
{
    si (fatalis)
    {
        imprimere("ALLOCATIO PISCINAE FRACTA: %s (exundatio: mensura"
                  " %lu aut ordinatio nulla)\n",
                  piscina->titulus ? piscina->titulus : "nemo",
                  (insignatus longus)mensura);
        exire(I);
    }
    redde NIHIL;
}

/* VIA TARDA: semantica tota (alvei sequentes, alveus novus, exundatio,
 * refutatio). Extra lineam (noinline) ut via rapida infra parva maneat
 * et in vocatores inseratur. */
#if defined(__clang__) || defined(__GNUC__)
/* <tolera codex="EXTENSIO_COMPILATORIS" (>noinline, custodia GNU */
#define PISCINA_TARDA_GENUS __attribute__((noinline)) vacuum*
#else
#define PISCINA_TARDA_GENUS vacuum*
#endif
/* Macro genus reditus portat, numquam VACUA (probatio_silva_canon_
 * corpus asserit corpus nullam invocationem ZERO lexematum ferre -
 * silva ramum non-GNU legit); 'interior' visibile manet (amalgamator
 * 'static' addit functionibus sine eo). */
interior PISCINA_TARDA_GENUS
_allocare_tarde (
               OfficinaPiscina* piscina,
        memoriae_index  mensura,
        memoriae_index  ordinatio,
                   b32  fatalis)
{
        memoriae_index  ordinatus_offset;
        memoriae_index  necessaria;
                vacuum* ptr;

    si (!piscina || mensura == ZEPHYRUM) redde NIHIL;

    si (!_sedem_computare(piscina->nunc->offset, ordinatio, mensura,
        &ordinatus_offset, &necessaria))
    {
        redde _exundatio(piscina, mensura, fatalis);
    }

    /* Si allocatio in alveum nunc non capit, invenire vel generare alveum novum */
    dum (necessaria > piscina->nunc->capacitas)
    {
        si (piscina->nunc->sequens)
        {
            /* Transire ad alveum sequentem */
            piscina->nunc = piscina->nunc->sequens;
            si (!_sedem_computare(piscina->nunc->offset, ordinatio,
                mensura, &ordinatus_offset, &necessaria))
            {
                redde _exundatio(piscina, mensura, fatalis);
            }
        }
        alioquin si (piscina->est_dynamicum)
        {
            Alveus* alveus_novum;

            /* Generare alveum novum */
            memoriae_index capacitas_nova =
                piscina->mensura_alvei_initia
                    > MEMORIAE_INDEX_MAXIMUS / II
                ? piscina->mensura_alvei_initia
                : piscina->mensura_alvei_initia * II;

            /* Petitio maior quam duplum: alveus ad mensuram petitionis
             * (+ basis), BASIS INTACTA. Olim basis ad hanc mensuram
             * ratchetabatur et numquam decrescebat: lib/stml.c alvei
             * 1, 2, 3, 6, 9, 18, 27, 54 MB, ultimo 54 MB VII tenente -
             * XXXIX% otiosum (RP §6, 2026-09-02). */
            si (necessaria > capacitas_nova)
            {
                /* necessaria + basis circumiret: petitio numquam
                 * satisfieri potest - refutatur ANTE malloc (olim
                 * alveus minimus et gyrus sine fine; sub ASan malloc
                 * immanis abortat) */
                si (   necessaria > MEMORIAE_INDEX_MAXIMUS
                                    - piscina->mensura_alvei_initia)
                {
                    redde _exundatio(piscina, mensura, fatalis);
                }
                capacitas_nova = necessaria
                    + piscina->mensura_alvei_initia;
            }

            alveus_novum = _alveus_nova(capacitas_nova);
            si (!alveus_novum)
            {
                si (fatalis)
                {
                    imprimere("CREATIO ALVEI FRACTA: %s\n",
                              piscina->titulus ? piscina->titulus : "nemo");
                    exire(I);
                }
                redde NIHIL;
            }

            piscina->nunc->sequens  = alveus_novum;
            piscina->nunc           = alveus_novum;

            /* alveus novus vacuus: capacitas >= necessaria prior >=
             * ordinatio - I + mensura, ergo sedes semper computatur */
            (vacuum)_sedem_computare(piscina->nunc->offset, ordinatio,
                mensura, &ordinatus_offset, &necessaria);

            _debug_imprimere(
                    piscina->titulus ? piscina->titulus : "nemo",
                    "alveus_novum",
                    capacitas_nova);
        }
        alioquin
        {
            /* Non dynamicum et nulli alvei reliqui */
            si (fatalis)
            {
                imprimere("ALLOCATIO PISCINAE FRACTA: %s (indigentia %lu)\n",
                          piscina->titulus ? piscina->titulus : "nemo",
                          (insignatus longus)necessaria);
                exire(I);
            }
            redde NIHIL;
        }
    }


        /* Allocare ex alveo nunc. Apex INCREMENTALITER (2026-09-02): olim
     * omnes alvei per allocationem percurrebantur (I.II M allocationes
     * x XVII alvei in lib/stml.c = XIII% foliorum profili); summa
     * offsetuum mutatur solum hic (delta), in vacare (nihil) et in
     * reficere (recomputata semel). */
    ptr = (character*)(piscina->nunc->buffer) + ordinatus_offset;
    piscina->usus_currens += necessaria - piscina->nunc->offset;
    piscina->nunc->offset = necessaria;
    si (piscina->usus_currens > piscina->maximus_usus)
    {
        piscina->maximus_usus = piscina->usus_currens;
    }
    piscina->numerus_allocationum += I;

    _debug_imprimere(piscina->titulus ? piscina->titulus : "nemo",
        "allocare", mensura);

    redde ptr;
}

/* VIA RAPIDA (budget B1 C2, 2026-10-28): alveus nunc capit et
 * ordinatio potentia binaria (omnes vocantes domus) - larva pro
 * divisione (olim udiv per allocationem), prologus parvus (via tarda
 * extra lineam). Eadem semantica: promotus = offset ad ordinationem;
 * probationes circuitus explicitae (promotus >= offset, necessaria >=
 * promotus). Circuitus, alveus plenus aut PISCINA_DEBUG -> via tarda,
 * quae refutat aut alveum novum generat. Rationes (usus_currens,
 * maximus_usus, numerus_allocationum) eaedem: aurum computi
 * immutatum. 10.4 -> 4.0 ns per allocationem. */
interior vacuum*
_allocare_interna (
               OfficinaPiscina* piscina,
        memoriae_index  mensura,
        memoriae_index  ordinatio,
                   b32  fatalis)
{
            Alveus* alveus;
    memoriae_index  promotus;
    memoriae_index  necessaria;

    si (   !PISCINA_DEBUG && piscina != NIHIL && mensura != ZEPHYRUM
        && ordinatio                     != ZEPHYRUM
        && (ordinatio & (ordinatio - I)) == ZEPHYRUM)
    {
        alveus = piscina->nunc;
        promotus = (alveus->offset + (ordinatio - I)) & ~(ordinatio
            - I);
        necessaria = promotus + mensura;
        si (   promotus   >= alveus->offset
            && necessaria >= promotus
            && necessaria <= alveus->capacitas)
        {
            piscina->usus_currens  += necessaria - alveus->offset;
            alveus->offset         = necessaria;
            si (piscina->usus_currens > piscina->maximus_usus)
            {
                piscina->maximus_usus = piscina->usus_currens;
            }
            piscina->numerus_allocationum += I;
            redde (character*)(alveus->buffer) + promotus;
        }
    }
    redde _allocare_tarde(piscina, mensura, ordinatio, fatalis);
}


/* ===========================================================
 * GENERATIO
 * =========================================================== */

OfficinaPiscina*
officina_piscina_generare_dynamicum (
    constans character* piscinae_titulum,
        memoriae_index  mensura_alvei_initia)
{
    Alveus* alveus_primus;

    OfficinaPiscina* piscina = (OfficinaPiscina*)memoriae_allocare(magnitudo(OfficinaPiscina));
    si (!piscina) redde NIHIL;

    alveus_primus = _alveus_nova(mensura_alvei_initia);
    si (!alveus_primus)
    {
        liberare(piscina);
        redde NIHIL;
    }

    piscina->primus                = alveus_primus;
    piscina->nunc                  = alveus_primus;
    piscina->mensura_alvei_initia  = mensura_alvei_initia;
        piscina->est_dynamicum     = VERUM;
    piscina->maximus_usus          = ZEPHYRUM;
    piscina->usus_currens          = ZEPHYRUM;
    piscina->numerus_allocationum  = ZEPHYRUM;

    si (piscinae_titulum)
    {
        memoriae_index mensura_tituli = strlen(piscinae_titulum);
        piscina->titulus = (character*)memoriae_allocare(mensura_tituli
            + I);

        si (piscina->titulus)
        {
            strcpy(piscina->titulus, piscinae_titulum);
        }
        alioquin
        {
            piscina->titulus = NIHIL;
        }
    }
    alioquin
    {
        piscina->titulus = NIHIL;
    }

    redde piscina;
}


/* ===========================================================
 * DESTRUCTIO
 * =========================================================== */

vacuum
officina_piscina_destruere (
        OfficinaPiscina* piscina)
{
    si (!piscina) redde;

    si (piscina->primus) _catena_alveus_destruere(piscina->primus);
    si (piscina->titulus) liberare(piscina->titulus);

    liberare(piscina);
}


/* ===========================================================
 * ALLOCATIO - EXITIUM SI DEFECIT
 * =========================================================== */

static vacuum*
officina_piscina_allocare (
           OfficinaPiscina* piscina,
    memoriae_index  mensura)
{
    redde _allocare_interna(piscina, mensura,
        PISCINA_ORDINATIO_ORDINARIA, VERUM);
}

static vacuum*
officina_piscina_allocare_ordinatum (
           OfficinaPiscina* piscina,
    memoriae_index  mensura,
    memoriae_index  ordinatio)
{
    redde _allocare_interna(piscina, mensura, ordinatio, VERUM);
}


/* ==================================================
 * AMPLIATIO (2026-10-21) - vide caput
 * ================================================== */

interior vacuum
_usum_augere (
           OfficinaPiscina* piscina,
    memoriae_index  incrementum)
{
    piscina->usus_currens += incrementum;
    si (piscina->usus_currens > piscina->maximus_usus)
    {
        piscina->maximus_usus = piscina->usus_currens;
    }
}

static vacuum*
officina_piscina_conari_ampliare (
           OfficinaPiscina* piscina,
            vacuum* datum,
    memoriae_index  mensura_vetus,
    memoriae_index  mensura_nova)
{
            Alveus* alveus;
    memoriae_index  incrementum;
            vacuum* buffer_novum;

    si (   !piscina || !piscina->nunc || !datum
        || mensura_nova < mensura_vetus)
    {
        redde NIHIL;
    }
    alveus       = piscina->nunc;
    incrementum  = mensura_nova - mensura_vetus;

    /* ULTIMA alvei currentis? (aequalitas monstratorum tantum) */
    si ((i8*)datum + mensura_vetus != (i8*)alveus->buffer
        + alveus->offset)
    {
        redde NIHIL;
    }

    /* I. in loco */
    si (incrementum <= alveus->capacitas - alveus->offset)
    {
        alveus->offset += incrementum;
        _usum_augere(piscina, incrementum);
        redde datum;
    }

    /* II. SOLA alvei: nemo alius in eum monstrat, ergo alveus ipse
     * moveri potest. Piscina certae magnitudinis numquam crescit. */
    si (!piscina->est_dynamicum || datum != alveus->buffer)
    {
        redde NIHIL;
    }
    si (PISCINA_VENENUM)
    {
        /* semper movere, vetus veneno implere: spectatio pendens
         * venenum legit, non contenta vetera quae recte viderentur */
        buffer_novum = memoriae_allocare(mensura_nova);
        si (!buffer_novum)
        {
            redde NIHIL;
        }
        memcpy(buffer_novum, alveus->buffer, mensura_vetus);
        memset(alveus->buffer, PISCINA_OCTETUS_VENENI,
            alveus->capacitas);
        liberare(alveus->buffer);
    }
    alioquin
    {
        buffer_novum = realloc(alveus->buffer, mensura_nova);
        si (!buffer_novum)
        {
            redde NIHIL;
        }
    }
    alveus->buffer     = buffer_novum;
    alveus->capacitas  = mensura_nova;
    alveus->offset     = mensura_nova;
    _usum_augere(piscina, incrementum);
    _debug_imprimere(piscina->titulus ? piscina->titulus : "nemo",
        "ampliare (alveus motus)", mensura_nova);
    redde buffer_novum;
}

/* ================= ex lib/chorda.c ================= */

#define CHORDA_FRIATUM_OFFSET  2166136261U
#define CHORDA_FRIATUM_PRIMUS    16777619U


/* ==================================================
 * Constructores
 * ================================================== */

static OfficinaChorda
officina_chorda_ex_literis (
    constans character* litterae,
               OfficinaPiscina* piscina)
{
    OfficinaChorda  fructus;
       i32  mensura;
        i8* allocatus;

    si (!litterae || !piscina)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

      mensura = (i32)strlen(litterae);
    allocatus = (i8*)officina_piscina_allocare(piscina, mensura);

    si (!allocatus)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    memcpy(allocatus, litterae, mensura);
    fructus.mensura  = mensura;
    fructus.datum    = allocatus;
    redde fructus;
}

static OfficinaChorda
officina_chorda_transcribere (
     OfficinaChorda  s,
    OfficinaPiscina* piscina)
{
    OfficinaChorda  fructus;
        i8* allocatus;

    si (!piscina || !s.datum || s.mensura == ZEPHYRUM)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    allocatus = (i8*)officina_piscina_allocare(piscina, s.mensura);
    si (!allocatus)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    memcpy(allocatus, s.datum, s.mensura);

    fructus.mensura  = s.mensura;
    fructus.datum    = allocatus;

    redde fructus;
}

static b32
officina_chorda_aequalis_literis (
                OfficinaChorda  s,
    constans character* cstr)
{
    i32 i;

    si (!cstr || (s.datum == NIHIL && s.mensura > ZEPHYRUM))
    {
        redde FALSUM;
    }

    /* COMPARATIO DUM LEGITUR (budget B1 C3, 2026-10-28): olim strlen
     * literarum totum ANTE comparationem - catenae 'si (... "EXEMPLAR")
     * alioquin si (... "PER") ...' quamque litteram plene metiebantur
     * pro discrimine in octeto primo. Nunc exitus ad discrimen primum
     * aut ad finem literarum; aequalitas = literae ibi finiuntur ubi
     * chorda. NUL intra chordam: literae ibi finiuntur, chorda non ->
     * FALSUM (ut olim). */
    per (i = ZEPHYRUM; i < s.mensura; i++)
    {
        si (cstr[i] == '\0' || (character)s.datum[i] != cstr[i])
        {
            redde FALSUM;
        }
    }

    redde cstr[s.mensura] == '\0';
}

static s32
officina_chorda_comparare (
    OfficinaChorda a,
    OfficinaChorda b)
{
    memoriae_index minima_mensura;
               s32 cmp_result;

    minima_mensura  = a.mensura < b.mensura ? a.mensura : b.mensura;
    cmp_result      = memcmp(a.datum, b.datum, minima_mensura);

    si (cmp_result != ZEPHYRUM)
    {
        redde cmp_result;
    }

    si (a.mensura < b.mensura) redde -I;
    si (a.mensura > b.mensura) redde I;

    redde ZEPHYRUM;
}

/* ================= ex lib/chorda_aedificator.c ================= */


/* ==================================================
 * Structura ChordaAedificator - Interna
 * ================================================== */

structura OfficinaChordaAedificator {
                i8* buffer;
    memoriae_index  capacitas;
    memoriae_index  offset;
           OfficinaPiscina* piscina;
               i32  indentatio_gradus;
};


/* ==================================================
 * ADIUTORES INTERNI
 * ================================================== */

interior memoriae_index
_proxima_capacitas (
    memoriae_index nunc)
{
    /* Duplica capacitatem donec satis habeamus */
    redde nunc > ZEPHYRUM ? nunc * II : XVI;
}

interior b32
_crescere (
    OfficinaChordaAedificator* aedificator,
       memoriae_index  necessaria)
{
    memoriae_index  capacitas_nova;
                i8* buffer_novum;

    capacitas_nova = aedificator->capacitas;
    dum (capacitas_nova < necessaria)
    {
        capacitas_nova = _proxima_capacitas(capacitas_nova);
    }

    /* AMPLIATIO primum (2026-10-21): buffer allocatio ultima aut sola
     * alvei est - augetur sine copia, buffer vetus non relinquitur
     * (duplicatio in arena olim ~II x finalem otiosum relinquebat).
     * NIHIL = non potest: allocare et copiare ut antea. */
    buffer_novum = (i8*)officina_piscina_conari_ampliare(aedificator->piscina,
        aedificator->buffer, aedificator->capacitas, capacitas_nova);
    si (buffer_novum != NIHIL)
    {
        aedificator->buffer     = buffer_novum;
        aedificator->capacitas  = capacitas_nova;
        redde VERUM;
    }

    buffer_novum = (i8*)officina_piscina_allocare(aedificator->piscina,
        capacitas_nova);
    si (!buffer_novum) redde FALSUM;

    si (aedificator->buffer && aedificator->offset > ZEPHYRUM)
    {
        memcpy(buffer_novum, aedificator->buffer, aedificator->offset);
    }

    aedificator->buffer     = buffer_novum;
    aedificator->capacitas  = capacitas_nova;

    redde VERUM;
}

interior b32
_appendere_interna (
    OfficinaChordaAedificator* aedificator,
          constans i8* datum,
       memoriae_index  mensura)
{
    memoriae_index necessaria;
    memoriae_index locus;
               b32 intra;

    /* Appendix vacua bona est */
    si (!aedificator || !datum || mensura == ZEPHYRUM)
    {
        redde mensura == ZEPHYRUM;
    }

    necessaria = aedificator->offset + mensura;

    si (necessaria > aedificator->capacitas)
    {
        /* APPENDIX SUI (spectatio aedificatoris ipsius): crescentia
         * buffer movere potest (piscina_conari_ampliare via II
         * liberat vetus), ergo fons ut offset servatur et post
         * crescentiam re-derivatur */
        intra = (   aedificator->buffer != NIHIL
                 && datum >= aedificator->buffer
                 && datum < aedificator->buffer
                     + aedificator->capacitas);
        locus = intra ? (memoriae_index)(datum - aedificator->buffer)
                      : ZEPHYRUM;
        si (!_crescere(aedificator, necessaria)) redde FALSUM;
        si (intra)
        {
            datum = aedificator->buffer + locus;
        }
    }

    memcpy(aedificator->buffer + aedificator->offset, datum, mensura);
    aedificator->offset += mensura;

    redde VERUM;
}

/* Formata integrum signatum ad buffer
 * Vocans praebet buffer, debet esse >= 32 bytes (tutus pro s32) */
interior memoriae_index
_format_integer_s32 (
               s32  n,
                i8* buffer,
    memoriae_index  capacitas)
{
            character cstr[CXXXII];
                  s32 mensura_signed;
       memoriae_index mensura;

    mensura_signed = snprintf(cstr, (memoriae_index)magnitudo(cstr),
        "%d", n);
    si (mensura_signed < ZEPHYRUM) redde ZEPHYRUM;

    mensura = (memoriae_index)mensura_signed;
    si (mensura >= capacitas) redde ZEPHYRUM;

    memcpy(buffer, cstr, mensura);
    redde mensura;
}

interior memoriae_index
_format_integer_i32 (
               i32  n,
                i8* buffer,
    memoriae_index  capacitas)
{
         character cstr[CXXXII];
               s32 mensura_signed;
    memoriae_index mensura;

    mensura_signed = snprintf(cstr, (memoriae_index)magnitudo(cstr),
        "%u", n);
    si (mensura_signed < ZEPHYRUM) redde ZEPHYRUM;

    mensura = (memoriae_index)mensura_signed;
    si (mensura >= capacitas) redde ZEPHYRUM;

    memcpy(buffer, cstr, mensura);
    redde mensura;
}


/* ==================================================
 * Creatio
 * ================================================== */

static OfficinaChordaAedificator*
officina_chorda_aedificator_creare (
           OfficinaPiscina* piscina,
    memoriae_index  capacitas_initialis)
{
    OfficinaChordaAedificator* aedificator;
                   i8* buffer;

    si (!piscina || capacitas_initialis == ZEPHYRUM) redde NIHIL;

    aedificator = (OfficinaChordaAedificator*)officina_piscina_allocare(
                                        piscina,
                                        magnitudo(OfficinaChordaAedificator));
    si (!aedificator) redde NIHIL;

    buffer = (i8*)officina_piscina_allocare(piscina, capacitas_initialis);
    si (!buffer) redde NIHIL;

    aedificator->buffer             = buffer;
    aedificator->capacitas          = capacitas_initialis;
    aedificator->offset             = ZEPHYRUM;
    aedificator->piscina            = piscina;
    aedificator->indentatio_gradus  = ZEPHYRUM;

    redde aedificator;
}


/* ==================================================
 * Appendere - Character
 * ================================================== */

static b32
officina_chorda_aedificator_appendere_character (
    OfficinaChordaAedificator* aedificator,
            character  c)
{
    i8 ch = (i8)c;

    /* VIA RAPIDA (budget B1 C5, 2026-10-28): octetus unus cum spatium
     * adest - scriptio directa, non memcpy unius octeti per stubum
     * (444 ex 1940 exemplis _appendere_interna in arbor_plagula).
     * Spatium deest aut aedificator vacuus -> via communis (crescentia,
     * appendix sui). */
    si (   aedificator != NIHIL && aedificator->buffer != NIHIL
        && aedificator->offset < aedificator->capacitas)
    {
        aedificator->buffer[aedificator->offset]  = ch;
        aedificator->offset                       += I;
        redde VERUM;
    }
    redde _appendere_interna(aedificator, &ch, I);
}


/* ==================================================
 * Appendere - Chordae
 * ================================================== */

static b32
officina_chorda_aedificator_appendere_literis (
     OfficinaChordaAedificator* aedificator,
    constans character* cstr)
{
    memoriae_index mensura;

    si (!aedificator || !cstr) redde FALSUM;

    mensura = strlen(cstr);
    redde _appendere_interna(aedificator, (constans i8*)cstr, mensura);
}

static b32
officina_chorda_aedificator_appendere_chorda (
    OfficinaChordaAedificator* aedificator,
               OfficinaChorda  s)
{
    si (!aedificator || !s.datum) redde FALSUM;

    redde _appendere_interna(aedificator, s.datum, s.mensura);
}


/* ==================================================
 * Appendere - Numeri
 * ================================================== */

static b32
officina_chorda_aedificator_appendere_s32 (
    OfficinaChordaAedificator* aedificator,
                  s32  n)
{
                i8 buffer[CXXXII];
    memoriae_index mensura;

    si (!aedificator) redde FALSUM;

    mensura = _format_integer_s32(n, buffer, magnitudo(buffer));
    si (mensura == ZEPHYRUM) redde FALSUM;

    redde _appendere_interna(aedificator, buffer, mensura);
}

static b32
officina_chorda_aedificator_appendere_i32 (
    OfficinaChordaAedificator* aedificator,
                  i32  n)
{
                i8 buffer[CXXXII];
    memoriae_index mensura;

    si (!aedificator) redde FALSUM;

    mensura = _format_integer_i32(n, buffer, magnitudo(buffer));
    si (mensura == ZEPHYRUM) redde FALSUM;

    redde _appendere_interna(aedificator, buffer, mensura);
}

static b32
officina_chorda_aedificator_appendere_repetita (
     OfficinaChordaAedificator* aedificator,
             character  c,
                   i32  numerus)
{
    i32 i;

    /* numerus i32 insignatus - custodia negativi mortua remota
	 * (2026-07-17); familia indentationis non-negativa per push/pop */
    si (!aedificator) redde FALSUM;

    si (numerus == ZEPHYRUM) redde VERUM;

    per (i = ZEPHYRUM; i < numerus; i++)
    {
        si (!officina_chorda_aedificator_appendere_character(aedificator, c))
        {
            redde FALSUM;
        }
    }

    redde VERUM;
}

static OfficinaChorda
officina_chorda_aedificator_finire (
    OfficinaChordaAedificator* aedificator)
{
    OfficinaChorda result;

    si (!aedificator)
    {
        result.mensura  = ZEPHYRUM;
        result.datum    = NIHIL;
        redde result;
    }

    result.mensura  = (i32)aedificator->offset;
    result.datum    = aedificator->buffer;

    redde result;
}

/* ================= ex lib/friatio.c ================= */


/* ==================================================
 * FNV-1a (Fowler-Noll-Vo)
 * ================================================== */

/* FNV-1a constants (32-bit) */
#define FNV_OFFSET_BASIS 2166136261U
#define FNV_PRIME        16777619U

static i32
officina_friatio_fnv1a (
    OfficinaChorda clavis)
{
    i32 friatum;
    i32 i;

    friatum = (i32)FNV_OFFSET_BASIS;

    per (i = ZEPHYRUM; i < clavis.mensura; i++)
    {
        friatum ^= (i8)clavis.datum[i];
        friatum *= (i32)FNV_PRIME;
    }

    redde friatum;
}


/* ==================================================
 * DJB2 (Dan Bernstein)
 * ================================================== */

#define DJB2_INIT 5381U


/* ==================================================
 * SHA-1 Implementation
 *
 * Based on RFC 3174
 * Produces 160-bit (20-byte) message digest
 * ================================================== */

/* Left rotate 32-bit value */
#define SHA1_ROL(value, bits) (((value) << (bits)) | ((value) >> (XXXII - (bits))))

/* SHA-1 round functions */
#define SHA1_F0(b, c, d) (((b) & (c)) | ((~(b)) & (d)))
#define SHA1_F1(b, c, d) ((b) ^ (c) ^ (d))
#define SHA1_F2(b, c, d) (((b) & (c)) | ((b) & (d)) | ((c) & (d)))
#define SHA1_F3(b, c, d) ((b) ^ (c) ^ (d))

/* SHA-1 constants */
#define SHA1_K0 0x5A827999UL
#define SHA1_K1 0x6ED9EBA1UL
#define SHA1_K2 0x8F1BBCDCUL
#define SHA1_K3 0xCA62C1D6UL

/* SHA-1 initial hash values */
#define SHA1_H0 0x67452301UL
#define SHA1_H1 0xEFCDAB89UL
#define SHA1_H2 0x98BADCFEUL
#define SHA1_H3 0x10325476UL
#define SHA1_H4 0xC3D2E1F0UL


/* ==================================================
 * SHA-256 Implementation
 *
 * Based on FIPS 180-4
 * Produces 256-bit (32-byte) message digest
 * ================================================== */

/* Right rotate 32-bit value */
#define SHA256_ROR(value, bits) (((value) >> (bits)) | ((value) << (XXXII - (bits))))

/* SHA-256 logical functions */
#define SHA256_CH(x, y, z)  (((x) & (y)) ^ ((~(x)) & (z)))
#define SHA256_MAJ(x, y, z) (((x) & (y)) ^ ((x) & (z)) ^ ((y) & (z)))
#define SHA256_EP0(x)     (SHA256_ROR(x, II) ^ SHA256_ROR(x, XIII) ^ SHA256_ROR(x, XXII))
#define SHA256_EP1(x)     (SHA256_ROR(x, VI) ^ SHA256_ROR(x, XI) ^ SHA256_ROR(x, XXV))
#define SHA256_SIG0(x)    (SHA256_ROR(x, VII) ^ SHA256_ROR(x, XVIII) ^ ((x) >> III))
#define SHA256_SIG1(x)    (SHA256_ROR(x, XVII) ^ SHA256_ROR(x, XIX) ^ ((x) >> X))

/* SHA-256 initial hash values (first 32 bits of fractional parts of square roots of first 8 primes) */
#define SHA256_H0 0x6A09E667UL
#define SHA256_H1 0xBB67AE85UL
#define SHA256_H2 0x3C6EF372UL
#define SHA256_H3 0xA54FF53AUL
#define SHA256_H4 0x510E527FUL
#define SHA256_H5 0x9B05688CUL
#define SHA256_H6 0x1F83D9ABUL
#define SHA256_H7 0x5BE0CD19UL

/* ================= ex lib/tabula_dispersa.c ================= */


/* ==================================================
 * Functiones Friationis (wrappers ad friatio.h)
 * ================================================== */

static i32
officina_tabula_friare_fnv1a (
    OfficinaChorda clavis)
{
    redde officina_friatio_fnv1a(clavis);
}


/* ==================================================
 * Adiutor: Proxima Potentia Binaria
 * ================================================== */

interior i32
_proxima_potentia_2 (
    i32 n)
{
    n--;
    n |= n >> I;
    n |= n >> II;
    n |= n >> IV;
    n |= n >> VIII;
    n |= n >> XVI;
    n++;
    redde n;
}


/* ==================================================
 * Adiutor: Invenire Slotum
 * Redde positus sloti, statuit vexillum *inventum
 * ================================================== */

interior i32
_invenire_slotum (
    OfficinaTabulaDispersa* tabula,
            OfficinaChorda  clavis,
               i32  friatum,
               b32* inventum)
{
    i32 positus;
    i32 distantia;
    i32 positus_primus_deletum;

    *inventum               = FALSUM;
    positus                 = friatum & tabula->capacitas_mask;
    distantia               = ZEPHYRUM;
    positus_primus_deletum  = (i32)-I;

    dum (tabula->sloti[positus].status != SLOT_VACUUM)
    {
        si (tabula->sloti[positus].status == SLOT_OCCUPATUM)
        {
            si (   tabula->sloti[positus].hash_cachatum == friatum
                && tabula->comparatio(
                    tabula->sloti[positus].clavis, clavis) == ZEPHYRUM)
            {
                *inventum = VERUM;
                redde positus;
            }
            tabula->collisiones_totales++;
        }
        alioquin si (tabula->sloti[positus].status == SLOT_DELETUM)
        {
            si (positus_primus_deletum == (i32)-I)
            {
                positus_primus_deletum = positus;
            }
        }

        positus = (positus + I) & tabula->capacitas_mask;
        distantia++;

        si (distantia > tabula->distantia_maxima)
        {
            tabula->distantia_maxima = distantia;
        }

        si (distantia > tabula->capacitas)
        {
            frange;
        }
    }

    si (positus_primus_deletum != (i32)-I)
    {
        redde positus_primus_deletum;
    }

    redde positus;
}


/* ==================================================
 * Crescentia
 * ================================================== */

interior b32
_tabula_dispersa_crescere (
    OfficinaTabulaDispersa* tabula)
{
    Slotus* sloti_veteres;
       i32  capacitas_vetus;
       i32  i;

    sloti_veteres    = tabula->sloti;
    capacitas_vetus  = tabula->capacitas;

    tabula->capacitas       = capacitas_vetus * II;
    tabula->capacitas_mask  = tabula->capacitas - I;

    tabula->sloti = (Slotus*)officina_piscina_allocare(
        tabula->piscina,
        tabula->capacitas * magnitudo(Slotus));

    si (!tabula->sloti)
    {
        tabula->sloti           = sloti_veteres;
        tabula->capacitas       = capacitas_vetus;
        tabula->capacitas_mask  = tabula->capacitas - I;
        redde FALSUM;
    }

    per (i = ZEPHYRUM; i < tabula->capacitas; i++)
    {
        tabula->sloti[i].status = SLOT_VACUUM;
    }

    tabula->numerus              = ZEPHYRUM;
    tabula->numerus_deletorum    = ZEPHYRUM;
    tabula->collisiones_totales  = ZEPHYRUM;
    tabula->distantia_maxima     = ZEPHYRUM;

    /* REPOSITIO PER FRIATUM SERVATUM (budget B1 C4, 2026-10-28):
     * olim tabula_dispersa_inserere per slotum veterem - friatio
     * iterum (functio per indicem), factor oneris, comparationes
     * clavium (37-41% insertionis totius in profilis silvae erat
     * crescentia). Tabula nova claves DISTINCTAS et nullos tumulos
     * habet: inserere solum ab friato & larva per slotos occupatos ad
     * vacuum primum ambulat (collisiones et distantia numeratae) -
     * idem hic sine friatione et comparatione. Slotus idem electus,
     * ergo ordo iterationis et statistica octetim eadem (probatum:
     * CC M insertiones cum deletionibus, CLXXIV M lineae eaedem). */
    per (i = ZEPHYRUM; i < capacitas_vetus; i++)
    {
        i32 positus;
        i32 distantia;

        si (sloti_veteres[i].status != SLOT_OCCUPATUM)
        {
            perge;
        }
        positus =
            sloti_veteres[i].hash_cachatum & tabula->capacitas_mask;
        distantia = ZEPHYRUM;
        dum (tabula->sloti[positus].status != SLOT_VACUUM)
        {
            tabula->collisiones_totales++;
            positus = (positus + I) & tabula->capacitas_mask;
            distantia++;
            si (distantia > tabula->distantia_maxima)
            {
                tabula->distantia_maxima = distantia;
            }
        }
        tabula->sloti[positus] = sloti_veteres[i];
        tabula->numerus++;
    }

    redde VERUM;
}


/* ==================================================
 * Creatio
 * ================================================== */

static OfficinaTabulaDispersa*
officina_tabula_dispersa_creare (
             OfficinaPiscina* piscina,
                 i32  capacitas_initialis,
       TabulaFriatio  friatio,
    TabulaComparatio  comparatio)
{
    OfficinaTabulaDispersa* tabula;
               i32  capacitas;
               i32  i;

    si (!piscina || !friatio || !comparatio)
    {
        redde NIHIL;
    }

    capacitas = _proxima_potentia_2(capacitas_initialis);
    si (capacitas < XVI) capacitas = XVI;

    tabula = (OfficinaTabulaDispersa*)officina_piscina_allocare(
                                piscina,
                                magnitudo(OfficinaTabulaDispersa));
    si (!tabula) redde NIHIL;

    tabula->sloti = (Slotus*)officina_piscina_allocare(
                                piscina,
                                capacitas * magnitudo(Slotus));
    si (!tabula->sloti) redde NIHIL;

    per (i = ZEPHYRUM; i < capacitas; i++)
    {
        tabula->sloti[i].status          = SLOT_VACUUM;
        tabula->sloti[i].clavis.mensura  = ZEPHYRUM;
        tabula->sloti[i].clavis.datum    = NIHIL;
        tabula->sloti[i].valor           = NIHIL;
        tabula->sloti[i].hash_cachatum   = ZEPHYRUM;
    }

    tabula->capacitas                 = capacitas;
    tabula->capacitas_mask            = capacitas - I;
    tabula->numerus                   = ZEPHYRUM;
    tabula->numerus_deletorum         = ZEPHYRUM;
    tabula->piscina                   = piscina;
    tabula->comparatio                = comparatio;
    tabula->friatio                   = friatio;
    tabula->factor_maximus            = 0.75f;
    tabula->factor_deletorum_maximus  = 0.25f;
    tabula->collisiones_totales       = ZEPHYRUM;
    tabula->distantia_maxima          = ZEPHYRUM;

    redde tabula;
}

static OfficinaTabulaDispersa*
officina_tabula_dispersa_creare_chorda (
    OfficinaPiscina* piscina,
        i32  capacitas_initialis)
{
    redde officina_tabula_dispersa_creare(
        piscina,
        capacitas_initialis,
        officina_tabula_friare_fnv1a,
        (TabulaComparatio)officina_chorda_comparare);
}


/* ==================================================
 * Insertio
 * ================================================== */

static b32
officina_tabula_dispersa_inserere (
    OfficinaTabulaDispersa* tabula,
            OfficinaChorda  clavis,
            vacuum* valor)
{
    i32 friatum;
    i32 positus;
    b32 inventum;

    si (!tabula || clavis.mensura == ZEPHYRUM)
    {
        redde FALSUM;
    }

    /* Confer factores oneris */
    si (   officina_tabula_dispersa_factor_oneris(tabula)
        > tabula->factor_maximus
        || officina_tabula_dispersa_factor_deletorum(tabula)
            > tabula->factor_deletorum_maximus)
    {
        si (!_tabula_dispersa_crescere(tabula))
        {
            redde FALSUM;
        }
    }

    friatum = tabula->friatio(clavis);
    positus = _invenire_slotum(tabula, clavis, friatum, &inventum);

    si (inventum)
    {
        /* Renovatio existentis */
        tabula->sloti[positus].valor = valor;
        redde VERUM;
    }

    /* Insertio nova */
    si (tabula->sloti[positus].status == SLOT_DELETUM)
    {
        tabula->numerus_deletorum--;
    }

    tabula->sloti[positus].clavis         = clavis;
    tabula->sloti[positus].valor          = valor;
    tabula->sloti[positus].hash_cachatum  = friatum;
    tabula->sloti[positus].status         = SLOT_OCCUPATUM;
    tabula->numerus++;

    redde VERUM;
}


/* ==================================================
 * Quaestio
 * ================================================== */

static b32
officina_tabula_dispersa_invenire (
    OfficinaTabulaDispersa*  tabula,
            OfficinaChorda   clavis,
            vacuum** valor_out)
{
    i32 friatum;
    i32 positus;
    b32 inventum;

    si (!tabula || clavis.mensura == ZEPHYRUM)
    {
        redde FALSUM;
    }

    friatum = tabula->friatio(clavis);
    positus = _invenire_slotum(tabula, clavis, friatum, &inventum);

    si (inventum)
    {
        si (valor_out)
        {
            *valor_out = tabula->sloti[positus].valor;
        }
        redde VERUM;
    }

    redde FALSUM;
}


/* ==================================================
 * Statisticae
 * ================================================== */

static f32
officina_tabula_dispersa_factor_oneris (
    OfficinaTabulaDispersa* tabula)
{
    si (!tabula || tabula->capacitas == ZEPHYRUM)
    {
        redde 0.0f;
    }
    redde (f32)tabula->numerus / (f32)tabula->capacitas;
}

static f32
officina_tabula_dispersa_factor_deletorum (
    OfficinaTabulaDispersa* tabula)
{
    si (!tabula || tabula->capacitas == ZEPHYRUM)
    {
        redde 0.0f;
    }
    redde (f32)tabula->numerus_deletorum / (f32)tabula->capacitas;
}

/* ================= ex lib/xar.c ================= */


/* ========================================================================
 * STRUCTURAE INTERNAE
 * ======================================================================== */

/* XarLocatio - Locatio elementi in structura segmentata (interior)
 */
nomen structura XarLocatio {
       i32  index_segmenti;         /* Quis segmentum? */
       i32  offset_in_segmento;     /* Ubi in segmento? */
       i32  magnitudo_segmenti;     /* Quam magnus? */
    vacuum* basis_segmenti;         /* Initium segmenti */
} XarLocatio;


/* ========================================================================
 * CONSTANTAE INTERNAE
 * ======================================================================== */

/* Factor duplicandi pro crescentia segmentorum */
#define XAR_FACTOR_DUPLICANDI  II


/* ========================================================================
 * FUNCTIONES AUXILIARES
 * ======================================================================== */

/* Computare Magnitudinem Segmenti
 * "Computare magnitudinem segmenti usans formam conservatam"
 *
 * Notitia clavis: duo prima segmenta eadem magnitudo, deinde duplicatio
 * "Regula duplicandi"
 */
interior i32
computare_magnitudinem_segmenti (
    constans OfficinaXar* xar,
             i32  index_segmenti)
{
    i32 shift_amount;

    si (index_segmenti <= I)
    {
        /* Duo prima segmenta: eadem magnitudo */
        redde xar->magnitudo_primi;
    }

    shift_amount = index_segmenti - I;

    /* Impossibilis cum indices i32 validi
	 * Cum magnitudo_primi = XVI et indices i32 (max ~2^31),
	 * numquam opus est plus quam ~27-30 segmenta.
	 * Si hic pervenis, corruptio structurae vel error gravis.
	 */
    si (shift_amount >= XXX)
    {
        imprimere("FRACTA: xar segmentum nimis altum: %d\n",
            index_segmenti);
        imprimere("        (impossibilis cum indices i32 - corruptio?)\n");
        exire(I);
    }

    /* Segmenta sequentia: duplicant */
    redde xar->magnitudo_primi << shift_amount;
}

/* Refusio nominata: tabula segmentorum exhausta (RP 7.obj.1 - finis
 * nominatus, non truncatio tacita). xar_addere NIHIL reddit. */
interior vacuum
_refusio_segmentorum (
    constans OfficinaXar* xar)
{
    fprintf(stderr, "xar: tabula segmentorum exhausta (%u segmenta,"
        " %u elementa) - xar_creare_magnum pro tabula LXIV\n",
        xar->segmenta_maxima, xar->numerus_elementorum);
}

/* Segmentum k legere: NIHIL ultra tabulam currentem (segmenta duo
 * prima inscripta; tabula plena pigre - TABULA CRESCENS, xar.h) */
interior vacuum*
_segmentum (
    constans OfficinaXar* xar,
             i32  k)
{
    redde k < xar->mensura_tabulae ? xar->segmenta[k] : NIHIL;
}

/* Tabulam plenam (segmenta_maxima) ex piscina facere, segmentis
 * inscriptis translatis - semel, cum segmentum ultra INLINEA petitur.
 * FALSUM = allocatio fracta (fines ipsos vocans iam probavit). */
interior b32
_tabulam_crescere (
    OfficinaXar* xar)
{
      vacuum** tabula;
         i32   i;

    tabula = (vacuum**)officina_piscina_allocare_ordinatum(xar->piscina,
        (memoriae_index)xar->segmenta_maxima * magnitudo(vacuum*),
        VIII);
    si (!tabula)
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < xar->segmenta_maxima; i++)
    {
        tabula[i] = i < xar->mensura_tabulae ? xar->segmenta[i] : NIHIL;
    }
    xar->segmenta         = tabula;
    xar->mensura_tabulae  = xar->segmenta_maxima;
    redde VERUM;
}

/* Allocare Segmentum
 * "Partem allocare"
 *
 * Redde: VERUM si successus, FALSUM si error
 */
interior b32
allocare_segmentum (
    OfficinaXar* xar,
    i32  index_segmenti)
{
               i32  magnitudo_segmenti;
    memoriae_index  magnitudo_memoriae;
            vacuum* memoria;

    si (index_segmenti >= xar->segmenta_maxima)
    {
        _refusio_segmentorum(xar);
        redde FALSUM;  /* Nimis multa segmenta! */
    }

    si (   index_segmenti >= xar->mensura_tabulae
        && !_tabulam_crescere(xar))
    {
        redde FALSUM;  /* Allocatio tabulae fracta */
    }

    si (xar->segmenta[index_segmenti])
    {
        redde VERUM;  /* Iam allocatus */
    }

    /* Computare magnitudinem segmenti */
    magnitudo_segmenti = computare_magnitudinem_segmenti(xar,
        index_segmenti);
    magnitudo_memoriae =
        (memoriae_index)magnitudo_segmenti * xar->magnitudo_elementi;

    /* Allocare ex piscina */
    memoria = officina_piscina_allocare(xar->piscina, magnitudo_memoriae);
    si (!memoria)
    {
        redde FALSUM;  /* Allocatio fracta */
    }

    /* Zephyrum memoriam si vexillum non ponit */
    si (!(xar->vexilla & XAR_VEXILLUM_SINE_ZEPHYRUM))
    {
        memset(memoria, ZEPHYRUM, magnitudo_memoriae);
    }

    /* Renovare statum xar */
    xar->segmenta[index_segmenti] = memoria;
    si (index_segmenti >= xar->numerus_segmentorum)
    {
        xar->numerus_segmentorum = index_segmenti + I;
    }
    /* Incrementaliter renovare capacitatem - O(1) non O(n) */
    xar->capacitas_totalis += magnitudo_segmenti;

    redde VERUM;
}

/* Genesis: caput solum, segmenta duo prima in eo inscripta; tabula
 * plena (segmenta_maxima, fines) pigre ex piscina - TABULA CRESCENS. */
interior OfficinaXar*
_creare (
    OfficinaPiscina* piscina,
        i32  magnitudo_elementi,
        i32  magnitudo_primi,
        i32  vexilla,
        i32  segmenta_maxima)
{
               OfficinaXar* xar;
    memoriae_index  mensura;
               i32  i;

    si (!piscina || magnitudo_elementi == ZEPHYRUM)
    {
        redde NIHIL;
    }
    mensura  = magnitudo(OfficinaXar);
    xar      = (OfficinaXar*)officina_piscina_allocare_ordinatum(piscina, mensura, VIII);
    si (!xar)
    {
        redde NIHIL;
    }
    xar->numerus_elementorum  = ZEPHYRUM;
    xar->magnitudo_elementi   = magnitudo_elementi;
    xar->magnitudo_primi     = magnitudo_primi ? magnitudo_primi
                                               : XAR_PRIMUS_SEGMENTUM;
    xar->numerus_segmentorum  = ZEPHYRUM;
    xar->capacitas_totalis    = ZEPHYRUM;
    xar->vexilla              = vexilla;
    xar->segmenta_maxima      = segmenta_maxima;
    xar->mensura_tabulae      = XAR_SEGMENTA_INLINEA;
    xar->piscina              = piscina;
    xar->segmenta             = xar->segmenta_inlinea;
    per (i = ZEPHYRUM; i < XAR_SEGMENTA_INLINEA; i++)
    {
        xar->segmenta_inlinea[i] = NIHIL;
    }
    redde xar;
}


/* ========================================================================
 * FUNCTIONES CREATIONIS
 * ======================================================================== */

/* Xar Creare */
static OfficinaXar*
officina_xar_creare (
    OfficinaPiscina* piscina,
        i32  magnitudo_elementi)
{
    redde officina_xar_creare_cum_vexillis(piscina,
                                   magnitudo_elementi,
                                   XAR_PRIMUS_SEGMENTUM,
                                   XAR_VEXILLUM_ORDINARIUS);
}

/* Xar Creare Cum Vexillis
 * "Genesis tabulae exponentialis - cum omnibus optionibus"
 */
static OfficinaXar*
officina_xar_creare_cum_vexillis (
    OfficinaPiscina* piscina,
        i32  magnitudo_elementi,
        i32  magnitudo_primi,
        i32  vexilla)
{
    redde _creare(piscina, magnitudo_elementi, magnitudo_primi, vexilla,
                  XAR_SEGMENTA_ORDINARIA);
}

/* Bitum summum per instructionem UNAM (clz) ubi compilator eam praebet,
 * aliter scansio C89 infra (eadem responsa; q > 0 semper). xar_mensura
 * 2026-10-15: scansio ~XV instructiones in omni xar_obtinere, catena
 * dependens - clz seriatim 3.0 -> 2.2 ns, temere 2.6 -> 1.5 ns.
 * -DXAR_SINE_INTRINSECIS viam C89 cogit (probatio eius in clang). */
#if (defined(__clang__) || defined(__GNUC__)) \
    && !defined(XAR_SINE_INTRINSECIS)
#define XAR_BITUM_SUMMUM(q) \
    ((i32)(XXXI - (i32)__builtin_clz((insignatus integer)(q))))
#else
/* Bitum summum positum (0-basatum) numeri positivi: scansio binaria
 * quinque graduum (C89 sine intrinsecis). Pro xar_locare: segmentum k
 * >= II indices [primum x 2^(k-1), primum x 2^k) tenet, ergo cum
 * q = index / primum, k = bitum_summum(q) + I - tempore constanti,
 * non gyro duplicandi (XVI% foliorum profili in lib/stml.c, 2026-09-02). */
interior i32
_bitum_summum (
    i32 q)
{
    i32 k = ZEPHYRUM;

    si (q >> XVI)
    { k += XVI; q >>= XVI;
    }
    si (q >> VIII)
    { k += VIII; q >>= VIII;
    }
    si (q >> IV)
    { k += IV;   q >>= IV;
    }
    si (q >> II)
    { k += II;   q >>= II;
    }
    si (q >> I)
    { k += I;
    }
    redde k;
}

#define XAR_BITUM_SUMMUM(q) _bitum_summum(q)
#endif


/* ========================================================================
 * LOCATIO ET ACCESSUS
 * ======================================================================== */

/* Xar Locare - Algorithmus O(1)! (interior)
 * "Invenire locum indicis"
 *
 * ALGORITHMUS:
 * 1. Via rapida pro primis duobus segmentis (computatio directa)
 * 2. Quaestio exponentia pro ceteris (sine circulatio per omnia segmenta)
 */
interior b32
officina_xar_locare (
    constans     OfficinaXar* xar,
                 i32  index,
          XarLocatio* locatio)
{
    i32 index_segmenti;
    i32 magnitudo_segmenti;
    i32 index_adiustus;

    si (!xar || !locatio)
    {
        redde FALSUM;
    }

    /* Segmentum primum: via rapida */
    si (index < xar->magnitudo_primi)
    {
        locatio->index_segmenti      = ZEPHYRUM;
        locatio->offset_in_segmento  = index;
        locatio->magnitudo_segmenti  = xar->magnitudo_primi;
        locatio->basis_segmenti      = xar->segmenta[ZEPHYRUM];
        redde VERUM;
    }

    /* PRIMUM POTENTIA BINARIA (ordinarium: IV, et omnes vocantes domus
     * I/IV/VIII/XVI): primum = 2^p, h = bitum_summum(index) ->
     * segmentum h - p + I, magnitudo 2^h, offset index - 2^h - sine
     * divisione (segmentum I quoque: h = p). Primum aliud (probatio
     * finium III, VII) per formam divisionis infra - mores exacti. */
    si ((xar->magnitudo_primi & (xar->magnitudo_primi - I)) == ZEPHYRUM)
    {
        i32 h = XAR_BITUM_SUMMUM(index);

        index_segmenti      = h - XAR_BITUM_SUMMUM(xar->magnitudo_primi)
                            + I;
        magnitudo_segmenti  = (i32)I << h;
        index_adiustus      = index - magnitudo_segmenti;
        si (index_segmenti >= xar->segmenta_maxima)
        {
            redde FALSUM;
        }
        locatio->index_segmenti      = index_segmenti;
        locatio->offset_in_segmento  = index_adiustus;
        locatio->magnitudo_segmenti  = magnitudo_segmenti;
        locatio->basis_segmenti      = _segmentum(xar, index_segmenti);
        redde VERUM;
    }

    /* Computatio directa pro segmentis exponentialibus
	 *
	 * Usans manipulationem bitorum pro quaestio exponentia
	 */
    /* Forma clausa (2026-09-02, olim gyrus duplicandi): q = index /
     * primum; segmentum = bitum_summum(q) + I; magnitudo = primum <<
     * bitum; offset = index - magnitudo. Eaedem fines ac gyrus (probatio
     * xar: numerus segmentorum et capacitas per fines contra
     * referentiam). */
    {
        i32 q = index / xar->magnitudo_primi;
        i32 b = XAR_BITUM_SUMMUM(q);

        index_segmenti      = b + I;
        magnitudo_segmenti  = xar->magnitudo_primi << b;
        index_adiustus      = index - magnitudo_segmenti;
    }

    si (index_segmenti >= xar->segmenta_maxima)
    {
        redde FALSUM;  /* Index nimis magnus (vocator additionis clamat) */
    }

    locatio->index_segmenti      = index_segmenti;
    locatio->offset_in_segmento  = index_adiustus;
    locatio->magnitudo_segmenti  = magnitudo_segmenti;
    locatio->basis_segmenti      = _segmentum(xar, index_segmenti);

    redde VERUM;
}

/* Xar Obtinere
 * "Obtinere elementum"
 */
vacuum*
officina_xar_obtinere (
    constans OfficinaXar* xar,
             i32  index)
{
    XarLocatio  locatio;
            i8* basis;

    si (!xar || index >= xar->numerus_elementorum)
    {
        redde NIHIL;
    }

    si (!officina_xar_locare(xar, index, &locatio))
    {
        redde NIHIL;
    }

    si (!locatio.basis_segmenti)
    {
        redde NIHIL;  /* Segmentum non allocatus */
    }

    /* Computare locum elementi
	 */
    basis = (i8*)locatio.basis_segmenti;
    redde basis
        + (locatio.offset_in_segmento * xar->magnitudo_elementi);
}

/* Xar Obtinere Signatum
 * "Pro iterationibus cum decrementis"
 */
vacuum*
officina_xar_obtinere_s (
    constans OfficinaXar* xar,
             s32  index)
{
    si (index < ZEPHYRUM)
    {
        redde NIHIL;
    }
    redde officina_xar_obtinere(xar, (i32)index);
}


/* ========================================================================
 * ADDITIO
 * ======================================================================== */

/* Xar Addere
 * "Addere ad finem"
 */
static vacuum*
officina_xar_addere (
    OfficinaXar* xar)
{
    XarLocatio  locatio;
           i32  index_novus;
            i8* basis;

    si (!xar)
    {
        redde NIHIL;
    }

    index_novus = xar->numerus_elementorum;

    /* Invenire ubi elementum novum ibit */
    si (!officina_xar_locare(xar, index_novus, &locatio))
    {
        _refusio_segmentorum(xar);
        redde NIHIL;
    }

    /* Assecurare segmentum existit */
    si (!_segmentum(xar, locatio.index_segmenti))
    {
        si (!allocare_segmentum(xar, locatio.index_segmenti))
        {
            redde NIHIL;  /* Allocatio fracta */
        }
        /* Renovare locationem cum segmento novo */
        locatio.basis_segmenti = xar->segmenta[locatio.index_segmenti];
    }

    /* Incrementare numerum */
    xar->numerus_elementorum++;

    /* Reddere indicem ad elementum novum */
    basis = (i8*)locatio.basis_segmenti;
    redde basis
        + (locatio.offset_in_segmento * xar->magnitudo_elementi);
}


/* ========================================================================
 * UTILITAS
 * ======================================================================== */

/* Xar Numerus */
i32
officina_xar_numerus (
    constans OfficinaXar* xar)
{
    redde xar ? xar->numerus_elementorum : ZEPHYRUM;
}

/* Xar Truncare */
static vacuum
officina_xar_truncare (
    OfficinaXar* xar,
    i32  numerus_novus)
{
    si (xar && numerus_novus < xar->numerus_elementorum)
    {
        xar->numerus_elementorum = numerus_novus;
    }
}

/* Xar Copiare Ad Tabulam */
static i32
officina_xar_copiare_ad_tabulam (
    constans OfficinaXar* xar,
          vacuum* destinatio,
             i32  initium,
             i32  numerus)
{
        i8* destinatio_bytes;
       i32  i;
    vacuum* src;

    destinatio_bytes = (i8*)destinatio;

    per (i = ZEPHYRUM; i < numerus; i++)
    {
        src = officina_xar_obtinere(xar, initium + i);
        si (!src)
        {
            redde i;  /* Reddere numerum copiatum cum successu */
        }
        memcpy(
            destinatio_bytes + (i * xar->magnitudo_elementi),
            src,
            xar->magnitudo_elementi);
    }

    redde numerus;
}


/* ========================================================================
 * REMOTIO
 * ======================================================================== */

/* Xar Removere Ultimum
 * "Removere ultimum - O(1)"
 */
static b32
officina_xar_removere_ultimum (
    OfficinaXar* xar)
{
    si (!xar || xar->numerus_elementorum == ZEPHYRUM)
    {
        redde FALSUM;
    }

    xar->numerus_elementorum--;
    redde VERUM;
}

/* Xar Removere Cum Ultimo
 * "Swap-remove - O(1)"
 */
static b32
officina_xar_removere_cum_ultimo (
    OfficinaXar* xar,
    i32  index)
{
    vacuum* elementum_ad_remotionem;
    vacuum* elementum_ultimum;
       i32  index_ultimus;

    si (!xar || xar->numerus_elementorum == ZEPHYRUM)
    {
        redde FALSUM;
    }

    si (index >= xar->numerus_elementorum)
    {
        redde FALSUM;
    }

    index_ultimus = xar->numerus_elementorum - I;

    /* Si index est ultimus, simpliciter removere */
    si (index == index_ultimus)
    {
        xar->numerus_elementorum--;
        redde VERUM;
    }

    /* Mutare cum ultimo et removere ultimum */
    elementum_ad_remotionem  = officina_xar_obtinere(xar, index);
    elementum_ultimum        = officina_xar_obtinere(xar, index_ultimus);

    si (!elementum_ad_remotionem || !elementum_ultimum)
    {
        redde FALSUM;
    }

    /* Copiare ultimum ad positionem remotionis */
    memcpy(elementum_ad_remotionem, elementum_ultimum,
        xar->magnitudo_elementi);

    /* Decrementare numerum */
    xar->numerus_elementorum--;

    redde VERUM;
}

/* ================= ex lib/lectiones.c ================= */


hic_manens  integer  _descriptor = -I;
hic_manens character _via_aperta[IV * MXXIV];

/* MEMORIA LINEARUM (budget B2 I2): fabrica librum ut COPIAM legit
 * (ordine primo); processus eandem lineam saepe iterum scribebat
 * (aedilis per fontem: 1348 lineae / 724 unicae; capita systematis
 * contra omnes radices). Tabula directe mappata (FNV-1a lineae ->
 * locus): linea iam scripta in loco suo -> write() omittitur.
 * Collisio solum rescribit, numquam lineam novam amittit. Vacatur cum
 * descriptor clauditur aut reaperitur (liber absens aut alius). Post
 * fork filius tabulam heredat - recte: quod pater notavit in
 * descriptorem communem O_APPEND scriptum est. libc sola (lectiones
 * sine dependentiis domus). LECTIONES_MEMORIA_LOCI (potentia binaria,
 * ordinarie 16384): probationes collisiones cogunt. */
#define LECTIONES_LOCI_ORDINARII 16384UL

hic_manens      character** _memoria         = NIHIL;
hic_manens insignatus longus _memoria_loci  = 0UL;

interior vacuum
_memoriam_vacare (vacuum)
{
    insignatus longus k;

    si (_memoria == NIHIL)
    {
        redde;
    }
    per (k = 0UL; k < _memoria_loci; k++)
    {
        free(_memoria[k]);
    }
    /* tabula tota: proxima allocatio LECTIONES_MEMORIA_LOCI iterum
     * legit (probationes in filio collisiones cogunt) */
    free(_memoria);
    _memoria       = NIHIL;
    _memoria_loci  = 0UL;
}

/* VERUM si linea (n octeti) iam scripta est; aliter notatur (VERUM
 * numquam pro linea nova) */
interior b32
_linea_iam_scripta (
     constans character* linea,
         memoriae_index  n)
{
    insignatus longus  h;
       memoriae_index  k;
            character* copia;

    si (_memoria == NIHIL)
    {
        constans character* loci = getenv("LECTIONES_MEMORIA_LOCI");

        _memoria_loci = (loci != NIHIL && loci[0] != '\0')
            ? strtoul(loci, NIHIL, 10) : LECTIONES_LOCI_ORDINARII;
        si (   _memoria_loci                           == 0UL
            || (_memoria_loci & (_memoria_loci - 1UL)) != 0UL)
        {
            _memoria_loci = LECTIONES_LOCI_ORDINARII;
        }
        _memoria = (character**)calloc((memoriae_index)_memoria_loci,
            magnitudo(character*));
        si (_memoria == NIHIL)
        {
            redde FALSUM;
        }
    }
    h = 2166136261UL;
    per (k = 0; k < n; k++)
    {
        h ^= (insignatus longus)(insignatus character)linea[k];
        h = (h * 16777619UL) & 0xFFFFFFFFUL;
    }
    h &= _memoria_loci - 1UL;
    si (   _memoria[h] != NIHIL && strlen(_memoria[h]) == n
        && memcmp(_memoria[h], linea, n) == 0)
    {
        redde VERUM;
    }
    copia = (character*)malloc(n + 1);
    si (copia != NIHIL)
    {
        memcpy(copia, linea, n);
        copia[n] = '\0';
        free(_memoria[h]);
        _memoria[h] = copia;
    }
    redde FALSUM;
}

interior character
_littera (
    LectioGenus genus)
{
    commutatio (genus)
    {
        casus LECTIO_LEGIT:       redde 'L';
        casus LECTIO_ABSENS:      redde 'A';
        casus LECTIO_EXSTAT:      redde 'X';
        casus LECTIO_ENUMERAVIT:  redde 'D';
        casus LECTIO_SCRIPSIT:    redde 'S';
        casus LECTIO_AMBITUS:     redde 'E';
        casus LECTIO_EXSECUTIO:   redde 'P';
    }
    redde '?';
}

interior vacuum
_lectionem_notare (
                 LectioGenus  genus,
          constans character* via)
{
    constans character* liber;
             character  linea[IV * MXXIV + IV];
        memoriae_index  mensura_viae;

    liber = getenv("FABRICA_LECTIONES");
    si (liber == NIHIL || liber[0] == '\0')
    {
        /* absens = CLAUSUM: descriptor servatus plagulam interea
         * deletam (eadem via, inodus alius) scriberet - probatio III
         * lineas omnes ita amisit */
        si (_descriptor >= 0)
        {
            (vacuum)close(_descriptor);
            _descriptor = -I;
            _memoriam_vacare();
        }
        redde;
    }
    si (via == NIHIL)
    {
        redde;
    }
    si (_descriptor < 0 || strcmp(liber, _via_aperta) != 0)
    {
        si (_descriptor >= 0)
        {
            (vacuum)close(_descriptor);
            _descriptor = -I;
        }
        _memoriam_vacare();
        si (strlen(liber) >= magnitudo(_via_aperta))
        {
            redde;
        }
        /* CLOEXEC: programma exsecutum (alienum quoque) descriptorem
         * libri non hereditat; filii sine exec (fork) eum
         * communicant */
        /* <tolera codex="CANALIS_PRAETERITUS" (>canalis ipse
         * liber lectionum ipse (se ipsum non notat) */
        _descriptor = open(liber, O_WRONLY | O_APPEND | O_CREAT
            | O_CLOEXEC, 0644);
        si (_descriptor < 0)
        {
            redde;
        }
        strcpy(_via_aperta, liber);
    }
    mensura_viae = strlen(via);
    si (mensura_viae + IV > magnitudo(linea))
    {
        redde;   /* linea numquam scinditur */
    }
    linea[0] = _littera(genus);
    linea[I] = '\t';
    memcpy(linea + II, via, mensura_viae);
    linea[II + mensura_viae] = '\n';
    si (_linea_iam_scripta(linea, mensura_viae + III))
    {
        redde;
    }
    {
        /* optima conatio: defectus hic tractari nequit. Valor ad
         * variabilem, non (vacuum) solum: glibc cum _FORTIFY_SOURCE
         * write() warn_unused_result notat, quod gcc mittendo in
         * vacuum NON tacet (hospitium v3 T9) */
        ssize_t scripta = write(_descriptor, linea, mensura_viae + III);

        (vacuum)scripta;
    }
}

/* errno SERVATUR: notatio vocantem numquam mutat - vocatores errno post
 * vocationem crudam legunt (machinula officinae errno hospiti reddit,
 * filum _filum_error_ponere); liber apertus aut appendens errno
 * mutare posset (2026-10-27) */
static vacuum
lectiones_notare (
                 LectioGenus  genus,
          constans character* via)
{
    integer servatum = errno;

    _lectionem_notare(genus, via);
    errno = servatum;
}

/* via machinae (/dev/): non ingressus */
interior b32
_machina_est (
    constans character* via)
{
    redde via != NIHIL && strncmp(via, "/dev/", V) == ZEPHYRUM;
}

static FILE*
lectiones_fopen (
    constans character* via,
    constans character* modus)
{
     /* <tolera codex="CANALIS_PRAETERITUS" (>canalis ipse
      * lectiones_fopen notat SCRIPSIT */
     FILE* f = fopen(via, modus);
      b32  lectio;

    si (via == NIHIL || modus == NIHIL || _machina_est(via))
    {
        redde f;
    }
    lectio = modus[ZEPHYRUM] == 'r' && strchr(modus, '+') == NIHIL;
    si (lectio)
    {
        lectiones_notare(f != NIHIL ? LECTIO_LEGIT : LECTIO_ABSENS,
            via);
    }
    alioquin si (f != NIHIL)
    {
        lectiones_notare(LECTIO_SCRIPSIT, via);
    }
    redde f;
}

static integer
lectiones_stat (
    constans character* via,
       structura stat* status)
{
    /* <tolera codex="CANALIS_PRAETERITUS" (>canalis ipse
     * lectiones_stat notat EXSTAT/ABSENS */
    integer r = stat(via, status);

    si (via != NIHIL && !_machina_est(via))
    {
        lectiones_notare(r == ZEPHYRUM ? LECTIO_EXSTAT : LECTIO_ABSENS,
            via);
    }
    redde r;
}

/* ================= ex lib/codificator_a64.c ================= */


    /* ==================================================
     * Adiumenta
     * ================================================== */

interior b32
_registrum (
    s32 r)
{
    redde r >= ZEPHYRUM && r <= XXXI;
}

/* registra rd, rn, rm (si adhibentur) */
interior b32
_registra (
    constans CodificatorA64Instructio* i,
                                  b32  cum_rd,
                                  b32  cum_rn,
                                  b32  cum_rm)
{
    si (cum_rd && !_registrum(i->rd))
    {
        redde FALSUM;
    }
    si (cum_rn && !_registrum(i->rn))
    {
        redde FALSUM;
    }
    si (cum_rm && !_registrum(i->rm))
    {
        redde FALSUM;
    }
    redde VERUM;
}

interior b32
_latitudo_integra (
    s32 latitudo)
{
    redde latitudo == XXXII || latitudo == LXIV;
}

/* bit sf (XXXI) aut typus FP (XXII..XXIII) */
interior i32
_sf (
    s32 latitudo)
{
    redde (latitudo == LXIV) ? 0x80000000 : ZEPHYRUM;
}

interior i32
_typus_fp (
    s32 latitudo)
{
    redde (latitudo == LXIV) ? 0x00400000 : ZEPHYRUM;
}

interior i32
_r (
    s32 r,
    s32 locus)
{
    redde (i32)r << locus;
}

/* log2 octetorum (I, II, IV, VIII) aut -I */
interior s32
_scala (
    s32 octeti)
{
    commutatio (octeti)
    {
        casus I:    redde ZEPHYRUM;
        casus II:   redde I;
        casus IV:   redde II;
        casus VIII: redde III;
        ordinarius: redde -I;
    }
}

/* distantia in octetis -> campus verborum signatus 'bita' latus */
interior b32
_saltus (
    s64  distantia,
    s32  bita,
    i32* campus)
{
    s64 verba;
    s64 limes;

    si ((distantia & III) != ZEPHYRUM)
    {
        redde FALSUM;
    }
    verba = distantia / IV;
    limes = (s64)I << (bita - I);
    si (verba < -limes || verba >= limes)
    {
        redde FALSUM;
    }
    *campus = (i32)((i64)verba & (((i64)I << bita) - (i64)I));
    redde VERUM;
}


    /* ==================================================
     * Formae per genus
     * ================================================== */

/* ADD/SUB/SUBS immediatum */
interior b32
_arithmetica_immediata (
    constans CodificatorA64Instructio* i,
                                  i32  basis,
                                  i32* verbum)
{
    si (   !_latitudo_integra(i->latitudo)
        || !_registra(i, VERUM, VERUM, FALSUM)
        || i->immediatum < ZEPHYRUM || i->immediatum > 0xFFF
        || (i->translatio != ZEPHYRUM && i->translatio != XII))
    {
        redde FALSUM;
    }
    *verbum = basis | _sf(i->latitudo)
        | ((i->translatio == XII) ? 0x00400000 : ZEPHYRUM)
        | ((i32)i->immediatum << X) | _r(i->rn, V) | _r(i->rd, 0);
    redde VERUM;
}

/* registrum translatum (LSL): ADD/SUB/ADDS/SUBS/AND/ORR/EOR/ORN */
interior b32
_registrum_translatum (
    constans CodificatorA64Instructio* i,
                                  i32  basis,
                                  i32* verbum)
{
    si (   !_latitudo_integra(i->latitudo)
        || !_registra(i, VERUM, VERUM, VERUM)
        || i->translatio < ZEPHYRUM || i->translatio >= i->latitudo)
    {
        redde FALSUM;
    }
    *verbum = basis | _sf(i->latitudo) | _r(i->rm, XVI)
        | _r(i->translatio, X) | _r(i->rn, V) | _r(i->rd, 0);
    redde VERUM;
}

/* AND/ORR/EOR immediatum (bitmask) */
interior b32
_logica_immediata (
    constans CodificatorA64Instructio* i,
                                  i32  basis,
                                  i32* verbum)
{
    i32 triplex;

    si (   !_latitudo_integra(i->latitudo)
        || !_registra(i, VERUM, VERUM, FALSUM)
        || !codificator_a64_bitmask((i64)i->immediatum, i->latitudo,
                &triplex))
    {
        redde FALSUM;
    }
    *verbum = basis | _sf(i->latitudo) | (triplex << X)
        | _r(i->rn, V) | _r(i->rd, 0);
    redde VERUM;
}

/* tres registra sine immediato: LSLV/LSRV/ASRV/SDIV/UDIV */
interior b32
_tres_registra (
    constans CodificatorA64Instructio* i,
                                  i32  basis,
                                  i32* verbum)
{
    si (   !_latitudo_integra(i->latitudo)
        || !_registra(i, VERUM, VERUM, VERUM))
    {
        redde FALSUM;
    }
    *verbum = basis | _sf(i->latitudo) | _r(i->rm, XVI)
        | _r(i->rn, V) | _r(i->rd, 0);
    redde VERUM;
}

/* UBFM/SBFM: immediatum = immr, translatio = imms; N = sf */
interior b32
_campus_bitorum (
    constans CodificatorA64Instructio* i,
                                  i32  basis,
                                  i32* verbum)
{
    si (   !_latitudo_integra(i->latitudo)
        || !_registra(i, VERUM, VERUM, FALSUM)
        || i->immediatum < ZEPHYRUM
        || i->immediatum >= (s64)i->latitudo
        || i->translatio < ZEPHYRUM || i->translatio >= i->latitudo)
    {
        redde FALSUM;
    }
    *verbum = basis | _sf(i->latitudo)
        | ((i->latitudo == LXIV) ? 0x00400000 : ZEPHYRUM)
        | ((i32)i->immediatum << XVI) | _r(i->translatio, X)
        | _r(i->rn, V) | _r(i->rd, 0);
    redde VERUM;
}

/* MADD/MSUB */
interior b32
_multiplicatio (
    constans CodificatorA64Instructio* i,
                                  i32  basis,
                                  i32* verbum)
{
    si (   !_latitudo_integra(i->latitudo)
        || !_registra(i, VERUM, VERUM, VERUM) || !_registrum(i->ra))
    {
        redde FALSUM;
    }
    *verbum = basis | _sf(i->latitudo) | _r(i->rm, XVI)
        | _r(i->ra, X) | _r(i->rn, V) | _r(i->rd, 0);
    redde VERUM;
}

/* MOVZ/MOVK/MOVN: translatio = LSL (0..48, gradu XVI) */
interior b32
_motus_latus (
    constans CodificatorA64Instructio* i,
                                  i32  basis,
                                  i32* verbum)
{
    si (   !_latitudo_integra(i->latitudo)
        || !_registra(i, VERUM, FALSUM, FALSUM)
        || i->immediatum < ZEPHYRUM || i->immediatum > 0xFFFF
        || i->translatio < ZEPHYRUM
        || i->translatio         >= i->latitudo
        || (i->translatio % XVI) != ZEPHYRUM)
    {
        redde FALSUM;
    }
    *verbum = basis | _sf(i->latitudo)
        | _r(i->translatio / XVI, XXI)
        | ((i32)i->immediatum << V) | _r(i->rd, 0);
    redde VERUM;
}

/* CSINC/CSEL */
interior b32
_electio (
    constans CodificatorA64Instructio* i,
                                  i32  basis,
                                  i32* verbum)
{
    si (   !_latitudo_integra(i->latitudo)
        || !_registra(i, VERUM, VERUM, VERUM)
        || i->conditio < ZEPHYRUM
        || i->conditio > (s32)CODIFICATOR_A64_AL)
    {
        redde FALSUM;
    }
    *verbum = basis | _sf(i->latitudo) | _r(i->rm, XVI)
        | _r(i->conditio, XII) | _r(i->rn, V) | _r(i->rd, 0);
    redde VERUM;
}

/* LDR/STR/LDRS cum offset insignato scalato (12 bita).
 * basis iam continet magnitudinem si opus est. */
interior b32
_memoria_immediata (
    constans CodificatorA64Instructio* i,
                                  i32  basis,
                                  s32  scala,
                                  i32* verbum)
{
    s64 index;

    si (   scala < ZEPHYRUM || !_registra(i, VERUM, VERUM, FALSUM)
        || i->immediatum < ZEPHYRUM)
    {
        redde FALSUM;
    }
    si ((i->immediatum & (((s64)I << scala) - I)) != ZEPHYRUM)
    {
        redde FALSUM;
    }
    index = i->immediatum >> scala;
    si (index > 0xFFF)
    {
        redde FALSUM;
    }
    *verbum = basis | ((i32)index << X) | _r(i->rn, V)
        | _r(i->rd, 0);
    redde VERUM;
}

/* LDR/STR [rn, rm, LSL #s]; s = 0 aut scala */
interior b32
_memoria_registro (
    constans CodificatorA64Instructio* i,
                                  i32  basis,
                                  i32* verbum)
{
    s32 scala;

    scala = _scala(i->latitudo);
    si (scala < ZEPHYRUM || !_registra(i, VERUM, VERUM, VERUM))
    {
        redde FALSUM;
    }
    si (   i->translatio != ZEPHYRUM
        && (i->translatio != scala || scala == ZEPHYRUM))
    {
        redde FALSUM;
    }
    *verbum = basis | _r(scala, XXX) | _r(i->rm, XVI)
        | ((i->translatio != ZEPHYRUM) ? 0x1000 : ZEPHYRUM)
        | _r(i->rn, V) | _r(i->rd, 0);
    redde VERUM;
}

/* LDP/STP (generalia et FP): rd = Rt, rm = Rt2, rn = basis */
interior b32
_par (
    constans CodificatorA64Instructio* i,
                                  i32  basis,
                                  s32  scala,
                                  i32* verbum)
{
    s64 index;
    i32 modus;

    si (!_registra(i, VERUM, VERUM, VERUM))
    {
        redde FALSUM;
    }
    commutatio (i->translatio)
    {
        casus CODIFICATOR_A64_OFFSET: modus = 0x01000000; frange;
        casus CODIFICATOR_A64_ANTE:   modus = 0x01800000; frange;
        casus CODIFICATOR_A64_POST:   modus = 0x00800000; frange;
        ordinarius:                   redde FALSUM;
    }
    si ((i->immediatum & (((s64)I << scala) - I)) != ZEPHYRUM)
    {
        redde FALSUM;
    }
    index = i->immediatum / ((s64)I << scala);
    si (index < -LXIV || index > LXIII)
    {
        redde FALSUM;
    }
    *verbum = basis | modus | (((i32)((i64)index & 0x7F)) << XV)
        | _r(i->rm, X) | _r(i->rn, V) | _r(i->rd, 0);
    redde VERUM;
}

/* FADD/FSUB/FMUL/FDIV/FCMP (tres aut duo registra FP) */
interior b32
_fp_tria (
    constans CodificatorA64Instructio* i,
                                  i32  basis,
                                  b32  cum_rd,
                                  i32* verbum)
{
    si (   !_latitudo_integra(i->latitudo)
        || !_registra(i, cum_rd, VERUM, VERUM))
    {
        redde FALSUM;
    }
    *verbum = basis | _typus_fp(i->latitudo) | _r(i->rm, XVI)
        | _r(i->rn, V) | (cum_rd ? _r(i->rd, 0) : ZEPHYRUM);
    redde VERUM;
}

/* FNEG/FMOV_REG/FCMP_ZERO (rd et/aut rn) */
interior b32
_fp_duo (
    constans CodificatorA64Instructio* i,
                                  i32  basis,
                                  b32  cum_rd,
                                  i32* verbum)
{
    si (   !_latitudo_integra(i->latitudo)
        || !_registra(i, cum_rd, VERUM, FALSUM))
    {
        redde FALSUM;
    }
    *verbum = basis | _typus_fp(i->latitudo) | _r(i->rn, V)
        | (cum_rd ? _r(i->rd, 0) : ZEPHYRUM);
    redde VERUM;
}

/* SCVTF/UCVTF/FCVTZS/FCVTZU: latitudo = generalis, translatio = FP */
interior b32
_conversio (
    constans CodificatorA64Instructio* i,
                                  i32  basis,
                                  i32* verbum)
{
    si (   !_latitudo_integra(i->latitudo)
        || !_latitudo_integra(i->translatio)
        || !_registra(i, VERUM, VERUM, FALSUM))
    {
        redde FALSUM;
    }
    *verbum = basis | _sf(i->latitudo) | _typus_fp(i->translatio)
        | _r(i->rn, V) | _r(i->rd, 0);
    redde VERUM;
}


    /* ==================================================
     * Codificare
     * ================================================== */

static b32
codificator_a64_codificare (
    constans CodificatorA64Instructio* instructio,
                                  i32* verbum_out)
{
    constans CodificatorA64Instructio* i;
                                  i32  campus;
                                  s32  scala;

    i = instructio;
    si (i == NIHIL || verbum_out == NIHIL)
    {
        redde FALSUM;
    }
    commutatio (i->forma)
    {
        casus CODIFICATOR_A64_ADD_IMM:
            redde _arithmetica_immediata(i, 0x11000000, verbum_out);
        casus CODIFICATOR_A64_SUB_IMM:
            redde _arithmetica_immediata(i, 0x51000000, verbum_out);
        casus CODIFICATOR_A64_SUBS_IMM:
            redde _arithmetica_immediata(i, 0x71000000, verbum_out);

        casus CODIFICATOR_A64_ADD_REG:
            redde _registrum_translatum(i, 0x0B000000, verbum_out);
        casus CODIFICATOR_A64_SUB_REG:
            redde _registrum_translatum(i, 0x4B000000, verbum_out);
        casus CODIFICATOR_A64_ADDS_REG:
            redde _registrum_translatum(i, 0x2B000000, verbum_out);
        casus CODIFICATOR_A64_SUBS_REG:
            redde _registrum_translatum(i, 0x6B000000, verbum_out);
        casus CODIFICATOR_A64_AND_REG:
            redde _registrum_translatum(i, 0x0A000000, verbum_out);
        casus CODIFICATOR_A64_ORR_REG:
            redde _registrum_translatum(i, 0x2A000000, verbum_out);
        casus CODIFICATOR_A64_EOR_REG:
            redde _registrum_translatum(i, 0x4A000000, verbum_out);
        casus CODIFICATOR_A64_ORN_REG:
            redde _registrum_translatum(i, 0x2A200000, verbum_out);

        casus CODIFICATOR_A64_AND_IMM:
            redde _logica_immediata(i, 0x12000000, verbum_out);
        casus CODIFICATOR_A64_ORR_IMM:
            redde _logica_immediata(i, 0x32000000, verbum_out);
        casus CODIFICATOR_A64_EOR_IMM:
            redde _logica_immediata(i, 0x52000000, verbum_out);

        casus CODIFICATOR_A64_LSLV:
            redde _tres_registra(i, 0x1AC02000, verbum_out);
        casus CODIFICATOR_A64_LSRV:
            redde _tres_registra(i, 0x1AC02400, verbum_out);
        casus CODIFICATOR_A64_ASRV:
            redde _tres_registra(i, 0x1AC02800, verbum_out);
        casus CODIFICATOR_A64_SDIV:
            redde _tres_registra(i, 0x1AC00C00, verbum_out);
        casus CODIFICATOR_A64_UDIV:
            redde _tres_registra(i, 0x1AC00800, verbum_out);

        casus CODIFICATOR_A64_UBFM:
            redde _campus_bitorum(i, 0x53000000, verbum_out);
        casus CODIFICATOR_A64_SBFM:
            redde _campus_bitorum(i, 0x13000000, verbum_out);

        casus CODIFICATOR_A64_MADD:
            redde _multiplicatio(i, 0x1B000000, verbum_out);
        casus CODIFICATOR_A64_MSUB:
            redde _multiplicatio(i, 0x1B008000, verbum_out);

        casus CODIFICATOR_A64_MOVZ:
            redde _motus_latus(i, 0x52800000, verbum_out);
        casus CODIFICATOR_A64_MOVK:
            redde _motus_latus(i, 0x72800000, verbum_out);
        casus CODIFICATOR_A64_MOVN:
            redde _motus_latus(i, 0x12800000, verbum_out);

        casus CODIFICATOR_A64_CSINC:
            redde _electio(i, 0x1A800400, verbum_out);
        casus CODIFICATOR_A64_CSEL:
            redde _electio(i, 0x1A800000, verbum_out);

        casus CODIFICATOR_A64_LDR_IMM:
            scala = _scala(i->latitudo);
            redde _memoria_immediata(i, 0x39400000 | _r(scala, XXX),
                scala, verbum_out);
        casus CODIFICATOR_A64_STR_IMM:
            scala = _scala(i->latitudo);
            redde _memoria_immediata(i, 0x39000000 | _r(scala, XXX),
                scala, verbum_out);
        casus CODIFICATOR_A64_LDRS_IMM:
            /* ldrsb/ldrsh/ldrsw ad X (opc 10) */
            scala = (i->latitudo == VIII) ? -I : _scala(i->latitudo);
            redde _memoria_immediata(i, 0x39800000 | _r(scala, XXX),
                scala, verbum_out);
        casus CODIFICATOR_A64_LDR_REG:
            redde _memoria_registro(i, 0x38606800, verbum_out);
        casus CODIFICATOR_A64_STR_REG:
            redde _memoria_registro(i, 0x38206800, verbum_out);

        casus CODIFICATOR_A64_LDP:
        casus CODIFICATOR_A64_STP:
            si (i->latitudo != IV && i->latitudo != VIII)
            {
                redde FALSUM;
            }
            redde _par(i,
                ((i->latitudo == VIII) ? 0xA8000000 : 0x28000000)
                | ((i->forma == CODIFICATOR_A64_LDP)
                    ? 0x00400000 : ZEPHYRUM),
                _scala(i->latitudo), verbum_out);

        casus CODIFICATOR_A64_LDR_FP_IMM:
        casus CODIFICATOR_A64_STR_FP_IMM:
            si (i->latitudo != IV && i->latitudo != VIII)
            {
                redde FALSUM;
            }
            scala = _scala(i->latitudo);
            redde _memoria_immediata(i, 0x3D000000 | _r(scala, XXX)
                | ((i->forma == CODIFICATOR_A64_LDR_FP_IMM)
                    ? 0x00400000 : ZEPHYRUM),
                scala, verbum_out);

        casus CODIFICATOR_A64_LDP_FP:
        casus CODIFICATOR_A64_STP_FP:
            si (i->latitudo != IV && i->latitudo != VIII)
            {
                redde FALSUM;
            }
            redde _par(i,
                ((i->latitudo == VIII) ? 0x6C000000 : 0x2C000000)
                | ((i->forma == CODIFICATOR_A64_LDP_FP)
                    ? 0x00400000 : ZEPHYRUM),
                _scala(i->latitudo), verbum_out);

        casus CODIFICATOR_A64_ADR:
        casus CODIFICATOR_A64_ADRP:
        {
            s64 distantia;

            si (   i->latitudo != LXIV
                || !_registra(i, VERUM, FALSUM, FALSUM))
            {
                redde FALSUM;
            }
            distantia = i->immediatum;
            si (i->forma == CODIFICATOR_A64_ADRP)
            {
                si ((distantia & 0xFFF) != ZEPHYRUM)
                {
                    redde FALSUM;
                }
                distantia /= 4096;
            }
            si (   distantia < -((s64)I << XX)
                || distantia >= ((s64)I << XX))
            {
                redde FALSUM;
            }
            campus = (i32)((i64)distantia & 0x1FFFFF);
            *verbum_out = ((i->forma == CODIFICATOR_A64_ADRP)
                    ? 0x90000000 : 0x10000000)
                | ((campus & III) << XXIX)
                | ((campus >> II) << V) | _r(i->rd, 0);
            redde VERUM;
        }

        casus CODIFICATOR_A64_B:
        casus CODIFICATOR_A64_BL:
            si (!_saltus(i->immediatum, XXVI, &campus))
            {
                redde FALSUM;
            }
            *verbum_out = ((i->forma == CODIFICATOR_A64_BL)
                ? 0x94000000 : 0x14000000) | campus;
            redde VERUM;
        casus CODIFICATOR_A64_B_COND:
            si (   i->conditio < ZEPHYRUM
                || i->conditio > (s32)CODIFICATOR_A64_AL
                || !_saltus(i->immediatum, XIX, &campus))
            {
                redde FALSUM;
            }
            *verbum_out = 0x54000000 | (campus << V)
                | (i32)i->conditio;
            redde VERUM;
        casus CODIFICATOR_A64_CBZ:
        casus CODIFICATOR_A64_CBNZ:
            si (   !_latitudo_integra(i->latitudo)
                || !_registra(i, VERUM, FALSUM, FALSUM)
                || !_saltus(i->immediatum, XIX, &campus))
            {
                redde FALSUM;
            }
            *verbum_out = ((i->forma == CODIFICATOR_A64_CBNZ)
                    ? 0x35000000 : 0x34000000)
                | _sf(i->latitudo) | (campus << V) | _r(i->rd, 0);
            redde VERUM;
        casus CODIFICATOR_A64_BR:
        casus CODIFICATOR_A64_BLR:
        casus CODIFICATOR_A64_RET:
            si (!_registra(i, FALSUM, VERUM, FALSUM))
            {
                redde FALSUM;
            }
            *verbum_out = ((i->forma == CODIFICATOR_A64_BR) ? 0xD61F0000
                : (i->forma == CODIFICATOR_A64_BLR) ? 0xD63F0000
                : 0xD65F0000) | _r(i->rn, V);
            redde VERUM;

        casus CODIFICATOR_A64_FADD:
            redde _fp_tria(i, 0x1E202800, VERUM, verbum_out);
        casus CODIFICATOR_A64_FSUB:
            redde _fp_tria(i, 0x1E203800, VERUM, verbum_out);
        casus CODIFICATOR_A64_FMUL:
            redde _fp_tria(i, 0x1E200800, VERUM, verbum_out);
        casus CODIFICATOR_A64_FDIV:
            redde _fp_tria(i, 0x1E201800, VERUM, verbum_out);
        casus CODIFICATOR_A64_FCMP:
            redde _fp_tria(i, 0x1E202000, FALSUM, verbum_out);
        casus CODIFICATOR_A64_FNEG:
            redde _fp_duo(i, 0x1E214000, VERUM, verbum_out);
        casus CODIFICATOR_A64_FMOV_REG:
            redde _fp_duo(i, 0x1E204000, VERUM, verbum_out);
        casus CODIFICATOR_A64_FCMP_ZERO:
            redde _fp_duo(i, 0x1E202008, FALSUM, verbum_out);

        casus CODIFICATOR_A64_FMOV_IMM:
            si (   !_latitudo_integra(i->latitudo)
                || !_registra(i, VERUM, FALSUM, FALSUM)
                || i->immediatum < ZEPHYRUM || i->immediatum > CCLV)
            {
                redde FALSUM;
            }
            *verbum_out = 0x1E201000 | _typus_fp(i->latitudo)
                | ((i32)i->immediatum << XIII) | _r(i->rd, 0);
            redde VERUM;

        casus CODIFICATOR_A64_FMOV_GEN:
            /* x<->d (sf I, typus 01), w<->s (sf 0, typus 00);
             * opcode 111 generale -> FP, 110 FP -> generale */
            si (   !_latitudo_integra(i->latitudo)
                || (i->translatio != ZEPHYRUM && i->translatio != I)
                || !_registra(i, VERUM, VERUM, FALSUM))
            {
                redde FALSUM;
            }
            *verbum_out = 0x1E260000 | _sf(i->latitudo)
                | _typus_fp(i->latitudo)
                | ((i->translatio == ZEPHYRUM) ? 0x00010000 : ZEPHYRUM)
                | _r(i->rn, V) | _r(i->rd, 0);
            redde VERUM;

        casus CODIFICATOR_A64_FCVT:
            /* latitudo destinationis: D ex S (typus 00, opc 01),
             * S ex D (typus 01, opc 00) */
            si (   !_latitudo_integra(i->latitudo)
                || !_registra(i, VERUM, VERUM, FALSUM))
            {
                redde FALSUM;
            }
            *verbum_out = ((i->latitudo == LXIV)
                    ? 0x1E22C000 : 0x1E624000)
                | _r(i->rn, V) | _r(i->rd, 0);
            redde VERUM;

        casus CODIFICATOR_A64_SCVTF:
            redde _conversio(i, 0x1E220000, verbum_out);
        casus CODIFICATOR_A64_UCVTF:
            redde _conversio(i, 0x1E230000, verbum_out);
        casus CODIFICATOR_A64_FCVTZS:
            redde _conversio(i, 0x1E380000, verbum_out);
        casus CODIFICATOR_A64_FCVTZU:
            redde _conversio(i, 0x1E390000, verbum_out);

        casus CODIFICATOR_A64_BRK:
            si (i->immediatum < ZEPHYRUM || i->immediatum > 0xFFFF)
            {
                redde FALSUM;
            }
            *verbum_out = 0xD4200000 | ((i32)i->immediatum << V);
            redde VERUM;

        ordinarius:
            redde FALSUM;
    }
}


    /* ==================================================
     * Algorithmi publici
     * ================================================== */

interior i64
_larva (
    s32 amplitudo)
{
    redde (amplitudo >= LXIV) ? ~(i64)ZEPHYRUM
        : (((i64)I << amplitudo) - (i64)I);
}

/* Exemplar = elementum (amplitudo bitorum) repetitum; elementum =
 * cursus 'unae' unarum ad bitum 0 rotatus dextrorsum per immr. Ergo:
 * periodum minimam quaere, unas numera, rotationem sinistrorsum
 * quaere quae cursum ad bitum 0 reducit (LXIV temptamina summum). */
static b32
codificator_a64_bitmask (
    i64  valor,
    s32  latitudo,
    i32* n_immr_imms_out)
{
    i64 v;
    i64 larva;
    s32 amplitudo;
    s32 unae;
    s32 k;
    s32 rotatio;

    si (latitudo == XXXII)
    {
        si ((valor >> XXXII) != ZEPHYRUM)
        {
            redde FALSUM;
        }
        v = valor | (valor << XXXII);
    }
    alioquin si (latitudo == LXIV)
    {
        v = valor;
    }
    alioquin
    {
        redde FALSUM;
    }
    si (v == ZEPHYRUM || v == ~(i64)ZEPHYRUM)
    {
        redde FALSUM;
    }

    amplitudo = LXIV;
    dum (amplitudo > II)
    {
        s32 dimidium;

        dimidium  = amplitudo / II;
        larva     = _larva(dimidium);
        si ((v & larva) != ((v >> dimidium) & larva))
        {
            frange;
        }
        amplitudo = dimidium;
    }
    larva  = _larva(amplitudo);
    v      &= larva;

    unae = ZEPHYRUM;
    per (k = ZEPHYRUM; k < amplitudo; k++)
    {
        si ((v & ((i64)I << k)) != ZEPHYRUM)
        {
            unae++;
        }
    }

    rotatio = -I;
    per (k = ZEPHYRUM; k < amplitudo; k++)
    {
        i64 rotatum;

        rotatum = (k == ZEPHYRUM) ? v
            : (((v << k) | (v >> (amplitudo - k))) & larva);
        si (rotatum == _larva(unae))
        {
            rotatio = k;
            frange;
        }
    }
    si (rotatio < ZEPHYRUM)
    {
        redde FALSUM;
    }
    si (n_immr_imms_out != NIHIL)
    {
        *n_immr_imms_out =
              ((amplitudo == LXIV) ? 0x1000 : ZEPHYRUM)
            | ((i32)rotatio << VI)
            | ((~((i32)amplitudo - I) << I) & 0x3F)
            | (i32)(unae - I);
    }
    redde VERUM;
}

/* VFPExpandImm: +-(16 + f)/16 * 2^e, e in -3..4 */
interior f64
_fmov_valor (
    i32 imm8)
{
    s32 exponens;
    f64 valor;

    exponens = (((imm8 >> VI) & I) != ZEPHYRUM)
        ? (s32)((imm8 >> IV) & III) - III
        : (s32)((imm8 >> IV) & III) + I;
    valor = (f64)(XVI + (imm8 & 0xF)) / 16.0;
    dum (exponens > ZEPHYRUM)
    {
        valor *= 2.0;
        exponens--;
    }
    dum (exponens < ZEPHYRUM)
    {
        valor /= 2.0;
        exponens++;
    }
    redde ((imm8 & 0x80) != ZEPHYRUM) ? -valor : valor;
}

static b32
codificator_a64_fmov_immediatum (
    f64  valor,
    i32* imm8_out)
{
    i32 i;

    per (i = ZEPHYRUM; i <= CCLV; i++)
    {
        si (_fmov_valor(i) == valor)
        {
            si (imm8_out != NIHIL)
            {
                *imm8_out = i;
            }
            redde VERUM;
        }
    }
    redde FALSUM;
}


    /* ==================================================
     * Emissor cum notis
     * ================================================== */

nomen structura {
                         i32 index;
                         s32 nota;
    CodificatorA64Instructio instructio;
} SaltusPendens;

structura CodificatorA64 {
    OfficinaPiscina* piscina;
        i32* verba;
        i32  numerus;
        i32  capacitas;
        OfficinaXar* notae;        /* s32: index verbi, aut -I */
        OfficinaXar* saltus;       /* SaltusPendens */
};

static CodificatorA64*
codificator_a64_creare (
    OfficinaPiscina* piscina)
{
    CodificatorA64* c;

    si (piscina == NIHIL)
    {
        redde NIHIL;
    }
    c = (CodificatorA64*)officina_piscina_allocare(piscina,
        magnitudo(CodificatorA64));
    si (c == NIHIL)
    {
        redde NIHIL;
    }
    c->piscina    = piscina;
    c->verba      = NIHIL;
    c->numerus    = ZEPHYRUM;
    c->capacitas  = ZEPHYRUM;
    c->notae      = officina_xar_creare(piscina, (i32)magnitudo(s32));
    c->saltus     = officina_xar_creare(piscina, (i32)magnitudo(SaltusPendens));
    si (c->notae == NIHIL || c->saltus == NIHIL)
    {
        redde NIHIL;
    }
    redde c;
}

/* verba contigua manent (codificator_a64_verba): duplicatio cum
 * copia; vetera in piscina relinquuntur */
interior b32
_verbum_addere (
    CodificatorA64* c,
               i32  verbum)
{
    si (c->numerus == c->capacitas)
    {
        i32  nova;
        i32* verba;

        nova  = (c->capacitas == ZEPHYRUM) ? CCLVI : c->capacitas * II;
        verba = (i32*)officina_piscina_allocare(c->piscina,
            (memoriae_index)nova * magnitudo(i32));
        si (verba == NIHIL)
        {
            redde FALSUM;
        }
        si (c->numerus > ZEPHYRUM)
        {
            memcpy(verba, c->verba,
                (memoriae_index)c->numerus * magnitudo(i32));
        }
        c->verba      = verba;
        c->capacitas  = nova;
    }
    c->verba[c->numerus] = verbum;
    c->numerus++;
    redde VERUM;
}

static b32
codificator_a64_emittere (
                       CodificatorA64* c,
    constans CodificatorA64Instructio* instructio)
{
    i32 verbum;

    si (   c == NIHIL
        || !codificator_a64_codificare(instructio, &verbum))
    {
        redde FALSUM;
    }
    redde _verbum_addere(c, verbum);
}

static s32
codificator_a64_notam_creare (
    CodificatorA64* c)
{
    s32* nota;

    si (c == NIHIL)
    {
        redde -I;
    }
    nota = (s32*)officina_xar_addere(c->notae);
    si (nota == NIHIL)
    {
        redde -I;
    }
    *nota = -I;
    redde (s32)officina_xar_numerus(c->notae) - I;
}

static vacuum
codificator_a64_notam_ponere (
    CodificatorA64* c,
               s32  nota)
{
    s32* locus;

    si (   c    == NIHIL || nota < ZEPHYRUM
        || nota >= (s32)officina_xar_numerus(c->notae))
    {
        redde;
    }
    locus   = (s32*)officina_xar_obtinere(c->notae, (i32)nota);
    *locus  = (s32)c->numerus;
}

static b32
codificator_a64_saltum_emittere (
                       CodificatorA64* c,
    constans CodificatorA64Instructio* instructio,
                                  s32  nota)
{
    CodificatorA64Instructio  copia;
               SaltusPendens* pendens;
                         i32  verbum;

    si (   c    == NIHIL || instructio == NIHIL || nota < ZEPHYRUM
        || nota >= (s32)officina_xar_numerus(c->notae))
    {
        redde FALSUM;
    }
    commutatio (instructio->forma)
    {
        casus CODIFICATOR_A64_B:
        casus CODIFICATOR_A64_BL:
        casus CODIFICATOR_A64_B_COND:
        casus CODIFICATOR_A64_CBZ:
        casus CODIFICATOR_A64_CBNZ:
        casus CODIFICATOR_A64_ADR:
            frange;
        ordinarius:
            redde FALSUM;
    }
    /* campi ceteri nunc probantur; distantia in finire */
    copia             = *instructio;
    copia.immediatum  = ZEPHYRUM;
    si (!codificator_a64_codificare(&copia, &verbum))
    {
        redde FALSUM;
    }
    pendens = (SaltusPendens*)officina_xar_addere(c->saltus);
    si (pendens == NIHIL || !_verbum_addere(c, verbum))
    {
        redde FALSUM;
    }
    pendens->index       = c->numerus - I;
    pendens->nota        = nota;
    pendens->instructio  = copia;
    redde VERUM;
}

interior vacuum
_causam_ponere (
        CodificatorA64* c,
                OfficinaChorda* causa_out,
    constans character* initium,
                   i32  index,
                   s32  nota,
                   s64  distantia,
                   b32  cum_distantia)
{
    OfficinaChordaAedificator* aedificator;

    si (causa_out == NIHIL)
    {
        redde;
    }
    aedificator = officina_chorda_aedificator_creare(c->piscina, LXIV);
    si (aedificator == NIHIL)
    {
        redde;
    }
    officina_chorda_aedificator_appendere_literis(aedificator, initium);
    officina_chorda_aedificator_appendere_literis(aedificator, ": verbum ");
    officina_chorda_aedificator_appendere_s32(aedificator, (s32)index);
    officina_chorda_aedificator_appendere_literis(aedificator, ", nota ");
    officina_chorda_aedificator_appendere_s32(aedificator, nota);
    si (cum_distantia)
    {
        officina_chorda_aedificator_appendere_literis(aedificator,
            ", distantia ");
        officina_chorda_aedificator_appendere_s32(aedificator, (s32)distantia);
        officina_chorda_aedificator_appendere_literis(aedificator, " octeti");
    }
    *causa_out = officina_chorda_aedificator_finire(aedificator);
}

static b32
codificator_a64_finire (
    CodificatorA64* c,
            OfficinaChorda* causa_out)
{
    i32 i;

    si (c == NIHIL)
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < officina_xar_numerus(c->saltus); i++)
    {
        SaltusPendens* pendens;
                  s32  meta;
                  s64  distantia;
                  i32  verbum;

        pendens = (SaltusPendens*)officina_xar_obtinere(c->saltus, i);
        meta    = *(constans s32*)officina_xar_obtinere(c->notae,
            (i32)pendens->nota);
        si (meta < ZEPHYRUM)
        {
            _causam_ponere(c, causa_out, "nota non posita",
                pendens->index, pendens->nota, ZEPHYRUM, FALSUM);
            redde FALSUM;
        }
        distantia = ((s64)meta - (s64)pendens->index) * IV;
        pendens->instructio.immediatum = distantia;
        si (!codificator_a64_codificare(&pendens->instructio,
                &verbum))
        {
            _causam_ponere(c, causa_out, "saltus extra fines",
                pendens->index, pendens->nota, distantia, VERUM);
            redde FALSUM;
        }
        c->verba[pendens->index] = verbum;
    }
    redde VERUM;
}

static i32
codificator_a64_numerus (
    constans CodificatorA64* c)
{
    redde (c == NIHIL) ? ZEPHYRUM : c->numerus;
}

static constans i32*
codificator_a64_verba (
    constans CodificatorA64* c)
{
    redde (c == NIHIL) ? NIHIL : c->verba;
}

/* ================= ex lib/memoria_exsecutabilis_macos.c ================= */

#define MEMORIA_EXSECUTABILIS_PAGINA 0x4000

structura MemoriaExsecutabilis {
            vacuum* basis;
    memoriae_index  mensura;
};

/* status logicus scripturae (aperire/sigillare) et manipulus furcae */
hic_manens b32 _scriptura_aperta = FALSUM;
hic_manens b32 _furca_instituta  = FALSUM;

/* in filio post fork: status logicus parentis restituitur */
interior vacuum
_in_filio (vacuum)
{
    pthread_jit_write_protect_np(_scriptura_aperta ? ZEPHYRUM : I);
}

interior vacuum
_memoriae_causam_ponere (
                OfficinaChorda* causa_out,
               OfficinaPiscina* piscina,
    constans character* textus)
{
    si (causa_out != NIHIL)
    {
        *causa_out = officina_chorda_ex_literis(textus, piscina);
    }
}

static MemoriaExsecutabilis*
memoria_exsecutabilis_reservare (
           OfficinaPiscina* piscina,
    memoriae_index  inscriptio_optata,
    memoriae_index  mensura_octetorum,
            OfficinaChorda* causa_out)
{
    MemoriaExsecutabilis* m;
                  vacuum* locus;

    si (piscina == NIHIL)
    {
        redde NIHIL;
    }
    si (   mensura_octetorum == ZEPHYRUM
        || (mensura_octetorum % MEMORIA_EXSECUTABILIS_PAGINA)
           != ZEPHYRUM)
    {
        _memoriae_causam_ponere(causa_out, piscina,
            "mensura non multiplex paginae (XVI KiB)");
        redde NIHIL;
    }
    si ((inscriptio_optata % MEMORIA_EXSECUTABILIS_PAGINA)
        != ZEPHYRUM)
    {
        _memoriae_causam_ponere(causa_out, piscina,
            "inscriptio optata non in initio paginae");
        redde NIHIL;
    }
    si (!_furca_instituta)
    {
        si (pthread_atfork(NIHIL, NIHIL, _in_filio) != ZEPHYRUM)
        {
            _memoriae_causam_ponere(causa_out, piscina,
                "pthread_atfork defecit");
            redde NIHIL;
        }
        _furca_instituta = VERUM;
    }
    locus = mmap((vacuum*)inscriptio_optata, mensura_octetorum,
        PROT_READ | PROT_WRITE | PROT_EXEC,
        MAP_PRIVATE | MAP_ANON | MAP_JIT, -I, ZEPHYRUM);
    si (locus == MAP_FAILED)
    {
        _memoriae_causam_ponere(causa_out, piscina,
            "mmap MAP_JIT defecit");
        redde NIHIL;
    }
    si (   inscriptio_optata     != ZEPHYRUM
        && (memoriae_index)locus != inscriptio_optata)
    {
        (vacuum)munmap(locus, mensura_octetorum);
        _memoriae_causam_ponere(causa_out, piscina,
            "systema sedem aliam dedit (inscriptio optata occupata)");
        redde NIHIL;
    }
    m = (MemoriaExsecutabilis*)officina_piscina_allocare(piscina,
        magnitudo(MemoriaExsecutabilis));
    si (m == NIHIL)
    {
        (vacuum)munmap(locus, mensura_octetorum);
        _memoriae_causam_ponere(causa_out, piscina, "piscina defecit");
        redde NIHIL;
    }
    m->basis    = locus;
    m->mensura  = mensura_octetorum;
    redde m;
}

static vacuum*
memoria_exsecutabilis_basis (
    constans MemoriaExsecutabilis* m)
{
    redde (m == NIHIL) ? NIHIL : m->basis;
}

static memoriae_index
memoria_exsecutabilis_mensura (
    constans MemoriaExsecutabilis* m)
{
    redde (m == NIHIL) ? ZEPHYRUM : m->mensura;
}

static vacuum
memoria_exsecutabilis_aperire (
    MemoriaExsecutabilis* m)
{
    si (m != NIHIL)
    {
        _scriptura_aperta = VERUM;
        pthread_jit_write_protect_np(ZEPHYRUM);
    }
}

static b32
memoria_exsecutabilis_sigillare (
    MemoriaExsecutabilis* m,
          memoriae_index  offset,
          memoriae_index  mensura)
{
    si (m == NIHIL)
    {
        redde FALSUM;
    }
    _scriptura_aperta = FALSUM;
    pthread_jit_write_protect_np(I);
    si (offset > m->mensura || mensura > m->mensura - offset)
    {
        redde FALSUM;
    }
    sys_icache_invalidate((character*)m->basis + offset, mensura);
    redde VERUM;
}

static vacuum
memoria_exsecutabilis_liberare (
    MemoriaExsecutabilis* m)
{
    si (m == NIHIL || m->basis == NIHIL)
    {
        redde;
    }
    (vacuum)munmap(m->basis, m->mensura);
    m->basis    = NIHIL;
    m->mensura  = ZEPHYRUM;
}

/* ================= ex officina/fontes/officina_medulla.c ================= */


/* ==================================================
 * Auxilia interna
 * ================================================== */

interior b32
_chordae_aequales (
    OfficinaChorda a,
    OfficinaChorda b)
{
    si (a.mensura != b.mensura)
    {
        redde FALSUM;
    }
    si (a.mensura == ZEPHYRUM)
    {
        redde VERUM;
    }
    redde memcmp(a.datum, b.datum,
        (memoriae_index)a.mensura) == ZEPHYRUM;
}


/* ==================================================
 * Modulus + symbola + causae
 * ================================================== */

MedullaModulus*
medulla_modulum_creare (
    OfficinaPiscina* piscina,
     OfficinaChorda  titulus)
{
    MedullaModulus* modulus;

    si (piscina == NIHIL)
    {
        redde NIHIL;
    }
    modulus = (MedullaModulus*)officina_piscina_allocare(piscina,
        (memoriae_index)magnitudo(MedullaModulus));
    si (modulus == NIHIL)
    {
        redde NIHIL;
    }
    memset(modulus, ZEPHYRUM, magnitudo(MedullaModulus));
    modulus->piscina = piscina;
    modulus->titulus = officina_chorda_transcribere(titulus, piscina);
    modulus->functiones = officina_xar_creare(piscina,
        (i32)magnitudo(MedullaFunctio*));
    modulus->data = officina_xar_creare(piscina,
        (i32)magnitudo(MedullaDatum*));
    modulus->symbola = officina_xar_creare(piscina,
        (i32)magnitudo(MedullaSymbolum));
    modulus->causae = officina_xar_creare(piscina, (i32)magnitudo(OfficinaChorda));
    modulus->signaturae = officina_xar_creare(piscina,
        (i32)magnitudo(MedullaSignatura));
    si (   modulus->functiones == NIHIL || modulus->data == NIHIL
        || modulus->symbola    == NIHIL || modulus->causae == NIHIL
        || modulus->signaturae == NIHIL)
    {
        redde NIHIL;
    }
    redde modulus;
}

s32
medulla_symbolum_internare (
    MedullaModulus* modulus,
            OfficinaChorda  titulus)
{
                i32  i;
                i32  m;
    MedullaSymbolum* symbolum;

    si (modulus == NIHIL || titulus.mensura == ZEPHYRUM)
    {
        redde -I;
    }
    m = officina_xar_numerus(modulus->symbola);
    per (i = ZEPHYRUM; i < m; i++)
    {
        symbolum = (MedullaSymbolum*)officina_xar_obtinere(modulus->symbola,
            i);

        si (   symbolum != NIHIL
            && _chordae_aequales(symbolum->titulus, titulus))
        {
            redde (s32)i;
        }
    }
    symbolum = (MedullaSymbolum*)officina_xar_addere(modulus->symbola);
    si (symbolum == NIHIL)
    {
        redde -I;
    }
    symbolum->titulus = officina_chorda_transcribere(titulus,
        modulus->piscina);
    symbolum->genus      = MEDULLA_SYMBOLUM_EXTERNUM;
    symbolum->index      = -I;
    symbolum->signatura  = -I;
    redde (s32)(officina_xar_numerus(modulus->symbola) - I);
}

s32
medulla_signaturam_ponere (
               MedullaModulus* modulus,
                          s32  symbolum,
    constans MedullaSignatura* signatura)
{
      MedullaSymbolum* sedes_symboli;
     MedullaSignatura* sedes;
                  i32  i;
                  i32  m;

    si (modulus == NIHIL || signatura == NIHIL)
    {
        redde -I;
    }
    sedes_symboli = (MedullaSymbolum*)officina_xar_obtinere_s(modulus->symbola,
        symbolum);
    si (sedes_symboli == NIHIL || sedes_symboli->signatura >= ZEPHYRUM)
    {
        redde -I;
    }
    sedes = (MedullaSignatura*)officina_xar_addere(modulus->signaturae);
    si (sedes == NIHIL)
    {
        redde -I;
    }
    sedes->typus_reditus = signatura->typus_reditus;
    sedes->est_variadica = signatura->est_variadica;
    sedes->parametra = officina_xar_creare(modulus->piscina,
        (i32)magnitudo(MedullaTypusLiminis));
    si (sedes->parametra == NIHIL)
    {
        redde -I;
    }
    m = (signatura->parametra != NIHIL)
        ? officina_xar_numerus(signatura->parametra) : ZEPHYRUM;
    per (i = ZEPHYRUM; i < m; i++)
    {
        MedullaTypusLiminis* limen =
            (MedullaTypusLiminis*)officina_xar_addere(sedes->parametra);

        si (limen == NIHIL)
        {
            redde -I;
        }
        *limen = *(constans MedullaTypusLiminis*)officina_xar_obtinere(
            signatura->parametra, i);
    }
    sedes_symboli->signatura =
        (s32)(officina_xar_numerus(modulus->signaturae) - I);
    redde sedes_symboli->signatura;
}

constans MedullaSymbolum*
medulla_symbolum_obtinere (
    constans MedullaModulus* modulus,
                        s32  index)
{
    si (modulus == NIHIL)
    {
        redde NIHIL;
    }
    redde (constans MedullaSymbolum*)officina_xar_obtinere_s(
        modulus->symbola, index);
}

s32
medulla_causam_internare (
    MedullaModulus* modulus,
            OfficinaChorda  causa)
{
       i32  i;
       i32  m;
    OfficinaChorda* sedes;

    si (modulus == NIHIL)
    {
        redde -I;
    }
    m = officina_xar_numerus(modulus->causae);
    per (i = ZEPHYRUM; i < m; i++)
    {
        sedes = (OfficinaChorda*)officina_xar_obtinere(modulus->causae, i);

        si (sedes != NIHIL && _chordae_aequales(*sedes, causa))
        {
            redde (s32)i;
        }
    }
    sedes = (OfficinaChorda*)officina_xar_addere(modulus->causae);
    si (sedes == NIHIL)
    {
        redde -I;
    }
    *sedes = officina_chorda_transcribere(causa, modulus->piscina);
    redde (s32)(officina_xar_numerus(modulus->causae) - I);
}

constans OfficinaChorda*
medulla_causam_obtinere (
    constans MedullaModulus* modulus,
                        s32  index)
{
    si (modulus == NIHIL)
    {
        redde NIHIL;
    }
    redde (constans OfficinaChorda*)officina_xar_obtinere_s(modulus->causae, index);
}


/* ==================================================
 * Functio + registra + blocci
 * ================================================== */

MedullaFunctio*
medulla_functionem_creare (
    MedullaModulus* modulus,
            OfficinaChorda  titulus,
               s32  typus_reditus,
               b32  est_variadica)
{
     MedullaFunctio*  functio;
     MedullaFunctio** locus_functionis;
    MedullaSymbolum*  symbolum;
                s32   index_symboli;

    si (modulus == NIHIL || titulus.mensura == ZEPHYRUM)
    {
        redde NIHIL;
    }
    index_symboli = medulla_symbolum_internare(modulus, titulus);
    si (index_symboli < ZEPHYRUM)
    {
        redde NIHIL;
    }
    symbolum = (MedullaSymbolum*)officina_xar_obtinere_s(modulus->symbola,
        index_symboli);
    si (symbolum->genus != (s32)MEDULLA_SYMBOLUM_EXTERNUM)
    {
        redde NIHIL;   /* definitio duplex */
    }

    functio = (MedullaFunctio*)officina_piscina_allocare(modulus->piscina,
        (memoriae_index)magnitudo(MedullaFunctio));
    si (functio == NIHIL)
    {
        redde NIHIL;
    }
    memset(functio, ZEPHYRUM, magnitudo(MedullaFunctio));
    functio->titulus        = symbolum->titulus;   /* copia internata */
    functio->typus_reditus  = typus_reditus;
    functio->est_variadica  = est_variadica;
    functio->parametra = officina_xar_creare(modulus->piscina,
        (i32)magnitudo(MedullaParametrum));
    functio->blocci = officina_xar_creare(modulus->piscina,
        (i32)magnitudo(MedullaBloccus));
    functio->registra = officina_xar_creare(modulus->piscina,
        (i32)magnitudo(OfficinaChorda));
    functio->operanda = officina_xar_creare(modulus->piscina,
        (i32)magnitudo(MedullaOperandum));
    functio->operanda_typi = officina_xar_creare(modulus->piscina,
        (i32)magnitudo(MedullaTypusLiminis));
    si (   functio->parametra     == NIHIL || functio->blocci == NIHIL
        || functio->registra      == NIHIL || functio->operanda == NIHIL
        || functio->operanda_typi == NIHIL)
    {
        redde NIHIL;
    }

    locus_functionis = (MedullaFunctio**)officina_xar_addere(
        modulus->functiones);
    si (locus_functionis == NIHIL)
    {
        redde NIHIL;
    }
    *locus_functionis  = functio;
    symbolum->genus    = MEDULLA_SYMBOLUM_FUNCTIO;
    symbolum->index    = (s32)(officina_xar_numerus(modulus->functiones) - I);
    redde functio;
}

s32
medulla_registrum_novum (
    MedullaFunctio* functio,
            OfficinaChorda  titulus)
{
    OfficinaChorda* sedes;
       s32  index;

    si (functio == NIHIL)
    {
        redde -I;
    }
    index = (s32)officina_xar_numerus(functio->registra);
    sedes = (OfficinaChorda*)officina_xar_addere(functio->registra);
    si (sedes == NIHIL)
    {
        redde -I;
    }
    si (titulus.mensura == ZEPHYRUM)
    {
        /* nomen automaticum tN (N = index) */
        character littera[XXXII];
           OfficinaChorda temporarium;
              s32 longitudo = (s32)sprintf(littera, "t%d", (int)index);

        temporarium.datum    = (i8*)littera;
        temporarium.mensura  = (i32)longitudo;
        *sedes = officina_chorda_transcribere(temporarium,
            functio->registra->piscina);
    }
    alioquin
    {
        *sedes = officina_chorda_transcribere(titulus,
            functio->registra->piscina);
    }
    redde index;
}

s32
medulla_parametrum_addere (
    MedullaFunctio* functio,
            OfficinaChorda  titulus,
               s32  typus)
{
    MedullaParametrum* parametrum;
                  s32  index;

    si (functio == NIHIL)
    {
        redde -I;
    }
    index = medulla_registrum_novum(functio, titulus);
    si (index < ZEPHYRUM)
    {
        redde -I;
    }
    parametrum = (MedullaParametrum*)officina_xar_addere(functio->parametra);
    si (parametrum == NIHIL)
    {
        redde -I;
    }
    parametrum->index = index;
    parametrum->typus = typus;
    /* limen scalaris ex typo; aggregata vocans postea ponit */
    parametrum->limen.typus                = typus;
    parametrum->limen.magnitudo_octetorum  = ZEPHYRUM;
    parametrum->limen.hfa_typus            = MEDULLA_TYPUS_NIHIL;
    parametrum->limen.est_reditus          = FALSUM;
    redde index;
}

constans OfficinaChorda*
medulla_registrum_titulus (
    constans MedullaFunctio* functio,
                        s32  index)
{
    si (functio == NIHIL)
    {
        redde NIHIL;
    }
    redde (constans OfficinaChorda*)officina_xar_obtinere_s(functio->registra, index);
}

s32
medulla_bloccum_creare (
    MedullaFunctio* functio,
            OfficinaChorda  titulus)
{
    MedullaBloccus* bloccus;

    si (functio == NIHIL || titulus.mensura == ZEPHYRUM)
    {
        redde -I;
    }
    bloccus = (MedullaBloccus*)officina_xar_addere(functio->blocci);
    si (bloccus == NIHIL)
    {
        redde -I;
    }
    bloccus->titulus = officina_chorda_transcribere(titulus,
        functio->blocci->piscina);
    bloccus->instructiones = officina_xar_creare(functio->blocci->piscina,
        (i32)magnitudo(MedullaInstructio));
    bloccus->terminatus = FALSUM;
    si (bloccus->instructiones == NIHIL)
    {
        redde -I;
    }
    redde (s32)(officina_xar_numerus(functio->blocci) - I);
}

MedullaBloccus*
medulla_bloccum_obtinere (
    constans MedullaFunctio* functio,
                        s32  index)
{
    si (functio == NIHIL)
    {
        redde NIHIL;
    }
    redde (MedullaBloccus*)officina_xar_obtinere_s(functio->blocci, index);
}

/* typi NIHIL = ignoti (fabrica vetus) */
interior s32
_operanda_appendere (
                  MedullaFunctio* functio,
       constans MedullaOperandum* operanda,
    constans MedullaTypusLiminis* typi,
                             s32  numerus)
{
    s32 initium;
    s32 i;

    si (   functio == NIHIL || numerus < ZEPHYRUM
        || (numerus > ZEPHYRUM && operanda == NIHIL))
    {
        redde -I;
    }
    initium = (s32)officina_xar_numerus(functio->operanda);
    per (i = ZEPHYRUM; i < numerus; i++)
    {
        MedullaOperandum* sedes =
            (MedullaOperandum*)officina_xar_addere(functio->operanda);
        MedullaTypusLiminis* sedes_typi =
            (MedullaTypusLiminis*)officina_xar_addere(functio->operanda_typi);

        si (sedes == NIHIL || sedes_typi == NIHIL)
        {
            redde -I;
        }
        *sedes = operanda[i];
        si (typi != NIHIL)
        {
            *sedes_typi = typi[i];
        }
        alioquin
        {
            sedes_typi->typus                = MEDULLA_TYPUS_NIHIL;
            sedes_typi->magnitudo_octetorum  = ZEPHYRUM;
            sedes_typi->hfa_typus            = MEDULLA_TYPUS_NIHIL;
            sedes_typi->est_reditus          = FALSUM;
        }
    }
    redde initium;
}

s32
medulla_operanda_addere (
               MedullaFunctio* functio,
    constans MedullaOperandum* operanda,
                          s32  numerus)
{
    redde _operanda_appendere(functio, operanda, NIHIL, numerus);
}

s32
medulla_operanda_typata_addere (
                  MedullaFunctio* functio,
       constans MedullaOperandum* operanda,
    constans MedullaTypusLiminis* typi,
                             s32  numerus)
{
    si (numerus > ZEPHYRUM && typi == NIHIL)
    {
        redde -I;
    }
    redde _operanda_appendere(functio, operanda, typi, numerus);
}


/* ==================================================
 * Fabricae operandorum
 * ================================================== */

interior MedullaOperandum
_operandum (
    s32 genus)
{
    MedullaOperandum operandum;

    memset(&operandum, ZEPHYRUM, magnitudo(MedullaOperandum));
    operandum.genus = genus;
    redde operandum;
}

MedullaOperandum
medulla_op_nihil (vacuum)
{
    redde _operandum(MEDULLA_OPERANDUM_NIHIL);
}

MedullaOperandum
medulla_op_registrum (
    s32 index)
{
    MedullaOperandum operandum =
        _operandum(MEDULLA_OPERANDUM_REGISTRUM);

    operandum.datum.index = index;
    redde operandum;
}

MedullaOperandum
medulla_op_immediatum (
    s64 valor)
{
    MedullaOperandum operandum =
        _operandum(MEDULLA_OPERANDUM_IMMEDIATUM);

    operandum.datum.immediatum = valor;
    redde operandum;
}

MedullaOperandum
medulla_op_immediatum_f (
    f64 valor)
{
    MedullaOperandum operandum =
        _operandum(MEDULLA_OPERANDUM_IMMEDIATUM_F);

    operandum.datum.immediatum_f = valor;
    redde operandum;
}

MedullaOperandum
medulla_op_symbolum (
    s32 index)
{
    MedullaOperandum operandum =
        _operandum(MEDULLA_OPERANDUM_SYMBOLUM);

    operandum.datum.index = index;
    redde operandum;
}

MedullaOperandum
medulla_op_bloccum (
    s32 index)
{
    MedullaOperandum operandum =
        _operandum(MEDULLA_OPERANDUM_BLOCCUS);

    operandum.datum.index = index;
    redde operandum;
}

MedullaOperandum
medulla_op_causa (
    s32 index)
{
    MedullaOperandum operandum = _operandum(MEDULLA_OPERANDUM_CAUSA);

    operandum.datum.index = index;
    redde operandum;
}


/* ==================================================
 * Emissio + disciplina terminatorum
 * ================================================== */

b32
medulla_op_terminator (
    s32 op)
{
    redde op == (s32)MEDULLA_OP_SALIRE
        || op == (s32)MEDULLA_OP_RAMUS
        || op == (s32)MEDULLA_OP_REDDE
        || op == (s32)MEDULLA_OP_SISTERE;
}

b32
medulla_emittere (
                MedullaFunctio* functio,
                           s32  bloccus,
    constans MedullaInstructio* instructio)
{
       MedullaBloccus* sedes_blocci;
    MedullaInstructio* sedes;

    si (functio == NIHIL || instructio == NIHIL)
    {
        redde FALSUM;
    }
    si (   instructio->op < ZEPHYRUM
        || instructio->op >= (s32)MEDULLA_OP_NUMERUS)
    {
        redde FALSUM;
    }
    si (   instructio->destinatio >= ZEPHYRUM
        && instructio->destinatio
            >= (s32)officina_xar_numerus(functio->registra))
    {
        redde FALSUM;   /* registrum ignotum */
    }
    si (   instructio->op == (s32)MEDULLA_OP_VOCARE
        && (   instructio->argumenta_fixa < -I
            || instructio->argumenta_fixa > instructio->extra_numerus))
    {
        redde FALSUM;   /* divisio variadica extra argumenta */
    }
    sedes_blocci = (MedullaBloccus*)officina_xar_obtinere_s(functio->blocci,
        bloccus);
    si (sedes_blocci == NIHIL || sedes_blocci->terminatus)
    {
        redde FALSUM;
    }
    sedes = (MedullaInstructio*)officina_xar_addere(
        sedes_blocci->instructiones);
    si (sedes == NIHIL)
    {
        redde FALSUM;
    }
    *sedes = *instructio;
    si (medulla_op_terminator(instructio->op))
    {
        sedes_blocci->terminatus = VERUM;
    }
    redde VERUM;
}

b32
medulla_functio_terminata (
    constans MedullaFunctio* functio)
{
    i32 i;
    i32 m;

    si (functio == NIHIL)
    {
        redde FALSUM;
    }
    m = officina_xar_numerus(functio->blocci);
    si (m == ZEPHYRUM)
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < m; i++)
    {
        constans MedullaBloccus* bloccus =
            (constans MedullaBloccus*)officina_xar_obtinere(functio->blocci,
                i);

        si (bloccus == NIHIL || !bloccus->terminatus)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}


/* ==================================================
 * Datum + relocationes (C8: imago + relocationes a die primo)
 * ================================================== */

MedullaDatum*
medulla_datum_creare (
    MedullaModulus* modulus,
            OfficinaChorda  titulus,
               i32  magnitudo_octetorum,
               i32  ordinatio)
{
       MedullaDatum*  datum;
       MedullaDatum** locus_dati;
    MedullaSymbolum*  symbolum;
                s32   index_symboli;

    si (   modulus == NIHIL || titulus.mensura == ZEPHYRUM
        || magnitudo_octetorum < I || ordinatio < I)
    {
        redde NIHIL;
    }
    index_symboli = medulla_symbolum_internare(modulus, titulus);
    si (index_symboli < ZEPHYRUM)
    {
        redde NIHIL;
    }
    symbolum = (MedullaSymbolum*)officina_xar_obtinere_s(modulus->symbola,
        index_symboli);
    si (symbolum->genus != (s32)MEDULLA_SYMBOLUM_EXTERNUM)
    {
        redde NIHIL;   /* definitio duplex */
    }

    datum = (MedullaDatum*)officina_piscina_allocare(modulus->piscina,
        (memoriae_index)magnitudo(MedullaDatum));
    si (datum == NIHIL)
    {
        redde NIHIL;
    }
    memset(datum, ZEPHYRUM, magnitudo(MedullaDatum));
    datum->titulus              = symbolum->titulus;
    datum->magnitudo_octetorum  = magnitudo_octetorum;
    datum->ordinatio            = ordinatio;
    datum->imago = (i8*)officina_piscina_allocare(modulus->piscina,
        (memoriae_index)magnitudo_octetorum);
    datum->relocationes = officina_xar_creare(modulus->piscina,
        (i32)magnitudo(MedullaRelocatio));
    si (datum->imago == NIHIL || datum->relocationes == NIHIL)
    {
        redde NIHIL;
    }
    memset(datum->imago, ZEPHYRUM,
        (memoriae_index)magnitudo_octetorum);

    locus_dati = (MedullaDatum**)officina_xar_addere(modulus->data);
    si (locus_dati == NIHIL)
    {
        redde NIHIL;
    }
    *locus_dati      = datum;
    symbolum->genus  = MEDULLA_SYMBOLUM_DATUM;
    symbolum->index  = (s32)(officina_xar_numerus(modulus->data) - I);
    redde datum;
}

b32
medulla_datum_scribere (
    MedullaDatum* datum,
             i32  offset,
     constans i8* octeti,
             i32  numerus)
{
    si (datum == NIHIL || octeti == NIHIL)
    {
        redde FALSUM;
    }
    si (   offset > datum->magnitudo_octetorum
        || numerus > datum->magnitudo_octetorum - offset)
    {
        redde FALSUM;
    }
    si (numerus > ZEPHYRUM)
    {
        memcpy(datum->imago + offset, octeti,
            (memoriae_index)numerus);
    }
    redde VERUM;
}

b32
medulla_relocationem_addere (
    MedullaDatum* datum,
             i32  offset,
             s32  symbolum)
{
    MedullaRelocatio* relocatio;

    si (datum == NIHIL || symbolum < ZEPHYRUM)
    {
        redde FALSUM;
    }
    si (   datum->magnitudo_octetorum < VIII
        || offset > datum->magnitudo_octetorum - VIII)
    {
        redde FALSUM;   /* locellus 8 octetorum extra imaginem */
    }
    relocatio = (MedullaRelocatio*)officina_xar_addere(datum->relocationes);
    si (relocatio == NIHIL)
    {
        redde FALSUM;
    }
    relocatio->offset    = offset;
    relocatio->symbolum  = symbolum;
    redde VERUM;
}


/* ==================================================
 * Lineae distillatae (M2a) - clavis = octeti monstratoris origo
 * (numquam dereferendus - pattern DemissioIntroitus)
 * ================================================== */

nomen structura {
     i8 clavis_octeti[magnitudo(vacuum*)];
    s32 via_index;
    i32 linea;
} LineaIntroitus;

MedullaLineae*
medulla_lineas_creare (
    OfficinaPiscina* piscina)
{
    MedullaLineae* lineae;

    si (piscina == NIHIL)
    {
        redde NIHIL;
    }
    lineae = (MedullaLineae*)officina_piscina_allocare(piscina,
        magnitudo(MedullaLineae));
    si (lineae == NIHIL)
    {
        redde NIHIL;
    }
    lineae->piscina  = piscina;
    lineae->viae     = officina_xar_creare(piscina, (i32)magnitudo(OfficinaChorda));
    lineae->lineae   = officina_tabula_dispersa_creare_chorda(piscina, CCLVI);
    si (lineae->viae == NIHIL || lineae->lineae == NIHIL)
    {
        redde NIHIL;
    }
    redde lineae;
}

interior s32
_viam_internare (
    MedullaLineae* lineae,
           OfficinaChorda  via)
{
       i32  i;
       i32  numerus = officina_xar_numerus(lineae->viae);
    OfficinaChorda* sedes;

    per (i = ZEPHYRUM; i < numerus; i++)
    {
        constans OfficinaChorda* nota = (constans OfficinaChorda*)officina_xar_obtinere(
            lineae->viae, i);

        si (   nota->mensura == via.mensura
            && (via.mensura == ZEPHYRUM
                || memcmp(nota->datum, via.datum,
                       (memoriae_index)via.mensura) == ZEPHYRUM))
        {
            redde (s32)i;
        }
    }
    sedes = (OfficinaChorda*)officina_xar_addere(lineae->viae);
    si (sedes == NIHIL)
    {
        redde -I;
    }
    *sedes = officina_chorda_transcribere(via, lineae->piscina);
    redde (s32)numerus;
}

b32
medulla_lineam_ponere (
    MedullaLineae* lineae,
    constans structura SilvaNodus* origo,
    OfficinaChorda via,
    i32 linea)
{
    LineaIntroitus* introitus;
            OfficinaChorda  clavis;
               s32  via_index;

    si (lineae == NIHIL || origo == NIHIL)
    {
        redde FALSUM;
    }
    si (medulla_lineam_quaerere(lineae, origo, NIHIL, NIHIL))
    {
        redde VERUM;   /* iam distillata */
    }
    via_index = _viam_internare(lineae, via);
    si (via_index < ZEPHYRUM)
    {
        redde FALSUM;
    }
    introitus = (LineaIntroitus*)officina_piscina_allocare(lineae->piscina,
        magnitudo(LineaIntroitus));
    si (introitus == NIHIL)
    {
        redde FALSUM;
    }
    memcpy(introitus->clavis_octeti, &origo,
        magnitudo(introitus->clavis_octeti));
    introitus->via_index  = via_index;
    introitus->linea      = linea;
    clavis.datum          = introitus->clavis_octeti;
    clavis.mensura        = (i32)magnitudo(introitus->clavis_octeti);
    redde officina_tabula_dispersa_inserere(lineae->lineae, clavis,
        (vacuum*)introitus);
}

b32
medulla_lineam_quaerere (
    constans MedullaLineae* lineae,
    constans structura SilvaNodus* origo,
    OfficinaChorda* via_out,
    i32* linea_out)
{
                         i8  octeti[magnitudo(vacuum*)];
                     OfficinaChorda  clavis;
                     vacuum* valor = NIHIL;
    constans LineaIntroitus* introitus;

    si (lineae == NIHIL || origo == NIHIL)
    {
        redde FALSUM;
    }
    memcpy(octeti, &origo, magnitudo(octeti));
    clavis.datum    = octeti;
    clavis.mensura  = (i32)magnitudo(octeti);
    si (!officina_tabula_dispersa_invenire(lineae->lineae, clavis, &valor))
    {
        redde FALSUM;
    }
    introitus = (constans LineaIntroitus*)valor;
    si (via_out != NIHIL)
    {
        constans OfficinaChorda* via = (constans OfficinaChorda*)officina_xar_obtinere(
            lineae->viae, (i32)introitus->via_index);

        si (via != NIHIL)
        {
            *via_out = *via;
        }
        alioquin
        {
            via_out->datum    = NIHIL;
            via_out->mensura  = ZEPHYRUM;
        }
    }
    si (linea_out != NIHIL)
    {
        *linea_out = introitus->linea;
    }
    redde VERUM;
}

/* ================= ex officina/fontes/officina_medulla_textus.c ================= */


/* ==================================================
 * Nomina signata (ORDO = ordo enumerationum!)
 * ================================================== */

interior constans character* OP_NOMINA[MEDULLA_OP_NUMERUS] = {
    "movere",
    "addere", "subtrahere", "multiplicare", "dividere", "residuum",
    "negare",
    "et", "vel", "aut", "complementum", "sinistrorsum",
    "dextrorsum",
    "aequalis", "inaequalis", "minor", "minor_aequalis", "maior",
    "maior_aequalis",
    "extendere", "amputare", "fluitare", "integrare", "dilatare",
    "artare",
    "legere", "scribere", "arca", "locus", "copia",
    "salire", "ramus", "redde", "vocare", "sistere"
};

interior constans character* TYPI_NOMINA[MEDULLA_TYPUS_NUMERUS] = {
    "i8", "i16", "i32", "i64",
    "s8", "s16", "s32", "s64",
    "f32", "f64"
};

constans character*
medulla_op_titulus (
    s32 op)
{
    si (op < ZEPHYRUM || op >= (s32)MEDULLA_OP_NUMERUS)
    {
        redde NIHIL;
    }
    redde OP_NOMINA[op];
}

constans character*
medulla_typum_titulus (
    s32 typus)
{
    si (typus < ZEPHYRUM || typus >= (s32)MEDULLA_TYPUS_NUMERUS)
    {
        redde NIHIL;
    }
    redde TYPI_NOMINA[typus];
}


/* ==================================================
 * SCRIPTOR - quod evomit, canon est
 * ================================================== */

interior vacuum
_chordam_evadere (
    OfficinaChordaAedificator* aed,
               OfficinaChorda  textus)
{
    i32 i;

    per (i = ZEPHYRUM; i < textus.mensura; i++)
    {
        character c = (character)textus.datum[i];

        si (c == '\\')
        {
            officina_chorda_aedificator_appendere_literis(aed, "\\\\");
        }
        alioquin si (c == '"')
        {
            officina_chorda_aedificator_appendere_literis(aed, "\\\"");
        }
        alioquin si (c == '\n')
        {
            officina_chorda_aedificator_appendere_literis(aed, "\\n");
        }
        alioquin si (c == '\t')
        {
            officina_chorda_aedificator_appendere_literis(aed, "\\t");
        }
        alioquin
        {
            officina_chorda_aedificator_appendere_character(aed, c);
        }
    }
}

interior vacuum
_s64_scribere (
    OfficinaChordaAedificator* aed,
                  s64  valor)
{
    character littera[XXXII];

    sprintf(littera, "%lld", valor);
    officina_chorda_aedificator_appendere_literis(aed, littera);
}

interior vacuum
_operandum_scribere (
            OfficinaChordaAedificator* aed,
      constans MedullaModulus* modulus,
      constans MedullaFunctio* functio,
    constans MedullaOperandum* operandum)
{
    commutatio (operandum->genus)
    {
        casus (s32)MEDULLA_OPERANDUM_REGISTRUM:
        {
            constans OfficinaChorda* titulus = medulla_registrum_titulus(
                functio, operandum->datum.index);

            officina_chorda_aedificator_appendere_character(aed, '%');
            si (titulus != NIHIL)
            {
                officina_chorda_aedificator_appendere_chorda(aed, *titulus);
            }
            frange;
        }
        casus (s32)MEDULLA_OPERANDUM_IMMEDIATUM:
        {
            _s64_scribere(aed, operandum->datum.immediatum);
            frange;
        }
        casus (s32)MEDULLA_OPERANDUM_IMMEDIATUM_F:
        {
            character littera[XL];
                  i32 k;
                  b32 signatum_fluitantis = FALSUM;

            sprintf(littera, "%.17g",
                operandum->datum.immediatum_f);
            /* integri toti (%.17g "100") signum fluitantis
             * servandum - aliter lector immediatum INTEGRALE
             * relegit (genus mutatur, textus byte-idem manet:
             * cautio subdola) */
            per (k = ZEPHYRUM; littera[k] != '\0'; k++)
            {
                si (   littera[k] == '.' || littera[k] == 'e'
                    || littera[k] == 'E')
                {
                    signatum_fluitantis = VERUM;
                }
            }
            officina_chorda_aedificator_appendere_literis(aed, littera);
            si (!signatum_fluitantis)
            {
                officina_chorda_aedificator_appendere_literis(aed, ".0");
            }
            frange;
        }
        casus (s32)MEDULLA_OPERANDUM_SYMBOLUM:
        {
            constans MedullaSymbolum* symbolum =
                medulla_symbolum_obtinere(modulus,
                    operandum->datum.index);

            officina_chorda_aedificator_appendere_character(aed, '$');
            si (symbolum != NIHIL)
            {
                officina_chorda_aedificator_appendere_chorda(aed,
                    symbolum->titulus);
            }
            frange;
        }
        casus (s32)MEDULLA_OPERANDUM_BLOCCUS:
        {
            constans MedullaBloccus* bloccus =
                medulla_bloccum_obtinere(functio,
                    operandum->datum.index);

            officina_chorda_aedificator_appendere_character(aed, '@');
            si (bloccus != NIHIL)
            {
                officina_chorda_aedificator_appendere_chorda(aed,
                    bloccus->titulus);
            }
            frange;
        }
        casus (s32)MEDULLA_OPERANDUM_CAUSA:
        {
            constans OfficinaChorda* causa = medulla_causam_obtinere(
                modulus, operandum->datum.index);

            officina_chorda_aedificator_appendere_character(aed, '"');
            si (causa != NIHIL)
            {
                _chordam_evadere(aed, *causa);
            }
            officina_chorda_aedificator_appendere_character(aed, '"');
            frange;
        }
        ordinarius:
        {
            frange;   /* NIHIL numquam scribitur */
        }
    }
}

/* typus liminis (B4): scalaris = nomen; aggregatum = aN | hKxT,
 * %reditus = rN | rhKxT. typus NIHIL (ignotus) nihil scribit -
 * vocans operandum nudum relinquit (forma ante M5, lector
 * recusat). */
interior b32
_limen_scribere (
               OfficinaChordaAedificator* aed,
    constans MedullaTypusLiminis* limen)
{
    si (limen->typus == MEDULLA_TYPUS_AGGREGATUM)
    {
        si (limen->est_reditus)
        {
            officina_chorda_aedificator_appendere_character(aed, 'r');
        }
        si (limen->hfa_typus >= ZEPHYRUM)
        {
            i32 basis = (limen->hfa_typus == (s32)MEDULLA_TYPUS_F32)
                ? (i32)IV : (i32)VIII;

            officina_chorda_aedificator_appendere_character(aed, 'h');
            officina_chorda_aedificator_appendere_i32(aed,
                limen->magnitudo_octetorum / basis);
            officina_chorda_aedificator_appendere_character(aed, 'x');
            officina_chorda_aedificator_appendere_literis(aed,
                medulla_typum_titulus(limen->hfa_typus));
        }
        alioquin
        {
            si (!limen->est_reditus)
            {
                officina_chorda_aedificator_appendere_character(aed, 'a');
            }
            officina_chorda_aedificator_appendere_i32(aed,
                limen->magnitudo_octetorum);
        }
        redde VERUM;
    }
    si (medulla_typum_titulus(limen->typus) == NIHIL)
    {
        redde FALSUM;
    }
    officina_chorda_aedificator_appendere_literis(aed,
        medulla_typum_titulus(limen->typus));
    redde VERUM;
}

/* argumentum vocationis: "T operandum" (nudum si typus ignotus) */
interior vacuum
_argumentum_scribere (
            OfficinaChordaAedificator* aed,
      constans MedullaModulus* modulus,
      constans MedullaFunctio* functio,
                          s32  index)
{
    constans MedullaOperandum* argumentum =
        (constans MedullaOperandum*)officina_xar_obtinere_s(functio->operanda,
            index);
    constans MedullaTypusLiminis* typus =
        (constans MedullaTypusLiminis*)officina_xar_obtinere_s(
            functio->operanda_typi, index);

    si (typus != NIHIL && _limen_scribere(aed, typus))
    {
        officina_chorda_aedificator_appendere_character(aed, ' ');
    }
    si (argumentum != NIHIL)
    {
        _operandum_scribere(aed, modulus, functio, argumentum);
    }
}

interior vacuum
_instructionem_scribere (
             OfficinaChordaAedificator* aed,
       constans MedullaModulus* modulus,
       constans MedullaFunctio* functio,
    constans MedullaInstructio* instructio)
{
    officina_chorda_aedificator_appendere_repetita(aed, ' ', IV);
    si (instructio->destinatio >= ZEPHYRUM)
    {
        constans OfficinaChorda* titulus = medulla_registrum_titulus(
            functio, instructio->destinatio);

        officina_chorda_aedificator_appendere_character(aed, '%');
        si (titulus != NIHIL)
        {
            officina_chorda_aedificator_appendere_chorda(aed, *titulus);
        }
        officina_chorda_aedificator_appendere_literis(aed, " = ");
    }
    officina_chorda_aedificator_appendere_literis(aed,
        medulla_op_titulus(instructio->op));
    si (instructio->typus != MEDULLA_TYPUS_NIHIL)
    {
        officina_chorda_aedificator_appendere_character(aed, '.');
        officina_chorda_aedificator_appendere_literis(aed,
            medulla_typum_titulus(instructio->typus));
    }
    si (instructio->typus_secundus != MEDULLA_TYPUS_NIHIL)
    {
        officina_chorda_aedificator_appendere_character(aed, '.');
        officina_chorda_aedificator_appendere_literis(aed,
            medulla_typum_titulus(instructio->typus_secundus));
    }

    si (instructio->op == (s32)MEDULLA_OP_RAMUS)
    {
        officina_chorda_aedificator_appendere_character(aed, ' ');
        _operandum_scribere(aed, modulus, functio, &instructio->a);
        officina_chorda_aedificator_appendere_literis(aed, " -> ");
        _operandum_scribere(aed, modulus, functio, &instructio->b);
        officina_chorda_aedificator_appendere_literis(aed, " | ");
        _operandum_scribere(aed, modulus, functio, &instructio->c);
    }
    alioquin si (instructio->op == (s32)MEDULLA_OP_VOCARE)
    {
        /* fixa ", T x" singula; variadica post " ..." - prima
         * spatio, ceterae ", " (B4) */
        s32 fixa = (instructio->argumenta_fixa >= ZEPHYRUM)
            ? instructio->argumenta_fixa : instructio->extra_numerus;
        s32 i;

        officina_chorda_aedificator_appendere_character(aed, ' ');
        _operandum_scribere(aed, modulus, functio, &instructio->a);
        per (i = ZEPHYRUM; i < fixa; i++)
        {
            officina_chorda_aedificator_appendere_literis(aed, ", ");
            _argumentum_scribere(aed, modulus, functio,
                instructio->extra_index + i);
        }
        si (instructio->argumenta_fixa >= ZEPHYRUM)
        {
            officina_chorda_aedificator_appendere_literis(aed, " ...");
            per (i = fixa; i < instructio->extra_numerus; i++)
            {
                officina_chorda_aedificator_appendere_literis(aed,
                    (i == fixa) ? " " : ", ");
                _argumentum_scribere(aed, modulus, functio,
                    instructio->extra_index + i);
            }
        }
    }
    alioquin
    {
        constans MedullaOperandum* ordo[III];
                              b32  primum = VERUM;
                              s32  i;

        ordo[ZEPHYRUM]  = &instructio->a;
        ordo[I]         = &instructio->b;
        ordo[II]        = &instructio->c;
        per (i = ZEPHYRUM; i < III; i++)
        {
            si (ordo[i]->genus == (s32)MEDULLA_OPERANDUM_NIHIL)
            {
                perge;
            }
            officina_chorda_aedificator_appendere_literis(aed,
                primum ? " " : ", ");
            primum = FALSUM;
            _operandum_scribere(aed, modulus, functio, ordo[i]);
        }
    }
    officina_chorda_aedificator_appendere_character(aed, '\n');
}

interior vacuum
_functionem_scribere (
          OfficinaChordaAedificator* aed,
    constans MedullaModulus* modulus,
    constans MedullaFunctio* functio)
{
    i32 i;
    i32 m;

    officina_chorda_aedificator_appendere_literis(aed, "\nfunctio $");
    officina_chorda_aedificator_appendere_chorda(aed, functio->titulus);
    officina_chorda_aedificator_appendere_literis(aed, " (");
    m = officina_xar_numerus(functio->parametra);
    per (i = ZEPHYRUM; i < m; i++)
    {
        constans MedullaParametrum* parametrum =
            (constans MedullaParametrum*)officina_xar_obtinere(
                functio->parametra, i);
        constans OfficinaChorda* titulus;

        si (i > ZEPHYRUM)
        {
            officina_chorda_aedificator_appendere_literis(aed, ", ");
        }
        si (parametrum->limen.typus == MEDULLA_TYPUS_AGGREGATUM)
        {
            (vacuum)_limen_scribere(aed, &parametrum->limen);
        }
        alioquin
        {
            officina_chorda_aedificator_appendere_literis(aed,
                medulla_typum_titulus(parametrum->typus));
        }
        officina_chorda_aedificator_appendere_literis(aed, " %");
        titulus = medulla_registrum_titulus(functio,
            parametrum->index);
        si (titulus != NIHIL)
        {
            officina_chorda_aedificator_appendere_chorda(aed, *titulus);
        }
    }
    si (functio->est_variadica)
    {
        officina_chorda_aedificator_appendere_literis(aed,
            (m > ZEPHYRUM) ? ", ..." : "...");
    }
    officina_chorda_aedificator_appendere_literis(aed, ") -> ");
    si (functio->typus_reditus == MEDULLA_TYPUS_NIHIL)
    {
        officina_chorda_aedificator_appendere_literis(aed, "vacuum");
    }
    alioquin
    {
        officina_chorda_aedificator_appendere_literis(aed,
            medulla_typum_titulus(functio->typus_reditus));
    }
    officina_chorda_aedificator_appendere_character(aed, '\n');

    m = officina_xar_numerus(functio->blocci);
    per (i = ZEPHYRUM; i < m; i++)
    {
        constans MedullaBloccus* bloccus =
            (constans MedullaBloccus*)officina_xar_obtinere(functio->blocci,
                i);
        i32 j;
        i32 n = officina_xar_numerus(bloccus->instructiones);

        officina_chorda_aedificator_appendere_character(aed, '@');
        officina_chorda_aedificator_appendere_chorda(aed, bloccus->titulus);
        officina_chorda_aedificator_appendere_literis(aed, ":\n");
        per (j = ZEPHYRUM; j < n; j++)
        {
            constans MedullaInstructio* instructio =
                (constans MedullaInstructio*)officina_xar_obtinere(
                    bloccus->instructiones, j);

            _instructionem_scribere(aed, modulus, functio,
                instructio);
        }
    }
}

interior vacuum
_datum_scribere (
          OfficinaChordaAedificator* aed,
    constans MedullaModulus* modulus,
      constans MedullaDatum* datum)
{
    i32 i;
    i32 m;

    officina_chorda_aedificator_appendere_literis(aed, "\ndatum $");
    officina_chorda_aedificator_appendere_chorda(aed, datum->titulus);
    officina_chorda_aedificator_appendere_literis(aed, " magnitudo ");
    officina_chorda_aedificator_appendere_i32(aed, datum->magnitudo_octetorum);
    officina_chorda_aedificator_appendere_literis(aed, " ordinatio ");
    officina_chorda_aedificator_appendere_i32(aed, datum->ordinatio);
    officina_chorda_aedificator_appendere_character(aed, '\n');

    per (i = ZEPHYRUM; i < datum->magnitudo_octetorum; i++)
    {
        character littera[IV];

        si (i % XVI == ZEPHYRUM)
        {
            officina_chorda_aedificator_appendere_literis(aed,
                "    octeti ");
        }
        alioquin si (i % IV == ZEPHYRUM)
        {
            officina_chorda_aedificator_appendere_character(aed, ' ');
        }
        sprintf(littera, "%02x", (insignatus integer)datum->imago[i]);
        officina_chorda_aedificator_appendere_literis(aed, littera);
        si (i % XVI == XV || i == datum->magnitudo_octetorum - I)
        {
            officina_chorda_aedificator_appendere_character(aed, '\n');
        }
    }

    m = officina_xar_numerus(datum->relocationes);
    per (i = ZEPHYRUM; i < m; i++)
    {
        constans MedullaRelocatio* relocatio =
            (constans MedullaRelocatio*)officina_xar_obtinere(
                datum->relocationes, i);
        constans MedullaSymbolum* symbolum =
            medulla_symbolum_obtinere(modulus, relocatio->symbolum);

        officina_chorda_aedificator_appendere_literis(aed, "    relocatio ");
        officina_chorda_aedificator_appendere_i32(aed, relocatio->offset);
        officina_chorda_aedificator_appendere_literis(aed, " $");
        si (symbolum != NIHIL)
        {
            officina_chorda_aedificator_appendere_chorda(aed,
                symbolum->titulus);
        }
        officina_chorda_aedificator_appendere_character(aed, '\n');
    }
}

/* externum $titulus (T, T, ...) -> T - symbola EXTERNA cum
 * signatura, ordine symbolorum (B4) */
interior vacuum
_externa_scribere (
          OfficinaChordaAedificator* aed,
    constans MedullaModulus* modulus)
{
    i32 i;
    i32 m = officina_xar_numerus(modulus->symbola);

    per (i = ZEPHYRUM; i < m; i++)
    {
        constans MedullaSymbolum* symbolum =
            medulla_symbolum_obtinere(modulus, (s32)i);
        constans MedullaSignatura* signatura;
                              i32  j;
                              i32  n;

        si (   symbolum->genus != (s32)MEDULLA_SYMBOLUM_EXTERNUM
            || symbolum->signatura < ZEPHYRUM)
        {
            perge;
        }
        signatura = (constans MedullaSignatura*)officina_xar_obtinere(
            modulus->signaturae, (i32)symbolum->signatura);
        officina_chorda_aedificator_appendere_literis(aed, "externum $");
        officina_chorda_aedificator_appendere_chorda(aed, symbolum->titulus);
        officina_chorda_aedificator_appendere_literis(aed, " (");
        n = officina_xar_numerus(signatura->parametra);
        per (j = ZEPHYRUM; j < n; j++)
        {
            si (j > ZEPHYRUM)
            {
                officina_chorda_aedificator_appendere_literis(aed, ", ");
            }
            (vacuum)_limen_scribere(aed,
                (constans MedullaTypusLiminis*)officina_xar_obtinere(
                    signatura->parametra, j));
        }
        si (signatura->est_variadica)
        {
            officina_chorda_aedificator_appendere_literis(aed,
                (n > ZEPHYRUM) ? ", ..." : "...");
        }
        officina_chorda_aedificator_appendere_literis(aed, ") -> ");
        officina_chorda_aedificator_appendere_literis(aed,
            (signatura->typus_reditus == MEDULLA_TYPUS_NIHIL)
                ? "vacuum"
                : medulla_typum_titulus(signatura->typus_reditus));
        officina_chorda_aedificator_appendere_character(aed, '\n');
    }
}

OfficinaChorda
medulla_textum_scribere (
                    OfficinaPiscina* piscina,
    constans MedullaModulus* modulus)
{
    OfficinaChordaAedificator* aed;
               OfficinaChorda  vacua;
                  i32  i;
                  i32  m;

    vacua.datum    = NIHIL;
    vacua.mensura  = ZEPHYRUM;
    si (piscina == NIHIL || modulus == NIHIL)
    {
        redde vacua;
    }
    aed = officina_chorda_aedificator_creare(piscina, 4096);
    si (aed == NIHIL)
    {
        redde vacua;
    }

    officina_chorda_aedificator_appendere_literis(aed, "modulus \"");
    _chordam_evadere(aed, modulus->titulus);
    officina_chorda_aedificator_appendere_literis(aed, "\"\n");
    _externa_scribere(aed, modulus);

    m = officina_xar_numerus(modulus->functiones);
    per (i = ZEPHYRUM; i < m; i++)
    {
        MedullaFunctio** functio =
            (MedullaFunctio**)officina_xar_obtinere(modulus->functiones, i);

        _functionem_scribere(aed, modulus, *functio);
    }
    m = officina_xar_numerus(modulus->data);
    per (i = ZEPHYRUM; i < m; i++)
    {
        MedullaDatum** datum =
            (MedullaDatum**)officina_xar_obtinere(modulus->data, i);

        _datum_scribere(aed, modulus, *datum);
    }
    redde officina_chorda_aedificator_finire(aed);
}


/* ==================================================
 * LECTOR - strictus praeter commenta et lineas vacuas
 * ================================================== */

nomen structura {
    OfficinaChorda textus;
       i32 numerus;              /* 1-basis */
} TextusLinea;

nomen structura {
           OfficinaPiscina* piscina;
               OfficinaXar* lineae;      /* TextusLinea valore */
               i32  positio;
    MedullaModulus* modulus;
    MedullaFunctio* functio;     /* contextus currens */
               s32  bloccus;     /* -I extra bloccum */
      MedullaDatum* datum;
               i32  offset_dati;
               i32  linea_erroris;
} TextusLector;

interior b32
_est_littera (
    character c)
{
    redde (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')
        || (c >= '0' && c <= '9') || c == '_' || c == '.';
}

interior b32
_est_cifra (
    character c)
{
    redde c >= '0' && c <= '9';
}

interior vacuum
_spatia_praeterire (
    OfficinaChorda  linea,
       i32* cursor)
{
    dum (   *cursor < linea.mensura
         && (character)linea.datum[*cursor] == ' ')
    {
        (*cursor)++;
    }
}

interior character
_aspicere (
    OfficinaChorda linea,
       i32 cursor)
{
    si (cursor >= linea.mensura)
    {
        redde '\0';
    }
    redde (character)linea.datum[cursor];
}

interior OfficinaChorda
_verbum_legere (
    OfficinaChorda  linea,
       i32* cursor)
{
    OfficinaChorda verbum;
       i32 initium = *cursor;

    dum (   *cursor < linea.mensura
         && _est_littera((character)linea.datum[*cursor]))
    {
        (*cursor)++;
    }
    verbum.datum    = linea.datum + initium;
    verbum.mensura  = *cursor - initium;
    redde verbum;
}

interior b32
_verbum_aequale (
                OfficinaChorda  verbum,
    constans character* literis)
{
    i32 longitudo = (i32)strlen(literis);

    si (verbum.mensura != longitudo)
    {
        redde FALSUM;
    }
    si (longitudo == ZEPHYRUM)
    {
        redde VERUM;
    }
    redde memcmp(verbum.datum, literis,
        (memoriae_index)longitudo) == ZEPHYRUM;
}

interior b32
_s64_legere (
    OfficinaChorda  linea,
       i32* cursor,
       s64* valor_out)
{
    b32 negativum  = FALSUM;
    s64 valor      = ZEPHYRUM;   /* accumulatio NEGATIVA (S64_MIN tuta) */
    b32 ullus      = FALSUM;

    si (_aspicere(linea, *cursor) == '-')
    {
        negativum = VERUM;
        (*cursor)++;
    }
    dum (   *cursor < linea.mensura
         && _est_cifra((character)linea.datum[*cursor]))
    {
        valor = valor * X
            - (s64)((character)linea.datum[*cursor] - '0');
        (*cursor)++;
        ullus = VERUM;
    }
    si (!ullus)
    {
        redde FALSUM;
    }
    *valor_out = negativum ? valor : -valor;
    redde VERUM;
}

/* fructus in piscinam (fugae solutae) */
interior b32
_chordam_citatam_legere (
    TextusLector* lector,
          OfficinaChorda  linea,
             i32* cursor,
          OfficinaChorda* fructus)
{
     i8* datum;
    i32  scriptum = ZEPHYRUM;

    si (_aspicere(linea, *cursor) != '"')
    {
        redde FALSUM;
    }
    (*cursor)++;
    datum = (i8*)officina_piscina_allocare(lector->piscina,
        (memoriae_index)(linea.mensura > ZEPHYRUM
                         ? linea.mensura : I));
    si (datum == NIHIL)
    {
        redde FALSUM;
    }
    dum (*cursor < linea.mensura)
    {
        character c = (character)linea.datum[*cursor];

        si (c == '"')
        {
            (*cursor)++;
            fructus->datum    = datum;
            fructus->mensura  = scriptum;
            redde VERUM;
        }
        si (c == '\\')
        {
            character f;

            (*cursor)++;
            f = _aspicere(linea, *cursor);
            si (f == 'n')
            { datum[scriptum] = (i8)'\n';
            }
            alioquin si (f == 't')
            { datum[scriptum] = (i8)'\t';
            }
            alioquin si (f == '"')
            { datum[scriptum] = (i8)'"';
            }
            alioquin si (f == '\\')
            { datum[scriptum] = (i8)'\\';
            }
            alioquin
            {
                redde FALSUM;   /* fuga ignota */
            }
        }
        alioquin
        {
            datum[scriptum] = (i8)c;
        }
        (*cursor)++;
        scriptum++;
    }
    redde FALSUM;   /* citatio non clausa */
}

interior s32
_registrum_invenire_aut_creare (
    MedullaFunctio* functio,
            OfficinaChorda  titulus)
{
    i32 i;
    i32 m = officina_xar_numerus(functio->registra);

    per (i = ZEPHYRUM; i < m; i++)
    {
        constans OfficinaChorda* sedes =
            (constans OfficinaChorda*)officina_xar_obtinere(functio->registra, i);

        si (   sedes->mensura == titulus.mensura
            && (titulus.mensura == ZEPHYRUM
                || memcmp(sedes->datum, titulus.datum,
                       (memoriae_index)titulus.mensura) == ZEPHYRUM))
        {
            redde (s32)i;
        }
    }
    redde medulla_registrum_novum(functio, titulus);
}

interior s32
_bloccum_invenire (
    constans MedullaFunctio* functio,
                     OfficinaChorda  titulus)
{
    i32 i;
    i32 m = officina_xar_numerus(functio->blocci);

    per (i = ZEPHYRUM; i < m; i++)
    {
        constans MedullaBloccus* bloccus =
            (constans MedullaBloccus*)officina_xar_obtinere(functio->blocci,
                i);

        si (   bloccus->titulus.mensura == titulus.mensura
            && memcmp(bloccus->titulus.datum, titulus.datum,
                   (memoriae_index)titulus.mensura) == ZEPHYRUM)
        {
            redde (s32)i;
        }
    }
    redde -I;
}

interior s32
_op_invenire (
    OfficinaChorda verbum)
{
    s32 i;

    per (i = ZEPHYRUM; i < (s32)MEDULLA_OP_NUMERUS; i++)
    {
        si (_verbum_aequale(verbum, OP_NOMINA[i]))
        {
            redde i;
        }
    }
    redde -I;
}

interior s32
_typum_invenire (
    OfficinaChorda verbum)
{
    s32 i;

    per (i = ZEPHYRUM; i < (s32)MEDULLA_TYPUS_NUMERUS; i++)
    {
        si (_verbum_aequale(verbum, TYPI_NOMINA[i]))
        {
            redde i;
        }
    }
    redde -I;
}

/* numerus: fluitans si spatium characterum '.'/'e'/'E' continet */
interior b32
_numerum_legere (
              OfficinaChorda  linea,
                 i32* cursor,
    MedullaOperandum* out)
{
    i32 finis    = *cursor;
    b32 fluitat  = FALSUM;

    si (_aspicere(linea, finis) == '-')
    {
        finis++;
    }
    dum (finis < linea.mensura)
    {
        character c = (character)linea.datum[finis];

        si (c == ' ' || c == ',')
        {
            frange;
        }
        si (c == '.' || c == 'e' || c == 'E' || c == '+')
        {
            fluitat = VERUM;
        }
        finis++;
    }
    si (fluitat)
    {
        character littera[XLVIII];
              i32 longitudo = finis - *cursor;

        /* <tolera codex="SUBTRACTIO_COMPARATA" (>cursor numquam ultra finem (custos ansae vocantis) */
        si (   longitudo <= ZEPHYRUM
            || longitudo >= (i32)magnitudo(littera))
        {
            redde FALSUM;
        }
        memcpy(littera, linea.datum + *cursor,
            (memoriae_index)longitudo);
        littera[longitudo] = '\0';
        *out = medulla_op_immediatum_f(strtod(littera, NIHIL));
        *cursor = finis;
        redde VERUM;
    }
    {
        s64 valor;

        si (!_s64_legere(linea, cursor, &valor))
        {
            redde FALSUM;
        }
        *out = medulla_op_immediatum(valor);
        redde VERUM;
    }
}

interior b32
_operandum_legere (
        TextusLector* lector,
              OfficinaChorda  linea,
                 i32* cursor,
    MedullaOperandum* out)
{
    character c;

    _spatia_praeterire(linea, cursor);
    c = _aspicere(linea, *cursor);
    si (c == '%')
    {
        OfficinaChorda verbum;
           s32 index;

        (*cursor)++;
        verbum = _verbum_legere(linea, cursor);
        si (verbum.mensura == ZEPHYRUM || lector->functio == NIHIL)
        {
            redde FALSUM;
        }
        index = _registrum_invenire_aut_creare(lector->functio,
            verbum);
        si (index < ZEPHYRUM)
        {
            redde FALSUM;
        }
        *out = medulla_op_registrum(index);
        redde VERUM;
    }
    si (c == '$')
    {
        OfficinaChorda verbum;
           s32 index;

        (*cursor)++;
        verbum  = _verbum_legere(linea, cursor);
        index   = medulla_symbolum_internare(lector->modulus, verbum);
        si (index < ZEPHYRUM)
        {
            redde FALSUM;
        }
        *out = medulla_op_symbolum(index);
        redde VERUM;
    }
    si (c == '@')
    {
        OfficinaChorda verbum;
           s32 index;

        (*cursor)++;
        verbum = _verbum_legere(linea, cursor);
        si (lector->functio == NIHIL)
        {
            redde FALSUM;
        }
        index = _bloccum_invenire(lector->functio, verbum);
        si (index < ZEPHYRUM)
        {
            redde FALSUM;   /* bloccus ignotus */
        }
        *out = medulla_op_bloccum(index);
        redde VERUM;
    }
    si (c == '"')
    {
        OfficinaChorda causa;
           s32 index;

        si (!_chordam_citatam_legere(lector, linea, cursor, &causa))
        {
            redde FALSUM;
        }
        index = medulla_causam_internare(lector->modulus, causa);
        si (index < ZEPHYRUM)
        {
            redde FALSUM;
        }
        *out = medulla_op_causa(index);
        redde VERUM;
    }
    redde _numerum_legere(linea, cursor, out);
}

interior b32
_finis_lineae (
    OfficinaChorda linea,
       i32 cursor)
{
    _spatia_praeterire(linea, &cursor);
    redde cursor >= linea.mensura;
}

/* cifrae decimales ab initio usque ad finem aut non-cifram; FALSUM
 * si nulla aut nimis magna */
interior b32
_digitos_legere (
    OfficinaChorda  verbum,
       i32* k,
       i32* valor_out)
{
    i32 valor = ZEPHYRUM;
    b32 ullus = FALSUM;

    dum (   *k < verbum.mensura
         && _est_cifra((character)verbum.datum[*k]))
    {
        si (valor > 100000000)
        {
            redde FALSUM;
        }
        valor = valor * X + (i32)((character)verbum.datum[*k] - '0');
        (*k)++;
        ullus = VERUM;
    }
    *valor_out = valor;
    redde ullus;
}

/* verbum typi liminis (B4): s32 | aN | hKxT | rN | rhKxT */
interior b32
_limen_ex_verbo (
                 OfficinaChorda  verbum,
    MedullaTypusLiminis* limen)
{
    s32 scalaris  = _typum_invenire(verbum);
    i32 k         = ZEPHYRUM;

    limen->magnitudo_octetorum  = ZEPHYRUM;
    limen->hfa_typus            = MEDULLA_TYPUS_NIHIL;
    limen->est_reditus          = FALSUM;
    si (scalaris >= ZEPHYRUM)
    {
        limen->typus = scalaris;
        redde VERUM;
    }
    limen->typus = MEDULLA_TYPUS_AGGREGATUM;
    si (verbum.mensura == ZEPHYRUM)
    {
        redde FALSUM;
    }
    si ((character)verbum.datum[k] == 'r')
    {
        limen->est_reditus = VERUM;
        k++;
    }
    si (k < verbum.mensura && (character)verbum.datum[k] == 'h')
    {
           i32 membra;
        OfficinaChorda nomen_basis;
           s32 basis;

        k++;
        si (   !_digitos_legere(verbum, &k, &membra)
            || membra < I || membra > IV
            || k                          >= verbum.mensura
            || (character)verbum.datum[k] != 'x')
        {
            redde FALSUM;
        }
        k++;
        nomen_basis.datum    = verbum.datum + k;
        nomen_basis.mensura  = verbum.mensura - k;
        basis                = _typum_invenire(nomen_basis);
        si (   basis != (s32)MEDULLA_TYPUS_F32
            && basis != (s32)MEDULLA_TYPUS_F64)
        {
            redde FALSUM;
        }
        limen->hfa_typus = basis;
        limen->magnitudo_octetorum = membra
            * ((basis == (s32)MEDULLA_TYPUS_F32) ? (i32)IV
                                                  : (i32)VIII);
        redde VERUM;
    }
    si (!limen->est_reditus)
    {
        si ((character)verbum.datum[k] != 'a')
        {
            redde FALSUM;
        }
        k++;
    }
    redde _digitos_legere(verbum, &k, &limen->magnitudo_octetorum)
        && k == verbum.mensura
        && limen->magnitudo_octetorum > ZEPHYRUM;
}

/* "T operandum" -> in stivam typatam; -I in errore, aliter index */
interior s32
_argumentum_typatum_legere (
    TextusLector* lector,
          OfficinaChorda  linea,
             i32* cursor)
{
       MedullaOperandum argumentum;
    MedullaTypusLiminis limen;
                 OfficinaChorda verbum;

    _spatia_praeterire(linea, cursor);
    verbum = _verbum_legere(linea, cursor);
    si (   !_limen_ex_verbo(verbum, &limen)
        || _aspicere(linea, *cursor) != ' '
        || !_operandum_legere(lector, linea, cursor, &argumentum))
    {
        redde -I;   /* typus argumenti absens aut malus */
    }
    redde medulla_operanda_typata_addere(lector->functio, &argumentum,
        &limen, I);
}

interior b32
_instructionem_legere (
    TextusLector* lector,
          OfficinaChorda  linea)
{
                  i32 cursor = ZEPHYRUM;
    MedullaInstructio instructio;
               OfficinaChorda verbum;

    memset(&instructio, ZEPHYRUM, magnitudo(MedullaInstructio));
    instructio.typus           = MEDULLA_TYPUS_NIHIL;
    instructio.typus_secundus  = MEDULLA_TYPUS_NIHIL;
    instructio.destinatio      = -I;
    instructio.extra_index     = -I;
    instructio.argumenta_fixa  = -I;
    instructio.a               = medulla_op_nihil();
    instructio.b               = medulla_op_nihil();
    instructio.c               = medulla_op_nihil();

    _spatia_praeterire(linea, &cursor);
    si (_aspicere(linea, cursor) == '%')
    {
        cursor++;
        verbum = _verbum_legere(linea, &cursor);
        si (verbum.mensura == ZEPHYRUM)
        {
            redde FALSUM;
        }
        instructio.destinatio = _registrum_invenire_aut_creare(
            lector->functio, verbum);
        si (instructio.destinatio < ZEPHYRUM)
        {
            redde FALSUM;
        }
        _spatia_praeterire(linea, &cursor);
        si (_aspicere(linea, cursor) != '=')
        {
            redde FALSUM;
        }
        cursor++;
        _spatia_praeterire(linea, &cursor);
    }

    /* op[.typus[.typus]] */
    verbum = _verbum_legere(linea, &cursor);
    {
           s32 punctum_a = -I;   /* index puncti; -I absens (s32!) */
           s32 punctum_b = -I;
           i32 k;
        OfficinaChorda pars;

        per (k = ZEPHYRUM; k < verbum.mensura; k++)
        {
            si ((character)verbum.datum[k] == '.')
            {
                si (punctum_a < ZEPHYRUM)
                {
                    punctum_a = (s32)k;
                }
                alioquin si (punctum_b < ZEPHYRUM)
                {
                    punctum_b = (s32)k;
                }
                alioquin
                {
                    redde FALSUM;
                }
            }
        }
        pars.datum = verbum.datum;
        pars.mensura = (punctum_a >= ZEPHYRUM) ? (i32)punctum_a
                                               : verbum.mensura;
        instructio.op = _op_invenire(pars);
        si (instructio.op < ZEPHYRUM)
        {
            redde FALSUM;
        }
        si (punctum_a >= ZEPHYRUM)
        {
            i32 finis_partis = (punctum_b >= ZEPHYRUM)
                ? (i32)punctum_b : verbum.mensura;

            pars.datum        = verbum.datum + punctum_a + I;
            pars.mensura      = finis_partis - (i32)punctum_a - I;
            instructio.typus  = _typum_invenire(pars);
            si (instructio.typus < ZEPHYRUM)
            {
                redde FALSUM;
            }
        }
        si (punctum_b >= ZEPHYRUM)
        {
            pars.datum = verbum.datum + punctum_b + I;
            pars.mensura = verbum.mensura - (i32)punctum_b - I;
            instructio.typus_secundus = _typum_invenire(pars);
            si (instructio.typus_secundus < ZEPHYRUM)
            {
                redde FALSUM;
            }
        }
    }

    si (instructio.op == (s32)MEDULLA_OP_RAMUS)
    {
        si (!_operandum_legere(lector, linea, &cursor,
                &instructio.a))
        {
            redde FALSUM;
        }
        _spatia_praeterire(linea, &cursor);
        si (   _aspicere(linea, cursor)     != '-'
            || _aspicere(linea, cursor + I) != '>')
        {
            redde FALSUM;
        }
        cursor += II;
        si (!_operandum_legere(lector, linea, &cursor,
                &instructio.b))
        {
            redde FALSUM;
        }
        _spatia_praeterire(linea, &cursor);
        si (_aspicere(linea, cursor) != '|')
        {
            redde FALSUM;
        }
        cursor++;
        si (!_operandum_legere(lector, linea, &cursor,
                &instructio.c))
        {
            redde FALSUM;
        }
    }
    alioquin si (instructio.op == (s32)MEDULLA_OP_VOCARE)
    {
        si (!_operandum_legere(lector, linea, &cursor,
                &instructio.a))
        {
            redde FALSUM;
        }
        /* ", T x" fixa; " ..." semel; variadica: prima post
         * spatium, ceterae post ", " (B4) */
        instructio.extra_numerus   = ZEPHYRUM;
        instructio.argumenta_fixa  = -I;
        per (;;)
        {
            b32 legendum = FALSUM;
            s32 index;

            _spatia_praeterire(linea, &cursor);
            si (cursor >= linea.mensura)
            {
                frange;
            }
            si (_aspicere(linea, cursor) == ',')
            {
                si (   instructio.argumenta_fixa
                       == instructio.extra_numerus)
                {
                    redde FALSUM;   /* " ... ," */
                }
                cursor++;
                legendum = VERUM;
            }
            alioquin si (   _aspicere(linea, cursor)      == '.'
                         && _aspicere(linea, cursor + I)  == '.'
                         && _aspicere(linea, cursor + II) == '.'
                         && instructio.argumenta_fixa < ZEPHYRUM)
            {
                cursor                     += III;
                instructio.argumenta_fixa  = instructio.extra_numerus;
                _spatia_praeterire(linea, &cursor);
                si (   cursor                   >= linea.mensura
                    || _aspicere(linea, cursor) == ',')
                {
                    perge;   /* finis aut "... ," (supra recusatur) */
                }
                legendum = VERUM;
            }
            si (!legendum)
            {
                redde FALSUM;
            }
            index = _argumentum_typatum_legere(lector, linea,
                &cursor);
            si (index < ZEPHYRUM)
            {
                redde FALSUM;
            }
            si (instructio.extra_numerus == ZEPHYRUM)
            {
                instructio.extra_index = index;
            }
            instructio.extra_numerus++;
        }
    }
    alioquin si (!_finis_lineae(linea, cursor))
    {
        /* usque ad tres operanda virgulis separata */
        si (!_operandum_legere(lector, linea, &cursor,
                &instructio.a))
        {
            redde FALSUM;
        }
        _spatia_praeterire(linea, &cursor);
        si (_aspicere(linea, cursor) == ',')
        {
            cursor++;
            si (!_operandum_legere(lector, linea, &cursor,
                    &instructio.b))
            {
                redde FALSUM;
            }
            _spatia_praeterire(linea, &cursor);
            si (_aspicere(linea, cursor) == ',')
            {
                cursor++;
                si (!_operandum_legere(lector, linea, &cursor,
                        &instructio.c))
                {
                    redde FALSUM;
                }
            }
        }
    }

    si (!_finis_lineae(linea, cursor))
    {
        redde FALSUM;   /* reliquiae post instructionem */
    }
    redde medulla_emittere(lector->functio, lector->bloccus,
        &instructio);
}

/* praescandere tituli bloccorum usque ad terminum functionis */
interior b32
_bloccos_praescandere (
    TextusLector* lector)
{
    i32 i;
    i32 m = officina_xar_numerus(lector->lineae);

    per (i = lector->positio + I; i < m; i++)
    {
        constans TextusLinea* linea =
            (constans TextusLinea*)officina_xar_obtinere(lector->lineae, i);
              i32 cursor = ZEPHYRUM;
        character c;

        _spatia_praeterire(linea->textus, &cursor);
        c = _aspicere(linea->textus, cursor);
        si (c == '@')
        {
            OfficinaChorda verbum;

            cursor++;
            verbum = _verbum_legere(linea->textus, &cursor);
            si (   verbum.mensura                   == ZEPHYRUM
                || _aspicere(linea->textus, cursor) != ':'
                || medulla_bloccum_creare(lector->functio, verbum)
                    < ZEPHYRUM)
            {
                lector->linea_erroris = linea->numerus;
                redde FALSUM;
            }
        }
        alioquin si (c != '%')
        {
            OfficinaChorda verbum = _verbum_legere(linea->textus, &cursor);

            si (   _verbum_aequale(verbum, "functio")
                || _verbum_aequale(verbum, "datum")
                || _verbum_aequale(verbum, "modulus")
                || _verbum_aequale(verbum, "externum"))
            {
                frange;
            }
        }
    }
    redde VERUM;
}

interior b32
_functionem_legere (
    TextusLector* lector,
          OfficinaChorda  linea,
             i32  cursor)
{
                 OfficinaChorda titulus;
    MedullaTypusLiminis typi_parametrorum[XXXII];
                 OfficinaChorda tituli_parametrorum[XXXII];
                    s32 numerus_parametrorum  = ZEPHYRUM;
                    b32 variadica             = FALSUM;
                    s32 typus_reditus;
                    s32 i;

    _spatia_praeterire(linea, &cursor);
    si (_aspicere(linea, cursor) != '$')
    {
        redde FALSUM;
    }
    cursor++;
    titulus = _verbum_legere(linea, &cursor);
    _spatia_praeterire(linea, &cursor);
    si (_aspicere(linea, cursor) != '(')
    {
        redde FALSUM;
    }
    cursor++;
    _spatia_praeterire(linea, &cursor);
    dum (_aspicere(linea, cursor) != ')')
    {
        si (numerus_parametrorum > ZEPHYRUM || variadica)
        {
            si (_aspicere(linea, cursor) != ',')
            {
                redde FALSUM;
            }
            cursor++;
            _spatia_praeterire(linea, &cursor);
        }
        si (_aspicere(linea, cursor) == '.')
        {
            /* "..." */
            si (   _aspicere(linea, cursor + I)  != '.'
                || _aspicere(linea, cursor + II) != '.')
            {
                redde FALSUM;
            }
            cursor     += III;
            variadica  = VERUM;
            _spatia_praeterire(linea, &cursor);
            perge;
        }
        si (numerus_parametrorum
            >= (s32)(magnitudo(typi_parametrorum)
                     / magnitudo(typi_parametrorum[ZEPHYRUM])))
        {
            redde FALSUM;
        }
        {
            OfficinaChorda verbum = _verbum_legere(linea, &cursor);

            si (!_limen_ex_verbo(verbum,
                    &typi_parametrorum[numerus_parametrorum]))
            {
                redde FALSUM;
            }
            _spatia_praeterire(linea, &cursor);
            si (_aspicere(linea, cursor) != '%')
            {
                redde FALSUM;
            }
            cursor++;
            tituli_parametrorum[numerus_parametrorum] =
                _verbum_legere(linea, &cursor);
            numerus_parametrorum++;
            _spatia_praeterire(linea, &cursor);
        }
    }
    cursor++;   /* ')' */
    _spatia_praeterire(linea, &cursor);
    si (   _aspicere(linea, cursor)     != '-'
        || _aspicere(linea, cursor + I) != '>')
    {
        redde FALSUM;
    }
    cursor += II;
    _spatia_praeterire(linea, &cursor);
    {
        OfficinaChorda verbum = _verbum_legere(linea, &cursor);

        si (_verbum_aequale(verbum, "vacuum"))
        {
            typus_reditus = MEDULLA_TYPUS_NIHIL;
        }
        alioquin
        {
            typus_reditus = _typum_invenire(verbum);
            si (typus_reditus < ZEPHYRUM)
            {
                redde FALSUM;
            }
        }
    }
    si (!_finis_lineae(linea, cursor))
    {
        redde FALSUM;
    }

    lector->functio = medulla_functionem_creare(lector->modulus,
        titulus, typus_reditus, variadica);
    lector->datum    = NIHIL;
    lector->bloccus  = -I;
    si (lector->functio == NIHIL)
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < numerus_parametrorum; i++)
    {
        b32 aggregatum = typi_parametrorum[i].typus
            == MEDULLA_TYPUS_AGGREGATUM;
        MedullaParametrum* parametrum;

        /* aggregatum: registrum inscriptionem (i64) tenet */
        si (medulla_parametrum_addere(lector->functio,
                tituli_parametrorum[i],
                aggregatum ? (s32)MEDULLA_TYPUS_I64
                           : typi_parametrorum[i].typus)
            < ZEPHYRUM)
        {
            redde FALSUM;
        }
        parametrum = (MedullaParametrum*)officina_xar_obtinere(
            lector->functio->parametra, (i32)i);
        parametrum->limen = typi_parametrorum[i];
    }
    redde _bloccos_praescandere(lector);
}

/* externum $titulus (T, ...) -> T: post modulum, ante functionem
 * datumve primum (B4); symbolum novum EXTERNUM, signatura semel */
interior b32
_externum_legere (
    TextusLector* lector,
          OfficinaChorda  linea,
             i32  cursor)
{
              OfficinaChorda titulus;
    MedullaSignatura signatura;
                 s32 symbolum;

    si (   officina_xar_numerus(lector->modulus->functiones) > ZEPHYRUM
        || officina_xar_numerus(lector->modulus->data) > ZEPHYRUM)
    {
        redde FALSUM;   /* externum post functionem aut datum */
    }
    signatura.est_variadica = FALSUM;
    signatura.parametra = officina_xar_creare(lector->piscina,
        (i32)magnitudo(MedullaTypusLiminis));
    si (signatura.parametra == NIHIL)
    {
        redde FALSUM;
    }
    _spatia_praeterire(linea, &cursor);
    si (_aspicere(linea, cursor) != '$')
    {
        redde FALSUM;
    }
    cursor++;
    titulus = _verbum_legere(linea, &cursor);
    _spatia_praeterire(linea, &cursor);
    si (_aspicere(linea, cursor) != '(')
    {
        redde FALSUM;
    }
    cursor++;
    _spatia_praeterire(linea, &cursor);
    dum (_aspicere(linea, cursor) != ')')
    {
        MedullaTypusLiminis* limen;

        si (signatura.est_variadica)
        {
            redde FALSUM;   /* nihil post "..." */
        }
        si (officina_xar_numerus(signatura.parametra) > ZEPHYRUM)
        {
            si (_aspicere(linea, cursor) != ',')
            {
                redde FALSUM;
            }
            cursor++;
            _spatia_praeterire(linea, &cursor);
        }
        si (   _aspicere(linea, cursor)      == '.'
            && _aspicere(linea, cursor + I)  == '.'
            && _aspicere(linea, cursor + II) == '.')
        {
            cursor                   += III;
            signatura.est_variadica  = VERUM;
            _spatia_praeterire(linea, &cursor);
            perge;
        }
        limen = (MedullaTypusLiminis*)officina_xar_addere(signatura.parametra);
        si (   limen == NIHIL
            || !_limen_ex_verbo(_verbum_legere(linea, &cursor), limen))
        {
            redde FALSUM;
        }
        _spatia_praeterire(linea, &cursor);
    }
    cursor++;   /* ')' */
    _spatia_praeterire(linea, &cursor);
    si (   _aspicere(linea, cursor)     != '-'
        || _aspicere(linea, cursor + I) != '>')
    {
        redde FALSUM;
    }
    cursor += II;
    _spatia_praeterire(linea, &cursor);
    {
        OfficinaChorda verbum = _verbum_legere(linea, &cursor);

        si (_verbum_aequale(verbum, "vacuum"))
        {
            signatura.typus_reditus = MEDULLA_TYPUS_NIHIL;
        }
        alioquin
        {
            signatura.typus_reditus = _typum_invenire(verbum);
            si (signatura.typus_reditus < ZEPHYRUM)
            {
                redde FALSUM;
            }
        }
    }
    si (!_finis_lineae(linea, cursor))
    {
        redde FALSUM;
    }
    symbolum = medulla_symbolum_internare(lector->modulus, titulus);
    si (symbolum < ZEPHYRUM)
    {
        redde FALSUM;
    }
    /* signatura iam posita (externum duplex) -> -I */
    redde medulla_signaturam_ponere(lector->modulus, symbolum,
        &signatura) >= ZEPHYRUM;
}

interior b32
_datum_legere (
    TextusLector* lector,
          OfficinaChorda  linea,
             i32  cursor)
{
    OfficinaChorda titulus;
       s64 magnitudo_octetorum;
       s64 ordinatio;
    OfficinaChorda verbum;

    _spatia_praeterire(linea, &cursor);
    si (_aspicere(linea, cursor) != '$')
    {
        redde FALSUM;
    }
    cursor++;
    titulus = _verbum_legere(linea, &cursor);
    _spatia_praeterire(linea, &cursor);
    verbum = _verbum_legere(linea, &cursor);
    si (!_verbum_aequale(verbum, "magnitudo"))
    {
        redde FALSUM;
    }
    _spatia_praeterire(linea, &cursor);
    si (!_s64_legere(linea, &cursor, &magnitudo_octetorum))
    {
        redde FALSUM;
    }
    _spatia_praeterire(linea, &cursor);
    verbum = _verbum_legere(linea, &cursor);
    si (!_verbum_aequale(verbum, "ordinatio"))
    {
        redde FALSUM;
    }
    _spatia_praeterire(linea, &cursor);
    si (   !_s64_legere(linea, &cursor, &ordinatio)
        || !_finis_lineae(linea, cursor))
    {
        redde FALSUM;
    }
    lector->datum = medulla_datum_creare(lector->modulus, titulus,
        (i32)magnitudo_octetorum, (i32)ordinatio);
    lector->functio      = NIHIL;
    lector->bloccus      = -I;
    lector->offset_dati  = ZEPHYRUM;
    redde lector->datum != NIHIL;
}

interior s32
_cifra_hex (
    character c)
{
    si (c >= '0' && c <= '9')
    {
        redde (s32)(c - '0');
    }
    si (c >= 'a' && c <= 'f')
    {
        redde (s32)(c - 'a') + X;
    }
    redde -I;
}

interior b32
_octetos_legere (
    TextusLector* lector,
          OfficinaChorda  linea,
             i32  cursor)
{
     i8 octeti[LXIV];
    i32 numerus = ZEPHYRUM;

    per (;;)
    {
        s32 altum;
        s32 imum;

        _spatia_praeterire(linea, &cursor);
        si (cursor >= linea.mensura)
        {
            frange;
        }
        altum  = _cifra_hex(_aspicere(linea, cursor));
        imum   = _cifra_hex(_aspicere(linea, cursor + I));
        si (   altum < ZEPHYRUM || imum < ZEPHYRUM
            || numerus >= (i32)magnitudo(octeti))
        {
            redde FALSUM;
        }
        octeti[numerus] = (i8)(altum * XVI + imum);
        numerus++;
        cursor += II;
    }
    si (numerus == ZEPHYRUM)
    {
        redde FALSUM;
    }
    si (!medulla_datum_scribere(lector->datum, lector->offset_dati,
            octeti, (i32)numerus))
    {
        redde FALSUM;
    }
    lector->offset_dati += (i32)numerus;
    redde VERUM;
}

interior b32
_relocationem_legere (
    TextusLector* lector,
          OfficinaChorda  linea,
             i32  cursor)
{
       s64 offset;
    OfficinaChorda titulus;
       s32 symbolum;

    _spatia_praeterire(linea, &cursor);
    si (!_s64_legere(linea, &cursor, &offset))
    {
        redde FALSUM;
    }
    _spatia_praeterire(linea, &cursor);
    si (_aspicere(linea, cursor) != '$')
    {
        redde FALSUM;
    }
    cursor++;
    titulus = _verbum_legere(linea, &cursor);
    si (!_finis_lineae(linea, cursor))
    {
        redde FALSUM;
    }
    symbolum = medulla_symbolum_internare(lector->modulus, titulus);
    si (symbolum < ZEPHYRUM || offset < ZEPHYRUM)
    {
        redde FALSUM;
    }
    redde medulla_relocationem_addere(lector->datum, (i32)offset,
        symbolum);
}

interior b32
_lineam_tractare (
            TextusLector* lector,
    constans TextusLinea* linea)
{
          i32 cursor = ZEPHYRUM;
    character c;
       OfficinaChorda verbum;

    _spatia_praeterire(linea->textus, &cursor);
    c = _aspicere(linea->textus, cursor);

    si (c == '@')
    {
        s32 index;

        si (lector->functio == NIHIL)
        {
            redde FALSUM;
        }
        cursor++;
        verbum = _verbum_legere(linea->textus, &cursor);
        si (   _aspicere(linea->textus, cursor) != ':'
            || !_finis_lineae(linea->textus, cursor + I))
        {
            redde FALSUM;
        }
        index = _bloccum_invenire(lector->functio, verbum);
        si (index < ZEPHYRUM)
        {
            redde FALSUM;
        }
        lector->bloccus = index;
        redde VERUM;
    }
    si (c == '%')
    {
        si (lector->functio == NIHIL || lector->bloccus < ZEPHYRUM)
        {
            redde FALSUM;
        }
        redde _instructionem_legere(lector, linea->textus);
    }

    {
        i32 cursor_verbi = cursor;

        verbum = _verbum_legere(linea->textus, &cursor_verbi);
        si (_verbum_aequale(verbum, "modulus"))
        {
            OfficinaChorda titulus;

            si (lector->modulus != NIHIL)
            {
                redde FALSUM;
            }
            _spatia_praeterire(linea->textus, &cursor_verbi);
            si (   !_chordam_citatam_legere(lector, linea->textus,
                    &cursor_verbi, &titulus)
                || !_finis_lineae(linea->textus, cursor_verbi))
            {
                redde FALSUM;
            }
            lector->modulus = medulla_modulum_creare(
                lector->piscina, titulus);
            redde lector->modulus != NIHIL;
        }
        si (lector->modulus == NIHIL)
        {
            redde FALSUM;
        }
        si (_verbum_aequale(verbum, "externum"))
        {
            redde _externum_legere(lector, linea->textus,
                cursor_verbi);
        }
        si (_verbum_aequale(verbum, "functio"))
        {
            redde _functionem_legere(lector, linea->textus,
                cursor_verbi);
        }
        si (_verbum_aequale(verbum, "datum"))
        {
            redde _datum_legere(lector, linea->textus,
                cursor_verbi);
        }
        si (_verbum_aequale(verbum, "octeti"))
        {
            si (lector->datum == NIHIL)
            {
                redde FALSUM;
            }
            redde _octetos_legere(lector, linea->textus,
                cursor_verbi);
        }
        si (_verbum_aequale(verbum, "relocatio"))
        {
            si (lector->datum == NIHIL)
            {
                redde FALSUM;
            }
            redde _relocationem_legere(lector, linea->textus,
                cursor_verbi);
        }
        /* instructio sine destinatione (salire/redde/...) */
        si (lector->functio == NIHIL || lector->bloccus < ZEPHYRUM)
        {
            redde FALSUM;
        }
        redde _instructionem_legere(lector, linea->textus);
    }
}

MedullaModulus*
medulla_textum_legere (
    OfficinaPiscina* piscina,
     OfficinaChorda  textus,
        i32* linea_erroris)
{
    TextusLector lector;
             i32 i;
             i32 m;
             i32 initium         = ZEPHYRUM;
             i32 numerus_lineae  = I;

    si (linea_erroris != NIHIL)
    {
        *linea_erroris = ZEPHYRUM;
    }
    si (piscina == NIHIL)
    {
        redde NIHIL;
    }
    memset(&lector, ZEPHYRUM, magnitudo(TextusLector));
    lector.piscina  = piscina;
    lector.bloccus  = -I;
    lector.lineae   = officina_xar_creare(piscina, (i32)magnitudo(TextusLinea));
    si (lector.lineae == NIHIL)
    {
        redde NIHIL;
    }

    /* findere in lineas; vacuas et commenta (;) praetermittere */
    per (i = ZEPHYRUM; i <= textus.mensura; i++)
    {
        si (   i                          == textus.mensura
            || (character)textus.datum[i] == '\n')
        {
            OfficinaChorda contenta;
               i32 cursor = ZEPHYRUM;

            contenta.datum    = textus.datum + initium;
            contenta.mensura  = i - initium;
            _spatia_praeterire(contenta, &cursor);
            si (   cursor < contenta.mensura
                && (character)contenta.datum[cursor] != ';')
            {
                TextusLinea* sedes =
                    (TextusLinea*)officina_xar_addere(lector.lineae);

                si (sedes == NIHIL)
                {
                    redde NIHIL;
                }
                sedes->textus   = contenta;
                sedes->numerus  = numerus_lineae;
            }
            initium = i + I;
            numerus_lineae++;
        }
    }

    m = officina_xar_numerus(lector.lineae);
    per (i = ZEPHYRUM; i < m; i++)
    {
        constans TextusLinea* linea =
            (constans TextusLinea*)officina_xar_obtinere(lector.lineae, i);

        lector.positio = i;
        si (!_lineam_tractare(&lector, linea))
        {
            si (linea_erroris != NIHIL)
            {
                *linea_erroris = (lector.linea_erroris > ZEPHYRUM)
                    ? lector.linea_erroris : linea->numerus;
            }
            redde NIHIL;
        }
    }
    si (lector.modulus == NIHIL && linea_erroris != NIHIL)
    {
        *linea_erroris = numerus_lineae - I;
    }
    redde lector.modulus;
}

/* ================= ex officina/fontes/officina_regio.c ================= */

/* basis fixa: determinismus (interview Q9). 0x300000000000 =
 * spatium altum, liberum in macOS arm64; si mmap eam non dat,
 * regio_generare NIHIL reddit (numquam basim aliam tacite). */
#define REGIO_BASIS_VALOR   ((memoriae_index)0x300000000000UL)
#define REGIO_TOTA          ((memoriae_index)0x1000000000UL)  /* 64GB */
#define REGIO_GLOBALIA_MAG  ((memoriae_index)0x200000000UL)   /*  8GB */
#define REGIO_STIVA_MAG     ((memoriae_index)0x100000000UL)   /*  4GB */

#define ACERVUS_ORDINATIO   ((memoriae_index)16)
#define ACERVUS_VENENUM_ALLOCATIONIS  0xAA
#define ACERVUS_VENENUM_LIBERATIONIS  0xDD

/* caput ante quemque locellum acervi; XVI octeti - fructus manet
 * XVI-ordinatus */
nomen structura CaputAcervi CaputAcervi;
structura CaputAcervi {
    memoriae_index  magnitudo_cum_vexillo;  /* payload; bit 0 = liber */
       CaputAcervi* sequens_liber;          /* index liber (si liber) */
};

structura Regio {
    OfficinaPiscina* piscina;
         i8* basis;
        b32  custodia;

    /* globalia */
                i8* globalia_initium;
    memoriae_index  globalia_cursor;       /* offset intra aream */

    /* stiva */
    i8* stiva_initium;

    /* acervus */
                i8* acervus_initium;
    memoriae_index  acervus_magnitudo;
    memoriae_index  acervus_cursor;        /* offset (fines cumuli) */
       CaputAcervi* index_liber;

    /* census */
    memoriae_index acervus_octeti_usi;
    memoriae_index acervus_apex;
    memoriae_index numerus_allocationum;
    memoriae_index numerus_liberationum;
};


/* ==================================================
 * Vita
 * ================================================== */

Regio*
regio_generare (
    OfficinaPiscina* piscina)
{
     Regio* regio;
    vacuum* datus;

    si (piscina == NIHIL)
    {
        redde NIHIL;
    }

    datus = mmap((vacuum*)REGIO_BASIS_VALOR, REGIO_TOTA,
        PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
    si (datus == MAP_FAILED)
    {
        redde NIHIL;
    }
    si (datus != (vacuum*)REGIO_BASIS_VALOR)
    {
        /* basis aliena: determinismus periret - honeste recusa */
        munmap(datus, REGIO_TOTA);
        redde NIHIL;
    }

    regio = officina_piscina_allocare(piscina, magnitudo(Regio));
    si (regio == NIHIL)
    {
        munmap(datus, REGIO_TOTA);
        redde NIHIL;
    }
    memset(regio, ZEPHYRUM, magnitudo(Regio));

    regio->piscina   = piscina;
    regio->basis     = (i8*)datus;
    regio->custodia  = FALSUM;

    regio->globalia_initium  = regio->basis;
    regio->globalia_cursor   = ZEPHYRUM;

    regio->stiva_initium = regio->basis + REGIO_GLOBALIA_MAG;

    regio->acervus_initium = regio->stiva_initium + REGIO_STIVA_MAG;
    regio->acervus_magnitudo = REGIO_TOTA - REGIO_GLOBALIA_MAG
        - REGIO_STIVA_MAG;
    regio->acervus_cursor  = ZEPHYRUM;
    regio->index_liber     = NIHIL;

    redde regio;
}

vacuum
regio_destruere (
    Regio* regio)
{
    si (regio == NIHIL)
    {
        redde;
    }
    munmap((vacuum*)regio->basis, REGIO_TOTA);
    regio->basis = NIHIL;
}


/* ==================================================
 * Fines + custodia
 * ================================================== */

vacuum*
regio_basis (
    constans Regio* regio)
{
    redde (vacuum*)regio->basis;
}

memoriae_index
regio_magnitudo_tota (
    constans Regio* regio)
{
    (vacuum)regio;
    redde REGIO_TOTA;
}

b32
regio_continet (
     constans Regio* regio,
    constans vacuum* locus)
{
    constans i8* p = (constans i8*)locus;

    si (regio == NIHIL || regio->basis == NIHIL)
    {
        redde FALSUM;
    }
    redde (b32)(p >= regio->basis && p < regio->basis + REGIO_TOTA);
}

vacuum
regio_custodiam_ponere (
    Regio* regio,
      b32  custodia)
{
    regio->custodia = custodia;
}

b32
regio_custodia (
    constans Regio* regio)
{
    redde regio->custodia;
}


/* ==================================================
 * Globalia
 * ================================================== */

vacuum*
regio_globalia_allocare (
             Regio* regio,
    memoriae_index  magnitudo_octetorum,
    memoriae_index  ordinatio)
{
    memoriae_index  cursor;
                i8* fructus;

    si (regio == NIHIL || magnitudo_octetorum == ZEPHYRUM)
    {
        redde NIHIL;
    }
    si (ordinatio == ZEPHYRUM)
    {
        ordinatio = I;
    }

    /* rotundare cursorem ad ordinationem (potestas duorum) */
    cursor = (regio->globalia_cursor + ordinatio - I)
        & ~(ordinatio - I);
    si (cursor + magnitudo_octetorum > REGIO_GLOBALIA_MAG)
    {
        redde NIHIL;
    }

    fructus                 = regio->globalia_initium + cursor;
    regio->globalia_cursor  = cursor + magnitudo_octetorum;
    redde (vacuum*)fructus;
}

memoriae_index
regio_globalia_usus (
    constans Regio* regio)
{
    redde regio->globalia_cursor;
}


/* ==================================================
 * Stiva
 * ================================================== */

vacuum*
regio_stiva_initium (
    constans Regio* regio)
{
    redde (vacuum*)regio->stiva_initium;
}

memoriae_index
regio_stiva_magnitudo_octetorum (
    constans Regio* regio)
{
    (vacuum)regio;
    redde REGIO_STIVA_MAG;
}


/* ==================================================
 * Acervus
 * ================================================== */

interior memoriae_index
_rotundare_xvi (
    memoriae_index n)
{
    redde (n + ACERVUS_ORDINATIO - I) & ~(ACERVUS_ORDINATIO - I);
}

interior CaputAcervi*
_caput_de_loco (
    vacuum* locus)
{
    redde (CaputAcervi*)(vacuum*)((i8*)locus
        - magnitudo(CaputAcervi));
}

interior vacuum*
_locus_de_capite (
    CaputAcervi* caput)
{
    redde (vacuum*)((i8*)(vacuum*)caput
        + magnitudo(CaputAcervi));
}

interior memoriae_index
_caput_magnitudo (
    constans CaputAcervi* caput)
{
    redde caput->magnitudo_cum_vexillo & ~(memoriae_index)I;
}

interior b32
_caput_liber (
    constans CaputAcervi* caput)
{
    redde (b32)(caput->magnitudo_cum_vexillo & (memoriae_index)I);
}

/* validitas capitis: intra acervum usum, magnitudo sana */
interior b32
_caput_validum (
          constans Regio* regio,
    constans CaputAcervi* caput)
{
       constans i8* p = (constans i8*)(constans vacuum*)caput;
    memoriae_index  m;

    si (   p < regio->acervus_initium
        || p >= regio->acervus_initium + regio->acervus_cursor)
    {
        redde FALSUM;
    }
    si ((memoriae_index)(p - regio->acervus_initium)
        % ACERVUS_ORDINATIO != ZEPHYRUM)
    {
        redde FALSUM;
    }
    m = _caput_magnitudo(caput);
    si (   m == ZEPHYRUM || m % ACERVUS_ORDINATIO != ZEPHYRUM
        || m > regio->acervus_cursor)
    {
        redde FALSUM;
    }
    redde VERUM;
}

vacuum*
regio_allocare (
             Regio* regio,
    memoriae_index  n)
{
       CaputAcervi* caput;
       CaputAcervi* prior;
            vacuum* fructus;
    memoriae_index  rotundata;

    si (regio == NIHIL || n == ZEPHYRUM)
    {
        redde NIHIL;
    }
    rotundata = _rotundare_xvi(n);

    /* primus-aptus in indice libero */
    prior = NIHIL;
    caput = regio->index_liber;
    dum (caput != NIHIL)
    {
        si (_caput_magnitudo(caput) >= rotundata)
        {
            frange;
        }
        prior = caput;
        caput = caput->sequens_liber;
    }

    si (caput != NIHIL)
    {
        /* evellere de indice */
        si (prior == NIHIL)
        {
            regio->index_liber = caput->sequens_liber;
        }
        alioquin
        {
            prior->sequens_liber = caput->sequens_liber;
        }

        /* scindere si residuum locellum integrum fert */
        si (_caput_magnitudo(caput) >= rotundata
            + magnitudo(CaputAcervi) + ACERVUS_ORDINATIO)
        {
               CaputAcervi* residuum;
            memoriae_index  magnitudo_residui;

            magnitudo_residui = _caput_magnitudo(caput) - rotundata
                - magnitudo(CaputAcervi);
            residuum =
                (CaputAcervi*)(vacuum*)((i8*)_locus_de_capite(caput)
                + rotundata);
            residuum->magnitudo_cum_vexillo = magnitudo_residui
                | (memoriae_index)I;
            residuum->sequens_liber  = regio->index_liber;
            regio->index_liber       = residuum;

            caput->magnitudo_cum_vexillo = rotundata;
        }
        alioquin
        {
            caput->magnitudo_cum_vexillo = _caput_magnitudo(caput);
        }
        caput->sequens_liber = NIHIL;
    }
    alioquin
    {
        /* cumulus crescit */
        memoriae_index opus = magnitudo(CaputAcervi) + rotundata;

        si (regio->acervus_cursor + opus > regio->acervus_magnitudo)
        {
            redde NIHIL;
        }
        caput = (CaputAcervi*)(vacuum*)(regio->acervus_initium
            + regio->acervus_cursor);
        regio->acervus_cursor         += opus;
        caput->magnitudo_cum_vexillo  = rotundata;
        caput->sequens_liber          = NIHIL;
    }

    fructus                    = _locus_de_capite(caput);
    regio->acervus_octeti_usi  += _caput_magnitudo(caput);
    si (regio->acervus_octeti_usi > regio->acervus_apex)
    {
        regio->acervus_apex = regio->acervus_octeti_usi;
    }
    regio->numerus_allocationum += I;

    si (regio->custodia)
    {
        memset(fructus, ACERVUS_VENENUM_ALLOCATIONIS,
            _caput_magnitudo(caput));
    }
    redde fructus;
}

b32
regio_liberare (
     Regio* regio,
    vacuum* locus)
{
    CaputAcervi* caput;

    si (regio == NIHIL || locus == NIHIL)
    {
        redde FALSUM;
    }
    caput = _caput_de_loco(locus);
    si (!_caput_validum(regio, caput) || _caput_liber(caput))
    {
        redde FALSUM;
    }

    si (regio->custodia)
    {
        memset(locus, ACERVUS_VENENUM_LIBERATIONIS,
            _caput_magnitudo(caput));
    }

    regio->acervus_octeti_usi    -= _caput_magnitudo(caput);
    regio->numerus_liberationum  += I;

    caput->magnitudo_cum_vexillo  |= (memoriae_index)I;
    caput->sequens_liber          = regio->index_liber;
    regio->index_liber            = caput;
    redde VERUM;
}

vacuum*
regio_reallocare (
             Regio* regio,
            vacuum* locus,
    memoriae_index  n)
{
       CaputAcervi* caput;
    memoriae_index  vetus;
            vacuum* novus;

    si (regio == NIHIL)
    {
        redde NIHIL;
    }
    si (locus == NIHIL)
    {
        redde regio_allocare(regio, n);
    }
    si (n == ZEPHYRUM)
    {
        redde NIHIL;
    }

    caput = _caput_de_loco(locus);
    si (!_caput_validum(regio, caput) || _caput_liber(caput))
    {
        redde NIHIL;
    }
    vetus = _caput_magnitudo(caput);

    si (_rotundare_xvi(n) <= vetus)
    {
        /* contractio: idem monstrator (pinnatur in probatione) */
        redde locus;
    }

    novus = regio_allocare(regio, n);
    si (novus == NIHIL)
    {
        redde NIHIL;
    }
    memcpy(novus, locus, vetus);
    regio_liberare(regio, locus);
    redde novus;
}

memoriae_index
regio_acervus_usus (
    constans Regio* regio)
{
    redde regio->acervus_octeti_usi;
}

memoriae_index
regio_acervus_apex (
    constans Regio* regio)
{
    redde regio->acervus_apex;
}

memoriae_index
regio_numerus_allocationum (
    constans Regio* regio)
{
    redde regio->numerus_allocationum;
}

memoriae_index
regio_numerus_liberationum (
    constans Regio* regio)
{
    redde regio->numerus_liberationum;
}

/* ================= ex officina/fontes/officina_conexio.c ================= */

nomen structura {
    constans character* titulus;
                   s64  valor;
} CellaNota;

/* symbola data externa nota (M2a; M2c/M2d addent) - ansae opacae
 * (interview Q1): stdin 0, stdout 1, stderr 2; errno cella 0 */
interior constans CellaNota CELLAE_NOTAE[] = {
    { "stdin",  0 },
    { "stdout", 1 },
    { "stderr", 2 },
    { "errno",  0 }
};
#define CELLAE_NOTAE_NUMERUS 4

/* signatura prima visa per symbolum globale (B4): externum cum
 * signatura aut definitio (parametra functionis); NIHIL ambo =
 * nondum visa */
nomen structura {
    constans MedullaSignatura* signatura;
      constans MedullaFunctio* functio;
} ConexioSignaturaVisa;

structura Conexio {
           OfficinaPiscina* piscina;
             Regio* regio;
               OfficinaXar* moduli;            /* MedullaModulus* */
               OfficinaXar* symbola;           /* ConexioSymbolum valore */
    OfficinaTabulaDispersa* index_titulorum;   /* titulus -> index+1 */
               OfficinaXar* translationes;     /* s32* (una per modulum) */
               OfficinaXar* functiones_nexae;  /* ConexioFunctioNexa valore */
               OfficinaXar* decipulae;         /* chorda valore (tituli) */
               OfficinaXar* signaturae_visae;  /* ConexioSignaturaVisa,
                                        * parallela symbolis */
               b32 nexum;
            OfficinaChorda querela;
            OfficinaChorda querela_symbolum;
               i32 numerus_fracturarum;
               i32 numerus_datorum;
               i32 numerus_cellarum;
};


/* ==================================================
 * Auxilia
 * ================================================== */

interior OfficinaChorda
_titulum_copiare (
    Conexio* conexio,
     OfficinaChorda  titulus)
{
    OfficinaChorda  copia;
        i8* datum;

    datum = officina_piscina_allocare(conexio->piscina,
        (memoriae_index)titulus.mensura);
    memcpy(datum, titulus.datum, (memoriae_index)titulus.mensura);
    copia.datum    = datum;
    copia.mensura  = titulus.mensura;
    redde copia;
}

interior vacuum
_querelam_ponere (
               Conexio* conexio,
    constans character* nuntius)
{
    conexio->querela = officina_chorda_ex_literis(nuntius, conexio->piscina);
}

/* invenire aut creare; -I in fractura allocationis */
interior s32
_globale_internare (
    Conexio* conexio,
     OfficinaChorda  titulus)
{
             vacuum* valor;
    ConexioSymbolum* symbolum;
                s32  index;

    si (officina_tabula_dispersa_invenire(conexio->index_titulorum, titulus,
        &valor))
    {
        redde (s32)(memoriae_index)valor - I;
    }

    index     = (s32)officina_xar_numerus(conexio->symbola);
    symbolum  = officina_xar_addere(conexio->symbola);
    si (symbolum == NIHIL)
    {
        redde -I;
    }
    symbolum->titulus        = _titulum_copiare(conexio, titulus);
    symbolum->genus          = CONEXIO_SYMBOLUM_IGNOTUM;
    symbolum->modulus_index  = -I;
    symbolum->index_localis  = -I;
    symbolum->sedes          = NIHIL;
    {
        ConexioSignaturaVisa* visa =
            officina_xar_addere(conexio->signaturae_visae);

        si (visa == NIHIL)
        {
            redde -I;
        }
        visa->signatura  = NIHIL;
        visa->functio    = NIHIL;
    }

    si (!officina_tabula_dispersa_inserere(conexio->index_titulorum,
        symbolum->titulus,
        (vacuum*)(memoriae_index)(index + I)))
    {
        redde -I;
    }
    redde index;
}


/* ==================================================
 * Signaturae (B4): externa et definitiones concordare debent
 * ================================================== */

interior i32
_visae_numerus (
    constans ConexioSignaturaVisa* visa)
{
    redde (visa->signatura != NIHIL)
        ? officina_xar_numerus(visa->signatura->parametra)
        : officina_xar_numerus(visa->functio->parametra);
}

interior constans MedullaTypusLiminis*
_visae_limen (
    constans ConexioSignaturaVisa* visa,
                              i32  k)
{
    si (visa->signatura != NIHIL)
    {
        redde (constans MedullaTypusLiminis*)officina_xar_obtinere(
            visa->signatura->parametra, k);
    }
    redde &((constans MedullaParametrum*)officina_xar_obtinere(
        visa->functio->parametra, k))->limen;
}

interior b32
_visae_concordant (
    constans ConexioSignaturaVisa* a,
    constans ConexioSignaturaVisa* b)
{
    s32 reditus_a = (a->signatura != NIHIL)
        ? a->signatura->typus_reditus : a->functio->typus_reditus;
    s32 reditus_b = (b->signatura != NIHIL)
        ? b->signatura->typus_reditus : b->functio->typus_reditus;
    b32 variadica_a = (a->signatura != NIHIL)
        ? a->signatura->est_variadica : a->functio->est_variadica;
    b32 variadica_b = (b->signatura != NIHIL)
        ? b->signatura->est_variadica : b->functio->est_variadica;
    i32 n = _visae_numerus(a);
    i32 k;

    si (   reditus_a               != reditus_b
        || (variadica_a != FALSUM) != (variadica_b != FALSUM)
        || n                       != _visae_numerus(b))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        constans MedullaTypusLiminis* la = _visae_limen(a, k);
        constans MedullaTypusLiminis* lb = _visae_limen(b, k);

        si (   la->typus               != lb->typus
            || la->magnitudo_octetorum != lb->magnitudo_octetorum
            || la->hfa_typus           != lb->hfa_typus
            || (la->est_reditus != FALSUM)
                != (lb->est_reditus != FALSUM))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}


/* ==================================================
 * Vita + nexus
 * ================================================== */

Conexio*
conexio_creare (
    OfficinaPiscina* piscina,
      Regio* regio)
{
    Conexio* conexio;

    si (piscina == NIHIL || regio == NIHIL)
    {
        redde NIHIL;
    }
    conexio = officina_piscina_allocare(piscina, magnitudo(Conexio));
    memset(conexio, ZEPHYRUM, magnitudo(Conexio));

    conexio->piscina  = piscina;
    conexio->regio    = regio;
    conexio->moduli = officina_xar_creare(piscina,
        (i32)magnitudo(MedullaModulus*));
    conexio->symbola = officina_xar_creare(piscina,
        (i32)magnitudo(ConexioSymbolum));
    conexio->index_titulorum = officina_tabula_dispersa_creare_chorda(piscina,
        256);
    conexio->translationes = officina_xar_creare(piscina,
        (i32)magnitudo(s32*));
    conexio->functiones_nexae = officina_xar_creare(piscina,
        (i32)magnitudo(ConexioFunctioNexa));
    conexio->decipulae = officina_xar_creare(piscina, (i32)magnitudo(OfficinaChorda));
    conexio->signaturae_visae = officina_xar_creare(piscina,
        (i32)magnitudo(ConexioSignaturaVisa));

    si (   conexio->moduli == NIHIL || conexio->symbola == NIHIL
        || conexio->signaturae_visae == NIHIL
        || conexio->index_titulorum == NIHIL
        || conexio->translationes == NIHIL
        || conexio->functiones_nexae == NIHIL
        || conexio->decipulae == NIHIL)
    {
        redde NIHIL;
    }
    redde conexio;
}

b32
conexio_modulum_addere (
           Conexio* conexio,
    MedullaModulus* modulus)
{
               s32   modulus_index;
               i32   numerus;
               s32*  translatio;
               i32   i;
    MedullaModulus** locellus;
               s32** locellus_translationis;

    si (conexio == NIHIL || modulus == NIHIL || conexio->nexum)
    {
        redde FALSUM;
    }

    modulus_index  = (s32)officina_xar_numerus(conexio->moduli);
    locellus       = officina_xar_addere(conexio->moduli);
    si (locellus == NIHIL)
    {
        redde FALSUM;
    }
    *locellus = modulus;

    numerus     = officina_xar_numerus(modulus->symbola);
    translatio  = NIHIL;
    si (numerus > ZEPHYRUM)
    {
        translatio = officina_piscina_allocare(conexio->piscina,
            (memoriae_index)numerus * magnitudo(s32));
    }

    /* fractura statum NON corrumpit: omnes duplicationes colliguntur
     * (census instrumenti), translatio semper impletur et ponitur -
     * nectere postea recusat si fracturae > 0 */
    {
        b32 fractum = FALSUM;

        per (i = ZEPHYRUM; i < numerus; i += I)
        {
            constans MedullaSymbolum* localis =
                medulla_symbolum_obtinere(modulus, (s32)i);
            s32 globale = _globale_internare(conexio,
                localis->titulus);
            ConexioSymbolum* symbolum;

            si (globale < ZEPHYRUM)
            {
                _querelam_ponere(conexio,
                    "allocatio symboli fracta");
                conexio->numerus_fracturarum += I;
                redde FALSUM;
            }
            translatio[i] = globale;

            /* signatura: externum typatum aut definitio functionis
             * contra primam visam (B4) */
            {
                ConexioSignaturaVisa  nova;
                ConexioSignaturaVisa* visa = officina_xar_obtinere(
                    conexio->signaturae_visae, (i32)globale);

                nova.signatura  = NIHIL;
                nova.functio    = NIHIL;
                si (   localis->genus     == MEDULLA_SYMBOLUM_EXTERNUM
                    && localis->signatura >= ZEPHYRUM)
                {
                    nova.signatura = (constans MedullaSignatura*)
                        officina_xar_obtinere(modulus->signaturae,
                            (i32)localis->signatura);
                }
                alioquin si (localis->genus
                             == MEDULLA_SYMBOLUM_FUNCTIO)
                {
                    nova.functio = *(MedullaFunctio**)officina_xar_obtinere(
                        modulus->functiones, (i32)localis->index);
                }
                si (nova.signatura != NIHIL || nova.functio != NIHIL)
                {
                    si (   visa->signatura == NIHIL
                        && visa->functio   == NIHIL)
                    {
                        *visa = nova;
                    }
                    alioquin si (!_visae_concordant(visa, &nova))
                    {
                        _querelam_ponere(conexio,
                            "signaturae discordes symboli");
                        conexio->querela_symbolum = ((ConexioSymbolum*)
                            officina_xar_obtinere(conexio->symbola,
                                (i32)globale))->titulus;
                        conexio->numerus_fracturarum  += I;
                        fractum                       = VERUM;
                    }
                }
            }

            si (localis->genus == MEDULLA_SYMBOLUM_EXTERNUM)
            {
                perge;
            }

            symbolum = officina_xar_obtinere(conexio->symbola, (i32)globale);
            si (symbolum->genus != CONEXIO_SYMBOLUM_IGNOTUM)
            {
                _querelam_ponere(conexio,
                    "definitio duplex symboli");
                conexio->querela_symbolum     = symbolum->titulus;
                conexio->numerus_fracturarum  += I;
                fractum                       = VERUM;
                perge;
            }
            symbolum->genus =
                (localis->genus == MEDULLA_SYMBOLUM_FUNCTIO)
                ? CONEXIO_SYMBOLUM_FUNCTIO
                : CONEXIO_SYMBOLUM_DATUM;
            symbolum->modulus_index = modulus_index;
            symbolum->index_localis = localis->index;
        }

        locellus_translationis = officina_xar_addere(conexio->translationes);
        si (locellus_translationis == NIHIL)
        {
            redde FALSUM;
        }
        *locellus_translationis = translatio;
        redde !fractum;
    }
}

interior b32
_cellam_notam_quaerere (
    OfficinaChorda  titulus,
       s64* valor_out)
{
    i32 i;

    per (i = ZEPHYRUM; i < CELLAE_NOTAE_NUMERUS; i += I)
    {
        si (officina_chorda_aequalis_literis(titulus, CELLAE_NOTAE[i].titulus))
        {
            *valor_out = CELLAE_NOTAE[i].valor;
            redde VERUM;
        }
    }
    redde FALSUM;
}

b32
conexio_nectere (
    Conexio* conexio)
{
    i32 numerus;
    i32 i;

    si (   conexio == NIHIL || conexio->nexum
        || conexio->numerus_fracturarum > ZEPHYRUM)
    {
        redde FALSUM;
    }

    /* gradus I: collocatio - omne symbolum sedem accipit */
    numerus = officina_xar_numerus(conexio->symbola);
    per (i = ZEPHYRUM; i < numerus; i += I)
    {
        ConexioSymbolum* symbolum = officina_xar_obtinere(conexio->symbola, i);
         MedullaModulus* modulus;

        si (symbolum->genus == CONEXIO_SYMBOLUM_FUNCTIO)
        {
             ConexioDescriptor* descriptor;
            ConexioFunctioNexa* nexa;
                           s64  index_nexae;

            modulus = *(MedullaModulus**)officina_xar_obtinere(conexio->moduli,
                (i32)symbolum->modulus_index);
            index_nexae  = (s64)officina_xar_numerus(conexio->functiones_nexae);
            nexa         = officina_xar_addere(conexio->functiones_nexae);
            nexa->functio = *(MedullaFunctio**)officina_xar_obtinere(
                modulus->functiones, (i32)symbolum->index_localis);
            nexa->modulus_index = symbolum->modulus_index;

            descriptor = regio_globalia_allocare(conexio->regio,
                magnitudo(ConexioDescriptor), XVI);
            si (descriptor == NIHIL)
            {
                _querelam_ponere(conexio, "globalia exhausta");
                redde FALSUM;
            }
            descriptor->signum  = CONEXIO_SIGNUM_INTERPRETATUM;
            descriptor->index   = index_nexae;
            symbolum->sedes     = descriptor;
        }
        alioquin si (symbolum->genus == CONEXIO_SYMBOLUM_DATUM)
        {
            constans MedullaDatum* datum;

            modulus = *(MedullaModulus**)officina_xar_obtinere(conexio->moduli,
                (i32)symbolum->modulus_index);
            datum = *(MedullaDatum**)officina_xar_obtinere(modulus->data,
                (i32)symbolum->index_localis);
            symbolum->sedes = regio_globalia_allocare(conexio->regio,
                (memoriae_index)datum->magnitudo_octetorum,
                (memoriae_index)datum->ordinatio);
            si (symbolum->sedes == NIHIL)
            {
                _querelam_ponere(conexio, "globalia exhausta");
                redde FALSUM;
            }
            memcpy(symbolum->sedes, datum->imago,
                (memoriae_index)datum->magnitudo_octetorum);
            conexio->numerus_datorum += I;
        }
        alioquin
        {
            s64 valor_cellae;

            si (_cellam_notam_quaerere(symbolum->titulus,
                &valor_cellae))
            {
                s64* cella = regio_globalia_allocare(conexio->regio,
                    magnitudo(s64), VIII);
                si (cella == NIHIL)
                {
                    _querelam_ponere(conexio, "globalia exhausta");
                    redde FALSUM;
                }
                *cella                     = valor_cellae;
                symbolum->genus            = CONEXIO_SYMBOLUM_CELLA;
                symbolum->sedes            = cella;
                conexio->numerus_cellarum  += I;
            }
            alioquin
            {
                ConexioDescriptor* descriptor;
                           OfficinaChorda* titulus_decipulae;
                              s64  index_decipulae;

                index_decipulae = (s64)officina_xar_numerus(conexio->decipulae);
                titulus_decipulae = officina_xar_addere(conexio->decipulae);
                *titulus_decipulae = symbolum->titulus;

                descriptor = regio_globalia_allocare(conexio->regio,
                    magnitudo(ConexioDescriptor), XVI);
                si (descriptor == NIHIL)
                {
                    _querelam_ponere(conexio, "globalia exhausta");
                    redde FALSUM;
                }
                descriptor->signum  = CONEXIO_SIGNUM_DECIPULA;
                descriptor->index   = index_decipulae;
                symbolum->genus     = CONEXIO_SYMBOLUM_DECIPULA;
                symbolum->sedes     = descriptor;
            }
        }
    }

    /* gradus II: relocationes ADDITIVE sarcire (locellus = sedes
     * symboli + addendum prius; memcpy - nulla assumptio
     * ordinationis) */
    per (i = ZEPHYRUM; i < numerus; i += I)
    {
        constans ConexioSymbolum* symbolum =
            officina_xar_obtinere(conexio->symbola, i);
               MedullaModulus* modulus;
        constans MedullaDatum* datum;
                          s32* translatio;
                          i32  r;

        si (symbolum->genus != CONEXIO_SYMBOLUM_DATUM)
        {
            perge;
        }
        modulus = *(MedullaModulus**)officina_xar_obtinere(conexio->moduli,
            (i32)symbolum->modulus_index);
        datum = *(MedullaDatum**)officina_xar_obtinere(modulus->data,
            (i32)symbolum->index_localis);
        translatio = *(s32**)officina_xar_obtinere(conexio->translationes,
            (i32)symbolum->modulus_index);

        per (r = ZEPHYRUM; r < officina_xar_numerus(datum->relocationes);
            r += I)
        {
            constans MedullaRelocatio* relocatio =
                officina_xar_obtinere(datum->relocationes, r);
            s32 globale = translatio[relocatio->symbolum];
            constans ConexioSymbolum* petitum =
                officina_xar_obtinere(conexio->symbola, (i32)globale);
             i8* locellus = (i8*)symbolum->sedes + relocatio->offset;
            s64  addendum;
            s64  valor;

            memcpy(&addendum, locellus, magnitudo(s64));
            valor = (s64)(memoriae_index)petitum->sedes + addendum;
            memcpy(locellus, &valor, magnitudo(s64));
        }
    }

    conexio->nexum = VERUM;
    redde VERUM;
}

constans OfficinaChorda*
conexio_querela (
    constans Conexio* conexio)
{
    redde &conexio->querela;
}

constans OfficinaChorda*
conexio_querela_symbolum (
    constans Conexio* conexio)
{
    redde &conexio->querela_symbolum;
}


/* ==================================================
 * Quaestio
 * ================================================== */

s32
conexio_symbolum_quaerere (
    constans Conexio* conexio,
              OfficinaChorda  titulus)
{
    vacuum* valor;

    si (officina_tabula_dispersa_invenire(conexio->index_titulorum, titulus,
        &valor))
    {
        redde (s32)(memoriae_index)valor - I;
    }
    redde -I;
}

constans ConexioSymbolum*
conexio_symbolum_obtinere (
    constans Conexio* conexio,
                 s32  index)
{
    redde officina_xar_obtinere_s(conexio->symbola, index);
}

i32
conexio_numerus_symbolorum (
    constans Conexio* conexio)
{
    redde officina_xar_numerus(conexio->symbola);
}

vacuum*
conexio_sedes_quaerere (
    constans Conexio* conexio,
              OfficinaChorda  titulus)
{
    s32 index = conexio_symbolum_quaerere(conexio, titulus);
    constans ConexioSymbolum* symbolum;

    si (index < ZEPHYRUM)
    {
        redde NIHIL;
    }
    symbolum = conexio_symbolum_obtinere(conexio, index);
    redde symbolum->sedes;
}

s32
conexio_symbolum_globale (
    constans Conexio* conexio,
                 s32  modulus_index,
                 s32  index_localis)
{
    constans MedullaModulus* modulus;
                        s32* translatio;

    si (   modulus_index < ZEPHYRUM
        || modulus_index >= (s32)officina_xar_numerus(conexio->moduli))
    {
        redde -I;
    }
    modulus = *(MedullaModulus**)officina_xar_obtinere(conexio->moduli,
        (i32)modulus_index);
    si (   index_localis < ZEPHYRUM
        || index_localis >= (s32)officina_xar_numerus(modulus->symbola))
    {
        redde -I;
    }
    translatio = *(s32**)officina_xar_obtinere(conexio->translationes,
        (i32)modulus_index);
    redde translatio[index_localis];
}

constans ConexioFunctioNexa*
conexio_functionem_obtinere (
    constans Conexio* conexio,
                 s64  index)
{
    redde officina_xar_obtinere_s(conexio->functiones_nexae, (s32)index);
}

i32
conexio_numerus_functionum (
    constans Conexio* conexio)
{
    redde officina_xar_numerus(conexio->functiones_nexae);
}

i32
conexio_numerus_modulorum (
    constans Conexio* conexio)
{
    redde officina_xar_numerus(conexio->moduli);
}

constans MedullaModulus*
conexio_modulum_obtinere (
    constans Conexio* conexio,
                 s32  index)
{
    MedullaModulus** locellus = officina_xar_obtinere_s(conexio->moduli,
        index);

    redde (locellus == NIHIL) ? NIHIL : *locellus;
}


/* ==================================================
 * Census
 * ================================================== */

i32
conexio_numerus_datorum (
    constans Conexio* conexio)
{
    redde conexio->numerus_datorum;
}

i32
conexio_numerus_cellarum (
    constans Conexio* conexio)
{
    redde conexio->numerus_cellarum;
}

i32
conexio_numerus_decipularum (
    constans Conexio* conexio)
{
    redde officina_xar_numerus(conexio->decipulae);
}

constans OfficinaChorda*
conexio_decipulam_obtinere (
    constans Conexio* conexio,
                 s32  index)
{
    redde officina_xar_obtinere_s(conexio->decipulae, index);
}

/* ================= ex officina/fontes/officina_machinula.c ================= */

#define ANULUS_MENSURA        4096
#define ANULUS_LARVA          (ANULUS_MENSURA - 1)
#define ARGUMENTA_MAXIMA      32
#define STIVA_MARGO           256   /* octeti custodiae in vocare */
#define ANSAE_MAXIMAE         64    /* plagulae apertae simul */

/* ops privatae machinulae: valores post MEDULLA_OP_NUMERUS, solum
 * in exemplari congelato (numquam textuales, numquam in IR ipso).
 * Sedes numeratorum pro his in acie numeri_op reservantur. */
#define MACHINULA_OP_FLUXUS_CUSTOS  (MEDULLA_OP_NUMERUS)
#define MACHINULA_OP_PAUSA          (MEDULLA_OP_NUMERUS + 1)
#define MACHINULA_OPS_PRIVATAE      2


/* ==================================================
 * Typi interni
 * ================================================== */

/* congelatio plana (M3 chunk I): exemplar machinulae proprium
 * instructionum functionis - IR immutabile manet (DECISUS
 * conexionis); ordo = ambulatio canonica medullae (PACTUM in
 * officina_medulla.h). blocci_initia: blocci_numerus + I introitus,
 * stricte crescentia (ultimus = numerus totus); scopi ramorum per
 * eam transferuntur. Post bloccum non-terminatum custos fluxus
 * inseritur - semantica "fluxus extra bloccum" hodierna servata
 * (corpus semper terminatum manet 1:1 cum ambulatione canonica). */
nomen structura {
    MedullaInstructio* instructiones;   /* contiguae; NON-constans:
                                         * puncta hoc exemplar
                                         * patchant (M3 chunk 4) */
                             i32  numerus;
                    constans i32* blocci_initia;
                             i32  blocci_numerus;
       constans MedullaOperandum* operanda;        /* acies plana */
    constans MedullaTypusLiminis* operanda_typi; /* parallela (B4) */
                             i32  operanda_numerus;
    /* arcae (M5 E14): locellus staticus per instructionem arca -
     * offset intra regionem arcarum tabulati (parallela
     * instructionibus; -I = non arca aut magnitudo non immediata);
     * NIHIL si functio arcam nullam habet */
                    constans s32* arcae_offset;
                  memoriae_index  arcae_magnitudo;
                  memoriae_index  arcae_ordinatio;
} FunctioPlana;

nomen structura {
    s32 functio_index;
    i32 instructio;                /* index planus */
    s32 op_originalis;
} MachinulaPunctum;

nomen structura {
    constans MedullaFunctio* functio;
    constans FunctioPlana*   plana;
    s32            modulus_index;
    i32            instructio;      /* index PLANUS proximae */
    i64*           registra;
    memoriae_index basis_stivae;    /* cursor restaurandus in redde */
    memoriae_index basis_arcarum;   /* regio arcarum (M5 E14) */
    s32            destinatio_vocantis;   /* registrum vocantis; -I */
    b32            nativum;         /* ex catena x29 codicis nativi
                                     * restitutum (T9): relatio id
                                     * '[nativum]' signat */
    i64 series;          /* numerus impulsus, numquam
                                     * iteratus (M5b I.1): longjmp
                                     * tabulatum SUUM inde agnoscit */
} Tabulatum;

nomen structura {
    constans MedullaFunctio* functio;
    constans FunctioPlana*   plana;
    s32 modulus_index;
    i32 instructio;                 /* index planus */
} AnulusFigura;

/* directorium apertum (M5b I.2). Nodus HOSPITIS (piscina; programma
 * eum scribere nequit): ansa quam programma tenet = inscriptio
 * blocci REGIONIS in quem readdir introitum hospitis exscribit
 * (sub custodia legibilis). */
nomen structura DirectoriumApertum {
                           DIR* hospes;     /* NIHIL = nodus liber */
                        vacuum* bloccus;    /* structura dirent */
    structura DirectoriumApertum* proximum;
} DirectoriumApertum;

nomen b32 (*MachinulaPons)(Machinula* machinula,
    constans i64* argumenta, s32 numerus, i64* fructus);

structura Machinula {
      OfficinaPiscina* piscina;
      Conexio* conexio;
        Regio* regio;
          OfficinaXar* tabulata;             /* Tabulatum valore */
    Tabulatum* tabulatum_summum;    /* cacumen tabulatorum (monstra-
                                     * tores Xar stabiles trans
                                     * appends - Correctio 07-02) */
    FunctioPlana* planae;           /* parallelae tabulae functionum
                                     * conexionis (index descriptoris) */
    i32       planae_numerus;
    OfficinaXar*      puncta;               /* MachinulaPunctum valore (M3) */
    OfficinaXar*      lineae_modulorum;     /* MedullaLineae* (NIHIL licet) */
    i8*       stiva_basis;
    memoriae_index stiva_magnitudo;
    memoriae_index stiva_cursor;
    /* halitus */
       b32 currens;
       s32 halitus_genus;
       s64 halitus_codex;
    OfficinaChorda halitus_nuntius;
    /* anulus volatus (SEMPER activus) */
    AnulusFigura anulus[ANULUS_MENSURA];
             i64 anulus_cursor;
    /* numeratores */
    i64       numeri_op[MEDULLA_OP_NUMERUS + MACHINULA_OPS_PRIVATAE];
    i64       summa_instructionum;
    i64       numerus_vocationum;
    i64       numerus_aedificatorum;
    memoriae_index apex_stivae;
    /* cellae externae captae */
    s64* cella_errno;          /* NIHIL licet */
    /* ansae plagularum (M2d): 0/1/2 = flumina norma (DECISUS Q1),
     * 3+ = plagulae fopen; locelli NIHIL liberi (fclose vacat).
     * M4b: locelli 0/1/2 redirectiones facultativae (ansam_ponere -
     * sutura capturae); NIHIL = flumen hospitis ordinarium. */
    FILE* ansae[ANSAE_MAXIMAE];
    /* M4b: vexilla recusationum sessionis (0 = omnia licita) */
    i32 recusationes;
    /* M5 T7: dorsum nativum huius machinulae (NIHIL donec
     * machinula_nativum_compilare primum vocatur) */
    OfficinaDorsum* dorsum;
    /* M5b I.1: saltus non locales. series_proxima per vitam
     * machinulae crescit (aperire eam NON purgat - ambitus cursus
     * prioris obsoletus manet); saltus_factus: longjmp tabulata
     * mutavit, vocans aedificati nec fructum scribit nec
     * instructionem promovet */
    i64 series_proxima;
    b32 saltus_factus;
    /* M5b I.2: directoria aperta (catena; nodi liberi iterum
     * adhibentur); machinula_ansas_claudere reliqua claudit */
    DirectoriumApertum* directoria;
    /* M5b I.3: latus prolis fork interpretati (numquam purgatur) */
    b32 proles;
};

interior FILE*
_ansam_solvere (
    Machinula* m,
          i64  ansa);
interior vacuum
_recusare (
             Machinula* m,
    constans character* nuntius);
interior MachinulaPunctum*
_punctum_invenire (
    constans Machinula* m,
                   s32  functio_index,
                   i32  instructio);
interior b32
_memoriam_probare (
         Machinula* m,
               i64  inscriptio,
    memoriae_index  numerus);


/* ==================================================
 * Canonicum + figurae fluitantes
 * ================================================== */

interior i64
_canonicum (
    i64 verbum,
    s32 typus)
{
    commutatio (typus)
    {
    casus MEDULLA_TYPUS_I8:
        redde verbum & (i64)0xFF;
    casus MEDULLA_TYPUS_I16:
        redde verbum & (i64)0xFFFF;
    casus MEDULLA_TYPUS_I32:
    casus MEDULLA_TYPUS_F32:
        redde verbum & (i64)0xFFFFFFFF;
    casus MEDULLA_TYPUS_S8:
        verbum &= (i64)0xFF;
        redde (verbum & (i64)0x80) ? (verbum | ~(i64)0xFF) : verbum;
    casus MEDULLA_TYPUS_S16:
        verbum &= (i64)0xFFFF;
        redde (verbum & (i64)0x8000)
            ? (verbum | ~(i64)0xFFFF) : verbum;
    casus MEDULLA_TYPUS_S32:
        verbum &= (i64)0xFFFFFFFF;
        redde (verbum & (i64)0x80000000)
            ? (verbum | ~(i64)0xFFFFFFFF) : verbum;
    ordinarius:
        redde verbum;   /* i64/s64/f64/nihil */
    }
}

interior f64
_f64_de_verbo (
    i64 verbum)
{
    unio { i64 v; f64 f; } u;

    u.v = verbum;
    redde u.f;
}

interior i64
_verbum_de_f64 (
    f64 fluitans_valor)
{
    unio { i64 v; f64 f; } u;

    u.f = fluitans_valor;
    redde u.v;
}

interior f32
_f32_de_verbo (
    i64 verbum)
{
    unio { i32 v; f32 f; } u;

    u.v = (i32)(verbum & (i64)0xFFFFFFFF);
    redde u.f;
}

interior i64
_verbum_de_f32 (
    f32 fluitans_valor)
{
    unio { i32 v; f32 f; } u;

    u.f = fluitans_valor;
    redde (i64)u.v;
}

interior b32
_typus_signatus (
    s32 typus)
{
    redde (b32)(typus >= MEDULLA_TYPUS_S8
        && typus <= MEDULLA_TYPUS_S64);
}

interior s32
_latitudo_typi (
    s32 typus)
{
    commutatio (typus)
    {
    casus MEDULLA_TYPUS_I8:
    casus MEDULLA_TYPUS_S8:
        redde 8;
    casus MEDULLA_TYPUS_I16:
    casus MEDULLA_TYPUS_S16:
        redde 16;
    casus MEDULLA_TYPUS_I32:
    casus MEDULLA_TYPUS_S32:
    casus MEDULLA_TYPUS_F32:
        redde 32;
    ordinarius:
        redde 64;
    }
}


/* ==================================================
 * Halitus + relatio
 * ================================================== */

interior vacuum
_halitum_ponere (
             Machinula* m,
                   s32  genus,
                   s64  codex,
    constans character* nuntius)
{
    m->currens        = FALSUM;
    m->halitus_genus  = genus;
    m->halitus_codex  = codex;
    si (nuntius != NIHIL)
    {
        m->halitus_nuntius = officina_chorda_ex_literis(nuntius, m->piscina);
    }
}

interior vacuum
_vitium (
             Machinula* m,
    constans character* nuntius)
{
    _halitum_ponere(m, MACHINULA_VITIUM, I, nuntius);
}

interior constans MedullaModulus*
_modulum (
    constans Machinula* m,
                   s32  modulus_index)
{
    redde conexio_modulum_obtinere(m->conexio, modulus_index);
}

interior vacuum
_positionem_imprimere (
         constans Machinula* m,
    constans MedullaFunctio* functio,
                        s32  modulus_index,
      constans FunctioPlana* plana,
                        i32  instructio_plana,
                        b32  nativum)
{
    constans MedullaInstructio* instructio = NIHIL;
    FILE* fl = m->ansae[II] != NIHIL ? m->ansae[II] : stderr;

    fprintf(fl, "    %.*s",
        (int)functio->titulus.mensura,
        (constans character*)functio->titulus.datum);
    si (   plana != NIHIL && plana->blocci_numerus > ZEPHYRUM
        && instructio_plana < plana->numerus)
    {
        /* index planus -> (bloccus, intra): quaestio binaria in
         * blocci_initia (stricte crescentia) - via imprimendi sola,
         * numquam in ansa calida */
                            i32  imus    = ZEPHYRUM;
                            i32  summus  = plana->blocci_numerus - I;
        constans MedullaBloccus* bloccus;

        dum (imus < summus)
        {
            i32 medius = imus + (summus - imus + I) / II;

            si (plana->blocci_initia[medius] <= instructio_plana)
            {
                imus = medius;
            }
            alioquin
            {
                summus = medius - I;
            }
        }
        bloccus = medulla_bloccum_obtinere(functio, (s32)imus);
        si (bloccus != NIHIL)
        {
            fprintf(fl, " @%.*s+%d",
                (int)bloccus->titulus.mensura,
                (constans character*)bloccus->titulus.datum,
                (int)(instructio_plana - plana->blocci_initia[imus]));
        }
        instructio = &plana->instructiones[instructio_plana];
    }
    si (nativum)
    {
        fprintf(fl, " [nativum]");
    }
    si (   instructio          != NIHIL && instructio->origo != NIHIL
        && m->lineae_modulorum != NIHIL)
    {
        MedullaLineae** lineae = (MedullaLineae**)officina_xar_obtinere_s(
            m->lineae_modulorum, modulus_index);
        OfficinaChorda via;
           i32 linea = ZEPHYRUM;

        si (   lineae != NIHIL && *lineae != NIHIL
            && medulla_lineam_quaerere(*lineae, instructio->origo,
                   &via, &linea))
        {
            fprintf(fl, "  [%.*s:%u]", (int)via.mensura,
                (constans character*)via.datum,
                (insignatus integer)linea);
        }
    }
    fprintf(fl, "\n");
}

/* relatio halitus (recordator volatus): positio + stiva vocationum
 * + cauda anuli - ad stderr (ruinas superstat) */
interior vacuum
_relationem_imprimere (constans Machinula* m)
{
    /* M4b interludium: relatio per ansae[2] (captura sessionis
     * absorbat; NIHIL = stderr hospitis ut prius - cursor/vindex
     * immoti) */
    FILE* fl = m->ansae[II] != NIHIL ? m->ansae[II] : stderr;
    constans character* genera[] = {
        "BENE", "SISTERE", "DECIPULA", "VITIUM", "PAUSA",
        "RECUSATIO"
    };
    i32 numerus_tabulatorum = officina_xar_numerus(m->tabulata);
    i32 i;

    fprintf(fl, "\n=== MACHINULA HALITUS: %s ===\n",
        genera[m->halitus_genus]);
    si (m->halitus_nuntius.mensura > ZEPHYRUM)
    {
        fprintf(fl, "nuntius: %.*s\n",
            (int)m->halitus_nuntius.mensura,
            (constans character*)m->halitus_nuntius.datum);
    }
    fprintf(fl, "stiva vocationum (%ld tabulata, cacumen "
        "primum):\n", (long)numerus_tabulatorum);
    per (i = (i32)numerus_tabulatorum; i > ZEPHYRUM; i--)
    {
        constans Tabulatum* t = (constans Tabulatum*)officina_xar_obtinere(
            m->tabulata, i - I);

        si ((i32)numerus_tabulatorum - i >= XXXII)
        {
            fprintf(fl, "    ... (%ld reliqua)\n", (long)i);
            frange;
        }
        _positionem_imprimere(m, t->functio, t->modulus_index,
            t->plana, t->instructio, t->nativum);
    }
    fprintf(fl, "cauda anuli (novissima prima):\n");
    per (i = ZEPHYRUM; i < XVI; i++)
    {
                          i64  index = m->anulus_cursor - I - (i64)i;
        constans AnulusFigura* figura;

        si ((s64)index < ZEPHYRUM)
        {
            frange;
        }
        figura = &m->anulus[index & (i64)ANULUS_LARVA];
        si (figura->functio == NIHIL)
        {
            frange;
        }
        _positionem_imprimere(m, figura->functio,
            figura->modulus_index, figura->plana,
            figura->instructio, FALSUM);
    }
    fprintf(fl, "instructiones exsecutae: %llu\n",
        (insignatus longus longus)m->summa_instructionum);
}


/* ==================================================
 * Formator (pons printf-familiae)
 * ================================================== */

nomen structura {
                i8* regio_buf;   /* NIHIL -> fluxus */
    memoriae_index  cap;
    memoriae_index  scriptum;    /* longitudo vera (etiam ultra cap) */
              FILE* fluxus;
} Formatio;

interior vacuum
_f_emittere (
              Formatio* f,
    constans character* octeti,
        memoriae_index  numerus)
{
    si (f->fluxus != NIHIL)
    {
        (vacuum)fwrite(octeti, I, numerus, f->fluxus);
    }
    alioquin si (f->regio_buf != NIHIL && f->scriptum < f->cap)
    {
        memoriae_index spatium = f->cap - f->scriptum;
        memoriae_index n = (numerus < spatium) ? numerus : spatium;

        memcpy(f->regio_buf + f->scriptum, octeti, n);
    }
    f->scriptum += numerus;
}

/* -I = vitium (halitus iam positus) */
interior s64
_formare (
             Machinula* m,
              Formatio* f,
    constans character* forma,
          constans i64* argumenta,
                   s32  numerus)
{
    memoriae_index i                 = ZEPHYRUM;
    memoriae_index longitudo_formae  = strlen(forma);
               s32 arg               = ZEPHYRUM;
         character dirbuf[XLVIII];
         character tempus[DXII];

    dum (i < longitudo_formae)
    {
        /* cursus litteralis */
        memoriae_index initium = i;

        dum (i < longitudo_formae && forma[i] != '%')
        {
            i++;
        }
        si (i > initium)
        {
            _f_emittere(f, forma + initium, i - initium);
        }
        si (i >= longitudo_formae)
        {
            frange;
        }
        /* directiva */
        {
                  i32 d = ZEPHYRUM;
            character conversio;
            character longitudo_mod  = '\0';
                  b32 longitudo_ll   = FALSUM;
                  b32 sinistra       = FALSUM;
                  s32 latitudo       = -I;
                  s32 praecisio      = -I;

            dirbuf[d] = '%';
            d++;
            i++;   /* post % */
            /* vexilla */
            dum (   i < longitudo_formae && (forma[i] == '-'
                || forma[i] == '+' || forma[i] == ' '
                || forma[i] == '0' || forma[i] == '#'))
            {
                si (forma[i] == '-')
                {
                    sinistra = VERUM;
                }
                si (d < (i32)XL)
                {
                    dirbuf[d] = forma[i];
                    d++;
                }
                i++;
            }
            /* latitudo */
            si (i < longitudo_formae && forma[i] == '*')
            {
                si (arg >= numerus)
                {
                    _vitium(m, "forma: argumenta exhausta");
                    redde -I;
                }
                latitudo = (s32)_canonicum(argumenta[arg],
                    MEDULLA_TYPUS_S32);
                arg++;
                si (latitudo < ZEPHYRUM)
                {
                    sinistra = VERUM;
                    latitudo = -latitudo;
                }
                d += (i32)sprintf(dirbuf + d, "%s%d",
                    sinistra ? "-" : "", (int)latitudo);
                i++;
            }
            alioquin
            {
                dum (   i < longitudo_formae && forma[i] >= '0'
                     && forma[i] <= '9')
                {
                    latitudo = ((latitudo < ZEPHYRUM)
                        ? ZEPHYRUM : latitudo * X)
                        + (s32)(forma[i] - '0');
                    si (d < (i32)XL)
                    {
                        dirbuf[d] = forma[i];
                        d++;
                    }
                    i++;
                }
            }
            /* praecisio */
            si (i < longitudo_formae && forma[i] == '.')
            {
                i++;
                praecisio = ZEPHYRUM;
                si (i < longitudo_formae && forma[i] == '*')
                {
                    si (arg >= numerus)
                    {
                        _vitium(m, "forma: argumenta exhausta");
                        redde -I;
                    }
                    praecisio = (s32)_canonicum(argumenta[arg],
                        MEDULLA_TYPUS_S32);
                    arg++;
                    si (praecisio < ZEPHYRUM)
                    {
                        praecisio = -I;
                    }
                    i++;
                }
                alioquin
                {
                    dum (   i < longitudo_formae && forma[i] >= '0'
                         && forma[i] <= '9')
                    {
                        praecisio = praecisio * X
                            + (s32)(forma[i] - '0');
                        i++;
                    }
                }
                si (praecisio >= ZEPHYRUM)
                {
                    d += (i32)sprintf(dirbuf + d, ".%d",
                        (int)praecisio);
                }
            }
            /* modificator longitudinis */
            dum (   i < longitudo_formae && (forma[i] == 'l'
                || forma[i] == 'h' || forma[i] == 'z'))
            {
                si (forma[i] == 'l' && longitudo_mod == 'l')
                {
                    longitudo_ll = VERUM;
                }
                longitudo_mod = forma[i];
                i++;
            }
            si (i >= longitudo_formae)
            {
                _vitium(m, "forma trunca");
                redde -I;
            }
            conversio = forma[i];
            i++;

            si (conversio == '%')
            {
                _f_emittere(f, "%", I);
                perge;
            }
            si (conversio == 's')
            {
                constans character* littera;
                    memoriae_index  longitudo_litterae;

                si (arg >= numerus)
                {
                    _vitium(m, "forma: argumenta exhausta");
                    redde -I;
                }
                littera = (constans character*)(memoriae_index)
                    argumenta[arg];
                arg++;
                si (littera == NIHIL)
                {
                    littera = "(nihil)";
                }
                longitudo_litterae = strlen(littera);
                si (   praecisio >= ZEPHYRUM
                    && (memoriae_index)praecisio
                        < longitudo_litterae)
                {
                    longitudo_litterae = (memoriae_index)praecisio;
                }
                si (   latitudo > ZEPHYRUM && !sinistra
                    && (memoriae_index)latitudo
                        > longitudo_litterae)
                {
                    memoriae_index k = (memoriae_index)latitudo
                        - longitudo_litterae;

                    dum (k > ZEPHYRUM)
                    {
                        _f_emittere(f, " ", I);
                        k--;
                    }
                }
                _f_emittere(f, littera, longitudo_litterae);
                si (   latitudo > ZEPHYRUM && sinistra
                    && (memoriae_index)latitudo
                        > longitudo_litterae)
                {
                    memoriae_index k = (memoriae_index)latitudo
                        - longitudo_litterae;

                    dum (k > ZEPHYRUM)
                    {
                        _f_emittere(f, " ", I);
                        k--;
                    }
                }
                perge;
            }
            /* conversiones numericae: per snprintf hospitis */
            {
                i64 verbum  = ZEPHYRUM;
                int n       = ZEPHYRUM;
                b32 sumit   = (b32)(conversio != '%');

                si (sumit)
                {
                    si (arg >= numerus)
                    {
                        _vitium(m, "forma: argumenta exhausta");
                        redde -I;
                    }
                    verbum = argumenta[arg];
                    arg++;
                }
                /* modificator in dirbuf */
                si (longitudo_ll)
                {
                    dirbuf[d] = 'l';
                    d++;
                    dirbuf[d] = 'l';
                    d++;
                }
                alioquin si (longitudo_mod == 'l')
                {
                    dirbuf[d] = 'l';
                    d++;
                }
                alioquin si (longitudo_mod == 'z')
                {
                    dirbuf[d] = 'z';
                    d++;
                }
                dirbuf[d] = conversio;
                d++;
                dirbuf[d] = '\0';

                commutatio (conversio)
                {
                casus 'd':
                casus 'i':
                    si (longitudo_ll)
                    {
                        n = snprintf(tempus, DXII, dirbuf,
                            (signatus longus longus)(s64)verbum);
                    }
                    alioquin si (longitudo_mod == 'l')
                    {
                        n = snprintf(tempus, DXII, dirbuf,
                            (longus)(s64)verbum);
                    }
                    alioquin si (longitudo_mod == 'z')
                    {
                        n = snprintf(tempus, DXII, dirbuf,
                            (memoriae_index)verbum);
                    }
                    alioquin
                    {
                        n = snprintf(tempus, DXII, dirbuf,
                            (int)(s64)verbum);
                    }
                    frange;
                casus 'u':
                casus 'o':
                casus 'x':
                casus 'X':
                    si (longitudo_ll)
                    {
                        n = snprintf(tempus, DXII, dirbuf,
                            (insignatus longus longus)verbum);
                    }
                    alioquin si (longitudo_mod == 'l')
                    {
                        n = snprintf(tempus, DXII, dirbuf,
                            (insignatus longus)verbum);
                    }
                    alioquin si (longitudo_mod == 'z')
                    {
                        n = snprintf(tempus, DXII, dirbuf,
                            (memoriae_index)verbum);
                    }
                    alioquin
                    {
                        n = snprintf(tempus, DXII, dirbuf,
                            (insignatus integer)(verbum
                                & (i64)0xFFFFFFFF));
                    }
                    frange;
                casus 'c':
                    n = snprintf(tempus, DXII, dirbuf,
                        (int)(s64)_canonicum(verbum,
                            MEDULLA_TYPUS_S32));
                    frange;
                casus 'f':
                casus 'e':
                casus 'E':
                casus 'g':
                casus 'G':
                    n = snprintf(tempus, DXII, dirbuf,
                        _f64_de_verbo(verbum));
                    frange;
                casus 'p':
                    n = snprintf(tempus, DXII, dirbuf,
                        (vacuum*)(memoriae_index)verbum);
                    frange;
                ordinarius:
                    _vitium(m, "forma: conversio ignota");
                    redde -I;
                }
                si (n > ZEPHYRUM)
                {
                    _f_emittere(f, tempus,
                        (n < (int)(DXII - I))
                            ? (memoriae_index)n
                            : (memoriae_index)(DXII - I));
                }
            }
        }
    }
    /* NUL snprintf-modi */
    si (f->regio_buf != NIHIL && f->cap > ZEPHYRUM)
    {
        memoriae_index finis = (f->scriptum < f->cap - I)
            ? f->scriptum : f->cap - I;

        f->regio_buf[finis] = ZEPHYRUM;
    }
    redde (s64)f->scriptum;
}


/* ==================================================
 * Aedificata (pavimentum Undae 0)
 * ================================================== */

interior b32
_aed_malloc (
       Machinula* m,
    constans i64* argumenta,
             s32  numerus,
             i64* fructus)
{
    (vacuum)numerus;
    *fructus = (i64)(memoriae_index)regio_allocare(m->regio,
        (memoriae_index)argumenta[ZEPHYRUM]);
    redde VERUM;
}

interior b32
_aed_free (
       Machinula* m,
    constans i64* argumenta,
             s32  numerus,
             i64* fructus)
{
    (vacuum)numerus;
    *fructus = ZEPHYRUM;
    si (argumenta[ZEPHYRUM] == ZEPHYRUM)
    {
        redde VERUM;   /* free(NULL) licet */
    }
    si (!regio_liberare(m->regio,
            (vacuum*)(memoriae_index)argumenta[ZEPHYRUM]))
    {
        _vitium(m, "free: monstrator insanus");
        redde FALSUM;
    }
    redde VERUM;
}

interior b32
_aed_realloc (
       Machinula* m,
    constans i64* argumenta,
             s32  numerus,
             i64* fructus)
{
    (vacuum)numerus;
    *fructus = (i64)(memoriae_index)regio_reallocare(m->regio,
        (vacuum*)(memoriae_index)argumenta[ZEPHYRUM],
        (memoriae_index)argumenta[I]);
    redde VERUM;
}

interior b32
_aed_strlen (
       Machinula* m,
    constans i64* argumenta,
             s32  numerus,
             i64* fructus)
{
    (vacuum)m;
    (vacuum)numerus;
    *fructus = (i64)strlen(
        (constans character*)(memoriae_index)argumenta[ZEPHYRUM]);
    redde VERUM;
}

interior b32
_aed_strcpy (
       Machinula* m,
    constans i64* argumenta,
             s32  numerus,
             i64* fructus)
{
    (vacuum)m;
    (vacuum)numerus;
    strcpy((character*)(memoriae_index)argumenta[ZEPHYRUM],
        (constans character*)(memoriae_index)argumenta[I]);
    *fructus = argumenta[ZEPHYRUM];
    redde VERUM;
}

interior b32
_aed_memcpy (
       Machinula* m,
    constans i64* argumenta,
             s32  numerus,
             i64* fructus)
{
    (vacuum)m;
    (vacuum)numerus;
    memcpy((vacuum*)(memoriae_index)argumenta[ZEPHYRUM],
        (constans vacuum*)(memoriae_index)argumenta[I],
        (memoriae_index)argumenta[II]);
    *fructus = argumenta[ZEPHYRUM];
    redde VERUM;
}

interior b32
_aed_memset (
       Machinula* m,
    constans i64* argumenta,
             s32  numerus,
             i64* fructus)
{
    (vacuum)m;
    (vacuum)numerus;
    memset((vacuum*)(memoriae_index)argumenta[ZEPHYRUM],
        (int)(s64)_canonicum(argumenta[I], MEDULLA_TYPUS_S32),
        (memoriae_index)argumenta[II]);
    *fructus = argumenta[ZEPHYRUM];
    redde VERUM;
}

interior b32
_aed_memcmp (
       Machinula* m,
    constans i64* argumenta,
             s32  numerus,
             i64* fructus)
{
    (vacuum)m;
    (vacuum)numerus;
    *fructus = (i64)(s64)memcmp(
        (constans vacuum*)(memoriae_index)argumenta[ZEPHYRUM],
        (constans vacuum*)(memoriae_index)argumenta[I],
        (memoriae_index)argumenta[II]);
    redde VERUM;
}

interior b32
_aed_fabs (
       Machinula* m,
    constans i64* argumenta,
             s32  numerus,
             i64* fructus)
{
    f64 valor = _f64_de_verbo(argumenta[ZEPHYRUM]);

    (vacuum)m;
    (vacuum)numerus;
    *fructus = _verbum_de_f64((valor < 0.0) ? -valor : valor);
    redde VERUM;
}

interior b32
_aed_exit (
       Machinula* m,
    constans i64* argumenta,
             s32  numerus,
             i64* fructus)
{
    (vacuum)numerus;
    *fructus = ZEPHYRUM;
    _halitum_ponere(m, MACHINULA_BENE,
        (s64)_canonicum(argumenta[ZEPHYRUM], MEDULLA_TYPUS_S32),
        NIHIL);
    redde FALSUM;   /* ansa frangitur; BENE - sine relatione */
}

interior b32
_aed_printf (
       Machinula* m,
    constans i64* argumenta,
             s32  numerus,
             i64* fructus)
{
    Formatio f;
         s64 n;

    f.regio_buf  = NIHIL;
    f.cap        = ZEPHYRUM;
    f.scriptum   = ZEPHYRUM;
    f.fluxus     = _ansam_solvere(m, I);   /* M4b: captura per ansae[1] */
    n = _formare(m, &f,
        (constans character*)(memoriae_index)argumenta[ZEPHYRUM],
        argumenta + I, numerus - I);
    *fructus = (i64)n;
    redde (b32)(n >= ZEPHYRUM);
}

interior b32
_aed_fprintf (
       Machinula* m,
    constans i64* argumenta,
             s32  numerus,
             i64* fructus)
{
    Formatio f;
         s64 n;

    f.regio_buf  = NIHIL;
    f.cap        = ZEPHYRUM;
    f.scriptum   = ZEPHYRUM;
    f.fluxus     = _ansam_solvere(m, argumenta[ZEPHYRUM]);
    si (f.fluxus == NIHIL)
    {
        _vitium(m, "fprintf: ansa ignota");
        redde FALSUM;
    }
    n = _formare(m, &f,
        (constans character*)(memoriae_index)argumenta[I],
        argumenta + II, numerus - II);
    *fructus = (i64)n;
    redde (b32)(n >= ZEPHYRUM);
}

interior b32
_aed_snprintf (
       Machinula* m,
    constans i64* argumenta,
             s32  numerus,
             i64* fructus)
{
    Formatio f;
         s64 n;

    f.regio_buf  = (i8*)(memoriae_index)argumenta[ZEPHYRUM];
    f.cap        = (memoriae_index)argumenta[I];
    f.scriptum   = ZEPHYRUM;
    f.fluxus     = NIHIL;
    n = _formare(m, &f,
        (constans character*)(memoriae_index)argumenta[II],
        argumenta + III, numerus - III);
    *fructus = (i64)n;
    redde (b32)(n >= ZEPHYRUM);
}

interior b32
_aed_sprintf (
       Machinula* m,
    constans i64* argumenta,
             s32  numerus,
             i64* fructus)
{
    Formatio f;
         s64 n;

    f.regio_buf  = (i8*)(memoriae_index)argumenta[ZEPHYRUM];
    f.cap        = (memoriae_index)0x7FFFFFFF;
    f.scriptum   = ZEPHYRUM;
    f.fluxus     = NIHIL;
    n = _formare(m, &f,
        (constans character*)(memoriae_index)argumenta[I],
        argumenta + II, numerus - II);
    *fructus = (i64)n;
    redde (b32)(n >= ZEPHYRUM);
}

/* scriptura-retro errno (interview Q1/M2b): post aedificata quae
 * errno hospitis ponunt, cella VM renovatur */
interior vacuum
_errno_retro (
    Machinula* m)
{
    si (m->cella_errno != NIHIL)
    {
        *m->cella_errno = (s64)errno;
    }
}

interior b32
_aed_strcmp (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    *fr = (i64)(s64)strcmp(
        (constans character*)(memoriae_index)a[ZEPHYRUM],
        (constans character*)(memoriae_index)a[I]);
    redde VERUM;
}

interior b32
_aed_strncmp (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    *fr = (i64)(s64)strncmp(
        (constans character*)(memoriae_index)a[ZEPHYRUM],
        (constans character*)(memoriae_index)a[I],
        (memoriae_index)a[II]);
    redde VERUM;
}

interior b32
_aed_strchr (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    *fr = (i64)(memoriae_index)strchr(
        (constans character*)(memoriae_index)a[ZEPHYRUM],
        (int)(s64)_canonicum(a[I], MEDULLA_TYPUS_S32));
    redde VERUM;
}

/* M5b I.5: aedificata pura II. memchr, strcat, strrchr, exp, ceil
 * PURA (inscriptio libc in tabula - codex nativus ea ipse vocat). */
interior b32
_aed_memchr (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    *fr = (i64)(memoriae_index)memchr(
        (constans vacuum*)(memoriae_index)a[ZEPHYRUM],
        (int)(s64)_canonicum(a[I], MEDULLA_TYPUS_S32),
        (memoriae_index)a[II]);
    redde VERUM;
}

interior b32
_aed_strcat (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    *fr = (i64)(memoriae_index)strcat(
        (character*)(memoriae_index)a[ZEPHYRUM],
        (constans character*)(memoriae_index)a[I]);
    redde VERUM;
}

interior b32
_aed_strrchr (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    *fr = (i64)(memoriae_index)strrchr(
        (constans character*)(memoriae_index)a[ZEPHYRUM],
        (int)(s64)_canonicum(a[I], MEDULLA_TYPUS_S32));
    redde VERUM;
}

interior b32
_aed_exp (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    *fr = _verbum_de_f64(exp(_f64_de_verbo(a[ZEPHYRUM])));
    redde VERUM;
}

interior b32
_aed_ceil (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    *fr = _verbum_de_f64(ceil(_f64_de_verbo(a[ZEPHYRUM])));
    redde VERUM;
}

/* UNCUS ASSERT (assert domus = macrum super hanc functionem,
 * systema_c89.h). Halitus SISTERE, non VITIUM: programma nativum
 * per abort (SIGABRT) perit, et cursor halitum non-VITIUM in prole
 * in SIGABRT vertit (I.4) - CREDO_RUIT_CUM(assert(0), SIGABRT)
 * utrobique idem videt. Textus: expressio et via ad CC litteras
 * truncantur. */
interior b32
_aed_assertio_fracta (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    character nuntius[DXII];

    (vacuum)n;
    *fr = ZEPHYRUM;
    si (   !_memoriam_probare(m, a[ZEPHYRUM], I)
        || !_memoriam_probare(m, a[I], I))
    {
        redde FALSUM;
    }
    sprintf(nuntius, "assertio fracta: %.200s (%.200s:%d)",
        (constans character*)(memoriae_index)a[ZEPHYRUM],
        (constans character*)(memoriae_index)a[I],
        (int)(s64)_canonicum(a[II], MEDULLA_TYPUS_S32));
    _halitum_ponere(m, MACHINULA_SISTERE, I, nuntius);
    redde FALSUM;
}

interior b32
_aed_strstr (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    *fr = (i64)(memoriae_index)strstr(
        (constans character*)(memoriae_index)a[ZEPHYRUM],
        (constans character*)(memoriae_index)a[I]);
    redde VERUM;
}

interior b32
_aed_strncpy (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    strncpy((character*)(memoriae_index)a[ZEPHYRUM],
        (constans character*)(memoriae_index)a[I],
        (memoriae_index)a[II]);
    *fr = a[ZEPHYRUM];
    redde VERUM;
}

interior b32
_aed_memmove (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    memmove((vacuum*)(memoriae_index)a[ZEPHYRUM],
        (constans vacuum*)(memoriae_index)a[I],
        (memoriae_index)a[II]);
    *fr = a[ZEPHYRUM];
    redde VERUM;
}

interior b32
_aed_atoi (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    *fr = (i64)(s64)atoi(
        (constans character*)(memoriae_index)a[ZEPHYRUM]);
    redde VERUM;
}

interior b32
_aed_atof (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    *fr = _verbum_de_f64(atof(
        (constans character*)(memoriae_index)a[ZEPHYRUM]));
    redde VERUM;
}

interior b32
_aed_abs (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    s64 v = (s64)_canonicum(a[ZEPHYRUM], MEDULLA_TYPUS_S32);

    (vacuum)m; (vacuum)n;
    *fr = _canonicum((i64)((v < ZEPHYRUM) ? -v : v),
        MEDULLA_TYPUS_S32);
    redde VERUM;
}

interior b32
_aed_strtod (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    character* finis = NIHIL;
          f64  v;

    (vacuum)n;
    errno = ZEPHYRUM;
    v = strtod((constans character*)(memoriae_index)a[ZEPHYRUM],
        &finis);
    si (a[I] != ZEPHYRUM)
    {
        i64 verbum = (i64)(memoriae_index)finis;

        memcpy((vacuum*)(memoriae_index)a[I], &verbum,
            magnitudo(i64));
    }
    _errno_retro(m);
    *fr = _verbum_de_f64(v);
    redde VERUM;
}

interior b32
_aed_strtol (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    character* finis = NIHIL;
       longus  v;

    (vacuum)n;
    errno = ZEPHYRUM;
    v = strtol((constans character*)(memoriae_index)a[ZEPHYRUM],
        &finis, (int)(s64)_canonicum(a[II], MEDULLA_TYPUS_S32));
    si (a[I] != ZEPHYRUM)
    {
        i64 verbum = (i64)(memoriae_index)finis;

        memcpy((vacuum*)(memoriae_index)a[I], &verbum,
            magnitudo(i64));
    }
    _errno_retro(m);
    *fr = (i64)(s64)v;
    redde VERUM;
}

interior b32
_aed_strtoul (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
            character* finis = NIHIL;
    insignatus longus  v;

    (vacuum)n;
    errno = ZEPHYRUM;
    v = strtoul((constans character*)(memoriae_index)a[ZEPHYRUM],
        &finis, (int)(s64)_canonicum(a[II], MEDULLA_TYPUS_S32));
    si (a[I] != ZEPHYRUM)
    {
        i64 verbum = (i64)(memoriae_index)finis;

        memcpy((vacuum*)(memoriae_index)a[I], &verbum,
            magnitudo(i64));
    }
    _errno_retro(m);
    *fr = (i64)v;
    redde VERUM;
}

#define AED_CTYPE(TITULUS, FUNCTIO) \
interior b32 \
TITULUS (Machinula* m, constans i64* a, s32 n, i64* fr) \
{ \
    (vacuum)m; (vacuum)n; \
    *fr = (i64)(s64)FUNCTIO( \
        (int)(s64)_canonicum(a[ZEPHYRUM], MEDULLA_TYPUS_S32)); \
    redde VERUM; \
}

AED_CTYPE(_aed_isalpha, isalpha)
AED_CTYPE(_aed_isdigit, isdigit)
AED_CTYPE(_aed_islower, islower)
AED_CTYPE(_aed_isupper, isupper)
AED_CTYPE(_aed_isspace, isspace)
AED_CTYPE(_aed_iscntrl, iscntrl)
AED_CTYPE(_aed_tolower, tolower)
AED_CTYPE(_aed_toupper, toupper)

#define AED_MATH1(TITULUS, FUNCTIO) \
interior b32 \
TITULUS (Machinula* m, constans i64* a, s32 n, i64* fr) \
{ \
    (vacuum)m; (vacuum)n; \
    *fr = _verbum_de_f64(FUNCTIO(_f64_de_verbo(a[ZEPHYRUM]))); \
    redde VERUM; \
}

AED_MATH1(_aed_sin, sin)
AED_MATH1(_aed_cos, cos)
AED_MATH1(_aed_sqrt, sqrt)
AED_MATH1(_aed_floor, floor)

interior b32
_aed_pow (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    *fr = _verbum_de_f64(pow(_f64_de_verbo(a[ZEPHYRUM]),
        _f64_de_verbo(a[I])));
    redde VERUM;
}

interior b32
_aed_fmod (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    *fr = _verbum_de_f64(fmod(_f64_de_verbo(a[ZEPHYRUM]),
        _f64_de_verbo(a[I])));
    redde VERUM;
}

interior b32
_aed_ldexp (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    *fr = _verbum_de_f64(ldexp(_f64_de_verbo(a[ZEPHYRUM]),
        (int)(s64)_canonicum(a[I], MEDULLA_TYPUS_S32)));
    redde VERUM;
}

interior b32
_aed_fflush (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    *fr = ZEPHYRUM;
    si (n < I || a[ZEPHYRUM] == ZEPHYRUM)
    {
        /* 0 = NIHIL (omnia effundere); ambiguitas cum stdin
         * consulta - fflush(stdin) indefinitum, nemo perdit */
        (vacuum)fflush(NIHIL);
    }
    alioquin
    {
        FILE* pl = _ansam_solvere(m, a[ZEPHYRUM]);

        si (pl != NIHIL)
        {
            (vacuum)fflush(pl);
        }
    }
    redde VERUM;
}

/* time_t hospitis = longus (8 octeti) - verbum integrum;
 * scriptura per monstratorem eodem valore ac fructus (vocatio UNA) */
interior b32
_aed_time (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    time_t v;

    si (m->recusationes & MACHINULA_RECUSARE_TEMPUS)
    {
        _recusare(m, "time in sessione recusatum"
            " - determinismus replicationis");
        redde FALSUM;
    }
    v = time(NIHIL);
    si (n >= I && a[ZEPHYRUM] != ZEPHYRUM)
    {
        i64 verbum = (i64)(s64)v;

        memcpy((vacuum*)(memoriae_index)a[ZEPHYRUM], &verbum,
            magnitudo(i64));
    }
    *fr = (i64)(s64)v;
    redde VERUM;
}


/* ==================================================
 * Ansae plagularum (M2d) - FILE* = ansa opaca (DECISUS Q1)
 * ================================================== */

interior FILE*
_ansam_solvere (
    Machinula* m,
          i64  ansa)
{
    /* M4b: locelli 0/1/2 redirectiones facultativae (captura) */
    si (ansa == ZEPHYRUM)
    {
        redde m->ansae[ZEPHYRUM] != NIHIL ? m->ansae[ZEPHYRUM]
            : stdin;
    }
    si (ansa == I)
    {
        redde m->ansae[I] != NIHIL ? m->ansae[I] : stdout;
    }
    si (ansa == II)
    {
        redde m->ansae[II] != NIHIL ? m->ansae[II] : stderr;
    }
    si (ansa >= III && ansa < (i64)ANSAE_MAXIMAE)
    {
        redde m->ansae[ansa];
    }
    redde NIHIL;
}

/* M4b: halitus recusationis (politica sessionis, non defectus) */
interior vacuum
_recusare (
             Machinula* m,
    constans character* nuntius)
{
    _halitum_ponere(m, MACHINULA_RECUSATIO, I, nuntius);
}

interior b32
_aed_fopen (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    FILE* pl;
    i64 ansa = ZEPHYRUM;

    (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_SCRIPTURAS)
    {
        constans character* modus =
            (constans character*)(memoriae_index)a[I];

        si (   modus == NIHIL || strchr(modus, 'w') != NIHIL
            || strchr(modus, 'a') != NIHIL
            || strchr(modus, '+') != NIHIL)
        {
            _recusare(m, "fopen scribens in sessione recusatus"
                " - dilatio nominata (umbra)");
            redde FALSUM;
        }
    }
    errno = ZEPHYRUM;
    pl =
        lectiones_fopen((constans character*)(memoriae_index)a[ZEPHYRUM],
        (constans character*)(memoriae_index)a[I]);
    si (pl != NIHIL)
    {
        i64 k;

        per (k = III; k < (i64)ANSAE_MAXIMAE; k++)
        {
            si (m->ansae[k] == NIHIL)
            {
                m->ansae[k]  = pl;
                ansa         = k;
                frange;
            }
        }
        si (ansa == ZEPHYRUM)
        {
            fclose(pl);
            _vitium(m, "ansae exhaustae");
            redde FALSUM;
        }
    }
    _errno_retro(m);
    *fr = ansa;
    redde VERUM;
}

interior b32
_aed_fclose (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
     i64  ansa  = a[ZEPHYRUM];
    FILE* pl    = _ansam_solvere(m, ansa);

    (vacuum)n;
    si (pl == NIHIL || ansa < III)
    {
        _vitium(m, "fclose: ansa ignota");
        redde FALSUM;
    }
    *fr             = (i64)(s64)fclose(pl);
    m->ansae[ansa]  = NIHIL;
    redde VERUM;
}

interior b32
_aed_fread (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    FILE* pl = _ansam_solvere(m, a[III]);

    (vacuum)n;
    si (   a[III] == ZEPHYRUM
        && (m->recusationes & MACHINULA_RECUSARE_INITUM))
    {
        _recusare(m, "lectio stdin in sessione recusata"
            " - dilatio nominata (acta)");
        redde FALSUM;
    }
    si (pl == NIHIL)
    {
        _vitium(m, "fread: ansa ignota");
        redde FALSUM;
    }
    *fr = (i64)fread((vacuum*)(memoriae_index)a[ZEPHYRUM],
        (memoriae_index)a[I], (memoriae_index)a[II], pl);
    redde VERUM;
}

interior b32
_aed_fwrite (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    FILE* pl = _ansam_solvere(m, a[III]);

    (vacuum)n;
    si (pl == NIHIL)
    {
        _vitium(m, "fwrite: ansa ignota");
        redde FALSUM;
    }
    *fr = (i64)fwrite((constans vacuum*)(memoriae_index)a[ZEPHYRUM],
        (memoriae_index)a[I], (memoriae_index)a[II], pl);
    redde VERUM;
}

interior b32
_aed_fseek (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    FILE* pl = _ansam_solvere(m, a[ZEPHYRUM]);

    (vacuum)n;
    si (pl == NIHIL)
    {
        _vitium(m, "fseek: ansa ignota");
        redde FALSUM;
    }
    *fr = (i64)(s64)fseek(pl, (long)(s64)a[I],
        (int)(s64)_canonicum(a[II], MEDULLA_TYPUS_S32));
    redde VERUM;
}

interior b32
_aed_ftell (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    FILE* pl = _ansam_solvere(m, a[ZEPHYRUM]);

    (vacuum)n;
    si (pl == NIHIL)
    {
        _vitium(m, "ftell: ansa ignota");
        redde FALSUM;
    }
    *fr = (i64)(s64)ftell(pl);
    redde VERUM;
}

interior b32
_aed_fgets (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
         FILE* pl = _ansam_solvere(m, a[II]);
    character* fructus_hospitis;

    (vacuum)n;
    si (   a[II] == ZEPHYRUM
        && (m->recusationes & MACHINULA_RECUSARE_INITUM))
    {
        _recusare(m, "lectio stdin in sessione recusata"
            " - dilatio nominata (acta)");
        redde FALSUM;
    }
    si (pl == NIHIL)
    {
        _vitium(m, "fgets: ansa ignota");
        redde FALSUM;
    }
    fructus_hospitis = fgets((character*)(memoriae_index)a[ZEPHYRUM],
        (int)(s64)_canonicum(a[I], MEDULLA_TYPUS_S32), pl);
    /* fructus = monstrator HOSPITIS (= hospes verus) aut NIHIL */
    *fr = (fructus_hospitis != NIHIL) ? a[ZEPHYRUM] : ZEPHYRUM;
    redde VERUM;
}

interior b32
_aed_fputc (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    FILE* pl = _ansam_solvere(m, a[I]);

    (vacuum)n;
    si (pl == NIHIL)
    {
        _vitium(m, "fputc: ansa ignota");
        redde FALSUM;
    }
    *fr = (i64)(s64)fputc(
        (int)(s64)_canonicum(a[ZEPHYRUM], MEDULLA_TYPUS_S32), pl);
    redde VERUM;
}

/* M5b I.5: fputs per ansam (flumina 1/2 per redirectionem
 * machinulae eunt) */
interior b32
_aed_fputs (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    FILE* pl = _ansam_solvere(m, a[I]);

    (vacuum)n;
    si (pl == NIHIL)
    {
        _vitium(m, "fputs: ansa ignota");
        redde FALSUM;
    }
    *fr = (i64)(s64)fputs(
        (constans character*)(memoriae_index)a[ZEPHYRUM], pl);
    redde VERUM;
}

/* M5b I.5: fgetc; stdin in sessione recusatur ut fgets */
interior b32
_aed_fgetc (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    FILE* pl = _ansam_solvere(m, a[ZEPHYRUM]);

    (vacuum)n;
    si (   a[ZEPHYRUM] == ZEPHYRUM
        && (m->recusationes & MACHINULA_RECUSARE_INITUM))
    {
        _recusare(m, "lectio stdin in sessione recusata"
            " - dilatio nominata (acta)");
        redde FALSUM;
    }
    si (pl == NIHIL)
    {
        _vitium(m, "fgetc: ansa ignota");
        redde FALSUM;
    }
    *fr = (i64)(s64)fgetc(pl);
    redde VERUM;
}

interior b32
_aed_remove (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_SCRIPTURAS)
    {
        _recusare(m, "remove in sessione recusatum");
        redde FALSUM;
    }
    lectiones_notare(LECTIO_SCRIPSIT,
        (constans character*)(memoriae_index)a[ZEPHYRUM]);
    errno = ZEPHYRUM;
    /* <tolera codex="SCRIPTURA_PRAETERITA" (>machinula: libc hospitis
     * exacta (errno, valor int) - notatur supra */
    *fr = (i64)(s64)remove(
        (constans character*)(memoriae_index)a[ZEPHYRUM]);
    _errno_retro(m);
    redde VERUM;
}

interior b32
_aed_rename (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_SCRIPTURAS)
    {
        _recusare(m, "rename in sessione recusatum");
        redde FALSUM;
    }
    lectiones_notare(LECTIO_SCRIPSIT,
        (constans character*)(memoriae_index)a[ZEPHYRUM]);
    lectiones_notare(LECTIO_SCRIPSIT,
        (constans character*)(memoriae_index)a[I]);
    errno = ZEPHYRUM;
    /* <tolera codex="SCRIPTURA_PRAETERITA" (>machinula: libc hospitis
     * exacta (errno, valor int) - notatur supra */
    *fr = (i64)(s64)rename(
        (constans character*)(memoriae_index)a[ZEPHYRUM],
        (constans character*)(memoriae_index)a[I]);
    _errno_retro(m);
    redde VERUM;
}

/* stat/gettimeofday: forma nostra ≡ formae hospitis CERTIFICATA
 * (auspex_posix.sh) - scriptura DIRECTA per monstratorem hospitis */
interior b32
_aed_stat (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    errno = ZEPHYRUM;
    *fr = (i64)(s64)lectiones_stat(
        (constans character*)(memoriae_index)a[ZEPHYRUM],
        (structura stat*)(memoriae_index)a[I]);
    _errno_retro(m);
    redde VERUM;
}

interior b32
_aed_mkdir (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_SCRIPTURAS)
    {
        _recusare(m, "mkdir in sessione recusatum");
        redde FALSUM;
    }
    lectiones_notare(LECTIO_SCRIPSIT,
        (constans character*)(memoriae_index)a[ZEPHYRUM]);
    errno = ZEPHYRUM;
    /* <tolera codex="SCRIPTURA_PRAETERITA" (>machinula: libc hospitis
     * exacta (errno, valor int, modus quivis) - notatur supra */
    *fr = (i64)(s64)mkdir(
        (constans character*)(memoriae_index)a[ZEPHYRUM],
        (mode_t)(s64)_canonicum(a[I], MEDULLA_TYPUS_S32));
    _errno_retro(m);
    redde VERUM;
}

interior b32
_aed_getcwd (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    character* fructus_hospitis;

    (vacuum)n;
    errno = ZEPHYRUM;
    fructus_hospitis = getcwd(
        (character*)(memoriae_index)a[ZEPHYRUM],
        (memoriae_index)a[I]);
    _errno_retro(m);
    *fr = (fructus_hospitis != NIHIL) ? a[ZEPHYRUM] : ZEPHYRUM;
    redde VERUM;
}

interior b32
_aed_gettimeofday (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_TEMPUS)
    {
        _recusare(m, "gettimeofday in sessione recusatum"
            " - determinismus replicationis");
        redde FALSUM;
    }
    *fr = (i64)(s64)gettimeofday(
        (structura timeval*)(memoriae_index)a[ZEPHYRUM], NIHIL);
    redde VERUM;
}

interior b32
_aed_clock (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)a; (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_TEMPUS)
    {
        _recusare(m, "clock in sessione recusatum"
            " - determinismus replicationis");
        redde FALSUM;
    }
    *fr = (i64)(s64)clock();
    redde VERUM;
}

interior b32
_aed_unlink (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_SCRIPTURAS)
    {
        _recusare(m, "unlink in sessione recusatum");
        redde FALSUM;
    }
    lectiones_notare(LECTIO_SCRIPSIT,
        (constans character*)(memoriae_index)a[ZEPHYRUM]);
    errno = ZEPHYRUM;
    /* <tolera codex="SCRIPTURA_PRAETERITA" (>machinula: libc hospitis
     * exacta (errno, valor int) - notatur supra */
    *fr = (i64)(s64)unlink(
        (constans character*)(memoriae_index)a[ZEPHYRUM]);
    _errno_retro(m);
    redde VERUM;
}

/* tm hospitis staticum EXTRA regionem redditur - lectio sola per
 * novem campos normae (praefixum idem); mktime cum tm hospitis
 * PERICULUM nominatum (tm_gmtoff ultra formam systematis) - corpus
 * mktime non vocat (auditum M2d) */
interior b32
_aed_localtime (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    *fr = (i64)(memoriae_index)localtime(
        (constans time_t*)(memoriae_index)a[ZEPHYRUM]);
    redde VERUM;
}

/* CANALIS LECTIONUM (examen 96, spec canalis-lectionum): scripta
 * sessionis per filum legunt, filum per lib/lectiones.c notat, quae
 * getenv("FABRICA_LECTIONES") legit - antea 'decipula vocata:
 * getenv'. LACUNA NOTA: sub FABRICA_LECTIONES lectiones_notare
 * ulterius currit (open/write + magnitudo(_via_aperta) quam demissio
 * aestimare nequit - 'magnitudo inaestimabilis'); colloquium nondum
 * sub fabrica currit (park in tabulario). */
interior b32
_aed_getenv (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m;
    (vacuum)n;
    *fr = (i64)(memoriae_index)getenv(
        (constans character*)(memoriae_index)a[ZEPHYRUM]);
    redde VERUM;
}


/* ==================================================
 * DIRECTORIA, AMBITUS, IDENTITAS (M5b I.2)
 * ================================================== */

interior DirectoriumApertum*
_directorium_invenire (
    constans Machinula* m,
                   i64  ansa)
{
    DirectoriumApertum* d;

    si (ansa == ZEPHYRUM)
    {
        redde NIHIL;
    }
    per (d = m->directoria; d != NIHIL; d = d->proximum)
    {
        si (   d->hospes                       != NIHIL
            && (i64)(memoriae_index)d->bloccus == ansa)
        {
            redde d;
        }
    }
    redde NIHIL;
}

/* sessio: licet (lectio); notatur ut iter_directoria (D aut A) */
interior b32
_aed_opendir (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    constans character* via =
        (constans character*)(memoriae_index)a[ZEPHYRUM];
    DirectoriumApertum* d;
                   DIR* hospes;
                vacuum* bloccus;

    (vacuum)n;
    *fr    = ZEPHYRUM;
    errno  = ZEPHYRUM;
    /* <tolera codex="CANALIS_PRAETERITUS" (>machinula: libc hospitis
     * exacta (errno, monstrator) - notatur infra */
    hospes = opendir(via);
    _errno_retro(m);
    si (hospes == NIHIL)
    {
        lectiones_notare(LECTIO_ABSENS, via);
        redde VERUM;
    }
    lectiones_notare(LECTIO_ENUMERAVIT, via);
    bloccus = regio_allocare(m->regio, magnitudo(structura dirent));
    per (d = m->directoria; d != NIHIL && d->hospes != NIHIL;
        d = d->proximum)
    {
    }
    si (d == NIHIL && bloccus != NIHIL)
    {
        d = officina_piscina_allocare(m->piscina, magnitudo(*d));
        si (d != NIHIL)
        {
            d->proximum    = m->directoria;
            m->directoria  = d;
        }
    }
    si (d == NIHIL || bloccus == NIHIL)
    {
        closedir(hospes);
        _vitium(m, "opendir: memoria exhausta");
        redde FALSUM;
    }
    d->hospes   = hospes;
    d->bloccus  = bloccus;
    *fr         = (i64)(memoriae_index)bloccus;
    redde VERUM;
}

/* introitus hospitis in bloccum regionis exscribitur: d_reclen
 * octeti solum (introitus hospitis brevior quam structura esse
 * potest), reliqua zephyra */
interior b32
_aed_readdir (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
          DirectoriumApertum* d = _directorium_invenire(m,
              a[ZEPHYRUM]);
    constans structura dirent* introitus;
               memoriae_index longitudo;

    (vacuum)n;
    si (d == NIHIL)
    {
        _vitium(m, "readdir: ansa insana");
        redde FALSUM;
    }
    *fr        = ZEPHYRUM;
    introitus  = readdir(d->hospes);
    si (introitus == NIHIL)
    {
        redde VERUM;
    }
    longitudo = (memoriae_index)introitus->d_reclen;
    si (longitudo > magnitudo(structura dirent))
    {
        longitudo = magnitudo(structura dirent);
    }
    memset(d->bloccus, ZEPHYRUM, magnitudo(structura dirent));
    memcpy(d->bloccus, introitus, longitudo);
    *fr = (i64)(memoriae_index)d->bloccus;
    redde VERUM;
}

interior b32
_aed_closedir (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    DirectoriumApertum* d = _directorium_invenire(m, a[ZEPHYRUM]);

    (vacuum)n;
    si (d == NIHIL)
    {
        _vitium(m, "closedir: ansa insana");
        redde FALSUM;
    }
    *fr = (i64)(s64)closedir(d->hospes);
    (vacuum)regio_liberare(m->regio, d->bloccus);
    d->hospes   = NIHIL;
    d->bloccus  = NIHIL;
    redde VERUM;
}

/* nexum IPSUM describit; sessio: licet; X si exstat, A si non (ut
 * lectiones_stat) */
interior b32
_aed_lstat (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    constans character* via =
        (constans character*)(memoriae_index)a[ZEPHYRUM];
                   s32 fructus;

    (vacuum)n;
    errno = ZEPHYRUM;
    /* <tolera codex="CANALIS_PRAETERITUS" (>machinula: libc hospitis
     * exacta (errno, valor int) - notatur infra */
    fructus = (s32)lstat(via,
        (structura stat*)(memoriae_index)a[I]);
    _errno_retro(m);
    lectiones_notare((fructus == ZEPHYRUM) ? LECTIO_EXSTAT
        : LECTIO_ABSENS, via);
    *fr = (i64)(s64)fructus;
    redde VERUM;
}

interior b32
_aed_rmdir (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_SCRIPTURAS)
    {
        _recusare(m, "rmdir in sessione recusatum");
        redde FALSUM;
    }
    lectiones_notare(LECTIO_SCRIPSIT,
        (constans character*)(memoriae_index)a[ZEPHYRUM]);
    errno = ZEPHYRUM;
    /* <tolera codex="SCRIPTURA_PRAETERITA" (>machinula: libc hospitis
     * exacta (errno, valor int) - notatur supra */
    *fr = (i64)(s64)rmdir(
        (constans character*)(memoriae_index)a[ZEPHYRUM]);
    _errno_retro(m);
    redde VERUM;
}

/* ambitus PROCESSUS mutatur (hospes et machinula eundem habent):
 * in sessione recusatur ut scriptura */
interior b32
_aed_setenv (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_SCRIPTURAS)
    {
        _recusare(m, "setenv in sessione recusatum");
        redde FALSUM;
    }
    errno = ZEPHYRUM;
    *fr = (i64)(s64)setenv(
        (constans character*)(memoriae_index)a[ZEPHYRUM],
        (constans character*)(memoriae_index)a[I],
        (integer)(s64)_canonicum(a[II], MEDULLA_TYPUS_S32));
    _errno_retro(m);
    redde VERUM;
}

interior b32
_aed_unsetenv (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_SCRIPTURAS)
    {
        _recusare(m, "unsetenv in sessione recusatum");
        redde FALSUM;
    }
    errno = ZEPHYRUM;
    *fr = (i64)(s64)unsetenv(
        (constans character*)(memoriae_index)a[ZEPHYRUM]);
    _errno_retro(m);
    redde VERUM;
}

/* sessio: recusatur vexillo processuum (valor inter replicationes
 * differt) */
interior b32
_aed_getpid (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)a;
    (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_PROCESSUS)
    {
        _recusare(m, "getpid in sessione recusatum");
        redde FALSUM;
    }
    *fr = (i64)(s64)getpid();
    redde VERUM;
}

/* M5b I.3: aedificata processuum. fork NON purgat flumina (nec
 * nativum purgat - programma fflush ante vocat); in latere prolis
 * signum ponitur. */
interior b32
_aed_fork (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    pid_t proles;

    (vacuum)a;
    (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_PROCESSUS)
    {
        _recusare(m, "fork in sessione recusatum");
        redde FALSUM;
    }
    errno   = ZEPHYRUM;
    proles  = fork();
    si (proles == (pid_t)ZEPHYRUM)
    {
        m->proles = VERUM;
    }
    *fr = (i64)(s64)proles;
    _errno_retro(m);
    redde VERUM;
}

/* monstrator status NIHIL licet; alioquin ANTE vocationem probatur
 * (proles non colligitur si monstrator insanus) */
interior b32
_aed_waitpid (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_PROCESSUS)
    {
        _recusare(m, "waitpid in sessione recusatum");
        redde FALSUM;
    }
    si (   a[I] != (i64)ZEPHYRUM
        && !_memoriam_probare(m, a[I], magnitudo(integer)))
    {
        redde FALSUM;
    }
    errno = ZEPHYRUM;
    *fr = (i64)(s64)waitpid(
        (pid_t)(s64)_canonicum(a[ZEPHYRUM], MEDULLA_TYPUS_S32),
        (integer*)(memoriae_index)a[I],
        (integer)(s64)_canonicum(a[II], MEDULLA_TYPUS_S32));
    _errno_retro(m);
    redde VERUM;
}

/* processus et signum programmatis hospiti UT SUNT traduntur
 * (interpres non est carcer; sessio totum recusat) */
interior b32
_aed_kill (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_PROCESSUS)
    {
        _recusare(m, "kill in sessione recusatum");
        redde FALSUM;
    }
    errno = ZEPHYRUM;
    *fr = (i64)(s64)kill(
        (pid_t)(s64)_canonicum(a[ZEPHYRUM], MEDULLA_TYPUS_S32),
        (integer)(s64)_canonicum(a[I], MEDULLA_TYPUS_S32));
    _errno_retro(m);
    redde VERUM;
}

/* monstrator secundus (residuum) NIHIL licet */
interior b32
_aed_nanosleep (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_TEMPUS)
    {
        _recusare(m, "nanosleep in sessione recusatum");
        redde FALSUM;
    }
    si (   !_memoriam_probare(m, a[ZEPHYRUM],
               magnitudo(structura timespec))
        || (   a[I] != (i64)ZEPHYRUM
            && !_memoriam_probare(m, a[I],
                   magnitudo(structura timespec))))
    {
        redde FALSUM;
    }
    errno = ZEPHYRUM;
    *fr = (i64)(s64)nanosleep(
        (constans structura timespec*)(memoriae_index)a[ZEPHYRUM],
        (structura timespec*)(memoriae_index)a[I]);
    _errno_retro(m);
    redde VERUM;
}

/* in PROLE: processus statim finitur, flumina NON purgantur (ut
 * nativum). EXTRA prolem: halitus BENE cum codice ut exit - hospes
 * (cursor, probatio) vivit; differentia a nativo NOMINATA. */
interior b32
_aed_exit_statim (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    s64 codex = (s64)_canonicum(a[ZEPHYRUM], MEDULLA_TYPUS_S32);

    (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_PROCESSUS)
    {
        _recusare(m, "_exit in sessione recusatum");
        redde FALSUM;
    }
    si (m->proles)
    {
        _exit((integer)codex);
    }
    *fr = ZEPHYRUM;
    _halitum_ponere(m, MACHINULA_BENE, codex, NIHIL);
    redde FALSUM;
}

/* lectores status: in libc macrae sunt, hic functiones (purae
 * arithmeticae; in sessione licent) */
interior b32
_aed_wifexited (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    integer status = (integer)(s64)_canonicum(a[ZEPHYRUM],
        MEDULLA_TYPUS_S32);

    (vacuum)m;
    (vacuum)n;
    *fr = (i64)(WIFEXITED(status) ? I : ZEPHYRUM);
    redde VERUM;
}

interior b32
_aed_wifsignaled (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    integer status = (integer)(s64)_canonicum(a[ZEPHYRUM],
        MEDULLA_TYPUS_S32);

    (vacuum)m;
    (vacuum)n;
    *fr = (i64)(WIFSIGNALED(status) ? I : ZEPHYRUM);
    redde VERUM;
}

interior b32
_aed_wtermsig (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    integer status = (integer)(s64)_canonicum(a[ZEPHYRUM],
        MEDULLA_TYPUS_S32);

    (vacuum)m;
    (vacuum)n;
    *fr = (i64)(s64)WTERMSIG(status);
    redde VERUM;
}

interior b32
_aed_wexitstatus (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    integer status = (integer)(s64)_canonicum(a[ZEPHYRUM],
        MEDULLA_TYPUS_S32);

    (vacuum)m;
    (vacuum)n;
    *fr = (i64)(s64)WEXITSTATUS(status);
    redde VERUM;
}

/* SALTUS NON LOCALES (M5b I.1). setjmp in ambitu vocantis (jmp_buf
 * = int[48], CXCII octeti) sex verba LXIV scribit: numerum
 * tabulatorum, cursorem stivae, instructionem vocationis setjmp,
 * registrum destinationis eius, seriem tabulati, signum. longjmp
 * tabulata ad numerum truncat, cursorem restituit, valorem in
 * registrum scribit et post vocationem setjmp resumit.
 * Tabulata INTERPRETIS mutantur: codex nativus haec vocare nequit
 * (machinula_aedificatum_interpretis; dorsum recusat nominatim).
 * DIFFERENTIA NOMINATA: registra tabulati setjmp post saltum
 * valores TEMPORIS SALTUS tenent (clang -O0 idem facit; lex C
 * localia non volatilia mutata indeterminata dicit). */
#define SALTUS_VERBA      VI
#define SALTUS_SIGNUM     ((i64)0x53414C5455533031)   /* "SALTUS01" */

interior b32
_aed_setjmp (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    constans Tabulatum* t = m->tabulatum_summum;
                   i64  verba[SALTUS_VERBA];

    (vacuum)n;
    si (!_memoriam_probare(m, a[ZEPHYRUM], magnitudo(verba)))
    {
        redde FALSUM;
    }
    verba[ZEPHYRUM]  = (i64)officina_xar_numerus(m->tabulata);
    verba[I]         = (i64)m->stiva_cursor;
    verba[II]        = (i64)t->instructio;
    verba[III]      = (i64)(s64)
        t->plana->instructiones[t->instructio].destinatio;
    verba[IV]  = t->series;
    verba[V]   = SALTUS_SIGNUM;
    memcpy((vacuum*)(memoriae_index)a[ZEPHYRUM], verba,
        magnitudo(verba));
    *fr = ZEPHYRUM;
    redde VERUM;
}

interior b32
_aed_longjmp (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    Tabulatum* t;
          i64  verba[SALTUS_VERBA];
          i64  valor = _canonicum(a[I], MEDULLA_TYPUS_S32);
          s64  destinatio;

    (vacuum)n;
    si (!_memoriam_probare(m, a[ZEPHYRUM], magnitudo(verba)))
    {
        redde FALSUM;
    }
    memcpy(verba, (constans vacuum*)(memoriae_index)a[ZEPHYRUM],
        magnitudo(verba));
    si (verba[V] != SALTUS_SIGNUM || verba[ZEPHYRUM] < (i64)I)
    {
        _vitium(m, "longjmp: ambitus insanus");
        redde FALSUM;
    }
    /* tabulatum quod setjmp vocavit rediit: aut numerus minor, aut
     * in loco eius tabulatum ALIUD stat (series differt) */
    si (verba[ZEPHYRUM] > (i64)officina_xar_numerus(m->tabulata))
    {
        _vitium(m, "longjmp: ambitus obsoletus");
        redde FALSUM;
    }
    t = officina_xar_obtinere(m->tabulata, (i32)verba[ZEPHYRUM] - I);
    si (t->series != verba[IV])
    {
        _vitium(m, "longjmp: ambitus obsoletus");
        redde FALSUM;
    }
    destinatio = (s64)verba[III];
    si (   verba[II]  >= (i64)t->plana->numerus
        || destinatio >= (s64)officina_xar_numerus(t->functio->registra))
    {
        _vitium(m, "longjmp: ambitus insanus");
        redde FALSUM;
    }
    officina_xar_truncare(m->tabulata, (i32)verba[ZEPHYRUM]);
    m->tabulatum_summum  = t;
    m->stiva_cursor      = (memoriae_index)verba[I];
    si (valor == ZEPHYRUM)
    {
        valor = I;   /* lex C: longjmp(b, 0) ut 1 traditur */
    }
    si (destinatio >= ZEPHYRUM)
    {
        t->registra[destinatio] = valor;
    }
    t->instructio     = (i32)verba[II] + I;
    m->saltus_factus  = VERUM;
    *fr               = ZEPHYRUM;
    redde VERUM;
}

/* inscriptio functionis libc ut monstrator genericus (typus verus
 * per conventionem AAPCS64 a vocante nativo servatur) */
nomen vacuum (*AedificatumPurum)(vacuum);

/* purum != NIHIL: aedificatum PURUM (D11) - pons statum machinulae
 * non tangit (nec ansas, nec regionem, nec cellam errno, nec
 * recusationes sessionis), ergo codex nativus functionem libc ipsam
 * vocare potest. NIHIL: cum statu - per machinula_pons_nativus. */
nomen structura {
    constans character* titulus;
         MachinulaPons  pons;
      AedificatumPurum  purum;
} AedificatumNota;

interior constans AedificatumNota AEDIFICATA[] = {
    { "malloc", _aed_malloc, NIHIL },
    { "free", _aed_free, NIHIL },
    { "realloc", _aed_realloc, NIHIL },
    { "strlen", _aed_strlen,
        (AedificatumPurum)strlen },
    { "strcpy", _aed_strcpy,
        (AedificatumPurum)strcpy },
    { "memcpy", _aed_memcpy,
        (AedificatumPurum)memcpy },
    { "memset", _aed_memset,
        (AedificatumPurum)memset },
    { "memcmp", _aed_memcmp,
        (AedificatumPurum)memcmp },
    { "fabs", _aed_fabs,
        (AedificatumPurum)fabs },
    { "exit", _aed_exit, NIHIL },
    { "printf", _aed_printf, NIHIL },
    { "fprintf", _aed_fprintf, NIHIL },
    { "snprintf", _aed_snprintf, NIHIL },
    { "sprintf", _aed_sprintf, NIHIL },
    { "strcmp", _aed_strcmp,
        (AedificatumPurum)strcmp },
    { "strncmp", _aed_strncmp,
        (AedificatumPurum)strncmp },
    { "strchr", _aed_strchr,
        (AedificatumPurum)strchr },
    { "strstr", _aed_strstr,
        (AedificatumPurum)strstr },
    { "strncpy", _aed_strncpy,
        (AedificatumPurum)strncpy },
    { "memmove", _aed_memmove,
        (AedificatumPurum)memmove },
    { "atoi", _aed_atoi,
        (AedificatumPurum)atoi },
    { "atof", _aed_atof,
        (AedificatumPurum)atof },
    { "abs", _aed_abs,
        (AedificatumPurum)abs },
    { "strtod", _aed_strtod, NIHIL },
    { "strtol", _aed_strtol, NIHIL },
    { "strtoul", _aed_strtoul, NIHIL },
    { "isalpha", _aed_isalpha,
        (AedificatumPurum)isalpha },
    { "isdigit", _aed_isdigit,
        (AedificatumPurum)isdigit },
    { "islower", _aed_islower,
        (AedificatumPurum)islower },
    { "isupper", _aed_isupper,
        (AedificatumPurum)isupper },
    { "isspace", _aed_isspace,
        (AedificatumPurum)isspace },
    { "iscntrl", _aed_iscntrl,
        (AedificatumPurum)iscntrl },
    { "tolower", _aed_tolower,
        (AedificatumPurum)tolower },
    { "toupper", _aed_toupper,
        (AedificatumPurum)toupper },
    { "sin", _aed_sin,
        (AedificatumPurum)sin },
    { "cos", _aed_cos,
        (AedificatumPurum)cos },
    { "sqrt", _aed_sqrt,
        (AedificatumPurum)sqrt },
    { "floor", _aed_floor,
        (AedificatumPurum)floor },
    { "pow", _aed_pow,
        (AedificatumPurum)pow },
    { "fmod", _aed_fmod,
        (AedificatumPurum)fmod },
    { "ldexp", _aed_ldexp,
        (AedificatumPurum)ldexp },
    { "fflush", _aed_fflush, NIHIL },
    { "time", _aed_time, NIHIL },
    /* M2d: plagulae (ansae) + POSIX */
    { "fopen", _aed_fopen, NIHIL },
    { "fclose", _aed_fclose, NIHIL },
    { "fread", _aed_fread, NIHIL },
    { "fwrite", _aed_fwrite, NIHIL },
    { "fseek", _aed_fseek, NIHIL },
    { "ftell", _aed_ftell, NIHIL },
    { "fgets", _aed_fgets, NIHIL },
    { "fputc", _aed_fputc, NIHIL },
    { "remove", _aed_remove, NIHIL },
    { "rename", _aed_rename, NIHIL },
    { "stat", _aed_stat, NIHIL },
    { "mkdir", _aed_mkdir, NIHIL },
    { "getcwd", _aed_getcwd, NIHIL },
    { "gettimeofday", _aed_gettimeofday, NIHIL },
    { "localtime", _aed_localtime,
        (AedificatumPurum)localtime },
    { "unlink", _aed_unlink, NIHIL },
    { "clock", _aed_clock, NIHIL },
    /* canalis lectionum: lib/lectiones.c legit FABRICA_LECTIONES */
    { "getenv", _aed_getenv,
        (AedificatumPurum)getenv },
    /* M5b I.1: saltus non locales (interpretis solius) */
    { "setjmp", _aed_setjmp, NIHIL },
    { "longjmp", _aed_longjmp, NIHIL },
    /* M5b I.2: directoria, ambitus, identitas */
    { "getpid", _aed_getpid, NIHIL },
    { "lstat", _aed_lstat, NIHIL },
    { "opendir", _aed_opendir, NIHIL },
    { "readdir", _aed_readdir, NIHIL },
    { "closedir", _aed_closedir, NIHIL },
    { "rmdir", _aed_rmdir, NIHIL },
    { "setenv", _aed_setenv, NIHIL },
    { "unsetenv", _aed_unsetenv, NIHIL },
    /* M5b I.3: processus */
    { "fork", _aed_fork, NIHIL },
    { "waitpid", _aed_waitpid, NIHIL },
    { "kill", _aed_kill, NIHIL },
    { "nanosleep", _aed_nanosleep, NIHIL },
    { "_exit", _aed_exit_statim, NIHIL },
    { "WIFEXITED", _aed_wifexited, NIHIL },
    { "WIFSIGNALED", _aed_wifsignaled, NIHIL },
    { "WTERMSIG", _aed_wtermsig, NIHIL },
    { "WEXITSTATUS", _aed_wexitstatus, NIHIL },
    /* M5b I.5: pura II, ansae, uncus assert */
    { "memchr", _aed_memchr,
        (AedificatumPurum)memchr },
    { "strcat", _aed_strcat,
        (AedificatumPurum)strcat },
    { "strrchr", _aed_strrchr,
        (AedificatumPurum)strrchr },
    { "exp", _aed_exp,
        (AedificatumPurum)exp },
    { "ceil", _aed_ceil,
        (AedificatumPurum)ceil },
    { "fputs", _aed_fputs, NIHIL },
    { "fgetc", _aed_fgetc, NIHIL },
    { "_systema_assertio_fracta", _aed_assertio_fracta, NIHIL }
};
/* structuralis - numerus falsus (44 vs 42 verae) lectiones extra
 * tabulam in ansa ligationis fecit; magnitudo drift vetat */
#define AEDIFICATA_NUMERUS \
    ((i32)(magnitudo(AEDIFICATA) / magnitudo(AEDIFICATA[ZEPHYRUM])))

/* CANALIS UNUS aedificatorum - sedes memoriae/reddendi v2 (Q12) */
interior b32
_aedificatum_vocare (
       Machinula* m,
             s64  index,
    constans i64* argumenta,
             s32  numerus,
             i64* fructus)
{
    m->numerus_aedificatorum += I;
    redde AEDIFICATA[index].pons(m, argumenta, numerus, fructus);
}


/* ==================================================
 * Vita + ligatio
 * ================================================== */

/* arcae functionis in congelatione disponuntur (M5 E14): quaeque
 * instructio arca locellum suum fixum accipit intra regionem
 * arcarum tabulati, ergo arca in ansa eundem locellum reddit et
 * stiva per iterationes non crescit. Ordinatio ut olim: XVI
 * minima. Magnitudo aut ordinatio non immediata -> offset -I
 * (vitium nominatum in exsecutione, numquam crescentia tacita). */
interior b32
_arcas_disponere (
         OfficinaPiscina* piscina,
    FunctioPlana* plana)
{
    s32* offsets = NIHIL;
    i32  i;

    plana->arcae_offset     = NIHIL;
    plana->arcae_magnitudo  = ZEPHYRUM;
    plana->arcae_ordinatio  = XVI;
    per (i = ZEPHYRUM; i < plana->numerus; i++)
    {
        constans MedullaInstructio* instructio =
            &plana->instructiones[i];
        memoriae_index mag;
        memoriae_index ordinatio;
        memoriae_index offset;

        si (instructio->op != (s32)MEDULLA_OP_ARCA)
        {
            perge;
        }
        si (offsets == NIHIL)
        {
            i32 k;

            offsets = officina_piscina_allocare(piscina,
                (memoriae_index)plana->numerus * magnitudo(s32));
            si (offsets == NIHIL)
            {
                redde FALSUM;
            }
            per (k = ZEPHYRUM; k < plana->numerus; k++)
            {
                offsets[k] = -I;
            }
        }
        si (   instructio->a.genus != MEDULLA_OPERANDUM_IMMEDIATUM
            || instructio->b.genus != MEDULLA_OPERANDUM_IMMEDIATUM
            || instructio->a.datum.immediatum < (s64)ZEPHYRUM
            || instructio->b.datum.immediatum < (s64)ZEPHYRUM)
        {
            perge;   /* offset -I manet */
        }
        mag        = (memoriae_index)instructio->a.datum.immediatum;
        ordinatio  = (memoriae_index)instructio->b.datum.immediatum;
        si (ordinatio < XVI)
        {
            ordinatio = XVI;   /* arcae XVI-ordinatae semper */
        }
        si ((ordinatio & (ordinatio - I)) != ZEPHYRUM)
        {
            perge;   /* ordinatio non potestas binaria */
        }
        offset = (plana->arcae_magnitudo + ordinatio - I)
            & ~(ordinatio - I);
        si (offset + mag > (memoriae_index)0x7FFFFFFF)
        {
            perge;
        }
        offsets[i]              = (s32)offset;
        plana->arcae_magnitudo  = offset + mag;
        si (ordinatio > plana->arcae_ordinatio)
        {
            plana->arcae_ordinatio = ordinatio;
        }
    }
    plana->arcae_offset = offsets;
    redde VERUM;
}

Machinula*
machinula_creare (OfficinaPiscina* piscina, Conexio* conexio, Regio* regio)
{
    Machinula* m;
          i32  numerus_symbolorum;
          i32  numerus_modulorum;
          i32  i;

    si (piscina == NIHIL || conexio == NIHIL || regio == NIHIL)
    {
        redde NIHIL;
    }
    m = officina_piscina_allocare(piscina, magnitudo(Machinula));
    si (m == NIHIL)
    {
        redde NIHIL;
    }
    memset(m, ZEPHYRUM, magnitudo(Machinula));
    m->piscina   = piscina;
    m->conexio   = conexio;
    m->regio     = regio;
    m->tabulata  = officina_xar_creare(piscina, (i32)magnitudo(Tabulatum));
    m->puncta = officina_xar_creare(piscina,
        (i32)magnitudo(MachinulaPunctum));
    si (m->puncta == NIHIL)
    {
        redde NIHIL;
    }
    m->lineae_modulorum = officina_xar_creare(piscina,
        (i32)magnitudo(MedullaLineae*));
    m->stiva_basis      = (i8*)regio_stiva_initium(regio);
    m->stiva_magnitudo  = regio_stiva_magnitudo_octetorum(regio);
    si (m->tabulata == NIHIL || m->lineae_modulorum == NIHIL)
    {
        redde NIHIL;
    }
    numerus_modulorum = (i32)conexio_numerus_modulorum(conexio);
    per (i = ZEPHYRUM; i < numerus_modulorum; i++)
    {
        MedullaLineae** locellus = officina_xar_addere(m->lineae_modulorum);

        si (locellus != NIHIL)
        {
            *locellus = NIHIL;
        }
    }

    /* ligatio: decipulae notae -> AEDIFICATUM (signum in situ) */
    numerus_symbolorum = (i32)conexio_numerus_symbolorum(conexio);
    per (i = ZEPHYRUM; i < numerus_symbolorum; i++)
    {
        constans ConexioSymbolum* symbolum =
            conexio_symbolum_obtinere(conexio, (s32)i);
        i32 a;

        si (symbolum->genus != CONEXIO_SYMBOLUM_DECIPULA)
        {
            perge;
        }
        per (a = ZEPHYRUM; a < (i32)AEDIFICATA_NUMERUS; a++)
        {
            si (officina_chorda_aequalis_literis(symbolum->titulus,
                    AEDIFICATA[a].titulus))
            {
                ConexioDescriptor* descriptor =
                    (ConexioDescriptor*)symbolum->sedes;

                descriptor->signum  = CONEXIO_SIGNUM_AEDIFICATUM;
                descriptor->index   = (s64)a;
                frange;
            }
        }
    }

    /* congelatio plana (M3): instructiones + operanda cuiusque
     * functionis in acies contiguas - POST ligationem decipularum
     * (exemplar effigiem ligatam capit), ante exsecutionem. IR
     * intactum manet: exemplar machinulae proprium est. */
    {
        i32 numerus_functionum =
            (i32)conexio_numerus_functionum(conexio);
        i32 f;

        m->planae_numerus = numerus_functionum;
        si (numerus_functionum > ZEPHYRUM)
        {
            m->planae = officina_piscina_allocare(piscina,
                (memoriae_index)numerus_functionum
                    * magnitudo(FunctioPlana));
            si (m->planae == NIHIL)
            {
                redde NIHIL;
            }
            memset(m->planae, ZEPHYRUM,
                (memoriae_index)numerus_functionum
                    * magnitudo(FunctioPlana));
        }
        per (f = ZEPHYRUM; f < numerus_functionum; f++)
        {
            constans ConexioFunctioNexa* nexa =
                conexio_functionem_obtinere(conexio, (s32)f);
            constans MedullaFunctio* functio        = nexa->functio;
                       FunctioPlana* plana          =
                           &m->planae[f];
                  MedullaInstructio* instructiones  = NIHIL;
                                i32* initia;
                                i32  blocci_numerus;
                                i32  summa = ZEPHYRUM;
                                i32  b;

            si (functio == NIHIL || functio->blocci == NIHIL)
            {
                perge;   /* plana vacua: introitus -> "fluxus extra
                          * bloccum" (honestas hodierna servata) */
            }
            blocci_numerus = officina_xar_numerus(functio->blocci);
            per (b = ZEPHYRUM; b < blocci_numerus; b++)
            {
                constans MedullaBloccus* bloccus =
                    medulla_bloccum_obtinere(functio, (s32)b);

                summa += officina_xar_numerus(bloccus->instructiones);
                si (!bloccus->terminatus)
                {
                    summa += I;   /* custos fluxus */
                }
            }
            initia = officina_piscina_allocare(piscina,
                ((memoriae_index)blocci_numerus + I)
                    * magnitudo(i32));
            si (initia == NIHIL)
            {
                redde NIHIL;
            }
            si (summa > ZEPHYRUM)
            {
                instructiones = officina_piscina_allocare(piscina,
                    (memoriae_index)summa
                        * magnitudo(MedullaInstructio));
                si (instructiones == NIHIL)
                {
                    redde NIHIL;
                }
            }
            summa = ZEPHYRUM;
            per (b = ZEPHYRUM; b < blocci_numerus; b++)
            {
                constans MedullaBloccus* bloccus =
                    medulla_bloccum_obtinere(functio, (s32)b);
                i32 n = officina_xar_numerus(bloccus->instructiones);

                initia[b] = summa;
                si (n > ZEPHYRUM)
                {
                    (vacuum)officina_xar_copiare_ad_tabulam(
                        bloccus->instructiones,
                        &instructiones[summa], ZEPHYRUM, n);
                }
                summa += n;
                si (!bloccus->terminatus)
                {
                    memset(&instructiones[summa], ZEPHYRUM,
                        magnitudo(MedullaInstructio));
                    instructiones[summa].op =
                        (s32)MACHINULA_OP_FLUXUS_CUSTOS;
                    instructiones[summa].destinatio   = -I;
                    instructiones[summa].extra_index  = -I;
                    summa                             += I;
                }
            }
            initia[blocci_numerus]  = summa;
            plana->instructiones    = instructiones;
            plana->numerus          = summa;
            plana->blocci_initia    = initia;
            plana->blocci_numerus   = blocci_numerus;
            si (!_arcas_disponere(piscina, plana))
            {
                redde NIHIL;
            }
            si (functio->operanda != NIHIL)
            {
                plana->operanda_numerus =
                    officina_xar_numerus(functio->operanda);
            }
            si (plana->operanda_numerus > ZEPHYRUM)
            {
                MedullaOperandum* operanda = officina_piscina_allocare(
                    piscina,
                    (memoriae_index)plana->operanda_numerus
                        * magnitudo(MedullaOperandum));

                si (operanda == NIHIL)
                {
                    redde NIHIL;
                }
                (vacuum)officina_xar_copiare_ad_tabulam(functio->operanda,
                    operanda, ZEPHYRUM, plana->operanda_numerus);
                plana->operanda = operanda;
                si (   functio->operanda_typi != NIHIL
                    && officina_xar_numerus(functio->operanda_typi)
                        == plana->operanda_numerus)
                {
                    MedullaTypusLiminis* typi = officina_piscina_allocare(
                        piscina,
                        (memoriae_index)plana->operanda_numerus
                            * magnitudo(MedullaTypusLiminis));

                    si (typi == NIHIL)
                    {
                        redde NIHIL;
                    }
                    (vacuum)officina_xar_copiare_ad_tabulam(
                        functio->operanda_typi, typi, ZEPHYRUM,
                        plana->operanda_numerus);
                    plana->operanda_typi = typi;
                }
            }
        }
    }

    /* cellae captae */
    {
        OfficinaChorda titulus;
        unio { constans character* c; i8* m; } u;

        u.c              = "errno";
        titulus.datum    = u.m;
        titulus.mensura  = V;
        m->cella_errno   = conexio_sedes_quaerere(conexio, titulus);
    }
    redde m;
}

vacuum
machinula_lineas_praebere (
                 Machinula* machinula,
                       s32  modulus_index,
    constans MedullaLineae* lineae)
{
    MedullaLineae** locellus = officina_xar_obtinere_s(
        machinula->lineae_modulorum, modulus_index);

    si (locellus != NIHIL)
    {
        unio { constans MedullaLineae* c; MedullaLineae* m; } u;

        u.c        = lineae;
        *locellus  = u.m;
    }
}

vacuum
machinula_ansam_ponere (
    Machinula* machinula,
          s32  ansa,
         FILE* plagula)
{
    si (machinula == NIHIL || ansa < ZEPHYRUM || ansa > (s32)II)
    {
        redde;   /* 0/1/2 solum - flumina norma redirigenda */
    }
    machinula->ansae[ansa] = plagula;
}

vacuum
machinula_recusationes_ponere (
    Machinula* machinula,
          i32  vexilla)
{
    si (machinula == NIHIL)
    {
        redde;
    }
    machinula->recusationes = vexilla;
}

b32
machinula_est_proles (
    constans Machinula* machinula)
{
    redde (b32)(machinula != NIHIL && machinula->proles);
}

vacuum
machinula_ansas_claudere (
    Machinula* machinula)
{
    i64 k;

    si (machinula == NIHIL)
    {
        redde;
    }
    per (k = III; k < (i64)ANSAE_MAXIMAE; k++)
    {
        si (machinula->ansae[k] != NIHIL)
        {
            fclose(machinula->ansae[k]);
            machinula->ansae[k] = NIHIL;
        }
    }
    /* directoria relicta (M5b I.2): descriptor hospitis clauditur;
     * bloccus regionis cum regione perit */
    {
        DirectoriumApertum* d;

        per (d = machinula->directoria; d != NIHIL; d = d->proximum)
        {
            si (d->hospes != NIHIL)
            {
                closedir(d->hospes);
                d->hospes   = NIHIL;
                d->bloccus  = NIHIL;
            }
        }
    }
}


/* ==================================================
 * Tabulata
 * ================================================== */

interior b32
_tabulatum_impellere (
                  Machinula* m,
    constans MedullaFunctio* functio,
      constans FunctioPlana* plana,
                        s32  modulus_index,
                        s32  destinatio_vocantis,
               constans i64* argumenta,
                        s32  numerus)
{
    Tabulatum* t;
    memoriae_index basis_arcarum;
    i32 numerus_registrorum = officina_xar_numerus(functio->registra);
    memoriae_index opus = ((memoriae_index)numerus_registrorum
        * magnitudo(i64) + XV) & ~(memoriae_index)XV;
    i32 i;
    i32 numerus_parametrorum = officina_xar_numerus(functio->parametra);

    /* regio arcarum post registra, in eodem impulsu (M5 E14) */
    basis_arcarum = m->stiva_cursor + opus;
    si (plana->arcae_magnitudo > ZEPHYRUM)
    {
        memoriae_index ordinatio = plana->arcae_ordinatio;

        basis_arcarum = (basis_arcarum + ordinatio - I)
            & ~(ordinatio - I);
        opus = ((basis_arcarum + plana->arcae_magnitudo
            - m->stiva_cursor) + XV) & ~(memoriae_index)XV;
    }
    si (m->stiva_cursor + opus + STIVA_MARGO > m->stiva_magnitudo)
    {
        _vitium(m, "stiva exhausta");
        redde FALSUM;
    }
    si ((i32)officina_xar_numerus(m->tabulata) >= (i32)1048576)
    {
        _vitium(m, "stiva vocationum exhausta (recursio?)");
        redde FALSUM;
    }
    t = officina_xar_addere(m->tabulata);
    si (t == NIHIL)
    {
        _vitium(m, "tabulata exhausta");
        redde FALSUM;
    }
    t->functio = functio;
    t->plana = plana;
    t->modulus_index = modulus_index;
    t->instructio = ZEPHYRUM;
    t->registra = (i64*)(vacuum*)(m->stiva_basis + m->stiva_cursor);
    t->basis_stivae = m->stiva_cursor;
    t->basis_arcarum = basis_arcarum;
    t->destinatio_vocantis = destinatio_vocantis;
    t->nativum = FALSUM;
    m->series_proxima += I;
    t->series = m->series_proxima;
    m->stiva_cursor += opus;
    si (m->stiva_cursor > m->apex_stivae)
    {
        m->apex_stivae = m->stiva_cursor;
    }
    memset(t->registra, ZEPHYRUM,
        (memoriae_index)numerus_registrorum * magnitudo(i64));
    per (i = ZEPHYRUM; i < numerus_parametrorum
        && i < (i32)numerus; i++)
    {
        constans MedullaParametrum* parametrum =
            (constans MedullaParametrum*)officina_xar_obtinere(
                functio->parametra, i);

        t->registra[parametrum->index] = _canonicum(argumenta[i],
            parametrum->typus);
    }
    m->numerus_vocationum  += I;
    m->tabulatum_summum    = t;
    redde VERUM;
}


/* ==================================================
 * Exsecutio
 * ================================================== */

interior i64
_valor_operandi (
                    Machinula* m,
           constans Tabulatum* t,
    constans MedullaOperandum* operandum,
                          s32  typus)
{
    commutatio (operandum->genus)
    {
    casus MEDULLA_OPERANDUM_REGISTRUM:
        redde t->registra[operandum->datum.index];
    casus MEDULLA_OPERANDUM_IMMEDIATUM:
        redde _canonicum((i64)operandum->datum.immediatum, typus);
    casus MEDULLA_OPERANDUM_IMMEDIATUM_F:
        si (typus == MEDULLA_TYPUS_F32)
        {
            redde _verbum_de_f32(
                (f32)operandum->datum.immediatum_f);
        }
        redde _verbum_de_f64(operandum->datum.immediatum_f);
    casus MEDULLA_OPERANDUM_SYMBOLUM:
    {
        /* symbolum ut valor = inscriptio sedis (argumenta
         * vocationum manu scripta: $forma) */
        s32 globale = conexio_symbolum_globale(m->conexio,
            t->modulus_index, operandum->datum.index);

        si (globale < ZEPHYRUM)
        {
            _vitium(m, "operandum: symbolum insanum");
            redde ZEPHYRUM;
        }
        redde (i64)(memoriae_index)conexio_symbolum_obtinere(
            m->conexio, globale)->sedes;
    }
    ordinarius:
        _vitium(m, "operandum insanum");
        redde ZEPHYRUM;
    }
}

/* lectura canonica: suffixus operationis IPSE auctoritas est.
 * Operationes amputantes (addere/multiplicare/et...) registra
 * ut-sunt legere possunt (bits inferiores solum fluunt); operationes
 * latitudini sensibiles (comparationes, divisio, dextrorsum,
 * fluitare, redde) valorem ad latitudinem suffixi reducere DEBENT -
 * aliter semantica instructionis ab historia scriptoris pendet
 * (inventum muri M2c: inaequalis.i32 inter registrum s32-canonicum
 * et i32-canonicum verba plena comparabat - ramus falsus). */
interior i64
_valor_canonicus (
                    Machinula* m,
           constans Tabulatum* t,
    constans MedullaOperandum* operandum,
                          s32  typus)
{
    redde _canonicum(_valor_operandi(m, t, operandum, typus),
        typus);
}

interior b32
_memoriam_probare (
         Machinula* m,
               i64  inscriptio,
    memoriae_index  numerus)
{
    si (inscriptio < (i64)4096)
    {
        _vitium(m, "memoria: monstrator nullus/humilis");
        redde FALSUM;
    }
    si (   regio_custodia(m->regio)
        && (!regio_continet(m->regio,
                (constans vacuum*)(memoriae_index)inscriptio)
            || !regio_continet(m->regio,
                (constans vacuum*)((memoriae_index)inscriptio
                    + numerus - I))))
    {
        _vitium(m, "memoria: extra regionem");
        redde FALSUM;
    }
    redde VERUM;
}


/* ==================================================
 * NATIVUM (M5 T6): vocatio codicis nativi per officina_effugium
 * ================================================== */

/* machinula cuius codex nativus currit (pons eam hinc sumit);
 * _nativum_vocare ponit et restituit */
hic_manens Machinula* _machinula_nativa = NIHIL;

s32
machinula_aedificatum_quaerere (
    OfficinaChorda titulus)
{
    i32 a;

    per (a = ZEPHYRUM; a < (i32)AEDIFICATA_NUMERUS; a++)
    {
        si (officina_chorda_aequalis_literis(titulus, AEDIFICATA[a].titulus))
        {
            redde (s32)a;
        }
    }
    redde -I;
}

b32
machinula_aedificatum_purum (
    s32 aedificatum)
{
    redde aedificatum >= ZEPHYRUM
        && (i32)aedificatum < (i32)AEDIFICATA_NUMERUS
        && AEDIFICATA[aedificatum].purum != NIHIL;
}

b32
machinula_aedificatum_interpretis (
    s32 aedificatum)
{
    redde aedificatum >= ZEPHYRUM
        && (i32)aedificatum < (i32)AEDIFICATA_NUMERUS
        && (   AEDIFICATA[aedificatum].pons == _aed_setjmp
            || AEDIFICATA[aedificatum].pons == _aed_longjmp);
}

vacuum*
machinula_aedificatum_inscriptio (
    s32 aedificatum)
{
    AedificatumPurum  purum;
              vacuum* inscriptio = NIHIL;

    si (!machinula_aedificatum_purum(aedificatum))
    {
        redde NIHIL;
    }
    /* C89 -pedantic conversionem functionis in obiectum vetat */
    purum = AEDIFICATA[aedificatum].purum;
    memcpy(&inscriptio, &purum, magnitudo(inscriptio));
    redde inscriptio;
}

vacuum
machinula_nativum_machinulam_ponere (
    Machinula* machinula)
{
    _machinula_nativa = machinula;
}

/* pons: codex nativus aedificatum cum statu vocat. Argumenta ut
 * verba canonica LXIV (ut machinula ea praebet). Aedificatum quod
 * halitum ponit (exit, free insanum, recusatio sessionis) ad
 * machinulam per effugium redit - pc/fp vocantis nativi tabulata
 * restituunt. */
s64
machinula_pons_nativus (
               s64  aedificatum,
      constans i64* argumenta,
               s64  numerus,
    memoriae_index  pc,
    memoriae_index  fp)
{
    Machinula* m        = _machinula_nativa;
          i64  fructus  = ZEPHYRUM;

    si (   m           == NIHIL || aedificatum < ZEPHYRUM
        || aedificatum >= (s64)AEDIFICATA_NUMERUS)
    {
        officina_effugium_salire(
            (s64)((i64)DORSUM_SALTUS_PONS << XXXII), pc, fp);
        redde ZEPHYRUM;
    }
    si (!_aedificatum_vocare(m, aedificatum, argumenta, (s32)numerus,
            &fructus))
    {
        officina_effugium_salire(
            (s64)((i64)DORSUM_SALTUS_PONS << XXXII), pc, fp);
    }
    redde (s64)fructus;
}

/* tabulata nativa quae halitus reconstruit (recursio profundior:
 * extima truncantur) */
#define CATENA_NATIVA_MAXIMA 256

/* tabulata functionum nativarum ad pc/fp halitus restituit: a
 * functione halitus per catenam x29 ([fp] = fp vocantis, [fp + 8] =
 * inscriptio reditus) usque ad vocantem extra codicem dorsi
 * (trampolinum). Vocans nativa in positione POST vocationem stat, ut
 * vocans interpretata (inscriptio reditus - IV = verbum 'blr' intra
 * codicem instructionis vocare). FALSUM (nihil impulsum) si pc extra
 * codicem dorsi; functio_index_out = functio halitus. */
interior b32
_nativum_tabulata_restituere (
         Machinula* m,
    memoriae_index  pc,
    memoriae_index  fp,
    memoriae_index  lr,
               s32* functio_index_out)
{
    s32 catena_functio[CATENA_NATIVA_MAXIMA];
    i32 catena_instructio[CATENA_NATIVA_MAXIMA];
    s32 numerus_catenae  = ZEPHYRUM;
    s32 functio_index    = -I;
    i32 instructio       = ZEPHYRUM;

    si (   m->dorsum == NIHIL
        || !officina_dorsum_positio(m->dorsum, pc, &functio_index,
               &instructio))
    {
        redde FALSUM;
    }
    catena_functio[ZEPHYRUM]     = functio_index;
    catena_instructio[ZEPHYRUM]  = instructio;
    numerus_catenae              = I;
    /* vitium ante tabulatum positum (stp prologi: stiva exhausta):
     * vocans in x30 stat, x29 adhuc tabulatum VOCANTIS monstrat */
    si (lr != ZEPHYRUM && officina_dorsum_ante_tabulatum(m->dorsum, pc))
    {
        s32 f_vocans = -I;
        i32 i_vocans = ZEPHYRUM;

        si (officina_dorsum_positio(m->dorsum, lr - IV, &f_vocans,
                &i_vocans))
        {
            catena_functio[numerus_catenae]     = f_vocans;
            catena_instructio[numerus_catenae]  = i_vocans + I;
            numerus_catenae++;
        }
    }
    dum (fp != ZEPHYRUM && numerus_catenae < CATENA_NATIVA_MAXIMA)
    {
        constans memoriae_index* tabula = (constans memoriae_index*)fp;
                            s32  f_vocans = -I;
                            i32  i_vocans = ZEPHYRUM;

        si (!officina_dorsum_positio(m->dorsum, tabula[I] - IV,
                &f_vocans, &i_vocans))
        {
            frange;
        }
        catena_functio[numerus_catenae]     = f_vocans;
        catena_instructio[numerus_catenae]  = i_vocans + I;
        numerus_catenae++;
        fp = tabula[ZEPHYRUM];
    }
    /* tabulata impelluntur ab extima ad intimam */
    dum (numerus_catenae > ZEPHYRUM)
    {
        constans ConexioFunctioNexa* membrum;

        numerus_catenae--;
        membrum = conexio_functionem_obtinere(m->conexio,
            (s64)catena_functio[numerus_catenae]);
        si (   membrum == NIHIL
            || !_tabulatum_impellere(m, membrum->functio,
                   &m->planae[catena_functio[numerus_catenae]],
                   membrum->modulus_index, -I, NIHIL, ZEPHYRUM))
        {
            frange;
        }
        m->tabulatum_summum->instructio =
            catena_instructio[numerus_catenae];
        m->tabulatum_summum->nativum = VERUM;
    }
    si (functio_index_out != NIHIL)
    {
        *functio_index_out = functio_index;
    }
    redde VERUM;
}

/* saltus ex codice nativo in halitum machinulae vertit. Codex dorsi
 * ((genus << 32) | index) cum pc in codice dorsi: halitus IDEM ac
 * interpretatus - genus, nuntius, et tabulata functionum nativarum
 * ad positiones halitus impulsa (inspectio et relatio paritatem
 * vident). Aliter: VITIUM cum codice crudo. */
interior vacuum
_nativum_saltum_tractare (
                   Machinula* m,
    constans EffugiumFructus* fructus)
{
    s32 genus          = (s32)(((i64)fructus->codex >> XXXII)
        & (i64)0xFFFFFFFF);
    s32 index = (s32)((i64)fructus->codex & (i64)0xFFFFFFFF);
    s32 functio_index = -I;
    constans ConexioFunctioNexa* nexa = NIHIL;

    si (genus == DORSUM_SALTUS_INDIRECTA)
    {
        /* vocatio per descriptorem non nativum (limes C9): halitus
         * nominatus cum positione vocantis */
        (vacuum)_nativum_tabulata_restituere(m, fructus->pc,
            fructus->fp, ZEPHYRUM, NIHIL);
        _vitium(m, "vocatio indirecta non nativa");
        redde;
    }
    si (genus == DORSUM_SALTUS_PONS)
    {
        /* aedificatum per pontem halitum iam posuit (exit: BENE;
         * vitium; recusatio): tabulata solum restituuntur - functio
         * vocans in instructione vocare stat, ut interpretata */
        (vacuum)_nativum_tabulata_restituere(m, fructus->pc,
            fructus->fp, ZEPHYRUM, NIHIL);
        si (m->currens)
        {
            _vitium(m, "nativum: pons sine machinula");
        }
        redde;
    }
    si (   (   genus != DORSUM_SALTUS_SISTERE
            && genus != DORSUM_SALTUS_DIVISIO_ZEPHYRUM
            && genus != DORSUM_SALTUS_DIVISIO_SUPERFLUXUS)
        || !_nativum_tabulata_restituere(m, fructus->pc, fructus->fp,
               ZEPHYRUM, &functio_index))
    {
        _halitum_ponere(m, MACHINULA_VITIUM, fructus->codex,
            "nativum: saltus ex codice nativo");
        redde;
    }
    nexa = conexio_functionem_obtinere(m->conexio,
        (s64)functio_index);
    si (genus == DORSUM_SALTUS_SISTERE)
    {
        constans OfficinaChorda* causa = (nexa != NIHIL)
            ? medulla_causam_obtinere(_modulum(m, nexa->modulus_index),
                  index)
            : NIHIL;

        _halitum_ponere(m, MACHINULA_SISTERE, I, NIHIL);
        si (causa != NIHIL)
        {
            m->halitus_nuntius = *causa;
        }
        redde;
    }
    _vitium(m, (genus == DORSUM_SALTUS_DIVISIO_ZEPHYRUM)
        ? "divisio per zephyrum" : "divisio: superfluxus");
}

/* argumenta in registra AAPCS64 ordinat (integra in x, fluitantia in
 * d - classes separatae), vocat, fructum per typum vocationis
 * reddit. typi = limina loci vocationis (NIHIL licet solum sine
 * argumentis). FALSUM = halitus positus.
 * Aggregata (B5, eadem lex ac _limen_collocare dorsi): <= XVI
 * octetorum verba I aut II in x continuis, aut totum in stiva
 * (ordinatio VIII; x reliqua vacant); maius inscriptione. %reditus
 * <= XVI octetorum non transit - x0:x1 post reditum in locum
 * vocantis conduntur; maior in x8. */
interior b32
_nativum_vocare (
                         Machinula* m,
                               s64  introitus,
    constans MedullaTypusLiminis* typi,
                      constans i64* argumenta,
                               s32  numerus,
                               b32  variadica,
                               s32  typus_reditus,
                               i64* fructus_out)
{
    EffugiumArgumenta ordinata;
      EffugiumFructus fructus;
                  i64 stiva[ARGUMENTA_MAXIMA];
       memoriae_index octeti_stivae       = ZEPHYRUM;
                  i64 reditus_inscriptio  = ZEPHYRUM;
       memoriae_index reditus_octeti      = ZEPHYRUM;
                  s32 reditus_membra      = ZEPHYRUM;
       memoriae_index reditus_mag_membri  = ZEPHYRUM;
                  s32 k;

    memset(&ordinata, ZEPHYRUM, magnitudo(ordinata));
    memset(stiva, ZEPHYRUM, magnitudo(stiva));
    *fructus_out = ZEPHYRUM;
    si (variadica)
    {
        _vitium(m, "nativum: vocatio variadica (Opus VIII)");
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        s32 typus = (typi != NIHIL) ? typi[k].typus
            : MEDULLA_TYPUS_NIHIL;

        si (typus < ZEPHYRUM)
        {
            /* sine typo classis ignota: f64 in x iret */
            _vitium(m, "nativum: argumentum sine typo");
            redde FALSUM;
        }
        si (typus == MEDULLA_TYPUS_AGGREGATUM || typi[k].est_reditus)
        {
            memoriae_index mag = (memoriae_index)
                typi[k].magnitudo_octetorum;
            memoriae_index verba = (mag + VII) / VIII;

            si (mag == ZEPHYRUM)
            {
                _vitium(m, "nativum: aggregatum sine magnitudine");
                redde FALSUM;
            }
            si (typi[k].hfa_typus >= ZEPHYRUM)
            {
                /* HFA (lex _limen_collocare dorsi): membra in d
                 * continuis; aliter totum in stivam ordinatione
                 * membri, octetis exactis, et d reliqua vacant;
                 * %reditus HFA in d0 - d3 redit */
                memoriae_index mag_membri =
                    (typi[k].hfa_typus == MEDULLA_TYPUS_F32)
                    ? IV : VIII;
                           s32 membra = (s32)(mag / mag_membri);
                           s32 v;

                si (typi[k].est_reditus)
                {
                    reditus_inscriptio  = argumenta[k];
                    reditus_octeti      = mag;
                    reditus_membra      = membra;
                    reditus_mag_membri  = mag_membri;
                    perge;
                }
                si (!_memoriam_probare(m, argumenta[k], mag))
                {
                    redde FALSUM;
                }
                si (ordinata.numerus_d + membra <= VIII)
                {
                    per (v = ZEPHYRUM; v < membra; v++)
                    {
                        unio { i64 v; f64 f; } u;

                        u.v = ZEPHYRUM;
                        memcpy(&u.v, (constans i8*)(memoriae_index)
                            argumenta[k] + (memoriae_index)v
                            * mag_membri, mag_membri);
                        ordinata.d[ordinata.numerus_d] = u.f;
                        ordinata.numerus_d++;
                    }
                    perge;
                }
                ordinata.numerus_d = VIII;
                octeti_stivae = (octeti_stivae + mag_membri - I)
                    & ~(mag_membri - I);
                si (octeti_stivae + mag > magnitudo(stiva))
                {
                    _vitium(m, "nativum: argumenta nimia");
                    redde FALSUM;
                }
                memcpy((i8*)stiva + octeti_stivae,
                    (constans vacuum*)(memoriae_index)argumenta[k],
                    mag);
                octeti_stivae += mag;
                perge;
            }
            si (typi[k].est_reditus)
            {
                si (mag > XVI)
                {
                    ordinata.x8 = argumenta[k];
                }
                alioquin
                {
                    reditus_inscriptio  = argumenta[k];
                    reditus_octeti      = mag;
                }
                perge;
            }
            si (mag <= XVI)
            {
                si (!_memoriam_probare(m, argumenta[k], mag))
                {
                    redde FALSUM;
                }
                si ((memoriae_index)ordinata.numerus_x + verba <= VIII)
                {
                    memcpy(&ordinata.x[ordinata.numerus_x],
                        (constans vacuum*)(memoriae_index)argumenta[k],
                        mag);
                    ordinata.numerus_x += (s32)verba;
                    perge;
                }
                ordinata.numerus_x = VIII;
                octeti_stivae = (octeti_stivae + VII)
                    & ~(memoriae_index)VII;
                si (octeti_stivae + verba * VIII > magnitudo(stiva))
                {
                    _vitium(m, "nativum: argumenta nimia");
                    redde FALSUM;
                }
                memcpy((i8*)stiva + octeti_stivae,
                    (constans vacuum*)(memoriae_index)argumenta[k],
                    mag);
                octeti_stivae += verba * VIII;
                perge;
            }
            /* aggregatum maius: inscriptio copiae, ut i64 (infra) */
        }
        si (typus == MEDULLA_TYPUS_F64 || typus == MEDULLA_TYPUS_F32)
        {
            unio { i64 v; f64 f; } u;

            si (ordinata.numerus_d >= VIII)
            {
                /* ultra octavum: in stivam magnitudine NATURALI (f32
                 * octeti IV), ut integra - lex _limen_collocare */
                memoriae_index mag = (typus == MEDULLA_TYPUS_F32)
                    ? IV : VIII;

                octeti_stivae = (octeti_stivae + mag - I) & ~(mag - I);
                si (octeti_stivae + mag > magnitudo(stiva))
                {
                    _vitium(m, "nativum: argumenta nimia");
                    redde FALSUM;
                }
                memcpy((i8*)stiva + octeti_stivae, &argumenta[k], mag);
                octeti_stivae += mag;
                perge;
            }
            /* figura cruda: f32 in dimidio inferiore d */
            u.v = (typus == MEDULLA_TYPUS_F32)
                ? (argumenta[k] & (i64)0xFFFFFFFF) : argumenta[k];
            ordinata.d[ordinata.numerus_d] = u.f;
            ordinata.numerus_d++;
        }
        alioquin
        {
            si (ordinata.numerus_x >= VIII)
            {
                /* ultra octavum: in stivam, magnitudine et
                 * ordinatione NATURALI (Apple AAPCS64) - verba
                 * trampolino data octetim implentur */
                memoriae_index mag = (memoriae_index)
                    (_latitudo_typi(typus) / 8);

                octeti_stivae = (octeti_stivae + mag - I) & ~(mag - I);
                si (octeti_stivae + mag > magnitudo(stiva))
                {
                    _vitium(m, "nativum: argumenta nimia");
                    redde FALSUM;
                }
                memcpy((i8*)stiva + octeti_stivae, &argumenta[k], mag);
                octeti_stivae += mag;
                perge;
            }
            ordinata.x[ordinata.numerus_x] = argumenta[k];
            ordinata.numerus_x++;
        }
    }
    si (octeti_stivae > ZEPHYRUM)
    {
        ordinata.stiva           = stiva;
        ordinata.numerus_stivae  = (s32)((octeti_stivae + VII) / VIII);
    }
    {
        Machinula* prior = _machinula_nativa;

        _machinula_nativa = m;
        fructus = officina_effugium_vocare(
            (vacuum*)(memoriae_index)introitus, &ordinata);
        _machinula_nativa = prior;
    }
    si (fructus.genus == EFFUGIUM_SALTUS)
    {
        _nativum_saltum_tractare(m, &fructus);
        redde FALSUM;
    }
    si (fructus.genus != EFFUGIUM_REDDITUM)
    {
        character nuntius[CXXVIII];

        si (fructus.signum_systematis == ZEPHYRUM)
        {
            _vitium(m, "nativum: effugium non paratum");
            redde FALSUM;
        }
        /* vitium in codice dorsi: tabulata restituuntur (positio
         * ut in halitu interpretato; nuntius machinulae severioris
         * differt - memoria nativa non probatur) */
        (vacuum)_nativum_tabulata_restituere(m, fructus.pc, fructus.fp,
            fructus.lr, NIHIL);
        si (fructus.stiva_exhausta)
        {
            /* recursio sine fine (aut tabulata nimis magna): stiva
             * hospitis exhausta, in stiva alterna capta - nominata,
             * ut "stiva vocationum exhausta" interpretata */
            _vitium(m, "stiva nativa exhausta");
            redde FALSUM;
        }
        sprintf(nuntius, "nativum: signum %d ad pc 0x%lx",
            (int)fructus.signum_systematis,
            (insignatus longus)fructus.pc);
        _vitium(m, nuntius);
        redde FALSUM;
    }
    si (reditus_octeti > ZEPHYRUM)
    {
        /* x0:x1 in locum vocantis, octetos exacte */
        si (!_memoriam_probare(m, reditus_inscriptio, reditus_octeti))
        {
            redde FALSUM;
        }
        si (reditus_membra > ZEPHYRUM)
        {
            /* HFA: d0 - d3 membratim (f32 in dimidio inferiore) */
            s32 v;

            per (v = ZEPHYRUM; v < reditus_membra; v++)
            {
                memcpy((i8*)(memoriae_index)reditus_inscriptio
                    + (memoriae_index)v * reditus_mag_membri,
                    &fructus.d[v], reditus_mag_membri);
            }
        }
        alioquin
        {
            memcpy((vacuum*)(memoriae_index)reditus_inscriptio,
                fructus.x, reditus_octeti);
        }
    }
    si (typus_reditus == MEDULLA_TYPUS_F64)
    {
        unio { i64 v; f64 f; } u;

        u.f           = fructus.d[ZEPHYRUM];
        *fructus_out  = u.v;
    }
    alioquin si (typus_reditus == MEDULLA_TYPUS_F32)
    {
        unio { i64 v; f64 f; } u;

        u.f           = fructus.d[ZEPHYRUM];
        *fructus_out  = u.v & (i64)0xFFFFFFFF;
    }
    alioquin si (typus_reditus >= ZEPHYRUM)
    {
        *fructus_out = _canonicum(fructus.x[ZEPHYRUM], typus_reditus);
    }
    redde VERUM;
}

b32
machinula_nativum_ponere (
    Machinula* m,
       OfficinaChorda  titulus_functionis,
       vacuum* introitus)
{
                         s32  index;
    constans ConexioSymbolum* symbolum;
           ConexioDescriptor* descriptor;

    si (m == NIHIL || introitus == NIHIL)
    {
        redde FALSUM;
    }
    index = conexio_symbolum_quaerere(m->conexio, titulus_functionis);
    si (index < ZEPHYRUM)
    {
        redde FALSUM;
    }
    symbolum = conexio_symbolum_obtinere(m->conexio, index);
    si (symbolum->genus != CONEXIO_SYMBOLUM_FUNCTIO)
    {
        redde FALSUM;
    }
    /* signum in situ (ut aedificata): inscriptio descriptoris, iam
     * in relocationibus sarcita, immota manet */
    descriptor          = (ConexioDescriptor*)symbolum->sedes;
    descriptor->signum  = CONEXIO_SIGNUM_NATIVUM;
    descriptor->index   = (s64)(memoriae_index)introitus;
    redde VERUM;
}

b32
machinula_nativum_compilare (
    Machinula* m,
       OfficinaChorda  titulus_functionis,
       OfficinaChorda* causa_out)
{
                           s32  index;
      constans ConexioSymbolum* symbolum;
    constans ConexioDescriptor* descriptor;
                           s32  functio_index;
                        vacuum* introitus;

    si (causa_out != NIHIL)
    {
        causa_out->datum    = NIHIL;
        causa_out->mensura  = ZEPHYRUM;
    }
    si (m == NIHIL)
    {
        redde FALSUM;
    }
    index = conexio_symbolum_quaerere(m->conexio, titulus_functionis);
    si (index < ZEPHYRUM)
    {
        si (causa_out != NIHIL)
        {
            *causa_out = officina_chorda_ex_literis("functio ignota",
                m->piscina);
        }
        redde FALSUM;
    }
    symbolum = conexio_symbolum_obtinere(m->conexio, index);
    si (symbolum->genus != CONEXIO_SYMBOLUM_FUNCTIO)
    {
        si (causa_out != NIHIL)
        {
            *causa_out = officina_chorda_ex_literis("symbolum non functio",
                m->piscina);
        }
        redde FALSUM;
    }
    descriptor = symbolum->sedes;
    si (descriptor->signum == CONEXIO_SIGNUM_NATIVUM)
    {
        redde VERUM;   /* iam nativa */
    }
    si (!officina_effugium_parare(m->piscina, causa_out))
    {
        redde FALSUM;
    }
    si (m->dorsum == NIHIL)
    {
        m->dorsum = officina_dorsum_creare(m->piscina, m->conexio,
            officina_effugium_area());
        si (m->dorsum == NIHIL)
        {
            si (causa_out != NIHIL)
            {
                *causa_out = officina_chorda_ex_literis(
                    "dorsum creari nequit", m->piscina);
            }
            redde FALSUM;
        }
    }
    functio_index = (s32)descriptor->index;
    si (!officina_dorsum_compilare(m->dorsum, functio_index,
            causa_out))
    {
        redde FALSUM;
    }
    introitus = officina_dorsum_introitus(m->dorsum, functio_index);
    si (introitus == NIHIL)
    {
        redde FALSUM;
    }
    /* clausura: omnis functio quam dorsum compilavit (haec et vocatae
     * eius) nativa fit - vocantes interpretati quoque eam adhibent */
    {
        i32 numerus_symbolorum = conexio_numerus_symbolorum(m->conexio);
        i32 g;

        per (g = ZEPHYRUM; g < numerus_symbolorum; g++)
        {
            constans ConexioSymbolum* membrum =
                conexio_symbolum_obtinere(m->conexio, (s32)g);
            ConexioDescriptor* d = (ConexioDescriptor*)membrum->sedes;
                       vacuum* locus;

            si (   membrum->genus != CONEXIO_SYMBOLUM_FUNCTIO
                || d              == NIHIL
                || d->signum      != CONEXIO_SIGNUM_INTERPRETATUM)
            {
                perge;
            }
            locus = officina_dorsum_introitus(m->dorsum, (s32)d->index);
            si (locus != NIHIL)
            {
                d->signum  = CONEXIO_SIGNUM_NATIVUM;
                d->index   = (s64)(memoriae_index)locus;
            }
        }
    }
    redde VERUM;
}

b32
machinula_aperire (
    Machinula* m,
       OfficinaChorda  titulus_functionis)
{
    /* status purgatus - aperire iterabile */
    officina_xar_truncare(m->tabulata, ZEPHYRUM);
    m->tabulatum_summum         = NIHIL;
    m->stiva_cursor             = ZEPHYRUM;
    m->currens                  = VERUM;
    m->halitus_genus            = MACHINULA_BENE;
    m->halitus_codex            = ZEPHYRUM;
    m->halitus_nuntius.datum    = NIHIL;
    m->halitus_nuntius.mensura  = ZEPHYRUM;

    /* initium */
    {
        s32 index = conexio_symbolum_quaerere(m->conexio,
            titulus_functionis);
           constans ConexioSymbolum* symbolum;
         constans ConexioDescriptor* descriptor;
        constans ConexioFunctioNexa* nexa;

        si (index < ZEPHYRUM)
        {
            _vitium(m, "initium: functio non inventa");
        }
        alioquin
        {
            symbolum = conexio_symbolum_obtinere(m->conexio, index);
            si (symbolum->genus != CONEXIO_SYMBOLUM_FUNCTIO)
            {
                _vitium(m, "initium: non functio");
            }
            alioquin
            {
                descriptor = symbolum->sedes;
                si (descriptor->signum == CONEXIO_SIGNUM_NATIVUM)
                {
                    /* principalis nativa: statim perficitur
                     * (parametra zephyro, ut interpretata); typus
                     * reditus ex definitore symboli - index
                     * descriptoris iam introitus est */
                    constans MedullaModulus* modulus = _modulum(m,
                        symbolum->modulus_index);
                    constans MedullaFunctio* functio  = NIHIL;
                                        i64  fructus   =
                                            ZEPHYRUM;

                    si (   modulus                 != NIHIL
                        && symbolum->index_localis >= ZEPHYRUM
                        && symbolum->index_localis
                            < (s32)officina_xar_numerus(modulus->functiones))
                    {
                        functio = *(MedullaFunctio**)officina_xar_obtinere(
                            modulus->functiones,
                            (i32)symbolum->index_localis);
                    }
                    si (functio == NIHIL)
                    {
                        _vitium(m, "initium: nativa sine definitore");
                    }
                    alioquin si (_nativum_vocare(m, descriptor->index,
                                 NIHIL, NIHIL, ZEPHYRUM, FALSUM,
                                 functio->typus_reditus, &fructus))
                    {
                        _halitum_ponere(m, MACHINULA_BENE,
                            (s64)fructus, NIHIL);
                    }
                    redde FALSUM;   /* iam finita - non gradibilis */
                }
                nexa = conexio_functionem_obtinere(m->conexio,
                    descriptor->index);
                (vacuum)_tabulatum_impellere(m, nexa->functio,
                    &m->planae[descriptor->index],
                    nexa->modulus_index, -I, NIHIL, ZEPHYRUM);
            }
        }
    }

    redde m->currens;
}

/* instructio UNA - corpus ansae dispensationis extractum (M3 chunk
 * 4; indentatio corporis ex ansa originali servata). VERUM =
 * pergendum. Pausa (punctum tactum) currens exstinguit positione
 * INTACTA - resumptio per pergere. */
b32
machinula_gradus (Machinula* m)
{
    i64 argumenta[ARGUMENTA_MAXIMA];

    si (m == NIHIL)
    {
        redde FALSUM;
    }
    /* resumptio ex pausa IN GRADU (inventum vectis M3): gressus a
     * statu pausato = exsecutio instructionis sub puncto
     * (restitue-grade-repone), tum status currens. pergere = ansa
     * super gradus - sedes resumptionis UNA. */
    si (   m->halitus_genus == MACHINULA_PAUSA && !m->currens
        && officina_xar_numerus(m->tabulata) > ZEPHYRUM)
    {
               Tabulatum* t              = m->tabulatum_summum;
                     s32  functio_index  = (s32)(t->plana - m->planae);
                     i32  sedes          = t->instructio;
        MachinulaPunctum* punctum = _punctum_invenire(m,
            functio_index, sedes);

        m->currens        = VERUM;
        m->halitus_genus  = MACHINULA_BENE;
        m->halitus_codex  = ZEPHYRUM;
        si (punctum != NIHIL)
        {
            b32 pergendum;

            m->planae[functio_index].instructiones[sedes].op =
                punctum->op_originalis;
            pergendum = machinula_gradus(m);
            m->planae[functio_index].instructiones[sedes].op =
                (s32)MACHINULA_OP_PAUSA;
            redde pergendum;
        }
    }
    si (!m->currens)
    {
        redde FALSUM;
    }
    {
                         Tabulatum* t      =
                             m->tabulatum_summum;
             constans FunctioPlana* plana  = t->plana;
        constans MedullaInstructio* instructio;
                               s32  op;

        si (t->instructio >= plana->numerus)
        {
            _vitium(m, "fluxus extra bloccum");
            redde FALSUM;
        }
        instructio  = &plana->instructiones[t->instructio];
        op          = instructio->op;

        /* anulus + numeratores (semper) */
        {
            AnulusFigura* figura =
                &m->anulus[m->anulus_cursor & (i64)ANULUS_LARVA];

            figura->functio        = t->functio;
            figura->plana          = plana;
            figura->modulus_index  = t->modulus_index;
            figura->instructio     = t->instructio;
            m->anulus_cursor       += I;
        }
        m->numeri_op[op]        += I;
        m->summa_instructionum  += I;

        commutatio (op)
        {
        casus MEDULLA_OP_MOVERE:
            t->registra[instructio->destinatio] = _canonicum(
                _valor_operandi(m, t, &instructio->a,
                    instructio->typus), instructio->typus);
            t->instructio += I;
            frange;

        casus MEDULLA_OP_ADDERE:
        casus MEDULLA_OP_SUBTRAHERE:
        casus MEDULLA_OP_MULTIPLICARE:
        casus MEDULLA_OP_DIVIDERE:
        casus MEDULLA_OP_RESIDUUM:
        {
            s32 typus = instructio->typus;
            i64 a = _valor_canonicus(m, t, &instructio->a, typus);
            i64 b = _valor_canonicus(m, t, &instructio->b, typus);
            i64 fructus = ZEPHYRUM;

            si (typus == MEDULLA_TYPUS_F64)
            {
                f64 fa = _f64_de_verbo(a);
                f64 fb = _f64_de_verbo(b);
                f64 fr = 0.0;

                commutatio (op)
                {
                casus MEDULLA_OP_ADDERE:       fr = fa + fb; frange;
                casus MEDULLA_OP_SUBTRAHERE:   fr = fa - fb; frange;
                casus MEDULLA_OP_MULTIPLICARE: fr = fa * fb; frange;
                ordinarius:                    fr = fa / fb; frange;
                }
                fructus = _verbum_de_f64(fr);
            }
            alioquin si (typus == MEDULLA_TYPUS_F32)
            {
                f32 fa = _f32_de_verbo(a);
                f32 fb = _f32_de_verbo(b);
                f32 fr = 0.0f;

                commutatio (op)
                {
                casus MEDULLA_OP_ADDERE:       fr = fa + fb; frange;
                casus MEDULLA_OP_SUBTRAHERE:   fr = fa - fb; frange;
                casus MEDULLA_OP_MULTIPLICARE: fr = fa * fb; frange;
                ordinarius:                    fr = fa / fb; frange;
                }
                fructus = _verbum_de_f32(fr);
            }
            alioquin si (   op == MEDULLA_OP_DIVIDERE
                         || op == MEDULLA_OP_RESIDUUM)
            {
                si (b == ZEPHYRUM)
                {
                    _vitium(m, "divisio per zephyrum");
                    frange;
                }
                si (_typus_signatus(typus))
                {
                    s64 sa = (s64)a;
                    s64 sb = (s64)b;

                    /* minimum / -1 (et residuum): C mores indefinitos
                     * dicit - halitus. Minimum TYPI: verba canonica
                     * signo extensa sunt, ergo s32 minimum suum habet
                     * (olim LXIV solum probabatur; s32 tacite
                     * involvebat - 2026-11-13). s8/s16: C ante
                     * divisionem in int promovet, nullus superfluxus */
                    si (   sb == (s64)-I
                        && (   sa == (s64)((i64)I << 63)
                            || (   typus == MEDULLA_TYPUS_S32
                                && sa == -(s64)0x80000000L)))
                    {
                        _vitium(m, "divisio: superfluxus");
                        frange;
                    }
                    fructus = (op == MEDULLA_OP_DIVIDERE)
                        ? (i64)(sa / sb) : (i64)(sa % sb);
                }
                alioquin
                {
                    fructus = (op == MEDULLA_OP_DIVIDERE)
                        ? a / b : a % b;
                }
                fructus = _canonicum(fructus, typus);
            }
            alioquin
            {
                commutatio (op)
                {
                casus MEDULLA_OP_ADDERE:       fructus = a + b; frange;
                casus MEDULLA_OP_SUBTRAHERE:   fructus = a - b; frange;
                ordinarius:                    fructus = a * b; frange;
                }
                fructus = _canonicum(fructus, typus);
            }
            si (m->currens)
            {
                t->registra[instructio->destinatio]  = fructus;
                t->instructio                        += I;
            }
            frange;
        }

        casus MEDULLA_OP_NEGARE:
        {
            s32 typus  = instructio->typus;
            i64 a      = _valor_operandi(m, t, &instructio->a, typus);

            si (typus == MEDULLA_TYPUS_F64)
            {
                t->registra[instructio->destinatio] =
                    _verbum_de_f64(-_f64_de_verbo(a));
            }
            alioquin si (typus == MEDULLA_TYPUS_F32)
            {
                t->registra[instructio->destinatio] =
                    _verbum_de_f32(-_f32_de_verbo(a));
            }
            alioquin
            {
                t->registra[instructio->destinatio] = _canonicum(
                    (i64)ZEPHYRUM - a, typus);
            }
            t->instructio += I;
            frange;
        }

        casus MEDULLA_OP_ET:
        casus MEDULLA_OP_VEL:
        casus MEDULLA_OP_AUT:
        {
            s32 typus  = instructio->typus;
            i64 a      = _valor_operandi(m, t, &instructio->a, typus);
            i64 b      = _valor_operandi(m, t, &instructio->b, typus);
            i64 fructus;

            si (op == MEDULLA_OP_ET)
            {
                fructus = a & b;
            }
            alioquin si (op == MEDULLA_OP_VEL)
            {
                fructus = a | b;
            }
            alioquin
            {
                fructus = a ^ b;
            }
            t->registra[instructio->destinatio] = _canonicum(
                fructus, typus);
            t->instructio += I;
            frange;
        }

        casus MEDULLA_OP_COMPLEMENTUM:
        {
            s32 typus  = instructio->typus;
            i64 a      = _valor_operandi(m, t, &instructio->a, typus);

            t->registra[instructio->destinatio] = _canonicum(~a,
                typus);
            t->instructio += I;
            frange;
        }

        casus MEDULLA_OP_SINISTRORSUM:
        casus MEDULLA_OP_DEXTRORSUM:
        {
            s32 typus  = instructio->typus;
            i64 a      = _valor_canonicus(m, t, &instructio->a, typus);
            i64 b = _valor_operandi(m, t, &instructio->b,
                MEDULLA_TYPUS_S32);
            i64 n = b & (i64)(_latitudo_typi(typus) - I);
            i64 fructus;

            si (op == MEDULLA_OP_SINISTRORSUM)
            {
                fructus = a << n;
            }
            alioquin si (_typus_signatus(typus))
            {
                fructus = (i64)((s64)a >> n);   /* arithmeticum */
            }
            alioquin
            {
                fructus = a >> n;               /* logicum */
            }
            t->registra[instructio->destinatio] = _canonicum(
                fructus, typus);
            t->instructio += I;
            frange;
        }

        casus MEDULLA_OP_AEQUALIS:
        casus MEDULLA_OP_INAEQUALIS:
        casus MEDULLA_OP_MINOR:
        casus MEDULLA_OP_MINOR_AEQUALIS:
        casus MEDULLA_OP_MAIOR:
        casus MEDULLA_OP_MAIOR_AEQUALIS:
        {
            s32 typus = instructio->typus;
            i64 a = _valor_canonicus(m, t, &instructio->a, typus);
            i64 b = _valor_canonicus(m, t, &instructio->b, typus);
            b32 verum_est = FALSUM;

            si (   typus == MEDULLA_TYPUS_F64
                || typus == MEDULLA_TYPUS_F32)
            {
                f64 fa = (typus == MEDULLA_TYPUS_F32)
                    ? (f64)_f32_de_verbo(a) : _f64_de_verbo(a);
                f64 fb = (typus == MEDULLA_TYPUS_F32)
                    ? (f64)_f32_de_verbo(b) : _f64_de_verbo(b);

                commutatio (op)
                {
                casus MEDULLA_OP_AEQUALIS:
                    verum_est = (b32)(fa == fb); frange;
                casus MEDULLA_OP_INAEQUALIS:
                    verum_est = (b32)(fa != fb); frange;
                casus MEDULLA_OP_MINOR:
                    verum_est = (b32)(fa < fb); frange;
                casus MEDULLA_OP_MINOR_AEQUALIS:
                    verum_est = (b32)(fa <= fb); frange;
                casus MEDULLA_OP_MAIOR:
                    verum_est = (b32)(fa > fb); frange;
                ordinarius:
                    verum_est = (b32)(fa >= fb); frange;
                }
            }
            alioquin si (_typus_signatus(typus))
            {
                s64 sa = (s64)a;
                s64 sb = (s64)b;

                commutatio (op)
                {
                casus MEDULLA_OP_AEQUALIS:
                    verum_est = (b32)(sa == sb); frange;
                casus MEDULLA_OP_INAEQUALIS:
                    verum_est = (b32)(sa != sb); frange;
                casus MEDULLA_OP_MINOR:
                    verum_est = (b32)(sa < sb); frange;
                casus MEDULLA_OP_MINOR_AEQUALIS:
                    verum_est = (b32)(sa <= sb); frange;
                casus MEDULLA_OP_MAIOR:
                    verum_est = (b32)(sa > sb); frange;
                ordinarius:
                    verum_est = (b32)(sa >= sb); frange;
                }
            }
            alioquin
            {
                commutatio (op)
                {
                casus MEDULLA_OP_AEQUALIS:
                    verum_est = (b32)(a == b); frange;
                casus MEDULLA_OP_INAEQUALIS:
                    verum_est = (b32)(a != b); frange;
                casus MEDULLA_OP_MINOR:
                    verum_est = (b32)(a < b); frange;
                casus MEDULLA_OP_MINOR_AEQUALIS:
                    verum_est = (b32)(a <= b); frange;
                casus MEDULLA_OP_MAIOR:
                    verum_est = (b32)(a > b); frange;
                ordinarius:
                    verum_est = (b32)(a >= b); frange;
                }
            }
            t->registra[instructio->destinatio] =
                verum_est ? (i64)I : (i64)ZEPHYRUM;
            t->instructio += I;
            frange;
        }

        casus MEDULLA_OP_EXTENDERE:
            t->registra[instructio->destinatio] = _canonicum(
                _valor_operandi(m, t, &instructio->a,
                    instructio->typus), instructio->typus);
            t->instructio += I;
            frange;

        casus MEDULLA_OP_AMPUTARE:
            t->registra[instructio->destinatio] = _canonicum(
                _valor_operandi(m, t, &instructio->a,
                    instructio->typus), instructio->typus_secundus);
            t->instructio += I;
            frange;

        casus MEDULLA_OP_FLUITARE:
        {
            i64 a = _valor_canonicus(m, t, &instructio->a,
                instructio->typus);
            f64 valor;

            si (_typus_signatus(instructio->typus))
            {
                valor = (f64)(s64)a;
            }
            alioquin
            {
                valor = (f64)a;
            }
            si (instructio->typus_secundus == MEDULLA_TYPUS_F32)
            {
                /* rotundatio UNA ex integro (lex C): per f64 bis
                 * rotundaretur (s64 magnum aliud f32 daret) */
                t->registra[instructio->destinatio] =
                    _verbum_de_f32(_typus_signatus(instructio->typus)
                        ? (f32)(s64)a : (f32)a);
            }
            alioquin
            {
                t->registra[instructio->destinatio] =
                    _verbum_de_f64(valor);
            }
            t->instructio += I;
            frange;
        }

        casus MEDULLA_OP_INTEGRARE:
        {
            i64 a = _valor_operandi(m, t, &instructio->a,
                instructio->typus);
            f64 valor = (instructio->typus == MEDULLA_TYPUS_F32)
                ? (f64)_f32_de_verbo(a) : _f64_de_verbo(a);
            i64 fructus;

            si (_typus_signatus(instructio->typus_secundus))
            {
                fructus = (i64)(s64)valor;
            }
            alioquin
            {
                fructus = (i64)valor;
            }
            t->registra[instructio->destinatio] = _canonicum(
                fructus, instructio->typus_secundus);
            t->instructio += I;
            frange;
        }

        casus MEDULLA_OP_DILATARE:
            t->registra[instructio->destinatio] = _verbum_de_f64(
                (f64)_f32_de_verbo(_valor_operandi(m, t,
                    &instructio->a, MEDULLA_TYPUS_F32)));
            t->instructio += I;
            frange;

        casus MEDULLA_OP_ARTARE:
            t->registra[instructio->destinatio] = _verbum_de_f32(
                (f32)_f64_de_verbo(_valor_operandi(m, t,
                    &instructio->a, MEDULLA_TYPUS_F64)));
            t->instructio += I;
            frange;

        casus MEDULLA_OP_LEGERE:
        {
            i64 inscriptio = _valor_operandi(m, t, &instructio->a,
                MEDULLA_TYPUS_I64);
                       s32 typus = instructio->typus;
            memoriae_index latitudo = (memoriae_index)
                (_latitudo_typi(typus) / 8);
            i64 verbum = ZEPHYRUM;

            si (!_memoriam_probare(m, inscriptio, latitudo))
            {
                frange;
            }
            memcpy(&verbum, (constans vacuum*)(memoriae_index)
                inscriptio, latitudo);
            t->registra[instructio->destinatio] = _canonicum(
                verbum, typus);
            t->instructio += I;
            frange;
        }

        casus MEDULLA_OP_SCRIBERE:
        {
            i64 inscriptio = _valor_operandi(m, t, &instructio->a,
                MEDULLA_TYPUS_I64);
                       s32 typus = instructio->typus;
            memoriae_index latitudo = (memoriae_index)
                (_latitudo_typi(typus) / 8);
            i64 verbum = _valor_operandi(m, t, &instructio->b,
                typus);

            si (!_memoriam_probare(m, inscriptio, latitudo))
            {
                frange;
            }
            memcpy((vacuum*)(memoriae_index)inscriptio, &verbum,
                latitudo);
            t->instructio += I;
            frange;
        }

        casus MEDULLA_OP_ARCA:
        {
            /* locellus staticus (M5 E14): offset in congelatione
             * computatum, regio in impulsu tabulati - nullus
             * motus cursoris hic */
            s32 offset = (plana->arcae_offset != NIHIL)
                ? plana->arcae_offset[t->instructio] : -I;

            si (offset < ZEPHYRUM)
            {
                _vitium(m, "arca sine magnitudine immediata");
                frange;
            }
            t->registra[instructio->destinatio] =
                (i64)(memoriae_index)(m->stiva_basis
                    + t->basis_arcarum + (memoriae_index)offset);
            t->instructio += I;
            frange;
        }

        casus MEDULLA_OP_LOCUS:
        {
            s32 globale = conexio_symbolum_globale(m->conexio,
                t->modulus_index, instructio->a.datum.index);
            constans ConexioSymbolum* symbolum;

            si (globale < ZEPHYRUM)
            {
                _vitium(m, "locus: symbolum insanum");
                frange;
            }
            symbolum = conexio_symbolum_obtinere(m->conexio,
                globale);
            t->registra[instructio->destinatio] =
                (i64)(memoriae_index)symbolum->sedes;
            t->instructio += I;
            frange;
        }

        casus MEDULLA_OP_COPIA:
        {
            i64 finis = _valor_operandi(m, t, &instructio->a,
                MEDULLA_TYPUS_I64);
            i64 fons = _valor_operandi(m, t, &instructio->b,
                MEDULLA_TYPUS_I64);
            memoriae_index mag = (memoriae_index)_valor_operandi(m,
                t, &instructio->c, MEDULLA_TYPUS_I64);

            si (   !_memoriam_probare(m, finis, mag)
                || !_memoriam_probare(m, fons, mag))
            {
                frange;
            }
            memmove((vacuum*)(memoriae_index)finis,
                (constans vacuum*)(memoriae_index)fons, mag);
            t->instructio += I;
            frange;
        }

        casus MEDULLA_OP_SALIRE:
            si ((i32)instructio->a.datum.index
                >= plana->blocci_numerus)
            {
                _vitium(m, "fluxus extra bloccum");
                frange;
            }
            t->instructio =
                plana->blocci_initia[instructio->a.datum.index];
            frange;

        casus MEDULLA_OP_RAMUS:
        {
            i64 conditio = _valor_operandi(m, t, &instructio->a,
                MEDULLA_TYPUS_I64);
            s32 scopus = (conditio != ZEPHYRUM)
                ? instructio->b.datum.index
                : instructio->c.datum.index;

            si ((i32)scopus >= plana->blocci_numerus)
            {
                _vitium(m, "fluxus extra bloccum");
                frange;
            }
            t->instructio = plana->blocci_initia[scopus];
            frange;
        }

        casus MEDULLA_OP_REDDE:
        {
            i64 verbum      = ZEPHYRUM;
            s32 destinatio  = t->destinatio_vocantis;
            b32 valorem_habet =
                (b32)(instructio->a.genus
                    != MEDULLA_OPERANDUM_NIHIL);

            si (valorem_habet)
            {
                /* valor reditus canonicus per typum signaturae -
                 * symmetria cum parametris (vide _tabulatum_addere) */
                verbum = _valor_canonicus(m, t, &instructio->a,
                    t->functio->typus_reditus);
            }
            /* tabulatum solvere */
            m->stiva_cursor = t->basis_stivae;
            si (officina_xar_numerus(m->tabulata) == I)
            {
                _halitum_ponere(m, MACHINULA_BENE, (s64)verbum,
                    NIHIL);
                frange;
            }
            (vacuum)officina_xar_removere_ultimum(m->tabulata);
            m->tabulatum_summum = officina_xar_obtinere(m->tabulata,
                (i32)officina_xar_numerus(m->tabulata) - I);
            si (destinatio >= ZEPHYRUM && valorem_habet)
            {
                m->tabulatum_summum->registra[destinatio] = verbum;
            }
            frange;
        }

        casus MEDULLA_OP_VOCARE:
        {
            constans ConexioDescriptor* descriptor = NIHIL;
            s32 numerus_argumentorum = instructio->extra_numerus;
            s32 k;

            si (instructio->a.genus == MEDULLA_OPERANDUM_SYMBOLUM)
            {
                s32 globale = conexio_symbolum_globale(m->conexio,
                    t->modulus_index, instructio->a.datum.index);
                constans ConexioSymbolum* symbolum;

                si (globale < ZEPHYRUM)
                {
                    _vitium(m, "vocatio: symbolum insanum");
                    frange;
                }
                symbolum = conexio_symbolum_obtinere(m->conexio,
                    globale);
                si (   symbolum->genus != CONEXIO_SYMBOLUM_FUNCTIO
                    && symbolum->genus != CONEXIO_SYMBOLUM_DECIPULA)
                {
                    _vitium(m, "vocatio: non functio");
                    frange;
                }
                descriptor = symbolum->sedes;
            }
            alioquin
            {
                i64 inscriptio = _valor_operandi(m, t,
                    &instructio->a, MEDULLA_TYPUS_I64);

                si (!_memoriam_probare(m, inscriptio,
                        magnitudo(ConexioDescriptor)))
                {
                    frange;
                }
                descriptor = (constans ConexioDescriptor*)
                    (memoriae_index)inscriptio;
                si (   descriptor->signum
                        != CONEXIO_SIGNUM_INTERPRETATUM
                    && descriptor->signum != CONEXIO_SIGNUM_DECIPULA
                    && descriptor->signum
                        != CONEXIO_SIGNUM_AEDIFICATUM
                    && descriptor->signum != CONEXIO_SIGNUM_NATIVUM)
                {
                    _vitium(m,
                        "vocatio per monstratorem insanum");
                    frange;
                }
            }

            si (numerus_argumentorum > (s32)ARGUMENTA_MAXIMA)
            {
                _vitium(m, "vocatio: argumenta nimia");
                frange;
            }
            {
                /* typus argumenti: LOCUS VOCATIONIS primum (B4 -
                 * aggregata = inscriptio i64); typus ignotus
                 * (fabrica vetus) -> PARAMETRI vocati ubi nota
                 * (litera f32 ut IMMEDIATUM_F sub S64 figuram f64
                 * pareret - dimidium falsum in parametro f32;
                 * inventum nuntium EXITUS-1). Ignota (aedificata/
                 * decipulae/argumenta supra parametra) -> S64 ut
                 * ante (promotiones variadicae: f64 recte). */
                constans MedullaFunctio* functio_nexae = NIHIL;

                si (descriptor->signum
                    == CONEXIO_SIGNUM_INTERPRETATUM)
                {
                    functio_nexae = conexio_functionem_obtinere(
                        m->conexio, descriptor->index)->functio;
                }
                per (k = ZEPHYRUM; k < numerus_argumentorum; k++)
                {
                    constans MedullaOperandum* operandum =
                        &plana->operanda[instructio->extra_index
                            + k];
                    s32 typus_argumenti = MEDULLA_TYPUS_S64;
                    s32 typus_loci = (plana->operanda_typi != NIHIL)
                        ? plana->operanda_typi[instructio->extra_index
                              + k].typus
                        : MEDULLA_TYPUS_NIHIL;

                    si (typus_loci == MEDULLA_TYPUS_AGGREGATUM)
                    {
                        typus_argumenti = MEDULLA_TYPUS_I64;
                    }
                    alioquin si (typus_loci >= ZEPHYRUM)
                    {
                        typus_argumenti = typus_loci;
                    }
                    alioquin si (   functio_nexae != NIHIL
                                 && k < (s32)officina_xar_numerus(
                                 functio_nexae->parametra))
                    {
                        typus_argumenti =
                            ((constans MedullaParametrum*)
                                officina_xar_obtinere(
                                    functio_nexae->parametra,
                                    (i32)k))->typus;
                    }
                    argumenta[k] = _valor_operandi(m, t, operandum,
                        typus_argumenti);
                }
            }
            si (!m->currens)
            {
                frange;   /* vitium in argumentis */
            }

            si (descriptor->signum == CONEXIO_SIGNUM_INTERPRETATUM)
            {
                constans ConexioFunctioNexa* nexa =
                    conexio_functionem_obtinere(m->conexio,
                        descriptor->index);

                t->instructio += I;   /* resumptio post redde */
                si (!_tabulatum_impellere(m, nexa->functio,
                        &m->planae[descriptor->index],
                        nexa->modulus_index, instructio->destinatio,
                        argumenta, numerus_argumentorum))
                {
                    frange;
                }
            }
            alioquin si (descriptor->signum == CONEXIO_SIGNUM_NATIVUM)
            {
                i64 fructus = ZEPHYRUM;

                /* resumptio post reditum ANTE vocationem ponitur, ut
                 * in vocatione interpretata: halitus in vocata
                 * tabulatum vocantis in eadem positione relinquit */
                t->instructio += I;
                si (!_nativum_vocare(m, descriptor->index,
                        (plana->operanda_typi != NIHIL)
                            ? &plana->operanda_typi[
                                instructio->extra_index]
                            : NIHIL,
                        argumenta, numerus_argumentorum,
                        instructio->argumenta_fixa >= ZEPHYRUM,
                        instructio->typus, &fructus))
                {
                    frange;   /* halitus iam positus */
                }
                si (instructio->destinatio >= ZEPHYRUM)
                {
                    t->registra[instructio->destinatio] = fructus;
                }
            }
            alioquin si (descriptor->signum
                         == CONEXIO_SIGNUM_AEDIFICATUM)
            {
                i64 fructus = ZEPHYRUM;

                si (!_aedificatum_vocare(m, descriptor->index,
                        argumenta, numerus_argumentorum, &fructus))
                {
                    frange;   /* halitus iam positus */
                }
                si (m->saltus_factus)
                {
                    /* longjmp: tabulata mutata, resumptio iam
                     * posita - t fortasse iam solutum */
                    m->saltus_factus = FALSUM;
                    frange;
                }
                si (instructio->destinatio >= ZEPHYRUM)
                {
                    t->registra[instructio->destinatio] =
                        _canonicum(fructus, instructio->typus);
                }
                t->instructio += I;
            }
            alioquin
            {
                constans OfficinaChorda* titulus = conexio_decipulam_obtinere(
                    m->conexio, (s32)descriptor->index);
                character nuntius[CXXVIII];

                sprintf(nuntius, "decipula vocata: %.*s",
                    (titulus != NIHIL && titulus->mensura < C)
                        ? (int)titulus->mensura : ZEPHYRUM,
                    (titulus != NIHIL)
                        ? (constans character*)titulus->datum : "");
                _vitium(m, nuntius);
                m->halitus_genus = MACHINULA_DECIPULA;
            }
            frange;
        }

        casus MEDULLA_OP_SISTERE:
        {
            constans MedullaModulus* modulus = _modulum(m,
                t->modulus_index);
            constans OfficinaChorda* causa = medulla_causam_obtinere(
                modulus, instructio->a.datum.index);

            _halitum_ponere(m, MACHINULA_SISTERE, I, NIHIL);
            si (causa != NIHIL)
            {
                m->halitus_nuntius = *causa;
            }
            frange;
        }

        casus MACHINULA_OP_FLUXUS_CUSTOS:
            /* sedes post bloccum non-terminatum (congelatio) -
             * semantica hodierna: cadere de fine blocci = vitium */
            _vitium(m, "fluxus extra bloccum");
            frange;

        casus MACHINULA_OP_PAUSA:
            /* punctum tactum - ANTE exsecutionem; positio manet;
             * resumptio per pergere (restitue-grade-repone) */
            _halitum_ponere(m, MACHINULA_PAUSA, ZEPHYRUM, NIHIL);
            frange;

        ordinarius:
            _vitium(m, "operatio ignota");
            frange;
        }
    }
    redde m->currens;
}

interior MachinulaPunctum*
_punctum_invenire (
    constans Machinula* m,
                   s32  functio_index,
                   i32  instructio)
{
    i32 numerus = officina_xar_numerus(m->puncta);
    i32 i;

    per (i = ZEPHYRUM; i < numerus; i++)
    {
        MachinulaPunctum* punctum = officina_xar_obtinere(m->puncta, i);

        si (   punctum->functio_index == functio_index
            && punctum->instructio    == instructio)
        {
            redde punctum;
        }
    }
    redde NIHIL;
}

b32
machinula_punctum_ponere (Machinula* m, s32 functio_index,
    i32 instructio)
{
    FunctioPlana* plana;

    si (   m                  == NIHIL || functio_index < ZEPHYRUM
        || (i32)functio_index >= m->planae_numerus)
    {
        redde FALSUM;
    }
    plana = &m->planae[functio_index];
    si (instructio >= plana->numerus)
    {
        redde FALSUM;
    }
    si (_punctum_invenire(m, functio_index, instructio) != NIHIL)
    {
        redde VERUM;   /* iam positum */
    }
    {
        MachinulaPunctum* punctum = officina_xar_addere(m->puncta);

        si (punctum == NIHIL)
        {
            redde FALSUM;
        }
        punctum->functio_index  = functio_index;
        punctum->instructio     = instructio;
        punctum->op_originalis  = plana->instructiones[instructio].op;
        plana->instructiones[instructio].op =
            (s32)MACHINULA_OP_PAUSA;
    }
    redde VERUM;
}

b32
machinula_punctum_tollere (
    Machinula* m,
          s32  functio_index,
          i32  instructio)
{
    i32 numerus;
    i32 i;

    si (m == NIHIL)
    {
        redde FALSUM;
    }
    numerus = officina_xar_numerus(m->puncta);
    per (i = ZEPHYRUM; i < numerus; i++)
    {
        MachinulaPunctum* punctum = officina_xar_obtinere(m->puncta, i);

        si (   punctum->functio_index == functio_index
            && punctum->instructio    == instructio)
        {
            m->planae[functio_index].instructiones[instructio].op =
                punctum->op_originalis;
            (vacuum)officina_xar_removere_cum_ultimo(m->puncta, i);
            redde VERUM;
        }
    }
    redde FALSUM;
}

s32
machinula_pergere (
    Machinula* m)
{
    si (m == NIHIL)
    {
        redde MACHINULA_VITIUM;
    }
    /* resumptio ex pausa in gradu ipso vivit - ansa nuda */
    dum (machinula_gradus(m))
    {
    }
    redde m->halitus_genus;
}

s64
machinula_halitus_codex (
    constans Machinula* machinula)
{
    si (machinula == NIHIL)
    {
        redde ZEPHYRUM;
    }
    redde machinula->halitus_codex;
}

i32
machinula_tabulata_numerus (
    constans Machinula* machinula)
{
    si (machinula == NIHIL)
    {
        redde ZEPHYRUM;
    }
    redde officina_xar_numerus(machinula->tabulata);
}

b32
machinula_positionem_inspicere (
    constans Machinula* machinula,
                   i32  tabulatum_index,
                   s32* functio_index_out,
                   i32* instructio_out)
{
    constans Tabulatum* t;

    si (machinula == NIHIL)
    {
        redde FALSUM;
    }
    t = (constans Tabulatum*)officina_xar_obtinere_s(machinula->tabulata,
        (s32)tabulatum_index);
    si (t == NIHIL)
    {
        redde FALSUM;
    }
    si (functio_index_out != NIHIL)
    {
        *functio_index_out = (s32)(t->plana - machinula->planae);
    }
    si (instructio_out != NIHIL)
    {
        *instructio_out = t->instructio;
    }
    redde VERUM;
}

b32
machinula_registrum_legere (
    constans Machinula* machinula,
                   i32  tabulatum_index,
                   i32  index_registri,
                   i64* valor_out)
{
    constans Tabulatum* t;

    si (machinula == NIHIL || valor_out == NIHIL)
    {
        redde FALSUM;
    }
    t = (constans Tabulatum*)officina_xar_obtinere_s(machinula->tabulata,
        (s32)tabulatum_index);
    si (   t              == NIHIL
        || index_registri >= officina_xar_numerus(t->functio->registra))
    {
        redde FALSUM;
    }
    *valor_out = t->registra[index_registri];
    redde VERUM;
}

b32
machinula_anulum_inspicere (constans Machinula* machinula,
    i32 retro_index, s32* functio_index_out, i32* instructio_out)
{
    /* index s64 (2026-07-17): retro ultra initium historiae in i64
     * volvebatur - custodia "< 0" mortua, salvatio fortuita per
     * ordines anuli zephyratos */
                      s64  index;
    constans AnulusFigura* figura;

    si (   machinula   == NIHIL
        || retro_index >= (i32)ANULUS_MENSURA)
    {
        redde FALSUM;
    }
    index = (s64)machinula->anulus_cursor - I - (s64)retro_index;
    si (index < ZEPHYRUM)
    {
        redde FALSUM;
    }
    figura = &machinula->anulus[(i64)index & (i64)ANULUS_LARVA];
    si (figura->functio == NIHIL)
    {
        redde FALSUM;
    }
    si (functio_index_out != NIHIL)
    {
        *functio_index_out =
            (s32)(figura->plana - machinula->planae);
    }
    si (instructio_out != NIHIL)
    {
        *instructio_out = figura->instructio;
    }
    redde VERUM;
}

MachinulaExitus
machinula_currere (
    Machinula* m,
       OfficinaChorda  titulus_functionis)
{
    MachinulaExitus exitus;

    memset(&exitus, ZEPHYRUM, magnitudo(MachinulaExitus));
    exitus.genus = MACHINULA_VITIUM;
    si (machinula_aperire(m, titulus_functionis))
    {
        (vacuum)machinula_pergere(m);
    }
    si (m->halitus_genus != MACHINULA_BENE)
    {
        _relationem_imprimere(m);
    }
    exitus.genus    = m->halitus_genus;
    exitus.codex    = m->halitus_codex;
    exitus.nuntius  = m->halitus_nuntius;
    redde exitus;
}


/* ==================================================
 * Census
 * ================================================== */

i64
machinula_numerus_instructionum (
    constans Machinula* machinula)
{
    redde machinula->summa_instructionum;
}

i64
machinula_numerus_op (
    constans Machinula* machinula,
                   s32  op)
{
    si (op < ZEPHYRUM || op >= (s32)MEDULLA_OP_NUMERUS)
    {
        redde ZEPHYRUM;
    }
    redde machinula->numeri_op[op];
}

i32
machinula_numerus_instructionum_planarum (
    constans Machinula* machinula,
                   s32  functio_index)
{
    si (   machinula          == NIHIL || functio_index < ZEPHYRUM
        || (i32)functio_index >= machinula->planae_numerus)
    {
        redde ZEPHYRUM;
    }
    redde machinula->planae[functio_index].numerus;
}

i64
machinula_numerus_vocationum (
    constans Machinula* machinula)
{
    redde machinula->numerus_vocationum;
}

i64
machinula_numerus_aedificatorum (
    constans Machinula* machinula)
{
    redde machinula->numerus_aedificatorum;
}

memoriae_index
machinula_stiva_apex (
    constans Machinula* machinula)
{
    redde machinula->apex_stivae;
}

/* ================= ex officina/fontes/officina_demissio.c ================= */


/* ==================================================
 * Structurae
 * ================================================== */

nomen structura {
        i8  clavis_octeti[magnitudo(vacuum*)];
    vacuum* valor;
} DemissioIntroitus;

nomen structura {
    constans SemanticaSymbolum* symbolum;
                           s32  index_registri;  /* valor AUT
                                                  * inscriptio arcae */
    b32 est_arca;
    s32 index_symboli_moduli;  /* staticum
                                                        * locale ->
                                                        * datum; -I */
} DemissioSedes;

nomen structura {
    b32 directum;               /* VERUM: index = registrum valoris */
    s32 index;                  /* aliter registrum inscriptionis */
    b32 valida;
} DemissioLocus;

nomen structura {
    constans SemanticaSymbolum* symbolum;
           constans SilvaNodus* initiator;   /* NIHIL licet (mensura
                                              * completa acierum) */
} DemissioLocale;

nomen structura {
           OfficinaPiscina* piscina;
    SilvaSemantica* sem;
    MedullaModulus* modulus;
    MedullaFunctio* functio;
               s32  bloccus;
               s32  numerator;    /* nomina bloccorum */
               s32  frange_finis; /* -I extra */
               s32  perge_finis;
               s32  reditus_index;   /* registrum parametri
                                              * reditus aggregati
                                              * (conventio C7); -I */
    s32 reditus_mensura;
    s32 numerator_datorum;  /* chorda_N/zeri_N/
                                                 * congeries_N */
    SilvaPiscina* officina_piscina_silvae;  /* transitoria (decodere;
                                              * octeti statim copiati) */
    OfficinaTabulaDispersa* lexemata;     /* SilvaToken* -> symbolum */
    OfficinaTabulaDispersa* sedes;        /* symbolum -> DemissioSedes* */
    OfficinaTabulaDispersa* capti;        /* symbola inscriptione capta */
    OfficinaTabulaDispersa* manca;        /* symbola globalia quorum imago
                                   * statica INCOMPLETA est (initiator
                                   * inaestimabilis) - lectio sistit */
            OfficinaChorda stirps;       /* "lib/chorda.c" ->
                                           * "chorda_c" (praefixum
                                           * staticorum plagulae) */
} Demissio;

/* prototypa mutuae recursionis */
interior s32
_mensura_elementi_monstratoris (
             Demissio* d,
    constans TypusC89* typus);
interior s32
_expressionem (
               Demissio* d,
    constans SilvaNodus* nodus);
interior MedullaOperandum
_ut_operandum (
               Demissio* d,
    constans SilvaNodus* nodus);
interior s32
_ut_valor (
               Demissio* d,
    constans SilvaNodus* nodus);
interior DemissioLocus
_ut_locum (
               Demissio* d,
    constans SilvaNodus* nodus);
interior vacuum
_sententiam (
               Demissio* d,
    constans SilvaNodus* nodus);


/* ==================================================
 * Auxilia parva
 * ================================================== */

interior OfficinaChorda
_ch_de_silva (
    SilvaChorda s)
{
    OfficinaChorda c;

    c.datum    = s.datum;
    c.mensura  = s.mensura;
    redde c;
}

interior OfficinaChorda
_ch_literis (
    constans character* literis)
{
    OfficinaChorda c;
    unio { constans character* c; i8* m; } u;

    u.c        = literis;
    c.datum    = u.m;
    c.mensura  = (i32)strlen(literis);
    redde c;
}

interior vacuum*
_sine_constante (
    constans vacuum* monstrator)
{
    unio { constans vacuum* c; vacuum* m; } u;

    u.c = monstrator;
    redde u.m;
}

interior constans SilvaNodus*
_canonicus (
    constans SilvaNodus* nodus)
{
    dum (   nodus        != NIHIL
         && nodus->genus == (s32)SILVA_C89_GENUS_AMBIGUUS)
    {
        SilvaValor v = silva_c89_ambiguus_canonica(nodus);

        si (v.genus == SILVA_VALOR_NODUS)
        {
            nodus = v.datum.nodus;
            perge;
        }
        si (v.genus == SILVA_VALOR_INDEX)
        {
            /* canonica = INDEX in interpretationes (species loci
             * INDEX - inventum fusoris: genus 54 residuum) */
            SilvaValor interpretationes =
                silva_c89_ambiguus_interpretationes(nodus);
            SilvaValor* electa;

            si (v.datum.index < ZEPHYRUM)
            {
                frange;
            }
            electa = silva_valor_lista_obtinere(interpretationes,
                (unsigned int)v.datum.index);
            si (   electa        != NIHIL
                && electa->genus == SILVA_VALOR_NODUS)
            {
                nodus = electa->datum.nodus;
                perge;
            }
        }
        frange;
    }
    redde nodus;
}

interior SilvaChorda
_tok_textus (
    SilvaValor v)
{
    SilvaChorda vacua;

    si (v.genus == SILVA_VALOR_TOKEN && v.datum.token != NIHIL)
    {
        redde v.datum.token->valor;
    }
    vacua.mensura  = 0;
    vacua.datum    = NIHIL;
    redde vacua;
}

interior b32
_op_est (
           SilvaChorda  textus,
    constans character* literis)
{
    i32 longitudo = (i32)strlen(literis);

    redde textus.mensura == longitudo
        && memcmp(textus.datum, literis,
               (memoriae_index)longitudo) == ZEPHYRUM;
}


/* ==================================================
 * Tabulae monstratorum (exemplar typationis M0b)
 * ================================================== */

interior vacuum*
_tabulam_invenire (
     OfficinaTabulaDispersa* tabula,
    constans vacuum* monstrator)
{
        i8  octeti[magnitudo(vacuum*)];
    OfficinaChorda  clavis;
    vacuum* valor = NIHIL;

    memcpy(octeti, &monstrator, magnitudo(octeti));
    clavis.datum    = octeti;
    clavis.mensura  = (i32)magnitudo(octeti);
    si (officina_tabula_dispersa_invenire(tabula, clavis, &valor))
    {
        redde ((DemissioIntroitus*)valor)->valor;
    }
    redde NIHIL;
}

interior vacuum
_tabulam_ponere (
           Demissio* d,
     OfficinaTabulaDispersa* tabula,
    constans vacuum* monstrator,
             vacuum* valor)
{
    DemissioIntroitus* introitus;
               OfficinaChorda  clavis;
                   i8  octeti[magnitudo(vacuum*)];
               vacuum* prior = NIHIL;

    memcpy(octeti, &monstrator, magnitudo(octeti));
    clavis.datum    = octeti;
    clavis.mensura  = (i32)magnitudo(octeti);
    si (officina_tabula_dispersa_invenire(tabula, clavis, &prior))
    {
        ((DemissioIntroitus*)prior)->valor = valor;
        redde;
    }
    introitus = (DemissioIntroitus*)officina_piscina_allocare(d->piscina,
        (memoriae_index)magnitudo(DemissioIntroitus));
    si (introitus == NIHIL)
    {
        redde;
    }
    memcpy(introitus->clavis_octeti, &monstrator,
        magnitudo(introitus->clavis_octeti));
    introitus->valor  = valor;
    clavis.datum      = introitus->clavis_octeti;
    clavis.mensura    = (i32)magnitudo(introitus->clavis_octeti);
    (vacuum)officina_tabula_dispersa_inserere(tabula, clavis,
        (vacuum*)introitus);
}


/* ==================================================
 * Typi
 * ================================================== */

interior constans TypusC89*
_exutus (
    constans TypusC89* typus)
{
    dum (typus != NIHIL && typus->genus == TYPUS_C89_QUALIFICATUS)
    {
        typus = typus->datum.qualificatus.internum;
    }
    redde typus;
}

/* MEDULLA_TYPUS_* aut -I (non scalaris) */
interior s32
_typus_medullae (
    constans TypusC89* typus)
{
    typus = _exutus(typus);
    si (typus == NIHIL)
    {
        redde -I;
    }
    commutatio (typus->genus)
    {
        casus TYPUS_C89_PRIMITIVUS:
        {
            commutatio (typus->datum.primitivum)
            {
                casus PRIMITIVUM_CHARACTER:           redde MEDULLA_TYPUS_S8;
                casus PRIMITIVUM_CHARACTER_SIGNATUM:  redde MEDULLA_TYPUS_S8;
                casus PRIMITIVUM_CHARACTER_INSIGNATUM: redde MEDULLA_TYPUS_I8;
                casus PRIMITIVUM_BREVIS:              redde MEDULLA_TYPUS_S16;
                casus PRIMITIVUM_BREVIS_INSIGNATUM:   redde MEDULLA_TYPUS_I16;
                casus PRIMITIVUM_INTEGER:             redde MEDULLA_TYPUS_S32;
                casus PRIMITIVUM_INTEGER_INSIGNATUM:  redde MEDULLA_TYPUS_I32;
                casus PRIMITIVUM_LONGUS:              redde MEDULLA_TYPUS_S64;
                casus PRIMITIVUM_LONGUS_INSIGNATUM:   redde MEDULLA_TYPUS_I64;
                casus PRIMITIVUM_LONGUS_LONGUS:       redde MEDULLA_TYPUS_S64;
                casus PRIMITIVUM_LONGUS_LONGUS_INSIGNATUM:
                    redde MEDULLA_TYPUS_I64;
                casus PRIMITIVUM_FLUITANS:            redde MEDULLA_TYPUS_F32;
                casus PRIMITIVUM_DUPLEX:              redde MEDULLA_TYPUS_F64;
                casus PRIMITIVUM_DUPLEX_LONGUS:       redde MEDULLA_TYPUS_F64;
                ordinarius:                           redde -I;   /* vacuum */
            }
        }
        casus TYPUS_C89_MONSTRATOR:  redde MEDULLA_TYPUS_I64;
        casus TYPUS_C89_ACIES:       redde MEDULLA_TYPUS_I64;
        casus TYPUS_C89_FUNCTIO:     redde MEDULLA_TYPUS_I64;
        casus TYPUS_C89_ENUMERATUS:  redde MEDULLA_TYPUS_S32;
        ordinarius:                  redde -I;
    }
}

interior constans TypusC89*
_typus_finalis (
      constans Demissio* d,
    constans SilvaNodus* nodus)
{
    constans TypusC89* conversus = silva_c89_conversio_expressionis(
        d->sem, nodus);

    si (conversus != NIHIL)
    {
        redde conversus;
    }
    redde silva_c89_typus_expressionis(d->sem, nodus);
}

/* magnitudo per formam; -I si forma invalida */
interior s32
_mensura_typi (
             Demissio* d,
    constans TypusC89* typus)
{
    TypusC89* mutabilis = (TypusC89*)_sine_constante(
        (constans vacuum*)typus);

    si (   typus == NIHIL
        || !silva_c89_formam_computare(d->sem, mutabilis))
    {
        redde -I;
    }
    redde (s32)typus->magnitudo_octetorum;
}

/* octeti LE (deterministici - machinula LE) */
interior vacuum
_octetos_integri (
    s64  valor,
     i8* octeti,
    s32  mensura)
{
    s32 k;

    per (k = ZEPHYRUM; k < mensura; k++)
    {
        octeti[k] = (i8)((valor >> (k * VIII)) & 0xff);
    }
}

/* aestimator fluitantium staticus (aestimator publicus integralis
 * solum est): folium fluitans/integer, -, +, parenthesis, conversio */
interior b32
_fluitantem_aestimare (
               Demissio* d,
    constans SilvaNodus* nodus,
                    f64* valor_fructus)
{
    s64 integrale = 0;

    nodus = _canonicus(nodus);
    si (nodus == NIHIL)
    {
        redde FALSUM;
    }
    si (nodus->genus == (s32)SILVA_C89_GENUS_FOLIUM_FLUITANS)
    {
        SilvaChorda textus = _tok_textus(
            silva_c89_folium_fluitans_tok_valor(nodus));
        character littera[XL];

        si (textus.mensura == ZEPHYRUM || textus.mensura >= XL)
        {
            redde FALSUM;
        }
        memcpy(littera, textus.datum,
            (memoriae_index)textus.mensura);
        littera[textus.mensura]  = '\0';
        *valor_fructus           = strtod(littera, NIHIL);
        redde VERUM;
    }
    si (nodus->genus == (s32)SILVA_C89_GENUS_PARENTHESIS)
    {
        SilvaValor v = silva_c89_parenthesis_internum(nodus);

        redde v.genus == SILVA_VALOR_NODUS
            && _fluitantem_aestimare(d, v.datum.nodus,
                   valor_fructus);
    }
    si (nodus->genus == (s32)SILVA_C89_GENUS_CONVERSIO)
    {
        SilvaValor v = silva_c89_conversio_internum(nodus);

        redde v.genus == SILVA_VALOR_NODUS
            && _fluitantem_aestimare(d, v.datum.nodus,
                   valor_fructus);
    }
    si (nodus->genus == (s32)SILVA_C89_GENUS_UNARIUM)
    {
        SilvaChorda operator = _tok_textus(
            silva_c89_unarium_tok_operator(nodus));
        SilvaValor v = silva_c89_unarium_internum(nodus);
               f64 internum;

        si (   v.genus != SILVA_VALOR_NODUS
            || !_fluitantem_aestimare(d, v.datum.nodus, &internum))
        {
            redde FALSUM;
        }
        si (_op_est(operator, "-"))
        {
            *valor_fructus = -internum;
            redde VERUM;
        }
        si (_op_est(operator, "+"))
        {
            *valor_fructus = internum;
            redde VERUM;
        }
        redde FALSUM;
    }
    si (nodus->genus == (s32)SILVA_C89_GENUS_BINARIUM)
    {
        /* initiatores tabularum fluitantium (1.0/3.0 - inventum
         * fusoris, 47 moduli) */
         SilvaValor sin_v = silva_c89_binarium_sinister(nodus);
         SilvaValor dex_v = silva_c89_binarium_dexter(nodus);
        SilvaChorda operator = _tok_textus(
            silva_c89_binarium_tok_operator(nodus));
        f64 a;
        f64 b;

        si (   sin_v.genus != SILVA_VALOR_NODUS
            || dex_v.genus != SILVA_VALOR_NODUS
            || !_fluitantem_aestimare(d, sin_v.datum.nodus, &a)
            || !_fluitantem_aestimare(d, dex_v.datum.nodus, &b))
        {
            redde FALSUM;
        }
        si (_op_est(operator, "+"))
        {
            *valor_fructus = a + b;
            redde VERUM;
        }
        si (_op_est(operator, "-"))
        {
            *valor_fructus = a - b;
            redde VERUM;
        }
        si (_op_est(operator, "*"))
        {
            *valor_fructus = a * b;
            redde VERUM;
        }
        si (_op_est(operator, "/") && b != 0.0)
        {
            *valor_fructus = a / b;
            redde VERUM;
        }
        redde FALSUM;
    }
    si (silva_c89_constans_aestimare(d->sem, nodus, &integrale))
    {
        *valor_fructus = (f64)integrale;
        redde VERUM;
    }
    redde FALSUM;
}


/* ==================================================
 * Nomina + blocci + registra
 * ================================================== */

interior OfficinaChorda
_titulum_fingere (
              Demissio* d,
    constans character* basis)
{
    character littera[XLVIII];
       OfficinaChorda temporarium;
          s32 longitudo = (s32)sprintf(littera, "%s_%d", basis,
              (int)d->numerator);

    d->numerator++;
    temporarium.datum    = (i8*)littera;
    temporarium.mensura  = (i32)longitudo;
    redde officina_chorda_transcribere(temporarium, d->piscina);
}

interior s32
_bloccum_novum (
              Demissio* d,
    constans character* basis)
{
    redde medulla_bloccum_creare(d->functio,
        _titulum_fingere(d, basis));
}

/* stirps moduli: "lib/chorda.c" -> "chorda_c" (vocabularium §II).
 * Inventum M2a in primo contactu nexus mundi: sine praefixo statica
 * plagulae + data anonyma trans modulos collidunt (M1b eas videre
 * non potuit - demissio solitaria numquam collidit). */
interior OfficinaChorda
_stirpem_computare (
    OfficinaPiscina* piscina,
     OfficinaChorda  titulus_moduli)
{
        i8 littera[LXIV];
       i32 initium   = ZEPHYRUM;
       i32 scriptum  = ZEPHYRUM;
       i32 i;
    OfficinaChorda s;

    per (i = ZEPHYRUM; i < titulus_moduli.mensura; i++)
    {
        si (titulus_moduli.datum[i] == (i8)'/')
        {
            initium = i + I;
        }
    }
    per (i = initium; i < titulus_moduli.mensura
        && scriptum < (i32)(LXIV - I); i++)
    {
         i8 c = titulus_moduli.datum[i];
        b32 idoneus = (b32)((c >= (i8)'a' && c <= (i8)'z')
            || (c >= (i8)'A' && c <= (i8)'Z')
            || (c >= (i8)'0' && c <= (i8)'9')
            || c == (i8)'_');

        littera[scriptum] = idoneus ? c : (i8)'_';
        scriptum++;
    }
    s.datum    = littera;
    s.mensura  = scriptum;
    redde officina_chorda_transcribere(s, piscina);
}

/* titulus symboli globalis - CANALIS UNICUS definitionis ET
 * referentiarum (aliter nexus frangitur): statica plagulae
 * (profunditas 0 + REPOSITIO_STATICA) praefixum stirpis accipiunt
 * ($stirps.titulus); externa titulum nudum servant. */
interior OfficinaChorda
_titulum_symboli (
                      Demissio* d,
    constans SemanticaSymbolum* symbolum)
{
    OfficinaChorda titulus = _ch_de_silva(symbolum->titulus);

    si (   symbolum->profunditas > ZEPHYRUM
        || (symbolum->repositio & REPOSITIO_STATICA) == ZEPHYRUM)
    {
        redde titulus;
    }
    {
            i8 littera[CXXVIII];
        OfficinaChorda plenus;
           i32 caput_s = (d->stirps.mensura < XL)
               ? d->stirps.mensura : XL;
        i32 caput_t = (titulus.mensura < LXXX)
            ? titulus.mensura : LXXX;

        memcpy(littera, d->stirps.datum, (memoriae_index)caput_s);
        littera[caput_s] = (i8)'.';
        memcpy(littera + caput_s + I, titulus.datum,
            (memoriae_index)caput_t);
        plenus.datum    = littera;
        plenus.mensura  = caput_s + I + caput_t;
        redde officina_chorda_transcribere(plenus, d->piscina);
    }
}


/* ==================================================
 * Limina vocationum (M5 B4): typi argumentorum, HFA, signaturae
 * ================================================== */

/* membra fluitantia homogenea (AAPCS64 HFA): basis F32/F64 et
 * numerus membrorum; structura = summa, unio = maximum, acies =
 * elementa x numerus. Campus (bitfield) aut membrum non fluitans
 * -> FALSUM. */
interior b32
_hfa_colligere (
               Demissio* d,
      constans TypusC89* typus,
                    s32* basis,
                    i32* numerus)
{
    typus = _exutus(typus);
    si (typus == NIHIL)
    {
        redde FALSUM;
    }
    commutatio (typus->genus)
    {
        casus TYPUS_C89_PRIMITIVUS:
        {
            s32 mt = _typus_medullae(typus);

            si (   mt != (s32)MEDULLA_TYPUS_F32
                && mt != (s32)MEDULLA_TYPUS_F64)
            {
                redde FALSUM;
            }
            si (*basis != MEDULLA_TYPUS_NIHIL && *basis != mt)
            {
                redde FALSUM;
            }
            *basis    = mt;
            *numerus  = I;
            redde VERUM;
        }
        casus TYPUS_C89_ACIES:
        {
            i32 elementa = ZEPHYRUM;

            si (   typus->datum.acies.numerus <= ZEPHYRUM
                || !_hfa_colligere(d, typus->datum.acies.elementum,
                       basis, &elementa))
            {
                redde FALSUM;
            }
            *numerus = elementa * (i32)typus->datum.acies.numerus;
            redde VERUM;
        }
        casus TYPUS_C89_STRUCTURA:
        casus TYPUS_C89_UNIO:
        {
            i32 summa = ZEPHYRUM;
            i32 k;

            si (   !typus->datum.tag.completa
                || typus->datum.tag.habet_campos
                || typus->datum.tag.numerus_membrorum == ZEPHYRUM)
            {
                redde FALSUM;
            }
            per (k = ZEPHYRUM; k < typus->datum.tag.numerus_membrorum;
                 k++)
            {
                i32 membra = ZEPHYRUM;

                si (!_hfa_colligere(d,
                        typus->datum.tag.membra[k].typus, basis,
                        &membra))
                {
                    redde FALSUM;
                }
                si (typus->genus == TYPUS_C89_STRUCTURA)
                {
                    summa += membra;
                }
                alioquin si (membra > summa)
                {
                    summa = membra;
                }
            }
            *numerus = summa;
            redde VERUM;
        }
        ordinarius:
            redde FALSUM;
    }
}

/* limen typi C: scalaris aut aggregatum (structura/unio valore);
 * typus non scalaris nec aggregatus -> i64 (inscriptio) */
interior MedullaTypusLiminis
_limen_typi (
               Demissio* d,
      constans TypusC89* typus,
                    b32  est_reditus)
{
    MedullaTypusLiminis  limen;
      constans TypusC89* exutus  = _exutus(typus);
                    s32  mt      = _typus_medullae(typus);

    limen.typus                = (mt >= ZEPHYRUM) ? mt
                                                  : MEDULLA_TYPUS_I64;
    limen.magnitudo_octetorum  = ZEPHYRUM;
    limen.hfa_typus            = MEDULLA_TYPUS_NIHIL;
    limen.est_reditus          = FALSUM;
    si (   exutus != NIHIL
        && (exutus->genus == TYPUS_C89_STRUCTURA
            || exutus->genus == TYPUS_C89_UNIO))
    {
        s32 basis    = MEDULLA_TYPUS_NIHIL;
        i32 numerus  = ZEPHYRUM;
        s32 mensura  = _mensura_typi(d, exutus);

        limen.typus                = MEDULLA_TYPUS_AGGREGATUM;
        limen.magnitudo_octetorum  = (mensura > ZEPHYRUM)
            ? (i32)mensura : ZEPHYRUM;
        limen.est_reditus          = est_reditus;
        /* HFA: 1-4 membra, sine pulvillo (magnitudo = membra x
         * basis) */
        si (   _hfa_colligere(d, exutus, &basis, &numerus)
            && numerus >= I && numerus <= IV
            && mensura > ZEPHYRUM
            && (i32)mensura == numerus
                * ((basis == (s32)MEDULLA_TYPUS_F32) ? (i32)IV
                                                      : (i32)VIII))
        {
            limen.hfa_typus = basis;
        }
    }
    redde limen;
}

/* signatura ex typo functionis prototypato (FALSUM si sine
 * prototypo - K&R / implicitum: nulla signatura). Reditus
 * aggregatus = parametrum %reditus primum (C7). */
interior b32
_signaturam_typi (
                Demissio* d,
       constans TypusC89* typus_functionis,
        MedullaSignatura* signatura)
{
      constans TypusC89* reditus;
    MedullaTypusLiminis* limen;
                    i32  k;

    typus_functionis = _exutus(typus_functionis);
    si (   typus_functionis        == NIHIL
        || typus_functionis->genus != TYPUS_C89_FUNCTIO
        || !typus_functionis->datum.functio.est_prototypata)
    {
        redde FALSUM;
    }
    reditus = _exutus(typus_functionis->datum.functio.reditus);
    signatura->est_variadica =
        typus_functionis->datum.functio.est_variadica;
    signatura->typus_reditus = _typus_medullae(reditus);
    signatura->parametra = officina_xar_creare(d->piscina,
        (i32)magnitudo(MedullaTypusLiminis));
    si (signatura->parametra == NIHIL)
    {
        redde FALSUM;
    }
    si (   reditus != NIHIL
        && (reditus->genus == TYPUS_C89_STRUCTURA
            || reditus->genus == TYPUS_C89_UNIO))
    {
        signatura->typus_reditus = MEDULLA_TYPUS_NIHIL;
        limen = (MedullaTypusLiminis*)officina_xar_addere(signatura->parametra);
        si (limen == NIHIL)
        {
            redde FALSUM;
        }
        *limen = _limen_typi(d, reditus, VERUM);
    }
    alioquin si (signatura->typus_reditus < ZEPHYRUM)
    {
        signatura->typus_reditus = MEDULLA_TYPUS_NIHIL;   /* vacuum */
    }
    per (k = ZEPHYRUM;
         k < typus_functionis->datum.functio.numerus_parametrorum;
         k++)
    {
        limen = (MedullaTypusLiminis*)officina_xar_addere(signatura->parametra);
        si (limen == NIHIL)
        {
            redde FALSUM;
        }
        *limen = _limen_typi(d,
            typus_functionis->datum.functio.parametra[k], FALSUM);
    }
    redde VERUM;
}

/* internatio symboli semantici; functio prototypata signaturam
 * accipit (semel - textus eam pro EXTERNIS scribit) */
interior s32
_symbolum_internare (
                      Demissio* d,
    constans SemanticaSymbolum* symbolum)
{
    s32 index = medulla_symbolum_internare(d->modulus,
        _titulum_symboli(d, symbolum));
    constans MedullaSymbolum* medullae;
            MedullaSignatura  signatura;

    si (index < ZEPHYRUM)
    {
        redde index;
    }
    medullae = medulla_symbolum_obtinere(d->modulus, index);
    si (   medullae->signatura < ZEPHYRUM
        && _signaturam_typi(d, symbolum->typus, &signatura))
    {
        (vacuum)medulla_signaturam_ponere(d->modulus, index,
            &signatura);
    }
    redde index;
}

/* limen parametri ultimi additi (aggregata: medulla_parametrum_
 * addere limen scalarem ex typo registri ponit) */
interior vacuum
_limen_parametri_ponere (
               Demissio* d,
    MedullaTypusLiminis  limen)
{
                  i32  n = officina_xar_numerus(d->functio->parametra);
    MedullaParametrum* parametrum;

    si (n == ZEPHYRUM)
    {
        redde;
    }
    parametrum = (MedullaParametrum*)officina_xar_obtinere(
        d->functio->parametra, n - I);
    parametrum->limen = limen;
}

interior b32
_bloccus_vivus (
    constans Demissio* d)
{
    constans MedullaBloccus* bloccus = medulla_bloccum_obtinere(
        d->functio, d->bloccus);

    redde bloccus != NIHIL && !bloccus->terminatus;
}

interior vacuum
_vivum (
    Demissio* d)
{
    si (!_bloccus_vivus(d))
    {
        d->bloccus = _bloccum_novum(d, "insequens");
    }
}

interior b32
_registrum_captum (
    constans Demissio* d,
               OfficinaChorda  titulus)
{
    i32 i;
    i32 m = officina_xar_numerus(d->functio->registra);

    per (i = ZEPHYRUM; i < m; i++)
    {
        constans OfficinaChorda* sedes = (constans OfficinaChorda*)officina_xar_obtinere(
            d->functio->registra, i);

        si (   sedes->mensura == titulus.mensura
            && titulus.mensura > ZEPHYRUM
            && memcmp(sedes->datum, titulus.datum,
                   (memoriae_index)titulus.mensura) == ZEPHYRUM)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior s32
_registrum_unicum (
       Demissio* d,
    SilvaChorda  titulus_silva)
{
    OfficinaChorda titulus = _ch_de_silva(titulus_silva);

    si (   titulus.mensura == ZEPHYRUM
        || !_registrum_captum(d, titulus))
    {
        redde medulla_registrum_novum(d->functio, titulus);
    }
    {
        character littera[LXIV];
           OfficinaChorda alterum;
              i32 scriptum = ZEPHYRUM;
              i32 caput = (titulus.mensura
                  < XL) ? titulus.mensura : XL;
              s32 n;

        memcpy(littera, titulus.datum, (memoriae_index)caput);
        scriptum = caput;
        n = (s32)sprintf(littera + scriptum, "_%d",
            (int)d->numerator);
        d->numerator++;
        alterum.datum    = (i8*)littera;
        alterum.mensura  = scriptum + (i32)n;
        redde medulla_registrum_novum(d->functio,
            officina_chorda_transcribere(alterum, d->piscina));
    }
}

interior s32
_registrum_temporarium (
    Demissio* d)
{
    OfficinaChorda vacua;

    vacua.datum    = NIHIL;
    vacua.mensura  = ZEPHYRUM;
    redde medulla_registrum_novum(d->functio, vacua);
}


/* ==================================================
 * Emissio
 * ================================================== */

interior s32
_em (
               Demissio* d,
    constans SilvaNodus* origo,
                    s32  op,
                    s32  typus,
                    s32  typus_secundus,
                    s32  destinatio,
       MedullaOperandum  a,
       MedullaOperandum  b,
       MedullaOperandum  c)
{
    MedullaInstructio instructio;

    _vivum(d);
    memset(&instructio, ZEPHYRUM, magnitudo(MedullaInstructio));
    instructio.op              = op;
    instructio.typus           = typus;
    instructio.typus_secundus  = typus_secundus;
    instructio.destinatio      = destinatio;
    instructio.extra_index     = -I;
    instructio.a               = a;
    instructio.b               = b;
    instructio.c               = c;
    instructio.origo           = origo;
    (vacuum)medulla_emittere(d->functio, d->bloccus, &instructio);
    redde destinatio;
}

interior vacuum
_sistere (
               Demissio* d,
    constans SilvaNodus* origo,
     constans character* causa)
{
    s32 index = medulla_causam_internare(d->modulus,
        _ch_literis(causa));

    (vacuum)_em(d, origo, MEDULLA_OP_SISTERE, MEDULLA_TYPUS_NIHIL,
        MEDULLA_TYPUS_NIHIL, -I, medulla_op_causa(index),
        medulla_op_nihil(), medulla_op_nihil());
}

interior vacuum
_salire_si_vivus (
    Demissio* d,
         s32  finis)
{
    si (_bloccus_vivus(d))
    {
        (vacuum)_em(d, NIHIL, MEDULLA_OP_SALIRE, MEDULLA_TYPUS_NIHIL,
            MEDULLA_TYPUS_NIHIL, -I, medulla_op_bloccum(finis),
            medulla_op_nihil(), medulla_op_nihil());
    }
}

interior vacuum
_ramus (
    Demissio* d,
    constans SilvaNodus* origo,
    MedullaOperandum
    conditio,
    s32 verum,
    s32 falsum)
{
    (vacuum)_em(d, origo, MEDULLA_OP_RAMUS, MEDULLA_TYPUS_NIHIL,
        MEDULLA_TYPUS_NIHIL, -I, conditio,
        medulla_op_bloccum(verum), medulla_op_bloccum(falsum));
}

/* conditio rami (M5 E15): ramus verbum integrum legit, ergo
 * conditio fluitans per 'inaequalis.fT x, 0.0' in veritatem
 * integram vertitur - -0.0 bitis non nullis in C falsum est */
interior s32
_conditionem (
               Demissio* d,
    constans SilvaNodus* nodus)
{
    s32 mt     = _typus_medullae(_typus_finalis(d, _canonicus(nodus)));
    s32 valor  = _ut_valor(d, nodus);

    si (mt != MEDULLA_TYPUS_F64 && mt != MEDULLA_TYPUS_F32)
    {
        redde valor;
    }
    redde _em(d, nodus, MEDULLA_OP_INAEQUALIS, mt,
        MEDULLA_TYPUS_NIHIL, _registrum_temporarium(d),
        medulla_op_registrum(valor), medulla_op_immediatum_f(0.0),
        medulla_op_nihil());
}

/* movere operandi in registrum novum (typus datur) */
interior s32
_movere (
               Demissio* d,
    constans SilvaNodus* origo,
                    s32  typus,
                    s32  destinatio,
       MedullaOperandum  a)
{
    redde _em(d, origo, MEDULLA_OP_MOVERE,
        (typus >= ZEPHYRUM) ? typus : MEDULLA_TYPUS_S64,
        MEDULLA_TYPUS_NIHIL, destinatio, a, medulla_op_nihil(),
        medulla_op_nihil());
}

/* mensurae typorum medullae (octeti) */
interior s32
_octeti_typi_m (
    s32 typus)
{
    commutatio (typus)
    {
        casus MEDULLA_TYPUS_I8:  redde I;
        casus MEDULLA_TYPUS_S8:  redde I;
        casus MEDULLA_TYPUS_I16: redde II;
        casus MEDULLA_TYPUS_S16: redde II;
        casus MEDULLA_TYPUS_I32: redde IV;
        casus MEDULLA_TYPUS_S32: redde IV;
        casus MEDULLA_TYPUS_F32: redde IV;
        ordinarius:              redde VIII;
    }
}

interior b32
_fluitans_m (
    s32 typus)
{
    redde typus == (s32)MEDULLA_TYPUS_F32
        || typus == (s32)MEDULLA_TYPUS_F64;
}

/* conversio inter typos C annotatos - familia operationum
 * nominatarum; idem aut solum-signum = registrum immotum
 * (typi in operationibus, non in registris) */
interior s32
_conversionem (
    Demissio* d,
    constans SilvaNodus* origo,
    s32
    registrum_valoris,
    constans TypusC89* de,
    constans TypusC89* ad)
{
    s32 mt_de = _typus_medullae(de);
    s32 mt_ad = _typus_medullae(ad);
    s32 op;

    si (mt_de < ZEPHYRUM || mt_ad < ZEPHYRUM)
    {
        redde registrum_valoris;   /* vacuum/aggregatum: immotum */
    }
    si (mt_de == mt_ad)
    {
        redde registrum_valoris;
    }
    si (_fluitans_m(mt_de) && _fluitans_m(mt_ad))
    {
        op = (mt_de == (s32)MEDULLA_TYPUS_F32)
            ? (s32)MEDULLA_OP_DILATARE : (s32)MEDULLA_OP_ARTARE;
    }
    alioquin si (_fluitans_m(mt_de))
    {
        op = MEDULLA_OP_INTEGRARE;
    }
    alioquin si (_fluitans_m(mt_ad))
    {
        op = MEDULLA_OP_FLUITARE;
    }
    alioquin
    {
        s32 o_de = _octeti_typi_m(mt_de);
        s32 o_ad = _octeti_typi_m(mt_ad);

        si (o_de == o_ad)
        {
            redde registrum_valoris;   /* signum solum: octeti idem */
        }
        op = (o_ad > o_de) ? (s32)MEDULLA_OP_EXTENDERE
                           : (s32)MEDULLA_OP_AMPUTARE;
    }
    redde _em(d, origo, op, mt_de, mt_ad, _registrum_temporarium(d),
        medulla_op_registrum(registrum_valoris), medulla_op_nihil(),
        medulla_op_nihil());
}

/* membrum tag per titulum -> offset + typus (forma computata) */
interior b32
_membrum_invenire (
             Demissio*  d,
    constans TypusC89*  typus,
          SilvaChorda   titulus,
                  s32*  offset_fructus,
    constans TypusC89** typus_fructus)
{
    constans TypusC89* exutus = _exutus(typus);
                  i32  i;

    si (   exutus == NIHIL
        || (exutus->genus != TYPUS_C89_STRUCTURA
            && exutus->genus != TYPUS_C89_UNIO)
        || !exutus->datum.tag.completa)
    {
        redde FALSUM;
    }
    si (_mensura_typi(d, exutus) < ZEPHYRUM)
    {
        redde FALSUM;   /* forma incomputabilis */
    }
    per (i = ZEPHYRUM; i < (i32)exutus->datum.tag.numerus_membrorum;
         i++)
    {
        constans TypusC89Membrum* membrum =
            &exutus->datum.tag.membra[i];

        si (   membrum->titulus.mensura == titulus.mensura
            && titulus.mensura > ZEPHYRUM
            && memcmp(membrum->titulus.datum, titulus.datum,
                   (memoriae_index)titulus.mensura) == ZEPHYRUM)
        {
            *offset_fructus  = (s32)membrum->offset;
            *typus_fructus   = membrum->typus;
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior b32
_est_aggregatum (
    constans TypusC89* typus)
{
    constans TypusC89* exutus = _exutus(typus);

    redde exutus != NIHIL
        && (exutus->genus == TYPUS_C89_STRUCTURA
            || exutus->genus == TYPUS_C89_UNIO);
}


/* ==================================================
 * Sedes symbolorum
 * ================================================== */

interior DemissioSedes*
_sedem_symboli (
             constans Demissio* d,
    constans SemanticaSymbolum* symbolum)
{
    redde (DemissioSedes*)_tabulam_invenire(d->sedes,
        (constans vacuum*)symbolum);
}

interior DemissioSedes*
_sedem_creare (
                      Demissio* d,
    constans SemanticaSymbolum* symbolum,
                           s32  index_registri,
                           b32  est_arca)
{
    DemissioSedes* sedes = (DemissioSedes*)officina_piscina_allocare(
        d->piscina, (memoriae_index)magnitudo(DemissioSedes));

    si (sedes == NIHIL)
    {
        redde NIHIL;
    }
    sedes->symbolum              = symbolum;
    sedes->index_registri        = index_registri;
    sedes->est_arca              = est_arca;
    sedes->index_symboli_moduli  = -I;
    _tabulam_ponere(d, d->sedes, (constans vacuum*)symbolum,
        (vacuum*)sedes);
    redde sedes;
}


/* ==================================================
 * Data statica (M1b C): imagines + relocationes.
 * Relocatio ADDITIVA: locellus = inscriptio symboli + octeti
 * priores (addendum in imagine).
 * ================================================== */

/* mensura completa: acies incompleta (x[] = ...) ab initiatore
 * completur - parca semanticae "initiatores non probantur"
 * (inventum fusoris: hic_manens i8 lit[] = "...") */
interior s32
_mensura_completa (
               Demissio* d,
      constans TypusC89* typus,
    constans SilvaNodus* initiator)
{
    constans TypusC89* exutus   = _exutus(typus);
                  s32  mensura  = _mensura_typi(d, typus);

    si (   mensura > ZEPHYRUM || exutus == NIHIL
        || exutus->genus               != TYPUS_C89_ACIES
        || exutus->datum.acies.numerus >= ZEPHYRUM
        || initiator                   == NIHIL)
    {
        redde mensura;
    }
    initiator = _canonicus(initiator);
    {
        s32 mensura_elementi = _mensura_typi(d,
            exutus->datum.acies.elementum);

        si (mensura_elementi <= ZEPHYRUM || initiator == NIHIL)
        {
            redde -I;
        }
        si (initiator->genus == (s32)SILVA_C89_GENUS_FOLIUM_CHORDA)
        {
            SilvaChorda octeti;

            si (   d->officina_piscina_silvae == NIHIL
                || !silva_c89_chorda_decodere(d->officina_piscina_silvae,
                       initiator, &octeti))
            {
                redde -I;
            }
            redde ((s32)octeti.mensura + I) * mensura_elementi;
        }
        si (initiator->genus == (s32)SILVA_C89_GENUS_CONGERIES)
        {
            SilvaValor elementa = silva_c89_congeries_elementa(
                initiator);
            i32 i;
            i32 m        = (i32)silva_valor_lista_numerus(elementa);
            s32 numerus  = ZEPHYRUM;

            per (i = ZEPHYRUM; i < m; i++)
            {
                SilvaValor* v = silva_valor_lista_obtinere(elementa,
                    (unsigned int)i);

                si (v != NIHIL && v->genus == SILVA_VALOR_NODUS)
                {
                    numerus++;
                }
            }
            si (numerus == ZEPHYRUM)
            {
                redde -I;
            }
            redde numerus * mensura_elementi;
        }
    }
    redde -I;
}

/* ordinatio (acies incompleta: elementi) */
interior s32
_ordinatio_typi (
             Demissio* d,
    constans TypusC89* typus)
{
    constans TypusC89* exutus = _exutus(typus);

    si (exutus == NIHIL)
    {
        redde I;
    }
    si (   exutus->genus == TYPUS_C89_ACIES
        && exutus->datum.acies.numerus < ZEPHYRUM)
    {
        exutus = _exutus(exutus->datum.acies.elementum);
        si (exutus == NIHIL)
        {
            redde I;
        }
    }
    si (_mensura_typi(d, exutus) <= ZEPHYRUM)
    {
        redde I;
    }
    redde (s32)exutus->ordinatio;
}

/* nota sine contextu functionis: causa internata = signum
 * classificatum moduli (fusor eas numerat) */
interior vacuum
_notare (
               Demissio* d,
    constans SilvaNodus* nodus,
     constans character* causa)
{
    si (d->functio != NIHIL)
    {
        _sistere(d, nodus, causa);
    }
    alioquin
    {
        (vacuum)medulla_causam_internare(d->modulus,
            _ch_literis(causa));
    }
}

/* M5b II.1: imago statica incompleta numquam TACITE legitur.
 * Symbolum globale cuius initiator aestimari nequit hic notatur;
 * omnis usus posterior in eodem modulo sistit nominans. (Usus ANTE
 * definitionem initiatam - declaratio tentativa prior - et usus ex
 * alio modulo hic non capiuntur: vide worklog.) */
interior vacuum
_mancum_notare (
                      Demissio* d,
    constans SemanticaSymbolum* symbolum)
{
    si (d->manca == NIHIL)
    {
        d->manca = officina_tabula_dispersa_creare_chorda(d->piscina, LXIV);
    }
    si (d->manca != NIHIL)
    {
        _tabulam_ponere(d, d->manca, (constans vacuum*)symbolum,
            _sine_constante((constans vacuum*)symbolum));
    }
}

/* VERUM si symbolum mancum est (sistere iam emissum) */
interior b32
_mancum_sistere (
                      Demissio* d,
           constans SilvaNodus* nodus,
    constans SemanticaSymbolum* symbolum)
{
    constans character* praefixum =
        "datum initiatore inaestimabili: ";
        memoriae_index  mp = strlen(praefixum);
                OfficinaChorda  titulus;
             character* causa;

    si (   d->manca == NIHIL
        || _tabulam_invenire(d->manca, (constans vacuum*)symbolum)
            == NIHIL)
    {
        redde FALSUM;
    }
    titulus  = _ch_de_silva(symbolum->titulus);
    causa    = (character*)officina_piscina_allocare(d->piscina,
        mp + (memoriae_index)titulus.mensura + I);
    si (causa == NIHIL)
    {
        _sistere(d, nodus, "datum initiatore inaestimabili");
        redde VERUM;
    }
    memcpy(causa, praefixum, mp);
    memcpy(causa + mp, titulus.datum,
        (memoriae_index)titulus.mensura);
    causa[mp + (memoriae_index)titulus.mensura] = '\0';
    _sistere(d, nodus, causa);
    redde VERUM;
}

interior MedullaDatum*
_datum_moduli (
    constans Demissio* d,
                  s32  index_symboli)
{
    constans MedullaSymbolum* symbolum = medulla_symbolum_obtinere(
        d->modulus, index_symboli);
    MedullaDatum** locus_dati;

    si (   symbolum        == NIHIL
        || symbolum->genus != (s32)MEDULLA_SYMBOLUM_DATUM)
    {
        redde NIHIL;
    }
    locus_dati = (MedullaDatum**)officina_xar_obtinere_s(d->modulus->data,
        symbolum->index);
    redde (locus_dati != NIHIL) ? *locus_dati : NIHIL;
}

interior MedullaDatum*
_datum_invenire_aut_creare (
    Demissio* d,
      OfficinaChorda  titulus,
         s32  mensura,
         s32  ordinatio)
{
    s32 index_symboli = medulla_symbolum_internare(d->modulus,
        titulus);
    constans MedullaSymbolum* symbolum;

    si (index_symboli < ZEPHYRUM)
    {
        redde NIHIL;
    }
    symbolum = medulla_symbolum_obtinere(d->modulus, index_symboli);
    si (symbolum->genus == (s32)MEDULLA_SYMBOLUM_DATUM)
    {
        redde _datum_moduli(d, index_symboli);
    }
    si (symbolum->genus != (s32)MEDULLA_SYMBOLUM_EXTERNUM)
    {
        redde NIHIL;   /* functio eodem titulo */
    }
    redde medulla_datum_creare(d->modulus, titulus, (i32)mensura,
        (i32)ordinatio);
}

/* data anonyma per se privata moduli sunt -> praefixum stirpis
 * semper ($stirps.chorda_N; inventum M2a: sine eo chorda_0 in
 * omnibus modulis collidit) */
interior OfficinaChorda
_titulum_dati (
              Demissio* d,
    constans character* basis)
{
    character littera[CXXVIII];
       OfficinaChorda temporarium;
          s32 longitudo = (s32)sprintf(littera, "%.*s.%s_%d",
              (int)((d->stirps.mensura < XL) ? d->stirps.mensura : XL),
              (constans character*)d->stirps.datum, basis,
              (int)d->numerator_datorum);

    d->numerator_datorum++;
    temporarium.datum    = (i8*)littera;
    temporarium.mensura  = (i32)longitudo;
    redde officina_chorda_transcribere(temporarium, d->piscina);
}

/* chorda litteralis -> datum anonymum (octeti decodati + NUL;
 * mensura data si maior). -I in errore. */
interior s32
_datum_chordae_mensurae (
               Demissio* d,
    constans SilvaNodus* nodus,
                    s32  mensura_data)
{
     SilvaChorda  octeti;
          OfficinaChorda  titulus;
    MedullaDatum* datum;
             s32  mensura;
          OfficinaChorda  visus;

    si (   d->officina_piscina_silvae == NIHIL
        || !silva_c89_chorda_decodere(d->officina_piscina_silvae, nodus,
               &octeti))
    {
        redde -I;
    }
    mensura = (mensura_data > (s32)octeti.mensura)
        ? mensura_data : (s32)octeti.mensura + I;   /* + NUL */
    titulus = _titulum_dati(d, "chorda");
    datum = medulla_datum_creare(d->modulus, titulus, (i32)mensura,
        I);
    si (datum == NIHIL)
    {
        redde -I;
    }
    visus.datum    = octeti.datum;
    visus.mensura  = octeti.mensura;
    si (visus.mensura > ZEPHYRUM)
    {
        (vacuum)medulla_datum_scribere(datum, ZEPHYRUM, visus.datum,
            visus.mensura);
    }
    redde medulla_symbolum_internare(d->modulus, titulus);
}

interior s32
_datum_chordae (
               Demissio* d,
    constans SilvaNodus* nodus)
{
    redde _datum_chordae_mensurae(d, nodus, ZEPHYRUM);
}

/* locus staticus: identificator globalis / functio, cum catena
 * accessus/subscriptionis constantis -> symbolum + addendum */
interior b32
_locum_staticum (
               Demissio* d,
    constans SilvaNodus* nodus,
                    s32* symbolum_fructus,
                    s64* addendum_fructus)
{
    nodus = _canonicus(nodus);
    si (nodus == NIHIL)
    {
        redde FALSUM;
    }
    si (nodus->genus == (s32)SILVA_C89_GENUS_PARENTHESIS)
    {
        SilvaValor v = silva_c89_parenthesis_internum(nodus);

        redde v.genus == SILVA_VALOR_NODUS
            && _locum_staticum(d, v.datum.nodus, symbolum_fructus,
                   addendum_fructus);
    }
    si (nodus->genus == (s32)SILVA_C89_GENUS_FOLIUM_IDENTIFICATOR)
    {
        constans SemanticaSymbolum* symbolum =
            silva_c89_symbolum_nodi(d->sem, nodus);

        si (symbolum == NIHIL)
        {
            redde FALSUM;
        }
        si (symbolum->profunditas > ZEPHYRUM)
        {
            /* staticum LOCALE iam demissum constans inscriptionis
             * est (datum moduli proprium habet, M5b II.1); locale
             * automaticum numquam */
            DemissioSedes* sedes = (d->sedes != NIHIL)
                ? (DemissioSedes*)_tabulam_invenire(d->sedes,
                      (constans vacuum*)symbolum)
                : NIHIL;

            si (   sedes == NIHIL
                || sedes->index_symboli_moduli < ZEPHYRUM)
            {
                redde FALSUM;
            }
            *symbolum_fructus = sedes->index_symboli_moduli;
            *addendum_fructus = 0;
            redde VERUM;
        }
        *symbolum_fructus = _symbolum_internare(d, symbolum);
        *addendum_fructus = 0;
        redde *symbolum_fructus >= ZEPHYRUM;
    }
    si (nodus->genus == (s32)SILVA_C89_GENUS_ACCESSUS)
    {
         SilvaValor basis_v = silva_c89_accessus_basis(nodus);
        SilvaChorda operator = _tok_textus(
            silva_c89_accessus_tok_operator(nodus));
        SilvaChorda titulus = _tok_textus(
            silva_c89_accessus_tok_titulus(nodus));
                      s32  offset        = ZEPHYRUM;
        constans TypusC89* typus_membri  = NIHIL;

        si (   basis_v.genus != SILVA_VALOR_NODUS
            || !_op_est(operator, "."))
        {
            redde FALSUM;
        }
        si (!_locum_staticum(d, basis_v.datum.nodus,
                symbolum_fructus, addendum_fructus))
        {
            redde FALSUM;
        }
        si (!_membrum_invenire(d, silva_c89_typus_expressionis(
                d->sem, _canonicus(basis_v.datum.nodus)), titulus,
                &offset, &typus_membri))
        {
            redde FALSUM;
        }
        *addendum_fructus += (s64)offset;
        redde VERUM;
    }
    si (nodus->genus == (s32)SILVA_C89_GENUS_SUBSCRIPTIO)
    {
        SilvaValor basis_v  = silva_c89_subscriptio_basis(nodus);
        SilvaValor index_v  = silva_c89_subscriptio_index(nodus);
               s64 index    = 0;
               s32 mensura;

        si (   basis_v.genus != SILVA_VALOR_NODUS
            || index_v.genus != SILVA_VALOR_NODUS
            || !silva_c89_constans_aestimare(d->sem,
                   index_v.datum.nodus, &index))
        {
            redde FALSUM;
        }
        si (!_locum_staticum(d, basis_v.datum.nodus,
                symbolum_fructus, addendum_fructus))
        {
            redde FALSUM;
        }
        mensura = _mensura_elementi_monstratoris(d,
            _typus_finalis(d, _canonicus(basis_v.datum.nodus)));
        si (mensura <= ZEPHYRUM)
        {
            redde FALSUM;
        }
        *addendum_fructus += index * (s64)mensura;
        redde VERUM;
    }
    redde FALSUM;
}

/* constans inscriptionis pro imagine statica: &..., functio,
 * acies (lapsus), chorda litteralis */
interior b32
_inscriptio_statica (
               Demissio* d,
    constans SilvaNodus* nodus,
                    s32* symbolum_fructus,
                    s64* addendum_fructus)
{
    nodus = _canonicus(nodus);
    si (nodus == NIHIL)
    {
        redde FALSUM;
    }
    si (nodus->genus == (s32)SILVA_C89_GENUS_PARENTHESIS)
    {
        SilvaValor v = silva_c89_parenthesis_internum(nodus);

        redde v.genus == SILVA_VALOR_NODUS
            && _inscriptio_statica(d, v.datum.nodus,
                   symbolum_fructus, addendum_fructus);
    }
    si (nodus->genus == (s32)SILVA_C89_GENUS_CONVERSIO)
    {
        SilvaValor v = silva_c89_conversio_internum(nodus);

        redde v.genus == SILVA_VALOR_NODUS
            && _inscriptio_statica(d, v.datum.nodus,
                   symbolum_fructus, addendum_fructus);
    }
    si (nodus->genus == (s32)SILVA_C89_GENUS_FOLIUM_CHORDA)
    {
        s32 index_symboli = _datum_chordae(d, nodus);

        si (index_symboli < ZEPHYRUM)
        {
            redde FALSUM;
        }
        *symbolum_fructus = index_symboli;
        *addendum_fructus = 0;
        redde VERUM;
    }
    si (nodus->genus == (s32)SILVA_C89_GENUS_UNARIUM)
    {
        SilvaChorda operator = _tok_textus(
            silva_c89_unarium_tok_operator(nodus));
        SilvaValor v = silva_c89_unarium_internum(nodus);

        redde _op_est(operator, "&")
            && v.genus == SILVA_VALOR_NODUS
            && _locum_staticum(d, v.datum.nodus, symbolum_fructus,
                   addendum_fructus);
    }
    /* inscriptio plus aut minus integer constans (M5b II.1):
     * 'octeti + 3', '5 + octeti', 'octeti + 7 - 1' - addendum per
     * magnitudinem elementi scalatur */
    si (nodus->genus == (s32)SILVA_C89_GENUS_BINARIUM)
    {
        SilvaChorda operator = _tok_textus(
            silva_c89_binarium_tok_operator(nodus));
                 SilvaValor s_v =
                     silva_c89_binarium_sinister(nodus);
                 SilvaValor d_v =
                     silva_c89_binarium_dexter(nodus);
                        b32  minus          = _op_est(operator, "-");
                        s64  integer_valor  = 0;
        constans SilvaNodus* basis;
        constans SilvaNodus* addendus;
                        s32  mensura;

        si (   (!minus && !_op_est(operator, "+"))
            || s_v.genus != SILVA_VALOR_NODUS
            || d_v.genus != SILVA_VALOR_NODUS)
        {
            redde FALSUM;
        }
        basis     = s_v.datum.nodus;
        addendus  = d_v.datum.nodus;
        /* 'integer + inscriptio' (numquam 'integer - inscriptio') */
        si (   !minus
            && silva_c89_constans_aestimare(d->sem, basis,
                   &integer_valor))
        {
            basis     = d_v.datum.nodus;
            addendus  = s_v.datum.nodus;
        }
        si (   !silva_c89_constans_aestimare(d->sem, addendus,
                   &integer_valor)
            || !_inscriptio_statica(d, basis, symbolum_fructus,
                   addendum_fructus))
        {
            redde FALSUM;
        }
        mensura = _mensura_elementi_monstratoris(d,
            _typus_finalis(d, _canonicus(basis)));
        si (mensura <= ZEPHYRUM)
        {
            redde FALSUM;
        }
        *addendum_fructus += (minus ? -integer_valor : integer_valor)
            * (s64)mensura;
        redde VERUM;
    }
    /* identificator functionis / aciei (lapsus) */
    redde _locum_staticum(d, nodus, symbolum_fructus,
        addendum_fructus);
}

/* estne expressio monstrator NULLUS constans ('(T*)0', involucris
 * exutis)? */
interior b32
_basis_nulla (
               Demissio* d,
    constans SilvaNodus* nodus)
{
    s64 valor   = I;
    s32 custos  = ZEPHYRUM;

    dum (nodus != NIHIL && custos < XVI)
    {
        custos++;
        nodus = _canonicus(nodus);
        si (nodus->genus == (s32)SILVA_C89_GENUS_CONVERSIO)
        {
            SilvaValor v = silva_c89_conversio_internum(nodus);

            nodus = (v.genus == SILVA_VALOR_NODUS)
                ? v.datum.nodus : NIHIL;
            perge;
        }
        si (nodus->genus == (s32)SILVA_C89_GENUS_PARENTHESIS)
        {
            SilvaValor v = silva_c89_parenthesis_internum(nodus);

            nodus = (v.genus == SILVA_VALOR_NODUS)
                ? v.datum.nodus : NIHIL;
            perge;
        }
        frange;
    }
    redde nodus != NIHIL
        && silva_c89_constans_aestimare(d->sem, nodus, &valor)
        && valor == 0;
}

/* via membri super basim nullam: '((T*)0)->m', '.n', '[k]' - offset
 * a basi (forma offsetof, M5b II.1) */
interior b32
_via_nulla (
               Demissio* d,
    constans SilvaNodus* nodus,
                    s64* offset_fructus)
{
    nodus = _canonicus(nodus);
    si (nodus == NIHIL)
    {
        redde FALSUM;
    }
    si (nodus->genus == (s32)SILVA_C89_GENUS_PARENTHESIS)
    {
        SilvaValor v = silva_c89_parenthesis_internum(nodus);

        redde v.genus == SILVA_VALOR_NODUS
            && _via_nulla(d, v.datum.nodus, offset_fructus);
    }
    si (nodus->genus == (s32)SILVA_C89_GENUS_ACCESSUS)
    {
         SilvaValor basis_v = silva_c89_accessus_basis(nodus);
        SilvaChorda operator = _tok_textus(
            silva_c89_accessus_tok_operator(nodus));
        SilvaChorda titulus = _tok_textus(
            silva_c89_accessus_tok_titulus(nodus));
        constans TypusC89* typus_basis;
        constans TypusC89* typus_membri  = NIHIL;
                      s32  offset        = ZEPHYRUM;

        si (basis_v.genus != SILVA_VALOR_NODUS)
        {
            redde FALSUM;
        }
        typus_basis = silva_c89_typus_expressionis(d->sem,
            _canonicus(basis_v.datum.nodus));
        si (_op_est(operator, "."))
        {
            si (!_via_nulla(d, basis_v.datum.nodus, offset_fructus))
            {
                redde FALSUM;
            }
        }
        alioquin
        {
            constans TypusC89* exutus = _exutus(typus_basis);

            si (   exutus        == NIHIL
                || exutus->genus != TYPUS_C89_MONSTRATOR
                || !_basis_nulla(d, basis_v.datum.nodus))
            {
                redde FALSUM;
            }
            typus_basis      = exutus->datum.monstrator.internum;
            *offset_fructus  = 0;
        }
        si (!_membrum_invenire(d, typus_basis, titulus, &offset,
                &typus_membri))
        {
            redde FALSUM;
        }
        *offset_fructus += (s64)offset;
        redde VERUM;
    }
    si (nodus->genus == (s32)SILVA_C89_GENUS_SUBSCRIPTIO)
    {
        SilvaValor basis_v  = silva_c89_subscriptio_basis(nodus);
        SilvaValor index_v  = silva_c89_subscriptio_index(nodus);
               s64 index    = 0;
               s32 mensura;

        si (   basis_v.genus != SILVA_VALOR_NODUS
            || index_v.genus != SILVA_VALOR_NODUS
            || !silva_c89_constans_aestimare(d->sem,
                   index_v.datum.nodus, &index)
            || !_via_nulla(d, basis_v.datum.nodus, offset_fructus))
        {
            redde FALSUM;
        }
        mensura = _mensura_elementi_monstratoris(d,
            silva_c89_typus_expressionis(d->sem,
                _canonicus(basis_v.datum.nodus)));
        si (mensura <= ZEPHYRUM)
        {
            redde FALSUM;
        }
        *offset_fructus += index * (s64)mensura;
        redde VERUM;
    }
    redde FALSUM;
}

/* forma offsetof tota: [conversiones] & via_nulla -> integer */
interior b32
_locus_nullus (
               Demissio* d,
    constans SilvaNodus* nodus,
                    s64* valor_fructus)
{
    s32 custos = ZEPHYRUM;

    dum (nodus != NIHIL && custos < XVI)
    {
        custos++;
        nodus = _canonicus(nodus);
        si (nodus->genus == (s32)SILVA_C89_GENUS_CONVERSIO)
        {
            SilvaValor v = silva_c89_conversio_internum(nodus);

            nodus = (v.genus == SILVA_VALOR_NODUS)
                ? v.datum.nodus : NIHIL;
            perge;
        }
        si (nodus->genus == (s32)SILVA_C89_GENUS_PARENTHESIS)
        {
            SilvaValor v = silva_c89_parenthesis_internum(nodus);

            nodus = (v.genus == SILVA_VALOR_NODUS)
                ? v.datum.nodus : NIHIL;
            perge;
        }
        frange;
    }
    si (   nodus        != NIHIL
        && nodus->genus == (s32)SILVA_C89_GENUS_UNARIUM)
    {
        SilvaChorda operator = _tok_textus(
            silva_c89_unarium_tok_operator(nodus));
         SilvaValor v = silva_c89_unarium_internum(nodus);

        redde _op_est(operator, "&")
            && v.genus == SILVA_VALOR_NODUS
            && _via_nulla(d, v.datum.nodus, valor_fructus);
    }
    redde FALSUM;
}

/* imaginem staticam scribere (recursiva); FALSUM = inaestimabilis
 * (vocans notat) */
interior b32
_imaginem_scribere (
               Demissio* d,
           MedullaDatum* datum,
                    s32  offset,
      constans TypusC89* typus,
    constans SilvaNodus* initiator)
{
    constans TypusC89* exutus = _exutus(typus);

    initiator = _canonicus(initiator);
    si (exutus == NIHIL || initiator == NIHIL)
    {
        redde FALSUM;
    }
    si (initiator->genus == (s32)SILVA_C89_GENUS_CONGERIES)
    {
        SilvaValor elementa = silva_c89_congeries_elementa(
            initiator);
        i32 i;
        i32 m     = (i32)silva_valor_lista_numerus(elementa);
        s32 a     = ZEPHYRUM;
        b32 bene  = VERUM;

        per (i = ZEPHYRUM; i < m; i++)
        {
            SilvaValor* v = silva_valor_lista_obtinere(elementa,
                (unsigned int)i);
            constans TypusC89* finis            = NIHIL;
                          s32  offset_elementi  = offset;

            si (v == NIHIL || v->genus != SILVA_VALOR_NODUS)
            {
                perge;
            }
            si (exutus->genus == TYPUS_C89_ACIES)
            {
                s32 mensura = _mensura_typi(d,
                    exutus->datum.acies.elementum);

                si (mensura <= ZEPHYRUM)
                {
                    redde FALSUM;
                }
                finis            = exutus->datum.acies.elementum;
                offset_elementi  = offset + a * mensura;
            }
            alioquin si (exutus->genus == TYPUS_C89_STRUCTURA)
            {
                si (   _mensura_typi(d, exutus) < ZEPHYRUM
                    || a >= (s32)exutus->datum.tag.numerus_membrorum)
                {
                    redde FALSUM;
                }
                finis = exutus->datum.tag.membra[a].typus;
                offset_elementi = offset
                    + (s32)exutus->datum.tag.membra[a].offset;
            }
            alioquin si (exutus->genus == TYPUS_C89_UNIO)
            {
                si (a > ZEPHYRUM)
                {
                    frange;   /* membrum primum solum */
                }
                si (   _mensura_typi(d, exutus) < ZEPHYRUM
                    || exutus->datum.tag.numerus_membrorum
                        == ZEPHYRUM)
                {
                    redde FALSUM;
                }
                finis = exutus->datum.tag.membra[ZEPHYRUM].typus;
            }
            alioquin
            {
                finis = exutus;   /* scalaris uncis vestitus */
            }
            si (!_imaginem_scribere(d, datum, offset_elementi,
                    finis, v->datum.nodus))
            {
                bene = FALSUM;
            }
            a++;
        }
        redde bene;
    }
    /* chorda in aciem characterum */
    si (   initiator->genus == (s32)SILVA_C89_GENUS_FOLIUM_CHORDA
        && exutus->genus    == TYPUS_C89_ACIES)
    {
        SilvaChorda octeti;

        si (   d->officina_piscina_silvae == NIHIL
            || !silva_c89_chorda_decodere(d->officina_piscina_silvae,
                   initiator, &octeti))
        {
            redde FALSUM;
        }
        si (octeti.mensura > ZEPHYRUM)
        {
            redde medulla_datum_scribere(datum, (i32)offset,
                octeti.datum, octeti.mensura);
        }
        redde VERUM;
    }
    /* folium scalare */
    {
        s32 mt       = _typus_medullae(exutus);
        s32 mensura  = _mensura_typi(d, exutus);
         i8 octeti[VIII];
        s64 valor = 0;

        si (   mt < ZEPHYRUM || mensura <= ZEPHYRUM
            || mensura > VIII)
        {
            redde FALSUM;
        }
        si (_fluitans_m(mt))
        {
            f64 fluitans_valor = 0.0;

            si (!_fluitantem_aestimare(d, initiator,
                    &fluitans_valor))
            {
                redde FALSUM;
            }
            si (mt == (s32)MEDULLA_TYPUS_F32)
            {
                unio { f32 v; i8 o[IV]; } u;

                u.v = (f32)fluitans_valor;
                memcpy(octeti, u.o, IV);
            }
            alioquin
            {
                unio { f64 v; i8 o[VIII]; } u;

                u.v = fluitans_valor;
                memcpy(octeti, u.o, VIII);
            }
            redde medulla_datum_scribere(datum, (i32)offset, octeti,
                (i32)mensura);
        }
        si (silva_c89_constans_aestimare(d->sem, initiator, &valor))
        {
            _octetos_integri(valor, octeti, mensura);
            redde medulla_datum_scribere(datum, (i32)offset, octeti,
                (i32)mensura);
        }
        /* forma offsetof: integer purus, sine relocatione */
        si (_locus_nullus(d, initiator, &valor))
        {
            _octetos_integri(valor, octeti, mensura);
            redde medulla_datum_scribere(datum, (i32)offset, octeti,
                (i32)mensura);
        }
        /* constans inscriptionis (relocatio additiva) */
        si (   exutus->genus == TYPUS_C89_MONSTRATOR
            || mensura       == VIII)
        {
            s32 index_symboli  = -I;
            s64 addendum       = 0;

            si (_inscriptio_statica(d, initiator, &index_symboli,
                    &addendum))
            {
                _octetos_integri(addendum, octeti, VIII);
                (vacuum)medulla_datum_scribere(datum, (i32)offset,
                    octeti, VIII);
                redde medulla_relocationem_addere(datum,
                    (i32)offset, index_symboli);
            }
        }
        /* constans nulla monstratoris: NULL = ((void*)0) - aestimator
         * publicus conversiones non-integrales recusat (inventum
         * fusoris, 46 moduli). Involucra exuta, nucleus aestimatur. */
        {
            constans SilvaNodus* nucleus  = initiator;
                            s32  custos   = ZEPHYRUM;

            dum (nucleus != NIHIL && custos < XVI)
            {
                custos++;
                nucleus = _canonicus(nucleus);
                si (nucleus->genus == (s32)SILVA_C89_GENUS_CONVERSIO)
                {
                    SilvaValor v = silva_c89_conversio_internum(
                        nucleus);

                    nucleus = (v.genus == SILVA_VALOR_NODUS)
                        ? v.datum.nodus : NIHIL;
                    perge;
                }
                si (nucleus->genus
                    == (s32)SILVA_C89_GENUS_PARENTHESIS)
                {
                    SilvaValor v = silva_c89_parenthesis_internum(
                        nucleus);

                    nucleus = (v.genus == SILVA_VALOR_NODUS)
                        ? v.datum.nodus : NIHIL;
                    perge;
                }
                frange;
            }
            si (   nucleus != NIHIL
                && silva_c89_constans_aestimare(d->sem, nucleus,
                       &valor))
            {
                _octetos_integri(valor, octeti, mensura);
                redde medulla_datum_scribere(datum, (i32)offset,
                    octeti, (i32)mensura);
            }
        }
        redde FALSUM;
    }
}

/* probatio puritatis: initiator totus statice aestimabilis? (sine
 * effectibus - chordae aestimabiles censentur) */
interior b32
_constans_est (
               Demissio* d,
      constans TypusC89* typus,
    constans SilvaNodus* initiator)
{
    constans TypusC89* exutus = _exutus(typus);

    initiator = _canonicus(initiator);
    si (exutus == NIHIL || initiator == NIHIL)
    {
        redde FALSUM;
    }
    si (initiator->genus == (s32)SILVA_C89_GENUS_CONGERIES)
    {
        SilvaValor elementa = silva_c89_congeries_elementa(
            initiator);
        i32 i;
        i32 m = (i32)silva_valor_lista_numerus(elementa);
        s32 a = ZEPHYRUM;

        per (i = ZEPHYRUM; i < m; i++)
        {
            SilvaValor* v = silva_valor_lista_obtinere(elementa,
                (unsigned int)i);
            constans TypusC89* finis = NIHIL;

            si (v == NIHIL || v->genus != SILVA_VALOR_NODUS)
            {
                perge;
            }
            si (exutus->genus == TYPUS_C89_ACIES)
            {
                finis = exutus->datum.acies.elementum;
            }
            alioquin si (exutus->genus == TYPUS_C89_STRUCTURA)
            {
                si (   _mensura_typi(d, exutus) < ZEPHYRUM
                    || a >= (s32)exutus->datum.tag.numerus_membrorum)
                {
                    redde FALSUM;
                }
                finis = exutus->datum.tag.membra[a].typus;
            }
            alioquin si (exutus->genus == TYPUS_C89_UNIO)
            {
                si (a > ZEPHYRUM)
                {
                    frange;
                }
                si (exutus->datum.tag.numerus_membrorum == ZEPHYRUM)
                {
                    redde FALSUM;
                }
                finis = exutus->datum.tag.membra[ZEPHYRUM].typus;
            }
            alioquin
            {
                finis = exutus;
            }
            si (!_constans_est(d, finis, v->datum.nodus))
            {
                redde FALSUM;
            }
            a++;
        }
        redde VERUM;
    }
    si (initiator->genus == (s32)SILVA_C89_GENUS_FOLIUM_CHORDA)
    {
        redde VERUM;
    }
    {
        s32 mt              = _typus_medullae(exutus);
        s64 valor           = 0;
        f64 fluitans_valor  = 0.0;

        si (mt < ZEPHYRUM)
        {
            redde FALSUM;
        }
        si (_fluitans_m(mt))
        {
            redde _fluitantem_aestimare(d, initiator,
                &fluitans_valor);
        }
        si (silva_c89_constans_aestimare(d->sem, initiator, &valor))
        {
            redde VERUM;
        }
        /* &globalis, functio, chorda - resolutio sine creatione
         * TANTUM per probationem locorum: identificator/&-catena
         * (chordae supra iam VERUM) */
        si (exutus->genus == TYPUS_C89_MONSTRATOR)
        {
            constans SilvaNodus* probandus = initiator;

            si (probandus->genus == (s32)SILVA_C89_GENUS_UNARIUM)
            {
                SilvaValor v = silva_c89_unarium_internum(
                    probandus);

                si (   _op_est(_tok_textus(
                        silva_c89_unarium_tok_operator(probandus)),
                        "&")
                    && v.genus == SILVA_VALOR_NODUS)
                {
                    s32 ignotum_s = -I;
                    s64 ignotum_a = 0;

                    redde _locum_staticum(d, v.datum.nodus,
                        &ignotum_s, &ignotum_a);
                }
                redde FALSUM;
            }
            {
                s32 ignotum_s = -I;
                s64 ignotum_a = 0;

                redde _locum_staticum(d, probandus, &ignotum_s,
                    &ignotum_a);
            }
        }
        redde FALSUM;
    }
}


/* ==================================================
 * Expressiones
 * ================================================== */

/* valor naturalis identificatoris (ante conversionem nodi) */
interior s32
_identificatorem (
               Demissio* d,
    constans SilvaNodus* nodus)
{
    constans SemanticaSymbolum* symbolum = silva_c89_symbolum_nodi(
        d->sem, nodus);
    constans TypusC89* naturalis = silva_c89_typus_expressionis(
        d->sem, nodus);
    DemissioSedes* sedes;

    si (symbolum == NIHIL)
    {
        _sistere(d, nodus, "identificator sine symbolo");
        redde _registrum_temporarium(d);
    }
    si (symbolum->genus == (int)SYMBOLUM_CONSTANS)
    {
        redde _movere(d, nodus, MEDULLA_TYPUS_S32,
            _registrum_temporarium(d),
            medulla_op_immediatum((s64)symbolum->valor));
    }
    sedes = _sedem_symboli(d, symbolum);
    si (sedes != NIHIL && sedes->index_symboli_moduli >= ZEPHYRUM)
    {
        /* staticum locale: datum moduli */
        s32 inscriptio = _em(d, nodus, MEDULLA_OP_LOCUS,
            MEDULLA_TYPUS_NIHIL, MEDULLA_TYPUS_NIHIL,
            _registrum_temporarium(d),
            medulla_op_symbolum(sedes->index_symboli_moduli),
            medulla_op_nihil(), medulla_op_nihil());
        s32 mt = _typus_medullae(naturalis);

        si (   mt                        >= ZEPHYRUM
            && _exutus(naturalis)->genus != TYPUS_C89_ACIES)
        {
            redde _em(d, nodus, MEDULLA_OP_LEGERE, mt,
                MEDULLA_TYPUS_NIHIL, _registrum_temporarium(d),
                medulla_op_registrum(inscriptio),
                medulla_op_nihil(), medulla_op_nihil());
        }
        redde inscriptio;
    }
    si (sedes != NIHIL)
    {
        si (!sedes->est_arca)
        {
            redde sedes->index_registri;
        }
        /* arca: inscriptio; onus solum si typus scalaris */
        {
            s32 mt = _typus_medullae(naturalis);

            si (   mt                        >= ZEPHYRUM
                && _exutus(naturalis)->genus != TYPUS_C89_ACIES)
            {
                redde _em(d, nodus, MEDULLA_OP_LEGERE, mt,
                    MEDULLA_TYPUS_NIHIL, _registrum_temporarium(d),
                    medulla_op_registrum(sedes->index_registri),
                    medulla_op_nihil(), medulla_op_nihil());
            }
            redde sedes->index_registri;   /* inscriptio (acies/
                                            * aggregatum) */
        }
    }
    /* globale aut functio: locus $symbolum */
    si (   symbolum->profunditas > ZEPHYRUM
        && (symbolum->repositio & REPOSITIO_STATICA) != ZEPHYRUM)
    {
        _sistere(d, nodus, "staticum ante declarationem");
        redde _registrum_temporarium(d);
    }
    si (_mancum_sistere(d, nodus, symbolum))
    {
        redde _registrum_temporarium(d);
    }
    {
        s32 index_symboli = _symbolum_internare(d, symbolum);
        s32 inscriptio = _em(d, nodus, MEDULLA_OP_LOCUS,
            MEDULLA_TYPUS_NIHIL, MEDULLA_TYPUS_NIHIL,
            _registrum_temporarium(d),
            medulla_op_symbolum(index_symboli), medulla_op_nihil(),
            medulla_op_nihil());
        constans TypusC89* exutus  = _exutus(naturalis);
                      s32  mt       =
                          _typus_medullae(naturalis);

        si (   mt            >= ZEPHYRUM && exutus != NIHIL
            && exutus->genus != TYPUS_C89_ACIES
            && exutus->genus != TYPUS_C89_FUNCTIO)
        {
            redde _em(d, nodus, MEDULLA_OP_LEGERE, mt,
                MEDULLA_TYPUS_NIHIL, _registrum_temporarium(d),
                medulla_op_registrum(inscriptio),
                medulla_op_nihil(), medulla_op_nihil());
        }
        redde inscriptio;
    }
}

/* index (int) -> inscriptio scalata (i64): extendere + multiplicare */
interior s32
_indicem_scalare (
               Demissio* d,
    constans SilvaNodus* origo,
       MedullaOperandum  index_op,
                    s32  mt_indicis,
                    s32  mensura_elementi)
{
    s32 registrum_indicis;
    s32 latus;

    si (index_op.genus == (s32)MEDULLA_OPERANDUM_IMMEDIATUM)
    {
        /* scalatio in tempore compilationis */
        redde _movere(d, origo, MEDULLA_TYPUS_I64,
            _registrum_temporarium(d),
            medulla_op_immediatum(index_op.datum.immediatum
                * (s64)mensura_elementi));
    }
    registrum_indicis = (index_op.genus
        == (s32)MEDULLA_OPERANDUM_REGISTRUM)
        ? index_op.datum.index
        : _movere(d, origo, mt_indicis, _registrum_temporarium(d),
              index_op);
    latus = registrum_indicis;
    si (_octeti_typi_m(mt_indicis) < VIII)
    {
        latus = _em(d, origo, MEDULLA_OP_EXTENDERE, mt_indicis,
            (mt_indicis == (s32)MEDULLA_TYPUS_I32)
                ? (s32)MEDULLA_TYPUS_I64 : (s32)MEDULLA_TYPUS_S64,
            _registrum_temporarium(d),
            medulla_op_registrum(registrum_indicis),
            medulla_op_nihil(), medulla_op_nihil());
    }
    redde _em(d, origo, MEDULLA_OP_MULTIPLICARE, MEDULLA_TYPUS_I64,
        MEDULLA_TYPUS_NIHIL, _registrum_temporarium(d),
        medulla_op_registrum(latus),
        medulla_op_immediatum((s64)mensura_elementi),
        medulla_op_nihil());
}

interior b32
_est_monstratorius (
    constans TypusC89* typus)
{
    constans TypusC89* exutus = _exutus(typus);

    redde exutus != NIHIL
        && (exutus->genus == TYPUS_C89_MONSTRATOR
            || exutus->genus == TYPUS_C89_ACIES);
}

interior s32
_mensura_elementi_monstratoris (
             Demissio* d,
    constans TypusC89* typus)
{
    constans TypusC89* exutus     = _exutus(typus);
    constans TypusC89* elementum  = NIHIL;

    si (exutus == NIHIL)
    {
        redde -I;
    }
    si (exutus->genus == TYPUS_C89_MONSTRATOR)
    {
        elementum = exutus->datum.monstrator.internum;
    }
    alioquin si (exutus->genus == TYPUS_C89_ACIES)
    {
        elementum = exutus->datum.acies.elementum;
    }
    redde _mensura_typi(d, elementum);
}

/* && / || : materializatio ingenua per bloccos (0/1) */
interior s32
_brevem (
               Demissio* d,
    constans SilvaNodus* nodus,
                    b32  est_et)
{
    SilvaValor sin_v = silva_c89_binarium_sinister(nodus);
    SilvaValor dex_v = silva_c89_binarium_dexter(nodus);
    s32 fructus = _registrum_temporarium(d);
    s32 b_alter = _bloccum_novum(d, est_et ? "et_alter" : "vel_alter");
    s32 b_muta = _bloccum_novum(d,
        est_et ? "et_verum" : "vel_zephyrum");
    s32 b_finis = _bloccum_novum(d, est_et ? "et_finis" : "vel_finis");
    s32 primus;

    (vacuum)_movere(d, nodus, MEDULLA_TYPUS_S32, fructus,
        medulla_op_immediatum(est_et ? 0 : 1));
    primus = _conditionem(d, sin_v.datum.nodus);
    si (est_et)
    {
        _ramus(d, nodus, medulla_op_registrum(primus), b_alter,
            b_finis);
    }
    alioquin
    {
        _ramus(d, nodus, medulla_op_registrum(primus), b_finis,
            b_alter);
    }
    d->bloccus = b_alter;
    {
        s32 secundus = _conditionem(d, dex_v.datum.nodus);

        si (est_et)
        {
            _ramus(d, nodus, medulla_op_registrum(secundus), b_muta,
                b_finis);
        }
        alioquin
        {
            _ramus(d, nodus, medulla_op_registrum(secundus), b_finis,
                b_muta);
        }
    }
    d->bloccus = b_muta;
    (vacuum)_movere(d, nodus, MEDULLA_TYPUS_S32, fructus,
        medulla_op_immediatum(est_et ? 1 : 0));
    _salire_si_vivus(d, b_finis);
    d->bloccus = b_finis;
    redde fructus;
}

interior s32
_binarium (
               Demissio* d,
    constans SilvaNodus* nodus)
{
     SilvaValor sin_v = silva_c89_binarium_sinister(nodus);
     SilvaValor dex_v = silva_c89_binarium_dexter(nodus);
    SilvaChorda operator = _tok_textus(
        silva_c89_binarium_tok_operator(nodus));
    constans TypusC89* fructus_t = silva_c89_typus_expressionis(
        d->sem, nodus);
    s32 op          = -I;
    b32 comparatio  = FALSUM;

    si (   sin_v.genus != SILVA_VALOR_NODUS
        || dex_v.genus != SILVA_VALOR_NODUS)
    {
        _sistere(d, nodus, "binarium mancum");
        redde _registrum_temporarium(d);
    }
    si (_op_est(operator, "&&"))
    {
        redde _brevem(d, nodus, VERUM);
    }
    si (_op_est(operator, "||"))
    {
        redde _brevem(d, nodus, FALSUM);
    }
    si (_op_est(operator, "+"))
    { op = MEDULLA_OP_ADDERE;
    }
    alioquin si (_op_est(operator, "-"))
    { op = MEDULLA_OP_SUBTRAHERE;
    }
    alioquin si (_op_est(operator, "*"))
    { op = MEDULLA_OP_MULTIPLICARE;
    }
    alioquin si (_op_est(operator, "/"))
    { op = MEDULLA_OP_DIVIDERE;
    }
    alioquin si (_op_est(operator, "%"))
    { op = MEDULLA_OP_RESIDUUM;
    }
    alioquin si (_op_est(operator, "&"))
    { op = MEDULLA_OP_ET;
    }
    alioquin si (_op_est(operator, "|"))
    { op = MEDULLA_OP_VEL;
    }
    alioquin si (_op_est(operator, "^"))
    { op = MEDULLA_OP_AUT;
    }
    alioquin si (_op_est(operator, "<<"))
    { op = MEDULLA_OP_SINISTRORSUM;
    }
    alioquin si (_op_est(operator, ">>"))
    { op = MEDULLA_OP_DEXTRORSUM;
    }
    alioquin si (_op_est(operator, "=="))
    { op = MEDULLA_OP_AEQUALIS; comparatio = VERUM;
    }
    alioquin si (_op_est(operator, "!="))
    { op = MEDULLA_OP_INAEQUALIS; comparatio = VERUM;
    }
    alioquin si (_op_est(operator, "<"))
    { op = MEDULLA_OP_MINOR; comparatio = VERUM;
    }
    alioquin si (_op_est(operator, "<="))
    { op = MEDULLA_OP_MINOR_AEQUALIS; comparatio = VERUM;
    }
    alioquin si (_op_est(operator, ">"))
    { op = MEDULLA_OP_MAIOR; comparatio = VERUM;
    }
    alioquin si (_op_est(operator, ">="))
    { op = MEDULLA_OP_MAIOR_AEQUALIS; comparatio = VERUM;
    }
    alioquin
    {
        _sistere(d, nodus, "operator binarii ignotus");
        redde _registrum_temporarium(d);
    }

    /* arithmetica monstratorum: scalatio per formam */
    si (   (op == (s32)MEDULLA_OP_ADDERE
         || op == (s32)MEDULLA_OP_SUBTRAHERE) && !comparatio)
    {
        constans TypusC89* sin_ft = _typus_finalis(d,
            _canonicus(sin_v.datum.nodus));
        constans TypusC89* dex_ft = _typus_finalis(d,
            _canonicus(dex_v.datum.nodus));
        b32 sin_m = _est_monstratorius(sin_ft);
        b32 dex_m = _est_monstratorius(dex_ft);

        si (sin_m && dex_m && op == (s32)MEDULLA_OP_SUBTRAHERE)
        {
            /* monstrator - monstrator -> differentia elementorum */
            s32 mensura  = _mensura_elementi_monstratoris(d, sin_ft);
            s32 a        = _ut_valor(d, sin_v.datum.nodus);
            s32 b        = _ut_valor(d, dex_v.datum.nodus);
            s32 crudum;

            si (mensura <= ZEPHYRUM)
            {
                _sistere(d, nodus, "forma elementi ignota");
                redde _registrum_temporarium(d);
            }
            crudum = _em(d, nodus, MEDULLA_OP_SUBTRAHERE,
                MEDULLA_TYPUS_I64, MEDULLA_TYPUS_NIHIL,
                _registrum_temporarium(d), medulla_op_registrum(a),
                medulla_op_registrum(b), medulla_op_nihil());
            redde _em(d, nodus, MEDULLA_OP_DIVIDERE,
                MEDULLA_TYPUS_S64, MEDULLA_TYPUS_NIHIL,
                _registrum_temporarium(d),
                medulla_op_registrum(crudum),
                medulla_op_immediatum((s64)mensura),
                medulla_op_nihil());
        }
        si (sin_m != dex_m)
        {
            /* monstrator ± integer (aut integer + monstrator) */
            constans SilvaNodus* n_monstratoris = sin_m
                ? sin_v.datum.nodus : dex_v.datum.nodus;
            constans SilvaNodus* n_indicis = sin_m
                ? dex_v.datum.nodus : sin_v.datum.nodus;
            constans TypusC89* t_monstratoris = sin_m ? sin_ft
                                                      : dex_ft;
            s32 mensura = _mensura_elementi_monstratoris(d,
                t_monstratoris);
                         s32 basis;
            MedullaOperandum index_op;
                         s32 scalatum;

            si (mensura <= ZEPHYRUM)
            {
                _sistere(d, nodus, "forma elementi ignota");
                redde _registrum_temporarium(d);
            }
            basis     = _ut_valor(d, n_monstratoris);
            index_op  = _ut_operandum(d, n_indicis);
            scalatum = _indicem_scalare(d, nodus, index_op,
                _typus_medullae(_typus_finalis(d,
                    _canonicus(n_indicis))), mensura);
            redde _em(d, nodus, op, MEDULLA_TYPUS_I64,
                MEDULLA_TYPUS_NIHIL, _registrum_temporarium(d),
                medulla_op_registrum(basis),
                medulla_op_registrum(scalatum), medulla_op_nihil());
        }
    }

    {
        MedullaOperandum a = _ut_operandum(d, sin_v.datum.nodus);
        MedullaOperandum b = _ut_operandum(d, dex_v.datum.nodus);
                     s32 suffixus;

        si (comparatio)
        {
            suffixus = _typus_medullae(_typus_finalis(d,
                _canonicus(sin_v.datum.nodus)));
        }
        alioquin
        {
            suffixus = _typus_medullae(fructus_t);
        }
        si (suffixus < ZEPHYRUM)
        {
            _sistere(d, nodus, "typus binarii non scalaris");
            redde _registrum_temporarium(d);
        }
        redde _em(d, nodus, op, suffixus, MEDULLA_TYPUS_NIHIL,
            _registrum_temporarium(d), a, b, medulla_op_nihil());
    }
}

interior s32
_incrementum (
               Demissio* d,
    constans SilvaNodus* nodus,
    constans SilvaNodus* internum,
                    b32  est_additio,
                    b32  est_praefixum)
{
        DemissioLocus  locus = _ut_locum(d, internum);
    constans TypusC89* naturalis = silva_c89_typus_expressionis(
        d->sem, _canonicus(internum));
    s32 mt      = _typus_medullae(naturalis);
    s64 passus  = I;
    s32 currens;
    s32 novus;

    si (!locus.valida || mt < ZEPHYRUM)
    {
        _sistere(d, nodus, "incrementum sine loco");
        redde _registrum_temporarium(d);
    }
    si (_est_monstratorius(naturalis))
    {
        s32 mensura = _mensura_elementi_monstratoris(d, naturalis);

        si (mensura <= ZEPHYRUM)
        {
            _sistere(d, nodus, "forma elementi ignota");
            redde _registrum_temporarium(d);
        }
        passus = (s64)mensura;
    }
    si (locus.directum)
    {
        currens = locus.index;
    }
    alioquin
    {
        currens = _em(d, nodus, MEDULLA_OP_LEGERE, mt,
            MEDULLA_TYPUS_NIHIL, _registrum_temporarium(d),
            medulla_op_registrum(locus.index), medulla_op_nihil(),
            medulla_op_nihil());
    }
    /* valor vetus servandus pro postfixo */
    si (!est_praefixum)
    {
        s32 vetus = _movere(d, nodus, mt, _registrum_temporarium(d),
            medulla_op_registrum(currens));

        novus = _em(d, nodus, est_additio ? (s32)MEDULLA_OP_ADDERE
                                          : (s32)MEDULLA_OP_SUBTRAHERE,
            mt, MEDULLA_TYPUS_NIHIL, _registrum_temporarium(d),
            medulla_op_registrum(currens),
            medulla_op_immediatum(passus), medulla_op_nihil());
        si (locus.directum)
        {
            (vacuum)_movere(d, nodus, mt, locus.index,
                medulla_op_registrum(novus));
        }
        alioquin
        {
            (vacuum)_em(d, nodus, MEDULLA_OP_SCRIBERE, mt,
                MEDULLA_TYPUS_NIHIL, -I,
                medulla_op_registrum(locus.index),
                medulla_op_registrum(novus), medulla_op_nihil());
        }
        redde vetus;
    }
    novus = _em(d, nodus, est_additio ? (s32)MEDULLA_OP_ADDERE
                                      : (s32)MEDULLA_OP_SUBTRAHERE,
        mt, MEDULLA_TYPUS_NIHIL, _registrum_temporarium(d),
        medulla_op_registrum(currens), medulla_op_immediatum(passus),
        medulla_op_nihil());
    si (locus.directum)
    {
        (vacuum)_movere(d, nodus, mt, locus.index,
            medulla_op_registrum(novus));
    }
    alioquin
    {
        (vacuum)_em(d, nodus, MEDULLA_OP_SCRIBERE, mt,
            MEDULLA_TYPUS_NIHIL, -I,
            medulla_op_registrum(locus.index),
            medulla_op_registrum(novus), medulla_op_nihil());
    }
    redde novus;
}

interior s32
_unarium (
               Demissio* d,
    constans SilvaNodus* nodus)
{
    SilvaChorda operator = _tok_textus(
        silva_c89_unarium_tok_operator(nodus));
             SilvaValor  internum_v = silva_c89_unarium_internum(nodus);
    constans SilvaNodus* internum;

    si (internum_v.genus != SILVA_VALOR_NODUS)
    {
        _sistere(d, nodus, "unarium mancum");
        redde _registrum_temporarium(d);
    }
    internum = internum_v.datum.nodus;

    si (_op_est(operator, "-"))
    {
        s32 mt = _typus_medullae(silva_c89_typus_expressionis(
            d->sem, nodus));
        MedullaOperandum a = _ut_operandum(d, internum);

        redde _em(d, nodus, MEDULLA_OP_NEGARE,
            (mt >= ZEPHYRUM) ? mt : MEDULLA_TYPUS_S32,
            MEDULLA_TYPUS_NIHIL, _registrum_temporarium(d), a,
            medulla_op_nihil(), medulla_op_nihil());
    }
    si (_op_est(operator, "+"))
    {
        redde _ut_valor(d, internum);
    }
    si (_op_est(operator, "~"))
    {
        s32 mt = _typus_medullae(silva_c89_typus_expressionis(
            d->sem, nodus));
        MedullaOperandum a = _ut_operandum(d, internum);

        redde _em(d, nodus, MEDULLA_OP_COMPLEMENTUM,
            (mt >= ZEPHYRUM) ? mt : MEDULLA_TYPUS_S32,
            MEDULLA_TYPUS_NIHIL, _registrum_temporarium(d), a,
            medulla_op_nihil(), medulla_op_nihil());
    }
    si (_op_est(operator, "!"))
    {
        s32 mt = _typus_medullae(_typus_finalis(d,
            _canonicus(internum)));
        MedullaOperandum a = _ut_operandum(d, internum);

        redde _em(d, nodus, MEDULLA_OP_AEQUALIS,
            (mt >= ZEPHYRUM) ? mt : MEDULLA_TYPUS_S32,
            MEDULLA_TYPUS_NIHIL, _registrum_temporarium(d), a,
            medulla_op_immediatum(0), medulla_op_nihil());
    }
    si (_op_est(operator, "&"))
    {
        DemissioLocus locus = _ut_locum(d, internum);

        si (!locus.valida || locus.directum)
        {
            _sistere(d, nodus, "inscriptio sine loco");
            redde _registrum_temporarium(d);
        }
        redde locus.index;
    }
    si (_op_est(operator, "*"))
    {
                      s32  inscriptio = _ut_valor(d, internum);
        constans TypusC89* naturalis = silva_c89_typus_expressionis(
            d->sem, nodus);
                      s32 mt       =
                          _typus_medullae(naturalis);
        constans TypusC89* exutus  = _exutus(naturalis);

        si (   mt            >= ZEPHYRUM && exutus != NIHIL
            && exutus->genus != TYPUS_C89_ACIES
            && exutus->genus != TYPUS_C89_FUNCTIO)
        {
            redde _em(d, nodus, MEDULLA_OP_LEGERE, mt,
                MEDULLA_TYPUS_NIHIL, _registrum_temporarium(d),
                medulla_op_registrum(inscriptio),
                medulla_op_nihil(), medulla_op_nihil());
        }
        redde inscriptio;   /* aggregatum/acies/functio: inscriptio */
    }
    si (_op_est(operator, "++"))
    {
        redde _incrementum(d, nodus, internum, VERUM, VERUM);
    }
    si (_op_est(operator, "--"))
    {
        redde _incrementum(d, nodus, internum, FALSUM, VERUM);
    }
    _sistere(d, nodus, "operator unarii ignotus");
    redde _registrum_temporarium(d);
}

interior s32
_assignationem (
               Demissio* d,
    constans SilvaNodus* nodus)
{
     SilvaValor sin_v = silva_c89_assignatio_sinister(nodus);
     SilvaValor dex_v = silva_c89_assignatio_dexter(nodus);
    SilvaChorda operator = _tok_textus(
        silva_c89_assignatio_tok_operator(nodus));
          DemissioLocus  locus;
    constans SilvaNodus* sinister;
      constans TypusC89* sin_naturalis;
                    s32  mt;
                    s32  fons;

    si (   sin_v.genus != SILVA_VALOR_NODUS
        || dex_v.genus != SILVA_VALOR_NODUS)
    {
        _sistere(d, nodus, "assignatio manca");
        redde _registrum_temporarium(d);
    }
    sinister       = _canonicus(sin_v.datum.nodus);
    sin_naturalis  = silva_c89_typus_expressionis(d->sem, sinister);
    mt             = _typus_medullae(sin_naturalis);
    locus          = _ut_locum(d, sin_v.datum.nodus);
    si (   locus.valida && !locus.directum && mt < ZEPHYRUM
        && _est_aggregatum(sin_naturalis) && _op_est(operator, "="))
    {
        /* assignatio aggregati -> copia (valor = inscriptio) */
        s32 mensura = _mensura_typi(d, sin_naturalis);
        s32 fons;

        si (mensura <= ZEPHYRUM)
        {
            _sistere(d, nodus, "forma aggregati ignota");
            redde _registrum_temporarium(d);
        }
        fons = _ut_valor(d, dex_v.datum.nodus);
        (vacuum)_em(d, nodus, MEDULLA_OP_COPIA, MEDULLA_TYPUS_NIHIL,
            MEDULLA_TYPUS_NIHIL, -I,
            medulla_op_registrum(locus.index),
            medulla_op_registrum(fons),
            medulla_op_immediatum((s64)mensura));
        redde locus.index;
    }
    si (!locus.valida || mt < ZEPHYRUM)
    {
        _sistere(d, nodus, "assignatio sine loco scalari");
        (vacuum)_ut_operandum(d, dex_v.datum.nodus);
        redde _registrum_temporarium(d);
    }

    si (_op_est(operator, "="))
    {
        fons = _ut_valor(d, dex_v.datum.nodus);
    }
    alioquin
    {
        /* compositum: conversiones implicatae iam annotatae in
         * utroque operando (M0b) */
                      s32  op = -I;
                      s32  currens;
                      s32  commune_reg;
        constans TypusC89* commune_t = _typus_finalis(d, sinister);
                      s32  mt_commune =
                          _typus_medullae(commune_t);

        si (_op_est(operator, "+="))
        { op = MEDULLA_OP_ADDERE;
        }
        alioquin si (_op_est(operator, "-="))
        { op = MEDULLA_OP_SUBTRAHERE;
        }
        alioquin si (_op_est(operator, "*="))
        { op = MEDULLA_OP_MULTIPLICARE;
        }
        alioquin si (_op_est(operator, "/="))
        { op = MEDULLA_OP_DIVIDERE;
        }
        alioquin si (_op_est(operator, "%="))
        { op = MEDULLA_OP_RESIDUUM;
        }
        alioquin si (_op_est(operator, "&="))
        { op = MEDULLA_OP_ET;
        }
        alioquin si (_op_est(operator, "|="))
        { op = MEDULLA_OP_VEL;
        }
        alioquin si (_op_est(operator, "^="))
        { op = MEDULLA_OP_AUT;
        }
        alioquin si (_op_est(operator, "<<="))
        { op = MEDULLA_OP_SINISTRORSUM;
        }
        alioquin si (_op_est(operator, ">>="))
        { op = MEDULLA_OP_DEXTRORSUM;
        }
        alioquin
        {
            _sistere(d, nodus, "operator assignationis ignotus");
            redde _registrum_temporarium(d);
        }
        si (locus.directum)
        {
            currens = locus.index;
        }
        alioquin
        {
            currens = _em(d, nodus, MEDULLA_OP_LEGERE, mt,
                MEDULLA_TYPUS_NIHIL, _registrum_temporarium(d),
                medulla_op_registrum(locus.index),
                medulla_op_nihil(), medulla_op_nihil());
        }
        commune_reg = _conversionem(d, nodus, currens,
            sin_naturalis, commune_t);
        si (   _est_monstratorius(sin_naturalis)
            && (op == (s32)MEDULLA_OP_ADDERE
                || op == (s32)MEDULLA_OP_SUBTRAHERE))
        {
            /* p += n : scalatio */
            s32 mensura = _mensura_elementi_monstratoris(d,
                sin_naturalis);
            MedullaOperandum index_op = _ut_operandum(d,
                dex_v.datum.nodus);
            s32 scalatum;

            si (mensura <= ZEPHYRUM)
            {
                _sistere(d, nodus, "forma elementi ignota");
                redde _registrum_temporarium(d);
            }
            scalatum = _indicem_scalare(d, nodus, index_op,
                _typus_medullae(_typus_finalis(d,
                    _canonicus(dex_v.datum.nodus))), mensura);
            fons = _em(d, nodus, op, MEDULLA_TYPUS_I64,
                MEDULLA_TYPUS_NIHIL, _registrum_temporarium(d),
                medulla_op_registrum(commune_reg),
                medulla_op_registrum(scalatum), medulla_op_nihil());
        }
        alioquin
        {
            MedullaOperandum b = _ut_operandum(d, dex_v.datum.nodus);
                         s32 crudus = _em(d, nodus, op,
                             (mt_commune >= ZEPHYRUM) ? mt_commune : mt,
                             MEDULLA_TYPUS_NIHIL,
                             _registrum_temporarium(d),
                             medulla_op_registrum(commune_reg), b,
                             medulla_op_nihil());

            fons = _conversionem(d, nodus, crudus, commune_t,
                sin_naturalis);
        }
    }

    si (locus.directum)
    {
        (vacuum)_movere(d, nodus, mt, locus.index,
            medulla_op_registrum(fons));
    }
    alioquin
    {
        (vacuum)_em(d, nodus, MEDULLA_OP_SCRIBERE, mt,
            MEDULLA_TYPUS_NIHIL, -I,
            medulla_op_registrum(locus.index),
            medulla_op_registrum(fons), medulla_op_nihil());
    }
    redde fons;
}

interior s32
_ternarium (
               Demissio* d,
    constans SilvaNodus* nodus)
{
    SilvaValor cond_v    = silva_c89_ternarius_conditio(nodus);
    SilvaValor verum_v   = silva_c89_ternarius_verum(nodus);
    SilvaValor falsum_v  = silva_c89_ternarius_falsum(nodus);
           s32 mt = _typus_medullae(silva_c89_typus_expressionis(d->sem,
               nodus));
    s32 fructus   = _registrum_temporarium(d);
    s32 b_verum   = _bloccum_novum(d, "tern_verum");
    s32 b_falsum  = _bloccum_novum(d, "tern_falsum");
    s32 b_finis   = _bloccum_novum(d, "tern_finis");
    s32 conditio;

    si (mt < ZEPHYRUM)
    {
        mt = MEDULLA_TYPUS_S64;   /* monstratores compositi etc. */
    }
    conditio = _conditionem(d, cond_v.datum.nodus);
    _ramus(d, nodus, medulla_op_registrum(conditio), b_verum,
        b_falsum);
    d->bloccus = b_verum;
    (vacuum)_movere(d, nodus, mt, fructus,
        _ut_operandum(d, verum_v.datum.nodus));
    _salire_si_vivus(d, b_finis);
    d->bloccus = b_falsum;
    (vacuum)_movere(d, nodus, mt, fructus,
        _ut_operandum(d, falsum_v.datum.nodus));
    _salire_si_vivus(d, b_finis);
    d->bloccus = b_finis;
    redde fructus;
}

interior s32
_vocationem (
               Demissio* d,
    constans SilvaNodus* nodus)
{
    SilvaValor functio_v    = silva_c89_vocatio_functio(nodus);
    SilvaValor argumenta_v  = silva_c89_vocatio_argumenta(nodus);
    constans SilvaNodus* nf;
    constans TypusC89* typus_vocati;
    constans TypusC89* reditus;
    MedullaOperandum vocatus;
    MedullaOperandum argumenta[LXIV];
    MedullaTypusLiminis typi[LXIV];
    s32 numerus_argumentorum  = ZEPHYRUM;
    b32 reditus_aggregatus    = FALSUM;
    s32 arca_reditus          = -I;
    s32 mt_reditus;

    si (functio_v.genus != SILVA_VALOR_NODUS)
    {
        _sistere(d, nodus, "vocatio sine vocato");
        redde _registrum_temporarium(d);
    }
    nf = _canonicus(functio_v.datum.nodus);

    /* typus functionis (monstrator ad functionem exuitur) */
    typus_vocati = _exutus(_typus_finalis(d, nf));
    si (   typus_vocati        != NIHIL
        && typus_vocati->genus == TYPUS_C89_MONSTRATOR)
    {
        typus_vocati = _exutus(
            typus_vocati->datum.monstrator.internum);
    }
    si (   typus_vocati        == NIHIL
        || typus_vocati->genus != TYPUS_C89_FUNCTIO)
    {
        _sistere(d, nodus, "vocatio sine typo functionis");
        redde _registrum_temporarium(d);
    }
    reditus             = _exutus(typus_vocati->datum.functio.reditus);
    mt_reditus          = _typus_medullae(reditus);
    reditus_aggregatus  = _est_aggregatum(reditus);

    /* vocatus: $symbolum directum si identificator functionis;
     * aliter valor (monstrator functionis) */
    vocatus = medulla_op_nihil();
    si (nf->genus == (s32)SILVA_C89_GENUS_FOLIUM_IDENTIFICATOR)
    {
        constans SemanticaSymbolum* symbolum =
            silva_c89_symbolum_nodi(d->sem, nf);
        constans TypusC89* typus_symboli = (symbolum != NIHIL)
            ? _exutus(symbolum->typus) : NIHIL;

        si (   typus_symboli        != NIHIL
            && typus_symboli->genus == TYPUS_C89_FUNCTIO)
        {
            vocatus = medulla_op_symbolum(
                _symbolum_internare(d, symbolum));
        }
    }
    si (vocatus.genus == (s32)MEDULLA_OPERANDUM_NIHIL)
    {
        vocatus = medulla_op_registrum(_ut_valor(d,
            functio_v.datum.nodus));
    }

    /* reditus aggregatus: arca destinationis = argumentum primum
     * EXPLICITUM (conventio C7 - demissio semantica visibilia
     * facit) */
    si (reditus_aggregatus)
    {
        s32 mensura = _mensura_typi(d, reditus);

        si (mensura <= ZEPHYRUM)
        {
            _sistere(d, nodus, "forma reditus ignota");
            redde _registrum_temporarium(d);
        }
        arca_reditus = _em(d, nodus, MEDULLA_OP_ARCA,
            MEDULLA_TYPUS_NIHIL, MEDULLA_TYPUS_NIHIL,
            _registrum_temporarium(d),
            medulla_op_immediatum((s64)mensura),
            medulla_op_immediatum(
                (s64)_exutus(reditus)->ordinatio),
            medulla_op_nihil());
        argumenta[numerus_argumentorum] =
            medulla_op_registrum(arca_reditus);
        typi[numerus_argumentorum] = _limen_typi(d, reditus, VERUM);
        numerus_argumentorum++;
    }

    /* argumenta (conversiones/promotiones variadicae iam
     * annotatae; virgulae intersertae praetermissae) */
    {
        i32 i;
        i32 m = (i32)silva_valor_lista_numerus(argumenta_v);

        per (i = ZEPHYRUM; i < m; i++)
        {
            SilvaValor* v = silva_valor_lista_obtinere(argumenta_v,
                (unsigned int)i);
            constans SilvaNodus* argumentum;

            si (v == NIHIL || v->genus != SILVA_VALOR_NODUS)
            {
                perge;
            }
            si (numerus_argumentorum >= (s32)LXIV)
            {
                _sistere(d, nodus, "argumenta nimia");
                frange;
            }
            argumentum = v->datum.nodus;
            si (_est_aggregatum(_typus_finalis(d,
                    _canonicus(argumentum))))
            {
                /* valore: copia in arcam temporariam vocantis */
                constans TypusC89* typus_argumenti = _exutus(
                    _typus_finalis(d, _canonicus(argumentum)));
                s32 mensura = _mensura_typi(d, typus_argumenti);
                s32 fons;
                s32 temporaria;

                si (mensura <= ZEPHYRUM)
                {
                    _sistere(d, nodus, "forma argumenti ignota");
                    perge;
                }
                fons = _ut_valor(d, argumentum);
                temporaria = _em(d, nodus, MEDULLA_OP_ARCA,
                    MEDULLA_TYPUS_NIHIL, MEDULLA_TYPUS_NIHIL,
                    _registrum_temporarium(d),
                    medulla_op_immediatum((s64)mensura),
                    medulla_op_immediatum(
                        (s64)typus_argumenti->ordinatio),
                    medulla_op_nihil());
                (vacuum)_em(d, nodus, MEDULLA_OP_COPIA,
                    MEDULLA_TYPUS_NIHIL, MEDULLA_TYPUS_NIHIL, -I,
                    medulla_op_registrum(temporaria),
                    medulla_op_registrum(fons),
                    medulla_op_immediatum((s64)mensura));
                argumenta[numerus_argumentorum] =
                    medulla_op_registrum(temporaria);
                typi[numerus_argumentorum] = _limen_typi(d,
                    typus_argumenti, FALSUM);
            }
            alioquin
            {
                /* typus post conversionem annotatam (promotiones
                 * variadicae incluse) */
                argumenta[numerus_argumentorum] = _ut_operandum(d,
                    argumentum);
                typi[numerus_argumentorum] = _limen_typi(d,
                    _typus_finalis(d, _canonicus(argumentum)), FALSUM);
            }
            numerus_argumentorum++;
        }
    }

    /* emissio (stiva UNO ictu appensa - vocationes nidificatae in
     * argumentis stivam propriam iam appenderunt) */
    {
        MedullaInstructio instructio;
                      s32 destinatio  = -I;
                      s32 typus       = MEDULLA_TYPUS_NIHIL;

        si (!reditus_aggregatus && mt_reditus >= ZEPHYRUM)
        {
            destinatio  = _registrum_temporarium(d);
            typus       = mt_reditus;
        }
        _vivum(d);
        memset(&instructio, ZEPHYRUM, magnitudo(MedullaInstructio));
        instructio.op              = MEDULLA_OP_VOCARE;
        instructio.typus           = typus;
        instructio.typus_secundus  = MEDULLA_TYPUS_NIHIL;
        instructio.destinatio      = destinatio;
        instructio.a               = vocatus;
        instructio.b               = medulla_op_nihil();
        instructio.c               = medulla_op_nihil();
        instructio.extra_index = medulla_operanda_typata_addere(
            d->functio, argumenta, typi, numerus_argumentorum);
        instructio.extra_numerus  = numerus_argumentorum;
        /* variadica prototypata: fixa = parametra (+ %reditus);
         * aliter -I (sine prototypo quoque) */
        instructio.argumenta_fixa = -I;
        si (   typus_vocati->datum.functio.est_prototypata
            && typus_vocati->datum.functio.est_variadica)
        {
            s32 fixa = (s32)typus_vocati->datum.functio
                .numerus_parametrorum
                    + (reditus_aggregatus ? I : ZEPHYRUM);

            instructio.argumenta_fixa = (fixa < numerus_argumentorum)
                ? fixa : numerus_argumentorum;
        }
        instructio.origo          = nodus;
        (vacuum)medulla_emittere(d->functio, d->bloccus,
            &instructio);
        si (reditus_aggregatus)
        {
            redde arca_reditus;
        }
        si (destinatio >= ZEPHYRUM)
        {
            redde destinatio;
        }
        redde _registrum_temporarium(d);   /* vacuum */
    }
}

/* dispensator: valor naturalis + conversio annotata applicata */
interior s32
_expressionem (
               Demissio* d,
    constans SilvaNodus* nodus)
{
    constans TypusC89* naturalis;
    constans TypusC89* conversus;
                  s32  fructus;

    nodus = _canonicus(nodus);
    si (nodus == NIHIL)
    {
        redde _registrum_temporarium(d);
    }
    naturalis = silva_c89_typus_expressionis(d->sem, nodus);
    conversus = silva_c89_conversio_expressionis(d->sem, nodus);

    commutatio (nodus->genus)
    {
        casus (s32)SILVA_C89_GENUS_PARENTHESIS:
        {
            SilvaValor v = silva_c89_parenthesis_internum(nodus);

            /* NON redde directum: conversio annotata HUIUS nodi
             * (cauda functionis) applicanda - (s64)(a*b) casus
             * pecuniae sputnik (inventum M2d) */
            fructus = _expressionem(d, v.datum.nodus);
            frange;
        }
        casus (s32)SILVA_C89_GENUS_FOLIUM_IDENTIFICATOR:
        {
            fructus = _identificatorem(d, nodus);
            frange;
        }
        casus (s32)SILVA_C89_GENUS_BINARIUM:
        {
            fructus = _binarium(d, nodus);
            frange;
        }
        casus (s32)SILVA_C89_GENUS_UNARIUM:
        {
            fructus = _unarium(d, nodus);
            frange;
        }
        casus (s32)SILVA_C89_GENUS_POSTCREMENTUM:
        {
            SilvaValor internum_v = silva_c89_postcrementum_internum(
                nodus);
            SilvaChorda operator = _tok_textus(
                silva_c89_postcrementum_tok_operator(nodus));

            fructus = _incrementum(d, nodus, internum_v.datum.nodus,
                _op_est(operator, "++"), FALSUM);
            frange;
        }
        casus (s32)SILVA_C89_GENUS_ASSIGNATIO:
        {
            fructus = _assignationem(d, nodus);
            frange;
        }
        casus (s32)SILVA_C89_GENUS_TERNARIUS:
        {
            fructus = _ternarium(d, nodus);
            frange;
        }
        casus (s32)SILVA_C89_GENUS_VIRGULA:
        {
            SilvaValor sin_v = silva_c89_virgula_sinister(nodus);
            SilvaValor dex_v = silva_c89_virgula_dexter(nodus);

            (vacuum)_ut_operandum(d, sin_v.datum.nodus);
            fructus = _ut_valor(d, dex_v.datum.nodus);
            frange;
        }
        casus (s32)SILVA_C89_GENUS_CONVERSIO:
        {
            SilvaValor internum_v = silva_c89_conversio_internum(
                nodus);
            constans SilvaNodus* internum = _canonicus(
                internum_v.datum.nodus);
            s32 valor = _ut_valor(d, internum);

            fructus = _conversionem(d, nodus, valor,
                _typus_finalis(d, internum), naturalis);
            frange;
        }
        casus (s32)SILVA_C89_GENUS_MAGNITUDO_EXPRESSIONIS:
        {
            /* NON per aestimatorem: scopi post analysim clausi -
             * expressiones locales ibi non solvuntur (inventum
             * fusoris). Typus internae in typationibus UNdecayed
             * (constructione naturalis) -> mensura per formam. */
            SilvaValor internum_v =
                silva_c89_magnitudo_expressionis_internum(nodus);
            constans TypusC89* typus_interni =
                (internum_v.genus == SILVA_VALOR_NODUS)
                ? silva_c89_typus_expressionis(d->sem,
                      _canonicus(internum_v.datum.nodus)) : NIHIL;
            s32 mensura = _mensura_typi(d, typus_interni);

            si (mensura > ZEPHYRUM)
            {
                fructus = _movere(d, nodus, MEDULLA_TYPUS_I64,
                    _registrum_temporarium(d),
                    medulla_op_immediatum((s64)mensura));
            }
            alioquin
            {
                _sistere(d, nodus, "magnitudo inaestimabilis");
                fructus = _registrum_temporarium(d);
            }
            frange;
        }
        casus (s32)SILVA_C89_GENUS_MAGNITUDO_TYPI:
        {
            s64 valor = 0;

            si (silva_c89_constans_aestimare(d->sem, nodus, &valor))
            {
                fructus = _movere(d, nodus, MEDULLA_TYPUS_I64,
                    _registrum_temporarium(d),
                    medulla_op_immediatum(valor));
            }
            alioquin
            {
                _sistere(d, nodus, "magnitudo inaestimabilis");
                fructus = _registrum_temporarium(d);
            }
            frange;
        }
        casus (s32)SILVA_C89_GENUS_FOLIUM_INTEGER:
        casus (s32)SILVA_C89_GENUS_FOLIUM_CHARACTER:
        casus (s32)SILVA_C89_GENUS_FOLIUM_FLUITANS:
        {
            MedullaOperandum op = _ut_operandum(d, nodus);
            s32 mt = _typus_medullae(_typus_finalis(d, nodus));

            redde _movere(d, nodus, mt, _registrum_temporarium(d),
                op);   /* conversio iam in valore */
        }
        casus (s32)SILVA_C89_GENUS_VOCATIO:
        {
            fructus = _vocationem(d, nodus);
            frange;
        }
        casus (s32)SILVA_C89_GENUS_ACCESSUS:
        casus (s32)SILVA_C89_GENUS_SUBSCRIPTIO:
        {
            DemissioLocus locus = _ut_locum(d, nodus);

            si (!locus.valida)
            {
                redde _registrum_temporarium(d);   /* iam sistit */
            }
            {
                constans TypusC89* exutus  = _exutus(naturalis);
                              s32  mt       =
                                  _typus_medullae(naturalis);

                si (   mt            >= ZEPHYRUM && exutus != NIHIL
                    && exutus->genus != TYPUS_C89_ACIES
                    && exutus->genus != TYPUS_C89_FUNCTIO)
                {
                    fructus = _em(d, nodus, MEDULLA_OP_LEGERE, mt,
                        MEDULLA_TYPUS_NIHIL,
                        _registrum_temporarium(d),
                        medulla_op_registrum(locus.index),
                        medulla_op_nihil(), medulla_op_nihil());
                }
                alioquin
                {
                    fructus = locus.index;   /* inscriptio */
                }
            }
            frange;
        }
        casus (s32)SILVA_C89_GENUS_FOLIUM_CHORDA:
        {
            s32 index_symboli = _datum_chordae(d, nodus);

            si (index_symboli < ZEPHYRUM)
            {
                _sistere(d, nodus, "chorda indecodabilis");
                redde _registrum_temporarium(d);
            }
            fructus = _em(d, nodus, MEDULLA_OP_LOCUS,
                MEDULLA_TYPUS_NIHIL, MEDULLA_TYPUS_NIHIL,
                _registrum_temporarium(d),
                medulla_op_symbolum(index_symboli),
                medulla_op_nihil(), medulla_op_nihil());
            frange;
        }
        casus (s32)SILVA_C89_GENUS_CONGERIES:
        {
            _sistere(d, nodus, "nondum congeries (M1b C)");
            redde _registrum_temporarium(d);
        }
        ordinarius:
        {
            character causa[LXIV];

            sprintf(causa, "expressio generis ignoti (%d)",
                (int)nodus->genus);
            _sistere(d, nodus, causa);   /* internatur - copia */
            redde _registrum_temporarium(d);
        }
    }
    /* conversio scopi annotata (lapsus/UAC/assignatio/...) */
    si (conversus != NIHIL)
    {
        fructus = _conversionem(d, nodus, fructus, naturalis,
            conversus);
    }
    redde fructus;
}

interior MedullaOperandum
_ut_operandum (
               Demissio* d,
    constans SilvaNodus* nodus)
{
    constans SilvaNodus* canonicus = _canonicus(nodus);

    si (canonicus == NIHIL)
    {
        redde medulla_op_immediatum(0);
    }
    si (   canonicus->genus == (s32)SILVA_C89_GENUS_FOLIUM_INTEGER
        || canonicus->genus == (s32)SILVA_C89_GENUS_FOLIUM_CHARACTER)
    {
        s64 valor = 0;

        si (silva_c89_constans_aestimare(d->sem, canonicus, &valor))
        {
            constans TypusC89* finalis = _typus_finalis(d,
                canonicus);
            s32 mt = _typus_medullae(finalis);

            si (_fluitans_m(mt))
            {
                redde medulla_op_immediatum_f((f64)valor);
            }
            redde medulla_op_immediatum(valor);
        }
    }
    si (canonicus->genus == (s32)SILVA_C89_GENUS_FOLIUM_FLUITANS)
    {
        SilvaValor tok_v = silva_c89_folium_fluitans_tok_valor(
            canonicus);
        SilvaChorda textus = _tok_textus(tok_v);

        si (   textus.mensura > ZEPHYRUM
            && textus.mensura < XL)
        {
            character littera[XL];

            memcpy(littera, textus.datum,
                (memoriae_index)textus.mensura);
            littera[textus.mensura] = '\0';
            redde medulla_op_immediatum_f(strtod(littera, NIHIL));
        }
    }
    redde medulla_op_registrum(_expressionem(d, nodus));
}

interior s32
_ut_valor (
               Demissio* d,
    constans SilvaNodus* nodus)
{
    MedullaOperandum op = _ut_operandum(d, nodus);

    si (op.genus == (s32)MEDULLA_OPERANDUM_REGISTRUM)
    {
        redde op.datum.index;
    }
    redde _movere(d, _canonicus(nodus),
        _typus_medullae(_typus_finalis(d, _canonicus(nodus))),
        _registrum_temporarium(d), op);
}

interior DemissioLocus
_ut_locum (
               Demissio* d,
    constans SilvaNodus* nodus)
{
    DemissioLocus locus;

    locus.directum  = FALSUM;
    locus.index     = -I;
    locus.valida    = FALSUM;
    nodus           = _canonicus(nodus);
    si (nodus == NIHIL)
    {
        redde locus;
    }
    si (nodus->genus == (s32)SILVA_C89_GENUS_PARENTHESIS)
    {
        SilvaValor v = silva_c89_parenthesis_internum(nodus);

        redde _ut_locum(d, v.datum.nodus);
    }
    si (nodus->genus == (s32)SILVA_C89_GENUS_FOLIUM_IDENTIFICATOR)
    {
        constans SemanticaSymbolum* symbolum =
            silva_c89_symbolum_nodi(d->sem, nodus);
        DemissioSedes* sedes;

        si (symbolum == NIHIL)
        {
            redde locus;
        }
        sedes = _sedem_symboli(d, symbolum);
        si (   sedes                       != NIHIL
            && sedes->index_symboli_moduli >= ZEPHYRUM)
        {
            /* staticum locale */
            locus.directum = FALSUM;
            locus.index = _em(d, nodus, MEDULLA_OP_LOCUS,
                MEDULLA_TYPUS_NIHIL, MEDULLA_TYPUS_NIHIL,
                _registrum_temporarium(d),
                medulla_op_symbolum(sedes->index_symboli_moduli),
                medulla_op_nihil(), medulla_op_nihil());
            locus.valida = VERUM;
            redde locus;
        }
        si (sedes != NIHIL)
        {
            locus.directum  = !sedes->est_arca;
            locus.index     = sedes->index_registri;
            locus.valida    = VERUM;
            redde locus;
        }
        si (   symbolum->profunditas > ZEPHYRUM
            && (symbolum->repositio & REPOSITIO_STATICA)
                != ZEPHYRUM)
        {
            redde locus;   /* staticum ante declarationem? */
        }
        si (_mancum_sistere(d, nodus, symbolum))
        {
            redde locus;
        }
        /* globale */
        {
            s32 index_symboli = _symbolum_internare(d, symbolum);

            locus.directum = FALSUM;
            locus.index = _em(d, nodus, MEDULLA_OP_LOCUS,
                MEDULLA_TYPUS_NIHIL, MEDULLA_TYPUS_NIHIL,
                _registrum_temporarium(d),
                medulla_op_symbolum(index_symboli),
                medulla_op_nihil(), medulla_op_nihil());
            locus.valida = VERUM;
            redde locus;
        }
    }
    si (nodus->genus == (s32)SILVA_C89_GENUS_UNARIUM)
    {
        SilvaChorda operator = _tok_textus(
            silva_c89_unarium_tok_operator(nodus));

        si (_op_est(operator, "*"))
        {
            SilvaValor internum_v = silva_c89_unarium_internum(
                nodus);

            locus.directum  = FALSUM;
            locus.index     = _ut_valor(d, internum_v.datum.nodus);
            locus.valida    = VERUM;
            redde locus;
        }
    }
    si (nodus->genus == (s32)SILVA_C89_GENUS_SUBSCRIPTIO)
    {
        SilvaValor basis_v = silva_c89_subscriptio_basis(nodus);
        SilvaValor index_v = silva_c89_subscriptio_index(nodus);
        constans SilvaNodus* basis_n;
        constans SilvaNodus* index_n;
        constans TypusC89* basis_ft;
        s32 mensura;
        s32 basis_registrum;
        MedullaOperandum index_op;
        s32 scalatum;

        si (   basis_v.genus != SILVA_VALOR_NODUS
            || index_v.genus != SILVA_VALOR_NODUS)
        {
            redde locus;
        }
        basis_n   = basis_v.datum.nodus;
        index_n   = index_v.datum.nodus;
        basis_ft  = _typus_finalis(d, _canonicus(basis_n));
        si (!_est_monstratorius(basis_ft))
        {
            /* subscriptio commutativa: i[a] */
            constans SilvaNodus* commutatum = basis_n;

            basis_n   = index_n;
            index_n   = commutatum;
            basis_ft  = _typus_finalis(d, _canonicus(basis_n));
        }
        mensura = _mensura_elementi_monstratoris(d, basis_ft);
        si (mensura <= ZEPHYRUM)
        {
            _sistere(d, nodus, "forma elementi ignota");
            redde locus;
        }
        basis_registrum  = _ut_valor(d, basis_n);
        index_op         = _ut_operandum(d, index_n);
        scalatum = _indicem_scalare(d, nodus, index_op,
            _typus_medullae(_typus_finalis(d, _canonicus(index_n))),
            mensura);
        locus.directum = FALSUM;
        locus.index = _em(d, nodus, MEDULLA_OP_ADDERE,
            MEDULLA_TYPUS_I64, MEDULLA_TYPUS_NIHIL,
            _registrum_temporarium(d),
            medulla_op_registrum(basis_registrum),
            medulla_op_registrum(scalatum), medulla_op_nihil());
        locus.valida = VERUM;
        redde locus;
    }
    si (nodus->genus == (s32)SILVA_C89_GENUS_ACCESSUS)
    {
         SilvaValor basis_v = silva_c89_accessus_basis(nodus);
        SilvaChorda operator = _tok_textus(
            silva_c89_accessus_tok_operator(nodus));
        SilvaChorda titulus = _tok_textus(
            silva_c89_accessus_tok_titulus(nodus));
        constans TypusC89* typus_tag;
                      s32  inscriptio_basis;
                      s32  offset        = ZEPHYRUM;
        constans TypusC89* typus_membri  = NIHIL;

        si (basis_v.genus != SILVA_VALOR_NODUS)
        {
            redde locus;
        }
        si (_op_est(operator, "->"))
        {
            constans TypusC89* basis_ft = _exutus(_typus_finalis(d,
                _canonicus(basis_v.datum.nodus)));

            si (   basis_ft        == NIHIL
                || basis_ft->genus != TYPUS_C89_MONSTRATOR)
            {
                _sistere(d, nodus,
                    "accessus sagittae sine monstratore");
                redde locus;
            }
            typus_tag         = basis_ft->datum.monstrator.internum;
            inscriptio_basis  = _ut_valor(d, basis_v.datum.nodus);
        }
        alioquin
        {
            DemissioLocus locus_basis = _ut_locum(d,
                basis_v.datum.nodus);

            si (locus_basis.valida && !locus_basis.directum)
            {
                inscriptio_basis = locus_basis.index;
            }
            alioquin si (_est_aggregatum(_typus_finalis(d,
                         _canonicus(basis_v.datum.nodus))))
            {
                /* rvalor aggregatus (fructus vocationis, ...):
                 * valor aggregati EST inscriptio eius (conventio -
                 * vide _vocationem, _assignationem) */
                inscriptio_basis = _ut_valor(d,
                    basis_v.datum.nodus);
            }
            alioquin
            {
                _sistere(d, nodus,
                    "accessus sine inscriptione basis");
                redde locus;
            }
            typus_tag = silva_c89_typus_expressionis(d->sem,
                _canonicus(basis_v.datum.nodus));
        }
        si (!_membrum_invenire(d, typus_tag, titulus, &offset,
                &typus_membri))
        {
            _sistere(d, nodus, "accessus structurae incompletae");
            redde locus;
        }
        (vacuum)typus_membri;
        locus.directum = FALSUM;
        locus.index = (offset == ZEPHYRUM) ? inscriptio_basis
            : _em(d, nodus, MEDULLA_OP_ADDERE, MEDULLA_TYPUS_I64,
                  MEDULLA_TYPUS_NIHIL, _registrum_temporarium(d),
                  medulla_op_registrum(inscriptio_basis),
                  medulla_op_immediatum((s64)offset),
                  medulla_op_nihil());
        locus.valida = VERUM;
        redde locus;
    }
    redde locus;
}


/* ==================================================
 * Sententiae
 * ================================================== */

interior vacuum
_lista_sententiarum (
      Demissio* d,
    SilvaValor  lista)
{
    i32 i;
    i32 m = (i32)silva_valor_lista_numerus(lista);

    per (i = ZEPHYRUM; i < m; i++)
    {
        SilvaValor* v = silva_valor_lista_obtinere(lista, i);

        si (v != NIHIL && v->genus == SILVA_VALOR_NODUS)
        {
            _sententiam(d, v->datum.nodus);
        }
    }
}

interior constans SemanticaSymbolum*
_symbolum_lexematis (
    constans Demissio* d,
           SilvaToken* lexema)
{
    redde (constans SemanticaSymbolum*)_tabulam_invenire(
        d->lexemata, (constans vacuum*)lexema);
}

/* congeries localis: imagine statica + copia si constans;
 * aliter zeri + copia + scripturae elementorum */
interior vacuum
_congeriem_localem (
               Demissio* d,
                    s32  inscriptio,
      constans TypusC89* typus,
    constans SilvaNodus* congeries)
{
    constans TypusC89* exutus = _exutus(typus);
    SilvaValor elementa = silva_c89_congeries_elementa(congeries);
    i32 i;
    i32 m = (i32)silva_valor_lista_numerus(elementa);
    s32 a = ZEPHYRUM;

    per (i = ZEPHYRUM; i < m; i++)
    {
        SilvaValor* v = silva_valor_lista_obtinere(elementa,
            (unsigned int)i);
          constans TypusC89* finis   = NIHIL;
                        s32  offset  = ZEPHYRUM;
        constans SilvaNodus* elementum;

        si (v == NIHIL || v->genus != SILVA_VALOR_NODUS)
        {
            perge;
        }
        elementum = _canonicus(v->datum.nodus);
        si (exutus->genus == TYPUS_C89_ACIES)
        {
            s32 mensura = _mensura_typi(d,
                exutus->datum.acies.elementum);

            si (mensura <= ZEPHYRUM)
            {
                _sistere(d, congeries, "forma elementi ignota");
                redde;
            }
            finis   = exutus->datum.acies.elementum;
            offset  = a * mensura;
        }
        alioquin si (exutus->genus == TYPUS_C89_STRUCTURA)
        {
            si (   _mensura_typi(d, exutus) < ZEPHYRUM
                || a >= (s32)exutus->datum.tag.numerus_membrorum)
            {
                _sistere(d, congeries, "congeries ultra membra");
                redde;
            }
            finis   = exutus->datum.tag.membra[a].typus;
            offset  = (s32)exutus->datum.tag.membra[a].offset;
        }
        alioquin si (exutus->genus == TYPUS_C89_UNIO)
        {
            si (a > ZEPHYRUM)
            {
                frange;
            }
            finis = exutus->datum.tag.membra[ZEPHYRUM].typus;
        }
        alioquin
        {
            finis = exutus;
        }
        {
            s32 sedes_elementi = (offset == ZEPHYRUM) ? inscriptio
                : _em(d, elementum, MEDULLA_OP_ADDERE,
                      MEDULLA_TYPUS_I64, MEDULLA_TYPUS_NIHIL,
                      _registrum_temporarium(d),
                      medulla_op_registrum(inscriptio),
                      medulla_op_immediatum((s64)offset),
                      medulla_op_nihil());

            si (elementum->genus == (s32)SILVA_C89_GENUS_CONGERIES)
            {
                _congeriem_localem(d, sedes_elementi, finis,
                    elementum);
            }
            alioquin
            {
                s32 mt = _typus_medullae(finis);

                si (mt < ZEPHYRUM)
                {
                    _sistere(d, elementum,
                        "elementum congeriei non scalare");
                }
                alioquin
                {
                    MedullaOperandum fons = _ut_operandum(d,
                        elementum);

                    (vacuum)_em(d, elementum, MEDULLA_OP_SCRIBERE,
                        mt, MEDULLA_TYPUS_NIHIL, -I,
                        medulla_op_registrum(sedes_elementi), fons,
                        medulla_op_nihil());
                }
            }
        }
        a++;
    }
}

/* initiator localis non scalaris (congeries / chorda in aciem) */
interior vacuum
_initiatorem_aggregatum (
                      Demissio* d,
                 DemissioSedes* sedes,
    constans SemanticaSymbolum* symbolum,
           constans SilvaNodus* initiator)
{
    s32 mensura = _mensura_completa(d, symbolum->typus, initiator);
    constans SilvaNodus* canonicus = _canonicus(initiator);

    si (mensura <= ZEPHYRUM || !sedes->est_arca)
    {
        _sistere(d, initiator, "forma aggregati ignota");
        redde;
    }
    /* chorda in aciem characterum: datum plenum + copia */
    si (canonicus->genus == (s32)SILVA_C89_GENUS_FOLIUM_CHORDA)
    {
        s32 index_symboli = _datum_chordae_mensurae(d, canonicus,
            mensura);

        si (index_symboli < ZEPHYRUM)
        {
            _sistere(d, initiator, "chorda indecodabilis");
            redde;
        }
        {
            s32 fons = _em(d, initiator, MEDULLA_OP_LOCUS,
                MEDULLA_TYPUS_NIHIL, MEDULLA_TYPUS_NIHIL,
                _registrum_temporarium(d),
                medulla_op_symbolum(index_symboli),
                medulla_op_nihil(), medulla_op_nihil());

            (vacuum)_em(d, initiator, MEDULLA_OP_COPIA,
                MEDULLA_TYPUS_NIHIL, MEDULLA_TYPUS_NIHIL, -I,
                medulla_op_registrum(sedes->index_registri),
                medulla_op_registrum(fons),
                medulla_op_immediatum((s64)mensura));
        }
        redde;
    }
    si (canonicus->genus != (s32)SILVA_C89_GENUS_CONGERIES)
    {
        _sistere(d, initiator, "initiator aggregati ignotus");
        redde;
    }
    si (_constans_est(d, symbolum->typus, canonicus))
    {
        /* imago statica integra + copia una */
              OfficinaChorda  titulus = _titulum_dati(d, "congeries");
        MedullaDatum* datum = medulla_datum_creare(d->modulus,
            titulus, (i32)mensura,
            (i32)_exutus(symbolum->typus)->ordinatio);

        si (   datum != NIHIL
            && _imaginem_scribere(d, datum, ZEPHYRUM,
                   symbolum->typus, canonicus))
        {
            s32 index_symboli = medulla_symbolum_internare(
                d->modulus, titulus);
            s32 fons = _em(d, initiator, MEDULLA_OP_LOCUS,
                MEDULLA_TYPUS_NIHIL, MEDULLA_TYPUS_NIHIL,
                _registrum_temporarium(d),
                medulla_op_symbolum(index_symboli),
                medulla_op_nihil(), medulla_op_nihil());

            (vacuum)_em(d, initiator, MEDULLA_OP_COPIA,
                MEDULLA_TYPUS_NIHIL, MEDULLA_TYPUS_NIHIL, -I,
                medulla_op_registrum(sedes->index_registri),
                medulla_op_registrum(fons),
                medulla_op_immediatum((s64)mensura));
            redde;
        }
        /* cadit ad viam infra */
    }
    /* zeri + copia (C89: membra intacta zephyrum) + scripturae */
    {
              OfficinaChorda  titulus = _titulum_dati(d, "zeri");
        MedullaDatum* datum = medulla_datum_creare(d->modulus,
            titulus, (i32)mensura, I);

        si (datum != NIHIL)
        {
            s32 index_symboli = medulla_symbolum_internare(
                d->modulus, titulus);
            s32 fons = _em(d, initiator, MEDULLA_OP_LOCUS,
                MEDULLA_TYPUS_NIHIL, MEDULLA_TYPUS_NIHIL,
                _registrum_temporarium(d),
                medulla_op_symbolum(index_symboli),
                medulla_op_nihil(), medulla_op_nihil());

            (vacuum)_em(d, initiator, MEDULLA_OP_COPIA,
                MEDULLA_TYPUS_NIHIL, MEDULLA_TYPUS_NIHIL, -I,
                medulla_op_registrum(sedes->index_registri),
                medulla_op_registrum(fons),
                medulla_op_immediatum((s64)mensura));
        }
    }
    _congeriem_localem(d, sedes->index_registri, symbolum->typus,
        canonicus);
}

/* staticum locale: datum moduli nomine presso $functio.titulus */
interior vacuum
_staticum_locale (
                      Demissio* d,
    constans SemanticaSymbolum* symbolum,
           constans SilvaNodus* nodus,
           constans SilvaNodus* initiator)
{
    character littera[CXXVIII];
       OfficinaChorda titulus;
          i32 scriptum = ZEPHYRUM;
          i32 caput_f;
          i32 caput_s;
    MedullaDatum* datum;
    s32 mensura = _mensura_completa(d, symbolum->typus, initiator);
    s32 index_symboli;

    si (mensura <= ZEPHYRUM)
    {
        _sistere(d, nodus, "forma statici localis ignota");
        redde;
    }
    caput_f = (d->functio->titulus.mensura < XL)
        ? (i32)d->functio->titulus.mensura : XL;
    caput_s = (symbolum->titulus.mensura < XL)
        ? (i32)symbolum->titulus.mensura : XL;
    memcpy(littera, d->functio->titulus.datum,
        (memoriae_index)caput_f);
    scriptum           = caput_f;
    littera[scriptum]  = '.';
    scriptum++;
    memcpy(littera + scriptum, symbolum->titulus.datum,
        (memoriae_index)caput_s);
    scriptum         += caput_s;
    titulus.datum    = (i8*)littera;
    titulus.mensura  = scriptum;
    titulus          = officina_chorda_transcribere(titulus, d->piscina);

    /* collisio (statica eiusdem nominis in scopis fratribus) ->
     * suffixum */
    index_symboli = medulla_symbolum_internare(d->modulus, titulus);
    si (medulla_symbolum_obtinere(d->modulus, index_symboli)->genus
        != (s32)MEDULLA_SYMBOLUM_EXTERNUM)
    {
        character alterum[CXXVIII];
           OfficinaChorda secunda;
              s32 n = (s32)sprintf(alterum, "%.*s_%d", (int)scriptum,
                  littera, (int)d->numerator_datorum);

        d->numerator_datorum++;
        secunda.datum    = (i8*)alterum;
        secunda.mensura  = (i32)n;
        titulus          = officina_chorda_transcribere(secunda, d->piscina);
        index_symboli = medulla_symbolum_internare(d->modulus,
            titulus);
    }
    datum = medulla_datum_creare(d->modulus, titulus, (i32)mensura,
        (i32)_ordinatio_typi(d, symbolum->typus));
    si (datum == NIHIL)
    {
        _sistere(d, nodus, "staticum locale sine dato");
        redde;
    }
    si (   initiator != NIHIL
        && !_imaginem_scribere(d, datum, ZEPHYRUM, symbolum->typus,
               initiator))
    {
        _notare(d, nodus, "initiator staticus inaestimabilis");
    }
    {
        DemissioSedes* sedes = _sedem_creare(d, symbolum, -I,
            VERUM);

        si (sedes != NIHIL)
        {
            sedes->index_symboli_moduli = index_symboli;
        }
    }
}

interior vacuum
_declarationem (
               Demissio* d,
    constans SilvaNodus* nodus)
{
    SilvaValor declaratores = silva_c89_declaratio_declaratores(
        nodus);
    i32 i;
    i32 m = (i32)silva_valor_lista_numerus(declaratores);

    per (i = ZEPHYRUM; i < m; i++)
    {
        SilvaValor* v = silva_valor_lista_obtinere(declaratores, i);
        constans SilvaNodus* elementum;
        constans SilvaNodus* initiator = NIHIL;
        SilvaToken* lexema;
        constans SemanticaSymbolum* symbolum;
        DemissioSedes* sedes;

        si (v == NIHIL || v->genus != SILVA_VALOR_NODUS)
        {
            perge;
        }
        elementum = _canonicus(v->datum.nodus);
        si (elementum->genus
            == (s32)SILVA_C89_GENUS_DECLARATOR_INITIATUS)
        {
            SilvaValor init_v =
                silva_c89_declarator_initiatus_initiator(
                elementum);

            si (init_v.genus == SILVA_VALOR_NODUS)
            {
                initiator = init_v.datum.nodus;
            }
        }
        lexema = silva_c89_declaratoris_titulus(elementum);
        si (lexema == NIHIL)
        {
            perge;
        }
        symbolum = _symbolum_lexematis(d, lexema);
        si (   symbolum        == NIHIL
            || symbolum->genus == (int)SYMBOLUM_TYPEDEF)
        {
            perge;
        }
        si ((symbolum->repositio & REPOSITIO_STATICA) != ZEPHYRUM)
        {
            _staticum_locale(d, symbolum, nodus, initiator);
            perge;
        }
        sedes = _sedem_symboli(d, symbolum);
        si (sedes == NIHIL || initiator == NIHIL)
        {
            perge;
        }
        si (   _canonicus(initiator)->genus
                == (s32)SILVA_C89_GENUS_CONGERIES
            || (_canonicus(initiator)->genus
                    == (s32)SILVA_C89_GENUS_FOLIUM_CHORDA
                && _exutus(symbolum->typus) != NIHIL
                && _exutus(symbolum->typus)->genus
                    == TYPUS_C89_ACIES))
        {
            _initiatorem_aggregatum(d, sedes, symbolum, initiator);
            perge;
        }
        {
                         s32 mt = _typus_medullae(symbolum->typus);
            MedullaOperandum fons;

            si (   mt < ZEPHYRUM && _est_aggregatum(symbolum->typus)
                && sedes->est_arca)
            {
                /* initiator aggregati: copia ex inscriptione */
                s32 mensura = _mensura_typi(d, symbolum->typus);
                s32 origo_valoris;

                si (mensura <= ZEPHYRUM)
                {
                    _sistere(d, nodus, "forma aggregati ignota");
                    perge;
                }
                origo_valoris = _ut_valor(d, initiator);
                (vacuum)_em(d, nodus, MEDULLA_OP_COPIA,
                    MEDULLA_TYPUS_NIHIL, MEDULLA_TYPUS_NIHIL, -I,
                    medulla_op_registrum(sedes->index_registri),
                    medulla_op_registrum(origo_valoris),
                    medulla_op_immediatum((s64)mensura));
                perge;
            }
            fons = _ut_operandum(d, initiator);
            si (mt < ZEPHYRUM)
            {
                _sistere(d, nodus,
                    "initiator aggregati sine congerie");
                perge;
            }
            si (sedes->est_arca)
            {
                (vacuum)_em(d, nodus, MEDULLA_OP_SCRIBERE, mt,
                    MEDULLA_TYPUS_NIHIL, -I,
                    medulla_op_registrum(sedes->index_registri),
                    fons, medulla_op_nihil());
            }
            alioquin
            {
                (vacuum)_movere(d, nodus, mt, sedes->index_registri,
                    fons);
            }
        }
    }
}

interior s32
_bloccum_tituli (
       Demissio* d,
    SilvaChorda  titulus)
{
    character littera[LXIV];
       OfficinaChorda quaesitum;
          i32 caput = (titulus.mensura < LX) ? titulus.mensura : LX;
          i32 i;
          i32 m;

    littera[ZEPHYRUM]  = 'l';
    littera[I]         = '_';
    memcpy(littera + II, titulus.datum, (memoriae_index)caput);
    quaesitum.datum    = (i8*)littera;
    quaesitum.mensura  = caput + II;

    m = officina_xar_numerus(d->functio->blocci);
    per (i = ZEPHYRUM; i < m; i++)
    {
        constans MedullaBloccus* bloccus =
            (constans MedullaBloccus*)officina_xar_obtinere(
                d->functio->blocci, i);

        si (   bloccus->titulus.mensura == quaesitum.mensura
            && memcmp(bloccus->titulus.datum, quaesitum.datum,
                   (memoriae_index)quaesitum.mensura) == ZEPHYRUM)
        {
            redde (s32)i;
        }
    }
    redde medulla_bloccum_creare(d->functio,
        officina_chorda_transcribere(quaesitum, d->piscina));
}

interior vacuum
_commutationem (
               Demissio* d,
    constans SilvaNodus* nodus)
{
    SilvaValor discrimen_v  = silva_c89_commutatio_discrimen(nodus);
    SilvaValor corpus_v     = silva_c89_commutatio_corpus(nodus);
    constans SilvaNodus* corpus;
    SilvaValor elementa;
    s32 discrimen;
    s32 mt = _typus_medullae(_typus_finalis(d,
        _canonicus(discrimen_v.datum.nodus)));
    s32 b_finis;
    s32 b_ordinarius = -I;
    s32 frange_prior = d->frange_finis;
    i32 i;
    i32 m;

    si (corpus_v.genus != SILVA_VALOR_NODUS)
    {
        _sistere(d, nodus, "commutatio sine corpore");
        redde;
    }
    corpus = _canonicus(corpus_v.datum.nodus);
    si (corpus->genus != (s32)SILVA_C89_GENUS_CORPUS)
    {
        _sistere(d, nodus, "corpus commutationis non compositum");
        redde;
    }
    elementa         = silva_c89_corpus_elementa(corpus);
    m                = (i32)silva_valor_lista_numerus(elementa);
    discrimen        = _ut_valor(d, discrimen_v.datum.nodus);
    b_finis          = _bloccum_novum(d, "comm_finis");
    d->frange_finis  = b_finis;

    /* transitus primus: bloccos casuum creare + dispensationem
     * emittere (catena comparationum - tabula saliendi parcata) */
    {
        OfficinaXar* blocci_casuum = officina_xar_creare(d->piscina,
            (i32)magnitudo(s32));

        per (i = ZEPHYRUM; i < m; i++)
        {
            SilvaValor* v = silva_valor_lista_obtinere(elementa, i);
            constans SilvaNodus* elementum;
            s32* sedes_blocci;

            si (v == NIHIL || v->genus != SILVA_VALOR_NODUS)
            {
                perge;
            }
            elementum = _canonicus(v->datum.nodus);
            si (elementum->genus == (s32)SILVA_C89_GENUS_CASUS)
            {
                       s64 valor    = 0;
                       s32 b_casus  = _bloccum_novum(d, "comm_casus");
                SilvaValor valor_v = silva_c89_casus_valor(
                    elementum);
                s32 probatum;

                sedes_blocci   = (s32*)officina_xar_addere(blocci_casuum);
                *sedes_blocci  = b_casus;
                si (!silva_c89_constans_aestimare(d->sem,
                        valor_v.datum.nodus, &valor))
                {
                    _sistere(d, elementum, "casus inaestimabilis");
                    perge;
                }
                probatum = _em(d, elementum, MEDULLA_OP_AEQUALIS,
                    (mt >= ZEPHYRUM) ? mt : MEDULLA_TYPUS_S32,
                    MEDULLA_TYPUS_NIHIL, _registrum_temporarium(d),
                    medulla_op_registrum(discrimen),
                    medulla_op_immediatum(valor),
                    medulla_op_nihil());
                {
                    s32 b_proximus = _bloccum_novum(d,
                        "comm_proba");

                    _ramus(d, elementum,
                        medulla_op_registrum(probatum), b_casus,
                        b_proximus);
                    d->bloccus = b_proximus;
                }
            }
            alioquin si (elementum->genus
                         == (s32)SILVA_C89_GENUS_ORDINARIUS)
            {
                b_ordinarius   = _bloccum_novum(d, "comm_ordinarius");
                sedes_blocci   = (s32*)officina_xar_addere(blocci_casuum);
                *sedes_blocci  = b_ordinarius;
            }
            alioquin
            {
                sedes_blocci   = (s32*)officina_xar_addere(blocci_casuum);
                *sedes_blocci  = -I;
            }
        }
        _salire_si_vivus(d, (b_ordinarius >= ZEPHYRUM)
            ? b_ordinarius : b_finis);

        /* transitus alter: corpora ordine fontis (perlapsus) */
        {
            i32 a = ZEPHYRUM;

            per (i = ZEPHYRUM; i < m; i++)
            {
                SilvaValor* v = silva_valor_lista_obtinere(elementa,
                    i);
                constans SilvaNodus* elementum;

                si (v == NIHIL || v->genus != SILVA_VALOR_NODUS)
                {
                    perge;
                }
                elementum = _canonicus(v->datum.nodus);
                si (   elementum->genus == (s32)SILVA_C89_GENUS_CASUS
                    || elementum->genus
                        == (s32)SILVA_C89_GENUS_ORDINARIUS)
                {
                    s32* b = (s32*)officina_xar_obtinere(blocci_casuum,
                        (i32)a);

                    a++;
                    si (b == NIHIL || *b < ZEPHYRUM)
                    {
                        perge;
                    }
                    _salire_si_vivus(d, *b);   /* perlapsus */
                    d->bloccus = *b;
                    si (elementum->genus
                        == (s32)SILVA_C89_GENUS_CASUS)
                    {
                        _lista_sententiarum(d,
                            silva_c89_casus_sententiae(elementum));
                    }
                    alioquin
                    {
                        _lista_sententiarum(d,
                            silva_c89_ordinarius_sententiae(
                                elementum));
                    }
                }
                alioquin
                {
                    a++;
                    _sententiam(d, elementum);
                }
            }
        }
    }
    _salire_si_vivus(d, b_finis);
    d->bloccus       = b_finis;
    d->frange_finis  = frange_prior;
}

interior vacuum
_sententiam (
               Demissio* d,
    constans SilvaNodus* nodus)
{
    nodus = _canonicus(nodus);
    si (nodus == NIHIL)
    {
        redde;
    }
    commutatio (nodus->genus)
    {
        casus (s32)SILVA_C89_GENUS_CORPUS:
        {
            _lista_sententiarum(d, silva_c89_corpus_elementa(nodus));
            redde;
        }
        casus (s32)SILVA_C89_GENUS_SENTENTIA_VACUA:
        {
            redde;
        }
        casus (s32)SILVA_C89_GENUS_DECLARATIO:
        {
            _declarationem(d, nodus);
            redde;
        }
        casus (s32)SILVA_C89_GENUS_SENTENTIA_EXPRESSIONIS:
        {
            SilvaValor v = silva_c89_sententia_expressionis_expressio(
                nodus);

            si (v.genus == SILVA_VALOR_NODUS)
            {
                (vacuum)_ut_operandum(d, v.datum.nodus);
            }
            redde;
        }
        casus (s32)SILVA_C89_GENUS_SI:
        {
            SilvaValor cond_v   = silva_c89_si_conditio(nodus);
            SilvaValor cons_v   = silva_c89_si_consequens(nodus);
            SilvaValor alio_v   = silva_c89_si_alioquin(nodus);
            b32 habet_alioquin  = (alio_v.genus == SILVA_VALOR_NODUS);
            s32 b_verum         = _bloccum_novum(d, "si_verum");
            s32 b_falsum = habet_alioquin
                ? _bloccum_novum(d, "si_falsum") : -I;
            s32 b_finis   = _bloccum_novum(d, "si_finis");
            s32 conditio  = _conditionem(d, cond_v.datum.nodus);

            _ramus(d, nodus, medulla_op_registrum(conditio),
                b_verum, habet_alioquin ? b_falsum : b_finis);
            d->bloccus = b_verum;
            si (cons_v.genus == SILVA_VALOR_NODUS)
            {
                _sententiam(d, cons_v.datum.nodus);
            }
            _salire_si_vivus(d, b_finis);
            si (habet_alioquin)
            {
                d->bloccus = b_falsum;
                _sententiam(d, alio_v.datum.nodus);
                _salire_si_vivus(d, b_finis);
            }
            d->bloccus = b_finis;
            redde;
        }
        casus (s32)SILVA_C89_GENUS_DUM:
        {
            s32 b_proba       = _bloccum_novum(d, "dum_proba");
            s32 b_corpus      = _bloccum_novum(d, "dum_corpus");
            s32 b_finis       = _bloccum_novum(d, "dum_finis");
            s32 frange_prior  = d->frange_finis;
            s32 perge_prior   = d->perge_finis;

            _salire_si_vivus(d, b_proba);
            d->bloccus = b_proba;
            {
                SilvaValor cond_v    = silva_c89_dum_conditio(nodus);
                       s32 conditio  = _conditionem(d,
                           cond_v.datum.nodus);

                _ramus(d, nodus, medulla_op_registrum(conditio),
                    b_corpus, b_finis);
            }
            d->bloccus       = b_corpus;
            d->frange_finis  = b_finis;
            d->perge_finis   = b_proba;
            {
                SilvaValor corpus_v = silva_c89_dum_corpus(nodus);

                si (corpus_v.genus == SILVA_VALOR_NODUS)
                {
                    _sententiam(d, corpus_v.datum.nodus);
                }
            }
            _salire_si_vivus(d, b_proba);
            d->frange_finis  = frange_prior;
            d->perge_finis   = perge_prior;
            d->bloccus       = b_finis;
            redde;
        }
        casus (s32)SILVA_C89_GENUS_FAC_DUM:
        {
            s32 b_corpus      = _bloccum_novum(d, "fac_corpus");
            s32 b_proba       = _bloccum_novum(d, "fac_proba");
            s32 b_finis       = _bloccum_novum(d, "fac_finis");
            s32 frange_prior  = d->frange_finis;
            s32 perge_prior   = d->perge_finis;

            _salire_si_vivus(d, b_corpus);
            d->bloccus       = b_corpus;
            d->frange_finis  = b_finis;
            d->perge_finis   = b_proba;
            {
                SilvaValor corpus_v = silva_c89_fac_dum_corpus(
                    nodus);

                si (corpus_v.genus == SILVA_VALOR_NODUS)
                {
                    _sententiam(d, corpus_v.datum.nodus);
                }
            }
            _salire_si_vivus(d, b_proba);
            d->bloccus = b_proba;
            {
                SilvaValor cond_v = silva_c89_fac_dum_conditio(
                    nodus);
                s32 conditio = _conditionem(d, cond_v.datum.nodus);

                _ramus(d, nodus, medulla_op_registrum(conditio),
                    b_corpus, b_finis);
            }
            d->frange_finis  = frange_prior;
            d->perge_finis   = perge_prior;
            d->bloccus       = b_finis;
            redde;
        }
        casus (s32)SILVA_C89_GENUS_PER:
        {
            SilvaValor clausula_v = silva_c89_per_clausula(nodus);
            constans SilvaNodus* clausula = (clausula_v.genus
                == SILVA_VALOR_NODUS)
                ? _canonicus(clausula_v.datum.nodus) : NIHIL;
            s32 b_proba       = _bloccum_novum(d, "per_proba");
            s32 b_corpus      = _bloccum_novum(d, "per_corpus");
            s32 b_passus      = _bloccum_novum(d, "per_passus");
            s32 b_finis       = _bloccum_novum(d, "per_finis");
            s32 frange_prior  = d->frange_finis;
            s32 perge_prior   = d->perge_finis;

            si (clausula != NIHIL)
            {
                SilvaValor initium_v = silva_c89_per_clausula_initium(
                    clausula);

                si (initium_v.genus == SILVA_VALOR_NODUS)
                {
                    constans SilvaNodus* initium = _canonicus(
                        initium_v.datum.nodus);

                    si (initium->genus
                        == (s32)SILVA_C89_GENUS_DECLARATIO)
                    {
                        _declarationem(d, initium);   /* C99-forma
                                                       * tolerata */
                    }
                    alioquin
                    {
                        (vacuum)_ut_operandum(d, initium);
                    }
                }
            }
            _salire_si_vivus(d, b_proba);
            d->bloccus = b_proba;
            {
                SilvaValor cond_v;

                cond_v.genus = SILVA_VALOR_NIHIL;
                si (clausula != NIHIL)
                {
                    cond_v = silva_c89_per_clausula_conditio(
                        clausula);
                }
                si (cond_v.genus == SILVA_VALOR_NODUS)
                {
                    s32 conditio = _conditionem(d, cond_v.datum.nodus);

                    _ramus(d, nodus, medulla_op_registrum(conditio),
                        b_corpus, b_finis);
                }
                alioquin
                {
                    _salire_si_vivus(d, b_corpus);
                }
            }
            d->bloccus       = b_corpus;
            d->frange_finis  = b_finis;
            d->perge_finis   = b_passus;
            {
                SilvaValor corpus_v = silva_c89_per_corpus(nodus);

                si (corpus_v.genus == SILVA_VALOR_NODUS)
                {
                    _sententiam(d, corpus_v.datum.nodus);
                }
            }
            _salire_si_vivus(d, b_passus);
            d->bloccus = b_passus;
            si (clausula != NIHIL)
            {
                SilvaValor passus_v = silva_c89_per_clausula_passus(
                    clausula);

                si (passus_v.genus == SILVA_VALOR_NODUS)
                {
                    (vacuum)_ut_operandum(d, passus_v.datum.nodus);
                }
            }
            _salire_si_vivus(d, b_proba);
            d->frange_finis  = frange_prior;
            d->perge_finis   = perge_prior;
            d->bloccus       = b_finis;
            redde;
        }
        casus (s32)SILVA_C89_GENUS_COMMUTATIO:
        {
            _commutationem(d, nodus);
            redde;
        }
        casus (s32)SILVA_C89_GENUS_TITULATUM:
        {
            SilvaChorda titulus = _tok_textus(
                silva_c89_titulatum_tok_titulus(nodus));
                   s32 b = _bloccum_tituli(d, titulus);
            SilvaValor sententia_v = silva_c89_titulatum_sententia(
                nodus);

            _salire_si_vivus(d, b);
            d->bloccus = b;
            si (sententia_v.genus == SILVA_VALOR_NODUS)
            {
                _sententiam(d, sententia_v.datum.nodus);
            }
            redde;
        }
        casus (s32)SILVA_C89_GENUS_SALTA:
        {
            SilvaChorda titulus = _tok_textus(
                silva_c89_salta_tok_destinatio(nodus));
            s32 b = _bloccum_tituli(d, titulus);

            _salire_si_vivus(d, b);
            redde;
        }
        casus (s32)SILVA_C89_GENUS_FRANGE:
        {
            si (d->frange_finis >= ZEPHYRUM)
            {
                _salire_si_vivus(d, d->frange_finis);
            }
            alioquin
            {
                _sistere(d, nodus, "frange extra ansam");
            }
            redde;
        }
        casus (s32)SILVA_C89_GENUS_PERGE:
        {
            si (d->perge_finis >= ZEPHYRUM)
            {
                _salire_si_vivus(d, d->perge_finis);
            }
            alioquin
            {
                _sistere(d, nodus, "perge extra ansam");
            }
            redde;
        }
        casus (s32)SILVA_C89_GENUS_REDDE:
        {
                  SilvaValor valor_v  = silva_c89_redde_valor(nodus);
            MedullaOperandum a        = medulla_op_nihil();

            si (   valor_v.genus    == SILVA_VALOR_NODUS
                && d->reditus_index >= ZEPHYRUM)
            {
                /* reditus aggregatus: copia in destinationem
                 * (conventio C7), redde sine valore */
                s32 fons = _ut_valor(d, valor_v.datum.nodus);

                si (d->reditus_mensura > ZEPHYRUM)
                {
                    (vacuum)_em(d, nodus, MEDULLA_OP_COPIA,
                        MEDULLA_TYPUS_NIHIL, MEDULLA_TYPUS_NIHIL,
                        -I,
                        medulla_op_registrum(d->reditus_index),
                        medulla_op_registrum(fons),
                        medulla_op_immediatum(
                            (s64)d->reditus_mensura));
                }
                alioquin
                {
                    _sistere(d, nodus, "forma reditus ignota");
                }
            }
            alioquin si (valor_v.genus == SILVA_VALOR_NODUS)
            {
                a = _ut_operandum(d, valor_v.datum.nodus);
            }
            (vacuum)_em(d, nodus, MEDULLA_OP_REDDE,
                MEDULLA_TYPUS_NIHIL, MEDULLA_TYPUS_NIHIL, -I, a,
                medulla_op_nihil(), medulla_op_nihil());
            redde;
        }
        casus (s32)SILVA_C89_GENUS_CONDITIONALIS:
        {
            SilvaValor rami = silva_c89_conditionalis_rami(nodus);
                   i32 i;
                   i32 m = (i32)silva_valor_lista_numerus(rami);

            per (i = ZEPHYRUM; i < m; i++)
            {
                SilvaValor* v = silva_valor_lista_obtinere(rami, i);

                si (   v != NIHIL && v->genus == SILVA_VALOR_NODUS
                    && v->datum.nodus->genus
                        == (s32)SILVA_C89_GENUS_RAMUS_SUMPTUS)
                {
                    _lista_sententiarum(d,
                        silva_c89_ramus_sumptus_contentum(
                            v->datum.nodus));
                }
            }
            redde;
        }
        casus (s32)SILVA_C89_GENUS_ERROR:
        {
            redde;   /* corpus sine erroribus; robustitas */
        }
        ordinarius:
        {
            character causa[LXIV];

            sprintf(causa, "sententia generis ignoti (%d)",
                (int)nodus->genus);
            _sistere(d, nodus, causa);
            redde;
        }
    }
}


/* ==================================================
 * Praecursus: symbola inscriptione capta + locales colligere
 * ================================================== */

interior vacuum
_praecursum (
               Demissio* d,
    constans SilvaNodus* nodus,
                    OfficinaXar* locales)
{
    i32 i;

    nodus = _canonicus(nodus);
    si (nodus == NIHIL)
    {
        redde;
    }
    si (nodus->genus == (s32)SILVA_C89_GENUS_DECLARATIO)
    {
        SilvaValor declaratores = silva_c89_declaratio_declaratores(
            nodus);
        i32 m = (i32)silva_valor_lista_numerus(declaratores);
        i32 k;

        per (k = ZEPHYRUM; k < m; k++)
        {
            SilvaValor* v = silva_valor_lista_obtinere(declaratores,
                k);
            constans SilvaNodus* elementum;
            constans SilvaNodus* initiator = NIHIL;
            SilvaToken* lexema;
            constans SemanticaSymbolum* symbolum;

            si (v == NIHIL || v->genus != SILVA_VALOR_NODUS)
            {
                perge;
            }
            elementum = _canonicus(v->datum.nodus);
            si (elementum->genus
                == (s32)SILVA_C89_GENUS_DECLARATOR_INITIATUS)
            {
                SilvaValor init_v =
                    silva_c89_declarator_initiatus_initiator(
                        elementum);

                si (init_v.genus == SILVA_VALOR_NODUS)
                {
                    initiator = init_v.datum.nodus;
                }
            }
            lexema = silva_c89_declaratoris_titulus(elementum);
            si (lexema == NIHIL)
            {
                perge;
            }
            symbolum = _symbolum_lexematis(d, lexema);
            si (   symbolum        != NIHIL
                && symbolum->genus != (int)SYMBOLUM_TYPEDEF
                && (symbolum->repositio & REPOSITIO_STATICA)
                    == ZEPHYRUM
                && symbolum->profunditas > ZEPHYRUM)
            {
                DemissioLocale* locale =
                    (DemissioLocale*)officina_xar_addere(locales);

                si (locale != NIHIL)
                {
                    locale->symbolum   = symbolum;
                    locale->initiator  = initiator;
                }
            }
        }
    }
    si (nodus->genus == (s32)SILVA_C89_GENUS_UNARIUM)
    {
        SilvaChorda operator = _tok_textus(
            silva_c89_unarium_tok_operator(nodus));

        si (_op_est(operator, "&"))
        {
            constans SilvaNodus* basis = NIHIL;
                     SilvaValor  v = silva_c89_unarium_internum(nodus);

            si (v.genus == SILVA_VALOR_NODUS)
            {
                basis = _canonicus(v.datum.nodus);
            }
            dum (basis != NIHIL)
            {
                si (basis->genus == (s32)SILVA_C89_GENUS_PARENTHESIS)
                {
                    v = silva_c89_parenthesis_internum(basis);
                }
                alioquin si (basis->genus
                             == (s32)SILVA_C89_GENUS_SUBSCRIPTIO)
                {
                    v = silva_c89_subscriptio_basis(basis);
                }
                alioquin si (   basis->genus
                             == (s32)SILVA_C89_GENUS_ACCESSUS
                             && _op_est(_tok_textus(
                             silva_c89_accessus_tok_operator(basis)),
                             "."))
                {
                    v = silva_c89_accessus_basis(basis);
                }
                alioquin
                {
                    frange;
                }
                basis = (v.genus == SILVA_VALOR_NODUS)
                    ? _canonicus(v.datum.nodus) : NIHIL;
            }
            si (   basis != NIHIL && basis->genus
                == (s32)SILVA_C89_GENUS_FOLIUM_IDENTIFICATOR)
            {
                constans SemanticaSymbolum* symbolum =
                    silva_c89_symbolum_nodi(d->sem, basis);

                si (   symbolum != NIHIL
                    && symbolum->profunditas > ZEPHYRUM)
                {
                    _tabulam_ponere(d, d->capti,
                        (constans vacuum*)symbolum,
                        _sine_constante((constans vacuum*)symbolum));
                }
            }
        }
    }
    /* recursio generalis per loci (NODUS + elementa listarum) */
    per (i = ZEPHYRUM; i < (i32)nodus->numerus_locorum; i++)
    {
        constans SilvaValor* v = &nodus->loci[i];

        si (v->genus == SILVA_VALOR_NODUS)
        {
            _praecursum(d, v->datum.nodus, locales);
        }
        alioquin si (v->genus == SILVA_VALOR_LISTA)
        {
            i32 k;
            i32 m = (i32)silva_valor_lista_numerus(*v);

            per (k = ZEPHYRUM; k < m; k++)
            {
                SilvaValor* e = silva_valor_lista_obtinere(*v,
                    (unsigned int)k);

                si (e != NIHIL && e->genus == SILVA_VALOR_NODUS)
                {
                    _praecursum(d, e->datum.nodus, locales);
                }
            }
        }
    }
}


/* ==================================================
 * Functio
 * ================================================== */

interior constans SilvaNodus*
_declarator_functionis_invenire (
    constans SilvaNodus* declarator)
{
    s32 custos = ZEPHYRUM;

    declarator = _canonicus(declarator);
    dum (declarator != NIHIL && custos < XXXII)
    {
        SilvaValor v;

        custos++;
        commutatio (declarator->genus)
        {
            casus (s32)SILVA_C89_GENUS_DECLARATOR_FUNCTIONIS:
            {
                redde declarator;
            }
            casus (s32)SILVA_C89_GENUS_DECLARATOR_MONSTRATOR:
            {
                v = silva_c89_declarator_monstrator_internum(
                    declarator);
                frange;
            }
            casus (s32)SILVA_C89_GENUS_DECLARATOR_INITIATUS:
            {
                v = silva_c89_declarator_initiatus_declarator(
                    declarator);
                frange;
            }
            casus (s32)SILVA_C89_GENUS_PARENTHESIS:
            {
                v = silva_c89_parenthesis_internum(declarator);
                frange;
            }
            casus (s32)SILVA_C89_GENUS_DECLARATOR_ACIEI:
            {
                v = silva_c89_declarator_aciei_internum(declarator);
                frange;
            }
            ordinarius:
            {
                redde NIHIL;
            }
        }
        declarator = (v.genus == SILVA_VALOR_NODUS)
            ? _canonicus(v.datum.nodus) : NIHIL;
    }
    redde NIHIL;
}

interior b32
_arcam_symboli (
                      Demissio* d,
    constans SemanticaSymbolum* symbolum)
{
    constans TypusC89* exutus  = _exutus(symbolum->typus);
                  s32  mt       =
                      _typus_medullae(symbolum->typus);

    si (_tabulam_invenire(d->capti, (constans vacuum*)symbolum)
        != NIHIL)
    {
        redde VERUM;
    }
    si (mt < ZEPHYRUM)
    {
        redde VERUM;   /* aggregatum */
    }
    si (exutus != NIHIL && exutus->genus == TYPUS_C89_ACIES)
    {
        redde VERUM;
    }
    redde FALSUM;
}

interior vacuum
_functionem (
               Demissio* d,
    constans SilvaNodus* nodus)
{
    SilvaValor declarator_v = silva_c89_definitio_functionis_declarator(
        nodus);
    SilvaValor corpus_v = silva_c89_definitio_functionis_corpus(nodus);
    SilvaToken* lexema;
    constans SemanticaSymbolum* symbolum;
    constans TypusC89* typus_functionis;
    constans TypusC89* reditus = NIHIL;
    s32 mt_reditus;
    b32 reditus_aggregatus = FALSUM;
    OfficinaXar* locales;
    i32 i;
    i32 m;

    si (   declarator_v.genus != SILVA_VALOR_NODUS
        || corpus_v.genus     != SILVA_VALOR_NODUS)
    {
        redde;
    }
    lexema = silva_c89_declaratoris_titulus(
        _canonicus(declarator_v.datum.nodus));
    symbolum = (lexema != NIHIL) ? _symbolum_lexematis(d, lexema)
                                 : NIHIL;
    si (symbolum == NIHIL)
    {
        redde;
    }
    typus_functionis = _exutus(symbolum->typus);
    si (   typus_functionis        == NIHIL
        || typus_functionis->genus != TYPUS_C89_FUNCTIO)
    {
        redde;
    }
    reditus     = _exutus(typus_functionis->datum.functio.reditus);
    mt_reditus  = _typus_medullae(reditus);
    si (   mt_reditus < ZEPHYRUM && reditus != NIHIL
        && (reditus->genus == TYPUS_C89_STRUCTURA
            || reditus->genus == TYPUS_C89_UNIO))
    {
        reditus_aggregatus = VERUM;
    }
    d->functio = medulla_functionem_creare(d->modulus,
        _titulum_symboli(d, symbolum),
        (mt_reditus >= ZEPHYRUM) ? mt_reditus : MEDULLA_TYPUS_NIHIL,
        typus_functionis->datum.functio.est_variadica);
    si (d->functio == NIHIL)
    {
        redde;   /* definitio duplex */
    }
    /* provenientia functionis (M3): locellus designatus sed numquam
     * impletus ante indicium - probatio ancestriae variabilium eum
     * poscit (et _lineam_colligere eo meliorescit) */
    d->functio->origo = nodus;
    d->numerator = ZEPHYRUM;
    d->frange_finis = -I;
    d->perge_finis = -I;
    d->reditus_index = -I;
    d->reditus_mensura = -I;
    d->sedes = officina_tabula_dispersa_creare_chorda(d->piscina, CCLVI);
    d->capti = officina_tabula_dispersa_creare_chorda(d->piscina, CCLVI);
    locales = officina_xar_creare(d->piscina,
        (i32)magnitudo(DemissioLocale));

    /* praecursus: capti + locales (ante residentiam) */
    _praecursum(d, corpus_v.datum.nodus, locales);

    /* reditus aggregatus: parametrum destinationis EXPLICITUM
     * primum (conventio C7) */
    si (reditus_aggregatus)
    {
        s32 mensura = _mensura_typi(d, reditus);

        d->reditus_index = medulla_parametrum_addere(d->functio,
            _ch_literis("reditus"), MEDULLA_TYPUS_I64);
        d->reditus_mensura = mensura;
        _limen_parametri_ponere(d, _limen_typi(d, reditus, VERUM));
    }

    /* parametra: registra prima (ordo signaturae); symbola
     * servata pro arca post initium */
    {
        constans SilvaNodus* df = _declarator_functionis_invenire(
            declarator_v.datum.nodus);
        SilvaValor  parametra;
               OfficinaXar* symbola_parametrorum = officina_xar_creare(d->piscina,
                   (i32)magnitudo(SemanticaSymbolum*));

        si (df != NIHIL)
        {
            parametra = silva_c89_declarator_functionis_parametra(
                df);
            m = (i32)silva_valor_lista_numerus(parametra);
            per (i = ZEPHYRUM; i < m; i++)
            {
                SilvaValor* v = silva_valor_lista_obtinere(
                    parametra, i);
                SilvaValor pd;
                SilvaToken* p_lexema;
                constans SemanticaSymbolum* p_symbolum;
                s32 index;

                si (v == NIHIL || v->genus != SILVA_VALOR_NODUS)
                {
                    perge;
                }
                pd = silva_c89_parametrum_declarator(
                    _canonicus(v->datum.nodus));
                si (pd.genus != SILVA_VALOR_NODUS)
                {
                    perge;   /* (void) aut abstractum */
                }
                p_lexema = silva_c89_declaratoris_titulus(
                    _canonicus(pd.datum.nodus));
                p_symbolum = (p_lexema != NIHIL)
                    ? _symbolum_lexematis(d, p_lexema) : NIHIL;
                si (p_symbolum == NIHIL)
                {
                    perge;
                }
                {
                    s32 mt = _typus_medullae(p_symbolum->typus);
                    constans SemanticaSymbolum** sedes_p;

                    index = medulla_parametrum_addere(d->functio,
                        _ch_de_silva(p_symbolum->titulus),
                        (mt >= ZEPHYRUM) ? mt : MEDULLA_TYPUS_I64);
                    _limen_parametri_ponere(d, _limen_typi(d,
                        p_symbolum->typus, FALSUM));
                    (vacuum)_sedem_creare(d, p_symbolum, index,
                        FALSUM);
                    sedes_p = (constans SemanticaSymbolum**)
                        officina_xar_addere(symbola_parametrorum);
                    si (sedes_p != NIHIL)
                    {
                        *sedes_p = p_symbolum;
                    }
                }
            }
        }

        /* bloccus primus */
        d->bloccus = _bloccum_novum(d, "initium");

        /* parametra capta inscriptione aut aggregata -> arca +
         * scribere valoris incipientis */
        m = officina_xar_numerus(symbola_parametrorum);
        per (i = ZEPHYRUM; i < m; i++)
        {
            constans SemanticaSymbolum** sedes_p =
                (constans SemanticaSymbolum**)officina_xar_obtinere(
                    symbola_parametrorum, i);
            constans SemanticaSymbolum* p_symbolum;
                         DemissioSedes* sedes;
                                   s32  mt;

            si (sedes_p == NIHIL)
            {
                perge;
            }
            p_symbolum = *sedes_p;
            si (!_arcam_symboli(d, p_symbolum))
            {
                perge;
            }
            mt = _typus_medullae(p_symbolum->typus);
            si (mt < ZEPHYRUM)
            {
                /* aggregatum valore: registrum parametri IAM
                 * inscriptionem copiae vocantis tenet (conventio) -
                 * sedes vertitur, nulla arca nova */
                sedes = _sedem_symboli(d, p_symbolum);
                si (sedes != NIHIL)
                {
                    sedes->est_arca = VERUM;
                }
                perge;
            }
            sedes = _sedem_symboli(d, p_symbolum);
            {
                s32 mensura     = _mensura_typi(d, p_symbolum->typus);
                s32 inscriptio  = _registrum_temporarium(d);

                si (mensura <= ZEPHYRUM || sedes == NIHIL)
                {
                    perge;
                }
                (vacuum)_em(d, NIHIL, MEDULLA_OP_ARCA,
                    MEDULLA_TYPUS_NIHIL, MEDULLA_TYPUS_NIHIL,
                    inscriptio,
                    medulla_op_immediatum((s64)mensura),
                    medulla_op_immediatum((s64)_exutus(
                        p_symbolum->typus)->ordinatio),
                    medulla_op_nihil());
                (vacuum)_em(d, NIHIL, MEDULLA_OP_SCRIBERE, mt,
                    MEDULLA_TYPUS_NIHIL, -I,
                    medulla_op_registrum(inscriptio),
                    medulla_op_registrum(sedes->index_registri),
                    medulla_op_nihil());
                sedes->index_registri  = inscriptio;
                sedes->est_arca        = VERUM;
            }
        }
    }

    /* locales: sedes + arca in initio */
    m = officina_xar_numerus(locales);
    per (i = ZEPHYRUM; i < m; i++)
    {
        constans DemissioLocale* locale =
            (constans DemissioLocale*)officina_xar_obtinere(locales, i);
        constans SemanticaSymbolum* symbolum_locale;

        si (locale == NIHIL)
        {
            perge;
        }
        symbolum_locale = locale->symbolum;
        si (_sedem_symboli(d, symbolum_locale) != NIHIL)
        {
            perge;   /* iam creatum */
        }
        si (_arcam_symboli(d, symbolum_locale))
        {
            s32 mensura = _mensura_completa(d,
                symbolum_locale->typus, locale->initiator);
            s32 ordinatio;
            s32 inscriptio;

            si (mensura <= ZEPHYRUM)
            {
                _sistere(d, nodus, "forma localis ignota");
                perge;
            }
            ordinatio = _ordinatio_typi(d, symbolum_locale->typus);
            inscriptio = _registrum_unicum(d,
                symbolum_locale->titulus);
            (vacuum)_em(d, NIHIL, MEDULLA_OP_ARCA,
                MEDULLA_TYPUS_NIHIL, MEDULLA_TYPUS_NIHIL,
                inscriptio, medulla_op_immediatum((s64)mensura),
                medulla_op_immediatum((s64)ordinatio),
                medulla_op_nihil());
            (vacuum)_sedem_creare(d, symbolum_locale, inscriptio,
                VERUM);
        }
        alioquin
        {
            s32 index = _registrum_unicum(d,
                symbolum_locale->titulus);

            (vacuum)_sedem_creare(d, symbolum_locale, index,
                FALSUM);
        }
    }

    /* parametra capta inscriptione: arca + copia valoris */
    {
        i32 n = officina_xar_numerus(d->functio->parametra);

        per (i = ZEPHYRUM; i < (i32)n; i++)
        {
            /* invenire symbolum parametri cuius sedes directa est
             * sed captum est */
            SilvaValor pd_ignotum;

            pd_ignotum.genus = SILVA_VALOR_NIHIL;
            (vacuum)pd_ignotum;
        }
    }

    /* corpus */
    _sententiam(d, corpus_v.datum.nodus);

    /* casus decidens: reditus implicitus */
    si (_bloccus_vivus(d))
    {
        si (mt_reditus >= ZEPHYRUM)
        {
            (vacuum)_em(d, NIHIL, MEDULLA_OP_REDDE,
                MEDULLA_TYPUS_NIHIL, MEDULLA_TYPUS_NIHIL, -I,
                medulla_op_immediatum(0), medulla_op_nihil(),
                medulla_op_nihil());
        }
        alioquin
        {
            (vacuum)_em(d, NIHIL, MEDULLA_OP_REDDE,
                MEDULLA_TYPUS_NIHIL, MEDULLA_TYPUS_NIHIL, -I,
                medulla_op_nihil(), medulla_op_nihil(),
                medulla_op_nihil());
        }
    }
    d->functio = NIHIL;
}


/* ==================================================
 * Radix
 * ================================================== */

/* data globalia: definitiones (initiatae aut tentativae) ->
 * MedullaDatum; declarationes purae (extern sine initiatore) et
 * prototypa praetermissa */
interior vacuum
_data_globalia (
               Demissio* d,
    constans SilvaNodus* nodus)
{
    SilvaValor declaratores = silva_c89_declaratio_declaratores(
        nodus);
    i32 i;
    i32 m = (i32)silva_valor_lista_numerus(declaratores);

    per (i = ZEPHYRUM; i < m; i++)
    {
        SilvaValor* v = silva_valor_lista_obtinere(declaratores,
            (unsigned int)i);
        constans SilvaNodus* elementum;
        constans SilvaNodus* initiator = NIHIL;
        SilvaToken* lexema;
        constans SemanticaSymbolum* symbolum;
        MedullaDatum* datum;
        s32 mensura;

        si (v == NIHIL || v->genus != SILVA_VALOR_NODUS)
        {
            perge;
        }
        elementum = _canonicus(v->datum.nodus);
        si (elementum->genus
            == (s32)SILVA_C89_GENUS_DECLARATOR_INITIATUS)
        {
            SilvaValor init_v =
                silva_c89_declarator_initiatus_initiator(elementum);

            si (init_v.genus == SILVA_VALOR_NODUS)
            {
                initiator = init_v.datum.nodus;
            }
        }
        lexema = silva_c89_declaratoris_titulus(elementum);
        symbolum = (lexema != NIHIL)
            ? _symbolum_lexematis(d, lexema) : NIHIL;
        si (   symbolum        == NIHIL
            || symbolum->genus != (int)SYMBOLUM_VARIABILE
            || symbolum->profunditas > ZEPHYRUM)
        {
            perge;   /* typedef/functio/enumerator/prototypum */
        }
        si (   initiator == NIHIL
            && (symbolum->repositio & REPOSITIO_EXTERNA)
                != ZEPHYRUM)
        {
            perge;   /* declaratio pura */
        }
        mensura = _mensura_completa(d, symbolum->typus, initiator);
        si (mensura <= ZEPHYRUM)
        {
            _notare(d, nodus, "forma dati globalis ignota");
            perge;
        }
        datum = _datum_invenire_aut_creare(d,
            _titulum_symboli(d, symbolum), mensura,
            _ordinatio_typi(d, symbolum->typus));
        si (datum == NIHIL)
        {
            _notare(d, nodus, "datum globale non creatum");
            perge;
        }
        si (   initiator != NIHIL
            && !_imaginem_scribere(d, datum, ZEPHYRUM,
                   symbolum->typus, initiator))
        {
            _notare(d, nodus, "initiator staticus inaestimabilis");
            _mancum_notare(d, symbolum);
        }
    }
}

interior vacuum
_radicis_elementum (
               Demissio* d,
    constans SilvaNodus* nodus)
{
    nodus = _canonicus(nodus);
    si (nodus == NIHIL)
    {
        redde;
    }
    si (nodus->genus == (s32)SILVA_C89_GENUS_DEFINITIO_FUNCTIONIS)
    {
        _functionem(d, nodus);
        redde;
    }
    si (nodus->genus == (s32)SILVA_C89_GENUS_DECLARATIO)
    {
        _data_globalia(d, nodus);
        redde;
    }
    si (nodus->genus == (s32)SILVA_C89_GENUS_CONDITIONALIS)
    {
        SilvaValor rami = silva_c89_conditionalis_rami(nodus);
               i32 i;
               i32 m = (i32)silva_valor_lista_numerus(rami);

        per (i = ZEPHYRUM; i < m; i++)
        {
            SilvaValor* v = silva_valor_lista_obtinere(rami, i);

            si (   v != NIHIL && v->genus == SILVA_VALOR_NODUS
                && v->datum.nodus->genus
                    == (s32)SILVA_C89_GENUS_RAMUS_SUMPTUS)
            {
                SilvaValor contentum =
                    silva_c89_ramus_sumptus_contentum(
                        v->datum.nodus);
                i32 k;
                i32 n = (i32)silva_valor_lista_numerus(contentum);

                per (k = ZEPHYRUM; k < n; k++)
                {
                    SilvaValor* e = silva_valor_lista_obtinere(
                        contentum, (unsigned int)k);

                    si (   e        != NIHIL
                        && e->genus == SILVA_VALOR_NODUS)
                    {
                        _radicis_elementum(d, e->datum.nodus);
                    }
                }
            }
        }
        redde;
    }
    /* declarationes (data statica M1b C), cetera: praetermissa */
}

MedullaModulus*
demissio_currere (
                  OfficinaPiscina* piscina,
    constans SilvaParsura* parsura,
           SilvaSemantica* sem,
                   OfficinaChorda  titulus_moduli)
{
    Demissio d;
         i32 i;
         i32 m;

    si (   piscina == NIHIL || parsura == NIHIL || sem == NIHIL
        || parsura->commissio == NIHIL)
    {
        redde NIHIL;
    }
    memset(&d, ZEPHYRUM, magnitudo(Demissio));
    d.piscina = piscina;
    d.sem = sem;
    d.stirps = _stirpem_computare(piscina, titulus_moduli);
    d.modulus = medulla_modulum_creare(piscina, titulus_moduli);
    d.bloccus = -I;
    d.frange_finis = -I;
    d.perge_finis = -I;
    d.reditus_index = -I;
    d.reditus_mensura = -I;
    si (d.modulus == NIHIL)
    {
        redde NIHIL;
    }
    /* piscina transitoria pro decodere (octeti statim in imagines
     * copiantur) */
    d.officina_piscina_silvae = silva_piscina_generare_dynamicum(
        "demissio_chordae", 8388608);
    /* tabula lexematum: lexema declarationis -> symbolum (sedes
     * declaratorum; usus per symbolum_nodi) */
    d.lexemata = officina_tabula_dispersa_creare_chorda(piscina, CCLVI);
    si (d.lexemata == NIHIL)
    {
        redde NIHIL;
    }
    m = (i32)silva_c89_symbola_numerus(sem);
    per (i = ZEPHYRUM; i < m; i++)
    {
        constans SemanticaSymbolum* symbolum =
            silva_c89_symbolum_per_indicem(sem, (unsigned int)i);

        si (symbolum != NIHIL && symbolum->lexema != NIHIL)
        {
            _tabulam_ponere(&d, d.lexemata,
                (constans vacuum*)symbolum->lexema,
                _sine_constante((constans vacuum*)symbolum));
        }
    }

    /* radix */
    {
        SilvaValor radix  = parsura->commissio->radix;
               i32 n      =
                   (i32)silva_valor_lista_numerus(radix);

        per (i = ZEPHYRUM; i < n; i++)
        {
            SilvaValor* v = silva_valor_lista_obtinere(radix,
                (unsigned int)i);

            si (v != NIHIL && v->genus == SILVA_VALOR_NODUS)
            {
                _radicis_elementum(&d, v->datum.nodus);
            }
        }
    }
    si (d.officina_piscina_silvae != NIHIL)
    {
        silva_piscina_destruere(d.officina_piscina_silvae);
    }
    redde d.modulus;
}


/* ==================================================
 * Distillatio linearum (M2a) - vide caput
 * ================================================== */

/* lexema primum verum subarboris (byte_offset -1 = syntheticum -
 * praetermittitur; fusor _linea_nodi cognatum) */
interior constans SilvaToken*
_lexema_primum (
    constans SilvaNodus* nodus,
                    i32  profunditas)
{
    i32 i;

    si (nodus == NIHIL || profunditas > XXXII)
    {
        redde NIHIL;
    }
    per (i = ZEPHYRUM; i < (i32)nodus->numerus_locorum; i++)
    {
        constans SilvaValor* v = &nodus->loci[i];

        si (   v->genus == SILVA_VALOR_TOKEN && v->datum.token != NIHIL
            && v->datum.token->byte_offset != -I)
        {
            redde v->datum.token;
        }
        si (v->genus == SILVA_VALOR_NODUS)
        {
            constans SilvaToken* lexema = _lexema_primum(
                v->datum.nodus, profunditas + I);

            si (lexema != NIHIL)
            {
                redde lexema;
            }
        }
    }
    redde NIHIL;
}

interior vacuum
_lineam_colligere (
    MedullaLineae* lineae,
    constans SilvaParsura* parsura,
    constans structura SilvaNodus* origo)
{
    constans SilvaToken* lexema;
                 OfficinaChorda  via;

    si (   origo == NIHIL
        || medulla_lineam_quaerere(lineae, origo, NIHIL, NIHIL))
    {
        redde;
    }
    lexema = _lexema_primum((constans SilvaNodus*)origo, ZEPHYRUM);
    si (lexema == NIHIL)
    {
        redde;
    }
    /* sedes RADICIS (invocationis), non scripturae (M3 chunk 2):
     * lexema expansum campos lexicales E CORPORE macronis fert -
     * linea definitionis. Radix catenae originis = invocatio in
     * plagula usoris; ea est linea quam relatio halitus et gressus
     * macro-conscius monstrare debent. Catena PLENA (acies
     * expansionis) ad indicium (chunk 3). */
    {
        unio { constans SilvaToken* c; SilvaToken* m; } ul;
        constans SilvaToken* radix;

        ul.c   = lexema;
        radix  = silva_token_radix(ul.m);
        si (radix != NIHIL)
        {
            lexema = radix;
        }
    }
    via.datum    = NIHIL;
    via.mensura  = ZEPHYRUM;
    si (parsura->expansio != NIHIL)
    {
        constans SilvaChorda* via_s = silva_fons_via(
            parsura->expansio, lexema->fons_index);

        si (via_s != NIHIL)
        {
            via = _ch_de_silva(*via_s);
        }
    }
    (vacuum)medulla_lineam_ponere(lineae, origo, via,
        (i32)lexema->linea);
}

character*
officina_lexicon_componere (
               OfficinaPiscina* piscina,
    constans character* iso,
                  long  mensura_iso,
    constans character* posix,
                  long  mensura_posix,
                  long* mensura_out)
{
          long mensura_suffixi = (long)strlen(
              OFFICINA_LEXICON_SUFFIXUM);
          long  mensura;
     character* textus;

    si (   piscina     == NIHIL || iso == NIHIL || posix == NIHIL
        || mensura_out == NIHIL || mensura_iso < 0L
        || mensura_posix < 0L)
    {
        redde NIHIL;
    }
    mensura = mensura_iso + 1L + mensura_posix + mensura_suffixi;
    textus  = (character*)officina_piscina_allocare(piscina,
        (memoriae_index)(mensura + 1L));
    si (textus == NIHIL)
    {
        redde NIHIL;
    }
    memcpy(textus, iso, (memoriae_index)mensura_iso);
    textus[mensura_iso] = '\n';
    memcpy(textus + mensura_iso + 1L, posix,
        (memoriae_index)mensura_posix);
    memcpy(textus + mensura_iso + 1L + mensura_posix,
        OFFICINA_LEXICON_SUFFIXUM, (memoriae_index)mensura_suffixi);
    textus[mensura]  = '\0';
    *mensura_out     = mensura;
    redde textus;
}

MedullaLineae*
demissio_lineas_colligere (
                    OfficinaPiscina* piscina,
    constans MedullaModulus* modulus,
      constans SilvaParsura* parsura)
{
    MedullaLineae* lineae;
              i32  f;
              i32  numerus_functionum;
              i32  numerus_datorum;

    si (piscina == NIHIL || modulus == NIHIL || parsura == NIHIL)
    {
        redde NIHIL;
    }
    lineae = medulla_lineas_creare(piscina);
    si (lineae == NIHIL)
    {
        redde NIHIL;
    }

    numerus_functionum = officina_xar_numerus(modulus->functiones);
    per (f = ZEPHYRUM; f < numerus_functionum; f++)
    {
        constans MedullaFunctio* functio =
            *(MedullaFunctio**)officina_xar_obtinere(modulus->functiones,
                (i32)f);
        i32 b;
        i32 numerus_bloccorum = officina_xar_numerus(functio->blocci);

        _lineam_colligere(lineae, parsura, functio->origo);
        per (b = ZEPHYRUM; b < numerus_bloccorum; b++)
        {
            constans MedullaBloccus* bloccus =
                (constans MedullaBloccus*)officina_xar_obtinere(
                    functio->blocci, (i32)b);
            i32 n = officina_xar_numerus(bloccus->instructiones);
            i32 k;

            per (k = ZEPHYRUM; k < n; k++)
            {
                constans MedullaInstructio* instructio =
                    (constans MedullaInstructio*)officina_xar_obtinere(
                        bloccus->instructiones, (i32)k);

                _lineam_colligere(lineae, parsura,
                    instructio->origo);
            }
        }
    }
    numerus_datorum = officina_xar_numerus(modulus->data);
    per (f = ZEPHYRUM; f < numerus_datorum; f++)
    {
        constans MedullaDatum* datum =
            *(MedullaDatum**)officina_xar_obtinere(modulus->data, (i32)f);

        _lineam_colligere(lineae, parsura, datum->origo);
    }
    redde lineae;
}

/* ================= ex officina/fontes/officina_indicium.c ================= */


/* ==================================================
 * Typi scriptoris (privati)
 * ================================================== */

nomen structura {
    i32 instructio;                /* index planus intra functionem */
    i32 via;
    i32 linea;
    i32 profunditas;
    i32 nomen_macro;
} ScriptorLinea;

nomen structura {
    constans MedullaFunctio* functio;   /* clavis iuncturae */
    i32  titulus;                  /* chorda interna */
    OfficinaXar* lineae;                   /* ScriptorLinea valore */
    OfficinaXar* variabilia;               /* IndiciumVariabile valore */
    i32  instructiones_numerus;
} ScriptorFunctio;

structura IndiciumScriptor {
    OfficinaPiscina* piscina;
    OfficinaXar* chordae_datum;            /* i8 */
    OfficinaXar* chordae_offseta;          /* i32; N+1 introitus */
    OfficinaTabulaDispersa* chordae_tabula;
    OfficinaXar* viae;                     /* i32 (chorda) */
    OfficinaTabulaDispersa* viae_tabula;
    OfficinaXar* functiones;               /* ScriptorFunctio valore */
    OfficinaTabulaDispersa* functiones_tabula;
};

/* magnitudines elementorum - ORDO == IndiciumSectioGenus EXACTE
 * (asserta magnitudinum probationis derivam figunt) */
interior constans memoriae_index _elementi_magnitudines[] = {
    magnitudo(i8),                 /* CHORDAE_DATA */
    magnitudo(i32),                /* CHORDAE_OFFSETA */
    magnitudo(IndiciumVia),        /* VIAE */
    magnitudo(IndiciumModulus),    /* MODULI */
    magnitudo(IndiciumFunctio),    /* FUNCTIONES */
    magnitudo(i32),                /* LINEAE_INDICES */
    magnitudo(IndiciumLinea),      /* LINEAE_RES */
    magnitudo(i32),                /* RETRO_LINEAE */
    magnitudo(i32),                /* RETRO_INTERVALLA */
    magnitudo(IndiciumSitus),      /* RETRO_SITUS */
    magnitudo(IndiciumVariabile)   /* VARIABILIA */
};


/* ==================================================
 * Auxilia chordarum
 * ================================================== */

interior OfficinaChorda
_ch_vacua (vacuum)
{
    OfficinaChorda c;

    c.datum    = NIHIL;
    c.mensura  = ZEPHYRUM;
    redde c;
}

interior OfficinaChorda
_ind_ch_de_silva (
    constans SilvaChorda* s)
{
    OfficinaChorda c;

    si (s == NIHIL || s->datum == NIHIL)
    {
        redde _ch_vacua();
    }
    c.datum    = (i8*)s->datum;
    c.mensura  = (i32)s->mensura;
    redde c;
}

interior OfficinaChorda
_ch_de_literis (
    constans character* literis)
{
    OfficinaChorda c;
    unio { constans character* c; i8* m; } u;

    u.c        = literis;
    c.datum    = u.m;
    c.mensura  = (i32)strlen(literis);
    redde c;
}

interior b32
_ind_chordae_aequales (
    OfficinaChorda a,
    OfficinaChorda b)
{
    si (a.mensura != b.mensura)
    {
        redde FALSUM;
    }
    si (a.mensura == ZEPHYRUM)
    {
        redde VERUM;
    }
    redde (b32)(memcmp(a.datum, b.datum,
        (memoriae_index)a.mensura) == 0);
}

/* copia clavis in piscinam (tabula clavem non copiat) */
interior OfficinaChorda
_clavem_copiare (
    OfficinaPiscina* piscina,
     OfficinaChorda  c)
{
    OfficinaChorda copia;

    copia.datum = (i8*)officina_piscina_allocare(piscina,
        (memoriae_index)(c.mensura > ZEPHYRUM ? c.mensura : I));
    copia.mensura = ZEPHYRUM;
    si (copia.datum == NIHIL)
    {
        copia.datum = NIHIL;
        redde copia;
    }
    si (c.mensura > ZEPHYRUM)
    {
        memcpy(copia.datum, c.datum, (memoriae_index)c.mensura);
    }
    copia.mensura = c.mensura;
    redde copia;
}


/* ==================================================
 * Internamentum chordarum (blob + offseta + dedup)
 * ================================================== */

interior i32
_internare (
    IndiciumScriptor* s,
              OfficinaChorda  c)
{
    vacuum* valor = NIHIL;
       i32  index;
       i32  i;

    si (c.mensura == ZEPHYRUM || c.datum == NIHIL)
    {
        redde ZEPHYRUM;   /* chorda nihili */
    }
    si (officina_tabula_dispersa_invenire(s->chordae_tabula, c, &valor))
    {
        redde (i32)(memoriae_index)valor;
    }
    index = officina_xar_numerus(s->chordae_offseta) - I;   /* chordae adhuc */
    per (i = ZEPHYRUM; i < c.mensura; i++)
    {
        i8* locellus = officina_xar_addere(s->chordae_datum);

        si (locellus == NIHIL)
        {
            redde ZEPHYRUM;
        }
        *locellus = c.datum[i];
    }
    {
        i32* finis = officina_xar_addere(s->chordae_offseta);

        si (finis == NIHIL)
        {
            redde ZEPHYRUM;
        }
        *finis = officina_xar_numerus(s->chordae_datum);
    }
    (vacuum)officina_tabula_dispersa_inserere(s->chordae_tabula,
        _clavem_copiare(s->piscina, c),
        (vacuum*)(memoriae_index)index);
    redde index;
}

interior i32
_ind_viam_internare (
    IndiciumScriptor* s,
              OfficinaChorda  via)
{
    vacuum* valor = NIHIL;
       i32  index;

    si (via.mensura == ZEPHYRUM || via.datum == NIHIL)
    {
        redde ZEPHYRUM;
    }
    si (officina_tabula_dispersa_invenire(s->viae_tabula, via, &valor))
    {
        redde (i32)(memoriae_index)valor;
    }
    index = officina_xar_numerus(s->viae);
    {
        i32* locellus = officina_xar_addere(s->viae);

        si (locellus == NIHIL)
        {
            redde ZEPHYRUM;
        }
        *locellus = _internare(s, via);
    }
    (vacuum)officina_tabula_dispersa_inserere(s->viae_tabula,
        _clavem_copiare(s->piscina, via),
        (vacuum*)(memoriae_index)index);
    redde index;
}


/* ==================================================
 * Scriptor: creatio
 * ================================================== */

IndiciumScriptor*
indicium_scriptor_creare (
    OfficinaPiscina* piscina)
{
    IndiciumScriptor* s;

    si (piscina == NIHIL)
    {
        redde NIHIL;
    }
    s = officina_piscina_allocare(piscina, magnitudo(IndiciumScriptor));
    si (s == NIHIL)
    {
        redde NIHIL;
    }
    memset(s, ZEPHYRUM, magnitudo(IndiciumScriptor));
    s->piscina          = piscina;
    s->chordae_datum    = officina_xar_creare(piscina, (i32)magnitudo(i8));
    s->chordae_offseta  = officina_xar_creare(piscina, (i32)magnitudo(i32));
    s->chordae_tabula   = officina_tabula_dispersa_creare_chorda(piscina, 512);
    s->viae             = officina_xar_creare(piscina, (i32)magnitudo(i32));
    s->viae_tabula      = officina_tabula_dispersa_creare_chorda(piscina, 64);
    s->functiones = officina_xar_creare(piscina,
        (i32)magnitudo(ScriptorFunctio));
    s->functiones_tabula = officina_tabula_dispersa_creare_chorda(piscina,
        512);
    si (   s->chordae_datum     == NIHIL || s->chordae_offseta == NIHIL
        || s->chordae_tabula    == NIHIL || s->viae == NIHIL
        || s->viae_tabula       == NIHIL || s->functiones == NIHIL
        || s->functiones_tabula == NIHIL)
    {
        redde NIHIL;
    }
    /* chorda 0 = nihili: offseta {0, 0} */
    {
        i32* nulla = officina_xar_addere(s->chordae_offseta);
        i32* prima = officina_xar_addere(s->chordae_offseta);

        si (nulla == NIHIL || prima == NIHIL)
        {
            redde NIHIL;
        }
        *nulla = ZEPHYRUM;
        *prima = ZEPHYRUM;
    }
    redde s;
}


/* ==================================================
 * Collectio: acies expansionis (catena originis)
 * ================================================== */

/* lexema primum verum subarboris (par demissionis _ind_lexema_primum -
 * exscriptum consulto: demissio internum tenet; nota in worklog) */
interior constans SilvaToken*
_ind_lexema_primum (
    constans SilvaNodus* nodus,
                    i32  profunditas)
{
    i32 i;

    si (nodus == NIHIL || profunditas > XXXII)
    {
        redde NIHIL;
    }
    per (i = ZEPHYRUM; i < (i32)nodus->numerus_locorum; i++)
    {
        constans SilvaValor* v = &nodus->loci[i];

        si (   v->genus == SILVA_VALOR_TOKEN && v->datum.token != NIHIL
            && v->datum.token->byte_offset != -I)
        {
            redde v->datum.token;
        }
        si (v->genus == SILVA_VALOR_NODUS)
        {
            constans SilvaToken* lexema = _ind_lexema_primum(
                v->datum.nodus, profunditas + I);

            si (lexema != NIHIL)
            {
                redde lexema;
            }
        }
    }
    redde NIHIL;
}

interior constans SilvaToken*
_praedecessor_sedis_usus (
    constans SilvaToken* t)
{
    commutatio (silva_token_origo(t)->genus)
    {
    casus SILVA_ORIGO_EXPANSIO:
        redde silva_token_origo(t)->datum.expansio.invocatio;
    casus SILVA_ORIGO_PASTA:
        redde silva_token_origo(t)->datum.pasta.sinister;
    casus SILVA_ORIGO_CHORDA:
        redde silva_token_origo(t)->datum.stringificatio.primus;
    ordinarius:
        redde NIHIL;   /* FONS / API = radix */
    }
}

interior constans SilvaChorda*
_nomen_brachii (
    constans SilvaToken* t)
{
    commutatio (silva_token_origo(t)->genus)
    {
    casus SILVA_ORIGO_EXPANSIO:
        redde silva_token_origo(t)->datum.expansio.nomen_macro;
    casus SILVA_ORIGO_PASTA:
        redde silva_token_origo(t)->datum.pasta.nomen_macro;
    casus SILVA_ORIGO_CHORDA:
        redde silva_token_origo(t)->datum.stringificatio.nomen_macro;
    casus SILVA_ORIGO_API:
        redde silva_token_origo(t)->datum.api.nomen_macro;
    ordinarius:
        redde NIHIL;
    }
}

#define CATENA_MAXIMA 16

nomen structura {
    i32 initium;                   /* in sf->lineae */
    i32 numerus;
} AciesPrior;

interior vacuum
_aciem_colligere (
    IndiciumScriptor* s,
    ScriptorFunctio* sf,
    constans SilvaParsura* parsura,
    i32 index_planus,
    constans structura SilvaNodus* origo,
    AciesPrior* prior)
{
    constans SilvaToken* catena[CATENA_MAXIMA];
          ScriptorLinea  novae[CATENA_MAXIMA];
                    i32  numerus = ZEPHYRUM;
                    i32  k;
    constans SilvaToken* t;

    t = _ind_lexema_primum(origo, ZEPHYRUM);
    si (t == NIHIL || parsura->expansio == NIHIL)
    {
        redde;
    }
    dum (t != NIHIL && numerus < (i32)CATENA_MAXIMA)
    {
        catena[numerus] = t;
        numerus++;
        t = _praedecessor_sedis_usus(t);
    }
    /* radix prima (profunditas 0 = invocatio) */
    per (k = ZEPHYRUM; k < numerus; k++)
    {
         constans SilvaToken* gradus = catena[numerus - I - k];
        constans SilvaChorda* via_s = silva_fons_via(
            parsura->expansio, gradus->fons_index);

        novae[k].instructio = index_planus;
        novae[k].via = _ind_viam_internare(s, _ind_ch_de_silva(via_s));
        novae[k].linea = (i32)gradus->linea;
        novae[k].profunditas = k;
        novae[k].nomen_macro = _internare(s,
            _ind_ch_de_silva(_nomen_brachii(gradus)));
    }
    /* dedup contra aciem emissam priorem: eadem acies (praeter
     * instructio) = intervallum extenditur, nihil emittitur */
    si (prior->numerus == numerus && numerus > ZEPHYRUM)
    {
        b32 eadem = VERUM;

        per (k = ZEPHYRUM; k < numerus; k++)
        {
            constans ScriptorLinea* p = (constans ScriptorLinea*)
                officina_xar_obtinere(sf->lineae, prior->initium + k);

            si (   p->via != novae[k].via || p->linea != novae[k].linea
                || p->profunditas != novae[k].profunditas
                || p->nomen_macro != novae[k].nomen_macro)
            {
                eadem = FALSUM;
                frange;
            }
        }
        si (eadem)
        {
            redde;
        }
    }
    prior->initium = officina_xar_numerus(sf->lineae);
    prior->numerus = numerus;
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        ScriptorLinea* locellus = officina_xar_addere(sf->lineae);

        si (locellus == NIHIL)
        {
            redde;
        }
        *locellus = novae[k];
    }
}


/* ==================================================
 * Collectio: variabilia (registra nominata x symbola semanticae)
 * ================================================== */

interior b32
_temporarium (
    OfficinaChorda titulus)
{
    i32 i;

    si (titulus.mensura < II || titulus.datum[ZEPHYRUM] != 't')
    {
        redde FALSUM;
    }
    per (i = I; i < titulus.mensura; i++)
    {
        si (titulus.datum[i] < '0' || titulus.datum[i] > '9')
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior b32
_intra_nodum (
    constans SilvaNodus* nodus,
    constans structura SilvaNodus* maior)
{
    dum (nodus != NIHIL)
    {
        si (nodus == maior)
        {
            redde VERUM;
        }
        nodus = nodus->pater;
    }
    redde FALSUM;
}

interior constans character*
_primitivi_nomen (
    integer primitivum)
{
    interior constans character* constans NOMINA[] = {
        "void", "char", "signed char", "unsigned char",
        "short", "unsigned short", "int", "unsigned int",
        "long", "unsigned long", "long long",
        "unsigned long long", "float", "double", "long double"
    };

    si (   primitivum < 0
        || primitivum >= (integer)(magnitudo(NOMINA)
               / magnitudo(NOMINA[0])))
    {
        redde "?";
    }
    redde NOMINA[primitivum];
}

interior vacuum
_scripturae_adde (
             character* cella,
                   i32* cursor,
                   i32  capacitas,
    constans character* textus,
                   i32  mensura)
{
    i32 i;

    per (i = ZEPHYRUM; i < mensura && *cursor + I < capacitas; i++)
    {
        cella[*cursor] = textus[i];
        (*cursor)++;
    }
    cella[*cursor] = '\0';
}

interior vacuum
_typum_scribere (
    constans TypusC89* typus,
            character* cella,
                  i32* cursor,
                  i32  capacitas,
                  i32  profunditas)
{
    si (typus == NIHIL || profunditas > VIII)
    {
        _scripturae_adde(cella, cursor, capacitas, "?", I);
        redde;
    }
    commutatio (typus->genus)
    {
    casus TYPUS_C89_PRIMITIVUS:
    {
        constans character* n = _primitivi_nomen(
            typus->datum.primitivum);

        _scripturae_adde(cella, cursor, capacitas, n,
            (i32)strlen(n));
        frange;
    }
    casus TYPUS_C89_MONSTRATOR:
        _typum_scribere(typus->datum.monstrator.internum, cella,
            cursor, capacitas, profunditas + I);
        _scripturae_adde(cella, cursor, capacitas, "*", I);
        frange;
    casus TYPUS_C89_ACIES:
    {
        character numeri[XXXII];

        _typum_scribere(typus->datum.acies.elementum, cella,
            cursor, capacitas, profunditas + I);
        si (typus->datum.acies.numerus >= 0)
        {
            sprintf(numeri, "[%d]",
                (integer)typus->datum.acies.numerus);
        }
        alioquin
        {
            sprintf(numeri, "[]");
        }
        _scripturae_adde(cella, cursor, capacitas, numeri,
            (i32)strlen(numeri));
        frange;
    }
    casus TYPUS_C89_FUNCTIO:
        _typum_scribere(typus->datum.functio.reditus, cella,
            cursor, capacitas, profunditas + I);
        _scripturae_adde(cella, cursor, capacitas, " ()", III);
        frange;
    casus TYPUS_C89_STRUCTURA:
    casus TYPUS_C89_UNIO:
    {
        constans character* genus_nomen =
            (typus->genus == (integer)TYPUS_C89_STRUCTURA)
                ? "struct " : "union ";

        _scripturae_adde(cella, cursor, capacitas, genus_nomen,
            (i32)strlen(genus_nomen));
        si (typus->datum.tag.titulus.mensura > 0U)
        {
            _scripturae_adde(cella, cursor, capacitas,
                (constans character*)typus->datum.tag.titulus.datum,
                (i32)typus->datum.tag.titulus.mensura);
        }
        alioquin
        {
            _scripturae_adde(cella, cursor, capacitas, "?", I);
        }
        frange;
    }
    casus TYPUS_C89_ENUMERATUS:
        _scripturae_adde(cella, cursor, capacitas, "enum ", V);
        si (typus->datum.enumeratus.titulus.mensura > 0U)
        {
            _scripturae_adde(cella, cursor, capacitas,
                (constans character*)
                    typus->datum.enumeratus.titulus.datum,
                (i32)typus->datum.enumeratus.titulus.mensura);
        }
        alioquin
        {
            _scripturae_adde(cella, cursor, capacitas, "?", I);
        }
        frange;
    casus TYPUS_C89_QUALIFICATUS:
        si (typus->datum.qualificatus.quales
            & (insignatus integer)QUALIS_CONSTANS)
        {
            _scripturae_adde(cella, cursor, capacitas, "const ",
                VI);
        }
        si (typus->datum.qualificatus.quales
            & (insignatus integer)QUALIS_VOLATILIS)
        {
            _scripturae_adde(cella, cursor, capacitas,
                "volatile ", IX);
        }
        _typum_scribere(typus->datum.qualificatus.internum, cella,
            cursor, capacitas, profunditas + I);
        frange;
    ordinarius:
        _scripturae_adde(cella, cursor, capacitas, "?", I);
        frange;
    }
}

interior s32
_tag_de_typo (
    constans TypusC89* typus)
{
    si (typus == NIHIL)
    {
        redde (s32)INDICIUM_TYPUS_IGNOTUS;
    }
    si (typus->genus == (integer)TYPUS_C89_QUALIFICATUS)
    {
        redde _tag_de_typo(typus->datum.qualificatus.internum);
    }
    commutatio (typus->genus)
    {
    casus TYPUS_C89_MONSTRATOR:
    casus TYPUS_C89_ACIES:
    casus TYPUS_C89_FUNCTIO:
        redde MEDULLA_TYPUS_I64;   /* inscriptiones = verba */
    casus TYPUS_C89_ENUMERATUS:
        redde MEDULLA_TYPUS_S32;
    casus TYPUS_C89_PRIMITIVUS:
        commutatio (typus->datum.primitivum)
        {
        casus PRIMITIVUM_CHARACTER:            /* arm64 Apple:
                                                * char signatus */
        casus PRIMITIVUM_CHARACTER_SIGNATUM:
            redde MEDULLA_TYPUS_S8;
        casus PRIMITIVUM_CHARACTER_INSIGNATUM:
            redde MEDULLA_TYPUS_I8;
        casus PRIMITIVUM_BREVIS:
            redde MEDULLA_TYPUS_S16;
        casus PRIMITIVUM_BREVIS_INSIGNATUM:
            redde MEDULLA_TYPUS_I16;
        casus PRIMITIVUM_INTEGER:
            redde MEDULLA_TYPUS_S32;
        casus PRIMITIVUM_INTEGER_INSIGNATUM:
            redde MEDULLA_TYPUS_I32;
        casus PRIMITIVUM_LONGUS:
        casus PRIMITIVUM_LONGUS_LONGUS:
            redde MEDULLA_TYPUS_S64;
        casus PRIMITIVUM_LONGUS_INSIGNATUM:
        casus PRIMITIVUM_LONGUS_LONGUS_INSIGNATUM:
            redde MEDULLA_TYPUS_I64;
        casus PRIMITIVUM_FLUITANS:
            redde MEDULLA_TYPUS_F32;
        casus PRIMITIVUM_DUPLEX:
        casus PRIMITIVUM_DUPLEX_LONGUS:
            redde MEDULLA_TYPUS_F64;
        ordinarius:
            redde (s32)INDICIUM_TYPUS_IGNOTUS;
        }
    ordinarius:
        redde (s32)INDICIUM_TYPUS_IGNOTUS;
    }
}

interior constans SemanticaSymbolum*
_symbolum_functionis (
    SilvaSemantica* sem,
    constans structura SilvaNodus* functionis_nodus,
    OfficinaChorda titulus)
{
    insignatus integer numerus;
    insignatus integer i;

    si (sem == NIHIL || functionis_nodus == NIHIL)
    {
        redde NIHIL;
    }
    numerus = silva_c89_symbola_numerus(sem);
    per (i = 0U; i < numerus; i++)
    {
        constans SemanticaSymbolum* symbolum =
            silva_c89_symbolum_per_indicem(sem, i);

        si (symbolum == NIHIL)
        {
            perge;
        }
        si (   symbolum->genus != (integer)SYMBOLUM_VARIABILE
            && symbolum->genus != (integer)SYMBOLUM_PARAMETRUM)
        {
            perge;
        }
        si (symbolum->profunditas == 0U)
        {
            perge;   /* scopus fili = datum, non registrum */
        }
        si (!_ind_chordae_aequales(titulus,
                _ind_ch_de_silva(&symbolum->titulus)))
        {
            perge;
        }
        si (!_intra_nodum(symbolum->declarans, functionis_nodus))
        {
            perge;
        }
        redde symbolum;   /* congruentia prima (umbrae: lacuna
                           * honesta documentata) */
    }
    redde NIHIL;
}

interior vacuum
_variabilia_colligere (
           IndiciumScriptor* s,
            ScriptorFunctio* sf,
    constans MedullaFunctio* functio,
             SilvaSemantica* sem)
{
    i32 numerus_registrorum   = officina_xar_numerus(functio->registra);
    i32 numerus_parametrorum  = officina_xar_numerus(functio->parametra);
    i32 r;

    per (r = ZEPHYRUM; r < numerus_registrorum; r++)
    {
        constans OfficinaChorda* titulus = (constans OfficinaChorda*)officina_xar_obtinere(
            functio->registra, r);
        IndiciumVariabile v;
                      i32 p;

        si (_temporarium(*titulus))
        {
            perge;
        }
        v.titulus         = _internare(s, *titulus);
        v.index_registri  = r;
        v.typus_medulla   = (s32)INDICIUM_TYPUS_IGNOTUS;
        v.typus_scriptus  = ZEPHYRUM;
        per (p = ZEPHYRUM; p < numerus_parametrorum; p++)
        {
            constans MedullaParametrum* parametrum =
                (constans MedullaParametrum*)officina_xar_obtinere(
                    functio->parametra, p);

            si (parametrum->index == (s32)r)
            {
                v.typus_medulla = parametrum->typus;
                frange;
            }
        }
        {
            constans SemanticaSymbolum* symbolum =
                _symbolum_functionis(sem, functio->origo,
                    *titulus);

            si (symbolum != NIHIL && symbolum->typus != NIHIL)
            {
                character littera[CXXVIII];
                      i32 cursor = ZEPHYRUM;

                littera[ZEPHYRUM] = '\0';
                _typum_scribere(symbolum->typus, littera, &cursor,
                    (i32)magnitudo(littera), ZEPHYRUM);
                v.typus_scriptus = _internare(s,
                    _ch_de_literis(littera));
                si (v.typus_medulla == (s32)INDICIUM_TYPUS_IGNOTUS)
                {
                    v.typus_medulla = _tag_de_typo(symbolum->typus);
                }
            }
        }
        {
            IndiciumVariabile* locellus = officina_xar_addere(sf->variabilia);

            si (locellus != NIHIL)
            {
                *locellus = v;
            }
        }
    }
}


/* ==================================================
 * Collectio: modulus
 * ================================================== */

b32
indicium_modulum_colligere (
           IndiciumScriptor* s,
    constans MedullaModulus* modulus,
      constans SilvaParsura* parsura,
             SilvaSemantica* sem)
{
    i32 numerus_functionum;
    i32 f;

    si (s == NIHIL || modulus == NIHIL || parsura == NIHIL)
    {
        redde FALSUM;
    }
    numerus_functionum = officina_xar_numerus(modulus->functiones);
    per (f = ZEPHYRUM; f < numerus_functionum; f++)
    {
        constans MedullaFunctio* functio =
            *(MedullaFunctio**)officina_xar_obtinere(modulus->functiones,
                (i32)f);
        ScriptorFunctio* sf;
             AciesPrior  prior;
                    i32  index_planus = ZEPHYRUM;
                    i32  b;
                    i32  numerus_bloccorum;

        /* aperire */
        {
            i8* clavis_octeti = officina_piscina_allocare(s->piscina,
                magnitudo(vacuum*));
            OfficinaChorda clavis;
               i32 sf_index = officina_xar_numerus(s->functiones);

            sf = officina_xar_addere(s->functiones);
            si (sf == NIHIL || clavis_octeti == NIHIL)
            {
                redde FALSUM;
            }
            memset(sf, ZEPHYRUM, magnitudo(ScriptorFunctio));
            sf->functio = functio;
            sf->titulus = _internare(s, functio->titulus);
            sf->lineae = officina_xar_creare(s->piscina,
                (i32)magnitudo(ScriptorLinea));
            sf->variabilia = officina_xar_creare(s->piscina,
                (i32)magnitudo(IndiciumVariabile));
            si (sf->lineae == NIHIL || sf->variabilia == NIHIL)
            {
                redde FALSUM;
            }
            memcpy(clavis_octeti, &functio, magnitudo(vacuum*));
            clavis.datum    = clavis_octeti;
            clavis.mensura  = (i32)magnitudo(vacuum*);
            (vacuum)officina_tabula_dispersa_inserere(s->functiones_tabula,
                clavis, (vacuum*)(memoriae_index)sf_index);
        }
        prior.initium      = ZEPHYRUM;
        prior.numerus      = ZEPHYRUM;
        numerus_bloccorum  = officina_xar_numerus(functio->blocci);
        per (b = ZEPHYRUM; b < numerus_bloccorum; b++)
        {
            constans MedullaBloccus* bloccus =
                medulla_bloccum_obtinere(functio, (s32)b);
            i32 n = officina_xar_numerus(bloccus->instructiones);
            i32 k;

            per (k = ZEPHYRUM; k < n; k++)
            {
                constans MedullaInstructio* instructio =
                    (constans MedullaInstructio*)officina_xar_obtinere(
                        bloccus->instructiones, (i32)k);

                si (instructio->origo != NIHIL)
                {
                    _aciem_colligere(s, sf, parsura, index_planus,
                        instructio->origo, &prior);
                }
                index_planus++;
            }
        }
        sf->instructiones_numerus = index_planus;
        si (sem != NIHIL)
        {
            _variabilia_colligere(s, sf, functio, sem);
        }
    }
    redde VERUM;
}


/* ==================================================
 * Scribere: iunctura ordine conexionis + retro + plagula
 * ================================================== */

nomen structura {
    i32 linea;
    i32 functio;
    i32 instructio;
} RetroTriplum;

interior integer
_tripla_comparare (
    constans vacuum* a,
    constans vacuum* b)
{
    constans RetroTriplum* ta = (constans RetroTriplum*)a;
    constans RetroTriplum* tb = (constans RetroTriplum*)b;

    si (ta->linea != tb->linea)
    {
        redde (ta->linea < tb->linea) ? -1 : 1;
    }
    si (ta->functio != tb->functio)
    {
        redde (ta->functio < tb->functio) ? -1 : 1;
    }
    si (ta->instructio != tb->instructio)
    {
        redde (ta->instructio < tb->instructio) ? -1 : 1;
    }
    redde 0;
}

interior i32
_instructiones_numerare (
    constans MedullaFunctio* functio)
{
    i32 summa = ZEPHYRUM;
    i32 b;
    i32 numerus_bloccorum;

    si (functio == NIHIL || functio->blocci == NIHIL)
    {
        redde ZEPHYRUM;
    }
    numerus_bloccorum = officina_xar_numerus(functio->blocci);
    per (b = ZEPHYRUM; b < numerus_bloccorum; b++)
    {
        constans MedullaBloccus* bloccus =
            medulla_bloccum_obtinere(functio, (s32)b);

        summa += officina_xar_numerus(bloccus->instructiones);
    }
    redde summa;
}

interior vacuum*
_xar_in_tabulam (
           OfficinaPiscina* piscina,
      constans OfficinaXar* xar,
    memoriae_index  elementi_octeti,
               i32* numerus_out)
{
       i32  numerus = officina_xar_numerus(xar);
    vacuum* tabula;

    *numerus_out = numerus;
    si (numerus == ZEPHYRUM)
    {
        redde NIHIL;
    }
    tabula = officina_piscina_allocare(piscina,
        (memoriae_index)numerus * elementi_octeti);
    si (tabula == NIHIL)
    {
        *numerus_out = ZEPHYRUM;
        redde NIHIL;
    }
    (vacuum)officina_xar_copiare_ad_tabulam(xar, tabula, ZEPHYRUM, numerus);
    redde tabula;
}

b32
indicium_scribere (
      IndiciumScriptor* s,
      constans Conexio* conexio,
    constans character* via)
{
    OfficinaXar* moduli_res;
    OfficinaXar* functiones_res;
    OfficinaXar* lineae_indices;
    OfficinaXar* lineae_res;
    OfficinaXar* variabilia_res;
    OfficinaXar* viae_res;
    OfficinaXar* retro_lineae;
    OfficinaXar* retro_intervalla;
    OfficinaXar* retro_situs;
    OfficinaXar* tripla_per_viam;          /* Xar* valore, per viam */
    i32  numerus_functionum;
    i32  numerus_modulorum;
    i32  numerus_viarum;
    i32  f;
    i32  m;
    i32  v;

    si (s == NIHIL || conexio == NIHIL || via == NIHIL)
    {
        redde FALSUM;
    }
    moduli_res = officina_xar_creare(s->piscina,
        (i32)magnitudo(IndiciumModulus));
    functiones_res = officina_xar_creare(s->piscina,
        (i32)magnitudo(IndiciumFunctio));
    lineae_indices = officina_xar_creare(s->piscina, (i32)magnitudo(i32));
    lineae_res = officina_xar_creare(s->piscina,
        (i32)magnitudo(IndiciumLinea));
    variabilia_res = officina_xar_creare(s->piscina,
        (i32)magnitudo(IndiciumVariabile));
    viae_res = officina_xar_creare(s->piscina, (i32)magnitudo(IndiciumVia));
    retro_lineae = officina_xar_creare(s->piscina, (i32)magnitudo(i32));
    retro_intervalla = officina_xar_creare(s->piscina, (i32)magnitudo(i32));
    retro_situs = officina_xar_creare(s->piscina,
        (i32)magnitudo(IndiciumSitus));
    tripla_per_viam = officina_xar_creare(s->piscina, (i32)magnitudo(OfficinaXar*));
    si (   moduli_res     == NIHIL || functiones_res == NIHIL
        || lineae_indices == NIHIL || lineae_res == NIHIL
        || variabilia_res == NIHIL || viae_res == NIHIL
        || retro_lineae   == NIHIL || retro_intervalla == NIHIL
        || retro_situs    == NIHIL || tripla_per_viam == NIHIL)
    {
        redde FALSUM;
    }

    /* moduli (ordo conexionis) */
    numerus_modulorum = (i32)conexio_numerus_modulorum(conexio);
    per (m = ZEPHYRUM; m < numerus_modulorum; m++)
    {
        constans MedullaModulus* modulus =
            conexio_modulum_obtinere(conexio, (s32)m);
        IndiciumModulus* locellus = officina_xar_addere(moduli_res);

        si (locellus == NIHIL)
        {
            redde FALSUM;
        }
        locellus->titulus = (modulus != NIHIL)
            ? _internare(s, modulus->titulus) : ZEPHYRUM;
    }

    /* sinus triplorum per viam (parati) */
    numerus_viarum = officina_xar_numerus(s->viae);
    per (v = ZEPHYRUM; v < numerus_viarum; v++)
    {
        OfficinaXar** locellus = officina_xar_addere(tripla_per_viam);

        si (locellus == NIHIL)
        {
            redde FALSUM;
        }
        *locellus = officina_xar_creare(s->piscina,
            (i32)magnitudo(RetroTriplum));
        si (*locellus == NIHIL)
        {
            redde FALSUM;
        }
    }

    /* functiones (ordo conexionis; iunctura per monstratorem) */
    numerus_functionum = (i32)conexio_numerus_functionum(conexio);
    per (f = ZEPHYRUM; f < numerus_functionum; f++)
    {
        constans ConexioFunctioNexa* nexa =
            conexio_functionem_obtinere(conexio, (s32)f);
                 IndiciumFunctio  ifu;
        constans ScriptorFunctio* sf = NIHIL;

        memset(&ifu, ZEPHYRUM, magnitudo(IndiciumFunctio));
        ifu.modulus = (i32)nexa->modulus_index;
        {
                i8  octeti[magnitudo(vacuum*)];
            OfficinaChorda  clavis;
            vacuum* valor = NIHIL;

            memcpy(octeti, &nexa->functio, magnitudo(octeti));
            clavis.datum    = octeti;
            clavis.mensura  = (i32)magnitudo(octeti);
            si (officina_tabula_dispersa_invenire(s->functiones_tabula,
                    clavis, &valor))
            {
                sf = (constans ScriptorFunctio*)officina_xar_obtinere(
                    s->functiones, (i32)(memoriae_index)valor);
            }
        }
        ifu.lineae_indices_primus  = officina_xar_numerus(lineae_indices);
        ifu.lineae_res_primus      = officina_xar_numerus(lineae_res);
        ifu.variabilia_prima       = officina_xar_numerus(variabilia_res);
        si (sf != NIHIL)
        {
            i32 n = officina_xar_numerus(sf->lineae);
            i32 k;

            ifu.titulus                = sf->titulus;
            ifu.instructiones_numerus  = sf->instructiones_numerus;
            ifu.lineae_numerus         = n;
            per (k = ZEPHYRUM; k < n; k++)
            {
                constans ScriptorLinea* sl =
                    (constans ScriptorLinea*)officina_xar_obtinere(
                        sf->lineae, k);
                i32* index_locellus = officina_xar_addere(lineae_indices);
                IndiciumLinea* res_locellus = officina_xar_addere(lineae_res);

                si (   index_locellus == NIHIL
                    || res_locellus   == NIHIL)
                {
                    redde FALSUM;
                }
                *index_locellus            = sl->instructio;
                res_locellus->via          = sl->via;
                res_locellus->linea        = sl->linea;
                res_locellus->profunditas  = sl->profunditas;
                res_locellus->nomen_macro  = sl->nomen_macro;
                /* radix -> triplum retro */
                si (sl->profunditas == ZEPHYRUM)
                {
                    OfficinaXar** sinus = (OfficinaXar**)officina_xar_obtinere(
                        tripla_per_viam, sl->via);
                    RetroTriplum* triplum = officina_xar_addere(*sinus);

                    si (triplum == NIHIL)
                    {
                        redde FALSUM;
                    }
                    triplum->linea       = sl->linea;
                    triplum->functio     = f;
                    triplum->instructio  = sl->instructio;
                }
            }
            {
                i32 k2 = officina_xar_numerus(sf->variabilia);
                i32 j;

                ifu.variabilia_numerus = k2;
                per (j = ZEPHYRUM; j < k2; j++)
                {
                    IndiciumVariabile* locellus =
                        officina_xar_addere(variabilia_res);

                    si (locellus == NIHIL)
                    {
                        redde FALSUM;
                    }
                    *locellus = *(IndiciumVariabile*)officina_xar_obtinere(
                        sf->variabilia, j);
                }
            }
        }
        alioquin
        {
            ifu.titulus = _internare(s, nexa->functio->titulus);
            ifu.instructiones_numerus =
                _instructiones_numerare(nexa->functio);
            ifu.lineae_numerus = ZEPHYRUM;
        }
        /* introitus claudens (semper) */
        {
            i32* claudens = officina_xar_addere(lineae_indices);

            si (claudens == NIHIL)
            {
                redde FALSUM;
            }
            *claudens = ifu.instructiones_numerus;
        }
        {
            IndiciumFunctio* locellus = officina_xar_addere(functiones_res);

            si (locellus == NIHIL)
            {
                redde FALSUM;
            }
            *locellus = ifu;
        }
    }

    /* retro: per viam, ordinata */
    per (v = ZEPHYRUM; v < numerus_viarum; v++)
    {
                 OfficinaXar** sinus = (OfficinaXar**)officina_xar_obtinere(tripla_per_viam, v);
                 i32   n;
        RetroTriplum*  tabula;
         IndiciumVia   iv;
                 i32   k;
                 i32   linea_prior = (i32)-I;   /* valor impossibilis */

        iv.titulus                  = *(i32*)officina_xar_obtinere(s->viae, v);
        iv.retro_lineae_primus      = officina_xar_numerus(retro_lineae);
        iv.retro_intervalla_primus  = officina_xar_numerus(retro_intervalla);
        iv.retro_numerus            = ZEPHYRUM;
        tabula = (RetroTriplum*)_xar_in_tabulam(s->piscina, *sinus,
            magnitudo(RetroTriplum), &n);
        si (n > ZEPHYRUM)
        {
            qsort(tabula, (memoriae_index)n,
                magnitudo(RetroTriplum), _tripla_comparare);
        }
        per (k = ZEPHYRUM; k < n; k++)
        {
            si (tabula[k].linea != linea_prior)
            {
                i32* linea_locellus  = officina_xar_addere(retro_lineae);
                i32* intervallum     = officina_xar_addere(retro_intervalla);

                si (linea_locellus == NIHIL || intervallum == NIHIL)
                {
                    redde FALSUM;
                }
                *linea_locellus  = tabula[k].linea;
                *intervallum     = officina_xar_numerus(retro_situs);
                iv.retro_numerus++;
                linea_prior = tabula[k].linea;
            }
            {
                IndiciumSitus* situs = officina_xar_addere(retro_situs);

                si (situs == NIHIL)
                {
                    redde FALSUM;
                }
                situs->functio     = tabula[k].functio;
                situs->instructio  = tabula[k].instructio;
            }
        }
        {
            i32* clausura = officina_xar_addere(retro_intervalla);

            si (clausura == NIHIL)
            {
                redde FALSUM;
            }
            *clausura = officina_xar_numerus(retro_situs);
        }
        {
            IndiciumVia* locellus = officina_xar_addere(viae_res);

            si (locellus == NIHIL)
            {
                redde FALSUM;
            }
            *locellus = iv;
        }
    }

    /* plagula: caput + directorium + sectiones (8-ordinatae) */
    {
                vacuum* sectio_data[INDICIUM_SECTIO_NUMERUS];
                   i32  sectio_numeri[INDICIUM_SECTIO_NUMERUS];
         IndiciumCaput  caput;
        IndiciumSectio  directorium[INDICIUM_SECTIO_NUMERUS];
                   i32  cursor;
                   i32  g;
        FILE* plagula;

        sectio_data[INDICIUM_SECTIO_CHORDAE_DATA] =
            _xar_in_tabulam(s->piscina, s->chordae_datum,
                magnitudo(i8),
                &sectio_numeri[INDICIUM_SECTIO_CHORDAE_DATA]);
        sectio_data[INDICIUM_SECTIO_CHORDAE_OFFSETA] =
            _xar_in_tabulam(s->piscina, s->chordae_offseta,
                magnitudo(i32),
                &sectio_numeri[INDICIUM_SECTIO_CHORDAE_OFFSETA]);
        sectio_data[INDICIUM_SECTIO_VIAE] =
            _xar_in_tabulam(s->piscina, viae_res,
                magnitudo(IndiciumVia),
                &sectio_numeri[INDICIUM_SECTIO_VIAE]);
        sectio_data[INDICIUM_SECTIO_MODULI] =
            _xar_in_tabulam(s->piscina, moduli_res,
                magnitudo(IndiciumModulus),
                &sectio_numeri[INDICIUM_SECTIO_MODULI]);
        sectio_data[INDICIUM_SECTIO_FUNCTIONES] =
            _xar_in_tabulam(s->piscina, functiones_res,
                magnitudo(IndiciumFunctio),
                &sectio_numeri[INDICIUM_SECTIO_FUNCTIONES]);
        sectio_data[INDICIUM_SECTIO_LINEAE_INDICES] =
            _xar_in_tabulam(s->piscina, lineae_indices,
                magnitudo(i32),
                &sectio_numeri[INDICIUM_SECTIO_LINEAE_INDICES]);
        sectio_data[INDICIUM_SECTIO_LINEAE_RES] =
            _xar_in_tabulam(s->piscina, lineae_res,
                magnitudo(IndiciumLinea),
                &sectio_numeri[INDICIUM_SECTIO_LINEAE_RES]);
        sectio_data[INDICIUM_SECTIO_RETRO_LINEAE] =
            _xar_in_tabulam(s->piscina, retro_lineae,
                magnitudo(i32),
                &sectio_numeri[INDICIUM_SECTIO_RETRO_LINEAE]);
        sectio_data[INDICIUM_SECTIO_RETRO_INTERVALLA] =
            _xar_in_tabulam(s->piscina, retro_intervalla,
                magnitudo(i32),
                &sectio_numeri[INDICIUM_SECTIO_RETRO_INTERVALLA]);
        sectio_data[INDICIUM_SECTIO_RETRO_SITUS] =
            _xar_in_tabulam(s->piscina, retro_situs,
                magnitudo(IndiciumSitus),
                &sectio_numeri[INDICIUM_SECTIO_RETRO_SITUS]);
        sectio_data[INDICIUM_SECTIO_VARIABILIA] =
            _xar_in_tabulam(s->piscina, variabilia_res,
                magnitudo(IndiciumVariabile),
                &sectio_numeri[INDICIUM_SECTIO_VARIABILIA]);

        cursor = (i32)(magnitudo(IndiciumCaput)
            + (memoriae_index)INDICIUM_SECTIO_NUMERUS
                * magnitudo(IndiciumSectio));
        cursor = (cursor + VII) & ~(i32)VII;
        per (g = ZEPHYRUM; g < (i32)INDICIUM_SECTIO_NUMERUS; g++)
        {
            i32 octeti = (i32)((memoriae_index)sectio_numeri[g]
                * _elementi_magnitudines[g]);

            directorium[g].offset = cursor;
            directorium[g].magnitudo_octetorum = octeti;
            cursor = (cursor + octeti + VII) & ~(i32)VII;
        }
        memcpy(caput.magica, INDICIUM_MAGICA,
            magnitudo(caput.magica));
        caput.versio             = (i32)INDICIUM_VERSIO;
        caput.numerus_sectionum  = (i32)INDICIUM_SECTIO_NUMERUS;

        plagula = lectiones_fopen(via, "wb");
        si (plagula == NIHIL)
        {
            redde FALSUM;
        }
        {
            b32 bene = VERUM;
            i32 scriptum = (i32)magnitudo(IndiciumCaput)
                + (i32)((memoriae_index)INDICIUM_SECTIO_NUMERUS
                    * magnitudo(IndiciumSectio));
            interior constans i8 ZERI[VIII] = { 0, 0, 0, 0,
                0, 0, 0, 0 };

            bene = bene && fwrite(&caput, magnitudo(IndiciumCaput),
                I, plagula) == (memoriae_index)I;
            bene = bene && fwrite(directorium,
                magnitudo(IndiciumSectio),
                (memoriae_index)INDICIUM_SECTIO_NUMERUS, plagula)
                    == (memoriae_index)INDICIUM_SECTIO_NUMERUS;
            per (g = ZEPHYRUM; bene
                && g < (i32)INDICIUM_SECTIO_NUMERUS; g++)
            {
                /* solum ordinatio: zeri usque ad offset */
                dum (bene && scriptum < directorium[g].offset)
                {
                    i32 restat = directorium[g].offset - scriptum;
                    i32 gradus = (restat < (i32)VIII)
                        ? restat : (i32)VIII;

                    bene = fwrite(ZERI, I, (memoriae_index)gradus,
                        plagula) == (memoriae_index)gradus;
                    scriptum += gradus;
                }
                si (   bene
                    && directorium[g].magnitudo_octetorum
                        > ZEPHYRUM)
                {
                    bene = fwrite(sectio_data[g], I,
                        (memoriae_index)
                            directorium[g].magnitudo_octetorum,
                        plagula) == (memoriae_index)
                            directorium[g].magnitudo_octetorum;
                    scriptum += directorium[g].magnitudo_octetorum;
                }
            }
            si (fclose(plagula) != 0)
            {
                bene = FALSUM;
            }
            redde bene;
        }
    }
}


/* ==================================================
 * Lector
 * ================================================== */

structura IndiciumLector {
    constans i8* datum;
            i32  mensura;
    constans i8* sectio_datum[INDICIUM_SECTIO_NUMERUS];
            i32  sectio_numerus[INDICIUM_SECTIO_NUMERUS];
};

IndiciumLector*
indicium_aperire (
               OfficinaPiscina* piscina,
    constans character* via)
{
    FILE* plagula;
    long mensura_l;
    i32 mensura;
    i8* datum;
    IndiciumLector* lector;
    constans IndiciumCaput* caput;
    constans IndiciumSectio* directorium;
    i32 g;

    si (piscina == NIHIL || via == NIHIL)
    {
        redde NIHIL;
    }
    plagula = lectiones_fopen(via, "rb");
    si (plagula == NIHIL)
    {
        redde NIHIL;
    }
    fseek(plagula, 0L, SEEK_END);
    mensura_l = ftell(plagula);
    fseek(plagula, 0L, SEEK_SET);
    si (mensura_l < (long)(magnitudo(IndiciumCaput)
            + (memoriae_index)INDICIUM_SECTIO_NUMERUS
                * magnitudo(IndiciumSectio)))
    {
        fclose(plagula);
        redde NIHIL;
    }
    mensura  = (i32)mensura_l;
    datum    = (i8*)officina_piscina_allocare(piscina, (memoriae_index)mensura);
    si (   datum == NIHIL
        || fread(datum, I, (memoriae_index)mensura, plagula)
            != (memoriae_index)mensura)
    {
        fclose(plagula);
        redde NIHIL;
    }
    fclose(plagula);

    caput = (constans IndiciumCaput*)(constans vacuum*)datum;
    si (   memcmp(caput->magica, INDICIUM_MAGICA,
            magnitudo(caput->magica)) != 0
        || caput->versio != (i32)INDICIUM_VERSIO
        || caput->numerus_sectionum
            != (i32)INDICIUM_SECTIO_NUMERUS)
    {
        redde NIHIL;   /* magica aliena aut versio - dure reiecta */
    }
    directorium = (constans IndiciumSectio*)(constans vacuum*)
        (datum + magnitudo(IndiciumCaput));
    lector = officina_piscina_allocare(piscina, magnitudo(IndiciumLector));
    si (lector == NIHIL)
    {
        redde NIHIL;
    }
    lector->datum    = datum;
    lector->mensura  = mensura;
    per (g = ZEPHYRUM; g < (i32)INDICIUM_SECTIO_NUMERUS; g++)
    {
        constans IndiciumSectio* sectio = &directorium[g];

        /* clausulae "< 0" mortuae remotae (2026-07-17): agri i32
         * formati; summa in memoriae_index (64-bit) sine volutione
         * - cohibitio summae contra mensuram valores QUOSVIS capit */
        si (   (memoriae_index)sectio->offset
                + (memoriae_index)sectio->magnitudo_octetorum
                > (memoriae_index)mensura
            || (_elementi_magnitudines[g] > 0U
                && (memoriae_index)sectio->magnitudo_octetorum
                    % _elementi_magnitudines[g] != 0U))
        {
            redde NIHIL;
        }
        lector->sectio_datum[g] = datum + sectio->offset;
        lector->sectio_numerus[g] =
            (i32)((memoriae_index)sectio->magnitudo_octetorum
                / _elementi_magnitudines[g]);
    }
    redde lector;
}

OfficinaChorda
indicium_chorda (
    constans IndiciumLector* lector,
                        i32  index)
{
    constans i32* offseta;
             i32  numerus;

    si (lector == NIHIL)
    {
        redde _ch_vacua();
    }
    offseta = (constans i32*)(constans vacuum*)
        lector->sectio_datum[INDICIUM_SECTIO_CHORDAE_OFFSETA];
    numerus = lector->sectio_numerus[
        INDICIUM_SECTIO_CHORDAE_OFFSETA] - I;
    si (index >= numerus)
    {
        redde _ch_vacua();
    }
    {
        OfficinaChorda c;
        unio { constans i8* c; i8* m; } u;

        u.c = lector->sectio_datum[INDICIUM_SECTIO_CHORDAE_DATA]
            + offseta[index];
        c.datum    = u.m;
        c.mensura  = offseta[index + I] - offseta[index];
        redde c;
    }
}

OfficinaChorda
indicium_via_chorda (
    constans IndiciumLector* lector,
                        i32  via_index)
{
    constans IndiciumVia* viae;

    si (   lector    == NIHIL
        || via_index >= lector->sectio_numerus[INDICIUM_SECTIO_VIAE])
    {
        redde _ch_vacua();
    }
    viae = (constans IndiciumVia*)(constans vacuum*)
        lector->sectio_datum[INDICIUM_SECTIO_VIAE];
    redde indicium_chorda(lector, viae[via_index].titulus);
}

i32
indicium_functiones_numerus (
    constans IndiciumLector* lector)
{
    si (lector == NIHIL)
    {
        redde ZEPHYRUM;
    }
    redde lector->sectio_numerus[INDICIUM_SECTIO_FUNCTIONES];
}

constans IndiciumFunctio*
indicium_functio (
    constans IndiciumLector* lector,
                        i32  index)
{
    si (   lector == NIHIL || index
        >= lector->sectio_numerus[INDICIUM_SECTIO_FUNCTIONES])
    {
        redde NIHIL;
    }
    redde (constans IndiciumFunctio*)(constans vacuum*)
        lector->sectio_datum[INDICIUM_SECTIO_FUNCTIONES] + index;
}

s32
indicium_functionem_quaerere (
    constans IndiciumLector* lector,
                     OfficinaChorda  titulus)
{
    i32 numerus;
    i32 f;

    si (lector == NIHIL)
    {
        redde -I;
    }
    numerus = lector->sectio_numerus[INDICIUM_SECTIO_FUNCTIONES];
    per (f = ZEPHYRUM; f < numerus; f++)
    {
        constans IndiciumFunctio* ifu = indicium_functio(lector, f);

        si (_ind_chordae_aequales(titulus,
                indicium_chorda(lector, ifu->titulus)))
        {
            redde (s32)f;
        }
    }
    redde -I;
}

i32
indicium_lineas_de_instructione (
    constans IndiciumLector*  lector,
                        i32   functio_index,
                        i32   instructio,
     constans IndiciumLinea** acies_out)
{
    constans IndiciumFunctio* ifu;
                constans i32* indices;
      constans IndiciumLinea* res;
                         i32  n;
                         i32  imus;
                         i32  summus;
                         i32  primus;
                         i32  numerus;

    *acies_out  = NIHIL;
    ifu         = indicium_functio(lector, functio_index);
    si (ifu == NIHIL || ifu->lineae_numerus == ZEPHYRUM)
    {
        redde ZEPHYRUM;
    }
    indices = (constans i32*)(constans vacuum*)
        lector->sectio_datum[INDICIUM_SECTIO_LINEAE_INDICES]
        + ifu->lineae_indices_primus;
    res = (constans IndiciumLinea*)(constans vacuum*)
        lector->sectio_datum[INDICIUM_SECTIO_LINEAE_RES]
        + ifu->lineae_res_primus;
    n = ifu->lineae_numerus;
    si (   instructio < indices[ZEPHYRUM]
        || instructio >= indices[n])   /* [n] = claudens */
    {
        redde ZEPHYRUM;
    }
    /* quaestio binaria: maximus i cum indices[i] <= instructio */
    imus    = ZEPHYRUM;
    summus  = n - I;
    dum (imus < summus)
    {
        i32 medius = imus + (summus - imus + I) / II;

        si (indices[medius] <= instructio)
        {
            imus = medius;
        }
        alioquin
        {
            summus = medius - I;
        }
    }
    /* acies acervata: introitus consecutivi eodem indice */
    primus = imus;
    dum (   primus > ZEPHYRUM
         && indices[primus - I] == indices[imus])
    {
        primus--;
    }
    numerus = I;
    dum (   primus + numerus < n
         && indices[primus + numerus] == indices[primus])
    {
        numerus++;
    }
    *acies_out = res + primus;
    redde numerus;
}

i32
indicium_situs_de_linea (
    constans IndiciumLector*  lector,
                     OfficinaChorda   via,
                        i32   linea,
     constans IndiciumSitus** acies_out)
{
    constans IndiciumVia* viae;
                     i32  numerus_viarum;
                     i32  v;

    *acies_out = NIHIL;
    si (lector == NIHIL)
    {
        redde ZEPHYRUM;
    }
    viae = (constans IndiciumVia*)(constans vacuum*)
        lector->sectio_datum[INDICIUM_SECTIO_VIAE];
    numerus_viarum = lector->sectio_numerus[INDICIUM_SECTIO_VIAE];
    per (v = ZEPHYRUM; v < numerus_viarum; v++)
    {
        constans i32* lineae;
        constans i32* intervalla;
                 i32  imus;
                 i32  summus;

        si (!_ind_chordae_aequales(via,
                indicium_chorda(lector, viae[v].titulus)))
        {
            perge;
        }
        si (viae[v].retro_numerus == ZEPHYRUM)
        {
            redde ZEPHYRUM;
        }
        lineae = (constans i32*)(constans vacuum*)
            lector->sectio_datum[INDICIUM_SECTIO_RETRO_LINEAE]
            + viae[v].retro_lineae_primus;
        intervalla = (constans i32*)(constans vacuum*)
            lector->sectio_datum[INDICIUM_SECTIO_RETRO_INTERVALLA]
            + viae[v].retro_intervalla_primus;
        imus    = ZEPHYRUM;
        summus  = viae[v].retro_numerus - I;
        dum (imus < summus)
        {
            i32 medius = imus + (summus - imus) / II;

            si (lineae[medius] < linea)
            {
                imus = medius + I;
            }
            alioquin
            {
                summus = medius;
            }
        }
        si (lineae[imus] != linea)
        {
            redde ZEPHYRUM;   /* congruentia exacta v0 */
        }
        *acies_out = (constans IndiciumSitus*)(constans vacuum*)
            lector->sectio_datum[INDICIUM_SECTIO_RETRO_SITUS]
            + intervalla[imus];
        redde intervalla[imus + I] - intervalla[imus];
    }
    redde ZEPHYRUM;
}

i32
indicium_variabilia_functionis (
       constans IndiciumLector*  lector,
                           i32   functio_index,
    constans IndiciumVariabile** acies_out)
{
    constans IndiciumFunctio* ifu;

    *acies_out  = NIHIL;
    ifu         = indicium_functio(lector, functio_index);
    si (ifu == NIHIL || ifu->variabilia_numerus == ZEPHYRUM)
    {
        redde ZEPHYRUM;
    }
    *acies_out = (constans IndiciumVariabile*)(constans vacuum*)
        lector->sectio_datum[INDICIUM_SECTIO_VARIABILIA]
        + ifu->variabilia_prima;
    redde ifu->variabilia_numerus;
}

/* ================= ex officina/fontes/officina_medulla_fluxus.c ================= */

#define FLUXUS_NULLUM 0xFFFFFFFF

nomen structura {
    s32  caput;
     i8* corpus;                  /* larva bloccorum (0/1) */
} FluxusAnsa;

structura MedullaFluxus {
    constans MedullaFunctio* functio;
                        s32  numerus_bloccorum;
                        s32  numerus_registrorum;
                        s32* successores;        /* II per bloccum */
                        s32* numerus_successorum;
                        s32* praedecessores;     /* contigue */
                        s32* praedecessores_initium; /* n + 1 */
                        b32* attingibilis;
                        s32* ordo;
                        s32  numerus_ordinis;
                        s32* profunditas;
                        i32* plani;              /* per k in ordine */
                        i32  numerus_instructionum;
                        i32* initium;            /* per registrum */
                        i32* finis;
                        i32* vocationes;         /* positiones usus */
                        i32  numerus_vocationum;
};


    /* ==================================================
     * Adiumenta
     * ================================================== */

interior vacuum*
_allocare (
           OfficinaPiscina* piscina,
    memoriae_index  numerus,
    memoriae_index  magnitudo_elementi)
{
    vacuum* p;

    p = officina_piscina_allocare(piscina,
        (numerus == ZEPHYRUM ? I : numerus) * magnitudo_elementi);
    si (p != NIHIL)
    {
        memset(p, ZEPHYRUM,
            (numerus == ZEPHYRUM ? I : numerus) * magnitudo_elementi);
    }
    redde p;
}

interior constans MedullaBloccus*
_bloccus (
    constans MedullaFunctio* functio,
                        s32  index)
{
    redde (constans MedullaBloccus*)officina_xar_obtinere(functio->blocci,
        (i32)index);
}

interior constans MedullaInstructio*
_instructio (
    constans MedullaBloccus* bloccus,
                        i32  index)
{
    redde (constans MedullaInstructio*)officina_xar_obtinere(
        bloccus->instructiones, index);
}

interior b32
_bitum (
    constans i32* vector,
             s32  index)
{
    redde (vector[index >> V] & ((i32)I << (index & 0x1F)))
        != ZEPHYRUM;
}

interior vacuum
_bitum_ponere (
    i32* vector,
    s32  index)
{
    vector[index >> V] |= (i32)I << (index & 0x1F);
}

/* registra quae instructio legit: operanda a, b, c (REGISTRUM) et
 * argumenta vocationis in stiva. Reddit numerum in lecta (VI +
 * argumenta summum; capacitas a vocante data). */
interior s32
_lectiones (
       constans MedullaFunctio* functio,
    constans MedullaInstructio* instructio,
                           s32* lecta,
                           s32  capacitas)
{
    s32 numerus;
    s32 k;

    numerus = ZEPHYRUM;
    si (   instructio->a.genus == MEDULLA_OPERANDUM_REGISTRUM
        && numerus < capacitas)
    {
        lecta[numerus++] = instructio->a.datum.index;
    }
    si (   instructio->b.genus == MEDULLA_OPERANDUM_REGISTRUM
        && numerus < capacitas)
    {
        lecta[numerus++] = instructio->b.datum.index;
    }
    si (   instructio->c.genus == MEDULLA_OPERANDUM_REGISTRUM
        && numerus < capacitas)
    {
        lecta[numerus++] = instructio->c.datum.index;
    }
    si (   instructio->op          == MEDULLA_OP_VOCARE
        && instructio->extra_index >= ZEPHYRUM)
    {
        per (k = ZEPHYRUM; k < instructio->extra_numerus; k++)
        {
            constans MedullaOperandum* argumentum;

            argumentum = (constans MedullaOperandum*)officina_xar_obtinere(
                functio->operanda,
                (i32)(instructio->extra_index + k));
            si (   argumentum        != NIHIL
                && argumentum->genus == MEDULLA_OPERANDUM_REGISTRUM
                && numerus < capacitas)
            {
                lecta[numerus++] = argumentum->datum.index;
            }
        }
    }
    redde numerus;
}

interior s32
_lectionum_capacitas (
    constans MedullaInstructio* instructio)
{
    redde III + ((instructio->op == MEDULLA_OP_VOCARE
        && instructio->extra_numerus > ZEPHYRUM)
        ? instructio->extra_numerus : ZEPHYRUM);
}


    /* ==================================================
     * 1. Successores et praedecessores
     * ================================================== */

interior vacuum
_successores (
    MedullaFluxus* f)
{
    s32 b;

    per (b = ZEPHYRUM; b < f->numerus_bloccorum; b++)
    {
           constans MedullaBloccus* bloccus;
        constans MedullaInstructio* ultima;
                               i32  numerus;

        bloccus = _bloccus(f->functio, b);
        numerus = officina_xar_numerus(bloccus->instructiones);
        si (numerus == ZEPHYRUM)
        {
            perge;
        }
        ultima = _instructio(bloccus, numerus - I);
        si (ultima->a.genus == MEDULLA_OPERANDUM_BLOCCUS)
        {
            f->successores[b * II + f->numerus_successorum[b]++] =
                ultima->a.datum.index;
        }
        si (ultima->b.genus == MEDULLA_OPERANDUM_BLOCCUS)
        {
            f->successores[b * II + f->numerus_successorum[b]++] =
                ultima->b.datum.index;
        }
        si (   ultima->c.genus == MEDULLA_OPERANDUM_BLOCCUS
            && f->numerus_successorum[b] < II)
        {
            f->successores[b * II + f->numerus_successorum[b]++] =
                ultima->c.datum.index;
        }
    }
}

/* ordine fontis crescente, sine duplicibus (ramus ad idem bis) */
interior b32
_praedecessores (
    MedullaFluxus* f,
          OfficinaPiscina* piscina)
{
    s32* numeri;
    s32* cursores;
    s32  b;
    s32  k;
    s32  summa;

    numeri = (s32*)_allocare(piscina,
        (memoriae_index)f->numerus_bloccorum, magnitudo(s32));
    cursores = (s32*)_allocare(piscina,
        (memoriae_index)f->numerus_bloccorum, magnitudo(s32));
    f->praedecessores_initium = (s32*)_allocare(piscina,
        (memoriae_index)f->numerus_bloccorum + I, magnitudo(s32));
    si (   numeri                    == NIHIL || cursores == NIHIL
        || f->praedecessores_initium == NIHIL)
    {
        redde FALSUM;
    }
    per (b = ZEPHYRUM; b < f->numerus_bloccorum; b++)
    {
        per (k = ZEPHYRUM; k < f->numerus_successorum[b]; k++)
        {
            s32 s;

            s = f->successores[b * II + k];
            si (k == I && s == f->successores[b * II])
            {
                perge;
            }
            numeri[s]++;
        }
    }
    summa = ZEPHYRUM;
    per (b = ZEPHYRUM; b < f->numerus_bloccorum; b++)
    {
        f->praedecessores_initium[b]  = summa;
        cursores[b]                   = summa;
        summa                         += numeri[b];
    }
    f->praedecessores_initium[f->numerus_bloccorum] = summa;
    f->praedecessores = (s32*)_allocare(piscina,
        (memoriae_index)summa, magnitudo(s32));
    si (f->praedecessores == NIHIL)
    {
        redde FALSUM;
    }
    per (b = ZEPHYRUM; b < f->numerus_bloccorum; b++)
    {
        per (k = ZEPHYRUM; k < f->numerus_successorum[b]; k++)
        {
            s32 s;

            s = f->successores[b * II + k];
            si (k == I && s == f->successores[b * II])
            {
                perge;
            }
            f->praedecessores[cursores[s]++] = b;
        }
    }
    redde VERUM;
}


    /* ==================================================
     * 2-3. DFS, ansae, profunditas
     * ================================================== */

/* DFS iterativa ex bloccus 0 (successores ordine b, c). ordo_finitorum
 * implet; arcus retro (u -> caput in stiva) in ansas convertit. */
interior b32
_percurrere (
    MedullaFluxus* f,
          OfficinaPiscina* piscina,
              s32* ordo_finitorum,
              s32* numerus_finitorum,
       FluxusAnsa* ansae,
              s32* numerus_ansarum)
{
    s32* stiva;
    s32* proximus;
     i8* status;                  /* 0 novus, 1 in stiva, 2 finitus */
    s32  altitudo;
    s32  n;

    n        = f->numerus_bloccorum;
    stiva    = (s32*)_allocare(piscina, (memoriae_index)n,
        magnitudo(s32));
    proximus = (s32*)_allocare(piscina, (memoriae_index)n,
        magnitudo(s32));
    status   = (i8*)_allocare(piscina, (memoriae_index)n, I);
    si (stiva == NIHIL || proximus == NIHIL || status == NIHIL)
    {
        redde FALSUM;
    }
    *numerus_finitorum  = ZEPHYRUM;
    *numerus_ansarum    = ZEPHYRUM;
    altitudo            = ZEPHYRUM;
    stiva[altitudo++]   = ZEPHYRUM;
    status[0]           = I;
    f->attingibilis[0]  = VERUM;
    dum (altitudo > ZEPHYRUM)
    {
        s32 u;

        u = stiva[altitudo - I];
        si (proximus[u] < f->numerus_successorum[u])
        {
            s32 v;

            v = f->successores[u * II + proximus[u]];
            proximus[u]++;
            si (v < ZEPHYRUM || v >= n)
            {
                perge;
            }
            si (status[v] == ZEPHYRUM)
            {
                status[v]           = I;
                f->attingibilis[v]  = VERUM;
                stiva[altitudo++]   = v;
            }
            alioquin si (status[v] == I)
            {
                /* arcus retro u -> v: ansa capitis v */
                s32 a;

                per (a = ZEPHYRUM; a < *numerus_ansarum; a++)
                {
                    si (ansae[a].caput == v)
                    {
                        frange;
                    }
                }
                si (a == *numerus_ansarum)
                {
                    ansae[a].caput  = v;
                    ansae[a].corpus = (i8*)_allocare(piscina,
                        (memoriae_index)n, I);
                    si (ansae[a].corpus == NIHIL)
                    {
                        redde FALSUM;
                    }
                    ansae[a].corpus[v] = I;
                    (*numerus_ansarum)++;
                }
                /* corpus: ex u retro per praedecessores usque ad
                 * caput (stiva implendi = stiva DFS iam vacua non
                 * est; tabula propria) */
                {
                    s32* opus;
                    s32  numerus_operis;

                    opus = (s32*)_allocare(piscina, (memoriae_index)n,
                        magnitudo(s32));
                    si (opus == NIHIL)
                    {
                        redde FALSUM;
                    }
                    numerus_operis = ZEPHYRUM;
                    si (ansae[a].corpus[u] == ZEPHYRUM)
                    {
                        ansae[a].corpus[u]      = I;
                        opus[numerus_operis++]  = u;
                    }
                    dum (numerus_operis > ZEPHYRUM)
                    {
                        s32 w;
                        s32 p;

                        w = opus[--numerus_operis];
                        per (p = f->praedecessores_initium[w];
                             p < f->praedecessores_initium[w + I]; p++)
                        {
                            s32 x;

                            x = f->praedecessores[p];
                            si (ansae[a].corpus[x] == ZEPHYRUM)
                            {
                                ansae[a].corpus[x]      = I;
                                opus[numerus_operis++]  = x;
                            }
                        }
                    }
                }
            }
        }
        alioquin
        {
            status[u]                               = II;
            ordo_finitorum[(*numerus_finitorum)++]  = u;
            altitudo--;
        }
    }
    redde VERUM;
}


    /* ==================================================
     * 4. Ordo dorsi
     * ================================================== */

interior b32
_regionem_emittere (
          MedullaFluxus* f,
                OfficinaPiscina* piscina,
    constans FluxusAnsa* ansae,
                    s32  numerus_ansarum,
                    s32  caput,
            constans i8* larva,
                     i8* emissi,
           constans s32* ordo_inversus,
                    s32  numerus_inversi)
{
    s32 k;

    per (k = ZEPHYRUM; k < numerus_inversi; k++)
    {
        s32 b;
        s32 a;

        b = ordo_inversus[k];
        si (larva[b] == ZEPHYRUM || emissi[b] != ZEPHYRUM)
        {
            perge;
        }
        a = -I;
        si (b != caput)
        {
            s32 j;

            per (j = ZEPHYRUM; j < numerus_ansarum; j++)
            {
                si (ansae[j].caput == b)
                {
                    a = j;
                    frange;
                }
            }
        }
        si (a >= ZEPHYRUM)
        {
             i8* sub;
            s32  i;

            sub = (i8*)_allocare(piscina,
                (memoriae_index)f->numerus_bloccorum, I);
            si (sub == NIHIL)
            {
                redde FALSUM;
            }
            per (i = ZEPHYRUM; i < f->numerus_bloccorum; i++)
            {
                sub[i] = (i8)(ansae[a].corpus[i] && larva[i]);
            }
            si (!_regionem_emittere(f, piscina, ansae, numerus_ansarum,
                    b, sub, emissi, ordo_inversus, numerus_inversi))
            {
                redde FALSUM;
            }
        }
        alioquin
        {
            f->ordo[f->numerus_ordinis++]  = b;
            emissi[b]                      = I;
        }
    }
    redde VERUM;
}


    /* ==================================================
     * 5-6. Vita et intervalla
     * ================================================== */

interior vacuum
_extendere (
    MedullaFluxus* f,
              s32  r,
              i32  positio)
{
    si (r < ZEPHYRUM || r >= f->numerus_registrorum)
    {
        redde;
    }
    si (f->initium[r] == FLUXUS_NULLUM)
    {
        f->initium[r]  = positio;
        f->finis[r]    = positio;
        redde;
    }
    si (positio < f->initium[r])
    {
        f->initium[r] = positio;
    }
    si (positio > f->finis[r])
    {
        f->finis[r] = positio;
    }
}

interior b32
_vitam_computare (
     MedullaFluxus* f,
           OfficinaPiscina* piscina,
      constans s32* ordo_finitorum,
               s32  numerus_finitorum)
{
    s32  verba;
    i32* usus;
    i32* definitio;
    i32* vivi_in;
    i32* vivi_ex;
    s32* lecta;
    s32  capacitas;
    s32  n;
    s32  b;
    b32  mutatum;

    n      = f->numerus_bloccorum;
    verba  = (f->numerus_registrorum + XXXI) / XXXII;
    si (verba == ZEPHYRUM)
    {
        verba = I;
    }
    usus      = (i32*)_allocare(piscina,
        (memoriae_index)(n * verba), magnitudo(i32));
    definitio = (i32*)_allocare(piscina,
        (memoriae_index)(n * verba), magnitudo(i32));
    vivi_in   = (i32*)_allocare(piscina,
        (memoriae_index)(n * verba), magnitudo(i32));
    vivi_ex   = (i32*)_allocare(piscina,
        (memoriae_index)(n * verba), magnitudo(i32));
    capacitas = CCLVI;
    lecta     = (s32*)_allocare(piscina, (memoriae_index)capacitas,
        magnitudo(s32));
    si (   usus    == NIHIL || definitio == NIHIL || vivi_in == NIHIL
        || vivi_ex == NIHIL || lecta == NIHIL)
    {
        redde FALSUM;
    }

    /* usus (lectum ante definitionem in bloccum) et definitio */
    per (b = ZEPHYRUM; b < n; b++)
    {
        constans MedullaBloccus* bloccus;
                            i32  k;

        si (!f->attingibilis[b])
        {
            perge;
        }
        bloccus = _bloccus(f->functio, b);
        per (k = ZEPHYRUM; k < officina_xar_numerus(bloccus->instructiones);
             k++)
        {
            constans MedullaInstructio* instructio;
                                   s32  numerus;
                                   s32  j;

            instructio = _instructio(bloccus, k);
            si (_lectionum_capacitas(instructio) > capacitas)
            {
                capacitas = _lectionum_capacitas(instructio);
                lecta     = (s32*)_allocare(piscina,
                    (memoriae_index)capacitas, magnitudo(s32));
                si (lecta == NIHIL)
                {
                    redde FALSUM;
                }
            }
            numerus = _lectiones(f->functio, instructio, lecta,
                capacitas);
            per (j = ZEPHYRUM; j < numerus; j++)
            {
                s32 r;

                r = lecta[j];
                si (   r >= ZEPHYRUM && r < f->numerus_registrorum
                    && !_bitum(&definitio[b * verba], r))
                {
                    _bitum_ponere(&usus[b * verba], r);
                }
            }
            si (   instructio->destinatio >= ZEPHYRUM
                && instructio->destinatio < f->numerus_registrorum)
            {
                _bitum_ponere(&definitio[b * verba],
                    instructio->destinatio);
            }
        }
    }

    /* iteratio in postordine usque ad punctum fixum */
    fac
    {
        s32 k;

        mutatum = FALSUM;
        per (k = ZEPHYRUM; k < numerus_finitorum; k++)
        {
            s32 j;
            s32 w;

            b = ordo_finitorum[k];
            per (j = ZEPHYRUM; j < f->numerus_successorum[b]; j++)
            {
                s32 s;

                s = f->successores[b * II + j];
                si (s < ZEPHYRUM || s >= n || !f->attingibilis[s])
                {
                    perge;
                }
                per (w = ZEPHYRUM; w < verba; w++)
                {
                    vivi_ex[b * verba + w] |= vivi_in[s * verba + w];
                }
            }
            per (w = ZEPHYRUM; w < verba; w++)
            {
                i32 novum;

                novum = usus[b * verba + w]
                    | (vivi_ex[b * verba + w]
                       & ~definitio[b * verba + w]);
                si (novum != vivi_in[b * verba + w])
                {
                    vivi_in[b * verba + w]  = novum;
                    mutatum                 = VERUM;
                }
            }
        }
    }
    dum (mutatum);

    /* intervalla in ordine dorsi */
    {
        constans MedullaParametrum* parametrum;
                               i32* basis_plana;
                               i32  summa;
                               i32  positio_k;
                               s32  o;
                               i32  i;

        basis_plana = (i32*)_allocare(piscina, (memoriae_index)n,
            magnitudo(i32));
        si (basis_plana == NIHIL)
        {
            redde FALSUM;
        }
        summa = ZEPHYRUM;
        per (b = ZEPHYRUM; b < n; b++)
        {
            basis_plana[b] = summa;
            summa += officina_xar_numerus(_bloccus(f->functio,
                b)->instructiones);
        }
        f->plani = (i32*)_allocare(piscina, (memoriae_index)summa,
            magnitudo(i32));
        f->vocationes = (i32*)_allocare(piscina,
            (memoriae_index)summa, magnitudo(i32));
        si (f->plani == NIHIL || f->vocationes == NIHIL)
        {
            redde FALSUM;
        }
        per (i = ZEPHYRUM; i < officina_xar_numerus(f->functio->parametra); i++)
        {
            parametrum = (constans MedullaParametrum*)officina_xar_obtinere(
                f->functio->parametra, i);
            _extendere(f, parametrum->index, ZEPHYRUM);
        }
        positio_k = ZEPHYRUM;
        per (o = ZEPHYRUM; o < f->numerus_ordinis; o++)
        {
            constans MedullaBloccus* bloccus;
                                i32  numerus;
                                i32  k;
                                s32  r;

            b        = f->ordo[o];
            bloccus  = _bloccus(f->functio, b);
            numerus  = officina_xar_numerus(bloccus->instructiones);
            si (numerus == ZEPHYRUM)
            {
                perge;
            }
            per (r = ZEPHYRUM; r < f->numerus_registrorum; r++)
            {
                si (_bitum(&vivi_in[b * verba], r))
                {
                    _extendere(f, r, positio_k * II);
                }
                si (_bitum(&vivi_ex[b * verba], r))
                {
                    _extendere(f, r, (positio_k + numerus) * II - I);
                }
            }
            per (k = ZEPHYRUM; k < numerus; k++)
            {
                constans MedullaInstructio* instructio;
                                       s32  lectorum;
                                       s32  j;

                instructio = _instructio(bloccus, k);
                lectorum   = _lectiones(f->functio, instructio, lecta,
                    capacitas);
                per (j = ZEPHYRUM; j < lectorum; j++)
                {
                    _extendere(f, lecta[j], positio_k * II);
                }
                si (instructio->destinatio >= ZEPHYRUM)
                {
                    _extendere(f, instructio->destinatio,
                        positio_k * II + I);
                }
                si (instructio->op == MEDULLA_OP_VOCARE)
                {
                    f->vocationes[f->numerus_vocationum++] =
                        positio_k * II;
                }
                f->plani[positio_k] = basis_plana[b] + k;
                positio_k++;
            }
        }
        f->numerus_instructionum = positio_k;
    }
    redde VERUM;
}


    /* ==================================================
     * Computare
     * ================================================== */

MedullaFluxus*
medulla_fluxus_computare (
                    OfficinaPiscina* piscina,
    constans MedullaFunctio* functio)
{
    MedullaFluxus* f;
              s32* ordo_finitorum;
              s32  numerus_finitorum;
       FluxusAnsa* ansae;
              s32  numerus_ansarum;
              s32* ordo_inversus;
               i8* larva;
               i8* emissi;
              s32  n;
              s32  k;
              s32  a;

    si (   piscina                      == NIHIL || functio == NIHIL
        || officina_xar_numerus(functio->blocci) == ZEPHYRUM)
    {
        redde NIHIL;
    }
    f = (MedullaFluxus*)_allocare(piscina, I, magnitudo(MedullaFluxus));
    si (f == NIHIL)
    {
        redde NIHIL;
    }
    n                       = (s32)officina_xar_numerus(functio->blocci);
    f->functio              = functio;
    f->numerus_bloccorum    = n;
    f->numerus_registrorum  = (s32)officina_xar_numerus(functio->registra);
    f->successores = (s32*)_allocare(piscina,
        (memoriae_index)(n * II), magnitudo(s32));
    f->numerus_successorum = (s32*)_allocare(piscina,
        (memoriae_index)n, magnitudo(s32));
    f->attingibilis = (b32*)_allocare(piscina, (memoriae_index)n,
        magnitudo(b32));
    f->ordo        = (s32*)_allocare(piscina, (memoriae_index)n,
        magnitudo(s32));
    f->profunditas = (s32*)_allocare(piscina, (memoriae_index)n,
        magnitudo(s32));
    f->initium = (i32*)_allocare(piscina,
        (memoriae_index)f->numerus_registrorum, magnitudo(i32));
    f->finis   = (i32*)_allocare(piscina,
        (memoriae_index)f->numerus_registrorum, magnitudo(i32));
    ordo_finitorum = (s32*)_allocare(piscina, (memoriae_index)n,
        magnitudo(s32));
    ansae    = (FluxusAnsa*)_allocare(piscina, (memoriae_index)n,
        magnitudo(FluxusAnsa));
    ordo_inversus      = (s32*)_allocare(piscina, (memoriae_index)n,
        magnitudo(s32));
    larva   = (i8*)_allocare(piscina, (memoriae_index)n, I);
    emissi  = (i8*)_allocare(piscina, (memoriae_index)n, I);
    si (   f->successores == NIHIL || f->numerus_successorum == NIHIL
        || f->attingibilis == NIHIL || f->ordo == NIHIL
        || f->profunditas == NIHIL || f->initium == NIHIL
        || f->finis == NIHIL || ordo_finitorum == NIHIL
        || ansae == NIHIL
        || ordo_inversus == NIHIL || larva == NIHIL || emissi == NIHIL)
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < f->numerus_registrorum; k++)
    {
        f->initium[k]  = FLUXUS_NULLUM;
        f->finis[k]    = FLUXUS_NULLUM;
    }

    _successores(f);
    si (   !_praedecessores(f, piscina)
        || !_percurrere(f, piscina, ordo_finitorum, &numerus_finitorum,
               ansae, &numerus_ansarum))
    {
        redde NIHIL;
    }
    per (a = ZEPHYRUM; a < numerus_ansarum; a++)
    {
        per (k = ZEPHYRUM; k < n; k++)
        {
            si (ansae[a].corpus[k] != ZEPHYRUM && f->attingibilis[k])
            {
                f->profunditas[k]++;
            }
        }
    }
    per (k = ZEPHYRUM; k < numerus_finitorum; k++)
    {
        ordo_inversus[k] = ordo_finitorum[numerus_finitorum - I
            - k];
        larva[ordo_inversus[k]] = I;
    }
    si (   !_regionem_emittere(f, piscina, ansae, numerus_ansarum, -I,
            larva, emissi, ordo_inversus, numerus_finitorum)
        || !_vitam_computare(f, piscina, ordo_finitorum,
               numerus_finitorum))
    {
        redde NIHIL;
    }
    redde f;
}


    /* ==================================================
     * Interrogationes
     * ================================================== */

s32
medulla_fluxus_praedecessores (
    constans MedullaFluxus*  f,
                       s32   bloccus,
              constans s32** indices_out)
{
    si (   f       == NIHIL || bloccus < ZEPHYRUM
        || bloccus >= f->numerus_bloccorum)
    {
        redde ZEPHYRUM;
    }
    si (indices_out != NIHIL)
    {
        *indices_out =
            &f->praedecessores[f->praedecessores_initium[bloccus]];
    }
    redde f->praedecessores_initium[bloccus + I]
        - f->praedecessores_initium[bloccus];
}

b32
medulla_fluxus_attingibilis (
    constans MedullaFluxus* f,
                       s32  bloccus)
{
    si (   f       == NIHIL || bloccus < ZEPHYRUM
        || bloccus >= f->numerus_bloccorum)
    {
        redde FALSUM;
    }
    redde f->attingibilis[bloccus];
}

constans s32*
medulla_fluxus_ordo (
    constans MedullaFluxus* f,
                       s32* numerus_out)
{
    si (f == NIHIL)
    {
        redde NIHIL;
    }
    si (numerus_out != NIHIL)
    {
        *numerus_out = f->numerus_ordinis;
    }
    redde f->ordo;
}

s32
medulla_fluxus_profunditas_ansae (
    constans MedullaFluxus* f,
                       s32  bloccus)
{
    si (   f       == NIHIL || bloccus < ZEPHYRUM
        || bloccus >= f->numerus_bloccorum)
    {
        redde ZEPHYRUM;
    }
    redde f->profunditas[bloccus];
}

i32
medulla_fluxus_index_planus (
    constans MedullaFluxus* f,
                       i32  positio)
{
    si (f == NIHIL || positio / II >= f->numerus_instructionum)
    {
        redde FLUXUS_NULLUM;
    }
    redde f->plani[positio / II];
}

b32
medulla_fluxus_intervallum (
    constans MedullaFluxus* f,
                       s32  index_registri,
                       i32* initium_out,
                       i32* finis_out)
{
    si (   f == NIHIL || index_registri < ZEPHYRUM
        || index_registri >= f->numerus_registrorum
        || f->initium[index_registri] == FLUXUS_NULLUM)
    {
        redde FALSUM;
    }
    si (initium_out != NIHIL)
    {
        *initium_out = f->initium[index_registri];
    }
    si (finis_out != NIHIL)
    {
        *finis_out = f->finis[index_registri];
    }
    redde VERUM;
}

b32
medulla_fluxus_transit_vocationem (
    constans MedullaFluxus* f,
                       s32  index_registri)
{
    i32 i;
    i32 initium;
    i32 finis;

    si (!medulla_fluxus_intervallum(f, index_registri, &initium,
            &finis))
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < f->numerus_vocationum; i++)
    {
        /* initium == positio usus (par): registrum in introitu
         * vivit (parametrum aut lectum ante definitionem) et a
         * vocatione prima legitur - ante eam vivit. Definitiones in
         * positionibus imparibus stant, ergo fructus vocationis ipsius
         * (initium = usus + I) non transit. */
        si (   initium <= f->vocationes[i]
            && finis > f->vocationes[i] + I)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* ================= ex officina/fontes/officina_effugium.c ================= */

nomen vacuum (*Trampolinum)(
                       vacuum* introitus,
    constans EffugiumArgumenta* argumenta,
               EffugiumFructus* fructus);

hic_manens MemoriaExsecutabilis* _area         = NIHIL;
hic_manens          Trampolinum  _trampolinum  = NIHIL;
hic_manens                  s32  _installationes = ZEPHYRUM;

/* vocatio pendens: ambitus ad quem salire redit */
hic_manens      sigjmp_buf  _ambitus;
hic_manens             b32  _activum = FALSUM;
hic_manens EffugiumFructus  _redditum;   /* a trampolino scriptum */
hic_manens EffugiumFructus  _pendens;    /* a salire aut tractatore */

/* signa hardware quae codex nativus excitare potest */
#define SIGNA_NUMERUS III
hic_manens constans integer  SIGNA[SIGNA_NUMERUS] = {
    SIGSEGV, SIGBUS, SIGILL
};
hic_manens structura sigaction  _priores[SIGNA_NUMERUS];
hic_manens           character  _stiva_alterna[SIGSTKSZ];
/* fines areae: tractator eos sine vocatione legit */
hic_manens      memoriae_index  _area_basis = ZEPHYRUM;
hic_manens      memoriae_index  _area_finis = ZEPHYRUM;

/* registra trampolini */
#define R_FRUCTUS     XIX   /* x19: EffugiumFructus* (servatum) */
#define R_ARGUMENTA   XX    /* x20: EffugiumArgumenta* (servatum) */
#define R_INTROITUS   XVI   /* x16: functio vocanda */
#define R_NUMERUS     IX    /* x9:  verba stivae reliqua */
#define R_FONS        X     /* x10: cursor verborum fontis */
#define R_DESTINATIO  XI    /* x11: cursor in stiva nova */
#define R_OCTETI      XII   /* x12: octeti stivae (ordinati) */
#define R_VERBUM      XIV   /* x14: verbum in transitu */
#define R_SP          XXXI
#define R_FP          XXIX
#define R_LR          XXX
#define TABULATUM     XXXII /* octeti tabulati trampolini */

interior b32
_e (
    CodificatorA64* c,
               s32  forma,
               s32  latitudo,
               s32  rd,
               s32  rn,
               s32  rm,
               s64  immediatum,
               s32  translatio)
{
    CodificatorA64Instructio i;

    memset(&i, ZEPHYRUM, magnitudo(i));
    i.forma       = forma;
    i.latitudo    = latitudo;
    i.rd          = rd;
    i.rn          = rn;
    i.rm          = rm;
    i.immediatum  = immediatum;
    i.translatio  = translatio;
    redde codificator_a64_emittere(c, &i);
}

/* saltus condicionalis in registro (cbz/cbnz) ad notam */
interior b32
_saltum_registri_emittere (
    CodificatorA64* c,
               s32  forma,
               s32  latitudo,
               s32  locellus,
               s32  nota)
{
    CodificatorA64Instructio i;

    memset(&i, ZEPHYRUM, magnitudo(i));
    i.forma     = forma;
    i.latitudo  = latitudo;
    i.rd        = locellus;
    redde codificator_a64_saltum_emittere(c, &i, nota);
}

interior b32
_trampolinum_emittere (
    CodificatorA64* c)
{
    s64 off_x        = (s64)offsetof(EffugiumArgumenta, x);
    s64 off_d        = (s64)offsetof(EffugiumArgumenta, d);
    s64 off_stiva    = (s64)offsetof(EffugiumArgumenta, stiva);
    s64 off_numerus  = (s64)offsetof(EffugiumArgumenta, numerus_stivae);
    s64 off_x8       = (s64)offsetof(EffugiumArgumenta, x8);
    s64 off_fx       = (s64)offsetof(EffugiumFructus, x);
    s64 off_fd       = (s64)offsetof(EffugiumFructus, d);
    s32 nota_ansa;
    s32 nota_sine_stiva;
    s32 k;
    b32 bene;

    nota_ansa        = codificator_a64_notam_creare(c);
    nota_sine_stiva  = codificator_a64_notam_creare(c);

    /* prologus: stp x29,x30,[sp,#-32]!; mov x29,sp;
     * stp x19,x20,[sp,#16] */
    bene =
           _e(c, CODIFICATOR_A64_STP, VIII, R_FP, R_SP, R_LR,
               -(s64)TABULATUM, CODIFICATOR_A64_ANTE)
        && _e(c, CODIFICATOR_A64_ADD_IMM, LXIV, R_FP, R_SP, 0, 0, 0)
        && _e(c, CODIFICATOR_A64_STP, VIII, R_FRUCTUS, R_SP,
               R_ARGUMENTA, XVI, CODIFICATOR_A64_OFFSET)
        /* mov x19,x2; mov x20,x1; mov x16,x0 */
        && _e(c, CODIFICATOR_A64_ORR_REG, LXIV, R_FRUCTUS, R_SP, II, 0,
               0)
        && _e(c, CODIFICATOR_A64_ORR_REG, LXIV, R_ARGUMENTA, R_SP, I,
               0, 0)
        && _e(c, CODIFICATOR_A64_ORR_REG, LXIV, R_INTROITUS, R_SP, 0,
               0, 0)
        /* verba stivae: w9 = numerus; nullus -> transili */
        && _e(c, CODIFICATOR_A64_LDR_IMM, IV, R_NUMERUS, R_ARGUMENTA,
               0, off_numerus, 0)
        && _saltum_registri_emittere(c, CODIFICATOR_A64_CBZ, XXXII,
        R_NUMERUS,
               nota_sine_stiva)
        && _e(c, CODIFICATOR_A64_LDR_IMM, VIII, R_FONS, R_ARGUMENTA, 0,
               off_stiva, 0)
        /* x12 = (numerus * 8 + 15) & ~15 */
        && _e(c, CODIFICATOR_A64_UBFM, LXIV, R_OCTETI, R_NUMERUS, 0,
               LXI, LX)
        && _e(c, CODIFICATOR_A64_ADD_IMM, LXIV, R_OCTETI, R_OCTETI, 0,
               XV, 0)
        && _e(c, CODIFICATOR_A64_AND_IMM, LXIV, R_OCTETI, R_OCTETI, 0,
               (s64)~(i64)XV, 0)
        /* sp -= x12 (per x11: SUB_REG registrum XXXI ut XZR legit) */
        && _e(c, CODIFICATOR_A64_ADD_IMM, LXIV, R_DESTINATIO, R_SP, 0,
               0, 0)
        && _e(c, CODIFICATOR_A64_SUB_REG, LXIV, R_DESTINATIO,
               R_DESTINATIO, R_OCTETI, 0, 0)
        && _e(c, CODIFICATOR_A64_ADD_IMM, LXIV, R_SP, R_DESTINATIO, 0,
               0, 0);
    si (!bene)
    {
        redde FALSUM;
    }
    /* ansa: verbum unum per circuitum, ordine ascendente */
    codificator_a64_notam_ponere(c, nota_ansa);
    bene =
           _e(c, CODIFICATOR_A64_LDR_IMM, VIII, R_VERBUM, R_FONS, 0, 0,
               0)
        && _e(c, CODIFICATOR_A64_STR_IMM, VIII, R_VERBUM, R_DESTINATIO,
               0, 0, 0)
        && _e(c, CODIFICATOR_A64_ADD_IMM, LXIV, R_FONS, R_FONS, 0,
               VIII, 0)
        && _e(c, CODIFICATOR_A64_ADD_IMM, LXIV, R_DESTINATIO,
               R_DESTINATIO, 0, VIII, 0)
        && _e(c, CODIFICATOR_A64_SUB_IMM, LXIV, R_NUMERUS, R_NUMERUS,
               0, I, 0)
        && _saltum_registri_emittere(c, CODIFICATOR_A64_CBNZ, LXIV,
        R_NUMERUS,
               nota_ansa);
    si (!bene)
    {
        redde FALSUM;
    }
    codificator_a64_notam_ponere(c, nota_sine_stiva);
    /* d0-d7, x8, x0-x7 ex argumentis (x20 basis manet) */
    per (k = ZEPHYRUM; k < VIII && bene; k++)
    {
        bene = _e(c, CODIFICATOR_A64_LDR_FP_IMM, VIII, k, R_ARGUMENTA,
            0, off_d + (s64)k * VIII, 0);
    }
    bene = bene
        && _e(c, CODIFICATOR_A64_LDR_IMM, VIII, VIII, R_ARGUMENTA, 0,
               off_x8, 0);
    per (k = ZEPHYRUM; k < VIII && bene; k++)
    {
        bene = _e(c, CODIFICATOR_A64_LDR_IMM, VIII, k, R_ARGUMENTA, 0,
            off_x + (s64)k * VIII, 0);
    }
    /* vocatio; deinde x0:x1 et d0-d3 in fructum */
    bene = bene
        && _e(c, CODIFICATOR_A64_BLR, LXIV, 0, R_INTROITUS, 0, 0, 0)
        && _e(c, CODIFICATOR_A64_STR_IMM, VIII, 0, R_FRUCTUS, 0,
               off_fx, 0)
        && _e(c, CODIFICATOR_A64_STR_IMM, VIII, I, R_FRUCTUS, 0,
               off_fx + VIII, 0);
    per (k = ZEPHYRUM; k < IV && bene; k++)
    {
        bene = _e(c, CODIFICATOR_A64_STR_FP_IMM, VIII, k, R_FRUCTUS, 0,
            off_fd + (s64)k * VIII, 0);
    }
    /* epilogus: mov sp,x29 (verba stivae relinquuntur);
     * ldp x19,x20,[sp,#16]; ldp x29,x30,[sp],#32; ret */
    redde bene
        && _e(c, CODIFICATOR_A64_ADD_IMM, LXIV, R_SP, R_FP, 0, 0, 0)
        && _e(c, CODIFICATOR_A64_LDP, VIII, R_FRUCTUS, R_SP,
               R_ARGUMENTA, XVI, CODIFICATOR_A64_OFFSET)
        && _e(c, CODIFICATOR_A64_LDP, VIII, R_FP, R_SP, R_LR,
               (s64)TABULATUM, CODIFICATOR_A64_POST)
        && _e(c, CODIFICATOR_A64_RET, LXIV, 0, R_LR, 0, 0, 0);
}

interior vacuum
_effugii_causam_ponere (
               OfficinaPiscina* piscina,
                OfficinaChorda* causa_out,
    constans character* nuntius)
{
    si (causa_out != NIHIL && piscina != NIHIL)
    {
        *causa_out = officina_chorda_ex_literis(nuntius, piscina);
    }
}

/* fenestra circa sp in qua vitium stivam exhaustam significat:
 * margo infra (stp praeindicatum, zona rubra), supra tabulatum
 * maximum dorsi (I MiB) + margo */
#define EFFUGIUM_STIVAE_MARGO     0x10000UL
#define EFFUGIUM_STIVAE_FENESTRA  0x110000UL

/* tractator signorum: VITIUM si pc in area et vocatio pendet, aliter
 * catena ad actionem priorem */
interior vacuum
_tractator (
      integer  signum,
    siginfo_t* notitia,
       vacuum* contextus_crudus)
{
             ucontext_t* contextus  = (ucontext_t*)contextus_crudus;
         memoriae_index  pc         = ZEPHYRUM;
         memoriae_index  fp         = ZEPHYRUM;
         memoriae_index  lr         = ZEPHYRUM;
         memoriae_index  sp         = ZEPHYRUM;
    structura sigaction* prior      = NIHIL;
                    s32 k;

    si (contextus != NIHIL && contextus->uc_mcontext != NIHIL)
    {
        /* arm64 (non arm64e): campi crudi sine signatura */
        pc = (memoriae_index)contextus->uc_mcontext->__ss.__pc;
        fp = (memoriae_index)contextus->uc_mcontext->__ss.__fp;
        lr = (memoriae_index)contextus->uc_mcontext->__ss.__lr;
        sp = (memoriae_index)contextus->uc_mcontext->__ss.__sp;
    }
    si (_activum && pc >= _area_basis && pc < _area_finis)
    {
        memset(&_pendens, ZEPHYRUM, magnitudo(_pendens));
        _pendens.genus              = EFFUGIUM_VITIUM;
        _pendens.signum_systematis  = (s32)signum;
        _pendens.pc                 = pc;
        _pendens.fp                 = fp;
        _pendens.lr                 = lr;
        si (notitia != NIHIL)
        {
            memoriae_index inscriptio =
                (memoriae_index)notitia->si_addr;

            /* stiva circa sp semper mappata est NISI exhausta:
             * vitium intra [sp - margo, sp + tabulatum maximum +
             * margo) = stiva hospitis exhausta (prologus: stp
             * [sp,#-16]!, aut sub sp et scripturae supra sp novum) */
            _pendens.inscriptio_vitii  = inscriptio;
            _pendens.stiva_exhausta    =
                   inscriptio + EFFUGIUM_STIVAE_MARGO >= sp
                && inscriptio < sp + EFFUGIUM_STIVAE_FENESTRA;
        }
        siglongjmp(_ambitus, I);
    }
    /* catena: signum non nostrum */
    per (k = ZEPHYRUM; k < SIGNA_NUMERUS; k++)
    {
        si (SIGNA[k] == signum)
        {
            prior = &_priores[k];
        }
    }
    si (prior == NIHIL)
    {
        redde;
    }
    si ((prior->sa_flags & SA_SIGINFO) != ZEPHYRUM)
    {
        si (prior->sa_sigaction != NIHIL)
        {
            prior->sa_sigaction(signum, notitia, contextus_crudus);
        }
        redde;
    }
    si (prior->sa_handler == SIG_DFL || prior->sa_handler == SIG_IGN)
    {
        /* actio prior restituitur; post reditum instructio iterum
         * currit et sub ea cadit (vitium hardware neglegi nequit) */
        (vacuum)sigaction(signum, prior, NIHIL);
        redde;
    }
    prior->sa_handler(signum);
}

/* stiva alterna + tractator pro SIGNA; actiones priores servantur */
interior b32
_signa_installare (vacuum)
{
              stack_t stiva;
    structura sigaction  actio;
                  s32 k;

    memset(&stiva, ZEPHYRUM, magnitudo(stiva));
    stiva.ss_sp    = _stiva_alterna;
    stiva.ss_size  = magnitudo(_stiva_alterna);
    si (sigaltstack(&stiva, NIHIL) != ZEPHYRUM)
    {
        redde FALSUM;
    }
    memset(&actio, ZEPHYRUM, magnitudo(actio));
    actio.sa_sigaction = _tractator;
    (vacuum)sigemptyset(&actio.sa_mask);
    actio.sa_flags = SA_SIGINFO | SA_ONSTACK;
    per (k = ZEPHYRUM; k < SIGNA_NUMERUS; k++)
    {
        si (sigaction(SIGNA[k], &actio, &_priores[k]) != ZEPHYRUM)
        {
            /* quae iam posita sunt restituuntur */
            dum (k > ZEPHYRUM)
            {
                k--;
                (vacuum)sigaction(SIGNA[k], &_priores[k], NIHIL);
            }
            redde FALSUM;
        }
    }
    _installationes++;
    redde VERUM;
}

b32
officina_effugium_parare (
    OfficinaPiscina* piscina,
     OfficinaChorda* causa_out)
{
                 OfficinaPiscina* propria;
    MemoriaExsecutabilis* area;
          CodificatorA64* c;
                  vacuum* basis;
          memoriae_index  mensura;

    si (_area != NIHIL)
    {
        redde VERUM;
    }
    /* piscina propria permanens: status processus globalis piscinam
     * vocantis (sectionis credo) supervivit */
    propria = officina_piscina_generare_dynamicum("officina_effugium", 65536);
    si (propria == NIHIL)
    {
        _effugii_causam_ponere(piscina, causa_out,
            "effugium: piscina propria fracta");
        redde FALSUM;
    }
    area = memoria_exsecutabilis_reservare(propria,
        (memoriae_index)OFFICINA_NATIVUM_LOCUS,
        (memoriae_index)OFFICINA_NATIVUM_MENSURA, causa_out);
    si (area == NIHIL)
    {
        si (causa_out != NIHIL && piscina != NIHIL)
        {
            /* causa in piscina propria nata: in piscinam vocantis
             * transcribitur ante destructionem */
            *causa_out = officina_chorda_transcribere(*causa_out, piscina);
        }
        officina_piscina_destruere(propria);
        redde FALSUM;
    }
    c = codificator_a64_creare(propria);
    si (   c == NIHIL || !_trampolinum_emittere(c)
        || !codificator_a64_finire(c, causa_out))
    {
        _effugii_causam_ponere(piscina, causa_out,
            "effugium: trampolinum codificari nequit");
        memoria_exsecutabilis_liberare(area);
        officina_piscina_destruere(propria);
        redde FALSUM;
    }
    mensura = (memoriae_index)codificator_a64_numerus(c) * IV;
    si (mensura > (memoriae_index)OFFICINA_EFFUGIUM_TRAMPOLINUM)
    {
        _effugii_causam_ponere(piscina, causa_out,
            "effugium: trampolinum spatium suum excedit");
        memoria_exsecutabilis_liberare(area);
        officina_piscina_destruere(propria);
        redde FALSUM;
    }
    basis = memoria_exsecutabilis_basis(area);
    memoria_exsecutabilis_aperire(area);
    memcpy(basis, codificator_a64_verba(c), mensura);
    si (!memoria_exsecutabilis_sigillare(area, ZEPHYRUM, mensura))
    {
        _effugii_causam_ponere(piscina, causa_out,
            "effugium: trampolinum sigillari nequit");
        memoria_exsecutabilis_liberare(area);
        officina_piscina_destruere(propria);
        redde FALSUM;
    }
    _area_basis = (memoriae_index)basis;
    _area_finis = _area_basis + memoria_exsecutabilis_mensura(area);
    si (!_signa_installare())
    {
        _effugii_causam_ponere(piscina, causa_out,
            "effugium: tractator signorum installari nequit");
        _area_basis = ZEPHYRUM;
        _area_finis = ZEPHYRUM;
        memoria_exsecutabilis_liberare(area);
        officina_piscina_destruere(propria);
        redde FALSUM;
    }
    /* C89 -pedantic conversionem obiecti in functionem vetat */
    memcpy(&_trampolinum, &basis, magnitudo(_trampolinum));
    _area = area;
    redde VERUM;
}

MemoriaExsecutabilis*
officina_effugium_area (vacuum)
{
    redde _area;
}

s32
officina_effugium_installationes (vacuum)
{
    redde _installationes;
}

EffugiumFructus
officina_effugium_vocare (
                        vacuum* introitus,
    constans EffugiumArgumenta* argumenta)
{
    EffugiumFructus fructus;
         sigjmp_buf ambitus_prior;
                b32 activum_prius;

    memset(&fructus, ZEPHYRUM, magnitudo(fructus));
    si (   _trampolinum == NIHIL || introitus == NIHIL
        || argumenta    == NIHIL)
    {
        /* sine area aut sine introitu: vitium sine signo */
        fructus.genus = EFFUGIUM_VITIUM;
        redde fructus;
    }
    /* locales post sigsetjmp non mutantur (aliter post saltum
     * indeterminati): fructus vocationis in staticis iacet */
    memcpy(&ambitus_prior, &_ambitus, magnitudo(ambitus_prior));
    activum_prius = _activum;
    si (sigsetjmp(_ambitus, I) == ZEPHYRUM)
    {
        _activum = VERUM;
        memset(&_redditum, ZEPHYRUM, magnitudo(_redditum));
        _trampolinum(introitus, argumenta, &_redditum);
        _redditum.genus = EFFUGIUM_REDDITUM;
    }
    alioquin
    {
        _redditum = _pendens;
    }
    memcpy(&_ambitus, &ambitus_prior, magnitudo(_ambitus));
    _activum = activum_prius;
    redde _redditum;
}

vacuum
officina_effugium_salire (
               s64 codex,
    memoriae_index pc,
    memoriae_index fp)
{
    si (!_activum)
    {
        /* nulla vocatio pendens: nullus locus ad quem redeat */
        abort();
    }
    memset(&_pendens, ZEPHYRUM, magnitudo(_pendens));
    _pendens.genus  = EFFUGIUM_SALTUS;
    _pendens.codex  = codex;
    _pendens.pc     = pc;
    _pendens.fp     = fp;
    siglongjmp(_ambitus, I);
}

/* ================= ex officina/fontes/officina_dorsum.c ================= */

#define TEMPORARIA_NUMERUS  VII     /* x9 .. x15 */
#define TEMPORARIA_PRIMUM   IX
#define SERVATA_NUMERUS     X       /* x19 .. x28 */
#define SERVATA_PRIMUM      XIX
#define PHYSICA_NUMERUS     (TEMPORARIA_NUMERUS + SERVATA_NUMERUS)
/* registra fluitantia (T9): d16-d29 temporaria, d8-d15 servata
 * (AAPCS64: dimidium inferius servatur - f32/f64 sufficit), d30/d31
 * operis; d0-d7 argumenta */
#define FLUITANTIA_TEMPORARIA   XIV
#define FLUITANTIA_TEMP_PRIMUM  XVI
#define FLUITANTIA_SERVATA      VIII
#define FLUITANTIA_SERVATA_PRIMUM  VIII
#define FLUITANTIA_PHYSICA  (FLUITANTIA_TEMPORARIA + FLUITANTIA_SERVATA)
#define PHYSICA_MAXIMA          FLUITANTIA_PHYSICA
#define F_OPERIS_A              XXX
#define F_OPERIS_B              XXXI
#define CLASSIS_IGNOTA          ZEPHYRUM
#define CLASSIS_INTEGRA         I
#define CLASSIS_FLUITANS        II
#define R_OPERIS_A          XVI
#define R_OPERIS_B          XVII
#define R_FP                XXIX
#define R_LR                XXX
#define R_SP                XXXI    /* in ADD/SUB_IMM et basi memoriae */
#define R_NULLUM                XXXI    /* alibi */
#define SEDES_NULLA         (-I)    /* registrum numquam vivit */
#define TABULATUM_MAXIMUM   0x100000 /* sub sp duobus imm12 */

nomen structura {
            vacuum* introitus;       /* NIHIL = non compilata */
    memoriae_index  initium;         /* offset in area */
    memoriae_index  finis;
               i32* mappa_offset;    /* octeti ab initio, crescentes */
               i32* mappa_index;     /* index planus medullae */
               i32  mappa_numerus;
               b32  in_opere;        /* compilatio pendet (recursio
                                      * mutua agnoscitur) */
} DorsumFunctio;

structura OfficinaDorsum {
                 OfficinaPiscina* piscina;
        constans Conexio* conexio;
    MemoriaExsecutabilis* area;
          memoriae_index  cursor;    /* offset liber in area */
                     i32  numerus;
           DorsumFunctio* functiones;
    /* symbolum globale -> index functionis conexionis (-I: non
     * functio interpretata); in creare lectum, ante omnem versionem */
                     s32* functio_symboli;
                     i32  numerus_symbolorum;
};

/* intervallum vitae registri medullae */
nomen structura {
    s32 index;        /* registrum medullae */
    i32 initium;
    i32 finis;
    b32 transit;      /* vocationem transit: servatum postulat */
    s32 pondus;       /* profunditas ansae maxima usuum */
    s32 physicum;     /* index in tabula physicorum; -I = effusum */
    s32 classis;      /* CLASSIS_INTEGRA aut CLASSIS_FLUITANS */
} Intervallum;

/* status compilationis functionis unius */
nomen structura {
             OfficinaDorsum* d;
                    OfficinaPiscina* piscina;
    constans MedullaFunctio* functio;
              MedullaFluxus* fluxus;
             CodificatorA64* c;
                     OfficinaChorda* causa_out;
                        b32  fractum;
    /* sedes registri medullae: >= 0 registrum A64; <= -II loculus
     * (-(loculus + II)); SEDES_NULLA numquam vivit */
                        s32* sedes;
                        s32  numerus_registrorum;
                        s32  numerus_loculorum;
                        b32  servata_usa[SERVATA_NUMERUS];
                        s32  numerus_servatorum;
    /* classis registri medullae (T9): registrum UNAM habet - sedes
     * eius in tabula x aut in tabula d legitur */
                        s32* classis;
                        b32  servata_f_usa[FLUITANTIA_SERVATA];
                        s32  numerus_servatorum_f;
                        s64  tabulatum;      /* octeti sub x29 */
    /* arcae (T8): locellus staticus per instructionem arca, supra
     * loculos et servata; offset ab sp per indicem planum (-I: non
     * arca) */
                        s32* arcae_offset;
    /* area pontis (T8): verba argumentorum aedificati cum statu,
     * inter servata et arcas (offset parvus: str [sp,#imm]) */
                        s64 pons_basis;
    /* argumenta exeuntia in stiva (T8 gradus III): ima tabulati
     * ([sp + 0)), ut AAPCS64 poscit; loculi supra */
                        s64 exitus_magnitudo;
                        s32 pons_verba;
                        s64 arcae_basis;
                        s64 arcae_magnitudo;
    /* aggregata (T8 gradus IV): locellus XVI octetorum per
     * parametrum aggregatum parvum in registris acceptum et per
     * %reditus parvum (offset in arcis; -I: nullus); reditus parvus
     * in 'redde' inde in x0:x1 oneratur */
                        s32* parametri_arca;
                        s64  reditus_arca;
                        s32  reditus_octeti;
    /* %reditus HFA (T9): membra ex locello in d0 - d3 onerantur */
                        s32  reditus_membra;
                        s32  reditus_typus_membri;
                        i32  numerus_instructionum;
                        s32* notae;          /* nota per bloccum */
                        i32* basis_plana;    /* index planus primi
                                              * instructionis blocci */
                        i32* mappa_offset;
                        i32* mappa_index;
                        i32  mappa_numerus;
    /* emissio: index instructionis in ordine dorsi (positiones
     * fluxus: 2n usus, 2n + 1 definitio), bloccus sequens in ordine
     * (-I ultimus), conditio comparationis in ramum plicatae (-I
     * nulla) */
                        i32 index_dorsi;
                        s32 bloccus_sequens;
                        s32 conditio_plicata;
                        s32 functio_index;
                        s32 modulus_index;
} Compilatio;


/* ==================================================
 * Adiumenta
 * ================================================== */

interior vacuum
_compilationem_recusare (
            Compilatio* k,
    constans character* nuntius)
{
    si (!k->fractum && k->causa_out != NIHIL)
    {
        *k->causa_out = officina_chorda_ex_literis(nuntius, k->piscina);
    }
    k->fractum = VERUM;
}

interior s32
_latitudo (
    s32 typus)
{
    redde (   typus == MEDULLA_TYPUS_I64 || typus == MEDULLA_TYPUS_S64
           || typus == MEDULLA_TYPUS_F64)
        ? LXIV : XXXII;
}

interior b32
_typus_fluitans (
    s32 typus)
{
    redde typus == MEDULLA_TYPUS_F32 || typus == MEDULLA_TYPUS_F64;
}

interior b32
_typus_integer_latus (
    s32 typus)
{
    redde typus == MEDULLA_TYPUS_I32 || typus == MEDULLA_TYPUS_S32
        || typus == MEDULLA_TYPUS_I64 || typus == MEDULLA_TYPUS_S64;
}

interior b32
_typus_integer (
    s32 typus)
{
    redde typus >= MEDULLA_TYPUS_I8 && typus <= MEDULLA_TYPUS_S64;
}

/* typus signatus XXXII bitorum aut minor: registrum eo scriptum
 * partem superiorem canonicam (signum extensum) NON fert */
interior b32
_typus_signatus_angustus (
    s32 typus)
{
    redde typus == MEDULLA_TYPUS_S8 || typus == MEDULLA_TYPUS_S16
        || typus == MEDULLA_TYPUS_S32;
}

/* valor canonicus machinulae (verbum LXIV) immediati sub typo */
interior s64
_canonicum_typi (
    s64 valor,
    s32 typus)
{
    i64 v = (i64)valor;

    commutatio (typus)
    {
    casus MEDULLA_TYPUS_I8:
        redde (s64)(v & (i64)0xFF);
    casus MEDULLA_TYPUS_I16:
        redde (s64)(v & (i64)0xFFFF);
    casus MEDULLA_TYPUS_I32:
        redde (s64)(v & (i64)0xFFFFFFFF);
    casus MEDULLA_TYPUS_S8:
        v &= (i64)0xFF;
        redde (s64)((v & (i64)0x80) ? (v | ~(i64)0xFF) : v);
    casus MEDULLA_TYPUS_S16:
        v &= (i64)0xFFFF;
        redde (s64)((v & (i64)0x8000) ? (v | ~(i64)0xFFFF) : v);
    casus MEDULLA_TYPUS_S32:
        v &= (i64)0xFFFFFFFF;
        redde (s64)((v & (i64)0x80000000) ? (v | ~(i64)0xFFFFFFFF)
            : v);
    ordinarius:
        redde valor;
    }
}

interior s32
_physicum_ad_registrum (
    s32 physicum)
{
    redde (physicum < TEMPORARIA_NUMERUS)
        ? TEMPORARIA_PRIMUM + physicum
        : SERVATA_PRIMUM + (physicum - TEMPORARIA_NUMERUS);
}

/* instructionem A64 emittit; defectus codificationis = fractura */
interior vacuum
_a64 (
    Compilatio* k,
           s32  forma,
           s32  latitudo,
           s32  rd,
           s32  rn,
           s32  rm,
           s64  immediatum,
           s32  translatio)
{
    CodificatorA64Instructio i;

    si (k->fractum)
    {
        redde;
    }
    memset(&i, ZEPHYRUM, magnitudo(i));
    i.forma       = forma;
    i.latitudo    = latitudo;
    i.rd          = rd;
    i.rn          = rn;
    i.rm          = rm;
    i.immediatum  = immediatum;
    i.translatio  = translatio;
    si (!codificator_a64_emittere(k->c, &i))
    {
        _compilationem_recusare(k,
            "dorsum: instructio non codificabilis");
    }
}

/* mov rd, rn (latitudo data) */
interior vacuum
_registrum_movere (
    Compilatio* k,
           s32  latitudo,
           s32  rd,
           s32  rn)
{
    si (rd != rn)
    {
        _a64(k, CODIFICATOR_A64_ORR_REG, latitudo, rd, R_NULLUM, rn, 0,
            0);
    }
}

/* valorem immediatum in rd ponit (movz/movn + movk) */
interior vacuum
_constantem_ponere (
    Compilatio* k,
           s64  valor,
           s32  latitudo,
           s32  rd)
{
    i64 v       = (i64)valor;
    s32 partes  = (latitudo == LXIV) ? IV : II;
    b32 primum  = VERUM;
    s32 p;

    si (latitudo == XXXII)
    {
        v &= (i64)0xFFFFFFFF;
    }
    alioquin si ((~v) < (i64)0x10000)
    {
        /* negativa parva: movn */
        _a64(k, CODIFICATOR_A64_MOVN, LXIV, rd, 0, 0, (s64)(~v), 0);
        redde;
    }
    per (p = ZEPHYRUM; p < partes; p++)
    {
        i64 pars = (v >> (p * XVI)) & (i64)0xFFFF;

        si (pars == ZEPHYRUM)
        {
            perge;
        }
        _a64(k, primum ? CODIFICATOR_A64_MOVZ : CODIFICATOR_A64_MOVK,
            latitudo, rd, 0, 0, (s64)pars, p * XVI);
        primum = FALSUM;
    }
    si (primum)
    {
        _a64(k, CODIFICATOR_A64_MOVZ, latitudo, rd, 0, 0, 0, 0);
    }
}

interior s64
_offset_loculi (
    constans Compilatio* k,
                    s32  sedes)
{
    redde k->exitus_magnitudo + (s64)(-(sedes + II)) * VIII;
}

interior s32
_octeti_typi (
    s32 typus);

/* locus argumenti integri in stiva (Apple AAPCS64: magnitudine et
 * ordinatione NATURALI, non verbis VIII octetorum); cursor
 * promovetur */
interior s64
_stivae_locum_capere (
    s64* cursor,
    s32  typus)
{
    s64 mag = (s64)_octeti_typi(typus);
    s64 offset;

    *cursor  = (*cursor + mag - I) & ~(mag - I);
    offset   = *cursor;
    *cursor  += mag;
    redde offset;
}

/* sedes liminis in vocatione (Apple AAPCS64, classis integra) */
#define LIMEN_REGISTRUM  ZEPHYRUM    /* x[index_x] (verbum I aut II) */
#define LIMEN_STIVA      I           /* [stiva + offset] */
#define LIMEN_X_OCTO     II          /* %reditus maior: inscriptio x8 */
#define LIMEN_NULLUM     III         /* %reditus parvus: nihil transit,
                                      * valor in x0:x1 redit */
#define LIMEN_FLUITANS   IV          /* d[index_x] (f32: dimidium s);
                                      * HFA: membra in d continuis */

nomen structura {
    s32 genus;
    s32 index_x;    /* registrum x primum (LIMEN_FLUITANS: d) */
    s32 octeti;     /* aggregatum parvum per VALOREM (aut %reditus):
                     * magnitudo; scalare et inscriptio: zephyrus */
    s32 typus;      /* scalaris (inscriptio aggregati maioris: I64) */
    s32 membra;     /* HFA: numerus membrorum (I - IV); aliter 0 */
    s32 typus_membri;   /* HFA: F32 aut F64 */
    s64 offset;
} LimenSedes;

nomen structura {
    s32 registra;   /* x proximum liberum (0 - VIII) */
    s32 fluitantia; /* d proximum liberum (0 - VIII) */
    s64 stiva;      /* octetus proximus liber stivae argumentorum */
} LimenCursor;

/* limen proximum collocat et cursorem promovet:
 *  - %reditus <= XVI octetorum: nihil transit; maior: x8;
 *  - aggregatum <= XVI octetorum: verba I aut II in registris x
 *    CONTINUIS; si non capiunt, TOTUM in stivam (ordinatio VIII) et
 *    registra x reliqua VACANT;
 *  - aggregatum maius: inscriptio copiae, ut i64;
 *  - scalare: registrum x, aut stiva magnitudine NATURALI;
 *  - scalare fluitans: registrum d (classis SEPARATA - x non
 *    consumit), aut stiva magnitudine NATURALI (f32: octeti IV);
 *  - HFA (membra I - IV eiusdem typi fluitantis): membra in d
 *    CONTINUIS; si non capiunt, TOTUM in stivam ordinatione MEMBRI
 *    et magnitudine EXACTA (non verbis VIII - clang Apple), et d
 *    reliqua VACANT; %reditus HFA nihil transit et in d0 - d3 redit
 *    (etiam XXXII octetorum - non per x8). */
interior LimenSedes
_limen_collocare (
                     LimenCursor* cursor,
    constans MedullaTypusLiminis* limen)
{
    LimenSedes s;

    memset(&s, ZEPHYRUM, magnitudo(s));
    s.typus = limen->typus;
    si (   limen->hfa_typus >= ZEPHYRUM
        && limen->magnitudo_octetorum > ZEPHYRUM)
    {
        s32 mag_membri = _octeti_typi(limen->hfa_typus);

        s.typus         = MEDULLA_TYPUS_I64;
        s.octeti        = (s32)limen->magnitudo_octetorum;
        s.typus_membri  = limen->hfa_typus;
        s.membra        = s.octeti / mag_membri;
        si (limen->est_reditus)
        {
            s.genus = LIMEN_NULLUM;
            redde s;
        }
        si (cursor->fluitantia + s.membra <= VIII)
        {
            s.genus             = LIMEN_FLUITANS;
            s.index_x           = cursor->fluitantia;
            cursor->fluitantia  += s.membra;
            redde s;
        }
        cursor->fluitantia  = VIII;
        cursor->stiva       = (cursor->stiva + mag_membri - I)
            & ~(s64)(mag_membri - I);
        s.genus        = LIMEN_STIVA;
        s.offset       = cursor->stiva;
        cursor->stiva  += (s64)s.octeti;
        redde s;
    }
    si (limen->est_reditus)
    {
        s.typus   = MEDULLA_TYPUS_I64;
        s.octeti  = (s32)limen->magnitudo_octetorum;
        s.genus   = (limen->magnitudo_octetorum <= XVI)
            ? LIMEN_NULLUM : LIMEN_X_OCTO;
        redde s;
    }
    si (limen->typus == MEDULLA_TYPUS_AGGREGATUM)
    {
        s.typus = MEDULLA_TYPUS_I64;
        si (limen->magnitudo_octetorum <= XVI)
        {
            s32 verba = ((s32)limen->magnitudo_octetorum + VII) / VIII;

            s.octeti = (s32)limen->magnitudo_octetorum;
            si (cursor->registra + verba <= VIII)
            {
                s.genus           = LIMEN_REGISTRUM;
                s.index_x         = cursor->registra;
                cursor->registra  += verba;
                redde s;
            }
            cursor->registra  = VIII;
            cursor->stiva     = (cursor->stiva + VII) & ~(s64)VII;
            s.genus           = LIMEN_STIVA;
            s.offset          = cursor->stiva;
            cursor->stiva     += (s64)verba * VIII;
            redde s;
        }
    }
    si (_typus_fluitans(s.typus))
    {
        si (cursor->fluitantia < VIII)
        {
            s.genus    = LIMEN_FLUITANS;
            s.index_x  = cursor->fluitantia;
            cursor->fluitantia++;
            redde s;
        }
    }
    alioquin si (cursor->registra < VIII)
    {
        s.genus    = LIMEN_REGISTRUM;
        s.index_x  = cursor->registra;
        cursor->registra++;
        redde s;
    }
    s.genus   = LIMEN_STIVA;
    s.offset  = _stivae_locum_capere(&cursor->stiva, s.typus);
    redde s;
}

/* limen quod dorsum transferre scit; FALSUM = recusatio posita */
interior b32
_limen_sustentum (
                      Compilatio* k,
    constans MedullaTypusLiminis* limen)
{
    si (limen->typus != MEDULLA_TYPUS_AGGREGATUM && !limen->est_reditus)
    {
        redde VERUM;
    }
    si (limen->magnitudo_octetorum == ZEPHYRUM)
    {
        _compilationem_recusare(k,
            "dorsum: aggregatum sine magnitudine");
        redde FALSUM;
    }
    redde VERUM;
}

/* typus sub quo operandum liminis legitur (aggregatum et %reditus:
 * inscriptio) */
interior s32
_typus_liminis (
    constans MedullaTypusLiminis* limen)
{
    redde (limen->typus == MEDULLA_TYPUS_AGGREGATUM
        || limen->est_reditus)
        ? (s32)MEDULLA_TYPUS_I64 : limen->typus;
}

/* fontem in registrum A64 reddit: registrum allocatum ipsum, aut
 * registrum operis oneratum (loculus, immediatum) */
interior s32
_fons (
                   Compilatio* k,
    constans MedullaOperandum* operandum,
                          s32  latitudo,
                          s32  operis)
{
    si (operandum->genus == MEDULLA_OPERANDUM_REGISTRUM)
    {
        s32 sedes = (operandum->datum.index >= ZEPHYRUM
                && operandum->datum.index < k->numerus_registrorum)
            ? k->sedes[operandum->datum.index] : SEDES_NULLA;

        si (sedes >= ZEPHYRUM)
        {
            redde sedes;
        }
        si (sedes == SEDES_NULLA)
        {
            _compilationem_recusare(k,
                "dorsum: registrum sine sede lectum");
            redde operis;
        }
        _a64(k, CODIFICATOR_A64_LDR_IMM, VIII, operis, R_SP, 0,
            _offset_loculi(k, sedes), 0);
        redde operis;
    }
    si (operandum->genus == MEDULLA_OPERANDUM_IMMEDIATUM)
    {
        _constantem_ponere(k, operandum->datum.immediatum, latitudo,
            operis);
        redde operis;
    }
    _compilationem_recusare(k, "dorsum: operandum non sustentum");
    redde operis;
}

/* registrum A64 in quod destinatio scribitur (allocatum aut
 * R_OPERIS_A si effusum - _destinationem_condere deinde servat) */
interior s32
_destinatio (
    Compilatio* k,
           s32  index)
{
    s32 sedes = (index >= ZEPHYRUM && index < k->numerus_registrorum)
        ? k->sedes[index] : SEDES_NULLA;

    redde (sedes >= ZEPHYRUM) ? sedes : R_OPERIS_A;
}

interior vacuum
_destinationem_condere (
    Compilatio* k,
           s32  index,
           s32  registrum_a64)
{
    s32 sedes = (index >= ZEPHYRUM && index < k->numerus_registrorum)
        ? k->sedes[index] : SEDES_NULLA;

    si (sedes <= -II)
    {
        _a64(k, CODIFICATOR_A64_STR_IMM, VIII, registrum_a64, R_SP, 0,
            _offset_loculi(k, sedes), 0);
    }
    /* SEDES_NULLA: destinatio numquam lecta - valor abicitur */
}

/* constantem fluitantem in rd (registrum d/s) ponit: fmov immediatum
 * si codificatur, aliter figura bitorum per x17 et fmov generale.
 * R_OPERIS_B obruitur: nulla instructio fluitans fontem integrum
 * ibi tenet (inscriptio et fons fluitare in R_OPERIS_A sunt). */
interior vacuum
_constantem_fluitantem_ponere (
    Compilatio* k,
           f64  valor,
           s32  typus,
           s32  rd)
{
    unio { f64 f; i64 v; } lata;
    unio { f32 f; i32 v; } angusta;
                      i32 octo;
                      s32 lat = _latitudo(typus);

    angusta.f  = (f32)valor;
    lata.f     = (typus == MEDULLA_TYPUS_F32) ? (f64)angusta.f : valor;
    si (codificator_a64_fmov_immediatum(lata.f, &octo))
    {
        _a64(k, CODIFICATOR_A64_FMOV_IMM, lat, rd, 0, 0, (s64)octo, 0);
        redde;
    }
    _constantem_ponere(k, (typus == MEDULLA_TYPUS_F32)
        ? (s64)(i64)angusta.v : (s64)lata.v, lat, R_OPERIS_B);
    _a64(k, CODIFICATOR_A64_FMOV_GEN, lat, rd, R_OPERIS_B, 0, 0, 0);
}

/* fontem fluitantem in registrum d/s reddit: allocatum ipsum, aut
 * registrum operis oneratum (loculus, constans) */
interior s32
_fons_fluitans (
                   Compilatio* k,
    constans MedullaOperandum* operandum,
                          s32  typus,
                          s32  operis)
{
    si (operandum->genus == MEDULLA_OPERANDUM_REGISTRUM)
    {
        s32 sedes = (operandum->datum.index >= ZEPHYRUM
                && operandum->datum.index < k->numerus_registrorum)
            ? k->sedes[operandum->datum.index] : SEDES_NULLA;

        si (sedes >= ZEPHYRUM)
        {
            redde sedes;
        }
        si (sedes == SEDES_NULLA)
        {
            _compilationem_recusare(k,
                "dorsum: registrum sine sede lectum");
            redde operis;
        }
        _a64(k, CODIFICATOR_A64_LDR_FP_IMM, VIII, operis, R_SP, 0,
            _offset_loculi(k, sedes), 0);
        redde operis;
    }
    si (operandum->genus == MEDULLA_OPERANDUM_IMMEDIATUM_F)
    {
        _constantem_fluitantem_ponere(k, operandum->datum.immediatum_f,
            typus, operis);
        redde operis;
    }
    _compilationem_recusare(k,
        "dorsum: operandum fluitans non sustentum");
    redde operis;
}

interior s32
_destinatio_fluitans (
    Compilatio* k,
           s32  index)
{
    s32 sedes = (index >= ZEPHYRUM && index < k->numerus_registrorum)
        ? k->sedes[index] : SEDES_NULLA;

    redde (sedes >= ZEPHYRUM) ? sedes : F_OPERIS_A;
}

interior vacuum
_destinationem_fluitantem_condere (
    Compilatio* k,
           s32  index,
           s32  registrum_d)
{
    s32 sedes = (index >= ZEPHYRUM && index < k->numerus_registrorum)
        ? k->sedes[index] : SEDES_NULLA;

    si (sedes <= -II)
    {
        _a64(k, CODIFICATOR_A64_STR_FP_IMM, VIII, registrum_d, R_SP, 0,
            _offset_loculi(k, sedes), 0);
    }
}


/* ==================================================
 * I. Probatio: quid dorsum emittit
 * ================================================== */

interior b32
_op_sustenta (
    s32 op)
{
    commutatio (op)
    {
    casus MEDULLA_OP_MOVERE:
    casus MEDULLA_OP_ADDERE:
    casus MEDULLA_OP_SUBTRAHERE:
    casus MEDULLA_OP_MULTIPLICARE:
    casus MEDULLA_OP_DIVIDERE:
    casus MEDULLA_OP_RESIDUUM:
    casus MEDULLA_OP_SISTERE:
    casus MEDULLA_OP_NEGARE:
    casus MEDULLA_OP_ET:
    casus MEDULLA_OP_VEL:
    casus MEDULLA_OP_AUT:
    casus MEDULLA_OP_COMPLEMENTUM:
    casus MEDULLA_OP_SINISTRORSUM:
    casus MEDULLA_OP_DEXTRORSUM:
    casus MEDULLA_OP_AEQUALIS:
    casus MEDULLA_OP_INAEQUALIS:
    casus MEDULLA_OP_MINOR:
    casus MEDULLA_OP_MINOR_AEQUALIS:
    casus MEDULLA_OP_MAIOR:
    casus MEDULLA_OP_MAIOR_AEQUALIS:
    casus MEDULLA_OP_SALIRE:
    casus MEDULLA_OP_RAMUS:
    casus MEDULLA_OP_EXTENDERE:
    casus MEDULLA_OP_AMPUTARE:
    casus MEDULLA_OP_FLUITARE:
    casus MEDULLA_OP_INTEGRARE:
    casus MEDULLA_OP_DILATARE:
    casus MEDULLA_OP_ARTARE:
    casus MEDULLA_OP_VOCARE:
    casus MEDULLA_OP_LEGERE:
    casus MEDULLA_OP_SCRIBERE:
    casus MEDULLA_OP_ARCA:
    casus MEDULLA_OP_LOCUS:
    casus MEDULLA_OP_COPIA:
    casus MEDULLA_OP_REDDE:
        redde VERUM;
    ordinarius:
        redde FALSUM;
    }
}

interior vacuum
_operationem_recusare (
    Compilatio* k,
           s32  op)
{
             character  nuntius[XCVI];
    constans character* titulus = medulla_op_titulus(op);

    sprintf(nuntius, "operatio %.40s nondum nativa",
        (titulus != NIHIL) ? titulus : "ignota");
    _compilationem_recusare(k, nuntius);
}

/* aedificatum a ut valor vocati negativus; -I recusatio manet */
#define VOCATUS_AEDIFICATUM(a)  (-(a) - X)
#define AEDIFICATUM_VOCATI(v)   (-(v) - X)
#define PONS_ARGUMENTA_MAXIMA   XVI
#define VOCATUS_INDIRECTUS      (-II)
#define ARGUMENTA_NATIVA_MAXIMA XXXII

/* vocatus directus: index functionis conexionis (>= 0), aedificatum
 * (VOCATUS_AEDIFICATUM, <= -X), aut -I + recusatio nominata */
interior s32
_vocatum_resolvere (
                    Compilatio* k,
    constans MedullaInstructio* ins)
{
    constans ConexioSymbolum* symbolum;
                   character  nuntius[CXXVIII];
                         s32  globale;

    si (ins->a.genus == MEDULLA_OPERANDUM_REGISTRUM)
    {
        redde VOCATUS_INDIRECTUS;   /* per descriptorem in registro */
    }
    si (ins->a.genus != MEDULLA_OPERANDUM_SYMBOLUM)
    {
        _compilationem_recusare(k, "dorsum: vocatus insanus");
        redde -I;
    }
    globale = conexio_symbolum_globale(k->d->conexio, k->modulus_index,
        ins->a.datum.index);
    si (globale < ZEPHYRUM || (i32)globale >= k->d->numerus_symbolorum)
    {
        _compilationem_recusare(k, "dorsum: vocatus insanus");
        redde -I;
    }
    si (k->d->functio_symboli[globale] >= ZEPHYRUM)
    {
        redde k->d->functio_symboli[globale];
    }
    symbolum = conexio_symbolum_obtinere(k->d->conexio, globale);
    /* aedificatum machinulae (decipula in AEDIFICATUM versa): index
     * eius ut valor negativus codificatur */
    si (   symbolum->genus == CONEXIO_SYMBOLUM_DECIPULA
        && symbolum->sedes != NIHIL
        && ((constans ConexioDescriptor*)symbolum->sedes)->signum
            == CONEXIO_SIGNUM_AEDIFICATUM)
    {
        /* setjmp/longjmp tabulata interpretis mutant (M5b I.1) */
        si (machinula_aedificatum_interpretis((s32)((constans
                ConexioDescriptor*)symbolum->sedes)->index))
        {
            _compilationem_recusare(k,
                "dorsum: aedificatum interpretis solius");
            redde -I;
        }
        redde VOCATUS_AEDIFICATUM((s32)((constans ConexioDescriptor*)
            symbolum->sedes)->index);
    }
    sprintf(nuntius, "vocat $%.*s interpretatum",
        (symbolum->titulus.mensura < LXXX)
            ? (int)symbolum->titulus.mensura : LXXX,
        (constans character*)symbolum->titulus.datum);
    _compilationem_recusare(k, nuntius);
    redde -I;
}

/* limen argumenti j vocationis; NIHIL si typi desunt */
interior constans MedullaTypusLiminis*
_limen_argumenti (
                    Compilatio* k,
    constans MedullaInstructio* ins,
                           s32  j)
{
    constans MedullaFunctio* f = k->functio;

    si (   f->operanda_typi == NIHIL
        || (i32)(ins->extra_index + j) >= (i32)officina_xar_numerus(
               f->operanda_typi))
    {
        redde NIHIL;
    }
    redde officina_xar_obtinere(f->operanda_typi, (i32)(ins->extra_index + j));
}

/* aedificatum PURUM directe (inscriptio libc) vocari potest si
 * vocatio AAPCS64 scalaris est: non variadica, <= VIII argumenta
 * scalaria (integra in x, fluitantia in d), reditus scalaris aut
 * nullus. Aliter per pontem. */
interior b32
_aedificatum_directum (
                    Compilatio* k,
    constans MedullaInstructio* ins,
                           s32  aedificatum)
{
    s32 j;

    si (   !machinula_aedificatum_purum(aedificatum)
        || machinula_aedificatum_inscriptio(aedificatum) == NIHIL
        || ins->argumenta_fixa >= ZEPHYRUM || ins->extra_numerus > VIII
        || (   ins->typus != MEDULLA_TYPUS_NIHIL
            && !_typus_integer(ins->typus)
            && !_typus_fluitans(ins->typus)))
    {
        redde FALSUM;
    }
    per (j = ZEPHYRUM; j < ins->extra_numerus; j++)
    {
        constans MedullaTypusLiminis* limen = _limen_argumenti(k, ins,
            j);

        si (   limen == NIHIL
            || (   !_typus_integer(limen->typus)
                && !_typus_fluitans(limen->typus))
            || limen->est_reditus)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* typi instructionis unius; FALSUM = recusatio posita */
interior b32
_typi_instructionis_probare (
                    Compilatio* k,
    constans MedullaInstructio* ins)
{
    s32 j;

    commutatio (ins->op)
    {
    casus MEDULLA_OP_REDDE:
    casus MEDULLA_OP_SALIRE:
    casus MEDULLA_OP_RAMUS:
    casus MEDULLA_OP_SISTERE:
    casus MEDULLA_OP_COPIA:
        redde VERUM;
    casus MEDULLA_OP_ARCA:
        /* locellus staticus: magnitudo et ordinatio immediatae
         * (lex machinulae E14); ordinatio ultra XVI tabulatum
         * aliter ordinatum posceret */
        si (   ins->a.genus != MEDULLA_OPERANDUM_IMMEDIATUM
            || ins->b.genus != MEDULLA_OPERANDUM_IMMEDIATUM
            || ins->a.datum.immediatum < ZEPHYRUM
            || ins->a.datum.immediatum > (s64)TABULATUM_MAXIMUM)
        {
            _compilationem_recusare(k,
                "dorsum: arca sine magnitudine immediata");
            redde FALSUM;
        }
        si (ins->b.datum.immediatum > XVI)
        {
            _compilationem_recusare(k,
                "dorsum: arca ordinatione ultra XVI");
            redde FALSUM;
        }
        redde VERUM;
    casus MEDULLA_OP_LOCUS:
        si (   ins->a.genus != MEDULLA_OPERANDUM_SYMBOLUM
            || conexio_symbolum_globale(k->d->conexio,
                   k->modulus_index, ins->a.datum.index) < ZEPHYRUM)
        {
            _compilationem_recusare(k, "dorsum: locus sine symbolo");
            redde FALSUM;
        }
        redde VERUM;
    casus MEDULLA_OP_LEGERE:
    casus MEDULLA_OP_SCRIBERE:
    casus MEDULLA_OP_MOVERE:
        si (!_typus_integer(ins->typus) && !_typus_fluitans(ins->typus))
        {
            _operationem_recusare(k, ins->op);
            redde FALSUM;
        }
        redde VERUM;
    casus MEDULLA_OP_FLUITARE:
        si (   !_typus_integer(ins->typus)
            || !_typus_fluitans(ins->typus_secundus))
        {
            _operationem_recusare(k, ins->op);
            redde FALSUM;
        }
        redde VERUM;
    casus MEDULLA_OP_INTEGRARE:
        si (   !_typus_fluitans(ins->typus)
            || !_typus_integer(ins->typus_secundus))
        {
            _operationem_recusare(k, ins->op);
            redde FALSUM;
        }
        redde VERUM;
    casus MEDULLA_OP_DILATARE:
    casus MEDULLA_OP_ARTARE:
        si (   ins->typus != ((ins->op == MEDULLA_OP_DILATARE)
                   ? MEDULLA_TYPUS_F32 : MEDULLA_TYPUS_F64)
            || ins->typus_secundus != ((ins->op == MEDULLA_OP_DILATARE)
                   ? MEDULLA_TYPUS_F64 : MEDULLA_TYPUS_F32))
        {
            _operationem_recusare(k, ins->op);
            redde FALSUM;
        }
        redde VERUM;
    casus MEDULLA_OP_ADDERE:
    casus MEDULLA_OP_SUBTRAHERE:
    casus MEDULLA_OP_MULTIPLICARE:
    casus MEDULLA_OP_DIVIDERE:
    casus MEDULLA_OP_NEGARE:
    casus MEDULLA_OP_AEQUALIS:
    casus MEDULLA_OP_INAEQUALIS:
    casus MEDULLA_OP_MINOR:
    casus MEDULLA_OP_MINOR_AEQUALIS:
    casus MEDULLA_OP_MAIOR:
    casus MEDULLA_OP_MAIOR_AEQUALIS:
        si (   !_typus_integer_latus(ins->typus)
            && !_typus_fluitans(ins->typus))
        {
            _operationem_recusare(k, ins->op);
            redde FALSUM;
        }
        redde VERUM;
    casus MEDULLA_OP_EXTENDERE:
    casus MEDULLA_OP_AMPUTARE:
        si (   !_typus_integer(ins->typus)
            || !_typus_integer(ins->typus_secundus))
        {
            _operationem_recusare(k, ins->op);
            redde FALSUM;
        }
        redde VERUM;
    casus MEDULLA_OP_VOCARE:
    {
        s32 vocatus = _vocatum_resolvere(k, ins);
        b32 per_pontem;

        si (vocatus == -I)
        {
            redde FALSUM;
        }
        per_pontem = vocatus <= -X
            && !_aedificatum_directum(k, ins,
            AEDIFICATUM_VOCATI(vocatus));
        si (   ins->typus != MEDULLA_TYPUS_NIHIL
            && !_typus_integer(ins->typus)
            && !_typus_fluitans(ins->typus))
        {
            _compilationem_recusare(k,
                "dorsum: reditus vocati non scalaris");
            redde FALSUM;
        }
        si (!per_pontem && ins->argumenta_fixa >= ZEPHYRUM)
        {
            _compilationem_recusare(k,
                "dorsum: vocatio variadica (Opus VIII)");
            redde FALSUM;
        }
        si (ins->extra_numerus > (per_pontem ? PONS_ARGUMENTA_MAXIMA
                : ARGUMENTA_NATIVA_MAXIMA))
        {
            _compilationem_recusare(k, "dorsum: argumenta nimia");
            redde FALSUM;
        }
        per (j = ZEPHYRUM; j < ins->extra_numerus; j++)
        {
            constans MedullaTypusLiminis* limen = _limen_argumenti(k,
                ins, j);

            si (limen == NIHIL || limen->typus < ZEPHYRUM)
            {
                _compilationem_recusare(k,
                    "dorsum: argumentum sine typo");
                redde FALSUM;
            }
            si (per_pontem)
            {
                /* pons verba LXIV accipit: integra, inscriptio
                 * aggregati, fluitans ut figura bitorum (f32 in
                 * dimidio inferiore) */
                si (limen->est_reditus)
                {
                    _compilationem_recusare(k, "dorsum: argumentum"
                        " non integrum (Opus VIII)");
                    redde FALSUM;
                }
                perge;
            }
            si (!_limen_sustentum(k, limen))
            {
                redde FALSUM;
            }
            si (   !_typus_integer(_typus_liminis(limen))
                && !_typus_fluitans(_typus_liminis(limen)))
            {
                _compilationem_recusare(k,
                    "dorsum: argumentum non scalare");
                redde FALSUM;
            }
        }
        redde VERUM;
    }
    ordinarius:
        si (!_typus_integer_latus(ins->typus))
        {
            _operationem_recusare(k, ins->op);
            redde FALSUM;
        }
        redde VERUM;
    }
}

/* VERUM si operandum registrum 'angustum' (signo minore scriptum)
 * sub typo LXIV legitur */
interior b32
_lectio_lata_angusti (
                 constans b32* angusta,
                          s32  numerus,
    constans MedullaOperandum* operandum,
                          s32  typus)
{
    redde operandum->genus == MEDULLA_OPERANDUM_REGISTRUM
        && operandum->datum.index >= ZEPHYRUM
        && operandum->datum.index < numerus
        && angusta[operandum->datum.index]
        && (typus == MEDULLA_TYPUS_I64 || typus == MEDULLA_TYPUS_S64);
}

/* census E17: registrum typo signato XXXII aut minore scriptum
 * verbum canonicum (signo in LXIV extensum) non fert; lectio eius
 * sub typo LXIV recusatur. Exempta: numerus gyri (A64 eum modulo
 * latitudinis sumit), ramus (zephyrus aut non). Fructus
 * comparationum, extendere et movere immediati verba plena sunt. */
interior vacuum
_latitudines_probare (
    Compilatio* k)
{
    constans MedullaFunctio* f = k->functio;
                        b32* angusta;
                        i32  b;
                        i32  j;
                        s32  a;
                        s32  transitus;

    angusta = officina_piscina_allocare(k->piscina, (memoriae_index)
        (k->numerus_registrorum + I) * magnitudo(b32));
    si (angusta == NIHIL)
    {
        _compilationem_recusare(k, "dorsum: memoria deest");
        redde;
    }
    memset(angusta, ZEPHYRUM, (memoriae_index)
        (k->numerus_registrorum + I) * magnitudo(b32));
    per (b = ZEPHYRUM; b < (i32)officina_xar_numerus(f->parametra); b++)
    {
        constans MedullaParametrum* p = officina_xar_obtinere(f->parametra, b);

        si (   _typus_signatus_angustus(p->typus)
            && p->index >= ZEPHYRUM
            && p->index < k->numerus_registrorum)
        {
            angusta[p->index] = VERUM;
        }
    }
    /* transitus 0: scripturae notantur; transitus 1: lectiones
     * probantur (registra multi-definita: ordo non refert) */
    per (transitus = ZEPHYRUM; transitus < II; transitus++)
    {
        per (b = ZEPHYRUM; b < (i32)officina_xar_numerus(f->blocci); b++)
        {
            constans MedullaBloccus* bloccus = officina_xar_obtinere(f->blocci,
                b);

            si (!medulla_fluxus_attingibilis(k->fluxus, (s32)b))
            {
                perge;
            }
            per (j = ZEPHYRUM;
                 j < (i32)officina_xar_numerus(bloccus->instructiones); j++)
            {
                constans MedullaInstructio* ins = officina_xar_obtinere(
                    bloccus->instructiones, j);
                                       s32 typus_fructus  = ins->typus;
                                       b32 lata           = FALSUM;

                si (transitus == ZEPHYRUM)
                {
                    si (   ins->destinatio < ZEPHYRUM
                        || ins->destinatio >= k->numerus_registrorum)
                    {
                        perge;
                    }
                    commutatio (ins->op)
                    {
                    casus MEDULLA_OP_AEQUALIS:
                    casus MEDULLA_OP_INAEQUALIS:
                    casus MEDULLA_OP_MINOR:
                    casus MEDULLA_OP_MINOR_AEQUALIS:
                    casus MEDULLA_OP_MAIOR:
                    casus MEDULLA_OP_MAIOR_AEQUALIS:
                    casus MEDULLA_OP_EXTENDERE:
                    casus MEDULLA_OP_LEGERE:   /* onus signo in LXIV
                                                * extensum */
                    casus MEDULLA_OP_ARCA:
                    casus MEDULLA_OP_LOCUS:
                        perge;
                    casus MEDULLA_OP_MOVERE:
                        si (ins->a.genus
                            == MEDULLA_OPERANDUM_IMMEDIATUM)
                        {
                            perge;
                        }
                        frange;
                    casus MEDULLA_OP_AMPUTARE:
                    casus MEDULLA_OP_INTEGRARE:
                        typus_fructus = ins->typus_secundus;
                        frange;
                    ordinarius:
                        frange;
                    }
                    si (_typus_signatus_angustus(typus_fructus))
                    {
                        angusta[ins->destinatio] = VERUM;
                    }
                    perge;
                }
                commutatio (ins->op)
                {
                casus MEDULLA_OP_SALIRE:
                casus MEDULLA_OP_RAMUS:
                casus MEDULLA_OP_SISTERE:
                casus MEDULLA_OP_ARCA:
                casus MEDULLA_OP_LOCUS:
                    frange;
                casus MEDULLA_OP_LEGERE:
                    lata = _lectio_lata_angusti(angusta,
                        k->numerus_registrorum, &ins->a,
                        MEDULLA_TYPUS_I64);
                    frange;
                casus MEDULLA_OP_SCRIBERE:
                    lata = _lectio_lata_angusti(angusta,
                               k->numerus_registrorum, &ins->a,
                               MEDULLA_TYPUS_I64)
                        || _lectio_lata_angusti(angusta,
                               k->numerus_registrorum, &ins->b,
                               ins->typus);
                    frange;
                casus MEDULLA_OP_COPIA:
                    lata = _lectio_lata_angusti(angusta,
                               k->numerus_registrorum, &ins->a,
                               MEDULLA_TYPUS_I64)
                        || _lectio_lata_angusti(angusta,
                               k->numerus_registrorum, &ins->b,
                               MEDULLA_TYPUS_I64)
                        || _lectio_lata_angusti(angusta,
                               k->numerus_registrorum, &ins->c,
                               MEDULLA_TYPUS_I64);
                    frange;
                casus MEDULLA_OP_REDDE:
                    lata = _lectio_lata_angusti(angusta,
                        k->numerus_registrorum, &ins->a,
                        f->typus_reditus);
                    frange;
                casus MEDULLA_OP_SINISTRORSUM:
                casus MEDULLA_OP_DEXTRORSUM:
                    lata = _lectio_lata_angusti(angusta,
                        k->numerus_registrorum, &ins->a, ins->typus);
                    frange;
                casus MEDULLA_OP_VOCARE:
                    /* descriptor vocati indirecti: inscriptio */
                    lata = _lectio_lata_angusti(angusta,
                        k->numerus_registrorum, &ins->a,
                        MEDULLA_TYPUS_I64);
                    per (a = ZEPHYRUM; a < ins->extra_numerus; a++)
                    {
                        constans MedullaTypusLiminis* limen =
                            _limen_argumenti(k, ins, a);

                        si (   limen != NIHIL
                            && _lectio_lata_angusti(angusta,
                                   k->numerus_registrorum,
                                   officina_xar_obtinere(f->operanda,
                                       (i32)(ins->extra_index + a)),
                                   _typus_liminis(limen)))
                        {
                            lata = VERUM;
                        }
                    }
                    frange;
                ordinarius:
                    lata = _lectio_lata_angusti(angusta,
                               k->numerus_registrorum, &ins->a,
                               ins->typus)
                        || _lectio_lata_angusti(angusta,
                               k->numerus_registrorum, &ins->b,
                               ins->typus);
                    frange;
                }
                si (lata)
                {
                    _compilationem_recusare(k,
                        "registrum s32 in usu 64");
                    redde;
                }
            }
        }
    }
}

/* classem registri notat aut probat; FALSUM = recusatio posita */
interior b32
_classem_notare (
                   Compilatio* k,
    constans MedullaOperandum* operandum,
                          s32  index,
                          s32  classis,
                          b32  definitio)
{
    si (operandum != NIHIL)
    {
        si (operandum->genus != MEDULLA_OPERANDUM_REGISTRUM)
        {
            redde VERUM;
        }
        index = operandum->datum.index;
    }
    si (index < ZEPHYRUM || index >= k->numerus_registrorum)
    {
        redde VERUM;
    }
    si (k->classis[index] == CLASSIS_IGNOTA)
    {
        k->classis[index] = classis;
        redde VERUM;
    }
    si (k->classis[index] == classis)
    {
        redde VERUM;
    }
    _compilationem_recusare(k, definitio
        ? "dorsum: registrum classis mixtae"
        : ((classis == CLASSIS_INTEGRA)
            ? "dorsum: registrum fluitans in usu integro"
            : "dorsum: registrum integrum in usu fluitante"));
    redde FALSUM;
}

interior s32
_classis_typi (
    s32 typus)
{
    redde _typus_fluitans(typus) ? CLASSIS_FLUITANS : CLASSIS_INTEGRA;
}

/* registrum medullae sine typo est: classis eius (x aut d) ex
 * definitionibus colligitur (transitus 0), deinde omnis usus probatur
 * (transitus 1). Registrum utriusque classis recusatur nominatim. */
interior vacuum
_classes_probare (
    Compilatio* k)
{
    constans MedullaFunctio* f = k->functio;
                        i32  b;
                        i32  j;
                        s32  a;
                        s32  transitus;

    k->classis = officina_piscina_allocare(k->piscina, (memoriae_index)
        (k->numerus_registrorum + I) * magnitudo(s32));
    si (k->classis == NIHIL)
    {
        _compilationem_recusare(k, "dorsum: memoria deest");
        redde;
    }
    memset(k->classis, ZEPHYRUM, (memoriae_index)
        (k->numerus_registrorum + I) * magnitudo(s32));
    per (b = ZEPHYRUM; b < (i32)officina_xar_numerus(f->parametra); b++)
    {
        constans MedullaParametrum* p = officina_xar_obtinere(f->parametra, b);

        si (!_classem_notare(k, NIHIL, p->index,
                _classis_typi(p->typus), VERUM))
        {
            redde;
        }
    }
    per (transitus = ZEPHYRUM; transitus < II; transitus++)
    {
        per (b = ZEPHYRUM; b < (i32)officina_xar_numerus(f->blocci); b++)
        {
            constans MedullaBloccus* bloccus = officina_xar_obtinere(f->blocci,
                b);

            si (!medulla_fluxus_attingibilis(k->fluxus, (s32)b))
            {
                perge;
            }
            per (j = ZEPHYRUM;
                 j < (i32)officina_xar_numerus(bloccus->instructiones); j++)
            {
                constans MedullaInstructio* ins = officina_xar_obtinere(
                    bloccus->instructiones, j);
                /* classes: destinationis, operandi a, b, c */
                s32 cd    = CLASSIS_INTEGRA;
                s32 ca    = CLASSIS_INTEGRA;
                s32 cb    = CLASSIS_INTEGRA;
                s32 ct    = _classis_typi(ins->typus);
                b32 bene  = VERUM;

                commutatio (ins->op)
                {
                casus MEDULLA_OP_MOVERE:
                casus MEDULLA_OP_ADDERE:
                casus MEDULLA_OP_SUBTRAHERE:
                casus MEDULLA_OP_MULTIPLICARE:
                casus MEDULLA_OP_DIVIDERE:
                casus MEDULLA_OP_NEGARE:
                    cd = ct;
                    ca = ct;
                    cb = ct;
                    frange;
                casus MEDULLA_OP_AEQUALIS:
                casus MEDULLA_OP_INAEQUALIS:
                casus MEDULLA_OP_MINOR:
                casus MEDULLA_OP_MINOR_AEQUALIS:
                casus MEDULLA_OP_MAIOR:
                casus MEDULLA_OP_MAIOR_AEQUALIS:
                    ca = ct;
                    cb = ct;
                    frange;
                casus MEDULLA_OP_FLUITARE:
                    cd = CLASSIS_FLUITANS;
                    frange;
                casus MEDULLA_OP_INTEGRARE:
                    ca = CLASSIS_FLUITANS;
                    frange;
                casus MEDULLA_OP_DILATARE:
                casus MEDULLA_OP_ARTARE:
                    cd = CLASSIS_FLUITANS;
                    ca = CLASSIS_FLUITANS;
                    frange;
                casus MEDULLA_OP_LEGERE:
                    cd = ct;
                    frange;
                casus MEDULLA_OP_SCRIBERE:
                    cb = ct;
                    frange;
                casus MEDULLA_OP_REDDE:
                    ca = _classis_typi(f->typus_reditus);
                    frange;
                casus MEDULLA_OP_VOCARE:
                    cd = ct;
                    frange;
                ordinarius:
                    frange;
                }
                si (transitus == ZEPHYRUM)
                {
                    si (   ins->destinatio >= ZEPHYRUM
                        && !_classem_notare(k, NIHIL, ins->destinatio,
                               cd, VERUM))
                    {
                        redde;
                    }
                    perge;
                }
                commutatio (ins->op)
                {
                casus MEDULLA_OP_SALIRE:
                casus MEDULLA_OP_SISTERE:
                casus MEDULLA_OP_ARCA:
                casus MEDULLA_OP_LOCUS:
                    frange;
                casus MEDULLA_OP_RAMUS:
                    bene = _classem_notare(k, &ins->a, -I,
                        CLASSIS_INTEGRA, FALSUM);
                    frange;
                casus MEDULLA_OP_COPIA:
                    bene = _classem_notare(k, &ins->a, -I,
                               CLASSIS_INTEGRA, FALSUM)
                        && _classem_notare(k, &ins->b, -I,
                               CLASSIS_INTEGRA, FALSUM)
                        && _classem_notare(k, &ins->c, -I,
                               CLASSIS_INTEGRA, FALSUM);
                    frange;
                casus MEDULLA_OP_VOCARE:
                    bene = _classem_notare(k, &ins->a, -I,
                        CLASSIS_INTEGRA, FALSUM);
                    per (a = ZEPHYRUM; bene && a < ins->extra_numerus;
                         a++)
                    {
                        constans MedullaTypusLiminis* limen =
                            _limen_argumenti(k, ins, a);

                        bene = _classem_notare(k, officina_xar_obtinere(
                                f->operanda,
                                (i32)(ins->extra_index + a)), -I,
                            (limen != NIHIL)
                                ? _classis_typi(limen->typus)
                                : CLASSIS_INTEGRA, FALSUM);
                    }
                    frange;
                ordinarius:
                    bene = _classem_notare(k, &ins->a, -I, ca, FALSUM)
                        && _classem_notare(k, &ins->b, -I, cb, FALSUM);
                    frange;
                }
                si (!bene)
                {
                    redde;
                }
            }
        }
    }
}

interior vacuum
_functionem_probare (
    Compilatio* k)
{
    constans MedullaFunctio* f = k->functio;
                        i32  b;
                        i32  j;

    si (f->est_variadica)
    {
        _compilationem_recusare(k, "functio variadica");
        redde;
    }
    si (officina_xar_numerus(f->parametra) > ARGUMENTA_NATIVA_MAXIMA)
    {
        _compilationem_recusare(k, "dorsum: parametra nimia");
        redde;
    }
    si (   f->typus_reditus != MEDULLA_TYPUS_NIHIL
        && !_typus_integer(f->typus_reditus)
        && !_typus_fluitans(f->typus_reditus))
    {
        _compilationem_recusare(k, "dorsum: reditus non scalaris");
        redde;
    }
    per (b = ZEPHYRUM; b < (i32)officina_xar_numerus(f->parametra); b++)
    {
        constans MedullaParametrum* p = officina_xar_obtinere(f->parametra, b);

        si (!_limen_sustentum(k, &p->limen))
        {
            redde;
        }
        si (   (   !_typus_integer(p->typus)
                && !_typus_fluitans(p->typus))
            || (   !_typus_integer(_typus_liminis(&p->limen))
                && !_typus_fluitans(_typus_liminis(&p->limen)))
            || _typus_fluitans(p->typus)
                != _typus_fluitans(_typus_liminis(&p->limen)))
        {
            _compilationem_recusare(k,
                "dorsum: parametrum non scalare");
            redde;
        }
    }
    per (b = ZEPHYRUM; b < (i32)officina_xar_numerus(f->blocci); b++)
    {
        constans MedullaBloccus* bloccus = officina_xar_obtinere(f->blocci, b);

        si (!medulla_fluxus_attingibilis(k->fluxus, (s32)b))
        {
            perge;
        }
        per (j = ZEPHYRUM; j < (i32)officina_xar_numerus(bloccus->instructiones);
             j++)
        {
            constans MedullaInstructio* ins = officina_xar_obtinere(
                bloccus->instructiones, j);

            si (!_op_sustenta(ins->op))
            {
                _operationem_recusare(k, ins->op);
                redde;
            }
            si (!_typi_instructionis_probare(k, ins))
            {
                redde;
            }
        }
    }
    si (!k->fractum)
    {
        _classes_probare(k);
    }
    si (!k->fractum)
    {
        _latitudines_probare(k);
    }
}


/* ==================================================
 * II. Allocatio linearis
 * ================================================== */

interior vacuum
_intervalla_ordinare (
    Intervallum* v,
            s32  n)
{
    s32 i;
    s32 j;

    per (i = I; i < n; i++)
    {
        Intervallum t = v[i];

        j = i;
        dum (j > ZEPHYRUM && v[j - I].initium > t.initium)
        {
            v[j] = v[j - I];
            j--;
        }
        v[j] = t;
    }
}

interior vacuum
_pondus_notare (
                          s32* pondera,
                          s32  numerus,
    constans MedullaOperandum* operandum,
                          s32  profunditas)
{
    si (   operandum->genus       == MEDULLA_OPERANDUM_REGISTRUM
        && operandum->datum.index >= ZEPHYRUM
        && operandum->datum.index < numerus
        && pondera[operandum->datum.index] < profunditas)
    {
        pondera[operandum->datum.index] = profunditas;
    }
}

/* pondus registri = profunditas ansae maxima inter instructiones quae
 * id legunt aut scribunt (effusio extra ansas praefertur) */
interior s32*
_pondera_computare (
    Compilatio* k)
{
    constans MedullaFunctio* f = k->functio;
                        s32* pondera;
                        i32  b;
                        i32  j;

    pondera = officina_piscina_allocare(k->piscina, (memoriae_index)
        (k->numerus_registrorum + I) * magnitudo(s32));
    si (pondera == NIHIL)
    {
        redde NIHIL;
    }
    memset(pondera, ZEPHYRUM, (memoriae_index)
        (k->numerus_registrorum + I) * magnitudo(s32));
    per (b = ZEPHYRUM; b < (i32)officina_xar_numerus(f->blocci); b++)
    {
        constans MedullaBloccus* bloccus = officina_xar_obtinere(f->blocci, b);
                            s32  profunditas;

        si (!medulla_fluxus_attingibilis(k->fluxus, (s32)b))
        {
            perge;
        }
        profunditas = medulla_fluxus_profunditas_ansae(k->fluxus,
            (s32)b);
        per (j = ZEPHYRUM; j < (i32)officina_xar_numerus(bloccus->instructiones);
             j++)
        {
            constans MedullaInstructio* ins = officina_xar_obtinere(
                bloccus->instructiones, j);

            _pondus_notare(pondera, k->numerus_registrorum, &ins->a,
                profunditas);
            _pondus_notare(pondera, k->numerus_registrorum, &ins->b,
                profunditas);
            _pondus_notare(pondera, k->numerus_registrorum, &ins->c,
                profunditas);
            si (   ins->destinatio >= ZEPHYRUM
                && ins->destinatio < k->numerus_registrorum
                && pondera[ins->destinatio] < profunditas)
            {
                pondera[ins->destinatio] = profunditas;
            }
        }
    }
    redde pondera;
}

/* allocatio linearis classis unius super intervalla ordinata:
 * temporaria primum nisi intervallum vocationem transit; tabula
 * physicorum = temporaria deinde servata */
interior vacuum
_classem_allocare (
    Intervallum* v,
            s32  n,
            s32  classis,
            s32  temporaria,
            s32  physica)
{
    Intervallum* activa[PHYSICA_MAXIMA];
            b32  occupatum[PHYSICA_MAXIMA];
            s32  numerus_activorum = ZEPHYRUM;
            s32  i;
            s32  a;

    memset(occupatum, ZEPHYRUM, magnitudo(occupatum));
    per (i = ZEPHYRUM; i < n; i++)
    {
        Intervallum* hoc      = &v[i];
                s32  electum  = -I;
                s32  p;

        si (hoc->classis != classis)
        {
            perge;
        }
        /* exspirata liberantur */
        a = ZEPHYRUM;
        dum (a < numerus_activorum)
        {
            si (activa[a]->finis < hoc->initium)
            {
                occupatum[activa[a]->physicum] = FALSUM;
                activa[a] = activa[numerus_activorum - I];
                numerus_activorum--;
            }
            alioquin
            {
                a++;
            }
        }
        /* registrum liberum: temporaria primum nisi transit */
        per (p = hoc->transit ? temporaria : ZEPHYRUM;
             p < physica && electum < ZEPHYRUM; p++)
        {
            si (!occupatum[p])
            {
                electum = p;
            }
        }
        si (electum < ZEPHYRUM)
        {
            /* effusio: inter activa quorum registrum huic aptum est
             * et hoc ipsum, effunditur quod in ansa minime profunda
             * legitur; inter paria, cuius finis remotissimus */
            Intervallum* victima = NIHIL;

            per (a = ZEPHYRUM; a < numerus_activorum; a++)
            {
                si (hoc->transit && activa[a]->physicum < temporaria)
                {
                    perge;
                }
                si (   victima == NIHIL
                    || activa[a]->pondus < victima->pondus
                    || (   activa[a]->pondus == victima->pondus
                        && activa[a]->finis > victima->finis))
                {
                    victima = activa[a];
                }
            }
            si (   victima != NIHIL
                && (   victima->pondus < hoc->pondus
                    || (   victima->pondus == hoc->pondus
                        && victima->finis > hoc->finis)))
            {
                electum            = victima->physicum;
                victima->physicum  = -I;
                per (a = ZEPHYRUM; a < numerus_activorum; a++)
                {
                    si (activa[a] == victima)
                    {
                        activa[a] = activa[numerus_activorum - I];
                        numerus_activorum--;
                        frange;
                    }
                }
            }
        }
        si (electum >= ZEPHYRUM)
        {
            hoc->physicum              = electum;
            occupatum[electum]         = VERUM;
            activa[numerus_activorum]  = hoc;
            numerus_activorum++;
        }
    }
}

interior vacuum
_registra_allocare (
    Compilatio* k)
{
    Intervallum* v;
            s32* pondera  = _pondera_computare(k);
            s32  n        = ZEPHYRUM;
            s32  r;
            s32  i;

    si (pondera == NIHIL)
    {
        _compilationem_recusare(k, "dorsum: memoria deest");
        redde;
    }
    v = officina_piscina_allocare(k->piscina, (memoriae_index)
        (k->numerus_registrorum + I) * magnitudo(Intervallum));
    si (v == NIHIL)
    {
        _compilationem_recusare(k, "dorsum: memoria deest");
        redde;
    }
    per (r = ZEPHYRUM; r < k->numerus_registrorum; r++)
    {
        i32 initium;
        i32 finis;

        k->sedes[r] = SEDES_NULLA;
        si (!medulla_fluxus_intervallum(k->fluxus, r, &initium, &finis))
        {
            perge;
        }
        v[n].index    = r;
        v[n].initium  = initium;
        v[n].finis    = finis;
        v[n].transit = medulla_fluxus_transit_vocationem(k->fluxus,
            r);
        v[n].physicum  = -I;
        v[n].pondus    = pondera[r];
        v[n].classis   = (k->classis[r] == CLASSIS_FLUITANS)
            ? CLASSIS_FLUITANS : CLASSIS_INTEGRA;
        n++;
    }
    _intervalla_ordinare(v, n);
    _classem_allocare(v, n, CLASSIS_INTEGRA, TEMPORARIA_NUMERUS,
        PHYSICA_NUMERUS);
    _classem_allocare(v, n, CLASSIS_FLUITANS, FLUITANTIA_TEMPORARIA,
        FLUITANTIA_PHYSICA);

    /* sedes finales */
    per (i = ZEPHYRUM; i < n; i++)
    {
        si (v[i].physicum < ZEPHYRUM)
        {
            k->sedes[v[i].index] = -(k->numerus_loculorum + II);
            k->numerus_loculorum++;
        }
        alioquin si (v[i].classis == CLASSIS_FLUITANS)
        {
            si (v[i].physicum < FLUITANTIA_TEMPORARIA)
            {
                k->sedes[v[i].index] = FLUITANTIA_TEMP_PRIMUM
                    + v[i].physicum;
            }
            alioquin
            {
                k->sedes[v[i].index] = FLUITANTIA_SERVATA_PRIMUM
                    + (v[i].physicum - FLUITANTIA_TEMPORARIA);
                k->servata_f_usa[v[i].physicum
                    - FLUITANTIA_TEMPORARIA] = VERUM;
            }
        }
        alioquin
        {
            k->sedes[v[i].index] =
                _physicum_ad_registrum(v[i].physicum);
            si (v[i].physicum >= TEMPORARIA_NUMERUS)
            {
                k->servata_usa[v[i].physicum - TEMPORARIA_NUMERUS] =
                    VERUM;
            }
        }
    }
    k->numerus_servatorum = ZEPHYRUM;
    per (i = ZEPHYRUM; i < SERVATA_NUMERUS; i++)
    {
        si (k->servata_usa[i])
        {
            k->numerus_servatorum++;
        }
    }
    k->numerus_servatorum_f = ZEPHYRUM;
    per (i = ZEPHYRUM; i < FLUITANTIA_SERVATA; i++)
    {
        si (k->servata_f_usa[i])
        {
            k->numerus_servatorum_f++;
        }
    }
    k->pons_basis = k->exitus_magnitudo + (s64)(k->numerus_loculorum
        + k->numerus_servatorum + k->numerus_servatorum_f) * VIII;
    k->pons_basis   = (k->pons_basis + XV) & ~(s64)XV;
    k->arcae_basis  = k->pons_basis
        + (((s64)k->pons_verba * VIII + XV) & ~(s64)XV);
    k->tabulatum    = k->arcae_basis + k->arcae_magnitudo;
    si (k->tabulatum > (s64)TABULATUM_MAXIMUM)
    {
        _compilationem_recusare(k, "dorsum: tabulatum nimis magnum");
    }
}


/* ==================================================
 * III. Emissio
 * ================================================== */

interior vacuum
_inscriptionem_tabulati (
    Compilatio* k,
           s64  offset,
           s32  rd);

interior vacuum
_prologum_emittere (
    Compilatio* k)
{
                LimenCursor  cursor;
    constans MedullaFunctio* f      = k->functio;
                        s32  locus  = k->numerus_loculorum;
                        s32  i;
                        i32  p;
                        s32  r;

    /* stp x29,x30,[sp,#-16]!; mov x29,sp; sub sp,sp,#tabulatum */
    _a64(k, CODIFICATOR_A64_STP, VIII, R_FP, R_SP, R_LR, -(s64)XVI,
        CODIFICATOR_A64_ANTE);
    _a64(k, CODIFICATOR_A64_ADD_IMM, LXIV, R_FP, R_SP, 0, 0, 0);
    /* sub sp duobus immediatis XII bitorum (tabulatum < XVI MiB) */
    si ((k->tabulatum >> XII) != ZEPHYRUM)
    {
        _a64(k, CODIFICATOR_A64_SUB_IMM, LXIV, R_SP, R_SP, 0,
            k->tabulatum >> XII, XII);
    }
    si ((k->tabulatum & (s64)0xFFF) != ZEPHYRUM)
    {
        _a64(k, CODIFICATOR_A64_SUB_IMM, LXIV, R_SP, R_SP, 0,
            k->tabulatum & (s64)0xFFF, 0);
    }
    per (i = ZEPHYRUM; i < SERVATA_NUMERUS; i++)
    {
        si (k->servata_usa[i])
        {
            _a64(k, CODIFICATOR_A64_STR_IMM, VIII, SERVATA_PRIMUM + i,
                R_SP, 0, k->exitus_magnitudo + (s64)locus * VIII, 0);
            locus++;
        }
    }
    per (i = ZEPHYRUM; i < FLUITANTIA_SERVATA; i++)
    {
        si (k->servata_f_usa[i])
        {
            _a64(k, CODIFICATOR_A64_STR_FP_IMM, VIII,
                FLUITANTIA_SERVATA_PRIMUM + i, R_SP, 0,
                k->exitus_magnitudo + (s64)locus * VIII, 0);
            locus++;
        }
    }
    /* parametra: x0.. -> sedes (sedes numquam in x0-x8: nullus
     * ordo motuum servandus) */
    memset(&cursor, ZEPHYRUM, magnitudo(cursor));
    per (p = ZEPHYRUM; p < (i32)officina_xar_numerus(f->parametra); p++)
    {
        constans MedullaParametrum* par = officina_xar_obtinere(f->parametra, p);
                               s32  sedes = k->sedes[par->index];
                        LimenSedes  ls = _limen_collocare(&cursor,
                                       &par->limen);
                               s32 fons  = ls.index_x;

        si (   ls.genus == LIMEN_NULLUM
            || (   (   ls.genus == LIMEN_REGISTRUM
                    || ls.genus == LIMEN_FLUITANS)
                && ls.octeti > ZEPHYRUM))
        {
            /* aggregatum parvum in registris acceptum in locellum
             * suum conditur; %reditus parvus locellum vacuum habet.
             * Parametrum = inscriptio locelli. */
            s64 offset = k->arcae_basis + (s64)k->parametri_arca[p];

            si (ls.genus == LIMEN_REGISTRUM)
            {
                _inscriptionem_tabulati(k, offset, R_OPERIS_A);
                _a64(k, CODIFICATOR_A64_STR_IMM, VIII, ls.index_x,
                    R_OPERIS_A, 0, 0, 0);
                si (ls.octeti > VIII)
                {
                    _a64(k, CODIFICATOR_A64_STR_IMM, VIII,
                        ls.index_x + I, R_OPERIS_A, 0, VIII, 0);
                }
            }
            alioquin si (ls.genus == LIMEN_FLUITANS)
            {
                /* HFA in d continuis acceptum: membra in locellum */
                s32 mag_membri = _octeti_typi(ls.typus_membri);
                s32 v;

                _inscriptionem_tabulati(k, offset, R_OPERIS_A);
                per (v = ZEPHYRUM; v < ls.membra; v++)
                {
                    _a64(k, CODIFICATOR_A64_STR_FP_IMM, mag_membri,
                        ls.index_x + v, R_OPERIS_A, 0,
                        (s64)v * mag_membri, 0);
                }
            }
            si (sedes == SEDES_NULLA)
            {
                perge;
            }
            fons = (sedes >= ZEPHYRUM) ? sedes : R_OPERIS_A;
            _inscriptionem_tabulati(k, offset, fons);
        }
        alioquin si (ls.genus == LIMEN_X_OCTO)
        {
            fons = VIII;
        }
        alioquin si (_typus_fluitans(ls.typus))
        {
            /* parametrum fluitans: d[index] aut [x29 + 16 + offset]
             * magnitudine naturali -> sedes (numquam in d0-d7) */
            si (sedes == SEDES_NULLA)
            {
                perge;
            }
            si (ls.genus == LIMEN_STIVA)
            {
                fons = (sedes >= ZEPHYRUM) ? sedes : F_OPERIS_A;
                _a64(k, CODIFICATOR_A64_LDR_FP_IMM,
                    _octeti_typi(ls.typus), fons, R_FP, 0,
                    (s64)XVI + ls.offset, 0);
            }
            si (sedes >= ZEPHYRUM)
            {
                si (sedes != fons)
                {
                    _a64(k, CODIFICATOR_A64_FMOV_REG,
                        _latitudo(ls.typus), sedes, fons, 0, 0, 0);
                }
            }
            alioquin
            {
                _a64(k, CODIFICATOR_A64_STR_FP_IMM, VIII, fons, R_SP, 0,
                    _offset_loculi(k, sedes), 0);
            }
            perge;
        }
        alioquin si (ls.genus == LIMEN_STIVA)
        {
            si (sedes == SEDES_NULLA)
            {
                perge;
            }
            fons = (sedes >= ZEPHYRUM) ? sedes : R_OPERIS_A;
            si (ls.octeti > ZEPHYRUM)
            {
                /* aggregatum parvum in stiva vocantis: parametrum =
                 * inscriptio eius ibi */
                _a64(k, CODIFICATOR_A64_ADD_IMM, LXIV, fons, R_FP, 0,
                    (s64)XVI + ls.offset, 0);
            }
            alioquin
            {
                /* [x29 + 16 + offset], magnitudine naturali; signata
                 * angusta signo extensa */
                _a64(k, _typus_signatus_angustus(ls.typus)
                    ? CODIFICATOR_A64_LDRS_IMM
                    : CODIFICATOR_A64_LDR_IMM,
                    _octeti_typi(ls.typus), fons, R_FP, 0,
                    (s64)XVI + ls.offset, 0);
            }
        }
        si (sedes >= ZEPHYRUM)
        {
            _registrum_movere(k, LXIV, sedes, fons);
        }
        alioquin si (sedes <= -II)
        {
            _a64(k, CODIFICATOR_A64_STR_IMM, VIII, fons, R_SP, 0,
                _offset_loculi(k, sedes), 0);
        }
    }
    /* registra lecta ante omnem definitionem: zephyrus (F13) */
    per (r = ZEPHYRUM; r < k->numerus_registrorum; r++)
    {
        i32 initium;
        i32 finis;
        b32 parametrum = FALSUM;

        si (   !medulla_fluxus_intervallum(k->fluxus, r, &initium,
                   &finis)
            || initium != ZEPHYRUM)
        {
            perge;
        }
        per (p = ZEPHYRUM; p < (i32)officina_xar_numerus(f->parametra); p++)
        {
            si (((constans MedullaParametrum*)officina_xar_obtinere(
                    f->parametra, p))->index == r)
            {
                parametrum = VERUM;
            }
        }
        si (parametrum)
        {
            perge;
        }
        si (   k->sedes[r]   >= ZEPHYRUM
            && k->classis[r] == CLASSIS_FLUITANS)
        {
            _a64(k, CODIFICATOR_A64_MOVZ, LXIV, R_OPERIS_A, 0, 0, 0, 0);
            _a64(k, CODIFICATOR_A64_FMOV_GEN, LXIV, k->sedes[r],
                R_OPERIS_A, 0, 0, 0);
        }
        alioquin si (k->sedes[r] >= ZEPHYRUM)
        {
            _a64(k, CODIFICATOR_A64_MOVZ, LXIV, k->sedes[r], 0, 0, 0,
                0);
        }
        alioquin si (k->sedes[r] <= -II)
        {
            _a64(k, CODIFICATOR_A64_STR_IMM, VIII, R_NULLUM, R_SP, 0,
                _offset_loculi(k, k->sedes[r]), 0);
        }
    }
}

interior vacuum
_saltum_localem_emittere (
    Compilatio* k,
           s32  forma,
           s32  latitudo,
           s32  locellus,
           s32  conditio,
           s32  nota);

/* arcae disponuntur: locellus per instructionem arca, XVI-ordinatus
 * (lex machinulae E14: arca in ansa eundem locellum reddit) */
interior vacuum
_arcas_tabulati_disponere (
    Compilatio* k)
{
    constans MedullaFunctio* f = k->functio;
                        i32  b;
                        i32  j;

    k->arcae_magnitudo  = ZEPHYRUM;
    k->reditus_arca     = -I;
    k->reditus_octeti   = ZEPHYRUM;
    k->reditus_membra   = ZEPHYRUM;
    k->arcae_offset = officina_piscina_allocare(k->piscina, (memoriae_index)
        (k->numerus_instructionum + I) * magnitudo(s32));
    k->parametri_arca = officina_piscina_allocare(k->piscina, (memoriae_index)
        (officina_xar_numerus(f->parametra) + I) * magnitudo(s32));
    si (k->arcae_offset == NIHIL || k->parametri_arca == NIHIL)
    {
        _compilationem_recusare(k, "dorsum: memoria deest");
        redde;
    }
    /* locelli aggregatorum liminis PRIMI in arcis (offset parvus) */
    {
        LimenCursor cursor;

        memset(&cursor, ZEPHYRUM, magnitudo(cursor));
        per (b = ZEPHYRUM; b < (i32)officina_xar_numerus(f->parametra); b++)
        {
            constans MedullaParametrum* p = officina_xar_obtinere(f->parametra,
                b);
            LimenSedes s = _limen_collocare(&cursor, &p->limen);

            k->parametri_arca[b] = -I;
            si (   s.genus == LIMEN_NULLUM
                || (   (   s.genus == LIMEN_REGISTRUM
                        || s.genus == LIMEN_FLUITANS)
                    && s.octeti > ZEPHYRUM))
            {
                /* locellus XVI octetorum; HFA duplicium ad XXXII */
                k->parametri_arca[b]  = (s32)k->arcae_magnitudo;
                k->arcae_magnitudo    += ((s64)s.octeti + XV)
                    & ~(s64)XV;
            }
            si (s.genus == LIMEN_NULLUM)
            {
                k->reditus_arca          = (s64)k->parametri_arca[b];
                k->reditus_octeti        = s.octeti;
                k->reditus_membra        = s.membra;
                k->reditus_typus_membri  = s.typus_membri;
            }
        }
    }
    per (b = ZEPHYRUM; b < (i32)officina_xar_numerus(f->blocci); b++)
    {
        constans MedullaBloccus* bloccus = officina_xar_obtinere(f->blocci, b);

        per (j = ZEPHYRUM; j < (i32)officina_xar_numerus(bloccus->instructiones);
             j++)
        {
            constans MedullaInstructio* ins = officina_xar_obtinere(
                bloccus->instructiones, j);

            k->arcae_offset[k->basis_plana[b] + j] = -I;
            si (   ins->op == MEDULLA_OP_VOCARE
                && ins->extra_numerus > k->pons_verba)
            {
                k->pons_verba = ins->extra_numerus;
            }
            si (ins->op == MEDULLA_OP_VOCARE)
            {
                LimenCursor cursor;
                        s32 a;

                memset(&cursor, ZEPHYRUM, magnitudo(cursor));
                per (a = ZEPHYRUM; a < ins->extra_numerus; a++)
                {
                    constans MedullaTypusLiminis* limen =
                        _limen_argumenti(k, ins, a);

                    si (limen != NIHIL)
                    {
                        (vacuum)_limen_collocare(&cursor, limen);
                    }
                }
                cursor.stiva = (cursor.stiva + XV) & ~(s64)XV;
                si (cursor.stiva > k->exitus_magnitudo)
                {
                    k->exitus_magnitudo = cursor.stiva;
                }
            }
            si (   ins->op != MEDULLA_OP_ARCA
                || !medulla_fluxus_attingibilis(k->fluxus, (s32)b))
            {
                perge;
            }
            k->arcae_offset[k->basis_plana[b] + j] =
                (s32)k->arcae_magnitudo;
            k->arcae_magnitudo += (ins->a.datum.immediatum + XV)
                & ~(s64)XV;
            si (k->arcae_magnitudo > (s64)TABULATUM_MAXIMUM)
            {
                _compilationem_recusare(k,
                    "dorsum: tabulatum nimis magnum");
                redde;
            }
        }
    }
}

/* rd = sp + offset (duobus immediatis XII bitorum) */
interior vacuum
_inscriptionem_tabulati (
    Compilatio* k,
           s64  offset,
           s32  rd)
{
    _a64(k, CODIFICATOR_A64_ADD_IMM, LXIV, rd, R_SP, 0,
        offset & (s64)0xFFF, 0);
    si ((offset >> XII) != ZEPHYRUM)
    {
        _a64(k, CODIFICATOR_A64_ADD_IMM, LXIV, rd, rd, 0, offset >> XII,
            XII);
    }
}

interior s32
_octeti_typi (
    s32 typus)
{
    commutatio (typus)
    {
    casus MEDULLA_TYPUS_I8:
    casus MEDULLA_TYPUS_S8:
        redde I;
    casus MEDULLA_TYPUS_I16:
    casus MEDULLA_TYPUS_S16:
        redde II;
    casus MEDULLA_TYPUS_I32:
    casus MEDULLA_TYPUS_S32:
    casus MEDULLA_TYPUS_F32:
        redde IV;
    ordinarius:
        redde VIII;
    }
}

/* copia a (finis), b (fons), c (magnitudo): memmove in linea, per
 * octetos - superpositio in utramque partem recta. x0-x2 et x16
 * libera sunt; nulla vocatio (temporaria manent). */
interior vacuum
_copiam_emittere (
                    Compilatio* k,
    constans MedullaInstructio* ins)
{
    s32 nota_finis    = codificator_a64_notam_creare(k->c);
    s32 nota_retro    = codificator_a64_notam_creare(k->c);
    s32 nota_ante     = codificator_a64_notam_creare(k->c);
    s32 nota_retro_c  = codificator_a64_notam_creare(k->c);
    s32 r;

    r = _fons(k, &ins->a, LXIV, 0);
    _registrum_movere(k, LXIV, 0, r);
    r = _fons(k, &ins->b, LXIV, I);
    _registrum_movere(k, LXIV, I, r);
    r = _fons(k, &ins->c, LXIV, II);
    _registrum_movere(k, LXIV, II, r);
    _saltum_localem_emittere(k, CODIFICATOR_A64_CBZ, LXIV, II,
        CODIFICATOR_A64_AL, nota_finis);
    /* finis > fons: a cauda retro (fons non obruitur) */
    _a64(k, CODIFICATOR_A64_SUBS_REG, LXIV, R_NULLUM, 0, I, 0, 0);
    _saltum_localem_emittere(k, CODIFICATOR_A64_B_COND, LXIV, 0,
        CODIFICATOR_A64_HI, nota_retro);
    codificator_a64_notam_ponere(k->c, nota_ante);
    _a64(k, CODIFICATOR_A64_LDR_IMM, I, R_OPERIS_A, I, 0, 0, 0);
    _a64(k, CODIFICATOR_A64_STR_IMM, I, R_OPERIS_A, 0, 0, 0, 0);
    _a64(k, CODIFICATOR_A64_ADD_IMM, LXIV, I, I, 0, I, 0);
    _a64(k, CODIFICATOR_A64_ADD_IMM, LXIV, 0, 0, 0, I, 0);
    _a64(k, CODIFICATOR_A64_SUB_IMM, LXIV, II, II, 0, I, 0);
    _saltum_localem_emittere(k, CODIFICATOR_A64_CBNZ, LXIV, II,
        CODIFICATOR_A64_AL, nota_ante);
    _saltum_localem_emittere(k, CODIFICATOR_A64_B, LXIV, 0,
        CODIFICATOR_A64_AL, nota_finis);
    codificator_a64_notam_ponere(k->c, nota_retro);
    _a64(k, CODIFICATOR_A64_ADD_REG, LXIV, 0, 0, II, 0, 0);
    _a64(k, CODIFICATOR_A64_ADD_REG, LXIV, I, I, II, 0, 0);
    codificator_a64_notam_ponere(k->c, nota_retro_c);
    _a64(k, CODIFICATOR_A64_SUB_IMM, LXIV, 0, 0, 0, I, 0);
    _a64(k, CODIFICATOR_A64_SUB_IMM, LXIV, I, I, 0, I, 0);
    _a64(k, CODIFICATOR_A64_LDR_IMM, I, R_OPERIS_A, I, 0, 0, 0);
    _a64(k, CODIFICATOR_A64_STR_IMM, I, R_OPERIS_A, 0, 0, 0, 0);
    _a64(k, CODIFICATOR_A64_SUB_IMM, LXIV, II, II, 0, I, 0);
    _saltum_localem_emittere(k, CODIFICATOR_A64_CBNZ, LXIV, II,
        CODIFICATOR_A64_AL, nota_retro_c);
    codificator_a64_notam_ponere(k->c, nota_finis);
}

interior vacuum
_epilogum_emittere (
    Compilatio* k)
{
    s32 locus = k->numerus_loculorum;
    s32 i;

    per (i = ZEPHYRUM; i < SERVATA_NUMERUS; i++)
    {
        si (k->servata_usa[i])
        {
            _a64(k, CODIFICATOR_A64_LDR_IMM, VIII, SERVATA_PRIMUM + i,
                R_SP, 0, k->exitus_magnitudo + (s64)locus * VIII, 0);
            locus++;
        }
    }
    per (i = ZEPHYRUM; i < FLUITANTIA_SERVATA; i++)
    {
        si (k->servata_f_usa[i])
        {
            _a64(k, CODIFICATOR_A64_LDR_FP_IMM, VIII,
                FLUITANTIA_SERVATA_PRIMUM + i, R_SP, 0,
                k->exitus_magnitudo + (s64)locus * VIII, 0);
            locus++;
        }
    }
    /* mov sp,x29; ldp x29,x30,[sp],#16; ret */
    _a64(k, CODIFICATOR_A64_ADD_IMM, LXIV, R_SP, R_FP, 0, 0, 0);
    _a64(k, CODIFICATOR_A64_LDP, VIII, R_FP, R_SP, R_LR, (s64)XVI,
        CODIFICATOR_A64_POST);
    _a64(k, CODIFICATOR_A64_RET, LXIV, 0, R_LR, 0, 0, 0);
}

/* operatio binaria rd = a OP b per formam registrorum */
interior vacuum
_binariam_emittere (
                    Compilatio* k,
    constans MedullaInstructio* ins,
                           s32  forma)
{
    s32 lat  = _latitudo(ins->typus);
    s32 ra   = _fons(k, &ins->a, lat, R_OPERIS_A);
    s32 rb   = _fons(k, &ins->b, lat, R_OPERIS_B);
    s32 rd   = _destinatio(k, ins->destinatio);

    si (forma == CODIFICATOR_A64_MADD)
    {
        CodificatorA64Instructio i;

        si (k->fractum)
        {
            redde;
        }
        memset(&i, ZEPHYRUM, magnitudo(i));
        i.forma     = CODIFICATOR_A64_MADD;
        i.latitudo  = lat;
        i.rd        = rd;
        i.rn        = ra;
        i.rm        = rb;
        i.ra        = R_NULLUM;
        si (!codificator_a64_emittere(k->c, &i))
        {
            _compilationem_recusare(k,
                "dorsum: instructio non codificabilis");
        }
    }
    alioquin
    {
        _a64(k, forma, lat, rd, ra, rb, 0, 0);
    }
    _destinationem_condere(k, ins->destinatio, rd);
}

/* conditio A64 comparationis medullae per signum typi */
interior s32
_conditio_comparationis (
    s32 op,
    s32 typus)
{
    b32 signata = typus == MEDULLA_TYPUS_S32
        || typus == MEDULLA_TYPUS_S64;

    commutatio (op)
    {
    casus MEDULLA_OP_AEQUALIS:
        redde CODIFICATOR_A64_EQ;
    casus MEDULLA_OP_INAEQUALIS:
        redde CODIFICATOR_A64_NE;
    casus MEDULLA_OP_MINOR:
        redde signata ? CODIFICATOR_A64_LT : CODIFICATOR_A64_LO;
    casus MEDULLA_OP_MINOR_AEQUALIS:
        redde signata ? CODIFICATOR_A64_LE : CODIFICATOR_A64_LS;
    casus MEDULLA_OP_MAIOR:
        redde signata ? CODIFICATOR_A64_GT : CODIFICATOR_A64_HI;
    ordinarius:   /* MAIOR_AEQUALIS */
        redde signata ? CODIFICATOR_A64_GE : CODIFICATOR_A64_HS;
    }
}

/* comparatio in ramum sequentem plicatur si fructus eius in eo ramo
 * SOLO legitur: intervallum registri = [definitio, usus rami] */
interior b32
_comparatio_plicanda (
                    Compilatio* k,
    constans MedullaInstructio* ins,
    constans MedullaInstructio* sequens)
{
    i32 initium;
    i32 finis;

    si (   sequens == NIHIL || sequens->op != MEDULLA_OP_RAMUS
        || sequens->a.genus != MEDULLA_OPERANDUM_REGISTRUM
        || sequens->a.datum.index != ins->destinatio
        || !medulla_fluxus_intervallum(k->fluxus, ins->destinatio,
               &initium, &finis))
    {
        redde FALSUM;
    }
    redde initium == k->index_dorsi * II + I
        && finis == (k->index_dorsi + I) * II;
}

/* saltus (b, b.cond, cbnz) ad notam blocci */
interior vacuum
_saltum_emittere (
    Compilatio* k,
           s32  forma,
           s32  latitudo,
           s32  locellus,
           s32  conditio,
           s32  bloccus)
{
    CodificatorA64Instructio i;

    si (k->fractum)
    {
        redde;
    }
    si (   bloccus < ZEPHYRUM
        || bloccus >= (s32)officina_xar_numerus(k->functio->blocci))
    {
        _compilationem_recusare(k, "dorsum: saltus ad bloccum insanum");
        redde;
    }
    memset(&i, ZEPHYRUM, magnitudo(i));
    i.forma     = forma;
    i.latitudo  = latitudo;
    i.rd        = locellus;
    i.conditio  = conditio;
    si (!codificator_a64_saltum_emittere(k->c, &i, k->notae[bloccus]))
    {
        _compilationem_recusare(k,
            "dorsum: saltus non codificabilis");
    }
}

/* valorem in ra ad figuram typi in rd aptat: signata angusta signo in
 * XXXII bitos extensa, insignata angusta zephyro, XXXII per formam W
 * (pars superior zephyra), LXIV integra */
interior vacuum
_latitudinem_aptare (
    Compilatio* k,
           s32  typus,
           s32  rd,
           s32  ra)
{
    commutatio (typus)
    {
    casus MEDULLA_TYPUS_S8:
        _a64(k, CODIFICATOR_A64_SBFM, XXXII, rd, ra, 0, 0, VII);
        frange;
    casus MEDULLA_TYPUS_S16:
        _a64(k, CODIFICATOR_A64_SBFM, XXXII, rd, ra, 0, 0, XV);
        frange;
    casus MEDULLA_TYPUS_I8:
        _a64(k, CODIFICATOR_A64_UBFM, XXXII, rd, ra, 0, 0, VII);
        frange;
    casus MEDULLA_TYPUS_I16:
        _a64(k, CODIFICATOR_A64_UBFM, XXXII, rd, ra, 0, 0, XV);
        frange;
    casus MEDULLA_TYPUS_I32:
    casus MEDULLA_TYPUS_S32:
        _a64(k, CODIFICATOR_A64_ORR_REG, XXXII, rd, R_NULLUM, ra, 0, 0);
        frange;
    ordinarius:
        _a64(k, CODIFICATOR_A64_ORR_REG, LXIV, rd, R_NULLUM, ra, 0, 0);
        frange;
    }
}

/* stipes halitus: officina_effugium_salire(codex, pc, fp) - numquam
 * redit. pc = inscriptio stipitis ipsius (adr), intra codicem
 * instructionis medullae currentis: mappa pc eam invenit. x0-x2 et
 * x16 libera sunt (argumenta in prologo iam mota). */
interior vacuum
_stipitem_emittere (
    Compilatio* k,
           s32  genus,
           s32  index)
{
    vacuum (*salire)(s64, memoriae_index, memoriae_index)
        = officina_effugium_salire;
    memoriae_index inscriptio;
               s64 codex = (s64)(((i64)genus << XXXII)
                   | ((i64)index & (i64)0xFFFFFFFF));

    memcpy(&inscriptio, &salire, magnitudo(inscriptio));
    _constantem_ponere(k, codex, LXIV, 0);
    _a64(k, CODIFICATOR_A64_ADR, LXIV, I, 0, 0, 0, 0);
    _registrum_movere(k, LXIV, II, R_FP);
    _constantem_ponere(k, (s64)inscriptio, LXIV, R_OPERIS_A);
    _a64(k, CODIFICATOR_A64_BLR, LXIV, 0, R_OPERIS_A, 0, 0, 0);
}

/* saltus ad notam localem (non blocci) */
interior vacuum
_saltum_localem_emittere (
    Compilatio* k,
           s32  forma,
           s32  latitudo,
           s32  locellus,
           s32  conditio,
           s32  nota)
{
    CodificatorA64Instructio i;

    si (k->fractum)
    {
        redde;
    }
    memset(&i, ZEPHYRUM, magnitudo(i));
    i.forma     = forma;
    i.latitudo  = latitudo;
    i.rd        = locellus;
    i.conditio  = conditio;
    si (!codificator_a64_saltum_emittere(k->c, &i, nota))
    {
        _compilationem_recusare(k,
            "dorsum: saltus non codificabilis");
    }
}

/* divisio et residuum integra: probationes ANTE divisionem (sdiv
 * A64 numquam ruit, minimum / -1 tacite involvit) - divisor
 * zephyrus; signata: minimum TYPI / -1 (lex machinulae) */
interior vacuum
_divisionem_emittere (
                    Compilatio* k,
    constans MedullaInstructio* ins)
{
    s32 lat      = _latitudo(ins->typus);
    b32 signata  = ins->typus == MEDULLA_TYPUS_S32
        || ins->typus == MEDULLA_TYPUS_S64;
    s32 ra                 = _fons(k, &ins->a, lat, R_OPERIS_A);
    s32 rb                 = _fons(k, &ins->b, lat, R_OPERIS_B);
    s32 rd                 = _destinatio(k, ins->destinatio);
    s32 nota_non_zephyrus  = codificator_a64_notam_creare(k->c);
    CodificatorA64Instructio i;

    _saltum_localem_emittere(k, CODIFICATOR_A64_CBNZ, lat, rb,
        CODIFICATOR_A64_AL, nota_non_zephyrus);
    _stipitem_emittere(k, DORSUM_SALTUS_DIVISIO_ZEPHYRUM, ZEPHYRUM);
    codificator_a64_notam_ponere(k->c, nota_non_zephyrus);
    si (signata)
    {
        s32 nota_tuta = codificator_a64_notam_creare(k->c);

        /* x0 = -1; cmp rb, x0; b.ne tuta (latitudine typi: formae W
         * partem superiorem neglegunt) */
        _a64(k, CODIFICATOR_A64_MOVN, lat, 0, 0, 0, 0, 0);
        _a64(k, CODIFICATOR_A64_SUBS_REG, lat, R_NULLUM, rb, 0, 0, 0);
        _saltum_localem_emittere(k, CODIFICATOR_A64_B_COND, LXIV, 0,
            CODIFICATOR_A64_NE, nota_tuta);
        /* x0 = minimum typi; cmp ra, x0; b.ne tuta */
        _a64(k, CODIFICATOR_A64_MOVZ, lat, 0, 0, 0, (s64)0x8000,
            (lat == LXIV) ? XLVIII : XVI);
        _a64(k, CODIFICATOR_A64_SUBS_REG, lat, R_NULLUM, ra, 0, 0, 0);
        _saltum_localem_emittere(k, CODIFICATOR_A64_B_COND, LXIV, 0,
            CODIFICATOR_A64_NE, nota_tuta);
        _stipitem_emittere(k, DORSUM_SALTUS_DIVISIO_SUPERFLUXUS,
            ZEPHYRUM);
        codificator_a64_notam_ponere(k->c, nota_tuta);
    }
    si (ins->op == MEDULLA_OP_DIVIDERE)
    {
        _a64(k, signata ? CODIFICATOR_A64_SDIV : CODIFICATOR_A64_UDIV,
            lat, rd, ra, rb, 0, 0);
    }
    alioquin
    {
        /* quotiens in x0; residuum = a - quotiens * b (msub) */
        _a64(k, signata ? CODIFICATOR_A64_SDIV : CODIFICATOR_A64_UDIV,
            lat, 0, ra, rb, 0, 0);
        si (!k->fractum)
        {
            memset(&i, ZEPHYRUM, magnitudo(i));
            i.forma     = CODIFICATOR_A64_MSUB;
            i.latitudo  = lat;
            i.rd        = rd;
            i.rn        = 0;
            i.rm        = rb;
            i.ra        = ra;
            si (!codificator_a64_emittere(k->c, &i))
            {
                _compilationem_recusare(k,
                    "dorsum: instructio non codificabilis");
            }
        }
    }
    _destinationem_condere(k, ins->destinatio, rd);
}

/* vocatio aedificati cum statu per machinula_pons_nativus(index,
 * argumenta, numerus, pc, fp). Argumenta ut verba canonica LXIV in
 * aream pontis tabulati scribuntur, ut machinula ea aedificatis
 * praebet: signata signo extensa, insignata zephyro, immediatum
 * fluitans figura bitorum (f32 in dimidio inferiore), aggregatum
 * inscriptione sua. */
interior vacuum
_pontem_emittere (
                    Compilatio* k,
    constans MedullaInstructio* ins,
                           s32  aedificatum)
{
    s64 (*pons)(s64, constans i64*, s64, memoriae_index, memoriae_index)
        = machinula_pons_nativus;
    memoriae_index inscriptio;
               s32 j;

    memcpy(&inscriptio, &pons, magnitudo(inscriptio));
    per (j = ZEPHYRUM; j < ins->extra_numerus; j++)
    {
        constans MedullaTypusLiminis* limen = _limen_argumenti(k, ins,
            j);
        constans MedullaOperandum* operandum = officina_xar_obtinere(
            k->functio->operanda, (i32)(ins->extra_index + j));
        s32 typus = (limen != NIHIL) ? limen->typus
            : MEDULLA_TYPUS_S64;

        si (operandum->genus == MEDULLA_OPERANDUM_IMMEDIATUM_F)
        {
            unio { f64 f; i64 v; } lata;
            unio { f32 f; i32 v; } angusta;

            lata.f     = operandum->datum.immediatum_f;
            angusta.f  = (f32)operandum->datum.immediatum_f;
            _constantem_ponere(k, (typus == MEDULLA_TYPUS_F32)
                ? (s64)(i64)angusta.v : (s64)lata.v, LXIV,
                R_OPERIS_A);
        }
        alioquin si (operandum->genus == MEDULLA_OPERANDUM_IMMEDIATUM)
        {
            _constantem_ponere(k, _canonicum_typi(
                operandum->datum.immediatum, typus), LXIV, R_OPERIS_A);
        }
        alioquin si (_typus_fluitans(typus))
        {
            /* registrum fluitans: figura bitorum (fmov w, s partem
             * superiorem zephyrat - verbum canonicum f32) */
            s32 r = _fons_fluitans(k, operandum, typus, F_OPERIS_A);

            _a64(k, CODIFICATOR_A64_FMOV_GEN, _latitudo(typus),
                R_OPERIS_A, r, 0, 0, I);
        }
        alioquin
        {
            s32 r = _fons(k, operandum, _latitudo(typus), R_OPERIS_A);

            commutatio (typus)
            {
            casus MEDULLA_TYPUS_S8:
                _a64(k, CODIFICATOR_A64_SBFM, LXIV, R_OPERIS_A, r, 0, 0,
                    VII);
                frange;
            casus MEDULLA_TYPUS_S16:
                _a64(k, CODIFICATOR_A64_SBFM, LXIV, R_OPERIS_A, r, 0, 0,
                    XV);
                frange;
            casus MEDULLA_TYPUS_S32:
                _a64(k, CODIFICATOR_A64_SBFM, LXIV, R_OPERIS_A, r, 0, 0,
                    XXXI);
                frange;
            casus MEDULLA_TYPUS_I8:
            casus MEDULLA_TYPUS_I16:
            casus MEDULLA_TYPUS_I32:
                _latitudinem_aptare(k, typus, R_OPERIS_A, r);
                frange;
            ordinarius:
                _registrum_movere(k, LXIV, R_OPERIS_A, r);
                frange;
            }
        }
        _a64(k, CODIFICATOR_A64_STR_IMM, VIII, R_OPERIS_A, R_SP, 0,
            k->pons_basis + (s64)j * VIII, 0);
    }
    /* x0 = aedificatum; x1 = verba; x2 = numerus; x3 = pc (hic);
     * x4 = fp */
    _constantem_ponere(k, (s64)aedificatum, LXIV, 0);
    _inscriptionem_tabulati(k, k->pons_basis, I);
    _constantem_ponere(k, (s64)ins->extra_numerus, LXIV, II);
    _a64(k, CODIFICATOR_A64_ADR, LXIV, III, 0, 0, 0, 0);
    _registrum_movere(k, LXIV, IV, R_FP);
    _constantem_ponere(k, (s64)inscriptio, LXIV, R_OPERIS_A);
    _a64(k, CODIFICATOR_A64_BLR, LXIV, 0, R_OPERIS_A, 0, 0, 0);
    si (ins->destinatio >= ZEPHYRUM && _typus_fluitans(ins->typus))
    {
        /* fructus fluitans pontis: figura bitorum in x0 */
        s32 rd = _destinatio_fluitans(k, ins->destinatio);

        _a64(k, CODIFICATOR_A64_FMOV_GEN, _latitudo(ins->typus), rd, 0,
            0, 0, 0);
        _destinationem_fluitantem_condere(k, ins->destinatio, rd);
    }
    alioquin si (ins->destinatio >= ZEPHYRUM)
    {
        s32 rd = _destinatio(k, ins->destinatio);

        /* fructus pontis verbum canonicum: figura typi vocationis */
        _latitudinem_aptare(k, ins->typus, rd, 0);
        _destinationem_condere(k, ins->destinatio, rd);
    }
}

/* rd = octeti (I - VIII) ab [basis + offset], EXACTE: nullus octetus
 * ultra aggregatum legitur. operis = registrum liberum (rd != basis).
 */
interior vacuum
_verbum_exactum_legere (
    Compilatio* k,
           s32  rd,
           s32  basis,
           s64  offset,
           s32  octeti,
           s32  operis)
{
    s32 situs   = ZEPHYRUM;
    b32 primum  = VERUM;
    s32 pars;

    per (pars = VIII; pars >= I; pars /= II)
    {
        si (octeti - situs < pars)
        {
            perge;
        }
        si (primum)
        {
            _a64(k, CODIFICATOR_A64_LDR_IMM, pars, rd, basis, 0,
                offset + situs, 0);
            primum = FALSUM;
        }
        alioquin
        {
            _a64(k, CODIFICATOR_A64_LDR_IMM, pars, operis, basis, 0,
                offset + situs, 0);
            _a64(k, CODIFICATOR_A64_ORR_REG, LXIV, rd, rd, operis, 0,
                situs * VIII);
        }
        situs += pars;
    }
}

/* octetos (I - VIII) infimos rs in [basis + offset] scribit, EXACTE
 * (vicini aggregati non tanguntur); rs destruitur */
interior vacuum
_verbum_exactum_scribere (
    Compilatio* k,
           s32  rs,
           s32  basis,
           s64  offset,
           s32  octeti)
{
    s32 situs = ZEPHYRUM;
    s32 pars;

    per (pars = VIII; pars >= I; pars /= II)
    {
        si (octeti - situs < pars)
        {
            perge;
        }
        _a64(k, CODIFICATOR_A64_STR_IMM, pars, rs, basis, 0,
            offset + situs, 0);
        situs += pars;
        si (situs < octeti)
        {
            /* lsr rs, rs, #(pars * 8) */
            _a64(k, CODIFICATOR_A64_UBFM, LXIV, rs, rs, 0,
                (s64)pars * VIII, LXIII);
        }
    }
}

/* argumenta vocationis nativae in sedes AAPCS64 ponit. Reddit sedem
 * %reditus in registris redeuntis (x0:x1 aut d0 - d3; inscriptio
 * finis in verbo primo areae pontis servata - registrum eius
 * vocationem non necessario transit); octeti zephyrus = nullus. */
interior LimenSedes
_argumenta_emittere (
                    Compilatio* k,
    constans MedullaInstructio* ins)
{
    LimenCursor cursor;
     LimenSedes reditus;
            s32 transitus;
            s32 j;

    memset(&reditus, ZEPHYRUM, magnitudo(reditus));
    /* transitus 0: stiva exiens ([sp + offset]) - PRIMUM, dum x0-x7
     * adhuc libera; transitus 1: registra (sedes numquam in x0-x8:
     * nullus ordo motuum servandus) */
    per (transitus = ZEPHYRUM; transitus < II; transitus++)
    {
        memset(&cursor, ZEPHYRUM, magnitudo(cursor));
        per (j = ZEPHYRUM; j < ins->extra_numerus; j++)
        {
            constans MedullaTypusLiminis* limen = _limen_argumenti(k,
                ins, j);
            constans MedullaOperandum* operandum = officina_xar_obtinere(
                k->functio->operanda, (i32)(ins->extra_index + j));
            LimenSedes s;
                   s32 r;
                   s32 v;

            si (limen == NIHIL)
            {
                _compilationem_recusare(k,
                    "dorsum: argumentum sine typo");
                redde reditus;
            }
            s = _limen_collocare(&cursor, limen);
            si ((s.genus == LIMEN_STIVA) != (transitus == ZEPHYRUM))
            {
                perge;
            }
            commutatio (s.genus)
            {
            casus LIMEN_STIVA:
                si (s.membra > ZEPHYRUM)
                {
                    /* HFA in stivam: membratim, octetos EXACTE */
                    s32 mag_membri = _octeti_typi(s.typus_membri);

                    r = _fons(k, operandum, LXIV, R_OPERIS_A);
                    per (v = ZEPHYRUM; v < s.membra; v++)
                    {
                        _a64(k, CODIFICATOR_A64_LDR_FP_IMM, mag_membri,
                            F_OPERIS_A, r, 0, (s64)v * mag_membri, 0);
                        _a64(k, CODIFICATOR_A64_STR_FP_IMM, mag_membri,
                            F_OPERIS_A, R_SP, 0,
                            s.offset + (s64)v * mag_membri, 0);
                    }
                    frange;
                }
                si (s.octeti > ZEPHYRUM)
                {
                    r = _fons(k, operandum, LXIV, R_OPERIS_A);
                    per (v = ZEPHYRUM; v * VIII < s.octeti; v++)
                    {
                        _verbum_exactum_legere(k, R_OPERIS_B, r,
                            (s64)v * VIII,
                            (s.octeti - v * VIII < VIII)
                                ? s.octeti - v * VIII : VIII, 0);
                        _a64(k, CODIFICATOR_A64_STR_IMM, VIII,
                            R_OPERIS_B, R_SP, 0,
                            s.offset + (s64)v * VIII, 0);
                    }
                    frange;
                }
                si (_typus_fluitans(s.typus))
                {
                    r = _fons_fluitans(k, operandum, s.typus,
                        F_OPERIS_A);
                    _a64(k, CODIFICATOR_A64_STR_FP_IMM,
                        _octeti_typi(s.typus), r, R_SP, 0, s.offset, 0);
                    frange;
                }
                r = _fons(k, operandum, _latitudo(s.typus),
                    R_OPERIS_A);
                _a64(k, CODIFICATOR_A64_STR_IMM, _octeti_typi(s.typus),
                    r, R_SP, 0, s.offset, 0);
                frange;
            casus LIMEN_FLUITANS:
                si (s.membra > ZEPHYRUM)
                {
                    /* HFA: membra ex copia vocantis in d continua */
                    s32 mag_membri = _octeti_typi(s.typus_membri);

                    r = _fons(k, operandum, LXIV, R_OPERIS_A);
                    per (v = ZEPHYRUM; v < s.membra; v++)
                    {
                        _a64(k, CODIFICATOR_A64_LDR_FP_IMM, mag_membri,
                            s.index_x + v, r, 0, (s64)v * mag_membri,
                            0);
                    }
                    frange;
                }
                /* d[index]: sedes numquam in d0-d7 */
                r = _fons_fluitans(k, operandum, s.typus, s.index_x);
                si (r != s.index_x)
                {
                    _a64(k, CODIFICATOR_A64_FMOV_REG,
                        _latitudo(s.typus), s.index_x, r, 0, 0, 0);
                }
                frange;
            casus LIMEN_REGISTRUM:
                si (s.octeti > ZEPHYRUM)
                {
                    r = _fons(k, operandum, LXIV, R_OPERIS_A);
                    per (v = ZEPHYRUM; v * VIII < s.octeti; v++)
                    {
                        _verbum_exactum_legere(k, s.index_x + v, r,
                            (s64)v * VIII,
                            (s.octeti - v * VIII < VIII)
                                ? s.octeti - v * VIII : VIII,
                            R_OPERIS_B);
                    }
                    frange;
                }
                r = _fons(k, operandum, _latitudo(s.typus),
                    s.index_x);
                _registrum_movere(k, LXIV, s.index_x, r);
                frange;
            casus LIMEN_X_OCTO:
                r = _fons(k, operandum, LXIV, VIII);
                _registrum_movere(k, LXIV, VIII, r);
                frange;
            ordinarius:     /* LIMEN_NULLUM */
                r = _fons(k, operandum, LXIV, R_OPERIS_A);
                _a64(k, CODIFICATOR_A64_STR_IMM, VIII, r, R_SP, 0,
                    k->pons_basis, 0);
                reditus = s;
                frange;
            }
        }
    }
    redde reditus;
}

/* post vocationem: x0:x1 (HFA: d0 - d3 membratim) in locum %reditus
 * vocantis, octetos EXACTE */
interior vacuum
_reditum_parvum_condere (
             Compilatio* k,
    constans LimenSedes* reditus)
{
    s32 octeti = reditus->octeti;

    si (octeti <= ZEPHYRUM)
    {
        redde;
    }
    _a64(k, CODIFICATOR_A64_LDR_IMM, VIII, R_OPERIS_A, R_SP, 0,
        k->pons_basis, 0);
    si (reditus->membra > ZEPHYRUM)
    {
        s32 mag_membri = _octeti_typi(reditus->typus_membri);
        s32 v;

        per (v = ZEPHYRUM; v < reditus->membra; v++)
        {
            _a64(k, CODIFICATOR_A64_STR_FP_IMM, mag_membri, v,
                R_OPERIS_A, 0, (s64)v * mag_membri, 0);
        }
        redde;
    }
    _verbum_exactum_scribere(k, 0, R_OPERIS_A, 0,
        (octeti < VIII) ? octeti : VIII);
    si (octeti > VIII)
    {
        _verbum_exactum_scribere(k, I, R_OPERIS_A, VIII, octeti - VIII);
    }
}

/* post vocationem: x0 aut d0 in destinationem (latitudo typi
 * vocationis) */
interior vacuum
_fructum_vocationis_condere (
                    Compilatio* k,
    constans MedullaInstructio* ins)
{
    si (ins->destinatio < ZEPHYRUM)
    {
        redde;
    }
    si (_typus_fluitans(ins->typus))
    {
        s32 rd = _destinatio_fluitans(k, ins->destinatio);

        _a64(k, CODIFICATOR_A64_FMOV_REG, _latitudo(ins->typus), rd, 0,
            0, 0, 0);
        _destinationem_fluitantem_condere(k, ins->destinatio, rd);
    }
    alioquin
    {
        s32 rd = _destinatio(k, ins->destinatio);

        _a64(k, CODIFICATOR_A64_ORR_REG, _latitudo(ins->typus), rd,
            R_NULLUM, 0, 0, 0);
        _destinationem_condere(k, ins->destinatio, rd);
    }
}

/* post cmp/fcmp: fructus in ramum sequentem plicatur (vexilla
 * manent) aut per cset in registrum integrum scribitur */
interior vacuum
_fructum_comparationis_emittere (
                    Compilatio* k,
    constans MedullaInstructio* ins,
    constans MedullaInstructio* sequens,
                           s32  conditio)
{
    CodificatorA64Instructio i;
                         s32 rd;

    si (_comparatio_plicanda(k, ins, sequens))
    {
        k->conditio_plicata = conditio;
        redde;
    }
    rd = _destinatio(k, ins->destinatio);
    /* cset rd, conditio = csinc rd, zr, zr, !conditio */
    memset(&i, ZEPHYRUM, magnitudo(i));
    i.forma     = CODIFICATOR_A64_CSINC;
    i.latitudo  = XXXII;
    i.rd        = rd;
    i.rn        = R_NULLUM;
    i.rm        = R_NULLUM;
    i.conditio  = conditio ^ I;
    si (!k->fractum && !codificator_a64_emittere(k->c, &i))
    {
        _compilationem_recusare(k,
            "dorsum: instructio non codificabilis");
    }
    _destinationem_condere(k, ins->destinatio, rd);
}

/* instructiones fluitantes (T9); VERUM = emissa. Comparationes
 * ORDINATAE (lex C): cum NaN ==, <, <=, >, >= falsae, != vera -
 * post fcmp: MI (<), LS (<=), GT, GE, EQ, NE. */
interior b32
_fluitantem_emittere (
                    Compilatio* k,
    constans MedullaInstructio* ins,
    constans MedullaInstructio* sequens)
{
    s32 typus  = ins->typus;
    s32 lat    = _latitudo(typus);

    commutatio (ins->op)
    {
    casus MEDULLA_OP_MOVERE:
    {
        s32 rd;

        si (!_typus_fluitans(typus))
        {
            redde FALSUM;
        }
        rd = _destinatio_fluitans(k, ins->destinatio);
        si (ins->a.genus == MEDULLA_OPERANDUM_IMMEDIATUM_F)
        {
            _constantem_fluitantem_ponere(k,
                ins->a.datum.immediatum_f, typus, rd);
        }
        alioquin
        {
            s32 ra = _fons_fluitans(k, &ins->a, typus, F_OPERIS_A);

            si (ra != rd)
            {
                _a64(k, CODIFICATOR_A64_FMOV_REG, lat, rd, ra, 0, 0, 0);
            }
        }
        _destinationem_fluitantem_condere(k, ins->destinatio, rd);
        redde VERUM;
    }
    casus MEDULLA_OP_ADDERE:
    casus MEDULLA_OP_SUBTRAHERE:
    casus MEDULLA_OP_MULTIPLICARE:
    casus MEDULLA_OP_DIVIDERE:
    {
        s32 ra;
        s32 rb;
        s32 rd;

        si (!_typus_fluitans(typus))
        {
            redde FALSUM;
        }
        ra = _fons_fluitans(k, &ins->a, typus, F_OPERIS_A);
        rb = _fons_fluitans(k, &ins->b, typus, F_OPERIS_B);
        rd = _destinatio_fluitans(k, ins->destinatio);
        _a64(k, (ins->op == MEDULLA_OP_ADDERE) ? CODIFICATOR_A64_FADD
            : (ins->op == MEDULLA_OP_SUBTRAHERE) ? CODIFICATOR_A64_FSUB
            : (ins->op
                == MEDULLA_OP_MULTIPLICARE) ? CODIFICATOR_A64_FMUL
            : CODIFICATOR_A64_FDIV, lat, rd, ra, rb, 0, 0);
        _destinationem_fluitantem_condere(k, ins->destinatio, rd);
        redde VERUM;
    }
    casus MEDULLA_OP_NEGARE:
    {
        s32 ra;
        s32 rd;

        si (!_typus_fluitans(typus))
        {
            redde FALSUM;
        }
        ra = _fons_fluitans(k, &ins->a, typus, F_OPERIS_A);
        rd = _destinatio_fluitans(k, ins->destinatio);
        _a64(k, CODIFICATOR_A64_FNEG, lat, rd, ra, 0, 0, 0);
        _destinationem_fluitantem_condere(k, ins->destinatio, rd);
        redde VERUM;
    }
    casus MEDULLA_OP_AEQUALIS:
    casus MEDULLA_OP_INAEQUALIS:
    casus MEDULLA_OP_MINOR:
    casus MEDULLA_OP_MINOR_AEQUALIS:
    casus MEDULLA_OP_MAIOR:
    casus MEDULLA_OP_MAIOR_AEQUALIS:
    {
        s32 ra;
        s32 rb;

        si (!_typus_fluitans(typus))
        {
            redde FALSUM;
        }
        ra = _fons_fluitans(k, &ins->a, typus, F_OPERIS_A);
        rb = _fons_fluitans(k, &ins->b, typus, F_OPERIS_B);
        _a64(k, CODIFICATOR_A64_FCMP, lat, 0, ra, rb, 0, 0);
        _fructum_comparationis_emittere(k, ins, sequens,
            (ins->op == MEDULLA_OP_AEQUALIS) ? CODIFICATOR_A64_EQ
            : (ins->op == MEDULLA_OP_INAEQUALIS) ? CODIFICATOR_A64_NE
            : (ins->op == MEDULLA_OP_MINOR) ? CODIFICATOR_A64_MI
            : (ins->op
                == MEDULLA_OP_MINOR_AEQUALIS) ? CODIFICATOR_A64_LS
            : (ins->op == MEDULLA_OP_MAIOR) ? CODIFICATOR_A64_GT
            : CODIFICATOR_A64_GE);
        redde VERUM;
    }
    casus MEDULLA_OP_FLUITARE:
    {
        /* integer (canonicus sub typo fontis) -> f32/f64 rotundatione
         * UNA (lex C); angusta prius extenduntur */
        s32 fons_typus  = ins->typus;
        b32 signatus_est = fons_typus >= MEDULLA_TYPUS_S8
            && fons_typus <= MEDULLA_TYPUS_S64;
        s32 lat_fontis  = (   fons_typus == MEDULLA_TYPUS_I64
                           || fons_typus == MEDULLA_TYPUS_S64)
            ? LXIV : XXXII;
        s32 ra = _fons(k, &ins->a, lat_fontis, R_OPERIS_A);
        s32 rd = _destinatio_fluitans(k, ins->destinatio);

        si (_octeti_typi(fons_typus) < IV)
        {
            _a64(k, signatus_est ? CODIFICATOR_A64_SBFM
                : CODIFICATOR_A64_UBFM, XXXII, R_OPERIS_A, ra, 0, 0,
                _octeti_typi(fons_typus) * VIII - I);
            ra = R_OPERIS_A;
        }
        _a64(k, signatus_est ? CODIFICATOR_A64_SCVTF
            : CODIFICATOR_A64_UCVTF, lat_fontis, rd, ra, 0, 0,
            _latitudo(ins->typus_secundus));
        _destinationem_fluitantem_condere(k, ins->destinatio, rd);
        redde VERUM;
    }
    casus MEDULLA_OP_INTEGRARE:
    {
        /* versus zephyrum in LXIV (signatum aut insignatum per typum
         * finis), deinde ad typum finis amputatum - ut machinula.
         * Extra fines et NaN: A64 saturat (C: indefinitum). */
        s32 finis_typus = ins->typus_secundus;
        b32 signatus_est = finis_typus >= MEDULLA_TYPUS_S8
            && finis_typus <= MEDULLA_TYPUS_S64;
        s32 ra = _fons_fluitans(k, &ins->a, typus, F_OPERIS_A);
        s32 rd = _destinatio(k, ins->destinatio);

        _a64(k, signatus_est ? CODIFICATOR_A64_FCVTZS
            : CODIFICATOR_A64_FCVTZU, LXIV, R_OPERIS_A, ra, 0, 0, lat);
        _latitudinem_aptare(k, finis_typus, rd, R_OPERIS_A);
        _destinationem_condere(k, ins->destinatio, rd);
        redde VERUM;
    }
    casus MEDULLA_OP_DILATARE:
    casus MEDULLA_OP_ARTARE:
    {
        s32 ra = _fons_fluitans(k, &ins->a, typus, F_OPERIS_A);
        s32 rd = _destinatio_fluitans(k, ins->destinatio);

        _a64(k, CODIFICATOR_A64_FCVT,
            _latitudo(ins->typus_secundus), rd, ra, 0, 0, 0);
        _destinationem_fluitantem_condere(k, ins->destinatio, rd);
        redde VERUM;
    }
    casus MEDULLA_OP_LEGERE:
    {
        s32 ra;
        s32 rd;

        si (!_typus_fluitans(typus))
        {
            redde FALSUM;
        }
        ra = _fons(k, &ins->a, LXIV, R_OPERIS_A);
        rd = _destinatio_fluitans(k, ins->destinatio);
        _a64(k, CODIFICATOR_A64_LDR_FP_IMM, lat / VIII, rd, ra, 0, 0,
            0);
        _destinationem_fluitantem_condere(k, ins->destinatio, rd);
        redde VERUM;
    }
    casus MEDULLA_OP_SCRIBERE:
    {
        s32 ra;
        s32 rb;

        si (!_typus_fluitans(typus))
        {
            redde FALSUM;
        }
        rb = _fons_fluitans(k, &ins->b, typus, F_OPERIS_A);
        ra = _fons(k, &ins->a, LXIV, R_OPERIS_A);
        _a64(k, CODIFICATOR_A64_STR_FP_IMM, lat / VIII, rb, ra, 0, 0,
            0);
        redde VERUM;
    }
    ordinarius:
        redde FALSUM;
    }
}

/* sequens = instructio proxima in blocco (NIHIL ultima) */
interior vacuum
_instructionem_emittere (
                    Compilatio* k,
    constans MedullaInstructio* ins,
    constans MedullaInstructio* sequens)
{
    s32 lat = _latitudo(ins->typus);

    si (_fluitantem_emittere(k, ins, sequens))
    {
        redde;
    }

    commutatio (ins->op)
    {
    casus MEDULLA_OP_MOVERE:
    {
        s32 rd = _destinatio(k, ins->destinatio);

        si (ins->a.genus == MEDULLA_OPERANDUM_IMMEDIATUM)
        {
            /* verbum canonicum plenum (ut machinula): tutum sub
             * omni latitudine */
            _constantem_ponere(k, _canonicum_typi(
                ins->a.datum.immediatum, ins->typus), LXIV, rd);
        }
        alioquin
        {
            s32 ra = _fons(k, &ins->a, lat, R_OPERIS_A);

            _latitudinem_aptare(k, ins->typus, rd, ra);
        }
        _destinationem_condere(k, ins->destinatio, rd);
        frange;
    }
    casus MEDULLA_OP_LEGERE:
    {
        /* onus typatum: signata signo in LXIV extensa (verbum
         * canonicum plenum), insignata zephyro */
        s32 ra      = _fons(k, &ins->a, LXIV, R_OPERIS_A);
        s32 rd      = _destinatio(k, ins->destinatio);
        s32 octeti  = _octeti_typi(ins->typus);

        si (_typus_signatus_angustus(ins->typus))
        {
            _a64(k, CODIFICATOR_A64_LDRS_IMM, octeti, rd, ra, 0, 0, 0);
        }
        alioquin
        {
            _a64(k, CODIFICATOR_A64_LDR_IMM, octeti, rd, ra, 0, 0, 0);
        }
        _destinationem_condere(k, ins->destinatio, rd);
        frange;
    }
    casus MEDULLA_OP_SCRIBERE:
    {
        s32 ra = _fons(k, &ins->a, LXIV, R_OPERIS_A);
        s32 rb = _fons(k, &ins->b, lat, R_OPERIS_B);

        _a64(k, CODIFICATOR_A64_STR_IMM, _octeti_typi(ins->typus), rb,
            ra, 0, 0, 0);
        frange;
    }
    casus MEDULLA_OP_ARCA:
    {
        s32 rd      = _destinatio(k, ins->destinatio);
        s32 offset  = (k->mappa_numerus > ZEPHYRUM)
            ? k->arcae_offset[k->mappa_index[k->mappa_numerus - I]]
            : -I;

        si (offset < ZEPHYRUM)
        {
            _compilationem_recusare(k, "dorsum: arca sine locello");
            frange;
        }
        _inscriptionem_tabulati(k, k->arcae_basis + (s64)offset, rd);
        _destinationem_condere(k, ins->destinatio, rd);
        frange;
    }
    casus MEDULLA_OP_LOCUS:
    {
        /* inscriptio sedis symboli (datum aut descriptor functionis)
         * ut constans - regio machinulae non movetur */
        s32 globale = conexio_symbolum_globale(k->d->conexio,
            k->modulus_index, ins->a.datum.index);
        s32 rd = _destinatio(k, ins->destinatio);

        si (globale < ZEPHYRUM)
        {
            _compilationem_recusare(k, "dorsum: locus sine symbolo");
            frange;
        }
        _constantem_ponere(k, (s64)(memoriae_index)
            conexio_symbolum_obtinere(k->d->conexio, globale)->sedes,
            LXIV, rd);
        _destinationem_condere(k, ins->destinatio, rd);
        frange;
    }
    casus MEDULLA_OP_COPIA:
        _copiam_emittere(k, ins);
        frange;
    casus MEDULLA_OP_AMPUTARE:
    {
        s32 ra = _fons(k, &ins->a, lat, R_OPERIS_A);
        s32 rd = _destinatio(k, ins->destinatio);

        _latitudinem_aptare(k, ins->typus_secundus, rd, ra);
        _destinationem_condere(k, ins->destinatio, rd);
        frange;
    }
    casus MEDULLA_OP_EXTENDERE:
    {
        /* verbum canonicum FONTIS in LXIV (signum a fonte) */
        s32 ra = _fons(k, &ins->a, lat, R_OPERIS_A);
        s32 rd = _destinatio(k, ins->destinatio);

        commutatio (ins->typus)
        {
        casus MEDULLA_TYPUS_S8:
            _a64(k, CODIFICATOR_A64_SBFM, LXIV, rd, ra, 0, 0, VII);
            frange;
        casus MEDULLA_TYPUS_S16:
            _a64(k, CODIFICATOR_A64_SBFM, LXIV, rd, ra, 0, 0, XV);
            frange;
        casus MEDULLA_TYPUS_S32:
            _a64(k, CODIFICATOR_A64_SBFM, LXIV, rd, ra, 0, 0, XXXI);
            frange;
        ordinarius:
            _latitudinem_aptare(k, ins->typus, rd, ra);
            frange;
        }
        _destinationem_condere(k, ins->destinatio, rd);
        frange;
    }
    casus MEDULLA_OP_VOCARE:
    {
                   s32 vocatus = _vocatum_resolvere(k, ins);
            LimenSedes reditus;
        memoriae_index inscriptio;

        si (vocatus == -I)
        {
            frange;
        }
        si (   vocatus <= -X
            && !_aedificatum_directum(k, ins,
                   AEDIFICATUM_VOCATI(vocatus)))
        {
            _pontem_emittere(k, ins, AEDIFICATUM_VOCATI(vocatus));
            frange;
        }
        reditus = _argumenta_emittere(k, ins);
        si (vocatus == VOCATUS_INDIRECTUS)
        {
            /* descriptor {signum, index}: NATIVUM -> index est
             * introitus; aliter halitus nominatus (limes C9 in
             * exsecutione) */
            s32 nota_nativa  = codificator_a64_notam_creare(k->c);
            s32 rf           = _fons(k, &ins->a, LXIV, R_OPERIS_A);

            _a64(k, CODIFICATOR_A64_LDR_IMM, VIII, R_OPERIS_B, rf, 0, 0,
                0);
            _a64(k, CODIFICATOR_A64_SUBS_IMM, LXIV, R_NULLUM,
                R_OPERIS_B, 0, (s64)CONEXIO_SIGNUM_NATIVUM, 0);
            _saltum_localem_emittere(k, CODIFICATOR_A64_B_COND, LXIV,
                0, CODIFICATOR_A64_EQ, nota_nativa);
            _stipitem_emittere(k, DORSUM_SALTUS_INDIRECTA, ZEPHYRUM);
            codificator_a64_notam_ponere(k->c, nota_nativa);
            rf = _fons(k, &ins->a, LXIV, R_OPERIS_A);
            _a64(k, CODIFICATOR_A64_LDR_IMM, VIII, R_OPERIS_A, rf, 0,
                VIII, 0);
            _a64(k, CODIFICATOR_A64_BLR, LXIV, 0, R_OPERIS_A, 0, 0, 0);
            _reditum_parvum_condere(k, &reditus);
            _fructum_vocationis_condere(k, ins);
            frange;
        }
        /* vocatus: se ipsam (introitus futurus = cursor areae) aut
         * iam locatam (clausura ante emissionem compilata) */
        si (vocatus < ZEPHYRUM)
        {
            /* aedificatum purum: functio libc ipsa */
            inscriptio = (memoriae_index)
                machinula_aedificatum_inscriptio(
                    AEDIFICATUM_VOCATI(vocatus));
        }
        alioquin si (vocatus == k->functio_index)
        {
            inscriptio = (memoriae_index)memoria_exsecutabilis_basis(
                k->d->area) + k->d->cursor;
        }
        alioquin
        {
            inscriptio = (memoriae_index)
                k->d->functiones[vocatus].introitus;
        }
        si (inscriptio == ZEPHYRUM)
        {
            _compilationem_recusare(k, "dorsum: vocatus sine introitu");
            frange;
        }
        _constantem_ponere(k, (s64)inscriptio, LXIV, R_OPERIS_A);
        _a64(k, CODIFICATOR_A64_BLR, LXIV, 0, R_OPERIS_A, 0, 0, 0);
        _reditum_parvum_condere(k, &reditus);
        _fructum_vocationis_condere(k, ins);
        frange;
    }
    casus MEDULLA_OP_ADDERE:
    casus MEDULLA_OP_SUBTRAHERE:
    {
        b32 additio = ins->op == MEDULLA_OP_ADDERE;

        /* immediatum XII bitorum in b: forma immediata */
        si (   ins->b.genus            == MEDULLA_OPERANDUM_IMMEDIATUM
            && ins->b.datum.immediatum >= ZEPHYRUM
            && ins->b.datum.immediatum < (s64)4096)
        {
            s32 ra = _fons(k, &ins->a, lat, R_OPERIS_A);
            s32 rd = _destinatio(k, ins->destinatio);

            _a64(k, additio ? CODIFICATOR_A64_ADD_IMM
                : CODIFICATOR_A64_SUB_IMM, lat, rd, ra, 0,
                ins->b.datum.immediatum, 0);
            _destinationem_condere(k, ins->destinatio, rd);
        }
        alioquin
        {
            _binariam_emittere(k, ins, additio
                ? CODIFICATOR_A64_ADD_REG : CODIFICATOR_A64_SUB_REG);
        }
        frange;
    }
    casus MEDULLA_OP_MULTIPLICARE:
        _binariam_emittere(k, ins, CODIFICATOR_A64_MADD);
        frange;
    casus MEDULLA_OP_DIVIDERE:
    casus MEDULLA_OP_RESIDUUM:
        _divisionem_emittere(k, ins);
        frange;
    casus MEDULLA_OP_SISTERE:
        _stipitem_emittere(k, DORSUM_SALTUS_SISTERE,
            ins->a.datum.index);
        frange;
    casus MEDULLA_OP_ET:
        _binariam_emittere(k, ins, CODIFICATOR_A64_AND_REG);
        frange;
    casus MEDULLA_OP_VEL:
        _binariam_emittere(k, ins, CODIFICATOR_A64_ORR_REG);
        frange;
    casus MEDULLA_OP_AUT:
        _binariam_emittere(k, ins, CODIFICATOR_A64_EOR_REG);
        frange;
    casus MEDULLA_OP_SINISTRORSUM:
        _binariam_emittere(k, ins, CODIFICATOR_A64_LSLV);
        frange;
    casus MEDULLA_OP_DEXTRORSUM:
        _binariam_emittere(k, ins,
            (ins->typus == MEDULLA_TYPUS_S32
                || ins->typus == MEDULLA_TYPUS_S64)
            ? CODIFICATOR_A64_ASRV : CODIFICATOR_A64_LSRV);
        frange;
    casus MEDULLA_OP_NEGARE:
    casus MEDULLA_OP_COMPLEMENTUM:
    {
        s32 ra = _fons(k, &ins->a, lat, R_OPERIS_A);
        s32 rd = _destinatio(k, ins->destinatio);

        /* neg: sub rd, zr, ra; mvn: orn rd, zr, ra */
        _a64(k, (ins->op == MEDULLA_OP_NEGARE)
            ? CODIFICATOR_A64_SUB_REG : CODIFICATOR_A64_ORN_REG,
            lat, rd, R_NULLUM, ra, 0, 0);
        _destinationem_condere(k, ins->destinatio, rd);
        frange;
    }
    casus MEDULLA_OP_AEQUALIS:
    casus MEDULLA_OP_INAEQUALIS:
    casus MEDULLA_OP_MINOR:
    casus MEDULLA_OP_MINOR_AEQUALIS:
    casus MEDULLA_OP_MAIOR:
    casus MEDULLA_OP_MAIOR_AEQUALIS:
    {
        s32 conditio  = _conditio_comparationis(ins->op, ins->typus);
        s32 ra        = _fons(k, &ins->a, lat, R_OPERIS_A);

        /* cmp ra, b (subs zr, ra, b) */
        si (   ins->b.genus            == MEDULLA_OPERANDUM_IMMEDIATUM
            && ins->b.datum.immediatum >= ZEPHYRUM
            && ins->b.datum.immediatum < (s64)4096)
        {
            _a64(k, CODIFICATOR_A64_SUBS_IMM, lat, R_NULLUM, ra, 0,
                ins->b.datum.immediatum, 0);
        }
        alioquin
        {
            s32 rb = _fons(k, &ins->b, lat, R_OPERIS_B);

            _a64(k, CODIFICATOR_A64_SUBS_REG, lat, R_NULLUM, ra, rb,
                0, 0);
        }
        _fructum_comparationis_emittere(k, ins, sequens, conditio);
        frange;
    }
    casus MEDULLA_OP_SALIRE:
        si (ins->a.datum.index != k->bloccus_sequens)
        {
            _saltum_emittere(k, CODIFICATOR_A64_B, LXIV, 0,
                CODIFICATOR_A64_AL, ins->a.datum.index);
        }
        frange;
    casus MEDULLA_OP_RAMUS:
        /* a = conditio; b = @verum; c = @falsum */
        si (k->conditio_plicata >= ZEPHYRUM)
        {
            _saltum_emittere(k, CODIFICATOR_A64_B_COND, LXIV, 0,
                k->conditio_plicata, ins->b.datum.index);
            k->conditio_plicata = -I;
        }
        alioquin
        {
            /* verbum totum probatur (machinula: non-zephyrum LXIV) */
            s32 ra = _fons(k, &ins->a, LXIV, R_OPERIS_A);

            _saltum_emittere(k, CODIFICATOR_A64_CBNZ, LXIV, ra,
                CODIFICATOR_A64_AL, ins->b.datum.index);
        }
        si (ins->c.datum.index != k->bloccus_sequens)
        {
            _saltum_emittere(k, CODIFICATOR_A64_B, LXIV, 0,
                CODIFICATOR_A64_AL, ins->c.datum.index);
        }
        frange;
    casus MEDULLA_OP_REDDE:
    {
        s32 typus = k->functio->typus_reditus;

        si (   ins->a.genus != MEDULLA_OPERANDUM_NIHIL
            && _typus_fluitans(typus))
        {
            /* reditus fluitans in d0 (f32: s0) */
            s32 ra = _fons_fluitans(k, &ins->a, typus, 0);

            si (ra != ZEPHYRUM)
            {
                _a64(k, CODIFICATOR_A64_FMOV_REG, _latitudo(typus), 0,
                    ra, 0, 0, 0);
            }
        }
        alioquin si (ins->a.genus != MEDULLA_OPERANDUM_NIHIL)
        {
            s32 lat_reditus = _latitudo(typus);
            s32 ra = _fons(k, &ins->a, lat_reditus, R_OPERIS_A);

            _a64(k, CODIFICATOR_A64_ORR_REG, lat_reditus, 0, R_NULLUM,
                ra,
                0, 0);
            /* reditus angusti a vocato extenduntur */
            si (typus == MEDULLA_TYPUS_S8)
            {
                _a64(k, CODIFICATOR_A64_SBFM, XXXII, 0, 0, 0, 0, VII);
            }
            alioquin si (typus == MEDULLA_TYPUS_S16)
            {
                _a64(k, CODIFICATOR_A64_SBFM, XXXII, 0, 0, 0, 0, XV);
            }
            alioquin si (typus == MEDULLA_TYPUS_I8)
            {
                _a64(k, CODIFICATOR_A64_UBFM, XXXII, 0, 0, 0, 0, VII);
            }
            alioquin si (typus == MEDULLA_TYPUS_I16)
            {
                _a64(k, CODIFICATOR_A64_UBFM, XXXII, 0, 0, 0, 0, XV);
            }
        }
        si (   k->reditus_octeti > ZEPHYRUM
            && k->reditus_membra > ZEPHYRUM)
        {
            /* %reditus HFA: locellus -> d0 - d3 membratim */
            s32 mag_membri = _octeti_typi(k->reditus_typus_membri);
            s32 v;

            _inscriptionem_tabulati(k, k->arcae_basis + k->reditus_arca,
                R_OPERIS_A);
            per (v = ZEPHYRUM; v < k->reditus_membra; v++)
            {
                _a64(k, CODIFICATOR_A64_LDR_FP_IMM, mag_membri, v,
                    R_OPERIS_A, 0, (s64)v * mag_membri, 0);
            }
        }
        alioquin si (k->reditus_octeti > ZEPHYRUM)
        {
            /* %reditus parvus: locellus -> x0:x1 */
            _inscriptionem_tabulati(k, k->arcae_basis + k->reditus_arca,
                R_OPERIS_A);
            _a64(k, CODIFICATOR_A64_LDR_IMM, VIII, 0, R_OPERIS_A, 0, 0,
                0);
            si (k->reditus_octeti > VIII)
            {
                _a64(k, CODIFICATOR_A64_LDR_IMM, VIII, I, R_OPERIS_A, 0,
                    VIII, 0);
            }
        }
        _epilogum_emittere(k);
        frange;
    }
    ordinarius:
        _operationem_recusare(k, ins->op);
        frange;
    }
}

interior vacuum
_corpus_emittere (
    Compilatio* k)
{
    constans MedullaFunctio* f = k->functio;
               constans s32* ordo;
                        s32  numerus_ordinis = ZEPHYRUM;
                        s32  o;
                        i32  j;

    ordo = medulla_fluxus_ordo(k->fluxus, &numerus_ordinis);
    per (o = ZEPHYRUM; o < numerus_ordinis && !k->fractum; o++)
    {
        constans MedullaBloccus* bloccus = officina_xar_obtinere(f->blocci,
            (i32)ordo[o]);

        codificator_a64_notam_ponere(k->c, k->notae[ordo[o]]);
        k->bloccus_sequens = (o + I < numerus_ordinis)
            ? ordo[o + I] : -I;
        per (j = ZEPHYRUM; j < (i32)officina_xar_numerus(bloccus->instructiones)
             && !k->fractum; j++)
        {
            k->mappa_offset[k->mappa_numerus] =
                codificator_a64_numerus(k->c) * IV;
            k->mappa_index[k->mappa_numerus] =
                k->basis_plana[ordo[o]] + j;
            k->mappa_numerus++;
            _instructionem_emittere(k, officina_xar_obtinere(
                bloccus->instructiones, j),
                (j + I < (i32)officina_xar_numerus(bloccus->instructiones))
                    ? officina_xar_obtinere(bloccus->instructiones, j + I)
                    : NIHIL);
            k->index_dorsi++;
        }
    }
}


/* ==================================================
 * IV. Functio tota: probatio -> allocatio -> emissio -> area
 * ================================================== */

interior b32
_functionem_compilare (
    OfficinaDorsum* d,
               s32  functio_index,
            OfficinaChorda* causa_out);

/* clausura: vocatae directae ante emissionem compilantur (introitus
 * earum in 'bl' vocantis intrant). Vocata recusata aut in opere
 * (recursio mutua) -> vocans recusatur nominans eam. */
interior vacuum
_clausuram_compilare (
    Compilatio* k)
{
    constans MedullaFunctio* f = k->functio;
                        i32  b;
                        i32  j;

    per (b = ZEPHYRUM; b < (i32)officina_xar_numerus(f->blocci) && !k->fractum;
         b++)
    {
        constans MedullaBloccus* bloccus = officina_xar_obtinere(f->blocci, b);

        si (!medulla_fluxus_attingibilis(k->fluxus, (s32)b))
        {
            perge;
        }
        per (j = ZEPHYRUM; j < (i32)officina_xar_numerus(bloccus->instructiones)
             && !k->fractum; j++)
        {
            constans MedullaInstructio* ins = officina_xar_obtinere(
                bloccus->instructiones, j);
                                   s32 vocatus;
                                OfficinaChorda causa_vocatae;

            si (ins->op != MEDULLA_OP_VOCARE)
            {
                perge;
            }
            vocatus = _vocatum_resolvere(k, ins);
            si (   vocatus < ZEPHYRUM || vocatus == k->functio_index
                || k->d->functiones[vocatus].introitus != NIHIL)
            {
                perge;
            }
            causa_vocatae.datum    = NIHIL;
            causa_vocatae.mensura  = ZEPHYRUM;
            si (   k->d->functiones[vocatus].in_opere
                || !_functionem_compilare(k->d, vocatus,
                       &causa_vocatae))
            {
                constans ConexioFunctioNexa* nexa =
                    conexio_functionem_obtinere(k->d->conexio,
                        (s64)vocatus);
                character nuntius[CXXVIII];

                sprintf(nuntius, "vocat $%.*s interpretatum",
                    (nexa->functio->titulus.mensura < LXXX)
                        ? (int)nexa->functio->titulus.mensura : LXXX,
                    (constans character*)
                        nexa->functio->titulus.datum);
                _compilationem_recusare(k, nuntius);
            }
        }
    }
}

interior b32
_functionem_compilare_intus (
    OfficinaDorsum* d,
               s32  functio_index,
            OfficinaChorda* causa_out)
{
    constans ConexioFunctioNexa* nexa = conexio_functionem_obtinere(
        d->conexio, (s64)functio_index);
                  DorsumFunctio* df = &d->functiones[functio_index];
                     Compilatio  k;
                            i32  numerus_bloccorum;
                            i32  numerus_instructionum = ZEPHYRUM;
                            i32  b;
                 memoriae_index  octeti;
                             i8* basis;

    memset(&k, ZEPHYRUM, magnitudo(k));
    k.d = d;
    k.piscina = d->piscina;
    k.functio = nexa->functio;
    k.causa_out = causa_out;
    k.conditio_plicata = -I;
    k.bloccus_sequens = -I;
    k.functio_index = functio_index;
    k.modulus_index = nexa->modulus_index;
    k.fluxus = medulla_fluxus_computare(d->piscina, k.functio);
    si (k.fluxus == NIHIL)
    {
        _compilationem_recusare(&k, "dorsum: functio sine bloccis");
        redde FALSUM;
    }
    numerus_bloccorum      = (i32)officina_xar_numerus(k.functio->blocci);
    k.numerus_registrorum  = (s32)officina_xar_numerus(k.functio->registra);
    k.sedes = officina_piscina_allocare(d->piscina, (memoriae_index)
        (k.numerus_registrorum + I) * magnitudo(s32));
    k.notae = officina_piscina_allocare(d->piscina, (memoriae_index)
        (numerus_bloccorum + I) * magnitudo(s32));
    k.basis_plana = officina_piscina_allocare(d->piscina, (memoriae_index)
        (numerus_bloccorum + I) * magnitudo(i32));
    k.c = codificator_a64_creare(d->piscina);
    si (   k.sedes       == NIHIL || k.notae == NIHIL
        || k.basis_plana == NIHIL || k.c == NIHIL)
    {
        _compilationem_recusare(&k, "dorsum: memoria deest");
        redde FALSUM;
    }
    /* index planus: ambulatio canonica (pactum officina_medulla.h) */
    per (b = ZEPHYRUM; b < numerus_bloccorum; b++)
    {
        constans MedullaBloccus* bloccus = officina_xar_obtinere(
            k.functio->blocci, b);

        k.basis_plana[b]  = numerus_instructionum;
        k.notae[b]        = codificator_a64_notam_creare(k.c);
        numerus_instructionum += (i32)officina_xar_numerus(
            bloccus->instructiones);
    }
    k.mappa_offset = officina_piscina_allocare(d->piscina, (memoriae_index)
        (numerus_instructionum + I) * magnitudo(i32));
    k.mappa_index = officina_piscina_allocare(d->piscina, (memoriae_index)
        (numerus_instructionum + I) * magnitudo(i32));
    si (k.mappa_offset == NIHIL || k.mappa_index == NIHIL)
    {
        _compilationem_recusare(&k, "dorsum: memoria deest");
        redde FALSUM;
    }

    k.numerus_instructionum = numerus_instructionum;
    _functionem_probare(&k);
    si (!k.fractum)
    {
        _arcas_tabulati_disponere(&k);
    }
    si (!k.fractum)
    {
        _clausuram_compilare(&k);
    }
    si (!k.fractum)
    {
        _registra_allocare(&k);
    }
    si (!k.fractum)
    {
        _prologum_emittere(&k);
        _corpus_emittere(&k);
    }
    si (!k.fractum && !codificator_a64_finire(k.c, causa_out))
    {
        k.fractum = VERUM;
    }
    si (k.fractum)
    {
        redde FALSUM;
    }

    octeti = (memoriae_index)codificator_a64_numerus(k.c) * IV;
    si (d->cursor + octeti > memoria_exsecutabilis_mensura(d->area))
    {
        _compilationem_recusare(&k, "dorsum: area codicis plena");
        redde FALSUM;
    }
    basis = (i8*)memoria_exsecutabilis_basis(d->area) + d->cursor;
    memoria_exsecutabilis_aperire(d->area);
    memcpy(basis, codificator_a64_verba(k.c), octeti);
    si (!memoria_exsecutabilis_sigillare(d->area, d->cursor, octeti))
    {
        _compilationem_recusare(&k, "dorsum: codex sigillari nequit");
        redde FALSUM;
    }
    df->introitus = basis;
    df->initium = d->cursor;
    df->finis = d->cursor + octeti;
    df->mappa_offset = k.mappa_offset;
    df->mappa_index = k.mappa_index;
    df->mappa_numerus = k.mappa_numerus;
    d->cursor = (d->cursor + octeti + XV) & ~(memoriae_index)XV;
    redde VERUM;
}

interior b32
_functionem_compilare (
    OfficinaDorsum* d,
               s32  functio_index,
            OfficinaChorda* causa_out)
{
    b32 bene;

    d->functiones[functio_index].in_opere = VERUM;
    bene = _functionem_compilare_intus(d, functio_index, causa_out);
    d->functiones[functio_index].in_opere = FALSUM;
    redde bene;
}


/* ==================================================
 * Superficies
 * ================================================== */

OfficinaDorsum*
officina_dorsum_creare (
                 OfficinaPiscina* piscina,
        constans Conexio* conexio,
    MemoriaExsecutabilis* area)
{
    OfficinaDorsum* d;
               i32  numerus;
               i32  g;

    si (piscina == NIHIL || conexio == NIHIL || area == NIHIL)
    {
        redde NIHIL;
    }
    d = officina_piscina_allocare(piscina, magnitudo(OfficinaDorsum));
    si (d == NIHIL)
    {
        redde NIHIL;
    }
    numerus = conexio_numerus_functionum(conexio);
    memset(d, ZEPHYRUM, magnitudo(OfficinaDorsum));
    d->piscina  = piscina;
    d->conexio  = conexio;
    d->area     = area;
    d->cursor   = (memoriae_index)OFFICINA_DORSUM_INITIUM;
    d->numerus  = numerus;
    d->functiones = officina_piscina_allocare(piscina, (memoriae_index)
        (numerus + I) * magnitudo(DorsumFunctio));
    si (d->functiones == NIHIL)
    {
        redde NIHIL;
    }
    memset(d->functiones, ZEPHYRUM, (memoriae_index)(numerus + I)
        * magnitudo(DorsumFunctio));
    /* symbola functionum interpretatarum -> index conexionis */
    d->numerus_symbolorum = conexio_numerus_symbolorum(conexio);
    d->functio_symboli = officina_piscina_allocare(piscina, (memoriae_index)
        (d->numerus_symbolorum + I) * magnitudo(s32));
    si (d->functio_symboli == NIHIL)
    {
        redde NIHIL;
    }
    per (g = ZEPHYRUM; g < d->numerus_symbolorum; g++)
    {
        constans ConexioSymbolum* symbolum = conexio_symbolum_obtinere(
            conexio, (s32)g);
        constans ConexioDescriptor* descriptor = symbolum->sedes;

        d->functio_symboli[g] = -I;
        si (   symbolum->genus    == CONEXIO_SYMBOLUM_FUNCTIO
            && descriptor         != NIHIL
            && descriptor->signum == CONEXIO_SIGNUM_INTERPRETATUM
            && descriptor->index  >= ZEPHYRUM
            && descriptor->index < (s64)numerus)
        {
            d->functio_symboli[g] = (s32)descriptor->index;
        }
    }
    redde d;
}

b32
officina_dorsum_compilare (
    OfficinaDorsum* d,
               s32  functio_index,
            OfficinaChorda* causa_out)
{
    si (causa_out != NIHIL)
    {
        causa_out->datum    = NIHIL;
        causa_out->mensura  = ZEPHYRUM;
    }
    si (   d                  == NIHIL || functio_index < ZEPHYRUM
        || (i32)functio_index >= d->numerus)
    {
        redde FALSUM;
    }
    si (d->functiones[functio_index].introitus != NIHIL)
    {
        redde VERUM;
    }
    redde _functionem_compilare(d, functio_index, causa_out);
}

vacuum*
officina_dorsum_introitus (
    constans OfficinaDorsum* d,
                        s32  functio_index)
{
    si (   d                  == NIHIL || functio_index < ZEPHYRUM
        || (i32)functio_index >= d->numerus)
    {
        redde NIHIL;
    }
    redde d->functiones[functio_index].introitus;
}

b32
officina_dorsum_positio (
    constans OfficinaDorsum* d,
             memoriae_index  pc,
                        s32* functio_index_out,
                        i32* instructio_out)
{
    memoriae_index basis;
    memoriae_index offset;
               i32 f;

    si (d == NIHIL)
    {
        redde FALSUM;
    }
    basis = (memoriae_index)memoria_exsecutabilis_basis(d->area);
    si (pc < basis)
    {
        redde FALSUM;
    }
    offset = pc - basis;
    per (f = ZEPHYRUM; f < d->numerus; f++)
    {
        constans DorsumFunctio* df = &d->functiones[f];
                           i32  imum;
                           i32  summum;
                           i32  intra;

        si (   df->introitus == NIHIL || offset < df->initium
            || offset >= df->finis || df->mappa_numerus == ZEPHYRUM)
        {
            perge;
        }
        intra = (i32)(offset - df->initium);
        si (intra < df->mappa_offset[ZEPHYRUM])
        {
            /* prologus: instructio prima (vitium stivae exhaustae
             * ibi cadit) */
            si (functio_index_out != NIHIL)
            {
                *functio_index_out = (s32)f;
            }
            si (instructio_out != NIHIL)
            {
                *instructio_out = df->mappa_index[ZEPHYRUM];
            }
            redde VERUM;
        }
        /* maximum offset <= intra (mappa crescens) */
        imum    = ZEPHYRUM;
        summum  = df->mappa_numerus - I;
        dum (imum < summum)
        {
            i32 medium = imum + (summum - imum + I) / II;

            si (df->mappa_offset[medium] <= intra)
            {
                imum = medium;
            }
            alioquin
            {
                summum = medium - I;
            }
        }
        si (functio_index_out != NIHIL)
        {
            *functio_index_out = (s32)f;
        }
        si (instructio_out != NIHIL)
        {
            *instructio_out = df->mappa_index[imum];
        }
        redde VERUM;
    }
    redde FALSUM;
}

b32
officina_dorsum_ante_tabulatum (
    constans OfficinaDorsum* d,
             memoriae_index  pc)
{
    memoriae_index basis;
    memoriae_index offset;
               i32 f;

    si (d == NIHIL)
    {
        redde FALSUM;
    }
    basis = (memoriae_index)memoria_exsecutabilis_basis(d->area);
    si (pc < basis)
    {
        redde FALSUM;
    }
    offset = pc - basis;
    per (f = ZEPHYRUM; f < d->numerus; f++)
    {
        constans DorsumFunctio* df = &d->functiones[f];

        si (   df->introitus != NIHIL && offset >= df->initium
            && offset < df->finis)
        {
            redde offset - df->initium < VIII;
        }
    }
    redde FALSUM;
}
