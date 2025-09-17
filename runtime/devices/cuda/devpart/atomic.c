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

#include <stdio.h>
#include <stdbool.h>
#include "locks.h"
#include "globals.h"
#include "parallel.h"
#include "worksharing.h"
#include "barrier.h"

/* atomic.c
 * This file implements atomic sections
 */
__SHAREDQLFR cudalock_t atomic_lock;

__DEVQLFR 
void _ort_atomic_begin(void)
{
	if (omp_get_thread_num() == 0)
	{
		atomic_lock.in_area = true;
		atomic_lock.mutex_init = true;
		atomic_lock.mutex = 0;
	}
	dev_barrier_wait(BARRIER_SLOT_1, dev_get_parallel_active_threads());
}

__DEVQLFR 
void _ort_atomic_end(void)
{
	if (omp_get_thread_num() == 0)
	{
		atomic_lock.in_area = false;
		atomic_lock.mutex = -1;
		atomic_lock.mutex_init = false;
	}
	dev_barrier_wait(BARRIER_SLOT_1, dev_get_parallel_active_threads());
}

__DEVQLFR 
int *_dev_get_atomic_lock(void)
{
	return &(atomic_lock.mutex);
}
