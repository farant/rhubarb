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
 * Capita POSIX sola ABSUNT. Caput absens NOMINE recusatur (signum
 * absentiae; officina_demissio).
 *
 * M6 2b.2 (decretum B1, Franus 2026-12-26): corpora Windows
 * bibliothecarum domus interpretantur - windows.h, psapi.h et
 * sys/locking.h PARTE praebentur (quod nucleus poscit; vide
 * sectiones), item bcrypt.h (M6 2b.6: fortuita). winsock2.h et
 * ws2tcpip.h sectionem non habent (rete extra scopum): nomina eorum
 * non declarantur.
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
#define ENOEXEC     8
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
#define EACCES 13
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

/* <sectio caput="sys/locking.h" propria="verum"/> sys/locking.h et
 * nomina bibliothecae C Microsoft CUM LINEA SUBDUCTA quae corpora
 * Windows bibliothecarum domus vocant (M6 2b.2; lib/filum.c,
 * lib/credo.c). Valores sub cl 19.52 mensi. */
#define _LK_UNLCK 0
#define _LK_LOCK  1
#define _LK_NBLCK 2
#define _LK_RLCK  3
#define _LK_NBRLCK 4
#define _O_RDONLY 0
#define _O_WRONLY 1
#define _O_RDWR   2
#define _O_APPEND 8
#define _O_CREAT  256
#define _O_TRUNC  512
#define _O_EXCL   1024
#define _O_TEXT   16384
#define _O_BINARY 32768
#define _O_NOINHERIT 128
#define _S_IFMT   0170000
#define _S_IFDIR  0040000
#define _S_IFREG  0100000
#define _S_IREAD  0000400
#define _S_IWRITE 0000200
#define _S_IEXEC  0000100
#define _WRITE_ABORT_MSG  1
#define _CALL_REPORTFAULT 2
int
_open (
    const char* via,
           int  vexilla, ...);
int
_close (
    int fossa);
int
_write (
             int  fossa,
      const void* datum,
    unsigned int  mensura);
int
_dup (
    int fossa);
int
_dup2 (
    int fossa_vetus,
    int fossa_nova);
int
_commit (
    int fossa);
long
_lseek (
     int fossa,
    long offset,
     int origo);
int
_locking (
     int fossa,
     int modus,
    long octeti);
int
_chmod (
    const char* via,
           int  modus);
int
_unlink (
    const char* via);
int
_mkdir (
    const char* via);
int
_rmdir (
    const char* via);
char*
_getcwd (
    char* alveus,
     int  capacitas);
int
_getpid (void);
int
_putenv_s (
    const char* titulus,
    const char* valor);
int
_stricmp (
    const char* a,
    const char* b);
unsigned int
_set_abort_behavior (
    unsigned int vexilla,
    unsigned int persona);

/* <sectio caput="windows.h" propria="verum"/> windows.h - PARS quam
 * corpora Windows bibliothecarum NUCLEI poscunt (M6 2b.2, decretum
 * B1: lib/credo.c, lib/credo_windows.h, lib/filum.c, lib/via.c,
 * lib/iter_directoria.c, lib/lectiones.c,
 * lib/memoria_processus_windows.c). NON caput totum: nomen Win32 hic
 * non declaratum demissionem plagulae frangit (typus, constans) aut
 * ad vocationem sistit (functio). Formae, offsets, valores et
 * signaturae sub cl 19.52 mensi et per officina/auspex_posix.sh
 * certificati. HANDLE monstrator est; DWORD et LONG 'long' XXXII
 * bitorum sunt (forma Windows). ULARGE_INTEGER et LARGE_INTEGER
 * membrum NOMINATUM 'u' solum ferunt: structura sine nomine (forma
 * Microsoft) C89 non est - codex domus 'x.u.LowPart' scribit. */
typedef int                BOOL;
typedef unsigned char      BYTE;
typedef unsigned short     WORD;
typedef unsigned long      DWORD;
typedef long               LONG;
typedef unsigned long      ULONG;
typedef unsigned char*     PUCHAR;
typedef unsigned int       UINT;
typedef long long          LONGLONG;
typedef unsigned long long ULONGLONG;
typedef unsigned long long ULONG_PTR;
typedef unsigned long long SIZE_T;
typedef void*              HANDLE;
typedef void*              LPVOID;
typedef char*              LPSTR;
typedef const char*        LPCSTR;
typedef DWORD*             LPDWORD;
typedef struct HINSTANCE__* HMODULE;
typedef unsigned long long DWORD_PTR;
typedef struct _PROC_THREAD_ATTRIBUTE_LIST*
    LPPROC_THREAD_ATTRIBUTE_LIST;

#define TRUE  1
#define FALSE 0
#define MAX_PATH 260
#define INFINITE 0xFFFFFFFFUL
#define INVALID_HANDLE_VALUE ((HANDLE)(long long)-1)
#define INVALID_FILE_ATTRIBUTES ((DWORD)-1)
#define ERROR_FILE_NOT_FOUND 2L
#define ERROR_PATH_NOT_FOUND 3L
#define FILE_ATTRIBUTE_READONLY      0x00000001
#define FILE_ATTRIBUTE_DIRECTORY     0x00000010
#define FILE_ATTRIBUTE_REPARSE_POINT 0x00000400
#define FILE_MAP_ALL_ACCESS 0x000F001F
#define PAGE_READWRITE 0x04
#define MOVEFILE_REPLACE_EXISTING 0x00000001
#define JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE 0x00002000
#define PROCESS_VM_READ 0x0010
#define PROCESS_QUERY_LIMITED_INFORMATION 0x1000
#define SEM_FAILCRITICALERRORS 0x0001
#define SEM_NOGPFAULTERRORBOX  0x0002
#define SEM_NOOPENFILEERRORBOX 0x8000
#define WAIT_OBJECT_0 0x00000000L
#define WAIT_TIMEOUT  258L
#define ERROR_ACCESS_DENIED     5L
#define ERROR_NOT_ENOUGH_MEMORY 8L
#define ERROR_INVALID_NAME      123L
#define ERROR_BAD_EXE_FORMAT    193L
#define ERROR_MORE_DATA         234L
#define ERROR_DIRECTORY         267L
#define STILL_ACTIVE            259
#define GENERIC_READ            0x80000000UL
#define FILE_SHARE_READ         0x00000001
#define FILE_SHARE_WRITE        0x00000002
#define OPEN_EXISTING           3
#define HANDLE_FLAG_INHERIT     0x00000001
#define STARTF_USESTDHANDLES    0x00000100
#define CREATE_SUSPENDED        0x00000004
#define EXTENDED_STARTUPINFO_PRESENT      0x00080000
#define PROC_THREAD_ATTRIBUTE_HANDLE_LIST 0x00020002

typedef struct _FILETIME {
    DWORD dwLowDateTime;
    DWORD dwHighDateTime;
} FILETIME, *LPFILETIME;

typedef union _ULARGE_INTEGER {
    struct {
        DWORD LowPart;
        DWORD HighPart;
    } u;
    ULONGLONG QuadPart;
} ULARGE_INTEGER;

typedef union _LARGE_INTEGER {
    struct {
        DWORD LowPart;
         LONG HighPart;
    } u;
    LONGLONG QuadPart;
} LARGE_INTEGER;

typedef struct _WIN32_FIND_DATAA {
       DWORD dwFileAttributes;
    FILETIME ftCreationTime;
    FILETIME ftLastAccessTime;
    FILETIME ftLastWriteTime;
       DWORD nFileSizeHigh;
       DWORD nFileSizeLow;
       DWORD dwReserved0;
       DWORD dwReserved1;
        char cFileName[260];
        char cAlternateFileName[14];
} WIN32_FIND_DATAA, *LPWIN32_FIND_DATAA;

typedef struct _WIN32_FILE_ATTRIBUTE_DATA {
       DWORD dwFileAttributes;
    FILETIME ftCreationTime;
    FILETIME ftLastAccessTime;
    FILETIME ftLastWriteTime;
       DWORD nFileSizeHigh;
       DWORD nFileSizeLow;
} WIN32_FILE_ATTRIBUTE_DATA;

typedef enum _GET_FILEEX_INFO_LEVELS {
    GetFileExInfoStandard = 0
} GET_FILEEX_INFO_LEVELS;

typedef struct _SECURITY_ATTRIBUTES {
     DWORD nLength;
    LPVOID lpSecurityDescriptor;
      BOOL bInheritHandle;
} SECURITY_ATTRIBUTES, *LPSECURITY_ATTRIBUTES;

typedef struct _STARTUPINFOA {
     DWORD  cb;
     LPSTR  lpReserved;
     LPSTR  lpDesktop;
     LPSTR  lpTitle;
     DWORD  dwX;
     DWORD  dwY;
     DWORD  dwXSize;
     DWORD  dwYSize;
     DWORD  dwXCountChars;
     DWORD  dwYCountChars;
     DWORD  dwFillAttribute;
     DWORD  dwFlags;
      WORD  wShowWindow;
      WORD  cbReserved2;
      BYTE* lpReserved2;
    HANDLE  hStdInput;
    HANDLE  hStdOutput;
    HANDLE  hStdError;
} STARTUPINFOA, *LPSTARTUPINFOA;

typedef struct _STARTUPINFOEXA {
                    STARTUPINFOA StartupInfo;
    LPPROC_THREAD_ATTRIBUTE_LIST lpAttributeList;
} STARTUPINFOEXA;

typedef struct _OVERLAPPED* LPOVERLAPPED;

typedef struct _PROCESS_INFORMATION {
    HANDLE hProcess;
    HANDLE hThread;
     DWORD dwProcessId;
     DWORD dwThreadId;
} PROCESS_INFORMATION, *LPPROCESS_INFORMATION;

typedef struct _IO_COUNTERS {
    ULONGLONG ReadOperationCount;
    ULONGLONG WriteOperationCount;
    ULONGLONG OtherOperationCount;
    ULONGLONG ReadTransferCount;
    ULONGLONG WriteTransferCount;
    ULONGLONG OtherTransferCount;
} IO_COUNTERS;

typedef struct _JOBOBJECT_BASIC_LIMIT_INFORMATION {
    LARGE_INTEGER PerProcessUserTimeLimit;
    LARGE_INTEGER PerJobUserTimeLimit;
            DWORD LimitFlags;
           SIZE_T MinimumWorkingSetSize;
           SIZE_T MaximumWorkingSetSize;
            DWORD ActiveProcessLimit;
        ULONG_PTR Affinity;
            DWORD PriorityClass;
            DWORD SchedulingClass;
} JOBOBJECT_BASIC_LIMIT_INFORMATION;

typedef struct _JOBOBJECT_EXTENDED_LIMIT_INFORMATION {
    JOBOBJECT_BASIC_LIMIT_INFORMATION BasicLimitInformation;
                          IO_COUNTERS IoInfo;
                               SIZE_T ProcessMemoryLimit;
                               SIZE_T JobMemoryLimit;
                               SIZE_T PeakProcessMemoryUsed;
                               SIZE_T PeakJobMemoryUsed;
} JOBOBJECT_EXTENDED_LIMIT_INFORMATION;

typedef struct _JOBOBJECT_BASIC_PROCESS_ID_LIST {
        DWORD NumberOfAssignedProcesses;
        DWORD NumberOfProcessIdsInList;
    ULONG_PTR ProcessIdList[1];
} JOBOBJECT_BASIC_PROCESS_ID_LIST;

typedef enum _JOBOBJECTINFOCLASS {
    JobObjectBasicProcessIdList       = 3,
    JobObjectExtendedLimitInformation = 9
} JOBOBJECTINFOCLASS;

BOOL
CloseHandle (
    HANDLE ansa);
DWORD
GetLastError (void);
void
Sleep (
    DWORD millisecunda);
DWORD
GetTickCount (void);
void
GetSystemTimeAsFileTime (
    LPFILETIME tempus);
BOOL
QueryPerformanceCounter (
    LARGE_INTEGER* pulsus);
BOOL
QueryPerformanceFrequency (
    LARGE_INTEGER* frequentia);
UINT
SetErrorMode (
    UINT modus);
LONG
InterlockedExchange (
    LONG volatile* scopus,
             LONG  valor);
DWORD
GetCurrentProcessId (void);
HANDLE
GetCurrentProcess (void);
LPSTR
GetCommandLineA (void);
DWORD
GetModuleFileNameA (
    HMODULE modulus,
      LPSTR alveus,
      DWORD capacitas);
DWORD
GetFileAttributesA (
    LPCSTR via);
BOOL
GetFileAttributesExA (
                    LPCSTR via,
    GET_FILEEX_INFO_LEVELS gradus,
                    LPVOID sedes);
BOOL
SetFileAttributesA (
    LPCSTR via,
     DWORD attributa);
DWORD
GetFullPathNameA (
    LPCSTR  via,
     DWORD  capacitas,
     LPSTR  alveus,
     LPSTR* pars_fili);
BOOL
DeleteFileA (
    LPCSTR via);
BOOL
MoveFileExA (
    LPCSTR vetus,
    LPCSTR nova,
     DWORD vexilla);
BOOL
CreateDirectoryA (
                   LPCSTR via,
    LPSECURITY_ATTRIBUTES securitas);
BOOL
RemoveDirectoryA (
    LPCSTR via);
HANDLE
FindFirstFileA (
                LPCSTR exemplar,
    LPWIN32_FIND_DATAA inventum);
BOOL
FindNextFileA (
                HANDLE ansa,
    LPWIN32_FIND_DATAA inventum);
BOOL
FindClose (
    HANDLE ansa);
HANDLE
CreateFileMappingA (
                   HANDLE plagula,
    LPSECURITY_ATTRIBUTES securitas,
                    DWORD tutela,
                    DWORD mensura_alta,
                    DWORD mensura_humilis,
                   LPCSTR titulus);
HANDLE
OpenFileMappingA (
     DWORD accessus,
      BOOL hereditas,
    LPCSTR titulus);
LPVOID
MapViewOfFile (
    HANDLE tabula,
     DWORD accessus,
     DWORD offset_altus,
     DWORD offset_humilis,
    SIZE_T octeti);
HANDLE
CreateJobObjectA (
    LPSECURITY_ATTRIBUTES securitas,
                   LPCSTR titulus);
BOOL
SetInformationJobObject (
                HANDLE opus,
    JOBOBJECTINFOCLASS classis,
                LPVOID datum,
                 DWORD mensura);
BOOL
AssignProcessToJobObject (
    HANDLE opus,
    HANDLE processus);
BOOL
CreateProcessA (
                   LPCSTR programma,
                    LPSTR linea,
    LPSECURITY_ATTRIBUTES securitas_processus,
    LPSECURITY_ATTRIBUTES securitas_fili,
                     BOOL hereditas,
                    DWORD vexilla,
                   LPVOID ambitus,
                   LPCSTR directorium,
           LPSTARTUPINFOA initium,
    LPPROCESS_INFORMATION fructus);
HANDLE
OpenProcess (
    DWORD accessus,
     BOOL hereditas,
    DWORD processus);
BOOL
TerminateProcess (
    HANDLE processus,
      UINT codex);
BOOL
GetExitCodeProcess (
     HANDLE processus,
    LPDWORD codex);
DWORD
WaitForSingleObject (
    HANDLE ansa,
     DWORD millisecunda);
BOOL
QueryUnbiasedInterruptTime (
    ULONGLONG* tempus);
UINT
GetSystemDirectoryA (
    LPSTR alveus,
     UINT capacitas);
BOOL
CreatePipe (
                   HANDLE* legere,
                   HANDLE* scribere,
    LPSECURITY_ATTRIBUTES  securitas,
                    DWORD  mensura);
HANDLE
CreateFileA (
                   LPCSTR via,
                    DWORD accessus,
                    DWORD communio,
    LPSECURITY_ATTRIBUTES securitas,
                    DWORD ratio,
                    DWORD attributa,
                   HANDLE exemplar);
BOOL
ReadFile (
          HANDLE ansa,
          LPVOID alveus,
           DWORD mensura,
         LPDWORD lecta,
    LPOVERLAPPED superpositio);
BOOL
PeekNamedPipe (
     HANDLE fistula,
     LPVOID alveus,
      DWORD mensura,
    LPDWORD lecta,
    LPDWORD parata,
    LPDWORD reliqua);
BOOL
SetHandleInformation (
    HANDLE ansa,
     DWORD larva,
     DWORD vexilla);
BOOL
GetProcessTimes (
        HANDLE processus,
    LPFILETIME creatio,
    LPFILETIME exitus,
    LPFILETIME nucleus,
    LPFILETIME usor);
DWORD
ResumeThread (
    HANDLE filum);
BOOL
QueryInformationJobObject (
                HANDLE opus,
    JOBOBJECTINFOCLASS classis,
                LPVOID datum,
                 DWORD mensura,
               LPDWORD reddita);
BOOL
TerminateJobObject (
    HANDLE opus,
      UINT codex);
BOOL
InitializeProcThreadAttributeList (
    LPPROC_THREAD_ATTRIBUTE_LIST  index,
                           DWORD  numerus,
                           DWORD  vexilla,
                          SIZE_T* mensura);
BOOL
UpdateProcThreadAttribute (
    LPPROC_THREAD_ATTRIBUTE_LIST  index,
                           DWORD  vexilla,
                       DWORD_PTR  attributum,
                          LPVOID  valor,
                          SIZE_T  mensura,
                          LPVOID  prior,
                          SIZE_T* reddita);
void
DeleteProcThreadAttributeList (
    LPPROC_THREAD_ATTRIBUTE_LIST index);

/* <sectio caput="psapi.h" propria="verum"/> psapi.h - memoria
 * processus (lib/memoria_processus_windows.c) */
typedef struct _PROCESS_MEMORY_COUNTERS {
     DWORD cb;
     DWORD PageFaultCount;
    SIZE_T PeakWorkingSetSize;
    SIZE_T WorkingSetSize;
    SIZE_T QuotaPeakPagedPoolUsage;
    SIZE_T QuotaPagedPoolUsage;
    SIZE_T QuotaPeakNonPagedPoolUsage;
    SIZE_T QuotaNonPagedPoolUsage;
    SIZE_T PagefileUsage;
    SIZE_T PeakPagefileUsage;
} PROCESS_MEMORY_COUNTERS, *PPROCESS_MEMORY_COUNTERS;
BOOL
GetProcessMemoryInfo (
                      HANDLE processus,
    PPROCESS_MEMORY_COUNTERS numeri,
                       DWORD mensura);

/* <sectio caput="bcrypt.h" propria="verum"/> bcrypt.h - octeti
 * fortuiti systematis (lib/fortuita.c) */
typedef LONG  NTSTATUS;
typedef void* BCRYPT_ALG_HANDLE;

#define BCRYPT_USE_SYSTEM_PREFERRED_RNG 2

NTSTATUS
BCryptGenRandom (
    BCRYPT_ALG_HANDLE algorithmus,
               PUCHAR alveus,
                ULONG mensura,
                ULONG vexilla);
