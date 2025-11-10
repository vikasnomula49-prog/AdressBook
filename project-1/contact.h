#ifndef CONTACT_H
#define CONTACT_H

#define MAX_CONTACTS 100

typedef struct {
    char name[50];
    char phone[20];
    char email[50];
} Contact;

typedef struct {
    Contact contacts[100];
    int contactCount;
} AddressBook;

void createContact(AddressBook *addressBook);
void searchContact(AddressBook *addressBook);
void editContact(AddressBook *addressBook);
void deleteContact(AddressBook *addressBook);
void listContacts(AddressBook *addressBook);
void initialize(AddressBook *addressBook);
void saveContactsToFile(AddressBook *addressBook);


//.....own defined func for uniq
int uniq_email(char *email,AddressBook *adbk);//Returns 1 if unique
int uniq_phone(char *phone,AddressBook *adbk);//Returns 1 if unique

//..For Deleting
int delete_name(AddressBook *adbk);
int delete_phone(AddressBook *adbk);
int delete_email(AddressBook *adbk);

//..for editing
//..For Deleting
int edit_name(AddressBook *adbk);
int edit_phone(AddressBook *adbk);
int edit_email(AddressBook *adbk);

//For sorting
void sort_name(AddressBook *adbk);
void sort_phone(AddressBook *adbk);
void sort_email(AddressBook *adbk);
void list_normal(AddressBook *adbk);


#endif
