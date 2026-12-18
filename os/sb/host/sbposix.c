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
 * @file    sb/host/sbposix.c
 * @brief   ARM SandBox host Posix API code.
 *
 * @addtogroup ARM_SANDBOX_HOSTAPI
 * @{
 */

#include "sb.h"

#if (SB_CFG_ENABLE_VFS == TRUE) || defined(__DOXYGEN__)

#include <dirent.h>
#include <termios.h>
#include <limits.h>

/*===========================================================================*/
/* Module local definitions.                                                 */
/*===========================================================================*/

/* A guest directory buffer must hold a record with a name of maximum length,
   record lengths must fit d_reclen, getdents() uses a scratch buffer for the
   VFS directory entry.*/
__CH_STATIC_ASSERT(sb_dirent_max_record_fits,
                   SB_DIRENT_RECLEN(VFS_CFG_NAMELEN_MAX) <= DIR_BUF_SIZE);
__CH_STATIC_ASSERT(sb_dirent_reclen_fits, DIR_BUF_SIZE <= USHRT_MAX);
__CH_STATIC_ASSERT(sb_direntry_info_fits,
                   sizeof (vfs_direntry_info_t) <= VFS_BUFFER_SIZE);

/*===========================================================================*/
/* Module exported variables.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Module local types.                                                       */
/*===========================================================================*/

/*===========================================================================*/
/* Module local variables.                                                   */
/*===========================================================================*/

/* Buffers receiving the copies of the paths passed by the sandboxes. This
   pool is separate from the VFS one because the VFS operations take their own
   buffers while the copies are in use. Note, a thread can wait for a VFS
   buffer while holding one of these, never the opposite.*/
static struct {
  guarded_memory_pool_t         buffers_pool;
  vfs_shared_buffer_t           buffers[SB_CFG_PATHBUFS_NUM];
} sb_io_static;

/*===========================================================================*/
/* Module local functions.                                                   */
/*===========================================================================*/

/* Note, descriptors are accessed through the I/O context, its critical
   zones never include sandbox memory accesses, buffer waits or driver
   calls.*/

/* Terminal control, directories are not terminals.*/
static msg_t sb_io_tty_control(sb_class_t *sbp, int fd,
                               vfs_control_op_t operation, void *arg) {
  msg_t ret;

  ret = vfsIOControl(&sbp->io.context, fd, operation, arg);
  if (ret == CH_RET_EISDIR) {
    ret = CH_RET_ENOTTY;
  }

  return ret;
}

/* The structure is composed locally, the sandbox buffer could be unaligned,
   padding bytes are cleared. The VFS modes are the C library values. Nodes
   have one link, the optional fields are zero when not provided, the only
   stored time is also reported as access and status change time.*/
static void sb_io_copy_stat(struct stat *dst, const vfs_stat_t *src) {
  struct stat st;

  memset(&st, 0, sizeof st);
  st.st_mode  = (mode_t)src->mode;
  st.st_nlink = 1;
  st.st_size  = (off_t)src->size;
  if ((src->valid & VFS_STAT_VALID_BLKSIZE) != 0U) {
    st.st_blksize = (blksize_t)src->blksize;
  }
  if ((src->valid & VFS_STAT_VALID_BLOCKS) != 0U) {
    st.st_blocks = (blkcnt_t)src->blocks;
  }
  if ((src->valid & VFS_STAT_VALID_MTIME) != 0U) {
    st.st_mtim.tv_sec  = (time_t)src->mtime.tv_sec;
    st.st_mtim.tv_nsec = (long)src->mtime.tv_nsec;
    st.st_atim = st.st_mtim;
    st.st_ctim = st.st_mtim;
  }
  memcpy(dst, &st, sizeof st);
}

static uint32_t sb_io_stat(sb_class_t *sbp,
                           const char *path,
                           struct stat *statbuf) {
  vfs_shared_buffer_t *shbuf;
  vfs_stat_t vstat;
  msg_t ret;

  if (sbGetRoot(sbp) == NULL) {
    return (uint32_t)CH_RET_ENOSYS;
  }

  if (!sb_is_valid_write_range(sbp, (void *)statbuf, sizeof (struct stat))) {
    return (uint32_t)CH_RET_EFAULT;
  }

  ret = __sb_io_path_take(sbp, path, &shbuf);
  CH_RETURN_ON_ERROR(ret);

  ret = vfsIOStat(&sbp->io.context, shbuf->paths.path1, &vstat);
  __sb_io_path_release(shbuf);

  if (!CH_RET_IS_ERROR(ret)) {
    sb_io_copy_stat(statbuf, &vstat);
  }

  return (uint32_t)ret;
}

static uint32_t sb_io_open(sb_class_t *sbp, const char *path, int flags) {
  vfs_shared_buffer_t *shbuf;
  int ret;

  if (sbGetRoot(sbp) == NULL) {
    return (uint32_t)CH_RET_ENOSYS;
  }

  ret = __sb_io_path_take(sbp, path, &shbuf);
  CH_RETURN_ON_ERROR(ret);

  ret = vfsIOOpen(&sbp->io.context, shbuf->paths.path1, flags);
  __sb_io_path_release(shbuf);

  return (uint32_t)ret;
}

static uint32_t sb_io_close(sb_class_t *sbp, int fd) {

  return (uint32_t)vfsIOClose(&sbp->io.context, fd);
}

static uint32_t sb_io_dup(sb_class_t *sbp, int fd) {

  return (uint32_t)vfsIODup(&sbp->io.context, fd);
}

static uint32_t sb_io_dup2(sb_class_t *sbp, int oldfd, int newfd) {

  return (uint32_t)vfsIODup2(&sbp->io.context, oldfd, newfd);
}

static uint32_t sb_io_fstat(sb_class_t *sbp, int fd, struct stat *statbuf) {
  msg_t ret;
  vfs_stat_t vstat;

  if (!sb_is_valid_write_range(sbp, (void *)statbuf, sizeof (struct stat))) {
    return (uint32_t)CH_RET_EFAULT;
  }

  ret = vfsIOFstat(&sbp->io.context, fd, &vstat);
  if (!CH_RET_IS_ERROR(ret)) {
    sb_io_copy_stat(statbuf, &vstat);
  }

  return (uint32_t)ret;
}

static uint32_t sb_io_tcgetattr(sb_class_t *sbp, int fd,
                                struct termios *attrp) {
  struct termios attr;
  msg_t ret;

  if (!sb_is_valid_write_range(sbp, attrp, sizeof attr)) {
    return (uint32_t)CH_RET_EFAULT;
  }

  /* Keep driver arguments aligned and do not expose host stack padding.*/
  memset(&attr, 0, sizeof attr);
  ret = sb_io_tty_control(sbp, fd, VFS_CTL_TTY_GETATTR, &attr);
  if (!CH_RET_IS_ERROR(ret)) {
    memcpy(attrp, &attr, sizeof attr);
  }

  return (uint32_t)ret;
}

static uint32_t sb_io_tcsetattr(sb_class_t *sbp, int fd, int action,
                                const struct termios *attrp) {
  struct termios attr;
  vfs_tty_setattr_args_t args;

  if ((action != TCSANOW) && (action != TCSADRAIN) && (action != TCSAFLUSH)) {
    return (uint32_t)CH_RET_EINVAL;
  }
  if (!sb_copy_params(sbp, &attr, attrp, sizeof attr)) {
    return (uint32_t)CH_RET_EFAULT;
  }

  args.action = action;
  args.attrp = &attr;

  return (uint32_t)sb_io_tty_control(sbp, fd, VFS_CTL_TTY_SETATTR, &args);
}

static uint32_t sb_io_read(sb_class_t *sbp, int fd, void *buf, size_t count) {

  /* The transferred size is returned as a non-negative 32 bits value.*/
  if (count > (size_t)INT32_MAX) {
    return (uint32_t)CH_RET_EINVAL;
  }

  if ((count != 0U) && !sb_is_valid_write_range(sbp, buf, count)) {
    return (uint32_t)CH_RET_EFAULT;
  }

  return (uint32_t)vfsIORead(&sbp->io.context, fd, buf, count);
}

static uint32_t sb_io_write(sb_class_t *sbp,
                            int fd,
                            const void *buf,
                            size_t count) {

  if (count > (size_t)INT32_MAX) {
    return (uint32_t)CH_RET_EINVAL;
  }

  if ((count != 0U) && !sb_is_valid_read_range(sbp, buf, count)) {
    return (uint32_t)CH_RET_EFAULT;
  }

  return (uint32_t)vfsIOWrite(&sbp->io.context, fd, buf, count);
}

static uint32_t sb_io_lseek(sb_class_t *sbp, int fd, int32_t offset,
                            int whence) {

  return (uint32_t)vfsIOSeek(&sbp->io.context, fd,
                             (vfs_offset_t)offset, (vfs_seekmode_t)whence);
}

static uint32_t sb_io_fsync(sb_class_t *sbp, int fd) {

  return (uint32_t)vfsIOSync(&sbp->io.context, fd);
}

static uint32_t sb_io_ftruncate(sb_class_t *sbp, int fd, int32_t length) {

  return (uint32_t)vfsIOTruncate(&sbp->io.context, fd,
                                 (vfs_offset_t)length);
}

static uint32_t sb_io_getdents(sb_class_t *sbp, int fd, void *buf,
                               size_t count) {
  vfs_node_c *np;
  vfs_shared_buffer_t *shbuf;
  vfs_direntry_info_t *dip;
  const size_t max_entry = SB_DIRENT_RECLEN(VFS_CFG_NAMELEN_MAX);
  size_t total = 0U;
  msg_t ret = CH_RET_SUCCESS;

  /* An entry is consumed only if a record of maximum size would fit, the
     buffer must be able to hold at least one.*/
  if ((count < max_entry) || (count > (size_t)INT32_MAX)) {
    return (uint32_t)CH_RET_EINVAL;
  }

  if (!sb_is_valid_write_range(sbp, buf, count)) {
    return (uint32_t)CH_RET_EFAULT;
  }

  /* The directory node is retained across the buffer wait and the whole
     batch, a concurrent close of the descriptor cannot dispose it.*/
  np = vfsIOGet(&sbp->io.context, fd);
  if (np == NULL) {
    return (uint32_t)CH_RET_EBADF;
  }

  if (!VFS_MODE_S_ISDIR(np->mode)) {
    (void)roRelease(np);
    return (uint32_t)CH_RET_ENOTDIR;
  }

  shbuf = vfs_buffer_take_wait();
  if (shbuf == NULL) {
    (void)roRelease(np);
    return (uint32_t)CH_RET_ENOMEM;
  }

  dip = (vfs_direntry_info_t *)(void *)shbuf->buf;
  while ((count - total) >= max_entry) {
    struct dirent entry;
    size_t len, n;
    uint8_t *p = (uint8_t *)buf + total;

    /* Note, zero means no more directory entries available.*/
    ret = vfsDirReadNext((vfs_directory_node_c *)np, dip);
    if (ret <= 0) {
      break;
    }

    len = strnlen(dip->name, VFS_CFG_NAMELEN_MAX + 1U);
    if (len > VFS_CFG_NAMELEN_MAX) {
      ret = CH_RET_EIO;
      break;
    }

    /* Copying data from the VFS structure to the Posix one, the record is
       composed with byte copies because the sandbox buffer could be
       unaligned, padding bytes are cleared.*/
    n = SB_DIRENT_RECLEN(len);
    memset(&entry, 0, sizeof entry);
    entry.d_ino    = (ino_t)1; /* TODO */
    entry.d_reclen = (unsigned short)n;
    entry.d_type   = IFTODT(dip->mode);
    memset(p, 0, n);
    memcpy(p, &entry, offsetof(struct dirent, d_name));
    memcpy(p + offsetof(struct dirent, d_name), dip->name, len + 1U);
    total += n;
  }
  vfs_buffer_release(shbuf);
  (void)roRelease(np);

  /* A partial batch takes precedence over an error found after its
     entries.*/
  if (total > 0U) {
    return (uint32_t)total;
  }

  return (uint32_t)ret;
}

static uint32_t sb_io_chdir(sb_class_t *sbp, const char *path) {
  vfs_shared_buffer_t *shbuf;
  msg_t ret;

  if (sbGetRoot(sbp) == NULL) {
    return (uint32_t)CH_RET_ENOSYS;
  }

  ret = __sb_io_path_take(sbp, path, &shbuf);
  CH_RETURN_ON_ERROR(ret);

  ret = vfsIOChdir(&sbp->io.context, shbuf->paths.path1);
  __sb_io_path_release(shbuf);

  return (uint32_t)ret;
}

static uint32_t sb_io_getcwd(sb_class_t *sbp, char *buf, size_t size) {

  if (sbGetRoot(sbp) == NULL) {
    return (uint32_t)CH_RET_ENOSYS;
  }

  if (!sb_is_valid_write_range(sbp, buf, size)) {
    return (uint32_t)CH_RET_EFAULT;
  }

  /* Note, it does not return a pointer to the buffer as required by Posix,
     this has to be handled on the user-side library.*/
  return (uint32_t)vfsIOGetcwd(&sbp->io.context, buf, size);
}

static uint32_t sb_io_unlink(sb_class_t *sbp, const char *path) {
  vfs_shared_buffer_t *shbuf;
  msg_t ret;

  if (sbGetRoot(sbp) == NULL) {
    return (uint32_t)CH_RET_ENOSYS;
  }

  ret = __sb_io_path_take(sbp, path, &shbuf);
  CH_RETURN_ON_ERROR(ret);

  ret = vfsIOUnlink(&sbp->io.context, shbuf->paths.path1);
  __sb_io_path_release(shbuf);

  return (uint32_t)ret;
}

static uint32_t sb_io_rename(sb_class_t *sbp,
                             const char *oldpath,
                             const char *newpath) {
  vfs_shared_buffer_t *shbuf;
  msg_t ret;

  if (sbGetRoot(sbp) == NULL) {
    return (uint32_t)CH_RET_ENOSYS;
  }

  ret = __sb_io_path_take(sbp, oldpath, &shbuf);
  CH_RETURN_ON_ERROR(ret);

  /* The second path goes in the other half of the buffer.*/
  if (sb_copy_string(sbp, shbuf->paths.path2, newpath,
                     sizeof shbuf->paths.path2) == (size_t)0) {
    ret = CH_RET_EFAULT;
  }
  else {
    ret = vfsIORename(&sbp->io.context, shbuf->paths.path1,
                      shbuf->paths.path2);
  }
  __sb_io_path_release(shbuf);

  return (uint32_t)ret;
}

static uint32_t sb_io_mkdir(sb_class_t *sbp, const char *path, mode_t mode) {
  vfs_shared_buffer_t *shbuf;
  msg_t ret;

  if (sbGetRoot(sbp) == NULL) {
    return (uint32_t)CH_RET_ENOSYS;
  }

  ret = __sb_io_path_take(sbp, path, &shbuf);
  CH_RETURN_ON_ERROR(ret);

  ret = vfsIOMkdir(&sbp->io.context, shbuf->paths.path1, (vfs_mode_t)mode);
  __sb_io_path_release(shbuf);

  return (uint32_t)ret;
}

static uint32_t sb_io_rmdir(sb_class_t *sbp, const char *path) {
  vfs_shared_buffer_t *shbuf;
  msg_t ret;

  if (sbGetRoot(sbp) == NULL) {
    return (uint32_t)CH_RET_ENOSYS;
  }

  ret = __sb_io_path_take(sbp, path, &shbuf);
  CH_RETURN_ON_ERROR(ret);

  ret = vfsIORmdir(&sbp->io.context, shbuf->paths.path1);
  __sb_io_path_release(shbuf);

  return (uint32_t)ret;
}

/*===========================================================================*/
/* Module exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Initializes the buffers of the sandbox path parameters.
 *
 * @init
 */
void __sb_io_init(void) {

  chGuardedPoolObjectInit(&sb_io_static.buffers_pool,
                          sizeof (vfs_shared_buffer_t));
  chGuardedPoolLoadArray(&sb_io_static.buffers_pool,
                         &sb_io_static.buffers[0],
                         SB_CFG_PATHBUFS_NUM);
}

/**
 * @brief   Takes a path from sandbox memory.
 * @details A buffer is taken, waiting if none is available, then the path is
 *          copied into its @p path1 field while being checked. The @p path2
 *          field is available to the caller.
 * @pre     The caller must not hold a VFS path buffer nor another buffer
 *          returned by this function.
 * @post    On success the buffer must be released using
 *          @p __sb_io_path_release().
 *
 * @param[in] sbp       pointer to a @p sb_class_t structure
 * @param[in] path      pointer to the path in sandbox memory
 * @param[out] shbufp   pointer to the taken buffer, only written on success
 * @return              The operation status.
 * @retval CH_RET_EFAULT        if the path is not contained in a sandbox
 *                              memory region or exceeds
 *                              @p VFS_CFG_PATHLEN_MAX.
 * @retval CH_RET_ENOMEM        if the wait for a buffer has been reset.
 *
 * @notapi
 */
msg_t __sb_io_path_take(sb_class_t *sbp, const char *path,
                        vfs_shared_buffer_t **shbufp) {
  vfs_shared_buffer_t *shbuf;

  shbuf = (vfs_shared_buffer_t *)chGuardedPoolAllocTimeout(&sb_io_static.buffers_pool,
                                                           TIME_INFINITE);
  if (shbuf == NULL) {
    return CH_RET_ENOMEM;
  }

  if (sb_copy_string(sbp, shbuf->paths.path1, path,
                     sizeof shbuf->paths.path1) == (size_t)0) {
    __sb_io_path_release(shbuf);
    return CH_RET_EFAULT;
  }

  *shbufp = shbuf;

  return CH_RET_SUCCESS;
}

/**
 * @brief   Releases a buffer taken with @p __sb_io_path_take().
 *
 * @param[in] shbuf     pointer to the buffer to be released
 *
 * @notapi
 */
void __sb_io_path_release(vfs_shared_buffer_t *shbuf) {

  chGuardedPoolFree(&sb_io_static.buffers_pool, (void *)shbuf);
}

void __sb_io_cleanup(sb_class_t *sbp) {

  /* Closing all file descriptors, the root is owned by the host and stays
     associated.*/
  vfsIOClear(&sbp->io.context);
}

void sb_sysc_stdio(sb_class_t *sbp, struct port_extctx *ectxp) {

  switch (ectxp->r0) {
  case SB_POSIX_OPEN:
    ectxp->r0 = sb_io_open(sbp, (const char *)ectxp->r1, (int)ectxp->r2);
    break;
  case SB_POSIX_CLOSE:
    ectxp->r0 = sb_io_close(sbp, (int)ectxp->r1);
    break;
  case SB_POSIX_DUP:
    ectxp->r0 = sb_io_dup(sbp, (int)ectxp->r1);
    break;
  case SB_POSIX_DUP2:
    ectxp->r0 = sb_io_dup2(sbp, (int)ectxp->r1, (int)ectxp->r2);
    break;
  case SB_POSIX_FSTAT:
    ectxp->r0 = sb_io_fstat(sbp, (int)ectxp->r1, (struct stat *)ectxp->r2);
    break;
  case SB_POSIX_ISATTY:
    ectxp->r0 = (uint32_t)sb_io_tty_control(sbp, (int)ectxp->r1,
                                            VFS_CTL_TTY_ISATTY, NULL);
    break;
  case SB_POSIX_TCGETATTR:
    ectxp->r0 = sb_io_tcgetattr(sbp, (int)ectxp->r1,
                                (struct termios *)ectxp->r2);
    break;
  case SB_POSIX_TCSETATTR:
    ectxp->r0 = sb_io_tcsetattr(sbp, (int)ectxp->r1, (int)ectxp->r2,
                                (const struct termios *)ectxp->r3);
    break;
  case SB_POSIX_READ:
    ectxp->r0 = sb_io_read(sbp,
                           (int)ectxp->r1,
                           (void *)ectxp->r2,
                           (size_t)ectxp->r3);
    break;
  case SB_POSIX_WRITE:
    ectxp->r0 = sb_io_write(sbp,
                            (int)ectxp->r1,
                            (const void *)ectxp->r2,
                            (size_t)ectxp->r3);
    break;
  case SB_POSIX_LSEEK:
    ectxp->r0 = sb_io_lseek(sbp,
                            (int)ectxp->r1,
                            (int32_t)ectxp->r2,
                            (int)ectxp->r3);
    break;
  case SB_POSIX_FSYNC:
    ectxp->r0 = sb_io_fsync(sbp, (int)ectxp->r1);
    break;
  case SB_POSIX_FTRUNCATE:
    ectxp->r0 = sb_io_ftruncate(sbp, (int)ectxp->r1, (int32_t)ectxp->r2);
    break;
  case SB_POSIX_GETDENTS:
    ectxp->r0 = sb_io_getdents(sbp,
                               (int)ectxp->r1,
                               (void *)ectxp->r2,
                               (size_t)ectxp->r3);
    break;
  case SB_POSIX_CHDIR:
    ectxp->r0 = sb_io_chdir(sbp, (const char *)ectxp->r1);
    break;
  case SB_POSIX_GETCWD:
    ectxp->r0 = sb_io_getcwd(sbp, (char *)ectxp->r1, (size_t)ectxp->r2);
    break;
  case SB_POSIX_UNLINK:
    ectxp->r0 = sb_io_unlink(sbp, (const char *)ectxp->r1);
    break;
  case SB_POSIX_RENAME:
    ectxp->r0 = sb_io_rename(sbp,
                             (const char *)ectxp->r1,
                             (const char *)ectxp->r2);
    break;
  case SB_POSIX_MKDIR:
    ectxp->r0 = sb_io_mkdir(sbp,
                            (const char *)ectxp->r1,
                            (mode_t)ectxp->r2);
    break;
  case SB_POSIX_RMDIR:
    ectxp->r0 = sb_io_rmdir(sbp, (const char *)ectxp->r1);
    break;
  case SB_POSIX_STAT:
    ectxp->r0 = sb_io_stat(sbp,
                           (const char *)ectxp->r1,
                           (struct stat *)ectxp->r2);
    break;
  default:
    ectxp->r0 = (uint32_t)CH_RET_ENOSYS;
    break;
  }
}

/* Handlers bound to their codes.*/
SB_SVC_HANDLER(SB_SYSC_POSIX, sb_sysc_stdio);

#endif /* SB_CFG_ENABLE_VFS == TRUE */

/** @} */
