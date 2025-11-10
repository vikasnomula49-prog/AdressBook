#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include<ctype.h>
#include "contact.h"
#include "file.h"

int  getValidName(char *name);  // function for name validation
int validphone(char *phone);    // function for phone validation
int validmail(char *email);     // function for email validation


// #include "file.h"
// #include "populate.h"
 


 void listContacts(AddressBook *addressBook ) 
{
    printf("\033[1;35m1. sort by name\033[0m\n");
    printf("\033[1;35m2. sort by phone\033[0m\n");
    printf("\033[1;35m3. sort by email\033[0m\n");
    printf("\033[1;35m4. List without sorting\033[0m\n");
    printf("\033[1;35m5. Exit\033[0m\n");
    int choice;
    do{
    printf("enter your choice : ");
    scanf(" %d",&choice);
    switch(choice)
    {
        case 1 :sort_name(addressBook);
                break;
        case 2 :sort_phone(addressBook);
                break;
        case 3 :sort_email(addressBook);
                break;
        case 4 :list_normal(addressBook);
                break;
        case 5 :return;
                break;
        default:
        printf("Enter a valid option\n");
        choice=5;
    }
  }while(choice!=5);
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    loadContactsFromFile(addressBook);
}
    //populateAddressBook(addressBook);....
    
//     // Load contacts from file during initialization (After files)

// }

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}

// Assuming AddressBook and Contact structures are defined elsewhere
// struct AddressBook { ... }; 
// struct Contact { ... };

void createContact(AddressBook *addressBook) 
{
     //  Name Input -
    char name[50];
    char phone[20];
    char email[50];
    int ret;    //Return value for validation
    int ret1;   //Return value for cheking uniqueness
    
    do{
        ret=0;
        printf("\033[1;34mEnter a name: \033[0m");
        scanf(" %[^\n]",name);
        ret= getValidName(name);    //checking weather name is valid or not
        if(ret==0)
          printf("\033[1;31mEnter a valid name\n\033[0m");
    }while(ret==0);
     
    strcpy(addressBook->contacts[addressBook->contactCount].name,name);    // Assuming contactCount is the current index


    // Phone Number Input  ---

    do{
    printf("\033[1;34mEnter a phone number: \033[0m");
    scanf(" %[^\n]", phone);
     ret=validphone(phone); //checking weather phone is valid or not
     ret1=uniq_phone(phone,addressBook);   //checking for uniq phone
     if(ret1==0)
      printf("\033[1;31mEnter a Unique phone number\n\033[0m");
     if(ret==0)
        printf("\033[1;31mEnter a Valid phone number\n\033[0m");

    }while(ret==0 || ret1==0) ; 
    strcpy(addressBook->contacts[addressBook->contactCount].phone, phone); // Assuming contactCount is the current index

    // Email ID Input ----

       //validate the email id from validmail.c file //function call
     do{
        ret=0;
        ret1=0;
        printf("\033[1;34mEnter the email ID: \033[0m");
        scanf(" %[^\n]", email);
        ret=validmail(email); //checking weather mail is valid or not
        ret1=uniq_email(email,addressBook); //checking for uniq mail
        if(ret1==0)
           printf("\033[1;31mEnter a Unique mail id\n\033[0m");
        if(ret==0)
          printf("\033[1;31mEnter a Valid email id\n\033[0m");
                                          
    }while(ret==0 || ret1==0) ; 
    
    strcpy(addressBook->contacts[addressBook->contactCount].email, email); // Assuming contactCount is the current index

    addressBook->contactCount++;
    printf("\033[1;32mCONTACT CREATED SUCCESSFULLY!!!!\033[0m\n");
    printf("\n"); 
}

void searchContact(AddressBook *addressBook)  //searching for the contact ---------------------
{  
int choice;
printf("\033[1;34mSearch by:\n");
printf("1. name\n");
printf("2. phone number\n");
printf("3. email id\n");
printf("4. exit\n");
printf("Enter your choice to search:\n\033[0m");
scanf("%d",&choice);
switch (choice)
{
case 1:
                char name[50];
                int i,x=0;
                printf("\033[1;34mEnter the name to be search:\n\033[0m");
                scanf(" %[^\n]",name);
    
                for(i=0;i<addressBook->contactCount;i++)
                {
                    if(strcmp(addressBook->contacts[i].name,name)==0)//comparing with the addressbook contacts
                    {
                    x++;   //x represents the names found
                    printf("%s %s %s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);            
                    } 
                } 

    
        if(x==0) //if no name is found 
        {
             printf("\033[1;31mname not found\n\033[0m");
        }
    
        if(x>1)  // if there are only one name found
        {
            int choice;
            do{
            int flag;
            printf("\033[1;35mThere are two names do you want search by\n");
            printf("1. phone\n");
            printf("2. email\n");
            printf("3. exit\n\033[0m");
            scanf("%d",&choice);
            
                    if(choice==1)
                           {
                                char phone[20];
                                printf("\033[1;34mEnter the phone number to search:\n\033[0m");
                                scanf(" %[^\n]", phone); 
                                int i;
                                flag=0;
                                for(i=0;i<addressBook->contactCount;i++)
                                {
                                    if(strcmp(addressBook->contacts[i].phone,phone)==0)//comparing with the addressbook contacts
                                    {
                                        flag=1;
                                        printf("%s %s %s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                                        printf("\033[1;32mcontact found!!!!!!\n\033[0m");
                                    }  
                                    
                                }  
                                if(flag==0)
                                {
                                    printf("\033[1;31m<<Phone not found>>\n\033[0m");
                                }
                            }
                    
               
           else if(choice==2) 
               {
                    char email[20];
                    printf("\033[1;35mEnter the mail to search:\n\033[0m");
                    scanf(" %[^\n]", email);               
                         int i;
                         flag=0;
                        for(i=0;i<addressBook->contactCount;i++)
                        {
                            if(strcmp(addressBook->contacts[i].email,email)==0)//comparing with the addressbook contacts
                            {
                                flag=1;
                                printf("%s %s %s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                                printf("\033[1;32mcontact found!!!!!!\n\033[0m"); 
                            }                            
                        }
                        if(flag==0)
                        {
                           printf("\033[1;31memail not found\n\033[0m");
                        }
                   }   
                               
             else if(choice==3)      
             {
                printf("\033[1;33mexiting the search menu\n\033[0m");
             }  
             else
             {
                 printf("\033[1;31menter a valid choice\n\033[0m");
             }
           }while(choice!=3);

         }
          break;

            case 2:   
                    char phone[20];
                    int flag;
                            do{
                                printf("\033[1;34mEnter the phone number to search:\n\033[0m");
                                scanf(" %[^\n]", phone); 
                            
                                flag=0;
                                for(i=0;i<addressBook->contactCount;i++)
                                {
                                    if(strcmp(addressBook->contacts[i].phone,phone)==0)//comparing with the addressbook contacts
                                    {
                                        flag=1;
                                        printf("%s %s %s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                                    }                                
                                }  
                                if(flag==0)
                                {
                                    printf("\033[1;31mphone not found --\n\033[0m");
                                }
                            }while(flag==0);
                                break;
                     
            case 3 : 
                     do{
                        char email[20];
                        printf("\033[1;34mEnter the mail to search:\n\033[0m");
                        scanf(" %[^\n]", email);
                        flag=0;
                        for(i=0;i<addressBook->contactCount;i++)
                        {
                            if(strcmp(addressBook->contacts[i].email,email)==0)//comparing with the addressbook contacts
                            {
                                flag=1;
                                printf("%s %s %s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                            }    
                        }
                        if(flag==0) 
                        {
                           printf("\033[1;31m--email not found--\n\033[0m"); 
                        }
                        }while(flag==0);
                        break;
                   
            case 4 : return;
                     break;      
            default :printf("\033[1;31menter a valid choice\n\033[0m");
                     break;
}
}
       
void  editContact(AddressBook *addressBook)
{
int choice,ret;
do{
printf("\033[0;34m1.name\n");
printf("2.phone number\n");
printf("3.email id\n");
printf("4.exit\n");
printf("Enter your choice to edit:\033[0m\n");
scanf("%d",&choice);
switch (choice)
{
case 1: ret = edit_name(addressBook);  // Edit contact by name
              break;
case 2: ret = edit_phone(addressBook);// Edit contact by phone number
              break;
case 3: ret = edit_email(addressBook);// Edit contact by email id
              break;
case 4: return ;   // Exit the edit menu
        break;
default : printf("\033[0;31menter a valid choice\033[0m\n");
          break;

}                  
}while(ret==0);
}

void deleteContact(AddressBook *addressBook)
{ 
int ret;
do{    
int choice;
printf("\033[0;34mEnter a Choice to Delete\n");
printf("1.name\n");
printf("2.phone number\n");
printf("3.email id\n");
printf("4.exit\n");
printf("Enter your choice to delete:\033[0m\n");
scanf("%d",&choice);
switch (choice)
{
case 1:ret=delete_name(addressBook);// Delete contact by name
       break;
case 2:ret=delete_phone(addressBook); // Delete contact by phone number
       break;
case 3:ret=delete_email(addressBook);  // Delete contact by email id
       break;
case 4:return;  // Exit the delete menu
       break;
default:printf("\033[0;31menter a valid choice\033[0m\n");

}
}
while(ret==0);
}


//............................function Definitions fo checking uniq
int uniq_phone(char*phone,AddressBook *adbk)
{
    for(int i=0;i<adbk->contactCount;i++)
     {
       if(strcmp(adbk->contacts[i].phone,phone)==0)
        {
          return 0; //duplicate
        }
    }
    return 1; //uniq
}
int uniq_email(char*email,AddressBook *adbk)
{
    for(int i=0;i<adbk->contactCount;i++)
     {
       if(strcmp(adbk->contacts[i].email,email)==0)
        {
          return 0; //duplicate
        }
    }
    return 1;  //uniq
}
//Definitions for Deleting................................................................................
//......................Delete Name
int delete_name(AddressBook *adbk)
{
    char name[20],ch;
    int ret,found=0,count=0,j;
    do{
    printf("\033[0;35mEnter a name\033[0m\n");
    scanf("%s",name);
    ret=getValidName(name);
    if(ret==0)
     printf("\033[0;31mEnter a valid name to Delete\033[0m\n");

    }
    while(ret==0);
    for(int i=0;i<adbk->contactCount;i++)
    {
        if(strcmp(adbk->contacts[i].name,name)==0)
        {
            found =1; // at least one match found
            j=i;      // store the index of the match
            count++;// count how many matches found
            printf("%s",count==1 ? "Deleting Contents are..\n" : "\n");
            printf("%s %s %s",adbk->contacts[i].name,adbk->contacts[i].phone,adbk->contacts[i].email); 
        }
    }
    if(count>1) // If multiple contacts found with same name, ask user to delete by phone/email instead
    {
        printf("\033[0;33m\nSorry Multiple names found go with either deletion by phone/mail\033[0m\n");

        return 0;
    }
      for( j;j<adbk->contactCount;j++)
       {
            strcpy(adbk->contacts[j].name,adbk->contacts[j+1].name);
            strcpy(adbk->contacts[j].phone,adbk->contacts[j+1].phone);
            strcpy(adbk->contacts[j].email,adbk->contacts[j+1].email);
        }
        adbk->contactCount--;     // Reduce the contact count
    
    return found;
   printf("\033[0;32mCONTACT DELETED SUCESSFULLY\033[0m\n");


}
//.................................Delete Phone-----------------------
int delete_phone(AddressBook *adbk)
{
    char phone[20],ch;
    int ret,found=0,j;
    do{
    printf("\033[0;35mEnter a phone number\033[0m\n");
    scanf("%s",phone);
    ret=validphone(phone);
    if(ret==0)
     printf("\033[0;31mEnter a valid phone to Delete\033[0m\n");
    }
    while(ret==0);
    for(int i=0;i<adbk->contactCount;i++)
    {
        if(strcmp(adbk->contacts[i].phone,phone)==0)
        {
            found =1;// match found
            j=i;  // store index of the match
            printf("\033[0;33mDeleting Contents are...Are you sure to Delete these(y/n)\033[0m\n");
            printf("%s %s %s",adbk->contacts[i].name,adbk->contacts[i].phone,adbk->contacts[i].email);
            printf("\n");
            scanf(" %c",&ch);
            if(ch=='n'||ch=='N') // Confirm deletion from the user
            {
                return 0;
            }

        }
    }
      for( j;j<adbk->contactCount;j++)
       {
            strcpy(adbk->contacts[j].name,adbk->contacts[j+1].name);
            strcpy(adbk->contacts[j].phone,adbk->contacts[j+1].phone);
            strcpy(adbk->contacts[j].email,adbk->contacts[j+1].email);
            
        }
        adbk->contactCount--;   // Decrease contact count
    
    return found;
    printf("\033[0;32mCONTACT DELETED SUCESSFULLY\033[0m\n");
}
//.......................Delete Mail------------------
int delete_email(AddressBook *adbk)
{
    int ret,found=0,j;
    char email[20],ch;

    do{
    printf("\033[0;35mEnter a email\033[0m\n");
    scanf("%s",email);
    ret=validmail(email);// Validate the entered email
    if(ret==0)
     printf("\033[0;31mEnter a valid email to Delete\033[0m\n");
    }
    while(ret==0);
    for(int i=0;i<adbk->contactCount;i++)
    {
        if(strcmp(adbk->contacts[i].email,email)==0)
        {
            found =1;// match found
            j=i;  // index of the match
            printf("\033[0;33mDeleting Contents are...Are you sure to Delete these(y/n)\033[0m\n");

            printf("%s %s %s",adbk->contacts[i].name,adbk->contacts[i].phone,adbk->contacts[i].email);
            scanf(" %c",&ch);
            if(ch=='n'||ch=='N') // Confirm deletion
            {
                return 0;
            }
        
        }
    }
      for( j;j<adbk->contactCount;j++)
       {
            strcpy(adbk->contacts[j].name,adbk->contacts[j+1].name);
            strcpy(adbk->contacts[j].phone,adbk->contacts[j+1].phone);
            strcpy(adbk->contacts[j].email,adbk->contacts[j+1].email);
        }
        adbk->contactCount--;
    
    return found;
   printf("\033[0;31mCONTACT DELETED SUCESSFULLY\033[0m\n");


}
                    
///----------edit name--------------------------------
 int edit_name(AddressBook *adbk)
 
 {
    char name[40],newname[40],phone_mob[30];
    int i,ret,ret1,count=0,start;
    int select;
 do{
     printf("\033[0;35menter a name to edit :\033[0m\n");

     scanf("%s",name);
     ret = getValidName(name);
     if(ret==0)
     {
        printf("\033[0;31menter a valid name!!!\033[0m\n");
     }
 }while(ret==0);
   


    for(i=0;i<adbk->contactCount;i++)
    {
        if(strcmp(adbk->contacts[i].name,name)==0)
        {
        count++;
        start=i;
        }
    }
    if(count==0)
    {
        printf("\033[0;31mName not found to edit\033[0m\n");

        return 0;
    }

    int valid=1;
    if(count>1)
    {
        
        printf("\033[0;33mMultiple name found\033[0m\n");
        for(i=0;i<adbk->contactCount;i++)
        {
            
             if(strcmp(adbk->contacts[i].name,name)==0)
                {
                   printf("%s %s %s\n",adbk->contacts[i].name,adbk->contacts[i].phone,adbk->contacts[i].email);
                }
        }
                printf("\033[0;33menter phone number/email.id to edit the name\033[0m\n");
                scanf("%s",phone_mob);
                for(i=0;i<adbk->contactCount;i++)
                {
                    valid=1;
                    if(strcmp(adbk->contacts[i].phone,phone_mob)==0 || strcmp(adbk->contacts[i].email,phone_mob)==0)
                    {
                        start=i;
    
                    }
                        else{
                        valid=0;
                    }
                }
    }
        if(valid==0)
        {
         printf("\033[0;31mGiven mobile/email not found Try Again !\033[0m\n");
         return 0;
        }

    

            do{
                printf("\033[0;35menter a new name to edit\033[0m\n");
                scanf("%s",newname);
                ret1 = getValidName(name);
                if(ret1==0)
                {
                   printf("\033[0;31menter a valid new name\033[0m\n");
                }
                }while(ret1==0);

        strcpy(adbk->contacts[start].name,newname);
        printf("\033[0;32mName edited successfully\033[0m\n");
        printf("%s %s %s\n",adbk->contacts[start].name,adbk->contacts[start].phone,adbk->contacts[start].email);
}
 

///------------------EDIT PHONE---------------------------

 int edit_phone(AddressBook *adbk)
 {
    char phone[40],newphone[40];
    int i,ret,ret1;
    do{
         printf("\033[1;35menter a phone number to edit\033[0m\n");
        scanf("%s",phone);
        ret = validphone(phone);
        if(ret==0)
        {
           printf("\033[1;31menter a valid phone number\033[0m\n");
        }
    }while(ret==0);
    do{
         printf("\033[1;35menter a new phonenumber to edit\033[0m\n");
        scanf("%s",newphone);
        ret1 = validphone(phone);
        if(ret1==0)
        {
             printf("\033[1;31menter a valid new phone number\033[0m\n");
        }
    }while(ret1==0);

    for(i=0;i<adbk->contactCount;i++)
    {
        if(strcmp(adbk->contacts[i].phone,phone)==0)
        {
        printf("%s %s %s\n",adbk->contacts[i].name,adbk->contacts[i].phone,adbk->contacts[i].email);
        strcpy(adbk->contacts[i].phone,newphone);
        printf("\033[1;32mEDIT SUCCESSFULL!!!!\033[0m\n");
        printf("%s %s %s\n",adbk->contacts[i].name,adbk->contacts[i].phone,adbk->contacts[i].email);
        return 1;
        }
    } return 0;
}
// ------------------EDIT EMAIL

 int edit_email(AddressBook *adbk)
 {
    char email[20],newemail[20];
    int i,ret,ret1;
    do{
        printf("\033[0;35menter a email to edit\033[0m\n");
        scanf("%s",email);
        ret = validmail(email);
        if(ret==0)
        {
            printf("enter a valid email\n");
        }
    }while(ret==0);
    do{
        printf("\033[1;35menter a new email to edit\033[0m\n");
        scanf("%s",newemail);
        ret1 = validmail(email);
        if(ret1==0)
        {
            printf("\033[1;31menter a valid new email\033[0m\n");
        }
    }while(ret1==0);

    for(i=0;i<adbk->contactCount;i++)
    {
        if(strcmp(adbk->contacts[i].email,email)==0)
        {
        printf("%s %s %s\n",adbk->contacts[i].name,adbk->contacts[i].phone,adbk->contacts[i].email);
        strcpy(adbk->contacts[i].email,newemail);
         printf("\033[1;32mEDIT SUCCESSFULL!!!!\033[0m\n");
        printf("%s %s %s\n",adbk->contacts[i].name,adbk->contacts[i].phone,adbk->contacts[i].email);
        return 1;
        }
    } return 0;
}

// ---------------------------------------------------Listing functions--------------------------------------------------------------
void sort_name(AddressBook *adbk)     //sorting through name   
{
    Contact temp;

    for(int i=0;i<adbk->contactCount-1;i++)
    {
        for(int j=0;j<adbk->contactCount-1-i;j++)
        {
            if(strcasecmp(adbk->contacts[j].name,adbk->contacts[j+1].name)>0)
            {
                temp=adbk->contacts[j];
                adbk->contacts[j]=adbk->contacts[j+1];
                adbk->contacts[j+1]=temp;

            }
        }
    }   
   for(int i=0;i<adbk->contactCount;i++)
    {
          printf("Name  : %s\nPhone : %s\nEmail : %s\n-----------------\n",adbk->contacts[i].name,adbk->contacts[i].phone,adbk->contacts[i].email);
    } 
}
void sort_phone(AddressBook *adbk)    //sorting through phone  
{
    Contact temp;

    for(int i=0;i<adbk->contactCount-1;i++)
    {
        for(int j=0;j<adbk->contactCount-1-i;j++)
        {
            if(strcmp(adbk->contacts[j].phone,adbk->contacts[j+1].phone)>0)
            {
                temp=adbk->contacts[j];
                adbk->contacts[j]=adbk->contacts[j+1];
                adbk->contacts[j+1]=temp;

            }
        }
    }  
    for(int i=0;i<adbk->contactCount;i++)
    {
          printf("Name  : %s\nPhone : %s\nEmail : %s\n-----------------\n",adbk->contacts[i].name,adbk->contacts[i].phone,adbk->contacts[i].email);
    }  
}
void sort_email(AddressBook *adbk)     //sorting through email  
{
    Contact temp;

    for(int i=0;i<adbk->contactCount-1;i++)
    {
        for(int j=0;j<adbk->contactCount-1-i;j++)
        {
            if(strcasecmp(adbk->contacts[j].email,adbk->contacts[j+1].email)>0)
            {
                temp=adbk->contacts[j];
                adbk->contacts[j]=adbk->contacts[j+1];
                adbk->contacts[j+1]=temp;

            }
        }
    }  
    for(int i=0;i<adbk->contactCount;i++)
    {
          printf("Name  : %s\nPhone : %s\nEmail : %s\n-----------------\n",adbk->contacts[i].name,adbk->contacts[i].phone,adbk->contacts[i].email);
    }   
}

void list_normal(AddressBook *adbk) //  //sorting normal   
{
    for(int i=0;i<adbk->contactCount;i++)
    {
          printf("Name  : %s\nPhone : %s\nEmail : %s\n-----------------\n",adbk->contacts[i].name,adbk->contacts[i].phone,adbk->contacts[i].email);
    } 
}
