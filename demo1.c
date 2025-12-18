#include <stdio.h>
#include <string.h>

/**
 * MAX_NAME_LEN: do dai toi da cua ten sinh vien (bao gom ky tu ket thuc chuoi).
 * MAX_STUDENTS: so luong sinh vien toi da co the quan ly trong bo nho.
 * MAX_INPUT_STUDENTS: so luong sinh vien toi da cho phep nhap moi moi lan chay.
 */
#define MAX_NAME_LEN 50
#define MAX_STUDENTS 100
#define MAX_INPUT_STUDENTS 5
#define MIN_AGE 0
#define MAX_AGE 70
#define MIN_GPA 0.0f
#define MAX_GPA 4.0f

/**
 * Cau truc luu tru thong tin mot sinh vien.
 * - id  : ma so sinh vien
 * - name: ho va ten
 * - age : tuoi
 * - gpa : diem trung binh
 */
typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    int age;
    float gpa;
} Student;

// Don gian hoa viec lam sach buffer sau scanf
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* discard */
    }
}

/**
 * In danh sach sinh vien ra man hinh duoi dang bang.
 *
 * @param students  Mang cac sinh vien.
 * @param n         So luong sinh vien trong mang.
 */
void printStudents(Student students[], int n) {
    // In tiêu đề bảng
    printf("%-5s %-20s %-5s %-5s\n", "ID", "Name", "Age", "GPA");
    printf("======================================\n");

    // In danh sách sinh viên
    for (int i = 0; i < n; i++) {
        printf("%-5d %-20s %-5d %-5.2f\n",
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].gpa);
    }
}

/**
 * Tim kiem sinh vien theo ID trong mang.
 *
 * @param students  Mang cac sinh vien.
 * @param n         So luong sinh vien trong mang.
 * @param id        Ma so sinh vien can tim.
 * @return          Chi so (index) trong mang neu tim thay, -1 neu khong tim thay.
 */
int findStudentById(Student students[], int n, int id) {
    for (int i = 0; i < n; i++) {
        if (students[i].id == id) {
            return i;
        }
    }
    return -1;
}

/**
 * Luu toan bo danh sach sinh vien vao file van ban.
 *
 * Ham se GHI DE file: ghi lai tieu de va toan bo danh sach hien tai.
 * Moi lan goi ham nay, file se chi con cac sinh vien trong mang truyen vao.
 *
 * @param students  Mang cac sinh vien.
 * @param n         So luong sinh vien can ghi.
 * @param filename  Ten file se ghi du lieu (VD: \"students.txt\").
 */
void saveToFile(Student students[], int n, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        printf("Khong mo duoc file %s de ghi!\n", filename);
        return;
    }

    // Ghi tieu de
    fprintf(f, "ID\tName\tAge\tGPA\n");

    // Ghi tung sinh vien
    for (int i = 0; i < n; i++) {
        fprintf(f, "%d\t%s\t%d\t%.2f\n",
                students[i].id,
                students[i].name,
                students[i].age,
                students[i].gpa);
    }

    fclose(f);
    printf("Da luu danh sach vao file %s\n", filename);
}

/**
 * Doc danh sach sinh vien tu file van ban va luu vao mang.
 *
 * @param students  Mang de luu cac sinh vien doc duoc.
 * @param max_n     So luong phan tu toi da cua mang.
 * @param filename  Ten file nguon (VD: \"students.txt\").
 * @return          So sinh vien thuc te doc duoc (>=0).
 */
int loadFromFile(Student students[], int max_n, const char *filename) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        printf("Khong mo duoc file %s de doc!\n", filename);
        return 0;
    }

    char line[256];
    int count = 0;

    // Doc va bo qua dong tieu de
    if (fgets(line, sizeof(line), f) == NULL) {
        fclose(f);
        return 0;
    }

    // Doc tung dong du lieu
    while (count < max_n && fgets(line, sizeof(line), f) != NULL) {
        int id, age;
        float gpa;
        char name[MAX_NAME_LEN];

        if (sscanf(line, "%d\t%49[^\t]\t%d\t%f", &id, name, &age, &gpa) == 4) {
            if (id <= 0 || age < MIN_AGE || age > MAX_AGE || gpa < MIN_GPA || gpa > MAX_GPA) {
                // Bo qua dong khong hop le
                continue;
            }
            students[count].id = id;
            strncpy(students[count].name, name, MAX_NAME_LEN - 1);
            students[count].name[MAX_NAME_LEN - 1] = '\0';
            students[count].age = age;
            students[count].gpa = gpa;
            count++;
        }
    }

    fclose(f);
    return count;
}

/**
 * Khoi tao file students.txt voi 10 sinh vien mau neu file chua ton tai.
 * File duoc tao se co dong tieu de va 10 dong du lieu mau.
 */
void initFileIfNeeded(const char *filename) {
    FILE *fCheck = fopen(filename, "r");
    if (fCheck != NULL) {
        // File da ton tai, khong lam gi
        fclose(fCheck);
        return;
    }

    // Tao 10 sinh vien mau
    Student samples[10] = {
        {1,  "Nguyen Van A", 20, 3.2f},
        {2,  "Tran Thi B",   21, 3.5f},
        {3,  "Le Van C",     19, 3.8f},
        {4,  "Pham Van D",   22, 2.9f},
        {5,  "Hoang Thi E",  20, 3.9f},
        {6,  "Bui Van F",    18, 2.5f},
        {7,  "Do Thi G",     21, 3.1f},
        {8,  "Phan Van H",   20, 2.8f},
        {9,  "Vu Thi I",     19, 3.0f},
        {10, "Dang Van K",   22, 3.4f}
    };

    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        printf("Khong the tao file %s!\n", filename);
        return;
    }

    // Ghi tieu de
    fprintf(f, "ID\tName\tAge\tGPA\n");

    // Ghi 10 sinh vien mau
    for (int i = 0; i < 10; i++) {
        fprintf(f, "%d\t%s\t%d\t%.2f\n",
                samples[i].id,
                samples[i].name,
                samples[i].age,
                samples[i].gpa);
    }

    fclose(f);
    printf("Da tao file %s voi 10 sinh vien mau.\n", filename);
}

/**
 * Tinh GPA trung binh cua mot lop.
 *
 * Ham se tra ve 0.0f neu so luong sinh vien n <= 0 de tranh chia cho 0.
 *
 * @param students  Mang cac sinh vien.
 * @param n         So luong sinh vien trong mang.
 * @return          GPA trung binh (float).
 */
float calcAverageGPA(Student students[], int n) {
    if (n <= 0) {
        return 0.0f;
    }

    float sum = 0.0f;
    for (int i = 0; i < n; i++) {
        sum += students[i].gpa;
    }
    return sum / n;
}

/**
 * Sap xep danh sach sinh vien theo GPA giam dan (bubble sort don gian).
 *
 * @param students  Mang cac sinh vien.
 * @param n         So luong sinh vien trong mang.
 */
void sortByGpaDesc(Student students[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (students[j].gpa > students[i].gpa) {
                Student tmp = students[i];
                students[i] = students[j];
                students[j] = tmp;
            }
        }
    }
}

/**
 * Chay cac test case cho ham findStudentById va calcAverageGPA su dung 10 sinh vien mau.
 *
 * - Test findStudentById:
 *   + ID ton tai.
 *   + ID khong ton tai.
 *   + ID am.
 * - Test calcAverageGPA:
 *   + Danh sach khong rong.
 *   + Danh sach rong (n = 0) de dam bao khong chia cho 0.
 */
void runFindByIdTests() {
    Student samples[10] = {
        {1,  "Nguyen Van A", 20, 3.2f},
        {2,  "Tran Thi B",   21, 3.5f},
        {3,  "Le Van C",     19, 3.8f},
        {4,  "Pham Van D",   22, 2.9f},
        {5,  "Hoang Thi E",  20, 3.9f},
        {6,  "Bui Van F",    18, 2.5f},
        {7,  "Do Thi G",     21, 3.1f},
        {8,  "Phan Van H",   20, 2.8f},
        {9,  "Vu Thi I",     19, 3.0f},
        {10, "Dang Van K",   22, 3.4f}
    };
    int n = 10;

    printf("\n==== Test ham findStudentById ====\n");

    // Test 1: ID ton tai
    int id1 = 3;
    int idx = findStudentById(samples, n, id1);
    if (idx != -1) {
        printf("Test 1 - ID %d ton tai: PASS (ten = %s)\n", id1, samples[idx].name);
    } else {
        printf("Test 1 - ID %d ton tai: FAIL (khong tim thay)\n", id1);
    }

    printf("\n==== Test ham calcAverageGPA ====\n");

    // Test GPA trung binh voi danh sach khong rong
    float avgNonEmpty = calcAverageGPA(samples, n);
    printf("Test GPA - danh sach %d sinh vien: GPA TB = %.2f\n", n, avgNonEmpty);

    // Test GPA trung binh voi danh sach rong (n = 0)
    float avgEmpty = calcAverageGPA(samples, 0);
    if (avgEmpty == 0.0f) {
        printf("Test GPA - danh sach rong: PASS (tra ve 0.0)\n");
    } else {
        printf("Test GPA - danh sach rong: FAIL (gia tri = %.2f, mong doi = 0.0)\n", avgEmpty);
    }

    // Test 2: ID khong ton tai
    int id2 = 999;
    idx = findStudentById(samples, n, id2);
    if (idx == -1) {
        printf("Test 2 - ID %d khong ton tai: PASS (khong tim thay)\n", id2);
    } else {
        printf("Test 2 - ID %d khong ton tai: FAIL (tim thay o index %d)\n", id2, idx);
    }

    // Test 3: ID am
    int id3 = -5;
    idx = findStudentById(samples, n, id3);
    if (idx == -1) {
        printf("Test 3 - ID %d am: PASS (khong tim thay)\n", id3);
    } else {
        printf("Test 3 - ID %d am: FAIL (tim thay o index %d)\n", id3, idx);
    }
}

/**
 * Ham main: hien menu va thuc hien cac chuc nang quan ly sinh vien.
 *
 * Menu:
 * 1. Them sinh vien
 * 2. In danh sach sinh vien
 * 3. Luu danh sach vao file
 * 4. Doc danh sach tu file
 * 5. Tim sinh vien theo ID
 * 6. Tinh GPA trung binh
 * 7. Sap xep sinh vien theo GPA giam dan
 * 0. Thoat
 */
int main() {
    const char *filename = "students.txt";

    // Dam bao file luon co san 10 sinh vien mau (neu chua ton tai)
    initFileIfNeeded(filename);

    Student students[MAX_STUDENTS];
    int count = loadFromFile(students, MAX_STUDENTS, filename);
    int choice;

    do {
        printf("\n===== MENU QUAN LY SINH VIEN =====\n");
        printf("1. Them sinh vien\n");
        printf("2. In danh sach sinh vien\n");
        printf("3. Luu danh sach vao file\n");
        printf("4. Doc danh sach tu file\n");
        printf("5. Tim sinh vien theo ID\n");
        printf("6. Tinh GPA trung binh\n");
        printf("7. Sap xep sinh vien theo GPA giam dan\n");
        printf("0. Thoat\n");
        printf("Chon chuc nang: ");
        scanf("%d", &choice);

        if (choice == 1) {
            if (count >= MAX_STUDENTS) {
                printf("Danh sach da day, khong the them!\n");
                continue;
            }
            int maxCanAdd = MAX_INPUT_STUDENTS;
            if (maxCanAdd > MAX_STUDENTS - count) {
                maxCanAdd = MAX_STUDENTS - count;
            }
            int n;
            printf("Nhap so luong sinh vien muon them (toi da %d): ", maxCanAdd);
            if (scanf("%d", &n) != 1) {
                printf("Nhap khong hop le!\n");
                clearInputBuffer();
                continue;
            }
            if (n < 1 || n > maxCanAdd) {
                printf("So luong khong hop le!\n");
                continue;
            }
            for (int i = 0; i < n; i++) {
                printf("\nNhap thong tin sinh vien thu %d:\n", count + 1);
                // ID
                int id;
                printf("ID (so duong, khong trung): ");
                if (scanf("%d", &id) != 1) {
                    printf("Nhap ID khong hop le, bo qua sinh vien nay.\n");
                    clearInputBuffer();
                    continue;
                }
                if (id <= 0 || findStudentById(students, count, id) != -1) {
                    printf("ID phai la so duong va khong trung. Bo qua sinh vien nay.\n");
                    clearInputBuffer();
                    continue;
                }
                students[count].id = id;

                printf("Ten: ");
                clearInputBuffer(); // bo ky tu '\n' con lai
                fgets(students[count].name, MAX_NAME_LEN, stdin);
                size_t len = strlen(students[count].name);
                if (len > 0 && students[count].name[len - 1] == '\n') {
                    students[count].name[len - 1] = '\0';
                }
                if (students[count].name[0] == '\0') {
                    printf("Ten khong duoc rong. Bo qua sinh vien nay.\n");
                    continue;
                }

                printf("Tuoi (%d-%d): ", MIN_AGE, MAX_AGE);
                if (scanf("%d", &students[count].age) != 1) {
                    printf("Nhap tuoi khong hop le, bo qua sinh vien nay.\n");
                    clearInputBuffer();
                    continue;
                }
                if (students[count].age < MIN_AGE || students[count].age > MAX_AGE) {
                    printf("Tuoi phai trong khoang %d-%d. Bo qua sinh vien nay.\n", MIN_AGE, MAX_AGE);
                    continue;
                }

                printf("GPA (%.1f-%.1f): ", MIN_GPA, MAX_GPA);
                if (scanf("%f", &students[count].gpa) != 1) {
                    printf("Nhap GPA khong hop le, bo qua sinh vien nay.\n");
                    clearInputBuffer();
                    continue;
                }
                if (students[count].gpa < MIN_GPA || students[count].gpa > MAX_GPA) {
                    printf("GPA phai trong khoang %.1f-%.1f. Bo qua sinh vien nay.\n", MIN_GPA, MAX_GPA);
                    continue;
                }

                count++;
            }
        } else if (choice == 2) {
            if (count == 0) {
                printf("Danh sach rong!\n");
            } else {
                printStudents(students, count);
            }
        } else if (choice == 3) {
            saveToFile(students, count, filename);
        } else if (choice == 4) {
            count = loadFromFile(students, MAX_STUDENTS, filename);
            printf("Da doc %d sinh vien tu file.\n", count);
        } else if (choice == 5) {
            if (count == 0) {
                printf("Danh sach rong!\n");
            } else {
                int id;
                printf("Nhap ID can tim: ");
                if (scanf("%d", &id) != 1) {
                    printf("Nhap ID khong hop le!\n");
                    clearInputBuffer();
                    continue;
                }
                int idx = findStudentById(students, count, id);
                if (idx == -1) {
                    printf("Khong tim thay sinh vien co ID %d.\n", id);
                } else {
                    printf("Tim thay sinh vien:\n");
                    printStudents(&students[idx], 1);
                }
            }
        } else if (choice == 6) {
            float avg = calcAverageGPA(students, count);
            printf("GPA trung binh cua lop: %.2f\n", avg);
        } else if (choice == 7) {
            sortByGpaDesc(students, count);
            printf("Da sap xep sinh vien theo GPA giam dan.\n");
            printStudents(students, count);
        } else if (choice != 0) {
            printf("Lua chon khong hop le!\n");
        }
    } while (choice != 0);

    return 0;
}

