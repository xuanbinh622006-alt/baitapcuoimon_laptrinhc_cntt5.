#include <stdio.h>
#include <string.h>
#include <ctype.h>

struct Material {
    char matId[10];
    char name[50];
    char unit[10];
    int qty;
    int status;
};

struct Transaction {
    char matId[10];
    char type[10]; 
    int amount;
};

struct Transaction history[1000]; 
int histCount = 0;


int main() {
    struct Material list[100];
    int n = 0;
    int choice;

    do {
     
        printf("--------------------------------MENU-------------------------------\n");
        printf("| 1. THEM MA HANG MOI                                             |\n");
        printf("| 2. CAP NHAT THONG TIN                                           |\n");
        printf("| 3. QUAN LI TRANG THAI                                           |\n");
        printf("| 4. TRA CUU                                                      |\n");
        printf("| 5. DANH SACH                                                    |\n");
        printf("| 6. SAP XEP DANH SACH                                            |\n");
        printf("| 7. GIAO DICH XUAT/NHAP VAT TU                                   |\n");
        printf("| 8. LICH SU GIAO DICH                                            |\n");
        printf("| 9. THOAT                                                        |\n");
        printf("-------------------------------------------------------------------\n");

        printf("Vui long chon menu: ");
        if(scanf("%d", &choice) != 1) {
            printf("Lua chon khong hop le! Moi nhap lai.\n");
            while(getchar() != '\n'); 
            continue;
        }
        while(getchar() != '\n'); 

        if(choice < 1 || choice > 9) {
            printf("Lua chon khong hop le! Moi nhap lai.\n");
            continue;
        }

switch(choice) {

            
case 1: {
    if(n >= 100) {
        printf("Danh sach da day, khong the them!\n");
        break;
    }

   
    while(1) {
        printf("Nhap ID vat tu: ");
        fgets(list[n].matId, sizeof(list[n].matId), stdin);
        list[n].matId[strcspn(list[n].matId, "\n")] = '\0';

      
        int j = 0;
        for(int i = 0; list[n].matId[i] != '\0'; i++) {
            if(!isspace((unsigned char)list[n].matId[i])) {
                list[n].matId[j++] = list[n].matId[i];
            }
        }
        list[n].matId[j] = '\0';

        if(strlen(list[n].matId) == 0) {
            printf("Ma vat tu khong duoc de trong !\n");
            continue;
        }

       
        int existed = 0;
        for(int i = 0; i < n; i++) {
            if(strcmp(list[i].matId, list[n].matId) == 0) {
                existed = 1;
                break;
            }
        }
        if(existed) {
            printf("ID da ton tai!\n");
            continue;
        }

        break; 
    }

   
    while(1) {
        printf("Nhap ten vat tu: ");
        fgets(list[n].name, sizeof(list[n].name), stdin);
        list[n].name[strcspn(list[n].name, "\n")] = '\0';

       
        int start = 0, end = strlen(list[n].name)-1;
        while(start <= end && isspace((unsigned char)list[n].name[start])) start++;
        while(end >= start && isspace((unsigned char)list[n].name[end])) end--;
        int j=0;
        for(int i=start; i<=end; i++) list[n].name[j++]=list[n].name[i];
        list[n].name[j]='\0';

        if(strlen(list[n].name) == 0) {
            printf("Ten vat tu khong duoc de trong!\n");
            continue;
        }
        break;
    }

    
    while(1) {
        printf("Nhap don vi vat tu: ");
        fgets(list[n].unit, sizeof(list[n].unit), stdin);
        list[n].unit[strcspn(list[n].unit, "\n")] = '\0';

        int valid = 1;
        for(int i=0; list[n].unit[i]!='\0'; i++) {
            if(!isalpha((unsigned char)list[n].unit[i])) {
                valid = 0;
                break;
            }
        }

        if(strlen(list[n].unit) == 0) {
            printf("Don vi vat tu khong duoc de trong!\n");
            continue;
        } else if(!valid) {
            printf("Don vi vat tu chi duoc chua chu cai!\n");
            continue;
        }
        break;
    }

 
    while(1) {
        printf("Nhap so luong ton kho: ");
        if(scanf("%d", &list[n].qty) != 1 || list[n].qty <= 0) {
            printf("So luong khong hop le!\n");
            while(getchar() != '\n');
            continue;
        }
        while(getchar() != '\n');
        break;
    }

    list[n].status = 1;
    n++;
    printf("Them vat tu thanh cong!\n");
    break;
}



case 2: {
    if(n == 0) {
        printf("Danh sach trong, khong co vat tu de cap nhat.\n");
        break;
    }

    char updateId[50];
    int found = 0;

    do {
        printf("Nhap ID vat tu muon cap nhat: ");
        fgets(updateId, sizeof(updateId), stdin);
        updateId[strcspn(updateId, "\n")] = '\0';

        int j = 0;
        for(int i=0; updateId[i]!='\0'; i++) {
            if(!isspace((unsigned char)updateId[i])) updateId[j++]=updateId[i];
        }
        updateId[j]='\0';

        found = 0;
        for(int i=0; i<n; i++) {
            if(strcmp(list[i].matId, updateId) == 0) {
                found = 1;

                
                while(1) {
                    printf("Nhap ten vat tu moi: ");
                    fgets(list[i].name, sizeof(list[i].name), stdin);
                    list[i].name[strcspn(list[i].name, "\n")] = '\0';
                    if(strlen(list[i].name) == 0) {
                        printf("Ten vat tu khong duoc de trong!\n");
                        continue;
                    }
                    break;
                }

             
                while(1) {
                    printf("Nhap don vi vat tu moi: ");
                    fgets(list[i].unit, sizeof(list[i].unit), stdin);
                    list[i].unit[strcspn(list[i].unit, "\n")] = '\0';
                    int valid = 1;
                    for(int k=0; list[i].unit[k]!='\0'; k++) {
                        if(!isalpha((unsigned char)list[i].unit[k])) {
                            valid = 0; break;
                        }
                    }
                    if(strlen(list[i].unit)==0) {printf("Don vi khong duoc de trong!\n"); continue;}
                    if(!valid) {printf("Don vi chi chua chu cai!\n"); continue;}
                    break;
                }

                
                while(1) {
                    printf("Nhap so luong ton kho moi: ");
                    if(scanf("%d", &list[i].qty)!=1 || list[i].qty<=0) {
                        printf("So luong khong hop le!\n");
                        while(getchar()!='\n'); continue;
                    }
                    while(getchar()!='\n'); break;
                }

                printf("Cap nhat vat tu %s thanh cong!\n", list[i].matId);
                break;
            }
        }

        if(!found) printf("Vat tu %s khong ton tai!\n", updateId);

    } while(!found);

    break;
}



case 3: {
    if(n == 0) {
        printf("Danh sach trong, khong co vat tu de quan ly.\n");
        break;
    }

    char line[10]; 
    do {
        printf("\n----- CHON HANG DOI XU LY -----\n");
        printf("1. Khoa vat tu\n");
        printf("2. Xoa vat tu\n");
        printf("3. Thoat\n");
        printf("Nhap lua chon: ");

        if(fgets(line, sizeof(line), stdin) == NULL) {
            printf("Lua chon khong hop le! Moi nhap lai.\n");
            continue;
        }
        line[strcspn(line, "\n")] = '\0'; 

      
        int onlySpace = 1;
        for(int i = 0; i < strlen(line); i++) {
            if(line[i] != ' ' && line[i] != '\t') {
                onlySpace = 0;
                break;
            }
        }
        if(strlen(line) == 0 || onlySpace) {
            printf("Lua chon khong duoc de trong!\n");
            continue;
        }

        char choice = line[0];
        if(choice == '1') { 
            char matId[20];
            int found = 0;
            do {
                printf("Nhap ID vat tu muon khoa: ");
                fgets(matId, sizeof(matId), stdin);
                matId[strcspn(matId, "\n")] = '\0';

                int onlySpaceId = 1;
                for(int i = 0; i < strlen(matId); i++) {
                    if(matId[i] != ' ' && matId[i] != '\t') onlySpaceId = 0;
                }
                if(strlen(matId) == 0 || onlySpaceId) {
                    printf("Khong duoc de trong hoac chi nhap khoang trang!\n");
                    continue;
                }

                for(int i = 0; i < n; i++) {
                    if(strcmp(list[i].matId, matId) == 0) {
                        list[i].status = 0;
                        printf("Vat tu %s da bi khoa.\n", list[i].matId);
                        found = 1;
                        break;
                    }
                }
                if(!found) {
                    printf("Vat tu %s khong ton tai!\n", matId);
                }
            } while(!found);
        }
        else if(choice == '2') { 
            char matId[20];
            int found = 0;
            do {
                printf("Nhap ID vat tu muon xoa: ");
                fgets(matId, sizeof(matId), stdin);
                matId[strcspn(matId, "\n")] = '\0';

                int onlySpaceId = 1;
                for(int i = 0; i < strlen(matId); i++) {
                    if(matId[i] != ' ' && matId[i] != '\t') onlySpaceId = 0;
                }
                if(strlen(matId) == 0 || onlySpaceId) {
                    printf("Khong duoc de trong hoac chi nhap khoang trang!\n");
                    continue;
                }

                for(int i = 0; i < n; i++) {
                    if(strcmp(list[i].matId, matId) == 0) {
                        for(int j = i; j < n - 1; j++) list[j] = list[j + 1];
                        n--;
                        printf("Vat tu %s da duoc xoa!\n", matId);
                        found = 1;
                        break;
                    }
                }
                if(!found) {
                    printf("Vat tu %s khong ton tai!\n", matId);
                }
            } while(!found);
        }
        else if(choice == '3') {
            break; 
        }
        else {
            printf("Lua chon khong hop le! Moi nhap lai.\n");
        }

    } while(1);

    break;
}

		
case 4: {
    if(n == 0) {
        printf("Danh sach trong, khong co vat tu de tim kiem.\n");
        break;
    }

    char line[10];
    int mode;

  
    do {
        printf("\n----- CHON CHE DO TIM KIEM -----\n");
        printf("1. Tim theo ID\n");
        printf("2. Tim theo ten vat tu\n");
        printf("Nhap lua chon: ");

        if(fgets(line, sizeof(line), stdin) == NULL) {
            printf("Lua chon khong hop le! Moi nhap lai.\n");
            continue;
        }
        line[strcspn(line, "\n")] = '\0';

       
        int onlySpace = 1;
        for(int i = 0; i < strlen(line); i++) {
            if(line[i] != ' ' && line[i] != '\t') {
                onlySpace = 0;
                break;
            }
        }
        if(strlen(line) == 0 || onlySpace) {
            printf("Lua chon khong duoc de trong!\n");
            continue;
        }

        mode = line[0];
        if(mode != '1' && mode != '2') {
            printf("Lua chon khong hop le! Moi nhap lai.\n");
            continue;
        }
        break;
    } while(1);

    if(mode == '1') { 
        char keyword[20]; 
        int found;
        do {
            found = 0;
            printf("Nhap ky tu hoac chuoi trong ID can tim: ");
            fgets(keyword, sizeof(keyword), stdin);
            keyword[strcspn(keyword, "\n")] = '\0';

         
            int onlySpace = 1;
            for(int i = 0; i < strlen(keyword); i++) {
                if(keyword[i] != ' ' && keyword[i] != '\t') {
                    onlySpace = 0;
                    break;
                }
            }
            if(strlen(keyword) == 0 || onlySpace) {
                printf("Khong duoc de trong hoac chi nhap khoang trang!\n");
                continue;
            }

            char tempKey[20];
            strcpy(tempKey, keyword);
            for(int j = 0; j < strlen(tempKey); j++)
                tempKey[j] = tolower(tempKey[j]);

            printf("\n----- KET QUA TIM KIEM THEO ID -----\n");

            for(int i = 0; i < n; i++) {
                char tempId[20];
                strcpy(tempId, list[i].matId);
                for(int j = 0; j < strlen(tempId); j++)
                    tempId[j] = tolower(tempId[j]);

                if(strstr(tempId, tempKey) != NULL) {
                    found++;
                    printf("\n--Vat tu %d--\n", found);
                    printf("ID       : %s\n", list[i].matId);
                    printf("Ten      : %s\n", list[i].name);
                    printf("Don vi   : %s\n", list[i].unit);
                    printf("So luong : %d\n", list[i].qty);
                    printf("Trang thai: %s\n", list[i].status ? "Hoat dong" : "Khoa");
                }
            }

            if(found == 0)
                printf("Khong tim thay vat tu nao chua '%s'. Moi nhap lai.\n", keyword);

        } while(found == 0);

        printf("\nTong so ket qua tim thay: %d\n", found);
    }

    if(mode == '2') { 
        char keyword[50];
        int found;
        do {
            found = 0;
            printf("Nhap ten vat tu can tim: ");
            fgets(keyword, sizeof(keyword), stdin);
            keyword[strcspn(keyword, "\n")] = '\0';

            int onlySpace = 1;
            for(int i = 0; i < strlen(keyword); i++) {
                if(keyword[i] != ' ' && keyword[i] != '\t') {
                    onlySpace = 0;
                    break;
                }
            }
            if(strlen(keyword) == 0 || onlySpace) {
                printf("Khong duoc de trong hoac chi nhap khoang trang!\n");
                continue;
            }

            char tempKey[50];
            strcpy(tempKey, keyword);
            for(int j = 0; j < strlen(tempKey); j++)
                tempKey[j] = tolower(tempKey[j]);

            printf("\n----- KET QUA TIM KIEM THEO TEN -----\n");

            for(int i = 0; i < n; i++) {
                char tempName[50];
                strcpy(tempName, list[i].name);
                for(int j = 0; j < strlen(tempName); j++)
                    tempName[j] = tolower(tempName[j]);

                if(strstr(tempName, tempKey) != NULL) {
                    found++;
                    printf("\n--Vat tu %d--\n", found);
                    printf("ID       : %s\n", list[i].matId);
                    printf("Ten      : %s\n", list[i].name);
                    printf("Don vi   : %s\n", list[i].unit);
                    printf("So luong : %d\n", list[i].qty);
                    printf("Trang thai: %s\n", list[i].status ? "Hoat dong" : "Khoa");
                }
            }

            if(found == 0)
                printf("Khong tim thay vat tu nao theo ten '%s'. Moi nhap lai.\n", keyword);

        } while(found == 0);

        printf("\nTong so ket qua tim thay: %d\n", found);
    }

    break;
}


case 5: {
    if(n == 0) {
        printf("Danh sach trong!\n");
        break;
    }

    int page = 0;
    int perPage = 2;
    int totalPage = (n + perPage - 1) / perPage; 
    char line[10];

    do {
        printf("\n=========== TRANG %d / %d ===========\n", page + 1, totalPage);
        printf("%-10s | %-20s | %-10s | %-10s | %-10s\n", "ID", "Ten", "Don vi", "So luong", "Trang thai");
        printf("---------------------------------------------------------------\n");

        int start = page * perPage;
        int end = start + perPage;
        if(end > n) end = n;

        for(int i = start; i < end; i++) {
            printf("%-10s | %-20s | %-10s | %-10d | %-10s\n",
                   list[i].matId,
                   list[i].name,
                   list[i].unit,
                   list[i].qty,
                   list[i].status ? "Hoat dong" : "Khoa");
        }

        if(totalPage <= 1) break;

        printf("(1) Trang tiep, (2) Trang truoc, (3) Thoat: ");
        if(fgets(line, sizeof(line), stdin) == NULL) {
            printf("Lua chon khong hop le!\n");
            continue;
        }
        line[strcspn(line, "\n")] = '\0';

        
        int onlySpace = 1;
        for(int i = 0; i < strlen(line); i++) {
            if(line[i] != ' ' && line[i] != '\t') {
                onlySpace = 0;
                break;
            }
        }
        if(strlen(line) == 0 || onlySpace) {
            printf("Lua chon khong duoc de trong!\n");
            continue;
        }

        char next = line[0];

        if(next == '1') {
            if(page < totalPage - 1) page++;
            else printf("Day la trang cuoi!\n");
        }
        else if(next == '2') {
            if(page > 0) page--;
            else printf("Day la trang dau!\n");
        }
        else if(next == '3') {
            break;
        }
        else {
            printf("Lua chon khong hop le!\n");
        }

    } while(1);
    break;
}

case 6: {
    if(n == 0) {
        printf("Danh sach trong, khong co gi de sap xep!\n");
        break;
    }

    char line[10];
    char mode;

    do {
        printf("\n===== CHON CHE DO SAP XEP =====\n");
        printf("1- Sap xep theo TEN vat tu\n");
        printf("2- Sap xep theo SO LUONG\n");
        printf("Nhap lua chon: ");

        if(fgets(line, sizeof(line), stdin) == NULL) {
            printf("Lua chon khong hop le! Moi nhap lai.\n");
            continue;
        }
        line[strcspn(line, "\n")] = '\0';

        int onlySpace = 1;
        for(int i = 0; i < strlen(line); i++) {
            if(line[i] != ' ' && line[i] != '\t') {
                onlySpace = 0;
                break;
            }
        }
        if(strlen(line) == 0 || onlySpace) {
            printf("Lua chon khong duoc de trong!\n");
            continue;
        }

        mode = line[0];
        if(mode != '1' && mode != '2') {
            printf("Lua chon khong hop le! Moi nhap lai.\n");
            continue;
        }
        break;
    } while(1);

 
    for(int i = 0; i < n - 1; i++) {
        for(int j = i + 1; j < n; j++) {
            if((mode == '1') && strcmp(list[i].name, list[j].name) > 0) {
                struct Material temp = list[i];
                list[i] = list[j];
                list[j] = temp;
            }
            if((mode == '2') && list[i].qty > list[j].qty) {
                struct Material temp = list[i];
                list[i] = list[j];
                list[j] = temp;
            }
        }
    }

    printf("\n>>> Da sap xep danh sach thanh cong! <<<\n");
    printf("\n%-10s | %-20s | %-10s | %-10s | %-10s\n", "ID", "Ten", "Don vi", "So luong", "Trang thai");
    printf("---------------------------------------------------------------\n");
    for(int i = 0; i < n; i++) {
        printf("%-10s | %-20s | %-10s | %-10d | %-10s\n",
               list[i].matId,
               list[i].name,
               list[i].unit,
               list[i].qty,
               list[i].status ? "Hoat dong" : "Khoa");
    }
    break;
}



case 7: {
    if (n == 0) {
        printf("Danh sach trong, khong co vat tu de giao dich.\n");
        break;
    }

    char line[50], matId[10];
    char transType;
    int amount;

    // Chon loai giao dich
    do {
        printf("\n----- CHON LOAI GIAO DICH -----\n");
        printf("1. Nhap vat tu\n");
        printf("2. Xuat vat tu\n");
        printf("3. Thoat\n");
        printf("Nhap lua chon: ");

        if (fgets(line, sizeof(line), stdin) == NULL) continue;
        line[strcspn(line, "\n")] = '\0';

        if (strlen(line) == 0 || line[0]==' ') {
            printf("Lua chon khong hop le!\n");
            continue;
        }

        transType = line[0];
        if (transType != '1' && transType != '2' && transType != '3') {
            printf("Lua chon khong hop le! Moi nhap lai.\n");
            continue;
        }
        break;
    } while(1);

    if (transType == '3') break;

  
    int found = 0;
    do {
        printf("Nhap ID vat tu: ");
        if(fgets(matId, sizeof(matId), stdin) == NULL) continue;
        matId[strcspn(matId, "\n")] = '\0';

      
        int start=0, end=strlen(matId)-1;
        while(start<=end && isspace((unsigned char)matId[start])) start++;
        while(end>=start && isspace((unsigned char)matId[end])) end--;
        int j=0;
        for(int i=start;i<=end;i++) matId[j++]=matId[i];
        matId[j]='\0';

        if(strlen(matId)==0) {
            printf("ID khong duoc de trong!\n");
            continue;
        }

        found = 0;
        for(int i=0;i<n;i++) {
            if(strcmp(list[i].matId, matId)==0) {
                found = 1;

                if(list[i].status==0) {
                    printf("Vat tu dang bi khoa, khong the giao dich!\n");
                    found = 0;
                    break;
                }

               
                do {
                    printf("Nhap so luong giao dich: ");
                    if(fgets(line,sizeof(line),stdin)==NULL) continue;
                    line[strcspn(line,"\n")]='\0';

                    if(strlen(line)==0 || line[0]==' ') {
                        printf("So luong khong duoc de trong!\n");
                        continue;
                    }

                    if(sscanf(line,"%d",&amount)!=1 || amount<=0) {
                        printf("So luong khong hop le! Moi nhap lai!\n");
                        continue;
                    }

                    if(transType=='2' && amount>list[i].qty) {
                        printf("Khong du so luong trong kho! Hien con: %d\n", list[i].qty);
                        continue;
                    }

                    break;
                } while(1);

            
                if(transType=='1') {
                    list[i].qty += amount;
                    printf("Nhap thanh cong! So luong moi: %d\n", list[i].qty);
                } else {
                    list[i].qty -= amount;
                    printf("Xuat thanh cong! So luong moi: %d\n", list[i].qty);
                }

               
                strcpy(history[histCount].matId, list[i].matId);
                strcpy(history[histCount].type, transType=='1'?"Nhap":"Xuat");
                history[histCount].amount = amount;
                histCount++;

                break;
            }
        }

        if(!found) {
            printf("Vat tu '%s' khong ton tai hoac khong giao dich duoc!\n", matId);
        }

    } while(!found);

    break;
}


case 8: {
    if(histCount==0) {
        printf("Chua co giao dich nao.\n");
        break;
    }

    char matId[10];
    printf("Nhap ma vat tu can xem lich su: ");
    if(fgets(matId,sizeof(matId),stdin)==NULL) break;
    matId[strcspn(matId,"\n")] = '\0';

    
    int start=0,end=strlen(matId)-1;
    while(start<=end && isspace((unsigned char)matId[start])) start++;
    while(end>=start && isspace((unsigned char)matId[end])) end--;
    int j=0;
    for(int i=start;i<=end;i++) matId[j++]=matId[i];
    matId[j]='\0';

    if(strlen(matId)==0) {
        printf("ID khong duoc de trong!\n");
        break;
    }

    int found = 0;
    printf("\n----- LICH SU GIAO DICH VAT TU %s -----\n", matId);
    printf("%-10s | %-10s | %s\n", "MaVT", "Loai", "SoLuong");
    printf("-------------------------------------\n");

    for(int i=0;i<histCount;i++) {
        if(strcmp(history[i].matId, matId)==0) {
            found=1;
            printf("%-10s | %-10s | %d\n", history[i].matId, history[i].type, history[i].amount);
        }
    }

    if(!found) {
        printf("Vat tu %s chua co giao dich nhap/xuat.\n", matId);
    }

    break;
}

case 9:{
                printf("Thoat chuong trinh !!!.\n");
                break;  
        }
    }

    } while(choice != 9);


    return 0;
}

