/* Floating point multiply and add (x * y + z)

   Copyright (C) 2006 IBM Corporation.
   Copyright (C) 2007-2015 Free Software Foundation, Inc.

   This file is part of the Decimal Floating Point C Library.

   Author(s): Joseph Kerian <jkerian@us.ibm.com>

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

#ifndef _DECIMAL_SIZE
#  include <decimal32.h>
#  define _DECIMAL_SIZE 32
#endif

#include <decContext.h>
#include <decNumber.h>
#include <math.h>
#include <errno.h>
#include <ieee754r_private.h>

#include <decNumberMath.h>

#define FUNCTION_NAME fma

#include <dfpmacro.h>
#include <dfpfenv_private.h>

static enum rounding
__fe_dec_getround_decnumber(void)
{
  switch (__fe_dec_getround())
    {
      case FE_DEC_TONEAREST: return DEC_ROUND_HALF_EVEN;
      case FE_DEC_TOWARDZERO: return DEC_ROUND_DOWN;
      case FE_DEC_UPWARD: return DEC_ROUND_CEILING;
      case FE_DEC_DOWNWARD: return DEC_ROUND_FLOOR;
      case FE_DEC_TONEARESTFROMZERO: return DEC_ROUND_HALF_UP;

      /* These magic number rounding modes are supported on hard-dfp.  */
      case 5: return DEC_ROUND_HALF_DOWN;
      case 6: return DEC_ROUND_UP;
      case 7: return DEC_ROUND_05UP;

      /* This shouldn't be reachable in any normal circumstances.  */
      default: return DEC_ROUND_HALF_EVEN;
    }
}

DEC_TYPE
INTERNAL_FUNCTION_NAME (DEC_TYPE x, DEC_TYPE y, DEC_TYPE z)
{
  decContext context;
  decNumber dn_result;
  DEC_TYPE result;
  decNumber dn_x;
  decNumber dn_y;
  decNumber dn_z;

  FUNC_CONVERT_TO_DN (&x, &dn_x);
  FUNC_CONVERT_TO_DN (&y, &dn_y);
  FUNC_CONVERT_TO_DN (&z, &dn_z);

  decContextDefault (&context, DEFAULT_CONTEXT);
  context.round = __fe_dec_getround_decnumber();

  decNumberFMA (&dn_result, &dn_x, &dn_y, &dn_z, &context);

  if (context.status != 0)
    {
      if (context.status & DEC_Invalid_operation)
	{
	  DFP_EXCEPT (FE_INVALID);
	}
    }

  FUNC_CONVERT_FROM_DN (&dn_result, &result, &context);

  return result;
}

weak_alias (INTERNAL_FUNCTION_NAME, EXTERNAL_FUNCTION_NAME)
