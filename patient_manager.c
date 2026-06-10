#include <stdio.h>
#include <stdlib.h>

typedef struct{
    char firstn[100], lastn[100], gender[50], diagnosis[100];
    int id, age;
}patient;


void readpatient(patient *p){
        printf("\nenter the patient's id number: ");
        scanf("%d", &p->id);
        printf("\nenter the patient's last name: ");
        scanf("%99s", p->lastn);
        printf("\nenter the patient's first name: ");
        scanf("%99s", p->firstn);
        printf("\nenter the patient's age: ");
        scanf("%d", &p->age);
        printf("\nenter the patient's gender: ");
        scanf("%49s", p->gender);
        printf("\nenter the patient's diagnosis: ");
        scanf("%99s", p->diagnosis);
}


void writepatients(patient arr[], int capacity){
    FILE *f = fopen("patients.bin", "wb");
    if(f == NULL){
        printf("\nfailed to open file");
        exit(1);
    }
    fwrite(arr, sizeof(patient), capacity, f);
    fclose(f);
}


patient* createfile(int *capacity){
    int n;
    patient p;
    do{
        printf("how many patients do you want to add: ");
        scanf("%d", &n);
    }while(n<0);
    patient *arr = malloc(n * sizeof(patient));
    if(!arr){
        printf("\nerror!");
        exit(6);
    }
    *capacity = n;
    for(int i=0; i<n; i++){
        readpatient(&p);
        arr[i] = p;
    }
    writepatients(arr, *capacity);
    return arr;
}


patient* addpatient(patient arr[], int*capacity){
    patient p;
    readpatient(&p);
    arr = realloc(arr, (*capacity + 1) * sizeof(patient));
    if(!arr){exit(1);}
    (*capacity)++;
    arr[*capacity - 1] = p;
    writepatients(arr, *capacity);
    return arr;
}


patient* deletepatient(patient arr[], int*capacity){
    if(arr == NULL){
        printf("\nerror");
        exit(1);
    }
    patient p;
    int trgt;
    int found = 0;
    printf("\nenter the id of the patient you want to delete: ");
    scanf("%d", &trgt);

    for(int i=0;i<(*capacity);i++){
        if((arr[i].id == trgt) && (found==0)){
            found = 1;
            for(int j=i;j<((*capacity)-1);j++){
                arr[j] = arr[j+1];
            }
            (*capacity)--;
            if(*capacity == 0){
                free(arr);
                arr = NULL;
            }
            else{
                patient *temp = realloc(arr, (*capacity) * sizeof(patient));
                if(!temp){exit(1);}
                arr = temp;
            }
            break;
        }
    }

    if(found==0){
        printf("\nno patient with a matching id was found");
    }
    else{
        writepatients(arr, *capacity);
    }
    return arr;
}


patient* updatepatient(patient arr[], int capacity){
    if(arr == NULL){
        printf("\nerror");
        exit(1);
    }
    patient p, t;
    int trgt; int found = 0; int i =0;
    printf("\nenter the id of the patient you want to delete: ");
    scanf("%d", &trgt);
    while(i<capacity && found==0){
        if(arr[i].id == trgt){
            readpatient(&p);
            arr[i] = p;
            found = 1;
        }
        i++;
    }
    if(found == 0){
        printf("\nNo patient with a matching ID was found");
    }
    else{
        writepatients(arr, capacity);
    }
    return arr;
}
 

int main(){
    int choice, cfrm;
    patient *arr = NULL;
    int capacity = 0;
    printf("\n\\\\\\\\\\\\\\ MENU ///////////////");
    do{
        printf("\nchoose an operation: \n1 to create a new file\n2 to add apatient\n3 to delete a patient\n4 to update a patient\n5 to exit\n");
        scanf("%d", &choice);
        switch(choice){
            case 1:
                printf("\nprevious data will be lost, press 1 to proceed: ");
                scanf("%d", &cfrm);
                if(cfrm == 1){
                    if(arr!=NULL){free(arr);arr=NULL;}
                    arr = createfile(&capacity);
                }
                break;
            case 2:
                arr = addpatient(arr, &capacity);
                break;
            case 3:
                arr = deletepatient(arr, &capacity);
                break;
            case 4:
                arr = updatepatient(arr, capacity);
                break;
            default:
                printf("Invalid choice\n");
                break;
        }
    }while(choice != 5);
    return 0;
}