/*
  OMPi OpenMP Compiler
  == Copyright since 2001 the OMPi Team
  == Dept. of Computer Science & Engineering, University of Ioannina

  This file is part of OMPi.

  OMPi is free software; you can redistribute it and/or modify
  it under the terms of the GNU General Public License as published by
  the Free Software Foundation; either version 2 of the License, or
  (at your option) any later version.

  OMPi is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
  GNU General Public License for more details.

  You should have received a copy of the GNU General Public License
  along with OMPi; if not, write to the Free Software
  Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301, USA.
*/

#include "globals.h"

typedef enum bar_slot_
{
	BARRIER_SLOT_DEFAULT = 0,
	BARRIER_SLOT_1,  BARRIER_SLOT_2,  BARRIER_SLOT_3,
	BARRIER_SLOT_4,  BARRIER_SLOT_5,  BARRIER_SLOT_6,
	BARRIER_SLOT_7,  BARRIER_SLOT_8,  BARRIER_SLOT_9,
	BARRIER_SLOT_10, BARRIER_SLOT_11, BARRIER_SLOT_12,
	BARRIER_SLOT_13, BARRIER_SLOT_14, BARRIER_SLOT_15
} bar_slot_e;

extern __DEVQLFR void dev_barrier_wait(bar_slot_e bar_slot, int nthr);
