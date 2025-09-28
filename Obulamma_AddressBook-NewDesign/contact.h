#ifndef CONTACT_H
#define CONTACT_H
#define MAX_CONTACTS 100

typedef struct {
    char name[100];
    char phone[20];
    char email[100];
} Contact;

typedef struct {
    Contact contacts[MAX_CONTACTS];
    int contactCount;
} AddressBook;

// Contact management functions
void listContacts(AddressBook *addressBook);
void initialize(AddressBook *addressBook);
void createContact(AddressBook *addressBook);
void searchContact(AddressBook *addressBook);
void search_by_name(char *str, AddressBook *addressBook);
void search_by_phone(char *str, AddressBook *addressBook);
void search_by_mail(char *str, AddressBook *addressBook);
void editContact(AddressBook *addressBook);
void deleteContact(AddressBook *addressBook);

// Validation functions
int name_validate(char *str);
int mobile_validate(char *str, AddressBook *addressBook);
int mail_validate(char *str, AddressBook *addressBook);
int mobilevalidate_search(char *str);
int mailvalidate_search(char *str);

#endif