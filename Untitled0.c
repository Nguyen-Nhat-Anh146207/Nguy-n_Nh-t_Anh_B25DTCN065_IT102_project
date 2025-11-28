#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_MATERIAL 100     
#define PAGE_SIZE 2
struct Material {
    char matId[10];
    char name[50];
    char unit[10];
    int qty;
    int status;
};

int isAlnumString(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (!((str[i] >= 'A' && str[i] <= 'Z') ||
              (str[i] >= 'a' && str[i] <= 'z') ||
              (str[i] >= '0' && str[i] <= '9'))) {
            return 0;
        }
    }
    return 1;
}

// Kiem tra chu cai
int isAlphaString(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (!((str[i] >= 'A' && str[i] <= 'Z') || (str[i] >= 'a' && str[i] <= 'z'))) {
            return 0;
        }
    }
    return 1;
}

// Kiem tra ma vat tu duy nhat
int isUniqueId(struct Material materials[], int matCount, char *id) {
    for (int i = 0; i < matCount; i++) {
        if (strcmp(materials[i].matId, id) == 0) {
            return 0;
        }
    }
    return 1;
}

void inputString(char *prompt, char *buffer, int size) {
    while (1) {
        printf("%s", prompt);
        if (fgets(buffer, size, stdin) == NULL) {
            printf("Loi nhap, vui long nhap lai.\n");
            continue;
        }
        buffer[strcspn(buffer, "\n")] = '\0';
        if (strlen(buffer) == 0) {
            printf("Khong duoc rong, vui long nhap lai.\n");
            continue;
        }
        break;
    }
}
// Loi nhac
int inputInt(char *prompt) {
    char buffer[50];
    int value;
    while (1) {
        printf("%s", prompt);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            printf("Loi nhap, vui long nhap lai.\n");
            continue;
        }
        if (sscanf(buffer, "%d", &value) != 1) {
            printf("Chi duoc nhap so, vui long nhap lai.\n");
            continue;
        }
        if (value < 0) {
            printf("Gia tri phai >= 0, vui long nhap lai.\n");
            continue;
        }
        return value;
    }
}

// F01 Them vat tu moi
void addMaterial(struct Material materials[], int *matCount) {
    if (*matCount >= MAX_MATERIAL) {
        printf("Danh sach da day, khong the them!\n");
        return;
    }

    struct Material m;

    // Nhap ma vat tu
    while (1) {
        inputString("Nhap ma vat tu: ", m.matId, sizeof(m.matId));
        if (!isAlnumString(m.matId)) {
            printf("Ma vat tu chi duoc chu cai va so, vui long nhap lai!\n");
            continue;
        }
        if (!isUniqueId(materials, *matCount, m.matId)) {
            printf("Ma vat tu da ton tai, vui long nhap lai!\n");
            continue;
        }
        break;
    }

    inputString("Nhap ten vat tu: ", m.name, sizeof(m.name));

    // Nhap don vi
    while (1) {
        inputString("Nhap don vi vat tu (Kg, Cai, Hop,...): ", m.unit, sizeof(m.unit));
        if (!isAlphaString(m.unit)) {
            printf("Don vi chi duoc chu cai, vui long nhap lai!\n");
            continue;
        }
        break;
    }
    // So luong
    m.qty = inputInt("Nhap so luong ton kho: ");
    m.status = 1;

    materials[*matCount] = m;
    (*matCount)++;

    printf("Them vat tu thanh cong!\n");
}

// F02 Cap nhat vat tu
void updateMaterial(struct Material materials[], int matCount) {
    char id[10];
    inputString("Nhap ma vat tu can cap nhat: ", id, sizeof(id));

    int found = -1;
    for (int i = 0; i < matCount; i++) {
        if (strcmp(materials[i].matId, id) == 0) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("Khong tim thay vat tu voi ma %s!\n", id);
        return;
    }

    inputString("Nhap ten moi: ", materials[found].name, sizeof(materials[found].name));

    while (1) {
        inputString("Nhap don vi moi: ", materials[found].unit, sizeof(materials[found].unit));
        if (!isAlphaString(materials[found].unit)) {
            printf("Don vi chi duoc chu cai, vui long nhap lai!\n");
            continue;
        }
        break;
    }

    materials[found].qty = inputInt("Nhap so luong moi: ");
    materials[found].status = (materials[found].qty > 0) ? 1 : 0;

    printf("Cap nhat thanh cong!\n");
}
// F05 HiEn thI danh sách
void listMaterials(struct Material materials[], int matCount) {
    if (matCount == 0) {
        printf("Danh sach rong!\n");
        return;
    }
    int totalPages = (matCount + PAGE_SIZE - 1) / PAGE_SIZE;
    int currentPage = 0;
    char choice;
    while (1) {
        system("cls"); 
        printf("===== DANH SACH VAT TU (Trang %d/%d) =====\n", currentPage + 1, totalPages);
        printf("%-10s| %-20s| %-10s| %-10s| %-15s|\n",
            "Ma", "Ten vat tu", "Don vi", "So luong", "Trang thai");
        printf("--------------------------------------------------------------\n");
        int start = currentPage * PAGE_SIZE;
        int end = start + PAGE_SIZE;
        if (end > matCount) end = matCount;
        for (int i = start; i < end; i++) {
            printf("%-10s| %-20s| %-10s| %-10d| %-15s|\n",
                materials[i].matId,materials[i].name,
                materials[i].unit, materials[i].qty,
                materials[i].status == 1 ? "Con su dung" : "Het han");
        }
        // MENU ÐI?U KHI?N
        printf("\n-----DIEU KIEN-----\n");
        printf("[N] Trang sau   |   [P] Trang truoc   |   [E] Thoat\n");
        printf("Chon chuc nang: ");
        scanf(" %c", &choice);
        if (choice >= 'a' && choice <= 'z') choice -= 32;
        if (choice == 'N') {
            if (currentPage < totalPages - 1) currentPage++;
        }
        else if (choice == 'P') {
            if (currentPage > 0) currentPage--;
        }
        else if (choice == 'E') {
            break;
        }
    }
}
// F03: Quan ly trang thai
void manageStatus(struct Material materials[], int *matCount) {
    char id[10];
    inputString("Nhap ma vat tu: ", id, sizeof(id));

    int found = -1;
    for (int i = 0; i < *matCount; i++) {
        if (strcmp(materials[i].matId, id) == 0) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("Khong tim thay vat tu!\n");
        return;
    }

   while (1) {
    int choice = inputInt("1. Khoa vat tu\n2. Xoa vat tu\nChon: ");

    if (choice == 1) {
        if (materials[found].status == 0) {
            printf("Vat tu da bi khoa truoc do, vui long chon lai!\n");
        } else {
            materials[found].status = 0;
            printf("Vat tu da bi khoa!\n");
            break; 
        }
    } else if (choice == 2) {
        for (int i = found; i < *matCount - 1; i++) {
            materials[i] = materials[i + 1];
        }
        (*matCount)--;
        printf("Vat tu da bi xoa!\n");
        break; 
    } else {
        printf("Lua chon khong hop le, vui long nhap lai!\n");
    }
}

}
// Dieu kien de nhap chu hoa hay thuong
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}
// Tra cuu F04
// F04.1: Tra cuu theo ma
void searchById(struct Material materials[], int matCount) {
    char id[10];
    inputString("Nhap ma vat tu: ", id, sizeof(id));

    int found = 0;
    for (int i = 0; i < matCount; i++) {
        if (strcmp(materials[i].matId, id) == 0) {
            printf("|%s   |%s   |%s   |%d   |%s   |\n",
                   materials[i].matId, materials[i].name, materials[i].unit,
                   materials[i].qty, (materials[i].status==1)?"Con su dung":"Da het han");
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Khong tim thay vat tu voi ma %s!\n", id);
    }
}

// F04.2: tra cuu theo ten
void searchByName(struct Material materials[], int matCount) {
    char keyword[50];
    inputString("Nhap ten vat tu: ", keyword, sizeof(keyword));

    char keywordLower[50];
    strcpy(keywordLower, keyword);
    toLowerCase(keywordLower);

    int found = 0;
    for (int i = 0; i < matCount; i++) {
        char nameLower[50];
        strcpy(nameLower, materials[i].name);
        toLowerCase(nameLower);

        if (strstr(nameLower, keywordLower)) {
            printf("|%s   |%s   |%s   |%d   |%s   |\n",
                   materials[i].matId, materials[i].name, materials[i].unit,
                   materials[i].qty, (materials[i].status==1)?"Con su dung":"Da het han");
            found = 1;
        }
    }
    if (!found) {
        printf("Khong tim thay vat tu co ten %s!\n", keyword);
    }
}


// Sap xep theo so luong
void sortByQuantity(struct Material materials[], int matCount) {
    struct Material temp;
    for (int i = 0; i < matCount - 1; i++) {
        for (int j = i + 1; j < matCount; j++) {
            if (materials[i].qty > materials[j].qty) {
                temp = materials[i];
                materials[i] = materials[j];
                materials[j] = temp;
            }
        }
    }
    printf("Da sap xep so luong  (Tang dan)\n");
}

// F06 Thuat toan tang dan
void sortMaterials(struct Material materials[], int matCount) {
    if (matCount == 0) {
        printf("Danh sach rong!\n");
        return;
    }

    int choice;
    while (1) {
        choice = inputInt("Chon kieu sap xep:\n1. Theo so luong (tang dan)\n2. Theo ten (A-Z)\nNhap lua chon: ");
        
        if (choice == 1) {
            // so luong
            for (int i = 0; i < matCount - 1; i++) {
                for (int j = 0; j < matCount - i - 1; j++) {
                    if (materials[j].qty > materials[j + 1].qty) {
                        struct Material temp = materials[j];
                        materials[j] = materials[j + 1];
                        materials[j + 1] = temp;
                    }
                }
            }
            printf("Da sap xep theo so luong tang dan!\n");
            break;
        } else if (choice == 2) {
            // ten
            for (int i = 0; i < matCount - 1; i++) {
                for (int j = 0; j < matCount - i - 1; j++) {
                    if (strcmp(materials[j].name, materials[j + 1].name) > 0) {
                        struct Material temp = materials[j];
                        materials[j] = materials[j + 1];
                        materials[j + 1] = temp;
                    }
                }
            }
            printf("Da sap xep theo ten (A-Z)!\n");
            break;
        } else {
            printf("Lua chon khong hop le, vui long nhap lai!\n");
        }
    }

    // In danh sach
    printf("\n|%-10s|%-20s|%-10s|%-10s|%-15s|\n",
           "Ma VT", "Ten", "Don Vi", "So Luong", "Trang Thai");
    printf("-----------------------------------------------------------------\n");
    for (int i = 0; i < matCount; i++) {
        printf("|%-10s|%-20s|%-10s|%-10d|%-15s|\n",
               materials[i].matId,materials[i].name,
               materials[i].unit,materials[i].qty,
               (materials[i].status == 1) ? "Con su dung" : "Het han");
    }
}

void showMenu() {
    printf("\n|----------- MENU --------------------|\n");
    printf("|1. Them vat tu moi                   |\n");
    printf("|2. Cap nhat vat tu                   |\n");
    printf("|3. Quan ly trang thai (Khoa/Xoa)     |\n");
    printf("|4. Tra cuu vat tu                    |\n");
    printf("|5. Danh sach vat tu                  |\n");
    printf("|6. Sap xep danh sach                 |\n");
    printf("|7. Giao dich (Nhap/Xuat)             |\n");
    printf("|8. Lich su giao dich                 |\n");
    printf("|9. THOAT                             |\n");
    printf("|-------------------------------------|\n");
}

int main() {
    struct Material materials[MAX_MATERIAL];
    int matCount = 0;
    int choice;
    while (1) {
        showMenu();
        choice = inputInt("Chon chuc nang: ");
        switch(choice) {
            case 1: addMaterial(materials, &matCount);
			break;
            case 2: updateMaterial(materials, matCount); 
			break;
			case 3:
				manageStatus(materials, &matCount); 
				break;
			case 4: {
            int subChoice = inputInt("Chon kieu tra cuu:\n1. Theo ID\n2. Theo Ten\nNhap lua chon: ");
            if (subChoice == 1) {
                searchById(materials, matCount);
            } else if (subChoice == 2) {
                searchByName(materials, matCount);
            } else {
            printf("Lua chon khong hop le!\n");
            }
             break;
            }
            case 5: 
			listMaterials(materials, matCount); 
			break;
			case 6:
            sortMaterials(materials, matCount);
            break;
            case 9: 
                printf("Thoat chuong trinh\n");
                return 0;
            default:
                printf("Lua chon khong hop le!\n");
        }
        
    }
    return 0;
    
}
