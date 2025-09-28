#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdio_ext.h> 
#include "contact.h"
#include "file.h"
#include "populate.h"
void listContacts(AddressBook *addressBook) 
{
    if (addressBook->contactCount == 0) 
    {
        printf("No contacts available.\n");
        return;
    }

    printf("\n--- Contact List ---\n");
    printf("S.No Name,Phone,Email\n"); 
    for (int i = 0; i < addressBook->contactCount; i++) 
    {
        printf("%d. %s, %s, %s\n",
               i + 1,   // serial number
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }
}
void initialize(AddressBook *addressBook) 
{
    addressBook->contactCount = 0;
    // populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}
void saveAndExit(AddressBook *addressBook) 
{
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{	
    char name[100], phone_no[100], mail_id[100];
    char ch='y';  // initialize to start loop
    while(ch == 'y' || ch == 'Y')
    {
        int valid=0;
        //--- Name ---
        while (!valid) 
        {
            printf("Enter  the Name : ");
            scanf(" %[^\n]", name);
            if (name_validate(name))
            {
                valid = 1;
            }
            else 
            {
                printf("Invalid name. Use only alphabets, spaces, and '.'.\n");
            }
        }
        strcpy(addressBook->contacts[addressBook->contactCount].name, name); //copying the enterd information into the addressbook
        
        // --- Phone ---
        valid = 0;
        while (!valid) 
        {
            printf("Enter Phone Number : ");
            scanf(" %s", phone_no);

            if (mobile_validate(phone_no, addressBook))
            {
                valid = 1;
            } 
            else 
            {
                printf("Invalid phone number. Enter a unique 10 digits numberwith digits only.\n");
            }
        }
        strcpy(addressBook->contacts[addressBook->contactCount].phone, phone_no);
        
        // --- Email ---
        valid = 0;
        while (!valid)
        {
            printf("Enter Email Id : ");
            scanf(" %s", mail_id);
            if (mail_validate(mail_id, addressBook)) 
            {
                valid = 1;
            } 
            else 
            {
                printf("Invalid email. Use format like user@domain.com and avoid duplicates.\n"); 
            }
        }
        strcpy(addressBook->contacts[addressBook->contactCount].email, mail_id);

        // Save contact
        addressBook->contactCount++;
        printf("Contact added successfully!\n");
        
        // Ask to continue
        printf("Do you want to enter another contact? (y/n): ");
        __fpurge(stdin);
        scanf(" %c", &ch); 
    }        
    // Print all contacts
    printf("\n--- Contact List ---\n");
    for (int j = 0; j < addressBook->contactCount; j++) 
    {
        printf("%d.  %s, %s, %s\n",
               j + 1,
               addressBook->contacts[j].name,
               addressBook->contacts[j].phone,
               addressBook->contacts[j].email);
        }
}
int name_validate(char *str) 
{
    for (int i = 0; str[i] != '\0'; i++)
    {
        if (!isalpha(str[i]) && str[i] != ' ' && str[i] != '.')
        {
            return 0;
        }
    }
    return 1;
}
int mobile_validate(char *str, AddressBook *addressBook)
 {
    if (strlen(str) != 10) 
    {
        return 0;
    }
    for (int i = 0; str[i]; i++) 
    {
        if (!isdigit(str[i]))
        {
            return 0;
        } 
    }
    for (int i = 0; i < addressBook->contactCount; i++) 
    {
        if (strcmp(str, addressBook->contacts[i].phone) == 0) 
        {
            printf("...This mobile number is already exits...\n");
            return 0;
        }
    }
    return 1;
}
int mail_validate(char *str, AddressBook *addressBook)
{
    int len = strlen(str);
    if (len < 6) return 0;  // shortest: a@b.com

    // Reject uppercase letters
    for (int i = 0; i < len; i++) 
    {
        if (isupper(str[i])) 
        {
            return 0;  // invalid if any uppercase found
        }
    }
    if (str[0] == '@' || isdigit(str[0]))
    {
        return 0;
    }
    // Find '@'
    int at_pos = -1;
    for (int i = 0; i < len; i++)
    {
        if (str[i] == '@')
        {
            if (at_pos != -1) 
            return 0; // more than one '@'
            at_pos = i;
        }
    }
    if (at_pos == -1) 
    {
        return 0; // no '@'
    }
    // Must end with ".com"
    int pos_com = len - 4;
    if (strcmp(&str[pos_com], ".com") != 0)
    {
        return 0;
    }
    // Must be at least one char after @ and before ".com"
    if (pos_com <= at_pos + 1)
        return 0;
    
    // Char before @ must be alphanumeric
    if (!(islower(str[at_pos - 1]) || isdigit(str[at_pos - 1]))) return 0;
   
    // Char before ".com" must be alphanumeric
    if (!(islower(str[pos_com - 1]) || isdigit(str[pos_com - 1]))) return 0;
    // Check duplicate
    for (int j = 0; j < addressBook->contactCount; j++)
    {
        if (strcmp(addressBook->contacts[j].email, str) == 0)
        {
            printf("....This email already exists....\n");
            return 0;
        }
    }
    return 1;
}
void searchContact(AddressBook *addressBook) 
{
    char op;
    printf("Enter your choice to search the contact :\n");
    printf("1. Name\n2. phone_no\n3. Email\n");
    __fpurge(stdin);
    scanf(" %c", &op); // space before %c to skip newline
    switch(op)
    {
        case '1':
        {
            char str[50];
            printf("Enter name to search: ");
            scanf(" %[^\n]", str);
            if (!name_validate(str))
            {
                printf("Invalid name format. Try again.\n");
            } 
            else
            {
                search_by_name(str, addressBook);
            }
            break;
        }
        case '2':
        {
            char str1[20];
            printf("Enter Mobile number to search: ");
            scanf(" %s", str1);
            if (!mobilevalidate_search(str1))
                // use search-specific validation
            {
                printf("Invalid phone number format. Try again.\n");
            } 
            else 
            {
                search_by_phone(str1, addressBook);
            }
            break;
        }
        case '3':
        {
            char str2[50];
            printf("Enter email to search: ");
            scanf(" %s", str2);
            if (!mailvalidate_search(str2)) 
            {
                printf("Invalid email format. Try again.\n");
                
            } 
            else 
            {
                search_by_mail(str2, addressBook);
            }
            break;
        }
        default:
            printf("Invalid option. Returning to main menu.\n");
            return;
    }
}
void search_by_name(char *str, AddressBook *addressBook)
{
    int matches[100];   //creating a temp array to store the match contact
    int matchCount = 0;

    for (int i = 0; i < addressBook->contactCount; i++) 
    //comapring with the previous names with given name if present store in matchs array
    {
       
        if (strcasecmp(addressBook->contacts[i].name, str) == 0) 
        {
            matches[matchCount++] = i;
        }
    }
    if (matchCount == 0) 
    //if match count is 0 no contact found
    {

        printf("No contact found with that name.\n");
        return;
    }
    else if (matchCount == 1) 
    {                                        
        int idx = matches[0];      //if match count is 1 there is one match contact
        printf("Found: %s, %s, %s\n",
               addressBook->contacts[idx].name,
               addressBook->contacts[idx].phone,
               addressBook->contacts[idx].email);
    }
    else
     {
        printf("\nMultiple contacts found:\n");   //more than one contact is matched
        for (int i = 0; i < matchCount; i++)
         {
            int idx = matches[i];
            printf("%d. %s | %s | %s\n", i + 1,
                   addressBook->contacts[idx].name,
                   addressBook->contacts[idx].phone,
                   addressBook->contacts[idx].email);
        }
    }
}
void search_by_phone(char *str, AddressBook *addressBook) 
{
    for (int i = 0; i < addressBook->contactCount; i++)
     {
        if (strcmp(addressBook->contacts[i].phone, str) == 0)     //comapring the present string with previous strings that are present are not 
        {
            printf("%s, %s, %s\n",
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);
            return;
        }
    }
    printf("No contact found with that phone number.\n");
}
void search_by_mail(char *str, AddressBook *addressBook)
 {
    int found = 0;
    for (int i = 0; i < addressBook->contactCount; i++) {
        if (strcasecmp(addressBook->contacts[i].email, str) == 0) {
            printf("Found: %s, %s, %s\n",
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);
            found = 1;
            break;
        }
    }
     if (!found)printf("No contact found with that email.\n");  
}
// Only validate format for search (does NOT check duplicates)
int mobilevalidate_search(char *str)
{
    if (strlen(str) != 10)
    {
        return 0;
    } 
    for (int i = 0; str[i]; i++)
    {
        if (!isdigit(str[i]))
        {
           return 0; 
        }
    }
    return 1;
}
// Validate email format for search (does NOT check duplicates)
int mailvalidate_search(char *str)
{
    int len = strlen(str);
    if (len < 6)
        return 0;

    int at_pos = -1;
    for (int i = 0; i < len; i++)
    {
        if (str[i] == '@')
        {
            if (at_pos != -1)
                return 0;
            at_pos = i;
        }
    }
    if (at_pos == -1)
        return 0;

    if (strcasecmp(&str[len - 4], ".com") != 0)
        return 0;

    return 1;
}
void editContact(AddressBook *addressBook)
{
    char search_str[100], choice;
    int index_matches[100];    // to store matched contact indices
    int match_count = 0;
    char op;

    if (addressBook->contactCount == 0)
    {
        printf("No contacts available to edit.\n");
        return;
    }
    // Step 1: Choose search type
    printf("\nSearch contact by :\n");
    printf("1. Name\n2. Phone Number\n3. Email\n");
    printf("Enter choice: ");
    __fpurge(stdin);
    scanf(" %c", &op);

    // Ask for search input once
    if (op == '1') {
        printf("Enter name to search : ");
        scanf(" %[^\n]", search_str);
        if (!name_validate(search_str))
        {
            printf("Invalid name format.\n");
            return;
        }
    }
    else if (op == '2') 
    {
        printf("Enter phone number to search : ");
        scanf(" %s", search_str);
        if (!mobilevalidate_search(search_str)) // use search-specific validation
        {
            printf("Invalid phone number format.\n");
            return;
        }
    }
    else if (op == '3') 
    {
        printf("Enter email to search : ");
        scanf(" %s", search_str);
        if (!mailvalidate_search(search_str)) // use search-specific validation
        {
            printf("Invalid email format.\n");
            return;
        }
    }
    else 
    {
        printf("Invalid choice.\n");
        return;
    }

    // Now search through contacts to collect matches
    for (int i = 0; i < addressBook->contactCount; i++) 
    {
        int match = 0;
        if (op == '1' && strcasecmp(addressBook->contacts[i].name, search_str) == 0)
            match = 1;
        else if (op == '2' && strcmp(addressBook->contacts[i].phone, search_str) == 0)
            match = 1;
        else if (op == '3' && strcasecmp(addressBook->contacts[i].email, search_str) == 0)
            match = 1;

        if (match)
            index_matches[match_count++] = i;
    }

    if (match_count == 0) 
    {
        printf("No contact found.\n");
        return;
    }

    // Display matched contacts
    printf("\nMatching contacts :\n");
    for (int i = 0; i < match_count; i++) 
    {
        int idx = index_matches[i];
        printf("%d. %s, %s, %s\n", i + 1,
               addressBook->contacts[idx].name,
               addressBook->contacts[idx].phone,
               addressBook->contacts[idx].email);
    }

    // Step 2: What to edit
    printf("\nWhat do you want to edit?\n");
    printf("1. Name\n2. Phone Number\n3. Email\n");
    __fpurge(stdin);
    printf("Enter choice : ");
    scanf(" %c", &choice);

    char new_value[100];
    int target_index;

    if (match_count > 1) 
    {
        int s_no;
        printf("Enter serial number of contact to edit : ");
        scanf("%d", &s_no);
        if (s_no < 1 || s_no > match_count) 
        {
            printf("Invalid serial number.\n");
            return;
        }
        target_index = index_matches[s_no - 1];
    } 
    else 
    {
        target_index = index_matches[0];
    }
    switch (choice) 
    {
        case '1':
            do 
            {
                printf("Enter new name : ");
                scanf(" %[^\n]", new_value);
                if (!name_validate(new_value)) 
                {
                    printf("Invalid name. Try again.\n");
                } 
                else 
                {
                    strcpy(addressBook->contacts[target_index].name, new_value);
                    printf("Name updated successfully.\n");
                    break;
                }
            } while (1);
            break;

        case '2':
            do 
            {
                printf("Enter new phone number : ");
                scanf(" %s", new_value);
                if (!mobilevalidate_search(new_value)) 
                {
                    printf("Invalid phone number. Try again.\n");
                } 
                else 
                {
                    int duplicate = 0;
                    for (int i = 0; i < addressBook->contactCount; i++) 
                    {
                        if (i != target_index &&
                            strcmp(addressBook->contacts[i].phone, new_value) == 0) 
                        {
                            duplicate = 1;
                            break;
                        }
                    }
                    if (duplicate) 
                    {
                        printf("Phone number already exists. Try again.\n");
                    } 
                    else 
                    {
                        strcpy(addressBook->contacts[target_index].phone, new_value);
                        printf("Phone number updated successfully.\n");
                        break;
                    }
                }
            } while (1);
            break;

        case '3':
            do 
            {
                printf("Enter new email : ");
                scanf(" %s", new_value);
                if (!mailvalidate_search(new_value)) 
                {
                    printf("Invalid email. Try again.\n");
                } 
                else 
                {
                    int duplicate = 0;
                    for (int i = 0; i < addressBook->contactCount; i++) 
                    {
                        if (i != target_index &&
                            strcasecmp(addressBook->contacts[i].email, new_value) == 0) 
                        {
                            duplicate = 1;
                            break;
                        }
                    }
                    if (duplicate) 
                    {
                        printf("Email already exists. Try again.\n");
                    } 
                    else 
                    {
                        strcpy(addressBook->contacts[target_index].email, new_value);
                        printf("Email updated successfully.\n");
                        break;
                    }
                }
            } while (1);
            break;

        default:
            printf("Invalid edit option.\n");
            return;
    }
}
void deleteContact(AddressBook *addressBook)
{
    if (addressBook->contactCount == 0) 
    {
        printf("No contacts available to delete.\n");
        return;
    }
    char search_str[100], op;
    int index_matches[100];
    int match_count = 0;
    // Choose search type
    printf("\nSearch contact to delete by:\n");
    printf("1. Name\n2. Phone Number\n3. Email\n");
    printf("Enter choice : ");
    __fpurge(stdin);
    scanf(" %c", &op);
    // Input search string once
    if (op == '1') 
    {
        printf("Enter name to search : ");
        scanf(" %[^\n]", search_str);
        if (!name_validate(search_str)) 
        {
            printf("Invalid name format.\n");
            return;
        }
    } 
    else if (op == '2') 
    {
        printf("Enter phone number to search : ");
        scanf(" %s", search_str);
        if (!mobilevalidate_search(search_str)) 
        {
            printf("Invalid phone number format.\n");
            return;
        }
    } else if (op == '3') 
    {
        printf("Enter email to search : ");
        scanf(" %s", search_str);
        if (!mailvalidate_search(search_str)) 
        {
            printf("Invalid email format.\n");
            return;
        }
    } else 
    {
        printf("Invalid choice.\n");
        return;
    }
    // Search matches
    for (int i = 0; i < addressBook->contactCount; i++) 
    {
        int match = 0;
        if (op == '1' && strcasecmp(addressBook->contacts[i].name, search_str) == 0)
            match = 1;
        else if (op == '2' && strcmp(addressBook->contacts[i].phone, search_str) == 0)
            match = 1;
        else if (op == '3' && strcasecmp(addressBook->contacts[i].email, search_str) == 0)
            match = 1;

        if (match)
            index_matches[match_count++] = i;
    }
    if (match_count == 0) 
    {
        printf("No contact found to delete.\n");
        return;
    }
    // Show matches
    printf("\nMatching contacts :\n");
    for (int i = 0; i < match_count; i++) 
    {
        int idx = index_matches[i];
        printf("%d. %s, %s, %s\n", i + 1,
               addressBook->contacts[idx].name,
               addressBook->contacts[idx].phone,
               addressBook->contacts[idx].email);
    }
    // Choose which contact to delete if multiple
    int target_index;
    if (match_count > 1) 
    {
        int s_no;
        printf("Enter serial number of contact to delete : ");
        scanf("%d", &s_no);
        if (s_no < 1 || s_no > match_count) 
        {
            printf("Invalid serial number.\n");
            return;
        }
        target_index = index_matches[s_no - 1];
    } 
    else 
    {
        target_index = index_matches[0];
    }
    // Confirm deletion
    char confirm;
    printf("Are you sure you want to delete contact '%s'? (y/n): ", addressBook->contacts[target_index].name);
    __fpurge(stdin);
    scanf(" %c", &confirm);

    if (confirm == 'y' || confirm == 'Y') 
    {
        // Shift contacts left to overwrite the deleted contact
        for (int i = target_index; i < addressBook->contactCount - 1; i++) 
        {
            addressBook->contacts[i] = addressBook->contacts[i + 1];
        }
        addressBook->contactCount--;
        printf("Contact deleted successfully.\n");
    } 
    else 
    {
        printf("Deletion cancelled.\n");
    }
}
