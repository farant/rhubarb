/* systema_posix_windows.h - supplementum hospitis Windows x64 ad
 * silva/fontes/systema_posix.h (officina M6 II.6)
 *
 * NON lib/systema_windows.h (capita VERA Windows pro compilatore):
 * haec plagula TEXTUS est quem interpres pro capitibus systematis
 * legit, ut systema_linux.h.
 *
 * DECRETUM (Franus 2026-12-22, tabularium 01MAGDVN9EKSZS31GRAR435TF2):
 * in Windows SCRIPTA sola interpretantur - programmata contra
 * bibliothecam C Microsoft scripta. Ergo hic stant solae res quas
 * (I) bibliotheca C Microsoft vere habet ET (II) tabula aedificatorum
 * officinae in Windows fert (XII nomina: getcwd, rmdir, unlink,
 * getpid, open, close, read, write, dup2, chmod, stat, mkdir).
 * Capita POSIX sola ABSUNT; windows.h non praebetur. Caput absens
 * NOMINE recusatur (signum absentiae; officina_demissio).
 *
 * Responsum CUIQUE sectioni textus communis, signo uno (vide
 * silva_lexicon_hospitis.h); numerus apertarum zephyrus. Valores et
 * formae hic sub cl 19.52 mensi et per officina/auspex_posix.sh
 * certificati - nihil ex documentis exscriptum.
 */


/* ==================================================
 * <sectio semper="verum"/>
 * Typi fundamentales (Windows x64, bibliotheca C Microsoft) - BASIS.
 * 'long' hic XXXII bitorum est: typi LXIV bitorum 'long long' sunt.
 * dev_t, ino_t, off_t: nomina quae <sys/types.h> Microsoft dat
 * (_dev_t, _ino_t, _off_t). mode_t, uid_t, pid_t, ssize_t ibi NON
 * sunt. Formae per officina/auspex_posix.sh sub cl certificantur.
 * ================================================== */

/* hospes ipse: programma quod '#ifdef _WIN32' rogat ramum Windows
 * sumit, ut sub cl */
#define _WIN32 1
#define _WIN64 1

typedef long long          intptr_t;
typedef signed char        int8_t;
typedef short              int16_t;
typedef int                int32_t;
typedef long long          int64_t;
typedef unsigned char      uint8_t;
typedef unsigned short     uint16_t;
typedef unsigned int       uint32_t;
typedef unsigned long long uint64_t;
typedef unsigned int       dev_t;
typedef unsigned short     ino_t;
typedef long               off_t;         /* XXXII bitorum! */

/* <sectio caput="sys/time.h" abest="verum"/> */
/* <sectio caput="time.h" abest="verum"/> */


/* ==================================================
 * <sectio caput="sys/stat.h"/>
 * sys/stat.h (forma bibliothecae C Microsoft x64: XLVIII octeti -
 * certificata). st_size XXXII bitorum est: plagula ultra II GiB
 * mensuram falsam dat (ut sub cl cum 'struct stat' nudo). Tempora
 * time_t LXIV bitorum, secundis solis. S_ISDIR et cetera macra
 * probationis Microsoft NON dat. mkdir in <direct.h>, chmod in <io.h>.
 * ================================================== */

struct stat {
             dev_t st_dev;
             ino_t st_ino;
    unsigned short st_mode;
             short st_nlink;
             short st_uid;
             short st_gid;
             dev_t st_rdev;
              long st_size;
            time_t st_atime;
            time_t st_mtime;
            time_t st_ctime;
};

#define S_IFMT  0170000
#define S_IFDIR 0040000
#define S_IFREG 0100000

int
stat (
    const char* via,
    struct stat* sedes);

/* <sectio caput="unistd.h" abest="verum"/> */
/* <sectio semper="verum" abest="verum"/> */
/* <sectio caput="unistd.h" abest="verum"/> */
/* <sectio caput="stdlib.h" abest="verum"/> */
/* <sectio caput="unistd.h" abest="verum"/> */
/* <sectio caput="signal.h" abest="verum"/> */
/* <sectio caput="sys/wait.h" abest="verum"/> */
/* <sectio caput="fcntl.h,sys/file.h"/> fcntl.h (valores bibliothecae C
 * Microsoft - ALII quam POSIX: O_CREAT 0x0100, non 0x0200). 'open'
 * ipsum in <io.h> declaratur. O_TEXT / O_BINARY: sine O_BINARY fines
 * linearum convertuntur. sys/file.h in Windows non est; titulus
 * sectionis communis eum fert. */
#define O_RDONLY   0x0000
#define O_WRONLY   0x0001
#define O_RDWR     0x0002
#define O_APPEND   0x0008
#define O_CREAT    0x0100
#define O_TRUNC    0x0200
#define O_EXCL     0x0400
#define O_TEXT     0x4000
#define O_BINARY   0x8000

/* <sectio caput="sys/select.h,sys/time.h" abest="verum"/> */
/* <sectio caput="errno.h"/> errno.h (valores bibliothecae C Microsoft;
 * errno ipsum in systema_c89.h) */
#define ENOENT      2
#define EINTR       4
#define EAGAIN      11
#define EWOULDBLOCK 140
#define EISCONN     113
#define EINPROGRESS 112
#define ECONNABORTED 106

/* <sectio caput="sys/socket.h,netinet/in.h,netinet/tcp.h"
 * abest="verum"/> */
/* <sectio caput="sys/un.h" abest="verum"/> */
/* <sectio caput="arpa/inet.h" abest="verum"/> */
/* <sectio caput="netdb.h" abest="verum"/> */
/* <sectio caput="net/if.h" abest="verum"/> */
/* <sectio caput="ifaddrs.h" abest="verum"/> */
/* <sectio caput="poll.h" abest="verum"/> */
/* <sectio caput="dirent.h" abest="verum"/> */
/* <sectio caput="sys/mman.h" abest="verum"/> */
/* <sectio caput="pthread.h" abest="verum"/> */
/* <sectio caput="libkern/OSCacheControl.h" abest="verum"/> */
/* <sectio caput="termios.h" abest="verum"/> */
/* <sectio caput="sys/ioctl.h" abest="verum"/> */
/* <sectio caput="utime.h" abest="verum"/> */
/* <sectio caput="stdio.h"/> stdio.h ultra C89: snprintf solum (fdopen
 * et popen in tabula aedificatorum Windows non sunt) */
int
snprintf (
          char* effusio,
        size_t  mensura,
    const char* forma, ...);

/* <sectio caput="unistd.h" abest="verum"/> */
/* <sectio caput="signal.h" abest="verum"/> */
/* <sectio caput="setjmp.h" abest="verum"/> */
/* <sectio caput="errno.h"/> errno.h - supplementa (valores
 * bibliothecae C Microsoft) */
#define EEXIST 17
#define ENAMETOOLONG 38
#define ENOTSUP      129
#define EIO    5

/* <sectio caput="sys/utsname.h" abest="verum"/> */
/* <sectio caput="unistd.h" abest="verum"/> */
/* <sectio caput="unistd.h" abest="verum"/> */
/* <sectio caput="dlfcn.h" abest="verum"/> */
/* <sectio caput="util.h" abest="verum"/> */
/* <sectio caput="sys/resource.h" abest="verum"/> */
/* <sectio caput="sys/event.h" abest="verum"/> */
/* <sectio caput="libproc.h" abest="verum"/> */
/* <sectio caput="postulata_atomica.h" abest="verum"/> */
/* <sectio caput="postulata_neon.h" abest="verum"/> */
/* <sectio caput="android/rect.h" abest="verum"/> */
/* <sectio caput="android/asset_manager.h" abest="verum"/> */
/* <sectio caput="android/native_window.h" abest="verum"/> */
/* <sectio caput="android/looper.h" abest="verum"/> */
/* <sectio caput="android/input.h" abest="verum"/> */
/* <sectio caput="android/native_activity.h" abest="verum"/> */
/* <sectio caput="android/choreographer.h" abest="verum"/> */
/* <sectio caput="android/configuration.h" abest="verum"/> */
/* <sectio caput="android/log.h" abest="verum"/> */
/* <sectio caput="sys/system_properties.h" abest="verum"/> */

/* <sectio caput="io.h" propria="verum"/> CAPITA PROPRIA WINDOWS hinc
 * (textus communis ea non habet). io.h - fossae crudae. Numeri
 * read / write 'unsigned int' sunt et fructus 'int' (non size_t /
 * ssize_t ut in POSIX). chmod modum 'int' accipit. */
int
open (
    const char* via,
           int  vexilla, ...);
int
close (
    int fossa);
int
read (
             int  fossa,
            void* sedes,
    unsigned int  mensura);
int
write (
             int  fossa,
      const void* datum,
    unsigned int  mensura);
int
dup2 (
    int fossa_vetus,
    int fossa_nova);
int
chmod (
    const char* via,
           int  modus);
int
unlink (
    const char* via);

/* <sectio caput="direct.h" propria="verum"/> direct.h - directoria.
 * mkdir modum NON accipit; getcwd capacitatem 'int'. */
int
mkdir (
    const char* via);
int
rmdir (
    const char* via);
char*
getcwd (
    char* alveus,
     int  capacitas);

/* <sectio caput="process.h" propria="verum"/> process.h */
int
getpid (void);
void
_exit (
    int status);

/* <sectio caput="windows.h" propria="verum" abest="verum"/> */
