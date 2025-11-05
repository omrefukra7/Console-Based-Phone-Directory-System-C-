#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <locale.h>


typedef struct Person{

    char name[50];
    char surname[50];
    char phone[15];
    struct Person* next;
}person;


char* strCapital(char* input){

    if(input == NULL){
        return input;
    }

    input[0] = toupper(input[0]);
    return input;
}

char* strUpper(const char* input,char* buffer){

    if(input == NULL){
        return input;
    }

   int i = 0;
    while (input[i] != '\0') {
        buffer[i] = toupper(input[i]);
        i++;
    }
    buffer[i] = '\0'; 
    return buffer;
}

person* createPerson(){

    char name[50];
    char surname[50];
    char phone[15];
    printf("Enter name:");
    scanf("%s",name);
    printf("Enter surname:");
    scanf("%s",surname);
    printf("Enter phone number:");
    scanf("%s",phone);
    
    person* p = (person*)malloc(sizeof(person));
    if(p==NULL){
        printf("Failed.");
        exit(1);
    }

    strcpy(p -> name, strCapital(name));
    strcpy(p -> surname, strCapital(surname));
    strcpy(p -> phone, phone);
    p -> next = NULL;
    
  

    return p;
}

void addPerson(person** head){
 
    
    person* newPerson = createPerson();
    if(*head == NULL){
        *head = newPerson;
        
    }else{
        person* iter = *head;
        while(iter -> next != NULL){
            iter = iter -> next;
        }
    
        iter -> next = newPerson;

    }

    
    
}

void showPersons(person* p){
   
    if(p == NULL){
        printf("Empty.\n");
        return;
    }
    person* iter = p;
    while(iter != NULL){
        printf("%s\n",strCapital(iter -> name));
        printf("%s\n",strCapital(iter -> surname));
        iter = iter -> next;
        
    }
}

void findPerson(person* p,char* buf1,char* buf2){


    if(p == NULL){
        printf("Empty\n");
        return;
        
    }else{
        char name[50];
        
        printf("Enter name of the person you want to be found:\n");
        scanf("%s", name);
        
        bool found = false;
        person* iterator = p;
        while(iterator != NULL){
            
            if (strcmp(strUpper(iterator -> name,buf1), strUpper(name,buf2)) == 0){

                printf("Name: %s\n", iterator -> name);
                printf("Surname: %s\n", iterator -> surname);
                printf("Number: %s\n", iterator -> phone);
                printf("------------------\n");
                
                found = true;
            }
            iterator = iterator -> next;
            
        }

        if (found == false){
            printf("Person not found.\n");
        }
    }
    

}

void deletePerson(person** head,char* buf1,char* buf2,char* buf3,char* buf4){

    if (*head == NULL){
        printf("Empty.\n");
        return;
    }else{
    
        char name[50];
        char surname[50];
        

        printf("Enter the name:\n");
        
        scanf("%s",name);

        printf("Enter the surname:\n");

        scanf("%s",surname);

        person* prev= NULL;
        person* iterator = *head;
        while (iterator != NULL){
            if (strcmp(strUpper(iterator -> name,buf1), strUpper(name,buf2)) == 0 && strcmp(strUpper(iterator -> surname,buf3),strUpper(surname,buf4)) == 0){

                if (prev == NULL){

                    *head = iterator -> next;
                    
                }else{

                    prev -> next = iterator -> next;
                    

                }
                printf("Deleted.\n");
                free(iterator);
                return;
                
            }
            
            
                
                
            
            prev = iterator;
            iterator = iterator -> next;
        }
        printf("Not found.\n");
    }
    



}

void updatePerson(person* head, char* name,char* surname,char* buf1,char* buf2,char* buf3,char* buf4){
    char namec[50], surnamec[50], phonec[50];
    int updated = 0;
    person* iter = head;
    while(iter != NULL){
        if (strcmp(strUpper(iter -> name,buf1),strUpper(name,buf2)) == 0 && strcmp(strUpper(iter -> surname,buf3),strUpper(surname,buf4)) == 0){

            printf("Enter the new name:\n");
            scanf("%s",namec);
            printf("Enter new surname:\n");
            scanf("%s",surnamec);
            printf("Enter new phone number:\n");
            scanf("%s",phonec);

            strcpy(iter -> name, strCapital(namec));
            strcpy(iter -> phone,phonec);
            strcpy(iter -> surname,strCapital(surnamec));
            printf("Person updated.\n");

            updated = 1;
            
        }
        iter = iter -> next;
    }
    if (updated == 0){
        printf("Person not found.\n");
    }
    
    


}



int main() {
    setlocale(LC_CTYPE, "Turkish_Turkey.1254");

    char buf1[50],buf2[50],buf3[50],buf4[50];
    int choice = -1;
    
    person* head = NULL;


    while(choice != 0){

        printf("Menu\n");
        printf("--------------------------\n");
        printf("Add person -> 1\n");
        printf("Delete person -> 2\n");
        printf("Update person -> 3\n");
        printf("Search -> 4\n");
        printf("List all -> 5\n");
        printf("Exit -> 0\n");
        
        scanf("%d",&choice);

        switch(choice){
            
            case 1:

                addPerson(&head);
                break;

            case 2:
                deletePerson(&head,buf1,buf2,buf3,buf4);
                break;
            case 3:

                char* name = (char*)malloc(50*sizeof(char));
                char* surname = (char*)malloc(50*sizeof(char));

                printf("Enter the person's name:\n");
                scanf("%s",name);
                printf("Enter the person's surname:\n");
                scanf("%s",surname);

                updatePerson(head,name,surname,buf1,buf2,buf3,buf4);
                free(name);
                free(surname);

                break;

            case 4:

                findPerson(head,buf1,buf2);
                break;

            case 5:

                showPersons(head);
                break;

            case 0:
                break;


        };
    };
   
    

  

    
    

    

}

