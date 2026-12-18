/*
    ChibiOS - Copyright (C) 2006-2026 Giovanni Di Sirio.

    This file is part of ChibiOS.

    ChibiOS is free software; you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation version 3 of the License.

    ChibiOS is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

/**
 * @file    sb/host/sbregions.c
 * @brief   ARM SandBox memory regions code.
 *
 * @addtogroup ARM_SANDBOX_REGIONS
 * @{
 */

#include <string.h>

#include "sb.h"

/*===========================================================================*/
/* Module local definitions.                                                 */
/*===========================================================================*/

/*===========================================================================*/
/* Module exported variables.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Module local types.                                                       */
/*===========================================================================*/

/*===========================================================================*/
/* Module local variables.                                                   */
/*===========================================================================*/

/*===========================================================================*/
/* Module local functions.                                                   */
/*===========================================================================*/

/*===========================================================================*/
/* Module exported functions.                                                */
/*===========================================================================*/

bool sb_is_valid_read_range(sb_class_t *sbp, const void *start, size_t size) {
  const sb_memory_region_t *rp = &sbp->regions[0];

  do {
    if (sb_reg_is_memory(rp) && chMemIsSpaceWithinX(&rp->area, start, size)) {
      return true;
    }
    rp++;
  } while (rp < &sbp->regions[SB_CFG_NUM_REGIONS]);

  return false;
}

bool sb_is_valid_write_range(sb_class_t *sbp, void *start, size_t size) {
  const sb_memory_region_t *rp = &sbp->regions[0];

  do {
    if (sb_reg_is_memory(rp) && chMemIsSpaceWithinX(&rp->area, start, size)) {
      return sb_reg_is_writable(rp);
    }
    rp++;
  } while (rp < &sbp->regions[SB_CFG_NUM_REGIONS]);

  return false;
}

/*
 * Variants for buffers accessed by DMA-capable host drivers, the range is
 * additionally required to reside in a non-cacheable (coherent) region.
 * Enforced on all hosts, including cache-less ones, so that applications
 * are portable by construction.
 */
bool sb_is_valid_coherent_read_range(sb_class_t *sbp, const void *start,
                                     size_t size) {
  const sb_memory_region_t *rp = &sbp->regions[0];

  do {
    if (sb_reg_is_memory(rp) && chMemIsSpaceWithinX(&rp->area, start, size)) {
      return !sb_reg_is_cacheable(rp);
    }
    rp++;
  } while (rp < &sbp->regions[SB_CFG_NUM_REGIONS]);

  return false;
}

bool sb_is_valid_coherent_write_range(sb_class_t *sbp, void *start,
                                      size_t size) {
  const sb_memory_region_t *rp = &sbp->regions[0];

  do {
    if (sb_reg_is_memory(rp) && chMemIsSpaceWithinX(&rp->area, start, size)) {
      return sb_reg_is_writable(rp) && !sb_reg_is_cacheable(rp);
    }
    rp++;
  } while (rp < &sbp->regions[SB_CFG_NUM_REGIONS]);

  return false;
}

/**
 * @brief   Copies a string from sandbox memory while checking its placement.
 * @details The string must be entirely contained in one of the sandbox
 *          memory regions, including its final zero. Each character is read
 *          once and the check is performed on the copied value.
 * @note    Sandbox memory can be altered at any time by other bus masters,
 *          for example by DMA transfers started by the sandbox. The caller
 *          must only use the copy, the original string is not trusted
 *          anymore, even if it has been checked.
 *
 * @param[in] sbp       pointer to a @p sb_class_t structure
 * @param[out] dst      pointer to the host destination buffer, its content
 *                      is undefined if the function fails
 * @param[in] src       pointer to the string in sandbox memory
 * @param[in] size      size of the destination buffer
 * @return              The string size inclusive of the final zero.
 * @retval 0            if the string is not contained in a memory region or
 *                      does not fit the destination buffer.
 *
 * @api
 */
size_t sb_copy_string(sb_class_t *sbp, char *dst, const char *src,
                      size_t size) {
  const sb_memory_region_t *rp = &sbp->regions[0];

  do {
    if (sb_reg_is_memory(rp) &&
        chMemIsSpaceWithinX(&rp->area, (const void *)src, (size_t)1)) {
      const volatile char *p = (const volatile char *)src;
      size_t last, n;

      /* Offset of the last readable character within the region.*/
      last = (size_t)((uintptr_t)rp->area.base +
                      (uintptr_t)rp->area.size - (uintptr_t)1 -
                      (uintptr_t)src);
      n = (size_t)0;
      while ((n <= last) && (n < size)) {
        char c = p[n];

        dst[n++] = c;
        if (c == '\0') {
          return n;
        }
      }
    }
    rp++;
  } while (rp < &sbp->regions[SB_CFG_NUM_REGIONS]);

  return (size_t)0;
}

/**
 * @brief   Copies parameters from sandbox memory after checking the range.
 * @details The range must be entirely contained in one of the sandbox
 *          memory regions, no alignment is required.
 * @note    The caller must check and use the parameters in the copy only,
 *          see @p sb_copy_string().
 * @note    This function can be called from fastcall handlers.
 *
 * @param[in] sbp       pointer to a @p sb_class_t structure
 * @param[out] dst      pointer to the host destination object
 * @param[in] src       pointer to the parameters in sandbox memory
 * @param[in] size      size of the parameters
 * @return              The operation result.
 * @retval false        if the range is not contained in a memory region,
 *                      nothing is copied.
 *
 * @api
 */
bool sb_copy_params(sb_class_t *sbp, void *dst, const void *src,
                    size_t size) {

  if (!sb_is_valid_read_range(sbp, src, size)) {
    return false;
  }

  memcpy(dst, src, size);

  return true;
}

/** @} */
