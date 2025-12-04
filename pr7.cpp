#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ROOMS 100
#define DEFAULT_ITEMS_PER_PAGE 10

typedef struct {
    char roomId[6]; 
    int type;       
    double price;  
    int status;    
} Room;

typedef struct {
    char bookId[8];     
    char roomId[6];
    char cusName[64];
    int days;
    char checkInDate[11]; 
    double totalCost;
} Booking;

Room rooms[MAX_ROOMS];
int roomCount = 0;

Booking bookings[MAX_ROOMS];
int bookingCount = 0;

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void trim(char *s) {
    int i, start = 0, end = (int)strlen(s) - 1;
    if (end >= 0 && s[end] == '\n') s[end--] = '\0';
    while (s[start] && isspace((unsigned char)s[start])) start++;
    while (end >= start && isspace((unsigned char)s[end])) end--;
    if (start == 0 && end == (int)strlen(s) - 1) return;
    if (start > end) { s[0] = '\0'; return; }
    for (i = start; i <= end; ++i) s[i - start] = s[i];
    s[i - start] = '\0';
}

int findRoomIndexById(const char *id) {
    for (int i = 0; i < roomCount; ++i) {
        if (strcmp(rooms[i].roomId, id) == 0) return i;
    }
    return -1;
}

int isValidRoomIdFormat(const char *id) {
    int len = (int)strlen(id);
    if (len < 3 || len > 4) return 0;
    for (int i = 0; i < len; ++i) {
        if (!isdigit((unsigned char)id[i])) return 0;
    }
    return 1;
}

int isLeapYear(int y) {
    if (y % 400 == 0) return 1;
    if (y % 100 == 0) return 0;
    return (y % 4 == 0);
}

int isValidDateFormat(const char *s) {
    if (!s) return 0;
    if (strlen(s) != 10) return 0;
    if (s[2] != '/' || s[5] != '/') return 0;
    for (int i = 0; i < 10; ++i) {
        if (i == 2 || i == 5) continue;
        if (!isdigit((unsigned char)s[i])) return 0;
    }
    char daybuf[3], monbuf[3], yearbuf[5];
    memcpy(daybuf, s, 2); daybuf[2] = '\0';
    memcpy(monbuf, s + 3, 2); monbuf[2] = '\0';
    memcpy(yearbuf, s + 6, 4); yearbuf[4] = '\0';
    int d = atoi(daybuf), m = atoi(monbuf), y = atoi(yearbuf);
    if (y < 1900 || y > 9999) return 0;
    if (m < 1 || m > 12) return 0;
    int mdays = 31;
    if (m == 4 || m == 6 || m == 9 || m == 11) mdays = 30;
    else if (m == 2) mdays = isLeapYear(y) ? 29 : 28;
    if (d < 1 || d > mdays) return 0;
    return 1;
}

void parseDateDMY(const char *s, int *y, int *m, int *d) {
    char daybuf[3], monbuf[3], yearbuf[5];
    memcpy(daybuf, s, 2); daybuf[2] = '\0';
    memcpy(monbuf, s + 3, 2); monbuf[2] = '\0';
    memcpy(yearbuf, s + 6, 4); yearbuf[4] = '\0';
    *y = atoi(yearbuf);
    *m = atoi(monbuf);
    *d = atoi(daybuf);
}

void addNewRoom() {
    char buffer[128];
    char idbuf[6];
    int type;
    double price;
    while (1) {
        printf("Nhap ma phong (3-4 chu so, vi du 101, 205): ");
        if (!fgets(buffer, sizeof(buffer), stdin)) { printf("Loi nhap. Thoat.\n"); exit(1); }
        trim(buffer);
        if (strlen(buffer) == 0) { printf("Loi: So phong khong duoc de trong! Nhap lai.\n"); continue; }
        if (!isValidRoomIdFormat(buffer)) { printf("Loi: Ma phong phai gom 3 hoac 4 chu so. Nhap lai.\n"); continue; }
        if (findRoomIndexById(buffer) != -1) { printf("Loi: Phong [%s] da ton tai! Nhap ma khac.\n", buffer); continue; }
        strncpy(idbuf, buffer, sizeof(idbuf) - 1); idbuf[sizeof(idbuf) - 1] = '\0';
        break;
    }
    while (1) {
        printf("Nhap loai phong (1: Don, 2: Doi): ");
        if (!fgets(buffer, sizeof(buffer), stdin)) { printf("Loi nhap. Thoat.\n"); exit(1); }
        trim(buffer);
        if (strlen(buffer) == 0) { printf("Loi: Type khong duoc de trong! Nhap lai.\n"); continue; }
        char *endptr;
        long val = strtol(buffer, &endptr, 10);
        if (endptr == buffer || *endptr != '\0') { printf("Loi: Vui long nhap 1 hoac 2. Nhap lai.\n"); continue; }
        if (val != 1 && val != 2) { printf("Loi: Type chi duoc 1 hoac 2. Nhap lai.\n"); continue; }
        type = (int)val; break;
    }
    while (1) {
        printf("Nhap gia phong (> 0): ");
        if (!fgets(buffer, sizeof(buffer), stdin)) { printf("Loi nhap. Thoat.\n"); exit(1); }
        trim(buffer);
        if (strlen(buffer) == 0) { printf("Loi: Gia phong khong duoc de trong! Nhap lai.\n"); continue; }
        char *endptr;
        double val = strtod(buffer, &endptr);
        if (endptr == buffer || *endptr != '\0') { printf("Loi: Vui long nhap mot so hop le. Nhap lai.\n"); continue; }
        if (val <= 0.0) { printf("Loi: Gia phong phai lon hon 0. Nhap lai.\n"); continue; }
        price = val; break;
    }
    if (roomCount >= MAX_ROOMS) { printf("Loi: Danh sach phong day. Khong the them.\n"); return; }
    strncpy(rooms[roomCount].roomId, idbuf, sizeof(rooms[roomCount].roomId) - 1);
    rooms[roomCount].roomId[sizeof(rooms[roomCount].roomId) - 1] = '\0';
    rooms[roomCount].type = type;
    rooms[roomCount].price = price;
    rooms[roomCount].status = 0;
    roomCount++;
    printf("Them phong thanh cong! Phong [%s] duoc tao voi trang thai 'Trong'.\n", idbuf);
    printf("Bam Enter de tro ve menu chinh...");
    fgets(buffer, sizeof(buffer), stdin);
}

void updateRoom() {
    char buffer[128];
    char idbuf[6];
    int idx;
    while (1) {
        printf("Nhap ma phong can cap nhat: ");
        if (!fgets(buffer, sizeof(buffer), stdin)) { printf("Loi nhap. Thoat.\n"); exit(1); }
        trim(buffer);
        if (strlen(buffer) == 0) { printf("Loi: Ma phong khong duoc de trong! Nhap lai.\n"); continue; }
        if (!isValidRoomIdFormat(buffer)) { printf("Loi: Ma phong phai gom 3 hoac 4 chu so. Nhap lai.\n"); continue; }
        idx = findRoomIndexById(buffer);
        if (idx == -1) { printf("Loi: Khong tim thay phong [%s]! Nhap lai.\n", buffer); continue; }

        if (rooms[idx].status == 1) {
            printf("Loi: Phong [%s] dang co khach, khong duoc cap nhat! Nhap ma khac.\n", buffer);
            continue;
        }
        if (rooms[idx].status == 2) {
            printf("Loi: Phong [%s] dang o trang thai 'Bao tri', khong duoc cap nhat! Nhap ma khac.\n", buffer);
            continue;
        }

        strncpy(idbuf, buffer, sizeof(idbuf) - 1); idbuf[sizeof(idbuf) - 1] = '\0';
        break;
    }

    printf("Thong tin hien tai cua phong [%s]: Type=%d, Price=%.2f, Status=%d\n",
           rooms[idx].roomId, rooms[idx].type, rooms[idx].price, rooms[idx].status);

    int newType;
    while (1) {
        printf("Nhap loai phong moi (1: Don, 2: Doi): ");
        if (!fgets(buffer, sizeof(buffer), stdin)) { printf("Loi nhap. Thoat.\n"); exit(1); }
        trim(buffer);
        if (strlen(buffer) == 0) { printf("Loi: Type khong duoc de trong! Nhap lai.\n"); continue; }
        char *endptr;
        long val = strtol(buffer, &endptr, 10);
        if (endptr == buffer || *endptr != '\0') { printf("Loi: Vui long nhap so nguyen (1 hoac 2). Nhap lai.\n"); continue; }
        if (val != 1 && val != 2) { printf("Loi: Type chi duoc 1 hoac 2. Nhap lai.\n"); continue; }
        newType = (int)val;
        break;
    }

    double newPrice;
    while (1) {
        printf("Nhap gia phong moi (> 0): ");
        if (!fgets(buffer, sizeof(buffer), stdin)) { printf("Loi nhap. Thoat.\n"); exit(1); }
        trim(buffer);
        if (strlen(buffer) == 0) { printf("Loi: Gia phong khong duoc de trong! Nhap lai.\n"); continue; }
        char *endptr;
        double val = strtod(buffer, &endptr);
        if (endptr == buffer || *endptr != '\0') { printf("Loi: Vui long nhap mot so hop le. Nhap lai.\n"); continue; }
        if (val <= 0.0) { printf("Loi: Gia phong phai lon hon 0. Nhap lai.\n"); continue; }
        newPrice = val;
        break;
    }

    rooms[idx].type = newType;
    rooms[idx].price = newPrice;

    printf("Cap nhat thong tin phong [%s] thanh cong!\n", idbuf);
    printf("Thong tin moi: Type=%d, Price=%.2f, Status=%d\n",
           rooms[idx].type, rooms[idx].price, rooms[idx].status);
    printf("Bam Enter de tro ve menu chinh...");
    fgets(buffer, sizeof(buffer), stdin);
}

void maintenanceRoom() {
    char buffer[128];
    int idx;
    char idbuf[6];
    while (1) {
        printf("Nhap ma phong can dua vao bao tri: ");
        if (!fgets(buffer, sizeof(buffer), stdin)) { printf("Loi nhap. Thoat.\n"); exit(1); }
        trim(buffer);
        if (strlen(buffer) == 0) { printf("Loi: Ma phong khong duoc de trong! Nhap lai.\n"); continue; }
        if (!isValidRoomIdFormat(buffer)) { printf("Loi: Ma phong phai gom 3 hoac 4 chu so. Nhap lai.\n"); continue; }
        idx = findRoomIndexById(buffer);
        if (idx == -1) { printf("Loi: Khong tim thay phong [%s]! Nhap lai.\n", buffer); continue; }
        if (rooms[idx].status == 1) { printf("Loi: Phong [%s] dang co khach, khong the dua vao bao tri! Nhap ma khac.\n", buffer); continue; }
        if (rooms[idx].status == 2) { printf("Phong [%s] da o trang thai 'Bao tri'. Khong can thuc hien.\n", buffer); printf("Bam Enter de tro ve menu chinh..."); fgets(buffer, sizeof(buffer), stdin); return; }
        strncpy(idbuf, buffer, sizeof(idbuf) - 1); idbuf[sizeof(idbuf) - 1] = '\0';
        break;
    }
    rooms[idx].status = 2;
    printf("Cap nhat: Phong [%s] da duoc dat vao trang thai 'Bao tri' thanh cong.\n", idbuf);
    printf("Bam Enter de tro ve menu chinh...");
    fgets(buffer, sizeof(buffer), stdin);
}

void listRoomsPaginated() {
    if (roomCount == 0) {
        printf("Danh sach phong hien tai la rong! Vui long them phong truoc.\n");
        printf("Bam Enter de tro ve menu chinh...");
        char tmp[128]; fgets(tmp, sizeof(tmp), stdin);
        return;
    }

    char line[128];
    int itemsPerPage = DEFAULT_ITEMS_PER_PAGE;

    while (1) {
        printf("Nhap so dong tren mot trang (Enter de mac dinh %d): ", DEFAULT_ITEMS_PER_PAGE);
        if (!fgets(line, sizeof(line), stdin)) { printf("Loi nhap. Thoat.\n"); exit(1); }
        trim(line);
        if (strlen(line) == 0) {
            itemsPerPage = DEFAULT_ITEMS_PER_PAGE;
            break;
        }
        char *endptr;
        long v = strtol(line, &endptr, 10);
        if (endptr == line || *endptr != '\0') {
            printf("Nhap khong hop le. Vui long nhap mot so nguyen.\n");
            continue;
        }
        if (v <= 0 || v > MAX_ROOMS) {
            printf("So dong phai > 0 va <= %d. Nhap lai.\n", MAX_ROOMS);
            continue;
        }
        itemsPerPage = (int)v;
        break;
    }

    int totalPages = (roomCount + itemsPerPage - 1) / itemsPerPage;
    int page = 1;

    while (1) {
        int start = (page - 1) * itemsPerPage;
        int end = start + itemsPerPage;
        if (end > roomCount) end = roomCount;

        printf("\n===== DANH SACH PHONG - TRANG %d / %d =====\n", page, totalPages);
        for (int i = 0; i < 43; ++i) putchar('-');
        printf("\n| %-6s | %-6s | %-10s | %-8s |\n", "Room", "Type", "Price", "Status");
        for (int i = 0; i < 43; ++i) putchar('-');

        for (int i = start; i < end; ++i) {
            const char *st = rooms[i].status == 0 ? "Trong" : (rooms[i].status == 1 ? "Dang o" : "Bao tri");
            printf("\n| %-6s | %-6d | %-10.2f | %-8s |\n", rooms[i].roomId, rooms[i].type, rooms[i].price, st);
            for (int j = 0; j < 43; ++j) putchar('-');
        }

        if (page == totalPages) {
            printf("\nDa den trang cuoi. Bam Enter de tro ve menu chinh...");
            if (!fgets(line, sizeof(line), stdin)) exit(1);
            return;
        }

        while (1) {
            printf("\nNhap: (Enter=trang tiep, c=chon trang, k=ve menu) > ");
            if (!fgets(line, sizeof(line), stdin)) exit(1);
            trim(line);
            if (strlen(line) == 0) {
                if (page < totalPages) page++;
                break;
            } else if (line[0] == 'c' || line[0] == 'C') {
                int chosen = -1;
                while (1) {
                    printf("Nhap so trang (1 - %d): ", totalPages);
                    if (!fgets(line, sizeof(line), stdin)) exit(1);
                    trim(line);
                    if (strlen(line) == 0) { printf("Vui long nhap mot so tu 1 den %d.\n", totalPages); continue; }
                    char *endptr;
                    long v = strtol(line, &endptr, 10);
                    if (endptr == line || *endptr != '\0') { printf("Nhap khong hop le. Nhap lai.\n"); continue; }
                    if (v < 1 || v > totalPages) { printf("Chi duoc nhap tu 1 den %d. Nhap lai.\n", totalPages); continue; }
                    chosen = (int)v; break;
                }
                page = chosen;
                break;
            } else if (line[0] == 'k' || line[0] == 'K') {
                return;
            } else {
                printf("Lua chon khong hop le. Vui long nhap lai.\n");
            }
        }
    }
}

void searchRoomsByType() {
    char buffer[128];
    int searchType;
    while (1) {
        printf("Nhap loai phong can tim (1: Don, 2: Doi): ");
        if (!fgets(buffer, sizeof(buffer), stdin)) { printf("Loi nhap. Thoat.\n"); exit(1); }
        trim(buffer);
        if (strlen(buffer) == 0) { printf("Loi: Type khong duoc de trong! Nhap lai.\n"); continue; }
        char *endptr;
        long v = strtol(buffer, &endptr, 10);
        if (endptr == buffer || *endptr != '\0') { printf("Loi: Vui long nhap 1 hoac 2. Nhap lai.\n"); continue; }
        if (v != 1 && v != 2) { printf("Loi: Type chi duoc 1 hoac 2. Nhap lai.\n"); continue; }
        searchType = (int)v;
        break;
    }

    int foundIndices[MAX_ROOMS];
    int foundCount = 0;
    for (int i = 0; i < roomCount; ++i) {
        if (rooms[i].status == 0 && rooms[i].type == searchType) {
            foundIndices[foundCount++] = i;
        }
    }

    if (foundCount == 0) {
        const char *tname = (searchType == 1) ? "Don" : "Doi";
        printf("Hien tai khong co phong trong loai [%s].\n", tname);
        printf("Bam Enter de tro ve menu chinh...");
        fgets(buffer, sizeof(buffer), stdin);
        return;
    }

    printf("\n DANH SACH PHONG TRONG - LOAI %d \n", searchType);
    for (int i = 0; i < 32; ++i) putchar('-');
    printf("\n| %-6s | %-6s | %-10s |\n", "Room", "Type", "Price");
    for (int i = 0; i < 32; ++i) putchar('-');
    for (int k = 0; k < foundCount; ++k) {
        int idx = foundIndices[k];
        printf("\n| %-6s | %-6d | %-10.2f |\n", rooms[idx].roomId, rooms[idx].type, rooms[idx].price);
        for (int i = 0; i < 32; ++i) putchar('-');
    }
    printf("\nBam Enter de tro ve menu chinh...");
    fgets(buffer, sizeof(buffer), stdin);
}


void sortRoomsByPrice() {
    if (roomCount == 0) {
        printf("Danh sach phong hien tai la rong! Khong co gi de sap xep.\n");
        printf("Bam Enter de tro ve menu chinh...");
        char tmp[128]; fgets(tmp, sizeof(tmp), stdin);
        return;
    }

    char buffer[128];
    int chosenType;
    while (1) {
        printf("Chon loai phong de sap xep (1: Don, 2: Doi): ");
        if (!fgets(buffer, sizeof(buffer), stdin)) { printf("Loi nhap. Thoat.\n"); exit(1); }
        trim(buffer);
        if (strlen(buffer) == 0) { printf("Vui long nhap 1 hoac 2. Nhap lai.\n"); continue; }
        char *endptr;
        long v = strtol(buffer, &endptr, 10);
        if (endptr == buffer || *endptr != '\0') { printf("Nhap khong hop le. Nhap lai.\n"); continue; }
        if (v != 1 && v != 2) { printf("Chi duoc nhap 1 hoac 2. Nhap lai.\n"); continue; }
        chosenType = (int)v;
        break;
    }


    Room temp[MAX_ROOMS];
    int m = 0;
    for (int i = 0; i < roomCount; ++i) {
        if (rooms[i].type == chosenType) {
            temp[m++] = rooms[i];
        }
    }

    if (m == 0) {
        printf("Khong co phong loai %d de sap xep.\n", chosenType);
        printf("Bam Enter de tro ve menu chinh...");
        fgets(buffer, sizeof(buffer), stdin);
        return;
    }

    int swapped;
    for (int i = 0; i < m - 1; ++i) {
        swapped = 0;
        for (int j = 0; j < m - 1 - i; ++j) {
            if (temp[j].price > temp[j+1].price) {
                Room t = temp[j];
                temp[j] = temp[j+1];
                temp[j+1] = t;
                swapped = 1;
            }
        }
        if (!swapped) break; 
    }

    // In ket qua
    printf("\n  DANH SACH PHONG LOAI %d DA DUOC SAP XEP (GIA TANG DAN)  \n", chosenType);
    for (int i = 0; i < 43; ++i) putchar('-');
    printf("\n| %-6s | %-6s | %-10s | %-8s |\n", "Room", "Type", "Price", "Status");
    for (int i = 0; i < 43; ++i) putchar('-');
    for (int i = 0; i < m; ++i) {
        const char *st = temp[i].status == 0 ? "Trong" : (temp[i].status == 1 ? "Dang o" : "Bao tri");
        printf("\n| %-6s | %-6d | %-10.2f | %-8s |\n", temp[i].roomId, temp[i].type, temp[i].price, st);
        for (int j = 0; j < 43; ++j) putchar('-');
    }

    printf("\nDa sap xep thanh cong theo gia TANG DAN.\n");
    printf("Bam Enter de tro ve menu chinh...");
    fgets(buffer, sizeof(buffer), stdin);
}


void checkInRoom() {
    char buffer[256];
    char roomId[6];
    char cusName[64];
    char datebuf[11];
    int days = 0;

    while (1) {
        printf("Nhap ma phong muon check-in: ");
        if (!fgets(buffer, sizeof(buffer), stdin)) { printf("Loi nhap. Thoat.\n"); exit(1); }
        trim(buffer);
        if (strlen(buffer) == 0) { printf("Loi: Ma phong khong duoc de trong! Nhap lai.\n"); continue; }
        if (!isValidRoomIdFormat(buffer)) { printf("Loi: Ma phong phai gom 3 hoac 4 chu so. Nhap lai.\n"); continue; }
        strncpy(roomId, buffer, sizeof(roomId) - 1); roomId[sizeof(roomId) - 1] = '\0';
        break;
    }

    int idx = findRoomIndexById(roomId);
    if (idx == -1) {
        printf("Loi: Khong tim thay phong [%s]!\n", roomId);
        printf("Bam Enter de tro ve menu chinh...");
        fgets(buffer, sizeof(buffer), stdin);
        return;
    }

    if (rooms[idx].status == 1) {
        printf("Loi: Phong [%s] da co khach!\n", roomId);
        printf("Bam Enter de tro ve menu chinh...");
        fgets(buffer, sizeof(buffer), stdin);
        return;
    }
    if (rooms[idx].status == 2) {
        printf("Loi: Phong [%s] dang bao tri!\n", roomId);
        printf("Bam Enter de tro ve menu chinh...");
        fgets(buffer, sizeof(buffer), stdin);
        return;
    }

    while (1) {
        printf("Nhap ten khach hang: ");
        if (!fgets(buffer, sizeof(buffer), stdin)) { printf("Loi nhap. Thoat.\n"); exit(1); }
        trim(buffer);
        if (strlen(buffer) == 0) { printf("Loi: Ten khach khong duoc de trong! Nhap lai.\n"); continue; }
        strncpy(cusName, buffer, sizeof(cusName) - 1);
        cusName[sizeof(cusName) - 1] = '\0';
        break;
    }

    while (1) {
        printf("Nhap so ngay o (days): ");
        if (!fgets(buffer, sizeof(buffer), stdin)) { printf("Loi nhap. Thoat.\n"); exit(1); }
        trim(buffer);
        if (strlen(buffer) == 0) { printf("Loi: So ngay khong duoc de trong! Nhap lai.\n"); continue; }
        char *endptr;
        long v = strtol(buffer, &endptr, 10);
        if (endptr == buffer || *endptr != '\0') { printf("Loi: Vui long nhap mot so nguyen hop le. Nhap lai.\n"); continue; }
        if (v <= 0) { printf("Loi: So ngay o phai lon hon 0!\n"); continue; }
        days = (int)v;
        break;
    }

    while (1) {
        printf("Nhap ngay nhan phong (DD/MM/YYYY): ");
        if (!fgets(buffer, sizeof(buffer), stdin)) { printf("Loi nhap. Thoat.\n"); exit(1); }
        trim(buffer);
        if (strlen(buffer) == 0) { printf("Loi: Ngay nhan phong khong duoc de trong! Nhap lai.\n"); continue; }
        if (!isValidDateFormat(buffer)) {
            printf("Loi: Ngay nhan phong phai dung dinh dang DD/MM/YYYY!\n");
            continue;
        }
        strncpy(datebuf, buffer, sizeof(datebuf) - 1);
        datebuf[sizeof(datebuf) - 1] = '\0';
        break;
    }

    if (bookingCount >= MAX_ROOMS) {
        printf("Loi: Khong the tao booking nua (full)!\n");
        printf("Bam Enter de tro ve menu chinh...");
        fgets(buffer, sizeof(buffer), stdin);
        return;
    }

    snprintf(bookings[bookingCount].bookId, sizeof(bookings[bookingCount].bookId), "B%03d", bookingCount + 1);
    strncpy(bookings[bookingCount].roomId, roomId, sizeof(bookings[bookingCount].roomId) - 1);
    bookings[bookingCount].roomId[sizeof(bookings[bookingCount].roomId) - 1] = '\0';
    strncpy(bookings[bookingCount].cusName, cusName, sizeof(bookings[bookingCount].cusName) - 1);
    bookings[bookingCount].cusName[sizeof(bookings[bookingCount].cusName) - 1] = '\0';
    bookings[bookingCount].days = days;
    strncpy(bookings[bookingCount].checkInDate, datebuf, sizeof(bookings[bookingCount].checkInDate) - 1);
    bookings[bookingCount].checkInDate[sizeof(bookings[bookingCount].checkInDate) - 1] = '\0';
    bookings[bookingCount].totalCost = rooms[idx].price * (double)days;

    rooms[idx].status = 1;

    printf("Check-in thanh cong! Ma dat phong: %s\n", bookings[bookingCount].bookId);
    printf("\n----- HOA DON CHI TIET -----\n");
    printf("Ma dat phong : %s\n", bookings[bookingCount].bookId);
    printf("Phong        : %s\n", bookings[bookingCount].roomId);
    printf("Khach hang   : %s\n", bookings[bookingCount].cusName);
    printf("Ngay nhan    : %s\n", bookings[bookingCount].checkInDate);
    printf("So ngay o    : %d\n", bookings[bookingCount].days);
    printf("Gia phong    : %.2f\n", rooms[idx].price);
    printf("Tong tien    : %.2f\n", bookings[bookingCount].totalCost);
    printf("----------------------------\n");

    bookingCount++;

    printf("Bam Enter de tro ve menu chinh...");
    fgets(buffer, sizeof(buffer), stdin);
}

int cmpBookingIndexByDate(const void *a, const void *b) {
    int ia = *(const int*)a;
    int ib = *(const int*)b;
    int ya, ma, da, yb, mb, db;
    parseDateDMY(bookings[ia].checkInDate, &ya, &ma, &da);
    parseDateDMY(bookings[ib].checkInDate, &yb, &mb, &db);
    if (ya != yb) return ya - yb;
    if (ma != mb) return ma - mb;
    if (da != db) return da - db;
    return ia - ib;
}

void viewRoomHistory() {
    char buffer[256];
    char roomId[6];

    while (1) {
        printf("Nhap ma phong can xem lich su: ");
        if (!fgets(buffer, sizeof(buffer), stdin)) { printf("Loi nhap. Thoat.\n"); exit(1); }
        trim(buffer);
        if (strlen(buffer) == 0) { printf("Vui long nhap ma phong (khong duoc de trong).\n"); continue; }
        if (!isValidRoomIdFormat(buffer)) { printf("Ma phong khong hop le (3-4 chu so). Nhap lai.\n"); continue; }
        strncpy(roomId, buffer, sizeof(roomId) - 1); roomId[sizeof(roomId) - 1] = '\0';
        break;
    }

    int ridx = findRoomIndexById(roomId);
    if (ridx == -1) {
        printf("Loi: Khong tim thay phong [%s]!\n", roomId);
        printf("Bam Enter de tro ve menu chinh...");
        fgets(buffer, sizeof(buffer), stdin);
        return;
    }

    int matchedIndices[MAX_ROOMS];
    int matchedCount = 0;
    for (int i = 0; i < bookingCount; ++i) {
        if (strcmp(bookings[i].roomId, roomId) == 0) {
            matchedIndices[matchedCount++] = i;
        }
    }

    if (matchedCount == 0) {
        printf("Phong [%s] chua tung co khach thue!\n", roomId);
        printf("Bam Enter de tro ve menu chinh...");
        fgets(buffer, sizeof(buffer), stdin);
        return;
    }

    for (int i = 0; i < matchedCount - 1; ++i) {
        int swapped = 0;
        for (int j = 0; j < matchedCount - 1 - i; ++j) {
            int ia = matchedIndices[j];
            int ib = matchedIndices[j+1];
            int ya, ma, da, yb, mb, db;
            parseDateDMY(bookings[ia].checkInDate, &ya, &ma, &da);
            parseDateDMY(bookings[ib].checkInDate, &yb, &mb, &db);
            if (ya > yb || (ya == yb && (ma > mb || (ma == mb && da > db)))) {
                int tmp = matchedIndices[j];
                matchedIndices[j] = matchedIndices[j+1];
                matchedIndices[j+1] = tmp;
                swapped = 1;
            }
        }
        if (!swapped) break;
    }

    printf("\n                               LICH SU THUE PHONG [%s]                     \n", roomId);
    for (int i = 0; i < 88; ++i) putchar('-');
    printf("\n| %-4s | %-6s | %-6s | %-20s | %-12s | %-8s | %-10s |\n",
           "STT", "Book", "Room", "Khach hang", "Ngay nhan", "So ngay", "Tong tien");
    for (int i = 0; i < 88; ++i) putchar('-');
    for (int k = 0; k < matchedCount; ++k) {
        int bi = matchedIndices[k];
        printf("\n| %-4d | %-6s | %-6s | %-20s | %-12s | %-8d | %-10.2f |\n",
               k + 1,
               bookings[bi].bookId,
               bookings[bi].roomId,
               bookings[bi].cusName,
               bookings[bi].checkInDate,
               bookings[bi].days,
               bookings[bi].totalCost);
        for (int i = 0; i < 88; ++i) putchar('-');
    }

    printf("\nBam Enter de tro ve menu chinh...");
    fgets(buffer, sizeof(buffer), stdin);
}

int main() {
    strcpy(rooms[0].roomId, "101"); rooms[0].type = 1; rooms[0].price = 100.0; rooms[0].status = 0;
    strcpy(rooms[1].roomId, "102"); rooms[1].type = 2; rooms[1].price = 150.0; rooms[1].status = 0;
    strcpy(rooms[2].roomId, "103"); rooms[2].type = 1; rooms[2].price = 110.0; rooms[2].status = 1;
    strcpy(rooms[3].roomId, "104"); rooms[3].type = 2; rooms[3].price = 160.0; rooms[3].status = 0;
    strcpy(rooms[4].roomId, "105"); rooms[4].type = 1; rooms[4].price = 120.0; rooms[4].status = 0;
    strcpy(rooms[5].roomId, "106"); rooms[5].type = 2; rooms[5].price = 170.0; rooms[5].status = 0;
    strcpy(rooms[6].roomId, "107"); rooms[6].type = 1; rooms[6].price = 130.0; rooms[6].status = 2;
    strcpy(rooms[7].roomId, "108"); rooms[7].type = 2; rooms[7].price = 180.0; rooms[7].status = 0;
    strcpy(rooms[8].roomId, "109"); rooms[8].type = 1; rooms[8].price = 140.0; rooms[8].status = 0;
    strcpy(rooms[9].roomId, "110"); rooms[9].type = 2; rooms[9].price = 190.0; rooms[9].status = 0;
    strcpy(rooms[10].roomId, "111"); rooms[10].type = 1; rooms[10].price = 200.0; rooms[10].status = 0;
    roomCount = 10;

    snprintf(bookings[0].bookId, sizeof(bookings[0].bookId), "B001");
    strcpy(bookings[0].roomId, "101");
    strcpy(bookings[0].cusName, "Nguyen Van A");
    bookings[0].days = 2;
    strcpy(bookings[0].checkInDate, "01/01/2024");
    bookings[0].totalCost = 2 * 100.0;
    bookingCount++;

    snprintf(bookings[1].bookId, sizeof(bookings[1].bookId), "B002");
    strcpy(bookings[1].roomId, "101");
    strcpy(bookings[1].cusName, "Le Thi B");
    bookings[1].days = 3;
    strcpy(bookings[1].checkInDate, "15/03/2024");
    bookings[1].totalCost = 3 * 100.0;
    bookingCount++;

    snprintf(bookings[2].bookId, sizeof(bookings[2].bookId), "B003");
    strcpy(bookings[2].roomId, "105");
    strcpy(bookings[2].cusName, "Tran C");
    bookings[2].days = 1;
    strcpy(bookings[2].checkInDate, "20/02/2024");
    bookings[2].totalCost = 1 * 120.0;
    bookingCount++;

    char choicebuf[16];
    while (1) {
        clearScreen();

        printf("\n----------------- QUAN LY KHACH SAN -----------------\n");
        printf("| 1. F01 - Them phong moi                            |\n");
        printf("| 2. F02 - Cap nhat phong                            |\n");
        printf("| 3. F03 - Bao tri phong (Khoa)                      |\n");
        printf("| 4. F04 - Hien thi danh sach                        |\n");
        printf("| 5. F05 - Tim kiem                                  |\n");
        printf("| 6. F06 - Sap xep danh sach phong (Theo gia phong)  |\n");
        printf("| 7. F07 - Check in (Giao dich)                      |\n");
        printf("| 8. F08 - Lich su thue                              |\n");
        printf("| 9. Thoat                                           |\n");
        printf("-----------------------------------------------------");
        printf("\nChon chuc nang: ");
        if (!fgets(choicebuf, sizeof(choicebuf), stdin)) { printf("Loi nhap. Thoat.\n"); exit(1); }
        trim(choicebuf);
        if (strlen(choicebuf) == 0) { printf("Vui long chon mot tuy chon (nhap 0..8).\n"); continue; }
        int choice = 0;
        {
            char *endptr;
            long val = strtol(choicebuf, &endptr, 10);
            if (endptr == choicebuf || *endptr != '\0') choice = -1; else choice = (int)val;
        }
        switch (choice) {
            case 1: addNewRoom(); break;
            case 2: updateRoom(); break;
            case 3: maintenanceRoom(); break;
            case 4: listRoomsPaginated(); break;
            case 5: searchRoomsByType(); break;
            case 6: sortRoomsByPrice(); break;
            case 7: checkInRoom(); break;
            case 8: viewRoomHistory(); break;
            case 9: printf("Thoat chuong trinh.\n"); exit(0); break;
            default: printf("Lua chon khong hop le. Vui long thu lai tu 1-9.\n"); break;
        }
    }
    return 0;
}
