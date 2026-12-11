/* Test facility scaffolding.

   Copyright (C) 2009-2015 Free Software Foundation, Inc.

   This file is part of the Decimal Floating Point C Library.

   Author(s): Ryan S. Arnold <rsa@us.ibm.com>

   The Decimal Floating Point C Library is free software; you can
   redistribute it and/or modify it under the terms of the GNU Lesser
   General Public License version 2.1.

   The Decimal Floating Point C Library is distributed in the hope that
   it will be useful, but WITHOUT ANY WARRANTY; without even the implied
   warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See
   the GNU Lesser General Public License version 2.1 for more details.

   You should have received a copy of the GNU Lesser General Public
   License version 2.1 along with the Decimal Floating Point C Library;
   if not, write to the Free Software Foundation, Inc., 51 Franklin
   Street, Fifth Floor, Boston, MA 02110-1301 USA.

   Please see libdfp/COPYING.txt for more information.  */


#include <stdio.h>

static int fail = 0;
static int testnum = 0;
static int verbose = 1; // TODO: Old tests are verbose, update tests to accept a verbose option.

/* String compare macros  */
#ifndef _SC
#include <string.h>
#include <stdarg.h>
#include <math.h>
#include <limits.h> /* For CHAR_MAX.  */

/* Generally don't invoke this directly unless you already have __LINE__ set in
 * a variable and want _SC_P to output it.  The name stands for Compare with
 * Position.  */
#define _SC_P(f,l,x,y) do { \
  ++testnum; \
  if(strcmp(x,y)) { \
    fprintf(stdout, "%-3d Error:   Expected: \"%s\"\n             Result:   \"%s\"\n    in: %s:%d.\n\n", testnum,x,y,f,l); \
    ++fail; \
  } else if (verbose) { \
    fprintf(stdout, "%-3d Success: Expected: \"%s\"\n             Result:   \"%s\"\n    in: %s:%d.\n\n", testnum,x,y,f,l); \
  } \
} while (0)

#define _SC(x,y) _SC_P (__FILE__,__LINE__,x,y)

#endif /* _SC  */

#ifdef _WANT_OSC
#ifndef __cplusplus
#warning "_WANT_OSC only available #ifdef __cplusplus.  _OSC and _OSC_P use <sstream>."
#else /* __cplusplus  */
#ifndef _OSC
#include <sstream>

#define _OSC_P(f,l,x,y,precision,upper,spec) do {	\
  std::stringstream s;					\
  ios_base::fmtflags flags = s.flags();			\
  if (precision > -1)					\
    s << setprecision(precision);			\
  if (upper == 'u')					\
    flags |= ios::uppercase;				\
  if (spec == 'f')					\
    flags |= ios::fixed;				\
  else if (spec == 'e')					\
    flags |= ios::scientific;				\
  else if (spec == 'a')					\
    flags |= (ios::scientific | ios::fixed);		\
  /* else if (spec == 'g') this is the default.  */	\
  s.flags(flags);					\
  s << y;						\
  _SC_P(f,l,x,s.str().c_str());				\
} while(0)

/* _OSC == Ostream Compare
 *
 * Macro used to compare an ostream (operator<<) invocation with an expected
 * result.
 *
 * X: decimal[32|64|128] value
 * Y: Expected String
 * precision: Desired precision of output (can't exceed
 *            __DEC[32|64|128]_MANT_DIG__.  Equivalent to setprecision(x).
 * upper: 'l' is default.  'u' means uppercase; equivalent to ios::uppercase.
 * spec: 'g' is default.  'e' equivalent to ios::scientific, 'f' equivalent to
 *        ios::fixed, 'a' is equivalent to ios::scientific | ios::fixed.
 *
 * e.g.
 *   _OSC(4.000000000000000e+384DD, "4.000000000000000e384", -1, 'l', 'a');
 *   _OSC(4.000000000000000e+384DD, "4.000000000000000e384", -1, 'l', 'g');
 *   _OSC(4.000000000000000e+384DD, "4.00000e384", -1, 'l', 'f');
 *   _OSC(4.000000000000000e+384DD, "4.00000e384", -1, 'l', 'f');
 *
 * Equivalent to the following example:
 *
 *  _Decimal64 y = -9.999E-3DD;
 *  std::stringstream s;
 *  ios_base::fmtflags flags = s.flags();
 *  flags |= ios::fixed
 *  flags |= ios::upper
 *  s.flags(flags);
 *  s << y;
 */
#define _OSC(x,y,precision,upper,spec) _OSC_P (__FILE__,__LINE__,x,y,precision,upper,spec)
#endif /* _OSC  */
#endif /* __cplusplus  */
#endif /* _WANT_OSC */

#ifdef _WANT_ISC
#ifndef __cplusplus
#warning "_WANT_ISC only available #ifdef __cplusplus.  _ISC and _ISC_P use <sstream>."
#else /* __cplusplus  */
#ifndef _ISC
#include <sstream>
#define _WANT_VC 1

#define _ISC_P(f,l,x,y,z,length,fmt) do {			\
  std::stringstream s;						\
  /* Clear the stringstream.  */				\
  s.str(std::string());						\
  /* Push the string to test onto the stream.  */		\
  s << y;							\
  								\
  std::stringstream::pos_type expectedPosition { 		\
    s.tellg() 							\
      + static_cast<std::stringstream::pos_type>(length) 	\
  };								\
  								\
  /* invoke operator>>(istream &,decimal[32|64|128] &)  */	\
  s >> z;							\
  /* this clear should not be needed, pending operator<< fix */	\
  s.clear(); 							\
  								\
  /* Ensure that the stream is in the expected position  */	\
  std::stringstream::pos_type position {s.tellg()}; 		\
  if ( position != expectedPosition ) 				\
    { 								\
      std::cerr							\
        << std::left << std::setw(3) << testnum << std::right	\
        << " Error:   Expected stream position: " 		\
        << expectedPosition << "\n";				\
      std::cerr 						\
        << "              Result stream position:   " 		\
        << position << "\n";					\
      fprintf (stderr, "in: %s:%i\n\n", f, l);			\
      ++fail; 							\
    }								\
  								\
  _VC_P_CPP(f,l,x,z,fmt);					\
} while(0)

/* _ISC == Istream Compare
 *
 * Macro used to compare an istream (operator>>) invocation with an expected
 * result.
 *
 * X: Expected decimal[32|64|128] value
 * Y: Input string
 * Z: Input temp decimal[32|64|128] used to store the result
 * fmt: format string for the decimal type.
 * e.g.
 *   _ISC("-0.009999",-9.999E-3DD,z,fmt);
 *
 * Equivalent to the following example:
 *
 */
#define _ISC(x,y,z,length,fmt) _ISC_P (__FILE__,__LINE__,x,y,z,length,fmt)
#endif /* _ISC  */
#endif /* __cplusplus  */
#endif /* _WANT_ISC */


#ifdef _WANT_PC
static char buf[1024];
#ifndef _PC

/* _PC == Printf_dfp Compare with Position  */
#define _PC_P(f,l,x,y,args...) do { \
  size_t __tmp; \
  memset(buf,'\0',sizeof(buf)); \
  /* Invokes printf dfp.  */  \
  __tmp = sprintf(buf, y, ##args); \
  _SC_P(f,l,x,buf); \
  if (__tmp != strlen(x)) { \
    fprintf(stdout, "%-3d Error: fprintf didn't return the correct size." \
	    "  Expected: \"%zd\"\n           " \
	    "  Result:   \"%zd\"\n    in: %s:%d.\n\n", \
	    testnum,strlen(x),__tmp,f,l); \
    ++fail; \
  } \
} while (0)

/* _SFC == strfromdN Compare with Position  */
#define _SFC_P_N(f,l,x,fmt,fn,d,n,len) do { \
  size_t __tmp; \
  memset(buf,'\0',sizeof(buf)); \
  /* Invokes printf dfp.  */  \
  __tmp = fn(buf, n, fmt, d); \
  _SC_P(f,l,x,buf); \
  if (__tmp != len) { \
    fprintf(stdout, "%-3d Error: " #fn " didn't return the correct size." \
	    "  Expected: \"%zd\"\n           " \
	    "  Result:   \"%zd\"\n    in: %s:%d.\n\n", \
	    testnum,len,__tmp,f,l); \
    ++fail; \
  } \
} while (0)

#define _SFC_P(f,l,x,fmt,fn,d) _SFC_P_N(f,l,x,fmt,fn,d,sizeof(buf),strlen(x))

/* Test strfromdN with an arbitray buffer of size 0.  */
#define _SFC_P_NULL(f,l,mybuf,fmt,fn,d,len) do { \
  size_t __tmp; \
  __tmp = fn(mybuf, 0, fmt, d); \
  testnum++; \
  if (__tmp != len) { \
    fprintf(stdout, "%-3d Error: " #fn " didn't return the correct size." \
	    "  Expected: \"%zd\"\n  " \
	    "  Result:   \"%zd\"\n    in: %s:%d.\n\n", \
	    testnum,len,__tmp,f,l); \
    ++fail; \
  } else if (verbose) { \
    fprintf(stdout, "%-3d Success: " #fn \
	    "  Expected: \"%zd\"\n  " \
	    "  Result:   \"%zd\"\n    in: %s:%d.\n\n", \
	    testnum,len,__tmp,f,l); \
  } \
} while (0)

/* _PC == Printf_dfp Compare
 *
 * Variadic macro used to compare a printf invocation with an expected result.
 *
 * X: Expected String
 * Y: Format String
 * ...: Argument list
 *
 * Use it like you'd use printf, except you include an 'expected result' string
 * to precede everything.
 *
 * e.g.
 *   _PC("0.000033333","%DDf.\n", (_Decimal128) 0.00033333DL);
 *
 */
#define _PC(x,y,...) _PC_P (__FILE__,__LINE__,x,y,__VA_ARGS__)
#endif /* _PC  */
#endif /* _WANT_PC  */

/* Approximate Value Compare (takes a variation limit)  */
#ifdef _WANT_AVC
static char bufx[512];
static char bufy[512];
static char bufz[512];
#ifndef _AVC
/* _AVC_P == Approximate Value Compare with Position  */
#define _AVC_P(f,l,x,y,lim,fmt,lfmt) do { \
  ++testnum; \
  memset(bufx,'\0',512); \
  memset(bufy,'\0',512); \
  memset(bufz,'\0',512); \
  /* Invokes printf dfp.  */  \
  sprintf(bufx, fmt, x); \
  sprintf(bufy, fmt, y); \
  sprintf(bufz, lfmt, lim); \
  if((y < (x-lim)) && (x > (y+lim))) { \
    fprintf(stdout, "%-3d Error: Expected: \"%s\"\n", testnum, bufx); \
    fprintf(stdout, "             Result: \"%s\"\n", bufy); \
    fprintf(stdout, "                lim: \"%s\"\n", bufz); \
    fprintf(stdout, "    in: %s:%d.\n\n", f,l); \
    ++fail; \
  } else if (verbose) { \
    fprintf(stdout, "%-3d Success: Expected: \"%s\"\n", testnum, bufx); \
    fprintf(stdout, "               Result: \"%s\"\n", bufy); \
    fprintf(stdout, "                  lim: \"%s\"\n", bufz); \
    fprintf(stdout, "    in: %s:%d.\n\n", f,l); \
  } \
} while (0)

/* _AVC == Approximate Value Compare
 *
 * Macro used to compare the result of an operation against an approximate expected result.
 * X: Expected Value
 * Y: Actual Value
 * lim: The variation +/- from the expected that the actual can fall into for a
 * "success"
 */
#define _AVC(x,y,lim, fmt,lfmt) _AVC_P (__FILE__,__LINE__,x,y,lim, fmt,lfmt)
#endif /* _AVC  */
#endif /* _WANT_AVC  */

#ifdef _WANT_VC
static char bufx[512];
static char bufy[512];
#ifndef _VC
/* _VC_P == Value Compare with Position  */
#define _VC_P(f,l,x,y,fmt) do {                                 \
  ++testnum;                                                    \
  memset(bufx,'\0',512);                                        \
  memset(bufy,'\0',512);                                        \
  /* Invokes printf dfp.  */                                    \
  sprintf(bufx, fmt, x);                                        \
  sprintf(bufy, fmt, y);                                        \
  if ((isnan(x) && isnan(y)) ||                                 \
      (x == y))                                                 \
    {                                                           \
      if (verbose) {                                            \
        fprintf (stdout, "%-3d Success: Expected: \"%s\"\n",    \
          testnum, bufx);                                       \
        fprintf (stdout, "              Result:   \"%s\"\n",    \
          bufy);                                                \
        fprintf (stdout, "in: %s:%i\n\n", f, l);                \
      }                                                         \
    }                                                           \
  else                                                          \
    {                                                           \
      fprintf (stdout, "%-3d Error:   Expected: \"%s\"\n",      \
        testnum, bufx);                                         \
      fprintf (stdout, "              Result:   \"%s\"\n",      \
        bufy);                                                  \
      fprintf (stdout, "in: %s:%i\n\n", f, l);                  \
      ++fail;                                                   \
    }                                                           \
} while (0)

/* _VC_P_CPP == Value Compare with Position for C++ types  */
#define _VC_P_CPP(f,l,x,y,fmt) do {                             \
  ++testnum;                                                    \
  memset(bufx,'\0',512);                                        \
  memset(bufy,'\0',512);                                        \
  /* Invokes printf dfp.  */                                    \
  sprintf(bufx, fmt, x);                                        \
  sprintf(bufy, fmt, y);                                        \
  if ((isnan(x.__getval()) && isnan(y.__getval())) ||           \
      (x == y))                                                 \
    {                                                           \
      if (verbose) {                                            \
        fprintf (stdout, "%-3d Success: Expected: \"%s\"\n",    \
          testnum, bufx);                                       \
        fprintf (stdout, "              Result:   \"%s\"\n",    \
          bufy);                                                \
        fprintf (stdout, "in: %s:%i\n\n", f, l);                \
      }                                                         \
    }                                                           \
  else                                                          \
    {                                                           \
      fprintf (stdout, "%-3d Error:   Expected: \"%s\"\n",      \
        testnum, bufx);                                         \
      fprintf (stdout, "              Result:   \"%s\"\n",      \
        bufy);                                                  \
      fprintf (stdout, "in: %s:%i\n\n", f, l);                  \
    }                                                           \
} while (0)

/* _VC == Value Compare
 *
 * Macro used to compare the result of an operation against an expected result.
 * X: Expected Value
 * Y: Actual Value
 */
#define _VC(x,y,fmt) _VC_P (__FILE__,__LINE__,x,y,fmt)
#endif /* _VC  */
#endif /* _WANT_VC  */

#ifdef _WANT_QC
#include <math.h> /* To pick up __dfp_compatible().  */

/* Provide a polymorphic quantize() function.  */
#define quantize(x) \
  (!__dfp_compatible(x)							      \
    ? DEC_NAN								      \
    : (sizeof (x) == sizeof (_Decimal128)				      \
      ? quantized128(x)							      \
      : (sizeof (x) == sizeof (_Decimal64)				      \
	? quantized64(x)						      \
	: quantized32(x)))						      \
  )

/* TODO: Finish this.  It doesn't do anything yet.  The purpose is to be able to
 * get the result in the expected precision.  */
static char bufx[512];
static char bufy[512];
#ifndef _QC
/* _QC_P == Quantize Compare with Position  */
#define _QC_P(f,l,x,y,fmt,type) do { \
  ++testnum; \
  memset(bufx,'\0',512); \
  memset(bufy,'\0',512); \
  /* Invokes printf dfp.  */  \
  sprintf(bufx, fmt, x); \
  sprintf(bufy, fmt, y); \
  if(x!=y) { \
    fprintf(stdout, "%-3d Error:   Expected: \"%s\"\n             Result:    \"%s\"\n    in: %s:%d.\n\n", testnum, bufx,bufy,f,l); \
    ++fail; \
  } else if (verbose) { \
    fprintf(stdout, "%-3d Success: Expected: \"%s\"\n             Result:    \"%s\"\n    in: %s:%d.\n\n", testnum, bufx,bufy,f,l); \
  } \
} while (0)

/* _QC == Quantize Compare
 *
 * Macro used to compare the result of an operation against an expected result.
 * X: Expected Value
 * Y: Actual Value
 */
#define _QC(x,y,fmt) _QC_P (__FILE__,__LINE__,x,y,fmt)
#endif /* _QC  */
#endif /* _WANT_QC  */



#ifdef _WANT_DC
static char dbuf[512];
#ifndef _DC
/* _DC == Decoded[32|64|128] Compare
 */

/* Pick up the decoded[32|64|128] prototypes.  */
#include "decode.h"

/* _DC_P == decoded[32|64|128] Compare with Position.  Use this if the position
 * is pre-determined.  Don't call this on Non-_Decimal values.  The outcome is
 * undefined.  */
#define _DC_P(f,l,x,y) do { \
  memset(dbuf,'\0',512); \
  /* Invoke the correct decoded{32|64|128]() based on arg size.  */ \
  (sizeof (y) == sizeof (_Decimal128)? decoded128(y,&dbuf[0]): \
    (sizeof (y) == sizeof (_Decimal64)? decoded64(y,&dbuf[0]): \
       decoded32(y,&dbuf[0]))); \
  _SC_P(f,l,x,dbuf); \
} while (0)

/* _DC == decoded[32|64|128] Compare
 *
 * Macro used to compare a decoded[32|64|128]() invocation with an
 * expected result.
 *
 * X: Expected decoded[32|64|128] Output String
 * Y: _Decimal[32|64|128] Argument
 *
 * It is like decoded[32|64|128], except you include an 'expected
 * result' string to precede everything and you don't need to define a buffer.
 *
 * e.g.
 *   _DC("+0,000,000,000,000,000,000,000,000,000,000,100E-2", (_Decimal128) 1.00DL);
 *
 */
#define _DC(x,y) _DC_P (__FILE__,__LINE__,x,y)
#endif /* _DC  */
#endif /* _WANT_DC  */


#ifndef _REPORT
/* Don't print anything if there are no failures.  */
#define _REPORT() do { \
    if(fail) { \
      fprintf(stdout, "Found %d failures.\n", fail); \
    } \
} while (0)

#endif /* _REPORT  */

