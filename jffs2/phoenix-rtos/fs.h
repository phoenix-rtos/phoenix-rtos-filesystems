/*
 * Phoenix-RTOS
 *
 * Operating system kernel
 *
 * Jffs2 FileSystem - VFS compatibility layer.
 *
 * Provides the minimal subset of the Linux VFS interface (types, operation
 * tables and helpers) used by the JFFS2 sources and the Phoenix-RTOS glue.
 *
 * Copyright 2018, 2026 Phoenix Systems
 * Author: Kamil Amanowicz, Adam Greloch
 *
 * This file is part of Phoenix-RTOS.
 *
 * %LICENSE%
 */

#ifndef _OS_PHOENIX_FS_H_
#define _OS_PHOENIX_FS_H_

#include <sys/stat.h>
#include <sys/file.h>
#include <sys/statvfs.h>
#include <dirent.h>


#define RENAME_NOREPLACE 0x1U


#define S_IRUGO   (S_IRUSR | S_IRGRP | S_IROTH)
#define S_IWUGO   (S_IWUSR | S_IWGRP | S_IWOTH)
#define S_IXUGO   (S_IXUSR | S_IXGRP | S_IXOTH)
#define S_IRWXUGO (S_IRUGO | S_IWUGO | S_IXUGO)


#define SB_RDONLY   ST_RDONLY
#define SB_NOATIME  (1UL << 10)
#define SB_POSIXACL (1UL << 16)


#define I_NEW            (1UL << 0)
#define I_DIRTY_DATASYNC (1UL << 1)
#define I_FREEING        (1UL << 2)
#define I_CLEAR          (1UL << 3)


#define ATTR_MODE      (1U << 0)
#define ATTR_UID       (1U << 1)
#define ATTR_GID       (1U << 2)
#define ATTR_SIZE      (1U << 3)
#define ATTR_ATIME     (1U << 4)
#define ATTR_MTIME     (1U << 5)
#define ATTR_CTIME     (1U << 6)
#define ATTR_ATIME_SET (1U << 7)
#define ATTR_MTIME_SET (1U << 8)
#define ATTR_FILE      (1U << 9)
#define ATTR_OPEN      (1U << 10)


struct dir_context;
struct page;
struct inode;
struct dentry;
struct file;
struct iattr;
struct kstatfs;
struct mtd_info;
struct super_block;
struct address_space;
struct inode_operations;
struct super_operations;
struct export_operations;
struct address_space_operations;


typedef int (*filldir_t)(struct dir_context *ctx, const char *name, int namelen, loff_t pos, uint64_t ino, unsigned int type);


struct dir_context {
	const filldir_t actor;
	loff_t pos;
	struct dirent *dent;
	int emit;
};


struct file {
	struct inode *f_inode;
	struct address_space *f_mapping;
	uint64_t f_pino; /* parent directory inode number */
};


struct file_operations {
	loff_t (*llseek)(struct file *file, loff_t offset, int whence);
	ssize_t (*read)(struct file *file, char __user *buf, size_t len, loff_t *pos);
	ssize_t (*read_iter)(struct kiocb *iocb, struct iov_iter *iter);
	ssize_t (*write_iter)(struct kiocb *iocb, struct iov_iter *iter);
	int (*iterate_shared)(struct file *file, struct dir_context *ctx);
	long (*unlocked_ioctl)(struct file *file, unsigned int cmd, unsigned long arg);
	int (*mmap)(struct file *file, struct vm_area_struct *vma);
	int (*open)(struct inode *inode, struct file *file);
	int (*fsync)(struct file *file, loff_t start, loff_t end, int datasync);
	ssize_t (*splice_read)(struct file *file, loff_t *pos, struct pipe_inode_info *pipe, size_t len, unsigned int flags);
};


struct address_space_operations {
	int (*readpage)(struct file *file, struct page *page);
	int (*write_begin)(struct file *file, struct address_space *mapping, loff_t pos, unsigned int len,
			unsigned int flags, struct page **pagep, void **fsdata);
	int (*write_end)(struct file *file, struct address_space *mapping, loff_t pos, unsigned int len,
			unsigned int copied, struct page *page, void *fsdata);
};


struct address_space {
	struct inode *host;
	const struct address_space_operations *a_ops;
	unsigned long nrpages;
	unsigned long flags;
	void *private_data;
};


struct inode {
	ssize_t i_size;
	umode_t i_mode;
	unsigned long i_ino;
	unsigned int i_nlink;
	unsigned int i_count;
	unsigned long i_state;
	blkcnt_t i_blocks;
	dev_t i_rdev;
	kuid_t i_uid;
	kgid_t i_gid;
	struct timespec i_atime;
	struct timespec i_mtime;
	struct timespec i_ctime;
	struct super_block *i_sb;
	const struct inode_operations *i_op;
	const struct file_operations *i_fop;
	struct address_space *i_mapping;
	struct address_space i_data;
	char *i_link;
	struct rcu_head i_rcu;
	handle_t i_lock;
	struct rw_semaphore i_rwsem;
};


struct inode_operations {
	struct dentry *(*lookup)(struct inode *dir, struct dentry *dentry, unsigned int flags);
	const char *(*get_link)(struct dentry *dentry, struct inode *inode, struct delayed_call *done);
	struct posix_acl *(*get_acl)(struct inode *inode, int type);
	int (*set_acl)(struct inode *inode, struct posix_acl *acl, int type);
	int (*create)(struct inode *dir, struct dentry *dentry, umode_t mode, bool excl);
	int (*link)(struct dentry *old, struct inode *dir, struct dentry *dentry);
	int (*unlink)(struct inode *dir, struct dentry *dentry);
	int (*symlink)(struct inode *dir, struct dentry *dentry, const char *target);
	int (*mkdir)(struct inode *dir, struct dentry *dentry, umode_t mode);
	int (*rmdir)(struct inode *dir, struct dentry *dentry);
	int (*mknod)(struct inode *dir, struct dentry *dentry, umode_t mode, dev_t rdev);
	int (*rename)(struct inode *olddir, struct dentry *old, struct inode *newdir, struct dentry *new, unsigned int flags);
	int (*setattr)(struct dentry *dentry, struct iattr *attr);
	ssize_t (*listxattr)(struct dentry *dentry, char *buf, size_t size);
};


struct xattr_handler {
	const char *name;
	const char *prefix;
	int flags;
	bool (*list)(struct dentry *dentry);
	int (*get)(const struct xattr_handler *handler, struct dentry *dentry, struct inode *inode, const char *name,
			void *buf, size_t size);
	int (*set)(const struct xattr_handler *handler, struct dentry *dentry, struct inode *inode, const char *name,
			const void *buf, size_t size, int flags);
};


struct super_block {
	void *s_fs_info;
	void *s_part; /* Phoenix-RTOS partition (jffs2_partition_t) */
	unsigned long s_magic;
	unsigned long s_flags;
	unsigned long s_blocksize;
	unsigned char s_blocksize_bits;
	loff_t s_maxbytes;
	struct dentry *s_root;
	struct mtd_info *s_mtd;
	const struct super_operations *s_op;
	const struct export_operations *s_export_op;
	const struct xattr_handler **s_xattr;
};


struct super_operations {
	struct inode *(*alloc_inode)(struct super_block *sb);
	void (*destroy_inode)(struct inode *inode);
	void (*dirty_inode)(struct inode *inode, int flags);
	void (*evict_inode)(struct inode *inode);
	void (*put_super)(struct super_block *sb);
	int (*sync_fs)(struct super_block *sb, int wait);
	int (*statfs)(struct dentry *dentry, struct kstatfs *buf);
	int (*remount_fs)(struct super_block *sb, int *flags, char *data);
	int (*show_options)(struct seq_file *seq, struct dentry *root);
};


struct iattr {
	unsigned int ia_valid;
	umode_t ia_mode;
	kuid_t ia_uid;
	kgid_t ia_gid;
	loff_t ia_size;
	struct timespec ia_atime;
	struct timespec ia_mtime;
	struct timespec ia_ctime;
	struct file *ia_file;
};


struct kstatfs {
	long f_type;
	long f_bsize;
	uint64_t f_blocks;
	uint64_t f_bfree;
	uint64_t f_bavail;
	uint64_t f_files;
	uint64_t f_ffree;
	struct {
		long val[2];
	} f_fsid;
	long f_namelen;
	long f_frsize;
	long f_flags;
};


struct fid {
	uint32_t raw[6];
};


struct export_operations {
	struct dentry *(*fh_to_dentry)(struct super_block *sb, struct fid *fid, int len, int type);
	struct dentry *(*fh_to_parent)(struct super_block *sb, struct fid *fid, int len, int type);
	struct dentry *(*get_parent)(struct dentry *child);
};


#define MODULE_ALIAS_FS(x)
#define THIS_MODULE 1


struct file_system_type {
	const char *name;
	int owner;
	struct dentry *(*mount)(struct file_system_type *type, int flags, const char *dev, void *data);
	void (*kill_sb)(struct super_block *sb);
};


static inline struct inode *file_inode(const struct file *file)
{
	return file->f_inode;
}


static inline bool sb_rdonly(const struct super_block *sb)
{
	return (sb->s_flags & SB_RDONLY) != 0;
}


static inline bool dir_emit(struct dir_context *ctx, const char *name, int namelen, uint64_t ino, unsigned int type)
{
	return ctx->actor(ctx, name, namelen, ctx->pos, ino, type) != 0;
}


static inline bool dir_emit_dots(struct file *file, struct dir_context *ctx)
{
	switch (ctx->pos) {
		case 0:
			return dir_emit(ctx, ".", 1, file_inode(file)->i_ino, DT_DIR);
		case 1:
			return dir_emit(ctx, "..", 2, file->f_pino, DT_DIR);
		default:
			return true;
	}
}


static inline int dir_print(struct dir_context *ctx, const char *name, int len, loff_t pos, uint64_t ino, unsigned type)
{
	(void)pos;

	ctx->dent->d_ino = ino;
	ctx->dent->d_type = type;
	ctx->dent->d_namlen = len;
	memcpy(ctx->dent->d_name, name, len);
	ctx->dent->d_name[len] = '\0';
	ctx->pos++;
	ctx->emit++;

	return 0;
}


static inline void inode_lock(struct inode *inode)
{
	down_write(&inode->i_rwsem);
}


static inline void inode_unlock(struct inode *inode)
{
	up_write(&inode->i_rwsem);
}


static inline void inode_lock_shared(struct inode *inode)
{
	down_read(&inode->i_rwsem);
}


static inline void inode_unlock_shared(struct inode *inode)
{
	up_read(&inode->i_rwsem);
}


static inline uid_t i_uid_read(const struct inode *inode)
{
	return inode->i_uid.val;
}


static inline gid_t i_gid_read(const struct inode *inode)
{
	return inode->i_gid.val;
}


static inline void i_uid_write(struct inode *inode, uid_t uid)
{
	(void)inode;
	(void)uid;
}


static inline void i_gid_write(struct inode *inode, gid_t gid)
{
	(void)inode;
	(void)gid;
}


static inline int posix_acl_chmod(struct inode *inode, umode_t mode)
{
	(void)inode;
	(void)mode;
	return 0;
}


extern struct timespec current_time(struct inode *inode);


extern int setattr_prepare(struct dentry *dentry, struct iattr *attr);


extern void init_special_inode(struct inode *inode, umode_t mode, dev_t dev);


extern void inc_nlink(struct inode *inode);


extern void clear_nlink(struct inode *inode);


extern void set_nlink(struct inode *inode, unsigned int nlink);


extern void drop_nlink(struct inode *inode);


extern void ihold(struct inode *inode);


extern struct inode *new_inode(struct super_block *sb);


extern void unlock_new_inode(struct inode *inode);


extern void iget_failed(struct inode *inode);


extern struct inode *iget_locked(struct super_block *sb, unsigned long ino);


extern void iput(struct inode *inode);


extern void clear_inode(struct inode *inode);


extern bool is_bad_inode(struct inode *inode);


extern void make_bad_inode(struct inode *inode);


extern struct inode *ilookup(struct super_block *sb, unsigned long ino);


extern int insert_inode_locked(struct inode *inode);


extern void inode_init_once(struct inode *inode);


extern ssize_t generic_file_splice_read(struct file *file, loff_t *pos, struct pipe_inode_info *pipe, size_t len, unsigned int flags);


extern int generic_file_readonly_mmap(struct file *file, struct vm_area_struct *vma);


extern ssize_t generic_file_write_iter(struct kiocb *iocb, struct iov_iter *iter);


extern ssize_t generic_file_read_iter(struct kiocb *iocb, struct iov_iter *iter);


extern int generic_file_open(struct inode *inode, struct file *file);


extern int file_write_and_wait_range(struct file *file, loff_t start, loff_t end);


extern const char *simple_get_link(struct dentry *dentry, struct inode *inode, struct delayed_call *done);


extern void truncate_setsize(struct inode *inode, loff_t size);


extern void truncate_inode_pages_final(struct address_space *mapping);


extern struct dentry *generic_fh_to_dentry(struct super_block *sb, struct fid *fid, int len, int type,
		struct inode *(*getInode)(struct super_block *sb, uint64_t ino, uint32_t gen));


extern struct dentry *generic_fh_to_parent(struct super_block *sb, struct fid *fid, int len, int type,
		struct inode *(*getInode)(struct super_block *sb, uint64_t ino, uint32_t gen));


extern int register_filesystem(struct file_system_type *type);


extern int unregister_filesystem(struct file_system_type *type);


extern int sync_filesystem(struct super_block *sb);


#endif /* _OS_PHOENIX_FS_H_ */
