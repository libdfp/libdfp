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
   only the first dropped digit gets wrong.  */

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
  {__LINE__, FE_DEC_DOWNWARD, "1.01", "%.2" MOD "f", 1.0199##SFX},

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

static void
run_d32 (void)
{
  d32_type *p;

  for (p = cases_d32; p->line; p++)
    {
      fe_dec_setround (p->mode);
      memset (buf, '\0', sizeof buf);
      snprintf (buf, sizeof buf, p->format, p->d);
      _SC_P (__FILE__, p->line, p->expect, buf);
    }
}

static void
run_d64 (void)
{
  d64_type *p;

  for (p = cases_d64; p->line; p++)
    {
      fe_dec_setround (p->mode);
      memset (buf, '\0', sizeof buf);
      snprintf (buf, sizeof buf, p->format, p->d);
      _SC_P (__FILE__, p->line, p->expect, buf);
    }
}

static void
run_d128 (void)
{
  d128_type *p;

  for (p = cases_d128; p->line; p++)
    {
      fe_dec_setround (p->mode);
      memset (buf, '\0', sizeof buf);
      snprintf (buf, sizeof buf, p->format, p->d);
      _SC_P (__FILE__, p->line, p->expect, buf);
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
