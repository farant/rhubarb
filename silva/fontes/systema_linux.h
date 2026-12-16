/* systema_linux.h - supplementum hospitis Linux (x86-64, glibc)
 *
 * Responsum sectioni CUIQUE silva/fontes/systema_posix.h, eodem
 * ordine, titulo et numero occurrentiae congruens (regula in
 * silva/fontes/silva_lexicon_hospitis.h). Signa: textus sequens
 * substituit; eadem = textus communis valet; abest = in Linux non
 * est; nondum = nondum examinata (textus communis Darwin interim
 * manet et numeratur).
 *
 * Forma aut valor hic accipitur SOLUM cum officina/auspex_posix.sh
 * in Ubuntu sub clang ET gcc certificat (officina M6 gradus 1,
 * opus 4). Opus 3 omnia 'nondum' relinquit.
 */


/* ==================================================
 * <sectio semper="verum"/>
 * Typi fundamentales (Linux x86-64, glibc) - BASIS omnium sectionum.
 * Mensurae et signa: officina/auspex_posix.sh, turma I.
 * ================================================== */

/* hospes ipse: interpres macra hospitis NULLA praedefinit, et domus
 * nomina membrorum per '#ifdef __linux__' eligit (st_mtim contra
 * st_mtimespec: lib/iter_directoria.c, lib/vigilia.c,
 * lib/clonatio_posix.c). Sine hac linea bracchium Darwin caperetur.
 * Valor compilatoris praedefinito aequalis (redefinitio tacet). */
#define __linux__ 1

typedef long               intptr_t;
typedef signed char        int8_t;
typedef short              int16_t;
typedef int                int32_t;
typedef long               int64_t;
typedef unsigned char      uint8_t;
typedef unsigned short     uint16_t;
typedef unsigned int       uint32_t;
typedef unsigned long      uint64_t;
typedef unsigned long      dev_t;         /* Darwin: int */
typedef unsigned int       mode_t;        /* Darwin: 16 bit */
typedef unsigned long      nlink_t;       /* Darwin: 16 bit */
typedef unsigned long      ino_t;
typedef unsigned int       uid_t;
typedef unsigned int       gid_t;
typedef long               off_t;
typedef long               blkcnt_t;
typedef long               blksize_t;     /* Darwin: int */
typedef long               suseconds_t;   /* tv_usec 64 bit (Darwin 32) */


/* structurae eaedem; timeval per suseconds_t differt (tv_usec 8) */
/* <sectio caput="sys/time.h" eadem="verum"/> */


/* ==================================================
 * <sectio caput="time.h" poscit="sys/time.h"/>
 * time.h POSIX (Linux). CLOCK_MONOTONIC hic 1 (Darwin 6);
 * horologium vigilans Darwin (UPTIME_RAW) ABEST - domus per '#ifdef'
 * probat et ad CLOCK_MONOTONIC recidit (quod in Linux somnum non
 * numerat).
 * ================================================== */

/* Successor usleep, quod XPG7 sustulit (codex 87 usum eius flagat).
 *
 * ABERAT hinc usque ad 2026-08-13, et absentia LAQUEUS erat: codex
 * 87 usleep obsoletum dicebat et 'pro eo nanosleep' suadebat -
 * deinde lexicon nanosleep ipsum ut vocationem implicitam flagabat.
 * Instrumentum in foveam suam ducebat. Mensuratum in lib/manus.c,
 * quae monitum secuta est et alterum monitum accepit. */
int
nanosleep (
    const struct timespec* petitum,
    struct timespec* reliquum);

typedef int clockid_t;
#define CLOCK_REALTIME  0
#define CLOCK_MONOTONIC 1

int
clock_gettime (
    clockid_t horologium,
    struct timespec* tempus);


/* ==================================================
 * <sectio caput="sys/stat.h" poscit="sys/time.h"/>
 * sys/stat.h (forma Linux x86-64 glibc, 144 octeti - certificata).
 * Ordo camporum ALIUS quam Darwin; tempora st_atim/st_mtim/st_ctim;
 * st_birthtimespec, st_flags, st_gen ABSUNT.
 * ================================================== */

struct stat {
        dev_t st_dev;
        ino_t st_ino;
      nlink_t st_nlink;
       mode_t st_mode;
        uid_t st_uid;
        gid_t st_gid;
          int __pad0;
        dev_t st_rdev;
        off_t st_size;
    blksize_t st_blksize;
     blkcnt_t st_blocks;
    struct timespec st_atim;
    struct timespec st_mtim;
    struct timespec st_ctim;
    long __glibc_reserved[3];
};

#define S_IFMT  0170000
#define S_IFDIR 0040000
#define S_IFREG 0100000
#define S_IFLNK 0120000   /* iter_directoria est_nexus (2026-10-22) */
#define S_IFSOCK 0140000  /* filum_status est_socket (canalis T1) */

#define S_ISDIR(m) (((m) & S_IFMT) == S_IFDIR)
#define S_ISREG(m) (((m) & S_IFMT) == S_IFREG)
#define S_ISLNK(m) (((m) & S_IFMT) == S_IFLNK)
#define S_ISSOCK(m) (((m) & S_IFMT) == S_IFSOCK)

#define S_IRUSR 0400
#define S_IWUSR 0200
#define S_IXUSR 0100

/* nomina compatibilitatis POSIX (glibc: macra ad timespec) */
#define st_atime st_atim.tv_sec
#define st_mtime st_mtim.tv_sec
#define st_ctime st_ctim.tv_sec

/* <gradus titulus="stat" genus="canalis" pro="lectiones_stat (eadem forma), filum_status, filum_existit, filum_mensura"/> (codex 96) */
int
stat (
    const char* via,
    struct stat* sedes);
/* <gradus titulus="mkdir" genus="scriptura"
 *  pro="filum_directorium_creare (aut _si_necesse, _cum_modo)"/>
 * (codex 97) */
int
mkdir (
    const char* via,
        mode_t  modus);
/* <gradus titulus="chmod" genus="scriptura"
 *  pro="filum_modum_ponere"/> (codex 97) */
int
chmod (
    const char* via,
        mode_t  modus);
/* utimensat: tempora nanosecundorum, nexum ipsum si vexillum
 * AT_SYMLINK_NOFOLLOW (clonatio_posix, 2026-12-14) */
/* <gradus titulus="utimensat" genus="scriptura"/> (codex 97) */
int
utimensat (
    int fossa,
    const char* via,
    const struct timespec tempora[2],
    int vexilla);
/* lstat: nexum IPSUM describit, non destinationem
 * (filum_arborem_delere, 2026-09-14) */
/* <gradus titulus="lstat" genus="canalis" pro="filum_status"/> (codex 96) */
int
lstat (
    const char* via,
    struct stat* sedes);
/* fstatat: via ad fossam directorii relativa (AT_FDCWD = cwd) -
 * oraculum effectuum eam interponit (effectus T5, 2026-10-05) */
int
fstatat (
    int fossa,
    const char* via,
    struct stat* sedes,
    int vexilla);
/* fstat: per fossam iam apertam - via nulla, ergo non canalis
 * (custodia_secretum_parare, 2026-10-17) */
int
fstat (
    int fossa,
    struct stat* sedes);


/* <sectio caput="unistd.h" eadem="verum"/> */
/* <sectio semper="verum" eadem="verum"/> pid_t, ssize_t, socklen_t,
 * useconds_t: mensurae et signa eadem (turma I) */
/* <sectio caput="unistd.h" eadem="verum"/> processus, I/O crudum, modi
 * access (F_OK 0, X_OK 1, W_OK 2, R_OK 4): iidem (turma II) */
/* <sectio caput="stdlib.h" eadem="verum"/> */
/* <sectio caput="unistd.h" eadem="verum"/> fossae normales 0, 1, 2 */
/* <sectio caput="signal.h" nondum="verum"/> */
/* <sectio caput="sys/wait.h" eadem="verum"/> WNOHANG 1, WUNTRACED 2:
 * iidem; macrota ut functiones declarata, ut in textu communi */


/* ==================================================
 * <sectio caput="fcntl.h,sys/file.h"/>
 * fcntl.h (valores Linux x86-64 - vexilla aperiendi OMNIA a Darwin
 * differunt praeter modos accessus; certificati, turma II).
 * O_EVTONLY (kqueue Darwin) ABEST.
 * ================================================== */

#define O_RDONLY   0x0000
#define O_WRONLY   0x0001
#define O_RDWR     0x0002
#define O_CREAT    0x0040
#define O_EXCL     0x0080
#define O_TRUNC    0x0200
#define O_APPEND   0x0400
#define O_NONBLOCK 0x0800
#define O_NOFOLLOW 0x20000
#define O_CLOEXEC  0x80000
#define F_GETFD    1
#define F_SETFD    2
#define F_GETFL    3
#define F_SETFL    4
#define FD_CLOEXEC 1

int
fcntl (
    int fossa,
    int mandatum, ...);
/* <gradus titulus="open" genus="canalis" pro="filum_lector_aperire, filum_scriptor_aperire"/> (codex 96) */
int
open (
    const char* via,
           int  vexilla, ...);
/* *at: AT_FDCWD Linux -100 (Darwin -2); nexum ipsum 0x100 (Darwin
 * 0x0020) */
#define AT_FDCWD   -100
#define AT_SYMLINK_NOFOLLOW 0x100
int
openat (
           int  fossa,
    const char* via,
           int  vexilla, ...);

/* flock(2) - valores iidem ac Darwin */
#define LOCK_SH    0x01
#define LOCK_EX    0x02
#define LOCK_NB    0x04
#define LOCK_UN    0x08

int
flock (
    int fossa,
    int operatio);


/* ==================================================
 * <sectio caput="sys/select.h,sys/time.h" poscit="sys/time.h"/>
 * sys/select.h (Linux x86-64, certificatum turma III) - fd_set
 * opacum CXXVIII octetorum ut in Darwin, sed ex longis (alineatio
 * VIII, Darwin IV); FD_* ut functiones declarata, ut in textu
 * communi.
 * ================================================== */

typedef struct { long __opacum[16]; } fd_set;

void
FD_ZERO (
    fd_set* copia);
void
FD_SET (
       int  fossa,
    fd_set* copia);
void
FD_CLR (
       int  fossa,
    fd_set* copia);
int
FD_ISSET (
       int  fossa,
    fd_set* copia);

int
select (
    int numerus,
    fd_set* legendi,
    fd_set* scribendi,
           fd_set* errantes,
    struct timeval* mora);


/* ==================================================
 * <sectio caput="errno.h"/>
 * errno.h (valores Linux; errores retis et EAGAIN a Darwin differunt)
 * ================================================== */

#define ENOENT      2
#define EINTR       4
#define EAGAIN      11
#define EWOULDBLOCK 11
#define EISCONN     106
#define EINPROGRESS 115
#define ECONNABORTED 103

/* <sectio caput="sys/socket.h,netinet/in.h,netinet/tcp.h" nondum="verum"/> */
/* <sectio caput="sys/un.h" nondum="verum"/> */
/* <sectio caput="arpa/inet.h" nondum="verum"/> */
/* <sectio caput="netdb.h" poscit="sys/socket.h" nondum="verum"/> */
/* <sectio caput="net/if.h" nondum="verum"/> */
/* <sectio caput="ifaddrs.h" poscit="sys/socket.h" nondum="verum"/> */


/* ==================================================
 * <sectio caput="poll.h"/>
 * poll.h (Linux x86-64, certificatum turma III) - pollfd et vexilla
 * eadem ac Darwin; nfds_t VIII octeti (Darwin IV).
 * ================================================== */
#define POLLIN  0x0001
#define POLLOUT 0x0004
#define POLLERR 0x0008
#define POLLHUP 0x0010

typedef unsigned long nfds_t;

struct pollfd {
      int fd;
    short events;
    short revents;
};

int
poll (
    struct pollfd* fossae,
    nfds_t numerus,
    int mora);


/* ==================================================
 * <sectio caput="dirent.h"/>
 * dirent.h (forma glibc x86-64, CCLXXX octeti, certificata turma
 * III): d_off loco campi quaesitionis Darwin, longitudo nominis
 * ABEST, d_name CCLVI. DIR
 * opacum - monstrator solus traditur, magnitudo numquam.
 * ================================================== */

typedef struct __dirstream DIR;

struct dirent {
             ino_t d_ino;
             off_t d_off;
    unsigned short d_reclen;
     unsigned char d_type;
              char d_name[256];
};

#define DT_UNKNOWN 0
#define DT_DIR 4
#define DT_LNK 10

/* <gradus titulus="opendir" genus="canalis" pro="iter_directoria"/> (codex 96) */
DIR*
opendir (
    const char* via);
struct dirent*
readdir (
    DIR* dir);
int
closedir (
    DIR* dir);

/* <sectio caput="sys/mman.h" nondum="verum"/> */
/* <sectio caput="pthread.h" nondum="verum"/> */
/* <sectio caput="libkern/OSCacheControl.h" nondum="verum"/> */
/* <sectio caput="termios.h" nondum="verum"/> */
/* <sectio caput="sys/ioctl.h" nondum="verum"/> */
/* <sectio caput="utime.h" nondum="verum"/> */
/* <sectio caput="stdio.h" nondum="verum"/> */
/* <sectio caput="unistd.h" nondum="verum"/> */
/* <sectio caput="signal.h" nondum="verum"/> */
/* <sectio caput="setjmp.h" nondum="verum"/> */


/* ==================================================
 * <sectio caput="errno.h"/>
 * errno.h - supplementa (valores Linux)
 * ================================================== */

#define EEXIST 17
#define ENAMETOOLONG 36
#define ENOTSUP      95
#define EIO    5

/* <sectio caput="sys/utsname.h" nondum="verum"/> */
/* <sectio caput="unistd.h" nondum="verum"/> */
/* <sectio caput="unistd.h" nondum="verum"/> */
/* <sectio caput="dlfcn.h" nondum="verum"/> */
/* <sectio caput="util.h" poscit="termios.h,sys/ioctl.h" nondum="verum"/> */
/* <sectio caput="sys/resource.h" poscit="sys/time.h" nondum="verum"/> */
/* <sectio caput="sys/event.h" poscit="time.h" nondum="verum"/> */
/* <sectio caput="libproc.h" poscit="sys/resource.h" nondum="verum"/> */


/* ==================================================
 * <sectio caput="postulata_atomica.h"/>
 * atomica compilatoris - ut textus communis, sed declarationes etiam
 * sub gcc celantur: gcc eas builtin habet et redeclarationem recusat
 * (-Wbuiltin-declaration-mismatch; auspex TU nostrum sub gcc).
 * ================================================== */

#define __ATOMIC_ACQUIRE 2
#define __ATOMIC_RELEASE 3
#if !defined(__clang__) && !defined(__GNUC__)
unsigned int
__atomic_load_n (
    const volatile unsigned int* locus,
                            int  ordo);
void
__atomic_store_n (
    volatile unsigned int* locus,
             unsigned int  valor,
                      int  ordo);
#endif

/* <sectio caput="postulata_neon.h" nondum="verum"/> */
/* <sectio caput="android/rect.h" nondum="verum"/> */
/* <sectio caput="android/asset_manager.h" nondum="verum"/> */
/* <sectio caput="android/native_window.h" poscit="android/rect.h" nondum="verum"/> */
/* <sectio caput="android/looper.h" nondum="verum"/> */
/* <sectio caput="android/input.h" poscit="android/looper.h" nondum="verum"/> */
/* <sectio caput="android/native_activity.h" poscit="android/native_window.h,android/input.h,android/asset_manager.h,android/rect.h" nondum="verum"/> */
/* <sectio caput="android/choreographer.h" nondum="verum"/> */
/* <sectio caput="android/configuration.h" poscit="android/asset_manager.h" nondum="verum"/> */
/* <sectio caput="android/log.h" nondum="verum"/> */
/* <sectio caput="sys/system_properties.h" nondum="verum"/> */
