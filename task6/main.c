#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <time.h>
#include <pwd.h>
#include <grp.h>

int main(int argc, char *argv[]) {
	if (argc != 2) {
		fprintf(stderr, "Usage: %s <file_path>\n", argv[0]);
		return 1;
	}

	struct stat st;
	if (stat(argv[1], &st) == -1) {
		perror("stat");
		return 1;
	}

	printf("File: %s\n", argv[1]);
	printf("Size: %ld\tBlocks: %ld\n", st.st_size, st.st_blocks);
	printf("Inode: %lu\tLinks: %lu\n", (unsigned long)st.st_ino, (unsigned long)st.st_nlink);
	printf("Mode: %04o\n", st.st_mode & 0777);

	// Имя владельца
	struct passwd *pwd = getpwuid(st.st_uid);
	printf("UID: %u (%s)\n", st.st_uid, pwd ? pwd->pw_name : "unknown");

 	// Имя группы
	struct group *grp = getgrgid(st.st_gid);
	printf("GID: %u (%s)\n", st.st_gid, grp ? grp->gr_name : "unknown");

	// Время последней модификации, доступа, изменения 
	char timebuf[64];
    	strftime(timebuf, sizeof(timebuf), "%Y-%m-%d %H:%M:%S", localtime(&st.st_mtime));
    	printf("Modify: %s\n", timebuf);
    	strftime(timebuf, sizeof(timebuf), "%Y-%m-%d %H:%M:%S", localtime(&st.st_atime));
    	printf("Access: %s\n", timebuf);
    	strftime(timebuf, sizeof(timebuf), "%Y-%m-%d %H:%M:%S", localtime(&st.st_ctime));
    	printf("Change: %s\n", timebuf);

    	return 0;
}
