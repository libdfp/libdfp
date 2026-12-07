/* Test the decimal printf rounding-direction handling.

   This file is part of the Decimal Floating Point C Library.

   The Decimal Floating Point C Library is free software; you can
   redistribute it and/or modify it under the terms of the GNU Lesser
   General Public License version 2.1.

   The Decimal Floating Point C Library is distributed in the hope
   that it will be useful, but WITHOUT ANY WARRANTY; without even the
   implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR
   PURPOSE.  See the GNU Lesser General Public License for more details.

   You should have received a copy of the GNU Lesser General Public
   License along with the Decimal Floating Point C Library; if not,
   write to the Free Software Foundation, Inc., 51 Franklin Street,
   Fifth Floor, Boston, MA 02110-1301 USA.

   Please see libdfp/COPYING.txt for more information.  */

/* The e/E, f/F and g/G conversions round the value to the requested
   precision in the current decimal rounding direction, as set by
   fe_dec_setround().  Directed rounding (FE_DEC_UPWARD for positive values
   and FE_DEC_DOWNWARD for negative values) must round away from the value
   whenever any dropped digit is nonzero, and must leave the value alone when
   all the dropped digits are zero.

   The cases below are chosen so that getting the direction test wrong in
   either way (not rounding a nonzero tail, or rounding an all-zero tail)
   gives a different result.  Many values have a zero in the first dropped
   digit with a nonzero digit after it, which is the case a naive check on
   only the first dropped digit gets wrong.

   Rounding may also be requested at a position that no significant digit
   reaches: the first dropped digit can sit in the leading zeroes in front of
   the mantissa (a small value rounded with %f into the integer place) or even
   in front of the digits the implementation keeps (a value smaller than one
   unit in the last printed place).  Rounding toward the value's magnitude
   must still produce that unit there, so e.g. %.0f of 0.06 upward is "1" and
   %.2f of 1E-40 upward is "0.01".

   The a/A conversion is included as well.  Its precision counts significant
   digits rather than digits after the decimal point, and a zero precision
   means one significant digit, as it does for %g.  */

#ifndef __STDC_WANT_DEC_FP__
# define __STDC_WANT_DEC_FP__ 1
#endif

#include <fenv.h>
#include <stdio.h>
#include <string.h>

#include "scaffold.c"

typedef struct {
  int line;
  int mode;
  const char *expect;
  const char *format;
  _Decimal32 d;
} d32_type;

typedef struct {
  int line;
  int mode;
  const char *expect;
  const char *format;
  _Decimal64 d;
} d64_type;

typedef struct {
  int line;
  int mode;
  const char *expect;
  const char *format;
  _Decimal128 d;
} d128_type;

/* Instantiate the same cases for a decimal type.
     SFX: literal suffix, DF, DD or DL.
     MOD: printf length modifier, H, D or DD.  */
#define ROUND_CASES(SFX, MOD)						\
  /* Ties to even.  */							\
  {__LINE__, FE_DEC_TONEAREST, "1.00", "%.2" MOD "f", 1.005##SFX},	\
  {__LINE__, FE_DEC_TONEAREST, "1.02", "%.2" MOD "f", 1.015##SFX},	\
  {__LINE__, FE_DEC_TONEAREST, "0.2", "%.1" MOD "g", 0.25##SFX},	\
  {__LINE__, FE_DEC_TONEAREST, "0.4", "%.1" MOD "g", 0.35##SFX},	\
  /* Ties away from zero.  */						\
  {__LINE__, FE_DEC_TONEARESTFROMZERO, "1.01", "%.2" MOD "f", 1.005##SFX}, \
  {__LINE__, FE_DEC_TONEARESTFROMZERO, "1.02", "%.2" MOD "f", 1.015##SFX}, \
  {__LINE__, FE_DEC_TONEARESTFROMZERO, "0.3", "%.1" MOD "g", 0.25##SFX}, \
  /* Toward zero truncates both signs.  */				\
  {__LINE__, FE_DEC_TOWARDZERO, "1.01", "%.2" MOD "f", 1.0199##SFX},	\
  {__LINE__, FE_DEC_TOWARDZERO, "-1.01", "%.2" MOD "f", -1.0199##SFX},	\
  {__LINE__, FE_DEC_TOWARDZERO, "1.23e+00", "%.2" MOD "e", 1.2399##SFX}, \
  /* Upward (ceiling): positive values round away when any dropped digit is
     nonzero, and never round when they are all zero.  */		\
  {__LINE__, FE_DEC_UPWARD, "1.01", "%.2" MOD "f", 1.0001##SFX},	\
  {__LINE__, FE_DEC_UPWARD, "1.00", "%.2" MOD "f", 1.0000##SFX},	\
  {__LINE__, FE_DEC_UPWARD, "1.01", "%.2" MOD "f", 1.0005##SFX},	\
  {__LINE__, FE_DEC_UPWARD, "1.02", "%.2" MOD "f", 1.0199##SFX},	\
  {__LINE__, FE_DEC_UPWARD, "10.00", "%.2" MOD "f", 9.9901##SFX},	\
  {__LINE__, FE_DEC_UPWARD, "1.235e+00", "%.3" MOD "e", 1.23401##SFX},	\
  {__LINE__, FE_DEC_UPWARD, "1.234e+00", "%.3" MOD "e", 1.23400##SFX},	\
  {__LINE__, FE_DEC_UPWARD, "1.21", "%.3" MOD "g", 1.20031##SFX},	\
  {__LINE__, FE_DEC_UPWARD, "1.2", "%.3" MOD "g", 1.20000##SFX},	\
  {__LINE__, FE_DEC_UPWARD, "1e+01", "%.1" MOD "g", 9.0901##SFX},	\
  {__LINE__, FE_DEC_UPWARD, "8.17e+04", "%.2" MOD "e", 81700.##SFX},	\
  {__LINE__, FE_DEC_UPWARD, "-1.01", "%.2" MOD "f", -1.0199##SFX},	\
  /* Downward (floor): the mirror image for negative values, while positive
     values truncate.  */							\
  {__LINE__, FE_DEC_DOWNWARD, "-1.01", "%.2" MOD "f", -1.0001##SFX},	\
  {__LINE__, FE_DEC_DOWNWARD, "-1.00", "%.2" MOD "f", -1.0000##SFX},	\
  {__LINE__, FE_DEC_DOWNWARD, "-1.01", "%.2" MOD "f", -1.0005##SFX},	\
  {__LINE__, FE_DEC_DOWNWARD, "-1.02", "%.2" MOD "f", -1.0199##SFX},	\
  {__LINE__, FE_DEC_DOWNWARD, "-10.00", "%.2" MOD "f", -9.9901##SFX},	\
  {__LINE__, FE_DEC_DOWNWARD, "-1.235e+00", "%.3" MOD "e", -1.23401##SFX}, \
  {__LINE__, FE_DEC_DOWNWARD, "-1.234e+00", "%.3" MOD "e", -1.23400##SFX}, \
  {__LINE__, FE_DEC_DOWNWARD, "-1.21", "%.3" MOD "g", -1.20031##SFX},	\
  {__LINE__, FE_DEC_DOWNWARD, "-1.2", "%.3" MOD "g", -1.20000##SFX},	\
  {__LINE__, FE_DEC_DOWNWARD, "-1e+01", "%.1" MOD "g", -9.0901##SFX},	\
  {__LINE__, FE_DEC_DOWNWARD, "-8.17e+04", "%.2" MOD "e", -81700.##SFX}, \
  {__LINE__, FE_DEC_DOWNWARD, "1.01", "%.2" MOD "f", 1.0199##SFX},	\
  /* Rounding into the integer place: the first dropped digit is in the
     leading zeroes in front of the significant digits.  */		\
  {__LINE__, FE_DEC_UPWARD, "1", "%.0" MOD "f", 0.06##SFX},		\
  {__LINE__, FE_DEC_UPWARD, "-0", "%.0" MOD "f", -0.06##SFX},		\
  {__LINE__, FE_DEC_DOWNWARD, "-1", "%.0" MOD "f", -0.06##SFX},	\
  {__LINE__, FE_DEC_DOWNWARD, "0", "%.0" MOD "f", 0.06##SFX},		\
  {__LINE__, FE_DEC_TONEAREST, "0", "%.0" MOD "f", 0.06##SFX},		\
  {__LINE__, FE_DEC_UPWARD, "1.", "%#.0" MOD "f", 0.06##SFX},		\
  {__LINE__, FE_DEC_UPWARD, "10", "%.0" MOD "f", 9.99##SFX},		\
  {__LINE__, FE_DEC_DOWNWARD, "-10", "%.0" MOD "f", -9.99##SFX},	\
  {__LINE__, FE_DEC_TONEAREST, "1", "%.0" MOD "f", 0.9##SFX},		\
  /* Values smaller than one unit in the last printed place.  Directed
     rounding must still produce that unit; nearest and toward zero leave
     zero (with the sign preserved for a negative zero).  */		\
  {__LINE__, FE_DEC_UPWARD, "0.01", "%.2" MOD "f", 1E-40##SFX},	\
  {__LINE__, FE_DEC_DOWNWARD, "-0.01", "%.2" MOD "f", -1E-40##SFX},	\
  {__LINE__, FE_DEC_TONEAREST, "0.00", "%.2" MOD "f", 1E-40##SFX},	\
  {__LINE__, FE_DEC_TONEARESTFROMZERO, "0.00", "%.2" MOD "f", 1E-40##SFX}, \
  {__LINE__, FE_DEC_TOWARDZERO, "0.00", "%.2" MOD "f", 1E-40##SFX},	\
  {__LINE__, FE_DEC_UPWARD, "-0.00", "%.2" MOD "f", -1E-40##SFX},	\
  {__LINE__, FE_DEC_DOWNWARD, "0.00", "%.2" MOD "f", 1E-40##SFX},	\
  {__LINE__, FE_DEC_UPWARD, "0.000001", "%" MOD "f", 1E-40##SFX},	\
  {__LINE__, FE_DEC_DOWNWARD, "-0.000001", "%" MOD "f", -1E-40##SFX}, \
  {__LINE__, FE_DEC_UPWARD, "1", "%.0" MOD "f", 1E-40##SFX},		\
  {__LINE__, FE_DEC_DOWNWARD, "-1", "%.0" MOD "f", -1E-40##SFX},	\
  {__LINE__, FE_DEC_UPWARD, "1.", "%#.0" MOD "f", 1E-40##SFX},		\
  {__LINE__, FE_DEC_UPWARD, " 0.001", "% .3" MOD "f", 1E-40##SFX},	\
  {__LINE__, FE_DEC_TONEAREST, "-0", "%.0" MOD "f", -1E-40##SFX},	\
  /* Rounds that carry into a new digit or exponent.  */			\
  {__LINE__, FE_DEC_UPWARD, "1.0e-40", "%.1" MOD "e", 9.95E-41##SFX},	\
  {__LINE__, FE_DEC_TONEAREST, "1.0e-40", "%.1" MOD "e", 9.95E-41##SFX}, \
  {__LINE__, FE_DEC_UPWARD, "1.000e+01", "%.3" MOD "e", 9.9995##SFX},	\
  {__LINE__, FE_DEC_TONEAREST, "1.00", "%.2" MOD "f", 0.995##SFX},	\
  {__LINE__, FE_DEC_TONEAREST, "1e+01", "%.1" MOD "g", 9.5##SFX},	\
  {__LINE__, FE_DEC_TONEAREST, "0.8", "%.1" MOD "g", 0.85##SFX},		\
  {__LINE__, FE_DEC_TONEARESTFROMZERO, "0.9", "%.1" MOD "g", 0.85##SFX}, \
  /* For a/A the precision counts significant digits; zero means present \
     as if no precision is specified.  */                               \
  {__LINE__, FE_DEC_TONEAREST, "0.063", "%" MOD "a", 0.063##SFX},	\
  {__LINE__, FE_DEC_TONEAREST, "0.063", "%.0" MOD "a", 0.063##SFX},	\
  {__LINE__, FE_DEC_TONEAREST, "0.06", "%.0" MOD "a", 0.06##SFX},	\
  {__LINE__, FE_DEC_TONEAREST, "0.065", "%.0" MOD "a", 0.065##SFX},	\
  {__LINE__, FE_DEC_TONEARESTFROMZERO, "0.065", "%.0" MOD "a", 0.065##SFX}, \
  {__LINE__, FE_DEC_TONEAREST, "0.0009", "%.0" MOD "a", 9E-4##SFX},	\
  {__LINE__, FE_DEC_TONEAREST, "9.99", "%.0" MOD "a", 9.99##SFX},	\
  {__LINE__, FE_DEC_TONEAREST, "1e-40", "%.0" MOD "a", 1E-40##SFX},	\
  {__LINE__, FE_DEC_TONEAREST, "0.065", "%.0" MOD "A", 0.065##SFX},

d32_type cases_d32[] =
{
  ROUND_CASES (DF, "H")
  {0, 0, NULL, NULL, 0}
};

d64_type cases_d64[] =
{
  ROUND_CASES (DD, "D")
  {0, 0, NULL, NULL, 0}
};

d128_type cases_d128[] =
{
  ROUND_CASES (DL, "DD")
  {0, 0, NULL, NULL, 0}
};

static char buf[1024];

static const char *
mode_name (int mode)
{
  switch (mode)
    {
    case FE_DEC_TONEAREST:
      return "FE_DEC_TONEAREST";
    case FE_DEC_TOWARDZERO:
      return "FE_DEC_TOWARDZERO";
    case FE_DEC_UPWARD:
      return "FE_DEC_UPWARD";
    case FE_DEC_DOWNWARD:
      return "FE_DEC_DOWNWARD";
    case FE_DEC_TONEARESTFROMZERO:
      return "FE_DEC_TONEARESTFROMZERO";
    default:
      return "unknown";
    }
}

/* Like _SC_P, but also report the exact input value, the rounding mode and
   the format string that produced the result.  The input is printed with a
   precision-less a/A conversion so every digit and its quantum show.  */
#define _SC_ROUND_P(f,l,x,y,in,md,fmt) do {				\
  ++testnum;								\
  if (strcmp (x, y)) {							\
    fprintf (stdout, "%-3d Error:   Expected: \"%s\"\n"			\
	     "             Result:   \"%s\"\n"				\
	     "             Input:    %s\n"				\
	     "             Mode:     %s\n"				\
	     "             Format:   \"%s\"\n"				\
	     "    in: %s:%d.\n\n",					\
	     testnum, x, y, in, mode_name (md), fmt, f, l);		\
    ++fail;								\
  } else if (verbose) {							\
    fprintf (stdout, "%-3d Success: Expected: \"%s\"\n"			\
	     "             Result:   \"%s\"\n"				\
	     "             Input:    %s\n"				\
	     "             Mode:     %s\n"				\
	     "             Format:   \"%s\"\n"				\
	     "    in: %s:%d.\n\n",					\
	     testnum, x, y, in, mode_name (md), fmt, f, l);		\
  }									\
} while (0)

static void
run_d32 (void)
{
  d32_type *p;

  for (p = cases_d32; p->line; p++)
    {
      char in[128];

      fe_dec_setround (p->mode);
      snprintf (in, sizeof in, "%Ha", p->d);
      memset (buf, '\0', sizeof buf);
      snprintf (buf, sizeof buf, p->format, p->d);
      _SC_ROUND_P (__FILE__, p->line, p->expect, buf, in, p->mode,
		   p->format);
    }
}

static void
run_d64 (void)
{
  d64_type *p;

  for (p = cases_d64; p->line; p++)
    {
      char in[128];

      fe_dec_setround (p->mode);
      snprintf (in, sizeof in, "%Da", p->d);
      memset (buf, '\0', sizeof buf);
      snprintf (buf, sizeof buf, p->format, p->d);
      _SC_ROUND_P (__FILE__, p->line, p->expect, buf, in, p->mode,
		   p->format);
    }
}

static void
run_d128 (void)
{
  d128_type *p;

  for (p = cases_d128; p->line; p++)
    {
      char in[128];

      fe_dec_setround (p->mode);
      snprintf (in, sizeof in, "%DDa", p->d);
      memset (buf, '\0', sizeof buf);
      snprintf (buf, sizeof buf, p->format, p->d);
      _SC_ROUND_P (__FILE__, p->line, p->expect, buf, in, p->mode,
		   p->format);
    }
}

int
main (int argc, char *argv[])
{
  int i;

  /* Make passing results quiet by default.  */
  verbose = 0;

  for (i = 1; i < argc; i++)
    if (strcmp (argv[i], "-v") == 0 || strcmp (argv[i], "--verbose") == 0)
      verbose = 1;

  run_d32 ();
  run_d64 ();
  run_d128 ();

  /* Leave the rounding direction the way the rest of the suite expects it.  */
  fe_dec_setround (FE_DEC_TONEAREST);

  _REPORT ();

  return fail;
}
