#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct{
    char firstn[100], lastn[100], gender[50], diagnosis[100];
    int id, age;
}patient;


void clearbuffer(){
    int c;
    while((c = getchar()) != '\n' && c!=EOF);
}
void deleteline(char *str){
    str[strcspn(str, "\n")] = '\0';
}

void readpatient(patient *p){
        printf("\nenter the patient's id number: ");
        scanf("%d", &p->id); 
        clearbuffer();

        printf("\nenter the patient's first name: ");
        fgets(p->firstn, sizeof(p->firstn), stdin);
        deleteline(p->firstn);

        printf("\nenter the patient's last name: ");
        fgets(p->lastn, sizeof(p->lastn), stdin);
        deleteline(p->lastn);

        printf("\nenter the patient's age: ");
        scanf("%d", &p->age);
        clearbuffer();

        printf("\nenter the patient's gender: ");
        fgets(p->gender, sizeof(p->gender), stdin);
        deleteline(p->gender);

        printf("\nenter the patient's diagnosis: ");
        fgets(p->diagnosis, sizeof(p->diagnosis), stdin);
        deleteline(p->diagnosis);
}


void writepatients(patient arr[], int capacity){
    FILE *f = fopen("patients.bin", "wb");
    if(f == NULL){
        printf("\nfailed to open file");
        return;
    }
    if(capacity>0 && arr!=NULL){
        fwrite(arr, sizeof(patient), capacity, f);
    }
    fclose(f);
}

patient* loadpatients(int* capacity){
    FILE *f = fopen("patients.bin", "rb");
    if(!f){
        return NULL;
    }
    patient p;
    while(fread(&p, sizeof(patient), 1, f) == 1){
        (*capacity)++;
    }
    if((*capacity) <= 0){
        fclose(f);
        return NULL;
    }
    patient *arr = malloc(sizeof(patient) * (*capacity));
    if(!arr){
        printf("\nerror");{ 
            fclose(f);
            exit(1);
        }
    }
    int i=0;
    rewind(f);
    fread(arr, sizeof(patient), *capacity, f);
    fclose(f);
    return arr;
}

patient* createfile(int *capacity){
    int n;
    patient p;
    do{
        printf("how many patients do you want to add: ");
        scanf("%d", &n);
        clearbuffer();
    }while(n<0);

    *capacity = n;
    if(n==0){
        writepatients(NULL, 0);
        return NULL;
    }

    patient *arr = malloc(n * sizeof(patient));
    if(!arr){
        printf("\nerror!");
        exit(1);
    }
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

    patient* temp = realloc(arr, (*capacity + 1) * sizeof(patient));
    if(!temp)exit(1);
    arr = temp;
    (*capacity)++;
    arr[*capacity - 1] = p;
    writepatients(arr, *capacity);
    return arr;
}


patient* deletepatient(patient arr[], int*capacity){
    if(arr == NULL || capacity <= 0){
        printf("\nError");
        return NULL;
    }
    patient p;
    int trgt;
    int found = 0;
    printf("\nenter the id of the patient you want to delete: ");
    scanf("%d", &trgt);
    clearbuffer();

    for(int i=0;i<(*capacity);i++){
        if((arr[i].id == trgt) && (found==0)){
            found = 1;
            for(int j=i;j<((*capacity)-1);j++){
                arr[j] = arr[j+1];
            }
            (*capacity)--;
            break;
        }
    }

    if(found==0){
        printf("\nno patient with a matching id was found");
    }
    else{
    if(*capacity == 0){
        free(arr);
        arr =NULL;
    }
    else{
        patient *temp = realloc(arr, (*capacity) * sizeof(patient));
        if(!temp)exit(1);
        arr = temp;
    }
    writepatients(arr, *capacity);
    }
    return arr;
}


patient* updatepatient(patient arr[], int capacity){
    if(arr == NULL || capacity <= 0){
        printf("\nError");
        return NULL;
    }
    patient p, t;
    int trgt; int found = 0; int i =0;
    printf("\nenter the id of the patient you want to update: ");
    scanf("%d", &trgt);
    clearbuffer();
    while(i<capacity && found==0){
        if(arr[i].id == trgt){
            readpatient(&p);
            arr[i] = p;
            found = 1;
            break;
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


void search_by_first_name(patient arr[], int capacity){
    if(!arr || capacity <= 0){
        printf("\nError"); return;
    }
    char prefix[100]; int size; int found=0;
    fgets(prefix, sizeof(prefix), stdin);
    deleteline(prefix);
    size = strlen(prefix);

    for(int i=0;i<capacity;i++){
        if(strncmp(prefix, arr[i].firstn, size) == 0){
            found=1;
            printf("ID: %d\nFirst name: %s\nLast name: %s\nAge: %d\nGender: %s\nDiagnosis: %s\n\n",
                   arr[i].id,
                   arr[i].firstn,
                   arr[i].lastn,
                   arr[i].age,
                   arr[i].gender,
                   arr[i].diagnosis);
        }
    }
    if(found==0){
        printf("\nNo matching patients were found");
    }
}


void searchbyID(patient arr[], int capacity){
    if(!arr || capacity <= 0){
        printf("\nError"); return;
    }
    int tosearch; int found=0;
    printf("\nenter an ID: ");
    scanf("%d", &tosearch);
    clearbuffer();

    for(int i=0;i<capacity;i++){
        if(arr[i].id == tosearch){
            found=1;
            printf("ID: %d\nFirst name: %s\nLast name: %s\nAge: %d\nGender: %s\nDiagnosis: %s\n\n",
                   arr[i].id,
                   arr[i].firstn,
                   arr[i].lastn,
                   arr[i].age,
                   arr[i].gender,
                   arr[i].diagnosis);
            break;
        }
    }
    if(found==0){
        printf("\nno matching patients were found");
    }
}


void printpatients(patient arr[], int capacity){
    if(!arr || capacity <= 0){
        printf("\nError"); return;
    }
    for(int i=0;i<capacity;i++){
        printf("\npatient %d:\n", i+1);
        printf("ID: %d\nFirst name: %s\nLast name: %s\nAge: %d\nGender: %s\nDiagnosis: %s", arr[i].id, arr[i].firstn, arr[i].lastn, arr[i].age, arr[i].gender, arr[i].diagnosis);
    }
}
 

int main(){
    int choice, cfrm, option;
    int capacity = 0;
    patient *arr = loadpatients(&capacity);
    
    printf("\n\\\\\\\\\\\\\\ MENU //////////////\n");
    do{
        printf("\nchoose an operation:\n");
        printf("1 to create a new file\n");
        printf("2 to add apatient\n");
        printf("3 to delete a patient\n");
        printf("4 to update a patient\n");
        printf("5 to search patient\n");
        printf("6 to display all patients\n");
        printf("7 to exit\n");
        scanf("%d", &choice);
        clearbuffer();

        switch(choice){
            case 1:
                printf("\nprevious data will be lost, press 1 to proceed: ");
                scanf("%d", &cfrm);
                clearbuffer();
                if(cfrm == 1){
                    if(arr!=NULL){
                        free(arr); arr=NULL;
                    }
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
            case 5:
                do{
                printf("press 1 to search by first name\nor 2 to search by id\n");
                scanf("%d", &option);
                clearbuffer();
                }while(option!=1 && option!=2);

                if(option==1){
                    search_by_first_name(arr, capacity);
                }else{
                    searchbyID(arr, capacity);
                }
                break;
            case 6:
                printpatients(arr, capacity);
                break;
            default:
                printf("Invalid choice\n");
                break;
        }
    }while(choice != 7);
    free(arr);

    return 0;
}