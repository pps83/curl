#ifdef __clang__
#pragma clang diagnostic ignored "-Wincompatible-pointer-types-discards-qualifiers"
#endif

#define CURL_DISABLE_CRYPTO_AUTH 1
#define CURL_DISABLE_NTLM 1

#define BUILDING_LIBCURL 1
#define CURL_STATICLIB 1

// Each setting below is on by default; defined as 0 before this file or on the command line, it is switched off
#ifndef CURL_HAVE_ZLIB
#define CURL_HAVE_ZLIB 1
#elif !CURL_HAVE_ZLIB
#undef CURL_HAVE_ZLIB
#endif
#ifndef HAVE_BROTLI
#define HAVE_BROTLI 1
#elif !HAVE_BROTLI
#undef HAVE_BROTLI
#endif
#ifndef HAVE_ZSTD
#define HAVE_ZSTD 1
#elif !HAVE_ZSTD
#undef HAVE_ZSTD
#endif
#ifndef USE_NGHTTP2
#define USE_NGHTTP2 1
#elif !USE_NGHTTP2
#undef USE_NGHTTP2
#endif
#ifdef USE_NGHTTP2
#define NGHTTP2_STATICLIB 1
#endif
#ifndef USE_IPV6
#define USE_IPV6 1
#elif !USE_IPV6
#undef USE_IPV6
#endif
//#define CURLRES_ARES 1
//#define USE_ARES 1
#ifndef ENABLE_WINSSL
#define ENABLE_WINSSL 0 // Windows only
#endif
#if !ENABLE_WINSSL
#define USE_OPENSSL 1
#if __has_include(<openssl/is_awslc.h>)
// Chrome sends an ECH GREASE extension; AWS-LC can, the system OpenSSL builds cannot
#define USE_ECH 1
#define HAVE_SSL_SET1_ECH_CONFIG_LIST 1
#define USE_HTTPSRR 1
#endif
#endif

#ifdef _MSC_VER
#  pragma comment(lib, "bcrypt.lib")
#  pragma comment(lib, "crypt32.lib")
#  pragma comment(lib, "iphlpapi.lib")
#  pragma comment(lib, "ws2_32.lib")
#  pragma comment(lib, "Secur32.lib")
#  pragma warning(disable:4090)

#  if !ENABLE_WINSSL
#    pragma comment(lib, "libcrypto.lib")
#    pragma comment(lib, "libssl.lib")
#  endif // ENABLE_WINSSL
#endif // _MSC_VER

#ifdef __clang__
#define HAVE_BUILTIN_AVAILABLE 1
#pragma clang diagnostic ignored "-Wvarargs"
#else
#define HAVE_BUILTIN_AVAILABLE 0
#endif

#include "curl_setup.h"
#undef HAVE_OPENSSL_SRP
#undef USE_TLS_SRP

#include <stddef.h>
#include <time.h>
#include <wchar.h>
#if defined(_WIN32)
#include <ws2tcpip.h>
#endif

// Since we build with WinXP support definitions required for ALPN are excluded, and as a
// result we end up with a build that does not have ALPN, while curl by default has it enabled.
// Code bellow is relevant portion from platform headers required for ALPN support; libcurl
// also checks at runtime if windows version has required ALPN support.
#ifdef _WIN32
#include "curl_sspi.h"

#define HAS_ALPN 1
#define EXPOSE_SCHANNEL_INTERNAL_STRUCTS

#ifndef SECBUFFER_APPLICATION_PROTOCOLS
#define SECBUFFER_APPLICATION_PROTOCOLS 18  // Lists of application protocol IDs, one per negotiation extension

// win8.1 or greater
#define SECPKG_ATTR_APPLICATION_PROTOCOL 35

typedef enum _SEC_APPLICATION_PROTOCOL_NEGOTIATION_EXT
{
    SecApplicationProtocolNegotiationExt_None,
    SecApplicationProtocolNegotiationExt_NPN,
    SecApplicationProtocolNegotiationExt_ALPN
} SEC_APPLICATION_PROTOCOL_NEGOTIATION_EXT, *PSEC_APPLICATION_PROTOCOL_NEGOTIATION_EXT;

typedef enum _SEC_APPLICATION_PROTOCOL_NEGOTIATION_STATUS
{
    SecApplicationProtocolNegotiationStatus_None,
    SecApplicationProtocolNegotiationStatus_Success,
    SecApplicationProtocolNegotiationStatus_SelectedClientOnly
} SEC_APPLICATION_PROTOCOL_NEGOTIATION_STATUS, *PSEC_APPLICATION_PROTOCOL_NEGOTIATION_STATUS;

#define MAX_PROTOCOL_ID_SIZE 0xff

typedef struct _SecPkgContext_ApplicationProtocol
{
    SEC_APPLICATION_PROTOCOL_NEGOTIATION_STATUS ProtoNegoStatus; // Application  protocol negotiation status
    SEC_APPLICATION_PROTOCOL_NEGOTIATION_EXT ProtoNegoExt;       // Protocol negotiation extension type corresponding to this protocol ID
    unsigned char ProtocolIdSize;                                // Size in bytes of the application protocol ID
    unsigned char ProtocolId[MAX_PROTOCOL_ID_SIZE];              // Byte string representing the negotiated application protocol ID
} SecPkgContext_ApplicationProtocol, *PSecPkgContext_ApplicationProtocol;

#endif /* SECBUFFER_APPLICATION_PROTOCOLS */
#endif /* _WIN32 */

//static assert
typedef char __curl_test_size_t[(sizeof(size_t) == SIZEOF_SIZE_T) ? 1 : -1];
typedef char __curl_test_time_t[(sizeof(time_t) == SIZEOF_TIME_T) ? 1 : -1];
typedef char __curl_test_off_t[(sizeof(off_t) == SIZEOF_OFF_T) ? 1 : -1];
typedef char __curl_test_curl_off_t[(sizeof(curl_off_t) == SIZEOF_CURL_OFF_T) ? 1 : -1];
typedef char __curl_test_long[(sizeof(long) == SIZEOF_LONG) ? 1 : -1];
typedef char __curl_test_int[(sizeof(int) == SIZEOF_INT) ? 1 : -1];

#include "lib/altsvc.c"
#include "lib/api.c"
#include "lib/bufq.c"
#include "lib/bufref.c"
#include "lib/cf-h1-proxy.c"
#include "lib/cf-h2-proxy.c"
#include "lib/cf-haproxy.c"
#include "lib/cf-ip-happy.c"
#include "lib/cf-https-connect.c"
#include "lib/cf-recvbuf.c"
#include "lib/cf-setup.c"
#include "lib/cf-socket.c"
#include "lib/cfilters.c"
#include "lib/conncache.c"
#include "lib/connect.c"
#include "lib/content_encoding.c"
#include "lib/cookie.c"
#include "lib/creds.c"
#include "lib/cshutdn.c"
#include "lib/curl_addrinfo.c"
#include "lib/curl_ed25519.c"
#include "lib/curl_fnmatch.c"
#include "lib/curl_fopen.c"
#include "lib/curl_get_line.c"
#include "lib/curl_gethostname.c"
#include "lib/curl_gssapi.c"
#include "lib/curl_memrchr.c"
#include "lib/curl_range.c"
#include "lib/curl_refcount.c"
#include "lib/curl_sasl.c"
#include "lib/curl_sha512_256.c"
#include "lib/curl_share.c"
#include "lib/curl_sspi.c"
#include "lib/curl_threads.c"
#include "lib/curl_trc.c"
#include "lib/cw-out.c"
#include "lib/cw-pause.c"
#include "lib/dllmain.c"
#include "lib/dynhds.c"
#include "lib/easy.c"
#include "lib/escape.c"
#include "lib/fileinfo.c"
#include "lib/formdata.c"
#include "lib/frzn_strs.c"
#include "lib/ftplistparser.c"
#include "lib/getenv.c"
#include "lib/getinfo.c"
#include "lib/hash.c"
#include "lib/headers.c"
#include "lib/hmac.c"
#include "lib/hsts.c"
#include "lib/http.c"
#include "lib/http1.c"
#include "lib/http2.c"
#include "lib/http_aws_sigv4.c"
#include "lib/http_chunks.c"
#include "lib/http_digest.c"
#include "lib/http_httpsig.c"
#include "lib/http_negotiate.c"
#include "lib/http_proxy.c"
#include "lib/idn.c"
#include "lib/if2ip.c"
#if __has_include("lib/impersonate.c") // curl-impersonate's patch
#include "lib/impersonate.c"
#endif
#include "lib/llist.c"
#include "lib/md5.c"
#include "lib/memdebug.c"
#include "lib/mime.c"
#include "lib/mprintf.c"
#include "lib/multi.c"
#include "lib/multi_ev.c"
#include "lib/multi_ntfy.c"
#include "lib/netrc.c"
#include "lib/ngh2_shim.c"
#include "lib/openldap.c"
#include "lib/parsedate.c"
#include "lib/peer.c"
#include "lib/pingpong.c"
#include "lib/progress.c"
#include "lib/protocol.c"
#include "lib/proxy.c"
#include "lib/ptrarray.c"
#include "lib/rand.c"
#include "lib/ratelimit.c"
#include "lib/request.c"
#include "lib/select.c"
#include "lib/sendf.c"
#include "lib/setopt.c"
#include "lib/sha256.c"
#include "lib/slist.c"
#include "lib/socketpair.c"
#include "lib/socks.c"
#include "lib/socks_gssapi.c"
#include "lib/socks_sspi.c"
#include "lib/splay.c"
#include "lib/strcase.c"
#include "lib/strequal.c"
#include "lib/strerror.c"
#include "lib/thrdpool.c"
#include "lib/thrdqueue.c"
#include "lib/transfer.c"
#include "lib/u32_ptrset.c"
#include "lib/u8_strset.c"
#include "lib/uint-bset.c"
#include "lib/uint-spbset.c"
#include "lib/uint-table.c"
#include "lib/url.c"
#include "lib/urlapi.c"
#include "lib/version.c"
#include "lib/ws.c"

#include "lib/curlx/base64.c"
#include "lib/curlx/basename.c"
#include "lib/curlx/dynbuf.c"
#include "lib/curlx/inet_pton.c"
#include "lib/curlx/inet_ntop.c"
#include "lib/curlx/multibyte.c"
#include "lib/curlx/nonblock.c"
#include "lib/curlx/snprintf.c"
#include "lib/curlx/strcopy.c"
#include "lib/curlx/strdup.c"
#include "lib/curlx/strerr.c"
#include "lib/curlx/strparse.c"
#include "lib/curlx/timediff.c"
#include "lib/curlx/timeval.c"
#include "lib/curlx/version_win32.c"
#include "lib/curlx/win32-fopen.c"
#include "lib/curlx/winapi.c"
#include "lib/curlx/wait.c"
#include "lib/curlx/warnless.c"

#include "lib/vauth/cleartext.c"
#include "lib/vauth/cram.c"
#include "lib/vauth/digest.c"
#include "lib/vauth/digest_sspi.c"
#include "lib/vauth/krb5_gssapi.c"
#include "lib/vauth/krb5_sspi.c"
#include "lib/vauth/oauth2.c"
#include "lib/vauth/spnego_gssapi.c"
#include "lib/vauth/spnego_sspi.c"
#include "lib/vauth/vauth.c"

#include "lib/vdns/asyn-ares.c"
#include "lib/vdns/asyn-base.c"
#include "lib/vdns/asyn-thrdd.c"
#include "lib/vdns/cf-dns.c"
#include "lib/vdns/dnscache.c"
#include "lib/vdns/doh.c"
#include "lib/vdns/hostip.c"
#include "lib/vdns/hostip4.c"
#include "lib/vdns/hostip6.c"
#include "lib/vdns/httpsrr.c"

#include "lib/vquic/capsule.c"
#include "lib/vquic/cf-capsule.c"
#include "lib/vquic/cf-ngtcp2-cmn.c"
#include "lib/vquic/cf-ngtcp2-proxy.c"
#include "lib/vquic/cf-ngtcp2.c"
#include "lib/vquic/cf-quiche.c"
#include "lib/vquic/ngtcp2_shim.c"
#include "lib/vquic/vquic-tls.c"
#include "lib/vquic/vquic.c"

#include "lib/vtls/cipher_suite.c"
#include "lib/vtls/gtls.c"
#include "lib/vtls/hostcheck.c"
#include "lib/vtls/keylog.c"
#include "lib/vtls/mbedtls.c"
#include "lib/vtls/openssl.c"
#include "lib/vtls/schannel.c"
#include "lib/vtls/schannel_verify.c"
#include "lib/vtls/vtls.c"
#include "lib/vtls/vtls_config.c"
#include "lib/vtls/vtls_scache.c"
#include "lib/vtls/x509asn1.c"
