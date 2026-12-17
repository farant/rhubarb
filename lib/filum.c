#include "postulata_posix.h"
#ifdef _WIN32
#include "systema_windows.h"   /* Sleep (sera); ANTE latina.h */
#endif
#include "filum.h"
#include "chorda_aedificator.h"
#include "lectiones.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

/* Platform-specific headers */
#ifdef _WIN32
    #include <sys/stat.h>
    #include <io.h>
    #include <fcntl.h>    /* _O_APPEND (filum_appendere_firmiter) */
    #include <sys/locking.h>   /* _locking (sera) */
    #include <direct.h>   /* _mkdir */
    #ifndef S_ISDIR
    #define S_ISDIR(modus) (((modus) & _S_IFMT) == _S_IFDIR)
    #endif
#else
    #include <sys/stat.h>
    #include <unistd.h>
    #include <dirent.h>
    #include <fcntl.h>
    #include <sys/file.h>
    #include <time.h>
#endif


/* ==================================================
 * Structura FilumLector - Internal
 * ================================================== */

structura FilumLector {
         FILUM* descriptum;
           i32  numerus_versus;
           b32  est_finis;
       Piscina* piscina;
     character  buffer[IV * MXXIV]; /* 4096 byte buffer pro legere */
};

structura FilumScriptor {
     FILUM* descriptum;
   Piscina* piscina;
};


/* ==================================================
 * Error Tracking - Thread-unsafe but simple
 * ================================================== */

hic_manens character _filum_error_buffer[CCLVI]; /* 256 bytes */
hic_manens       b32 _filum_error_est = FALSUM;

interior vacuum
_filum_error_ponere (
    constans character* message)
{
    strncpy(_filum_error_buffer, message, CCLV);
    _filum_error_buffer[CCLV]  = '\0';
    _filum_error_est           = VERUM;
}

interior vacuum
_filum_error_purgare (
    vacuum)
{
    _filum_error_est               = FALSUM;
    _filum_error_buffer[ZEPHYRUM]  = '\0';
}


/* ==================================================
 * Lectio Simplex
 * ================================================== */

chorda
filum_legere_totum (
    constans character* via,
               Piscina* piscina)
{
      structura stat st;
             FILUM* f;
    memoriae_index  mensura;
                i8* buffer;
    memoriae_index  legere_summa;
            chorda  fructus;

    si (!via || !piscina)
    {
        _filum_error_ponere("via vel piscina est NIHIL");
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    _filum_error_purgare();

    /* Invenire mensuram per stat() - velocius quam fseek/ftell */
    /* <tolera codex="CANALIS_PRAETERITUS" (>canalis ipse
     * filum_legere_totum notat ABSENS/LEGIT */
    si (stat(via, &st) != ZEPHYRUM)
    {
        lectiones_notare(LECTIO_ABSENS, via);
        _filum_error_ponere("stat fracta");
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    mensura = (memoriae_index)st.st_size;

    /* Aperire filum */
    /* <tolera codex="CANALIS_PRAETERITUS" (>canalis ipse
     * filum_legere_totum notat ABSENS/LEGIT */
    f = fopen(via, "rb");
    si (!f)
    {
        _filum_error_ponere("fopen fracta");
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    /* Allocare buffer */
    buffer = (i8*)piscina_allocare(piscina, mensura);
    si (!buffer)
    {
        fclose(f);
        _filum_error_ponere("piscina_allocare fracta");
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    /* Legere contentum */
    legere_summa = fread(buffer, I, mensura, f);
    fclose(f);

    si (legere_summa != mensura)
    {
        _filum_error_ponere("fread fracta - non omnia legere");
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    lectiones_notare(LECTIO_LEGIT, via);
    fructus.mensura  = (i32)mensura;
    fructus.datum    = buffer;
    redde fructus;
}

b32
filum_existit (
    constans character* via)
{
    FILUM* f;

    si (!via) redde FALSUM;

    /* <tolera codex="CANALIS_PRAETERITUS" (>canalis ipse
     * filum_existit notat ABSENS/EXSTAT */
    f = fopen(via, "r");
    si (!f)
    {
        lectiones_notare(LECTIO_ABSENS, via);
        redde FALSUM;
    }

    fclose(f);
    lectiones_notare(LECTIO_EXSTAT, via);
    redde VERUM;
}

memoriae_index
filum_mensura (
    constans character* via)
{
     FILUM* f;
    longus  mensura_signed;

    si (!via) redde ZEPHYRUM;

    /* <tolera codex="CANALIS_PRAETERITUS" (>canalis ipse
     * filum_mensura notat ABSENS/LEGIT */
    f = fopen(via, "rb");
    si (!f)
    {
        lectiones_notare(LECTIO_ABSENS, via);
        redde ZEPHYRUM;
    }
    /* mensura ex contentis pendet: lectio (L), non solum exstantia */
    lectiones_notare(LECTIO_LEGIT, via);

    si (fseek(f, ZEPHYRUM, SEEK_END) != ZEPHYRUM)
    {
        fclose(f);
        redde ZEPHYRUM;
    }

    mensura_signed = ftell(f);
    fclose(f);

    si (mensura_signed < ZEPHYRUM) redde ZEPHYRUM;

    redde (memoriae_index)mensura_signed;
}


/* ==================================================
 * Lectio per Lineas
 * ================================================== */

FilumLector*
filum_lector_aperire (
    constans character* via,
               Piscina* piscina)
{
    FilumLector* lector;

    si (!via || !piscina)
    {
        _filum_error_ponere("via vel piscina est NIHIL");
        redde NIHIL;
    }

    _filum_error_purgare();

    lector = (FilumLector*)piscina_allocare(piscina,
        magnitudo(FilumLector));
    si (!lector)
    {
        _filum_error_ponere("piscina_allocare fracta");
        redde NIHIL;
    }

    /* <tolera codex="CANALIS_PRAETERITUS" (>canalis ipse
     * filum_lector_aperire notat ABSENS/LEGIT */
    lector->descriptum = fopen(via, "rb");
    si (!lector->descriptum)
    {
        lectiones_notare(LECTIO_ABSENS, via);
        _filum_error_ponere("fopen fracta");
        redde NIHIL;
    }
    lectiones_notare(LECTIO_LEGIT, via);

    lector->numerus_versus  = ZEPHYRUM;
    lector->est_finis       = FALSUM;
    lector->piscina         = piscina;

    redde lector;
}

b32
filum_lector_lineam_proximam (
    FilumLector* lector,
         chorda* linea_out)
{
                 character* result;
            memoriae_index  longitudo;
                        i8* buffer_allocatus;
                       b32  habet_newline;
         ChordaAedificator* aedificator;
            memoriae_index  i;

    si (!lector || !linea_out)
    {
        redde FALSUM;
    }

    si (lector->est_finis)
    {
        linea_out->mensura  = ZEPHYRUM;
        linea_out->datum    = NIHIL;
        redde FALSUM;
    }

    /* Prima lectio */
    result = fgets(lector->buffer, IV * MXXIV, lector->descriptum);
    si (!result)
    {
        /* EOF vel error */
        lector->est_finis   = VERUM;
        linea_out->mensura  = ZEPHYRUM;
        linea_out->datum    = NIHIL;
        redde FALSUM;
    }

    lector->numerus_versus++;

    longitudo = strlen(lector->buffer);

    /* Verificare si habet newline ad finem */
    habet_newline = FALSUM;
    si (   longitudo > ZEPHYRUM

        && (lector->buffer[longitudo - I] == '\n'

        || lector->buffer[longitudo - I] == '\r'))
    {
        habet_newline = VERUM;
    }

    /* Si linea completa (habet newline VEL non implevit buffer),
	 * processare directe */
    si (habet_newline || longitudo < (IV * MXXIV - I))
    {
        /* Removere newline characteres */
        dum (   longitudo > ZEPHYRUM

             && (lector->buffer[longitudo - I] == '\n'

            || lector->buffer[longitudo - I] == '\r'))
        {
            lector->buffer[longitudo - I] = '\0';
            longitudo--;
        }

        /* Si linea vacua (longitudo == 0), redde chordam vacuam */
        si (longitudo == ZEPHYRUM)
        {
            linea_out->mensura  = ZEPHYRUM;
            linea_out->datum    = NIHIL;
            redde VERUM;
        }

        /* Allocare ex piscina */
        buffer_allocatus = (i8*)piscina_allocare(lector->piscina,
            longitudo);
        si (!buffer_allocatus)
        {
            _filum_error_ponere("piscina_allocare fracta");
            linea_out->mensura  = ZEPHYRUM;
            linea_out->datum    = NIHIL;
            redde FALSUM;
        }

        memcpy(buffer_allocatus, lector->buffer, longitudo);
        linea_out->mensura  = (i32)longitudo;
        linea_out->datum    = buffer_allocatus;

        redde VERUM;
    }

    /* Linea continuat - usare ChordaAedificator pro crescentia dynamica */
    aedificator = chorda_aedificator_creare(lector->piscina,
        IV * MXXIV * II);
    si (!aedificator)
    {
        _filum_error_ponere("chorda_aedificator_creare fracta");
        linea_out->mensura  = ZEPHYRUM;
        linea_out->datum    = NIHIL;
        redde FALSUM;
    }

    /* Appendere primum fragmentum */
    per (i = ZEPHYRUM; i < longitudo; i++)
    {
        si (!chorda_aedificator_appendere_character(aedificator,
            lector->buffer[i]))
        {
            _filum_error_ponere("chorda_aedificator_appendere fracta");
            linea_out->mensura  = ZEPHYRUM;
            linea_out->datum    = NIHIL;
            redde FALSUM;
        }
    }

    /* Legere fragmenta reliqua usque ad newline vel EOF */
    dum (VERUM)
    {
        result = fgets(lector->buffer, IV * MXXIV, lector->descriptum);
        si (!result)
        {
            /* EOF - finire lineam */
            lector->est_finis  = VERUM;
            *linea_out         = chorda_aedificator_finire(aedificator);
            redde VERUM;
        }

        longitudo = strlen(lector->buffer);

        /* Verificare newline */
        habet_newline = FALSUM;
        si (   longitudo > ZEPHYRUM

            && (lector->buffer[longitudo - I] == '\n'

            || lector->buffer[longitudo - I] == '\r'))
        {
            habet_newline = VERUM;
        }

        /* Removere newline si existit */
        dum (   longitudo > ZEPHYRUM

             && (lector->buffer[longitudo - I] == '\n'

            || lector->buffer[longitudo - I] == '\r'))
        {
            lector->buffer[longitudo - I] = '\0';
            longitudo--;
        }

        /* Appendere fragmentum */
        per (i = ZEPHYRUM; i < longitudo; i++)
        {
            si (!chorda_aedificator_appendere_character(aedificator,
                lector->buffer[i]))
            {
                _filum_error_ponere("chorda_aedificator_appendere fracta");
                linea_out->mensura  = ZEPHYRUM;
                linea_out->datum    = NIHIL;
                redde FALSUM;
            }
        }

        si (habet_newline || longitudo < (IV * MXXIV - I))
        {
            /* Linea completa */
            *linea_out = chorda_aedificator_finire(aedificator);
            redde VERUM;
        }
    }
}

i32
filum_lector_numerus_versus (
    FilumLector* lector)
{
    redde lector ? lector->numerus_versus : ZEPHYRUM;
}

b32
filum_lector_finis (
    FilumLector* lector)
{
    redde lector ? lector->est_finis : VERUM;
}

vacuum
filum_lector_claudere (
    FilumLector* lector)
{
    si (!lector) redde;

    si (lector->descriptum)
    {
        fclose(lector->descriptum);
        lector->descriptum = NIHIL;
    }

    /* Nota: FilumLector ipsa allocata ex piscina,
	 * ergo non liberatur manualiter */
}


/* ==================================================
 * FilumScriptor - Scriptio Continua
 * ================================================== */


/* ==================================================
 * FilumOctetorumLector - Lectio Binaria per Partes
 * ================================================== */

structura FilumOctetorumLector {
    FILUM* descriptum;
};

FilumOctetorumLector*
filum_octeti_aperire (
    constans character* via,
               Piscina* piscina)
{
    FilumOctetorumLector* lector;

    si (!via || !piscina)
    {
        _filum_error_ponere("via vel piscina est NIHIL");
        redde NIHIL;
    }
    _filum_error_purgare();
    lector = (FilumOctetorumLector*)piscina_allocare(piscina,
        magnitudo(FilumOctetorumLector));
    si (!lector)
    {
        _filum_error_ponere("piscina_allocare fracta");
        redde NIHIL;
    }
    /* lectiones_fopen ipsa L aut A notat */
    lector->descriptum = lectiones_fopen(via, "rb");
    si (!lector->descriptum)
    {
        _filum_error_ponere("fopen fracta");
        redde NIHIL;
    }
    redde lector;
}

s32
filum_octeti_legere (
    FilumOctetorumLector* lector,
                      i8* capsa,
                     i32  n)
{
    size_t lecta;

    si (!lector || !lector->descriptum || !capsa)
    {
        redde -I;
    }
    si (n == ZEPHYRUM)
    {
        redde ZEPHYRUM;
    }
    lecta = fread(capsa, I, (size_t)n, lector->descriptum);
    si (lecta == ZEPHYRUM && ferror(lector->descriptum))
    {
        redde -I;
    }
    redde (s32)lecta;
}

vacuum
filum_octeti_claudere (
    FilumOctetorumLector* lector)
{
    si (lector && lector->descriptum)
    {
        fclose(lector->descriptum);
        lector->descriptum = NIHIL;
    }
}

FilumScriptor*
filum_scriptor_aperire (
     constans character* via,
             FilumModus  modus,
                Piscina* piscina)
{
         FilumScriptor* scriptor;
    constans character* modus_str;

    si (!via || !piscina)
    {
        _filum_error_ponere("via vel piscina est NIHIL");
        redde NIHIL;
    }

    _filum_error_purgare();

    scriptor = (FilumScriptor*)piscina_allocare(piscina,
        magnitudo(FilumScriptor));
    si (!scriptor)
    {
        _filum_error_ponere("piscina_allocare fracta");
        redde NIHIL;
    }

    /* Determinare modus string */
    si (modus == FILUM_MODUS_APPENDERE)
    {
        modus_str = "ab";
    }
    alioquin
    {
        modus_str = "wb";
    }

    /* <tolera codex="CANALIS_PRAETERITUS" (>canalis ipse
     * filum_scriptor_aperire notat SCRIPSIT */
    scriptor->descriptum = fopen(via, modus_str);
    si (scriptor->descriptum)
    {
        lectiones_notare(LECTIO_SCRIPSIT, via);
    }
    si (!scriptor->descriptum)
    {
        _filum_error_ponere("fopen fracta");
        redde NIHIL;
    }

    scriptor->piscina = piscina;

    redde scriptor;
}

b32
filum_scriptor_scribere (
     FilumScriptor* scriptor,
            chorda  contentum)
{
    memoriae_index scriptus;

    si (!scriptor || !scriptor->descriptum)
    {
        _filum_error_ponere("scriptor invalidus");
        redde FALSUM;
    }

    si (!contentum.datum || contentum.mensura == ZEPHYRUM)
    {
        /* Nihil scribere - successus */
        redde VERUM;
    }

    _filum_error_purgare();

    scriptus = fwrite(contentum.datum, I,
        (memoriae_index)contentum.mensura,
                      scriptor->descriptum);

    si (scriptus != (memoriae_index)contentum.mensura)
    {
        _filum_error_ponere("fwrite fracta");
        redde FALSUM;
    }

    redde VERUM;
}

b32
filum_scriptor_octetos_scribere (
    FilumScriptor* scriptor,
      constans i8* octeti,
              i32  n)
{
    memoriae_index scriptus;

    si (!scriptor || !scriptor->descriptum || (n > ZEPHYRUM && !octeti))
    {
        _filum_error_ponere("scriptor invalidus");
        redde FALSUM;
    }
    si (n == ZEPHYRUM)
    {
        redde VERUM;
    }
    _filum_error_purgare();
    scriptus = fwrite(octeti, I, (memoriae_index)n,
        scriptor->descriptum);
    si (scriptus != (memoriae_index)n)
    {
        _filum_error_ponere("fwrite fracta");
        redde FALSUM;
    }
    redde VERUM;
}

b32
filum_scriptor_scribere_literis (
         FilumScriptor* scriptor,
    constans character* contentum)
{
    memoriae_index longitudo;
    memoriae_index scriptus;

    si (!scriptor || !scriptor->descriptum)
    {
        _filum_error_ponere("scriptor invalidus");
        redde FALSUM;
    }

    si (!contentum)
    {
        /* Nihil scribere - successus */
        redde VERUM;
    }

    _filum_error_purgare();

    longitudo = strlen(contentum);
    si (longitudo == ZEPHYRUM)
    {
        redde VERUM;
    }

    scriptus = fwrite(contentum, I, longitudo, scriptor->descriptum);

    si (scriptus != longitudo)
    {
        _filum_error_ponere("fwrite fracta");
        redde FALSUM;
    }

    redde VERUM;
}

b32
filum_scriptor_lineam_scribere (
         FilumScriptor* scriptor,
    constans character* linea)
{
    si (!scriptor || !scriptor->descriptum)
    {
        _filum_error_ponere("scriptor invalidus");
        redde FALSUM;
    }

    _filum_error_purgare();

    /* Scribere lineam */
    si (linea)
    {
        memoriae_index longitudo = strlen(linea);
        si (longitudo > ZEPHYRUM)
        {
            memoriae_index scriptus = fwrite(linea, I, longitudo,
                                             scriptor->descriptum);
            si (scriptus != longitudo)
            {
                _filum_error_ponere("fwrite fracta");
                redde FALSUM;
            }
        }
    }

    /* Scribere newline */
    si (fputc('\n', scriptor->descriptum) == EOF)
    {
        _filum_error_ponere("fputc fracta");
        redde FALSUM;
    }

    redde VERUM;
}

b32
filum_scriptor_sync (
    FilumScriptor* scriptor)
{
    si (!scriptor || !scriptor->descriptum)
    {
        _filum_error_ponere("scriptor invalidus");
        redde FALSUM;
    }

    _filum_error_purgare();

    si (fflush(scriptor->descriptum) != ZEPHYRUM)
    {
        _filum_error_ponere("fflush fracta");
        redde FALSUM;
    }

    redde VERUM;
}

vacuum
filum_scriptor_claudere (
    FilumScriptor* scriptor)
{
    si (!scriptor) redde;

    si (scriptor->descriptum)
    {
        fclose(scriptor->descriptum);
        scriptor->descriptum = NIHIL;
    }

    /* Nota: FilumScriptor ipsa allocata ex piscina,
	 * ergo non liberatur manualiter */
}


/* ==================================================
 * Scriptio
 * ================================================== */

b32
filum_scribere (
    constans character* via,
                chorda  contentum)
{
             FILUM* f;
    memoriae_index  scriptus;

    si (!via || !contentum.datum)
    {
        _filum_error_ponere("via vel contentum est NIHIL");
        redde FALSUM;
    }

    _filum_error_purgare();

    /* <tolera codex="CANALIS_PRAETERITUS" (>canalis ipse
     * <tolera codex="SCRIPTURA_PRAETERITA" (>canalis ipse
     * filum_scribere notat SCRIPSIT */
    f = fopen(via, "wb");
    si (f)
    {
        lectiones_notare(LECTIO_SCRIPSIT, via);
    }
    si (!f)
    {
        _filum_error_ponere("fopen pro scribere fracta");
        redde FALSUM;
    }

    scriptus = fwrite(contentum.datum, I,
        (memoriae_index)contentum.mensura, f);
    fclose(f);

    si (scriptus != (memoriae_index)contentum.mensura)
    {
        _filum_error_ponere("fwrite fracta - non omnia scripta");
        redde FALSUM;
    }

    redde VERUM;
}

b32
filum_scribere_literis (
    constans character* via,
    constans character* contentum)
{
             FILUM* f;
    memoriae_index  longitudo;
    memoriae_index  scriptus;

    si (!via || !contentum)
    {
        _filum_error_ponere("via vel contentum est NIHIL");
        redde FALSUM;
    }

    _filum_error_purgare();

    /* <tolera codex="CANALIS_PRAETERITUS" (>canalis ipse
     * <tolera codex="SCRIPTURA_PRAETERITA" (>canalis ipse
     * filum_scribere_literis notat SCRIPSIT */
    f = fopen(via, "wb");
    si (f)
    {
        lectiones_notare(LECTIO_SCRIPSIT, via);
    }
    si (!f)
    {
        _filum_error_ponere("fopen pro scribere fracta");
        redde FALSUM;
    }

    longitudo  = strlen(contentum);
    scriptus   = fwrite(contentum, I, longitudo, f);
    fclose(f);

    si (scriptus != longitudo)
    {
        _filum_error_ponere("fwrite fracta");
        redde FALSUM;
    }

    redde VERUM;
}

b32
filum_appendere (
    constans character* via,
                chorda  contentum)
{
             FILUM* f;
    memoriae_index  scriptus;

    si (!via || !contentum.datum)
    {
        _filum_error_ponere("via vel contentum est NIHIL");
        redde FALSUM;
    }

    _filum_error_purgare();

    /* <tolera codex="CANALIS_PRAETERITUS" (>canalis ipse
     * <tolera codex="SCRIPTURA_PRAETERITA" (>canalis ipse
     * filum_appendere notat SCRIPSIT */
    f = fopen(via, "ab");
    si (f)
    {
        lectiones_notare(LECTIO_SCRIPSIT, via);
    }
    si (!f)
    {
        _filum_error_ponere("fopen pro appendere fracta");
        redde FALSUM;
    }

    scriptus = fwrite(contentum.datum, I,
        (memoriae_index)contentum.mensura, f);
    fclose(f);

    si (scriptus != (memoriae_index)contentum.mensura)
    {
        _filum_error_ponere("fwrite fracta");
        redde FALSUM;
    }

    redde VERUM;
}

/* vates-plan-2 T1: write() UNUM + fsync() - annales 'append-only'
 * (rationarium vatis, index herbarii, acta optchat). fflush solum
 * (filum_scriptor_sync) discum non attingit. */
b32
filum_appendere_firmiter (
    constans character* via,
                chorda  contentum)
{
#ifdef _WIN32
    /* _write UNUM + _commit (FlushFileBuffers): idem pactum ac write +
     * fsync. _O_BINARY: nulla translatio finium linearum. */
    integer descriptor;
    integer scripta = 0;
        b32 bene;

    si (!via || (contentum.mensura > 0 && !contentum.datum))
    {
        _filum_error_ponere("via vel contentum est NIHIL");
        redde FALSUM;
    }

    _filum_error_purgare();

    /* <tolera codex="CANALIS_PRAETERITUS" (>canalis ipse
     * filum_appendere_firmiter notat SCRIPSIT */
    descriptor = _open(via, _O_WRONLY | _O_APPEND | _O_CREAT
        | _O_BINARY, _S_IREAD | _S_IWRITE);
    si (descriptor < 0)
    {
        _filum_error_ponere("open pro appendere firmiter fracta");
        redde FALSUM;
    }
    lectiones_notare(LECTIO_SCRIPSIT, via);

    si (contentum.mensura > 0)
    {
        scripta = _write(descriptor, contentum.datum,
                         (insignatus integer)contentum.mensura);
    }
    bene = (scripta == (integer)contentum.mensura);
    si (!bene)
    {
        _filum_error_ponere("write fracta - non omnia scripta");
    }
    si (bene && _commit(descriptor) != 0)
    {
        _filum_error_ponere("fsync fracta");
        bene = FALSUM;
    }
    si (_close(descriptor) != 0 && bene)
    {
        _filum_error_ponere("close fracta");
        bene = FALSUM;
    }
    redde bene;
#else
    integer descriptor;
    ssize_t scripta = 0;
        b32 bene;

    si (!via || (contentum.mensura > 0 && !contentum.datum))
    {
        _filum_error_ponere("via vel contentum est NIHIL");
        redde FALSUM;
    }

    _filum_error_purgare();

    /* <tolera codex="CANALIS_PRAETERITUS" (>canalis ipse
     * filum_appendere_firmiter notat SCRIPSIT */
    descriptor = open(via, O_WRONLY | O_APPEND | O_CREAT, 0644);
    si (descriptor < 0)
    {
        _filum_error_ponere("open pro appendere firmiter fracta");
        redde FALSUM;
    }
    lectiones_notare(LECTIO_SCRIPSIT, via);

    si (contentum.mensura > 0)
    {
        scripta = write(descriptor, contentum.datum,
                        (size_t)contentum.mensura);
    }
    bene = (scripta == (ssize_t)contentum.mensura);
    si (!bene)
    {
        _filum_error_ponere("write fracta - non omnia scripta");
    }
    si (bene && fsync(descriptor) != 0)
    {
        _filum_error_ponere("fsync fracta");
        bene = FALSUM;
    }
    si (close(descriptor) != 0 && bene)
    {
        _filum_error_ponere("close fracta");
        bene = FALSUM;
    }
    redde bene;
#endif
}

b32
filum_appendere_literis (
    constans character* via,
    constans character* contentum)
{
             FILUM* f;
    memoriae_index  longitudo;
    memoriae_index  scriptus;

    si (!via || !contentum)
    {
        _filum_error_ponere("via vel contentum est NIHIL");
        redde FALSUM;
    }

    _filum_error_purgare();

    /* <tolera codex="CANALIS_PRAETERITUS" (>canalis ipse
     * <tolera codex="SCRIPTURA_PRAETERITA" (>canalis ipse
     * filum_appendere_literis notat SCRIPSIT */
    f = fopen(via, "ab");
    si (f)
    {
        lectiones_notare(LECTIO_SCRIPSIT, via);
    }
    si (!f)
    {
        _filum_error_ponere("fopen pro appendere fracta");
        redde FALSUM;
    }

    longitudo  = strlen(contentum);
    scriptus   = fwrite(contentum, I, longitudo, f);
    fclose(f);

    si (scriptus != longitudo)
    {
        _filum_error_ponere("fwrite fracta");
        redde FALSUM;
    }

    redde VERUM;
}


/* ==================================================
 * Manipulatio Filorum
 * ================================================== */

b32
filum_delere (
    constans character* via)
{
    si (!via)
    {
        _filum_error_ponere("via est NIHIL");
        redde FALSUM;
    }

    _filum_error_purgare();

    /* <tolera codex="SCRIPTURA_PRAETERITA" (>canalis ipse
     * filum_delere notat SCRIPSIT */
    si (remove(via) != ZEPHYRUM)
    {
#ifdef _WIN32
        /* remove POSIX et directorium vacuum delet; CRT Windows
         * fila sola - directorium per _rmdir */
        si (_rmdir(via) != ZEPHYRUM)
        {
            _filum_error_ponere("remove fracta");
            redde FALSUM;
        }
#else
        _filum_error_ponere("remove fracta");
        redde FALSUM;
#endif
    }
    /* deletio = scriptura in libro (lectiones.h: 'S' scripta, deleta,
     * mota) - olim deerat: compilator obiectum temporarium legit et
     * delet, vestigium portae id 'ingressum build/ sine domino'
     * ferebat (fabrica spec 3 T6) */
    lectiones_notare(LECTIO_SCRIPSIT, via);

    redde VERUM;
}

b32
filum_arborem_delere (
    constans character* via)
{
#ifdef _WIN32
    /* Windows: idem pactum. Nexus et puncta iterationis UT IPSA
     * removentur, numquam in ea descenditur. Signum "lectioni
     * soli" ante deletionem tollitur (unlink POSIX modum plagulae
     * non curat; DeleteFile eam recusat). */
    WIN32_FIND_DATAA  datum;
              HANDLE  quaesitio;
               DWORD  attributa;
           character  plena[MAX_PATH];
           character  filius[IV * MXXIV];
               DWORD  longitudo;
             integer  n;

    si (!via || via[ZEPHYRUM] == '\0')
    {
        _filum_error_ponere("via NIHIL aut vacua");
        redde FALSUM;
    }
    _filum_error_purgare();
    attributa = GetFileAttributesA(via);
    si (attributa == INVALID_FILE_ATTRIBUTES)
    {
        DWORD causa = GetLastError();

        si (   causa == ERROR_FILE_NOT_FOUND
            || causa == ERROR_PATH_NOT_FOUND)
        {
            redde VERUM;
        }
        _filum_error_ponere("GetFileAttributes fracta");
        redde FALSUM;
    }
    /* RADIX per viam plenam resolutam ("C:\", "\", "\\"): "C:/x/.."
     * radicem quoque nominat. Resolutio fracta = recusatio. */
    longitudo = GetFullPathNameA(via, (DWORD)magnitudo(plena), plena,
                                 NIHIL);
    si (   longitudo == ZEPHYRUM || longitudo >= (DWORD)magnitudo(plena)
        || longitudo <= III)
    {
        _filum_error_ponere("via radix systematis est - non deletur");
        redde FALSUM;
    }
    lectiones_notare(LECTIO_SCRIPSIT, via);
    si (attributa & FILE_ATTRIBUTE_READONLY)
    {
        SetFileAttributesA(via,
            attributa & ~(DWORD)FILE_ATTRIBUTE_READONLY);
    }
    si (!(attributa & FILE_ATTRIBUTE_DIRECTORY))
    {
        si (!DeleteFileA(via))
        {
            _filum_error_ponere("DeleteFile fracta");
            redde FALSUM;
        }
        redde VERUM;
    }
    si (attributa & FILE_ATTRIBUTE_REPARSE_POINT)
    {
        /* nexus ad directorium: ipse, numquam destinatio */
        si (!RemoveDirectoryA(via))
        {
            _filum_error_ponere("RemoveDirectory (nexus) fracta");
            redde FALSUM;
        }
        redde VERUM;
    }
    n = snprintf(filius, magnitudo(filius), "%s/*", via);
    si (n < ZEPHYRUM || (size_t)n >= magnitudo(filius))
    {
        _filum_error_ponere("via nimis longa");
        redde FALSUM;
    }
    quaesitio = FindFirstFileA(filius, &datum);
    si (quaesitio != INVALID_HANDLE_VALUE)
    {
        fac
        {
            si (   strcmp(datum.cFileName, ".")  == ZEPHYRUM
                || strcmp(datum.cFileName, "..") == ZEPHYRUM)
            {
                perge;
            }
            n = snprintf(filius, magnitudo(filius), "%s/%s", via,
                         datum.cFileName);
            si (n < ZEPHYRUM || (size_t)n >= magnitudo(filius))
            {
                FindClose(quaesitio);
                _filum_error_ponere("via nimis longa");
                redde FALSUM;
            }
            si (!filum_arborem_delere(filius))
            {
                FindClose(quaesitio);
                redde FALSUM;
            }
        } dum (FindNextFileA(quaesitio, &datum));
        FindClose(quaesitio);
    }
    si (!RemoveDirectoryA(via))
    {
        _filum_error_ponere("RemoveDirectory fracta");
        redde FALSUM;
    }
    redde VERUM;
#else
    structura stat  st;
    structura stat  radix;
               b32 deleta;
               i32 transitus;

    si (!via || via[ZEPHYRUM] == '\0')
    {
        _filum_error_ponere("via NIHIL aut vacua");
        redde FALSUM;
    }
    _filum_error_purgare();
    /* <tolera codex="CANALIS_PRAETERITUS" (>canalis ipse
     * filum_arborem_delere notat SCRIPSIT */
    si (lstat(via, &st) != ZEPHYRUM)
    {
        si (errno == ENOENT)
        {
            redde VERUM;
        }
        _filum_error_ponere("lstat fracta");
        redde FALSUM;
    }
    si (!S_ISDIR(st.st_mode))
    {
        /* filum aut NEXUS: ipse removetur, numquam destinatio */
        lectiones_notare(LECTIO_SCRIPSIT, via);
        /* <tolera codex="SCRIPTURA_PRAETERITA" (>canalis ipse
         * filum_arborem_delere notat SCRIPSIT */
        si (unlink(via) != ZEPHYRUM)
        {
            _filum_error_ponere("unlink fracta");
            redde FALSUM;
        }
        redde VERUM;
    }
    /* RADIX per IDENTITATEM (st_dev + st_ino), non per literas: "//",
     * "/." et "/tmp/.." radicem quoque nominant. Stat radicis fractus
     * = recusatio. NUMQUAM culpam hic plantes: probatio functionem in
     * "/" vocat, et recusatio fracta discum deleret. */
    /* <tolera codex="CANALIS_PRAETERITUS" (>canalis ipse
     * filum_arborem_delere notat SCRIPSIT */
    si (   stat("/", &radix) != ZEPHYRUM
        || (st.st_dev == radix.st_dev && st.st_ino == radix.st_ino))
    {
        _filum_error_ponere("via radix systematis est - non deletur");
        redde FALSUM;
    }
    /* Relegere donec vacuum: readdir post unlink introitus omittere
     * potest. Transitus finiti, ne introitus quem lstat non invenit
     * (VERUM, 'nihil delendum') cursum aeternum faciat - rmdir tunc
     * deficit et nominat. */
    transitus = ZEPHYRUM;
    fac
    {
                   DIR* d;
        structura dirent* e;
              character  filius[IV * MXXIV];

        deleta  = FALSUM;
        /* <tolera codex="CANALIS_PRAETERITUS" (>canalis ipse
         * filum_arborem_delere notat SCRIPSIT */
        d       = opendir(via);
        si (d == NIHIL)
        {
            _filum_error_ponere("opendir fracta");
            redde FALSUM;
        }
        dum ((e = readdir(d)) != NIHIL)
        {
            integer n;

            si (   strcmp(e->d_name, ".")  == ZEPHYRUM
                || strcmp(e->d_name, "..") == ZEPHYRUM)
            {
                perge;
            }
            n = snprintf(filius, magnitudo(filius), "%s/%s", via,
                         e->d_name);
            si (n < ZEPHYRUM || (size_t)n >= magnitudo(filius))
            {
                closedir(d);
                _filum_error_ponere("via nimis longa");
                redde FALSUM;
            }
            si (!filum_arborem_delere(filius))
            {
                closedir(d);
                redde FALSUM;
            }
            deleta = VERUM;
        }
        closedir(d);
        transitus++;
    } dum (deleta && transitus < XVI);
    /* <tolera codex="SCRIPTURA_PRAETERITA" (>canalis ipse
     * filum_arborem_delere notat SCRIPSIT */
    si (rmdir(via) != ZEPHYRUM)
    {
        _filum_error_ponere("rmdir fracta");
        redde FALSUM;
    }
    /* directorium deletum = S (ut in filum_directorium_creare) */
    lectiones_notare(LECTIO_SCRIPSIT, via);
    redde VERUM;
#endif
}

b32
filum_movere (
    constans character* via_vetus,
    constans character* via_nova)
{
    si (!via_vetus || !via_nova)
    {
        _filum_error_ponere("via est NIHIL");
        redde FALSUM;
    }

    _filum_error_purgare();

    lectiones_notare(LECTIO_SCRIPSIT, via_vetus);
    lectiones_notare(LECTIO_SCRIPSIT, via_nova);
#ifdef _WIN32
    /* rename CRT recusat si via_nova exsistit */
    si (!MoveFileExA(via_vetus, via_nova, MOVEFILE_REPLACE_EXISTING))
#else
    /* <tolera codex="SCRIPTURA_PRAETERITA" (>canalis ipse
     * filum_movere notat SCRIPSIT */
    si (rename(via_vetus, via_nova) != ZEPHYRUM)
#endif
    {
        _filum_error_ponere("rename fracta");
        redde FALSUM;
    }

    redde VERUM;
}

b32
filum_copiare (
    constans character* via_fons,
    constans character* via_destinatio)
{
             FILUM* fons;
             FILUM* dest;
         character  buffer[IV * MXXIV];
    memoriae_index  legere_bytes;
    memoriae_index  scriptus_bytes;

    si (!via_fons || !via_destinatio)
    {
        _filum_error_ponere("via est NIHIL");
        redde FALSUM;
    }

    _filum_error_purgare();

    /* <tolera codex="CANALIS_PRAETERITUS" (>canalis ipse
     * LACUNA: fons copiae non notatur (parcum ...2R8YJVE1) */
    fons = fopen(via_fons, "rb");
    si (!fons)
    {
        _filum_error_ponere("aperire fons fracta");
        redde FALSUM;
    }

    /* <tolera codex="CANALIS_PRAETERITUS" (>canalis ipse
     * <tolera codex="SCRIPTURA_PRAETERITA" (>canalis ipse
     * filum_copiare notat SCRIPSIT */
    dest = fopen(via_destinatio, "wb");
    si (dest)
    {
        lectiones_notare(LECTIO_SCRIPSIT, via_destinatio);
    }
    si (!dest)
    {
        fclose(fons);
        _filum_error_ponere("aperire destinatio fracta");
        redde FALSUM;
    }

    /* Copiare per buffer */
    dum ((legere_bytes = fread(buffer, I, IV * MXXIV, fons)) > ZEPHYRUM)
    {
        scriptus_bytes = fwrite(buffer, I, legere_bytes, dest);
        si (scriptus_bytes != legere_bytes)
        {
            fclose(fons);
            fclose(dest);
            _filum_error_ponere("fwrite in copiare fracta");
            redde FALSUM;
        }
    }

    fclose(fons);
    fclose(dest);

    redde VERUM;
}

b32
filum_modum_ponere (
    constans character* via,
               integer  modus)
{
    si (!via)
    {
        _filum_error_ponere("via est NIHIL");
        redde FALSUM;
    }

    _filum_error_purgare();

#ifdef _WIN32
    /* MSVC: _chmod ex <io.h>, mode_t non existit. Vicinum
     * filum_directorium_creare_cum_modo eandem custodiam gerit. */
    si (_chmod(via, modus) != ZEPHYRUM)
#else
    /* <tolera codex="SCRIPTURA_PRAETERITA" (>canalis ipse
     * filum_modum_ponere notat SCRIPSIT */
    si (chmod(via, (mode_t)modus) != ZEPHYRUM)
#endif
    {
        _filum_error_ponere("chmod fracta");
        redde FALSUM;
    }
    /* modus mutatus = scriptura in libro (fabrica-8 T1: chmod crudum
     * extra filum vetitum, ergo canalis id nominare debet) */
    lectiones_notare(LECTIO_SCRIPSIT, via);

    redde VERUM;
}


/* ==================================================
 * Directoria
 * ================================================== */

b32
filum_directorium_creare (
    constans character* via)
{
    si (!via)
    {
        _filum_error_ponere("via est NIHIL");
        redde FALSUM;
    }

    _filum_error_purgare();

    lectiones_notare(LECTIO_SCRIPSIT, via);
#ifdef _WIN32
    si (_mkdir(via) != ZEPHYRUM)
#else
    /* <tolera codex="SCRIPTURA_PRAETERITA" (>canalis ipse
     * filum_directorium_creare notat SCRIPSIT */
    si (mkdir(via, 0755) != ZEPHYRUM)
#endif
    {
        _filum_error_ponere("mkdir fracta");
        redde FALSUM;
    }

    redde VERUM;
}

b32
filum_directorium_creare_si_necesse (
    constans character* via)
{
    structura stat st;

    si (!via)
    {
        _filum_error_ponere("via est NIHIL");
        redde FALSUM;
    }

    _filum_error_purgare();

    /* Si iam existit, successus */
    /* <tolera codex="CANALIS_PRAETERITUS" (>canalis ipse
     * LACUNA: exstans non notatur (parcum ...2R8YJVE1) */
    si (stat(via, &st) == ZEPHYRUM)
    {
        si (S_ISDIR(st.st_mode))
        {
            redde VERUM;
        }
        /* Existit sed non est directorium */
        _filum_error_ponere("via existit sed non est directorium");
        redde FALSUM;
    }

    /* Non existit - creare. CONCURSUS: alter processus inter stat()
     * et mkdir() creare potest (EEXIST) - directorium tum 'iam
     * existit', ergo successus (thesaurus, II scriptores, plan 2 T3) */
    si (filum_directorium_creare(via))
    {
        redde VERUM;
    }
    /* <tolera codex="CANALIS_PRAETERITUS" (>canalis ipse
     * LACUNA: exstans non notatur (parcum ...2R8YJVE1) */
    si (stat(via, &st) == ZEPHYRUM && S_ISDIR(st.st_mode))
    {
        _filum_error_purgare();
        redde VERUM;
    }
    redde FALSUM;
}

b32
filum_directorium_creare_cum_modo (
    constans character* via,
               integer  modus)
{
    structura stat st;

    si (!via)
    {
        _filum_error_ponere("via est NIHIL");
        redde FALSUM;
    }

    _filum_error_purgare();

    /* <tolera codex="CANALIS_PRAETERITUS" (>canalis ipse
     * LACUNA: exstans non notatur (parcum ...2R8YJVE1) */
    si (stat(via, &st) == ZEPHYRUM)
    {
        si (!S_ISDIR(st.st_mode))
        {
            _filum_error_ponere("via existit sed non est directorium");
            redde FALSUM;
        }
        /* IAM EXSISTIT: modum coercere. Directorium quod alia causa
		 * laxius creavit aliter tacite laxum maneret - et defectus
		 * permissionum is est qui numquam clamat. */
#ifndef _WIN32
        /* <tolera codex="SCRIPTURA_PRAETERITA" (>canalis ipse
         * filum_directorium_creare_cum_modo notat SCRIPSIT */
        si (chmod(via, (mode_t)modus) != ZEPHYRUM)
        {
            _filum_error_ponere("chmod fracta");
            redde FALSUM;
        }
#endif
        redde VERUM;
    }

    lectiones_notare(LECTIO_SCRIPSIT, via);
#ifdef _WIN32
    (vacuum)modus;
    si (_mkdir(via) != ZEPHYRUM)
#else
    /* <tolera codex="SCRIPTURA_PRAETERITA" (>canalis ipse
     * filum_directorium_creare_cum_modo notat SCRIPSIT */
    si (mkdir(via, (mode_t)modus) != ZEPHYRUM)
#endif
    {
        _filum_error_ponere("mkdir fracta");
        redde FALSUM;
    }
#ifndef _WIN32
    /* umask mkdir corrigit; chmod explicitus modum VERUM ponit */
    /* <tolera codex="SCRIPTURA_PRAETERITA" (>canalis ipse
     * filum_directorium_creare_cum_modo notat SCRIPSIT */
    si (chmod(via, (mode_t)modus) != ZEPHYRUM)
    {
        _filum_error_ponere("chmod post mkdir fracta");
        redde FALSUM;
    }
#endif
    redde VERUM;
}

b32
filum_directorium_creare_cum_parentibus (
    constans character* via)
{
         character semita[IV * MXXIV];
    memoriae_index longitudo;
    memoriae_index i;

    si (!via)
    {
        _filum_error_ponere("via est NIHIL");
        redde FALSUM;
    }

    _filum_error_purgare();

    longitudo = strlen(via);
    si (longitudo == ZEPHYRUM)
    {
        _filum_error_ponere("via vacua est");
        redde FALSUM;
    }
    si (longitudo >= magnitudo(semita))
    {
        _filum_error_ponere("via nimis longa");
        redde FALSUM;
    }

    memcpy(semita, via, longitudo);
    semita[longitudo] = '\0';

    /* Ab I incipimus: '/' primum semitae absolutae numquam creatur.
     * Segmentum quodque truncando terminamus, creamus, restituimus. */
    per (i = I; i < longitudo; i++)
    {
        si (semita[i] != '/')
        {
            perge;
        }
        si (semita[i - I] == '/')
        {
            perge;   /* '//' duplicatum: segmentum vacuum */
        }
#ifdef _WIN32
        /* "C:" solum littera agri est, non directorium creandum */
        si (i == II && semita[I] == ':')
        {
            perge;
        }
#endif
        semita[i] = '\0';
        si (!filum_directorium_creare_si_necesse(semita))
        {
            /* Causa interior SERVATUR: 'mkdir fracta' aut 'via
             * existit sed non est directorium' plus dicit quam
             * nuntius generalis quem hic ponere possem */
            redde FALSUM;
        }
        semita[i] = '/';
    }

    /* Semita in '/' desinens parentes suos solos nominat */
    si (semita[longitudo - I] == '/')
    {
        redde VERUM;
    }
    redde filum_directorium_creare_si_necesse(semita);
}

b32
filum_directorium_existit (
    constans character* via)
{
    structura stat st;

    si (!via) redde FALSUM;

    /* <tolera codex="CANALIS_PRAETERITUS" (>canalis ipse
     * filum_directorium_existit notat ABSENS/EXSTAT */
    si (stat(via, &st) != ZEPHYRUM)
    {
        lectiones_notare(LECTIO_ABSENS, via);
        redde FALSUM;
    }
    lectiones_notare(LECTIO_EXSTAT, via);

    redde S_ISDIR(st.st_mode);
}


/* ==================================================
 * Interrogatio Status
 * ================================================== */

b32
filum_status (
    constans character* via,
           FilumStatus* status_out)
{
    structura stat st;

    si (!via || !status_out)
    {
        _filum_error_ponere("via vel status_out est NIHIL");
        redde FALSUM;
    }

    _filum_error_purgare();

    /* <tolera codex="CANALIS_PRAETERITUS" (>canalis ipse
     * filum_status notat ABSENS/EXSTAT */
    si (stat(via, &st) != ZEPHYRUM)
    {
        lectiones_notare(LECTIO_ABSENS, via);
        _filum_error_ponere("stat fracta");
        redde FALSUM;
    }
    lectiones_notare(LECTIO_EXSTAT, via);

    status_out->mensura = (memoriae_index)st.st_size;

#ifdef _WIN32
    status_out->est_directorium = (st.st_mode & _S_IFDIR) != ZEPHYRUM;
    status_out->est_filum       = (st.st_mode & _S_IFREG) != ZEPHYRUM;
    status_out->potest_legere   = (st.st_mode & _S_IREAD) != ZEPHYRUM;
    status_out->potest_scribere = (st.st_mode & _S_IWRITE) != ZEPHYRUM;
    status_out->potest_exsequi  = (st.st_mode & _S_IEXEC) != ZEPHYRUM;
    status_out->modus           = (integer)(st.st_mode & 0777);
    status_out->est_socket      = FALSUM;
#else
    status_out->est_directorium  = S_ISDIR(st.st_mode);
    status_out->est_filum        = S_ISREG(st.st_mode);
    status_out->potest_legere    = (st.st_mode & S_IRUSR) != ZEPHYRUM;
    status_out->potest_scribere  = (st.st_mode & S_IWUSR) != ZEPHYRUM;
    status_out->potest_exsequi   = (st.st_mode & S_IXUSR) != ZEPHYRUM;
    status_out->modus            = (integer)(st.st_mode & 07777);
    status_out->est_socket       = S_ISSOCK(st.st_mode);
#endif

    redde VERUM;
}


/* ==================================================
 * Errores
 * ================================================== */

constans character*
filum_error_recens (
    vacuum)
{
    si (!_filum_error_est) redde NIHIL;
    redde _filum_error_buffer;
}


/* ==================================================
 * Sera (lapide feature-requests/020)
 * ================================================== */

structura FilumSera {
    integer descriptor;    /* -I post liberationem */
};

FilumSera*
filum_seram_capere (
    constans character* via,
                   i32  mora_ms,
               Piscina* piscina)
{
#ifdef _WIN32
    /* _locking CRT: octetus PRIMUS plagulae serae exclusive tenetur
     * (regio ultra finem plagulae quoque teneri potest). _LK_NBLCK non
     * exspectat; nos per X ms iteramus, ut flock supra. Sera
     * CONSULTIVA inter vocantes huius functionis, ut flock: sed in
     * Windows octetus ille aliis lectoribus VERE clauditur.
     * _O_NOINHERIT: filii ne hereditent. */
     FilumSera* sera;
       integer  descriptor;
           i32  exspectatum = ZEPHYRUM;

    si (via == NIHIL || piscina == NIHIL)
    {
        redde NIHIL;
    }
    /* <tolera codex="CANALIS_PRAETERITUS" (>canalis ipse
     * sera non notatur - quaestio ...CAM7QN */
    descriptor = _open(via, _O_RDWR | _O_CREAT | _O_BINARY
        | _O_NOINHERIT, _S_IREAD | _S_IWRITE);
    si (descriptor < ZEPHYRUM)
    {
        redde NIHIL;    /* e.g. directorium, permissio */
    }
    dum (   _lseek(descriptor, ZEPHYRUM, SEEK_SET) != ZEPHYRUM
         || _locking(descriptor, _LK_NBLCK, I) != ZEPHYRUM)
    {
        si (exspectatum >= mora_ms)
        {
            (vacuum)_close(descriptor);
            redde NIHIL;
        }
        Sleep(X);
        exspectatum = exspectatum + X;
    }
    sera = (FilumSera*)piscina_allocare(piscina,
        (memoriae_index)magnitudo(FilumSera));
    si (sera == NIHIL)
    {
        (vacuum)_close(descriptor);
        redde NIHIL;
    }
    sera->descriptor = descriptor;
    redde sera;
#else
     FilumSera* sera;
       integer  descriptor;
           i32  exspectatum = ZEPHYRUM;

    si (via == NIHIL || piscina == NIHIL)
    {
        redde NIHIL;
    }
    /* <tolera codex="CANALIS_PRAETERITUS" (>canalis ipse
     * sera non notatur - quaestio ...CAM7QN */
    descriptor = open(via, O_RDWR | O_CREAT, 0644);
    si (descriptor < ZEPHYRUM)
    {
        redde NIHIL;    /* e.g. directorium, permissio */
    }
    /* filii (processus_exsequi) descriptorem ne hereditent: sera
     * aliter vitam patris excederet */
    (vacuum)fcntl(descriptor, F_SETFD, FD_CLOEXEC);
    dum (flock(descriptor, LOCK_EX | LOCK_NB) != ZEPHYRUM)
    {
        structura timespec pausa;

        si (errno == EINTR)
        {
            perge;
        }
        si (errno != EWOULDBLOCK || exspectatum >= mora_ms)
        {
            (vacuum)close(descriptor);
            redde NIHIL;
        }
        pausa.tv_sec   = ZEPHYRUM;
        pausa.tv_nsec  = X * M * M;    /* X ms */
        (vacuum)nanosleep(&pausa, NIHIL);
        exspectatum = exspectatum + X;
    }
    sera = (FilumSera*)piscina_allocare(piscina,
        (memoriae_index)magnitudo(FilumSera));
    si (sera == NIHIL)
    {
        (vacuum)close(descriptor);
        redde NIHIL;
    }
    sera->descriptor = descriptor;
    redde sera;
#endif
}

vacuum
filum_seram_liberare (
    FilumSera* sera)
{
    si (sera == NIHIL || sera->descriptor < ZEPHYRUM)
    {
        redde;
    }
#ifdef _WIN32
    (vacuum)_lseek(sera->descriptor, ZEPHYRUM, SEEK_SET);
    (vacuum)_locking(sera->descriptor, _LK_UNLCK, I);
    (vacuum)_close(sera->descriptor);
#else
    (vacuum)flock(sera->descriptor, LOCK_UN);
    (vacuum)close(sera->descriptor);
#endif
    sera->descriptor = -I;
}
