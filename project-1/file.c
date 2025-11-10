#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook)
 {
    FILE*fp;
    fp = fopen("contacts.csv", "w+");
    if (fp == NULL) {
       printf("\033[1;31mError opening file\033[0m\n");
        return; // Exit the function if the file cannot be opened
    }
    fprintf(fp,"%d--->no.of contacts present\n",addressBook->contactCount);
      for(int i=0;i<addressBook->contactCount;i++)
        {
         fprintf(fp,"%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
        }
        fclose(fp);
        printf("\033[1;32mcontacts successfully Saved!!!!!!\033[0m\n");
  }

void loadContactsFromFile(AddressBook *addressBook) 
{
 FILE*fp;
 fp = fopen("contacts.csv","r");
 if(fp==NULL)
 {
  printf("error\n");
  return;
 }
 fscanf(fp,"%d\n",&addressBook->contactCount); 
  for(int i=0;i<addressBook->contactCount;i++)
  {
    fscanf(fp,"%[^,],%[^,],%[^\n]\n", addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
  }
  fclose(fp);
 printf("\033[1;32mCONTACTS LOADED TO STRUCTURE SUCCESSFULLY!!!!\033[0m\n");
}

