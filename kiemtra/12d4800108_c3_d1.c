#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <time.h>
void hienThiQuyen(mode_t mode) {
    char quyen[10];

    quyen[0] = (mode & S_IRUSR) ? 'r' : '-';
    quyen[1] = (mode & S_IWUSR) ? 'w' : '-';
    quyen[2] = (mode & S_IXUSR) ? 'x' : '-';

    quyen[3] = (mode & S_IRGRP) ? 'r' : '-';
    quyen[4] = (mode & S_IWGRP) ? 'w' : '-';
    quyen[5] = (mode & S_IXGRP) ? 'x' : '-';

    quyen[6] = (mode & S_IROTH) ? 'r' : '-';
    quyen[7] = (mode & S_IWOTH) ? 'w' : '-';
    quyen[8] = (mode & S_IXOTH) ? 'x' : '-';

    quyen[9] = '\0';

    printf("Quyen truy cap: %s\n", quyen);
    printf("Quyen bat phan: %04o\n", mode & 0777);
}
int main(int argc, char *argv[]) {

    // Kiem tra tham so
    if (argc < 2) {
        fprintf(stderr, "Cach dung: %s <duong_dan>\n", argv[0]);
        return 1;
    }

    int hop_le = 0;
    int loi = 0;

    // Duyet tung duong dan
    for (int i = 1; i < argc; i++) {

        struct stat st;

        printf("\n========== %s ==========\n", argv[i]);

        // Lay thong tin tep
        if (lstat(argv[i], &st) == -1) {
            fprintf(stderr, "Loi %s: %s\n",
                    argv[i], strerror(errno));
            loi++;
            continue;
        }

        hop_le++;

        // Xac dinh loai tep
        if (S_ISREG(st.st_mode)) {
            printf("Loai tep: Tep thong thuong\n");
        }
        else if (S_ISDIR(st.st_mode)) {
            printf("Loai tep: Thu muc\n");
        }
        else if (S_ISLNK(st.st_mode)) {
            printf("Loai tep: Lien ket mem\n");
        }
        else {
            printf("Loai tep: Loai khac\n");
        }
	        printf("Kich thuoc: %ld byte\n", (long)st.st_size);

        printf("So lien ket cung: %ld\n", (long)st.st_nlink);

        printf("Inode: %ld\n", (long)st.st_ino);

        hienThiQuyen(st.st_mode);

        printf("Lan sua doi cuoi: %s", ctime(&st.st_mtime));

    }

        printf("\n========== TONG KET ==========\n");
    printf("So duong dan hop le: %d\n", hop_le);
    printf("So duong dan loi: %d\n", loi);

    if (loi > 0) {
        return 1;
    }

    return 0;
}

