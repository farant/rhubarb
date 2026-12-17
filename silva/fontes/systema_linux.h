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
/* <sectio caput="signal.h" eadem="verum"/> SIGHUP 1 ... SIGTERM 15:
 * iidem ac Darwin (certificati, turma IV) */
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


/* ==================================================
 * <sectio caput="sys/socket.h,netinet/in.h,netinet/tcp.h"/>
 * sys/socket.h + netinet/in.h + netinet/tcp.h (valores Linux
 * x86-64, certificati turma V). Optiones socketi omnes a Darwin
 * differunt; inscriptiones campum longitudinis NON habent (familia
 * II octetorum ad offset 0). SO_NOSIGPIPE (Darwin solius) ABEST -
 * via Linux MSG_NOSIGNAL est.
 * ================================================== */
#define SOL_SOCKET   1
#define SO_REUSEADDR 2
#define SO_KEEPALIVE 9
#define SO_ERROR     4
#define MSG_NOSIGNAL 0x4000
#define IPPROTO_TCP  6
#define TCP_NODELAY  0x01

int
getsockopt (
                     int  fossa,
                     int  gradus,
                     int  titulus,
                    void* valor,
               socklen_t* mensura);
int
setsockopt (
                     int  fossa,
                     int  gradus,
                     int  titulus,
              const void* valor,
               socklen_t  mensura);

#define AF_UNSPEC   0
#define AF_UNIX     1
#define AF_INET     2
#define AF_INET6    10
#define SOCK_STREAM 1
#define SO_RCVTIMEO 20
#define SO_SNDTIMEO 21
#define INADDR_ANY  0u
#define INADDR_LOOPBACK 0x7f000001u

struct sockaddr {
    unsigned short sa_family;
              char sa_data[14];
};

struct in_addr {
    unsigned int s_addr;
};

struct sockaddr_in {
    unsigned short sin_family;
    unsigned short sin_port;
    struct in_addr sin_addr;
    char sin_zero[8];
};

unsigned short
htons (
    unsigned short valor);
unsigned int
htonl (
    unsigned int valor);
unsigned short
ntohs (
    unsigned short valor);

int
socket (
    int genus,
    int forma,
    int protocollum);
int
bind (
    int fossa,
    const struct sockaddr* titulus,
    socklen_t mensura);
int
listen (
    int fossa,
    int agmen);
int
accept (
    int fossa,
    struct sockaddr* titulus,
    socklen_t* mensura);
int
connect (
    int fossa,
    const struct sockaddr* titulus,
            socklen_t mensura);
int
getsockname (
    int fossa,
    struct sockaddr* titulus,
                socklen_t* mensura);
int
getpeername (
    int fossa,
    struct sockaddr* titulus,
                socklen_t* mensura);
ssize_t
send (
             int  fossa,
      const void* buffer,
          size_t  mensura,
             int  vexilla);
ssize_t
recv (
       int  fossa,
      void* buffer,
    size_t  mensura,
       int  vexilla);
int
socketpair (
    int  genus,
    int  forma,
    int  protocollum,
    int* fossae);
#define SHUT_RD   0
#define SHUT_WR   1
#define SHUT_RDWR 2
int
shutdown (
    int fossa,
    int quomodo);


/* ==================================================
 * <sectio caput="sys/un.h"/>
 * sys/un.h - inscriptio AF_UNIX (forma Linux, CX octeti: familia
 * II octetorum, sun_path CVIII; certificata turma V).
 * ================================================== */

struct sockaddr_un {
    unsigned short sun_family;
              char sun_path[108];
};

/* <sectio caput="arpa/inet.h" eadem="verum"/> */


/* ==================================================
 * <sectio caput="netdb.h" poscit="sys/socket.h"/>
 * netdb.h (forma Linux: ai_addr ANTE ai_canonname - contra Darwin;
 * certificata turma V). AI_NUMERICSERV et EAI_NONAME alii.
 * ================================================== */

struct addrinfo {
          int ai_flags;
          int ai_family;
          int ai_socktype;
          int ai_protocol;
    socklen_t ai_addrlen;
    struct sockaddr* ai_addr;
    char* ai_canonname;
    struct addrinfo* ai_next;
};

int
getaddrinfo (
    const char* hospes,
    const char* servitium,
                const struct addrinfo* consilia,
                struct addrinfo** fructus);
void
freeaddrinfo (
    struct addrinfo* fructus);
const char*
gai_strerror (
    int status);
#define AI_NUMERICHOST  0x00000004
#define AI_NUMERICSERV  0x00000400
#define EAI_NONAME      -2

/* <sectio caput="net/if.h" eadem="verum"/> IFF_UP 1, IFF_LOOPBACK 8:
 * iidem (certificati, turma V) */
/* <sectio caput="ifaddrs.h" poscit="sys/socket.h" eadem="verum"/>
 * forma et offsets iidem (LVI octeti); ifa_dstaddr in glibc macrum
 * in unionem est, eodem loco */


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


/* ==================================================
 * <sectio caput="sys/mman.h"/>
 * sys/mman.h (valores Linux, certificati turma VI): PROT_* et
 * MAP_SHARED/MAP_PRIVATE iidem ac Darwin; MAP_ANON 0x20 (Darwin
 * 0x1000). Vexillum Darwin memoriae exsecutabilis ABEST - via
 * Linux mprotect est (memoria_exsecutabilis_posix).
 * ================================================== */
#define PROT_NONE   0x00
#define PROT_READ   0x01
#define PROT_WRITE  0x02
#define PROT_EXEC   0x04
#define MAP_SHARED  0x0001
#define MAP_PRIVATE 0x0002
#define MAP_ANON    0x20
int
mprotect (
      void* sedes,
    size_t  mensura,
       int  tutela);
#define MAP_FAILED  ((void*)-1)

void*
mmap (
          void* sedes,
        size_t  mensura,
           int  tutela,
           int  vexilla,
           int  fossa,
         off_t  offset);
int
munmap (
      void* sedes,
    size_t  mensura);


/* ==================================================
 * <sectio caput="pthread.h"/>
 * pthread.h (Linux): functio Darwin tutelae scripturae per filum
 * ABEST; pthread_atfork in glibc adest (turma VII).
 * ================================================== */

int
pthread_atfork (
    void (*ante)(void),
    void (*in_parente)(void),
                   void (*in_filio)(void));

/* <sectio caput="libkern/OSCacheControl.h" abest="verum"/> caput
 * Darwin solius (mensuratum: in Ubuntu non exstat) */


/* ==================================================
 * <sectio caput="termios.h"/>
 * termios.h (forma glibc x86-64, LX octeti, certificata turma IV):
 * vexilla IV octetorum (Darwin VIII), c_line, NCCS XXXII. Indices
 * c_cc et ISIG a Darwin differunt; _POSIX_VDISABLE zephyrum.
 * ================================================== */

struct termios {
     unsigned int c_iflag;
     unsigned int c_oflag;
     unsigned int c_cflag;
     unsigned int c_lflag;
    unsigned char c_line;
    unsigned char c_cc[32];
     unsigned int c_ispeed;
     unsigned int c_ospeed;
};

#define TCSAFLUSH 2
#define ISIG      0x00000001
#define ECHO      0x00000008
#define VINTR     0
#define VQUIT     1
#define VMIN      6
#define VTIME     5

#define _POSIX_VDISABLE 0

int
tcgetattr (
    int fossa,
    struct termios* modus);
int
tcsetattr (
    int fossa,
    int quando,
    const struct termios* modus);
void
cfmakeraw (
    struct termios* modus);


/* ==================================================
 * <sectio caput="sys/ioctl.h"/>
 * sys/ioctl.h (Linux, certificatum turma IV): winsize eadem ac
 * Darwin; numeri petitionum alii.
 * ================================================== */

struct winsize {
    unsigned short ws_row;
    unsigned short ws_col;
    unsigned short ws_xpixel;
    unsigned short ws_ypixel;
};

#define TIOCGWINSZ 0x5413UL
#define TIOCSWINSZ 0x5414UL
#define TIOCSCTTY  0x540EUL

int
ioctl (
              int fossa,
    unsigned long petitio, ...);

/* <sectio caput="utime.h" eadem="verum"/> utimbuf XVI octeti, offsets
 * iidem (certificata, turma VII) */
/* <sectio caput="stdio.h" eadem="verum"/> fdopen, snprintf, popen,
 * pclose sub _DEFAULT_SOURCE visibiles */
/* <sectio caput="unistd.h" eadem="verum"/> dup, isatty, readlink */


/* ==================================================
 * <sectio caput="signal.h"/>
 * signal.h POSIX (formae glibc x86-64, certificatae turma IV sub
 * _DEFAULT_SOURCE, ut domus aedificat). sigset_t CXXVIII octeti
 * (Darwin IV); siginfo_t CXXVIII cum unione (si_addr ad XVI);
 * sigaction CLII; stack_t ordine alio (vexilla ante magnitudinem).
 * Numeri signorum et vexilla SA_* a Darwin differunt.
 * ================================================== */

typedef struct { unsigned long __val[16]; } sigset_t;

union sigval {
     int  sival_int;
    void* sival_ptr;
};

typedef struct {
    int si_signo;
    int si_errno;
    int si_code;
    int __pad0;
    union {
        int _pad[28];
        struct {
                     int si_pid;
            unsigned int si_uid;
        } _kill;
        struct {
                     int si_pid;
            unsigned int si_uid;
            union sigval si_sigval;
        } _rt;
        struct {
                     int si_pid;
            unsigned int si_uid;
                     int si_status;
                    long si_utime;
                    long si_stime;
        } _sigchld;
        struct {
            void* si_addr;
        } _sigfault;
        struct {
            long si_band;
             int si_fd;
        } _sigpoll;
    } _sifields;
} siginfo_t;

#define si_pid    _sifields._kill.si_pid
#define si_uid    _sifields._kill.si_uid
#define si_status _sifields._sigchld.si_status
#define si_value  _sifields._rt.si_sigval
#define si_addr   _sifields._sigfault.si_addr
#define si_band   _sifields._sigpoll.si_band

union __sigaction_handler_u {
    void (*sa_handler)(int);
    void (*sa_sigaction)(int, siginfo_t*, void*);
};

struct sigaction {
    union __sigaction_handler_u __sigaction_handler;
    sigset_t sa_mask;
         int sa_flags;
    void                        (*sa_restorer)(void);
};

#define sa_handler   __sigaction_handler.sa_handler
#define sa_sigaction __sigaction_handler.sa_sigaction

#define SIGBUS   7
#define SIGCONT  18
#define SIGTSTP  20
#define SIGWINCH 28
#define SIGCHLD  17
#define SIGTTIN  21
#define SIGTTOU  22
#define SIGUSR1  10
#define SIGUSR2  12
#define SA_RESTART 0x10000000
#define SA_ONSTACK  0x08000000
#define SA_SIGINFO  0x0004
#define SS_DISABLE  0x0002
/* valores statici glibc (sub _DEFAULT_SOURCE constantes; sub
 * _GNU_SOURCE glibc eos per sysconf tempore cursus quaerit) */
#define MINSIGSTKSZ 2048
#define SIGSTKSZ    8192

typedef struct {
      void* ss_sp;
       int  ss_flags;
    size_t  ss_size;
} stack_t;

/* contextus signi x86-64 (CMLXVIII octeti): registra generalia in
 * uc_mcontext.gregs (XXIII; rbp X, rsp XV, rip XVI - indices REG_*
 * glibc sub _GNU_SOURCE solo nominat, ergo hic non definiuntur).
 * Cauda (status fluitantium + stiva umbrae) opaca. */
typedef struct {
             long long  gregs[23];
                  void* fpregs;
    unsigned long long  __reserved1[8];
} mcontext_t;

typedef struct ucontext_t {
    unsigned long uc_flags;
    struct ucontext_t* uc_link;
          stack_t uc_stack;
       mcontext_t uc_mcontext;
         sigset_t uc_sigmask;
    unsigned long __cauda_opaca[68];
} ucontext_t;

int
sigaction (
    int signum,
    const struct sigaction* actio,
              struct sigaction* pristina);
int
sigemptyset (
    sigset_t* copia);
int
sigaltstack (
    const stack_t* novus,
          stack_t* pristinus);


/* ==================================================
 * <sectio caput="setjmp.h"/>
 * setjmp.h POSIX (glibc x86-64: CC octeti, alineatio VIII;
 * certificata turma VII). In glibc sigsetjmp macrum in __sigsetjmp
 * est - hic ut functio declaratur (quaestio operis 6).
 * ================================================== */

typedef long sigjmp_buf[25];

int
sigsetjmp (
    sigjmp_buf ambitus,
           int signa_servare);
void
siglongjmp (
    sigjmp_buf ambitus,
           int valor);


/* ==================================================
 * <sectio caput="errno.h"/>
 * errno.h - supplementa (valores Linux)
 * ================================================== */

#define EEXIST 17
#define ENAMETOOLONG 36
#define ENOTSUP      95
#define EIO    5


/* ==================================================
 * <sectio caput="sys/utsname.h"/>
 * sys/utsname.h (glibc x86-64: CCCXC octeti, campi seni LXV
 * octetorum; certificata turma VII). Macrum longitudinis Darwin
 * ABEST; campus sextus sub _DEFAULT_SOURCE __domainname.
 * ================================================== */

struct utsname {
    char sysname[65];
    char nodename[65];
    char release[65];
    char version[65];
    char machine[65];
    char __domainname[65];
};

int
uname (
    struct utsname* nomina);


/* ==================================================
 * <sectio caput="unistd.h"/>
 * unistd.h - identitas processus (Linux): functio BSD uid paris
 * socketi ABEST (via Linux optio socketi SO_PEERCRED est).
 * ================================================== */

pid_t
getpid (void);
uid_t
geteuid (void);
pid_t
getppid (void);


/* ==================================================
 * <sectio caput="unistd.h"/>
 * unistd.h - sysconf (valor Linux LXXXIV, certificatus turma VII;
 * Darwin LVIII)
 * ================================================== */

long
sysconf (
    int titulus);
#define _SC_NPROCESSORS_ONLN 84


/* ==================================================
 * <sectio caput="dlfcn.h"/>
 * dlfcn.h (valores glibc, certificati turma VII): RTLD_LOCAL
 * zephyrum, RTLD_GLOBAL 0x100 (Darwin 0x4, 0x8).
 * ================================================== */
#define RTLD_LAZY   0x1
#define RTLD_NOW    0x2
#define RTLD_LOCAL  0
#define RTLD_GLOBAL 0x100

void*
dlopen (
    const char* via,
           int  modus);
void*
dlsym (
          void* bibliotheca,
    const char* titulus);
int
dlclose (
    void* bibliotheca);
char*
dlerror (void);

/* <sectio caput="util.h" poscit="termios.h,sys/ioctl.h" abest="verum"/>
 * caput BSD; in Linux par pseudo-terminalis in pty.h habitat, cui
 * lexicon sectionem nondum habet */


/* ==================================================
 * <sectio caput="sys/resource.h" poscit="sys/time.h"/>
 * sys/resource.h (Linux, certificata turma VII): rusage CXLIV
 * octeti, offsets iidem ac Darwin; ru_maxrss in Linux KiB (Darwin
 * octeti). rlimit XVI octeti, RLIMIT_CORE IV. Forma Darwin usus
 * per pid ABEST.
 * ================================================== */

struct rusage {
    struct timeval ru_utime;
    struct timeval ru_stime;
    long ru_maxrss;
    long ru_ixrss;
    long ru_idrss;
    long ru_isrss;
    long ru_minflt;
    long ru_majflt;
    long ru_nswap;
    long ru_inblock;
    long ru_oublock;
    long ru_msgsnd;
    long ru_msgrcv;
    long ru_nsignals;
    long ru_nvcsw;
    long ru_nivcsw;
};

#define RUSAGE_SELF     0
#define RUSAGE_CHILDREN (-1)

int
getrusage (
    int quis,
    struct rusage* usus);

struct rlimit {
    unsigned long rlim_cur;
    unsigned long rlim_max;
};

#define RLIMIT_CORE 4

int
setrlimit (
    int opes,
    const struct rlimit* finis);

/* <sectio caput="sys/event.h" poscit="time.h" abest="verum"/> kqueue
 * BSD/Darwin solius (mensuratum: caput in Ubuntu non exstat) */
/* <sectio caput="libproc.h" poscit="sys/resource.h" abest="verum"/>
 * Darwin solius */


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

/* <sectio caput="postulata_neon.h" abest="verum"/> instructiones ARM
 * solius: in x86-64 nec macrum proprietatis nec arm_neon.h */
/* <sectio caput="android/rect.h" abest="verum"/> */
/* <sectio caput="android/asset_manager.h" abest="verum"/> */
/* <sectio caput="android/native_window.h" poscit="android/rect.h" abest="verum"/> */
/* <sectio caput="android/looper.h" abest="verum"/> */
/* <sectio caput="android/input.h" poscit="android/looper.h" abest="verum"/> */
/* <sectio caput="android/native_activity.h" poscit="android/native_window.h,android/input.h,android/asset_manager.h,android/rect.h" abest="verum"/> */
/* <sectio caput="android/choreographer.h" abest="verum"/> */
/* <sectio caput="android/configuration.h" poscit="android/asset_manager.h" abest="verum"/> */
/* <sectio caput="android/log.h" abest="verum"/> */
/* <sectio caput="sys/system_properties.h" abest="verum"/> */
