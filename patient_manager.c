#include <stdio.h>
#include <stdlib.h>

typedef struct{
    char firstn[100], lastn[100], gender[50], diagnosis[100];
    int id, age;
}patient;

void readpatient(patient p){
        printf("\nenter the patient's id number: ");
        scanf("%d", &p.id);
        printf("\nenter the patient's last name: ");
        scanf("%s", p.lastn);
        printf("\nenter the patient's first name: ");
        scanf("%s", p.firstn);
        printf("\nenter the patient's age: ");
        scanf("%d", &p.age);
        printf("\nenter the patient's gender: ");
        scanf("%s", p.gender);
        printf("\nenter the patient's diagnosis: ");
        scanf("%s", p.diagnosis);
}

void createfile(FILE *f){
    int n;
    patient p;
    f = fopen("patients.bin", "wb");
    if(f == NULL){
        printf("\nfailed to open the file");
        exit(1);
    }
    do{
        printf("how many patients do you want to add: ");
        scanf("%d", &n);
    }while(n<0);
    for(int i=0; i<n; i++){
        readpatient(p);
        fwrite(&p, sizeof(p), 1, f);
    }
    fclose(f);
}

void addpatient(FILE *f){
    f = fopen("patients.bin", "wb");
    if(f == NULL){
        printf("\nfailed to open file");
        exit(2);
    }
    patient p;
    readpatient(p);
    fwrite(&p, sizeof(p), 1, f);

    fclose(f);
}

void deletepatient(FILE*f){
    patient p;
    int trgt;
    f = fopen("files.bin", "rb");
    if(f == NULL){
        printf("\nerror opening file");
        exit(3);
    }
    FILE *temp = fopen("tempfile.bin", "wb");
    if(temp == NULL){
        printf("\nerror opening file");
        exit(4);
    }
    while(fread(&p, sizeof(p), 1, f) == 6){
        if(p.id != trgt){
            fwrite(&p, sizeof(p), 1, temp);
        }
    }
    fclose(f); fclose(temp);
    remove("patients.bin");
    rename("tempfile.bin", "patients.bin");
}

void updatepatient(FILE* f){
    patient p, t;
    int n; int found = 0;
    f = fopen("patients.bin", "rb");
    if(f == NULL){
        printf("\nfailed to open the file");
        exit(4);
    }
    FILE* tf = fopen("tempfile.bin", "wb");
    if(tf == NULL){
        printf("\nfailed to open the file");
        exit(5);
    }

    printf("\nenter the id of the patient you want to update: ");
    scanf("%d", &n);

    while(fread(&p, sizeof(p), 1, f)==1){
        if(p.id == n){
            found = 1;
            readpatient(t);
            fwrite(&t, sizeof(t), 1, tf);
        }else{
            fwrite(&p, sizeof(p), 1, tf);
            printf("here");
        }
    }

    fclose(f); fclose(tf);
    remove("patients.bin");
    rename("tempfile.bin", "patients.bin");

    if(found == 0){
        printf("\nNo patient with a matching ID was found");
    }
}
 

int main(){
    int choice;
    FILE *f;
    printf("\n\\\\\\\\\\\\\\ MENU ///////////////");
    printf("\nchoose an operation: \n1 to create a file\n2 to add apatient\n3 to delete a patient\n4 to update a patient\n");
    scanf("%d", &choice);
    switch(choice){
        case 1:
            createfile(f);
            break;
        case 2:
            addpatient(f);
            break;
        case 3:
            deletepatient(f);
            break;
        case 4:
            updatepatient(f);
            break;
    }
    return 0;
}