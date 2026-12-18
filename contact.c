#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"


void listContacts(AddressBook *addressBook) 
{
    for(int i=0; i<addressBook->contactCount; i++)
    {
        printf("S.No:%d ", addressBook->contacts[i].sno);
        printf("\nName:%s ", addressBook->contacts[i].name);
        printf("\nPhone:%s ", addressBook->contacts[i].phone);
        printf("\nEmail:%s\n", addressBook->contacts[i].email);
    }
    
}

void initialize(AddressBook *addressBook) {  
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
 //   saveContactsToFile(addressBook); Save contacts to file
    
}


void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
    // read name, phone, email id

    // Phone validation
    if(addressBook->contactCount >= MAX_CONTACTS)
    {
        printf("AddressBook is full\n");
        return;
    }

    addressBook->contacts[addressBook->contactCount].sno = addressBook->contactCount + 1;
    printf("S.No: %d\n", addressBook->contacts[addressBook->contactCount].sno);

    printf("Name : ");
    scanf(" %49[^\n]",  addressBook->contacts[addressBook->contactCount].name);

    int temp;
    do
    {
        temp = 1;
        printf("Phone no. : ");
        scanf(" %19[^\n]", addressBook->contacts[addressBook->contactCount].phone);

        if(strlen(addressBook->contacts[addressBook->contactCount].phone) != 10)
        {
            temp = 0;
            printf("Invalid phone number, Please enter a 10-digit phone number\n");
        }
        else
        {
            for(int i=0; i<10; i++)
            {
                if(addressBook->contacts[addressBook->contactCount].phone[i] < '0' ||
           addressBook->contacts[addressBook->contactCount].phone[i] > '9')
           {
            temp = 0;
            printf("Phone number must contain only digits\n");
            break;
           }
            }
            // Check whether first digit is between 6 and 9
            if(temp == 1 &&
            (addressBook->contacts[addressBook->contactCount].phone[0] < '6' ||
                addressBook->contacts[addressBook->contactCount].phone[0] > '9'))
            {
                temp = 0;
                printf("Invalid phone number. Enter a valid phone number.\n");
            }
            // Check duplicate phone number
            if(temp == 1)
            {
                for(int i=0; i<addressBook->contactCount; i++)
                {
                    if(strcmp(addressBook->contacts[i].phone, addressBook->contacts[addressBook->contactCount].phone) == 0)
                    {
                        temp = 0;
                        printf("Phone number already exists, Enter a unique number\n");
                        break;
                    }
                }
            }
        }
    } while(temp == 0);

    // Email validation
    do
    {
        temp = 1;

        printf("Email : ");
        scanf(" %49[^\n]", addressBook->contacts[addressBook->contactCount].email);

        if(strchr(addressBook->contacts[addressBook->contactCount].email, '@') == NULL || strstr(addressBook->contacts[addressBook->contactCount].email, "@.") != NULL || strstr(addressBook->contacts[addressBook->contactCount].email, ".com") == NULL)
        {
            temp = 0;
            printf("Invalid email address. Please enter a valid email.\n");
        }
        else
        {
            for(int i = 0; i < addressBook->contactCount; i++)
            {
                if(strcmp(addressBook->contacts[i].email, addressBook->contacts[addressBook->contactCount].email) == 0)
                {
                    temp = 0;
                    printf("Email already exists. Please enter a unique email.\n");
                    break;
                }
            }
        }

    } while(temp == 0);
   
    // increment contact count
    (addressBook->contactCount)++;

}

void searchContact(AddressBook *addressBook) 
{
    /* Define the logic for search */
    int choice, found = 0;
    char str[50];

    printf("1. Name : \n");
    printf("2. Phone no. : \n");
    printf("3. Email : \n");

    printf("Enter the choice: ");
    scanf("%d", &choice);

    printf("Enter search string: ");
    scanf(" %49[^\n]", str);

    switch(choice)
    {
        case 1: 
            for(int i = 0; i < addressBook->contactCount; i++)
            {
                if(strstr(addressBook->contacts[i].name, str) != NULL)
                {
                    found++;
                    printf("\nS.No: %d", addressBook->contacts[i].sno);
                    printf("\nName : %s", addressBook->contacts[i].name);
                    printf("\nPhone : %s", addressBook->contacts[i].phone);
                    printf("\nEmail : %s\n", addressBook->contacts[i].email);
                }
            }
            break;

        case 2:
            for(int i = 0; i < addressBook->contactCount; i++)
            {
                if(strstr(addressBook->contacts[i].phone, str) != NULL)
                {
                    found++;
                    printf("\nS.No: %d", addressBook->contacts[i].sno);
                    printf("\nName : %s", addressBook->contacts[i].name);
                    printf("\nPhone : %s", addressBook->contacts[i].phone);
                    printf("\nEmail : %s\n", addressBook->contacts[i].email);
                }
            }
            break;

        case 3:     
            for(int i = 0; i < addressBook->contactCount; i++)
            {
                if(strstr(addressBook->contacts[i].email, str) != NULL)
                {
                    found++;
                    printf("\nS.No: %d", addressBook->contacts[i].sno);
                    printf("\nName : %s", addressBook->contacts[i].name);
                    printf("\nPhone : %s", addressBook->contacts[i].phone);
                     printf("\nEmail : %s\n", addressBook->contacts[i].email);
                }
            }
            break;

        default:
            printf("Invalid choice\n");
            return;
            break;
    }
    
    if(found == 0)
    {
        printf("Contact not found\n");
    }
}

void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
    int choice, count = 0, selected, position;
    int matches[MAX_CONTACTS];
    char str[50];

    if(addressBook->contactCount == 0)
    {
        printf("No contacts available to edit.\n");
        return;
    }

    printf("Search by:\n");
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    if(choice < 1 || choice > 3)
    {
        printf("Invalid choice.\n");
        return;
    }

    printf("Enter search string: ");
    scanf(" %49[^\n]", str);

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        int found = 0;

        if(choice == 1 && strstr(addressBook->contacts[i].name, str) != NULL)
            found = 1;
        else if(choice == 2 && strstr(addressBook->contacts[i].phone, str) != NULL)
            found = 1;
        else if(choice == 3 && strstr(addressBook->contacts[i].email, str) != NULL)
            found = 1;

        if(found == 1)
        {
            matches[count] = i;
            count++;

            printf("\nMatch %d\n", count);
            printf("S.No: %d\n", addressBook->contacts[i].sno);
            printf("Name: %s\n", addressBook->contacts[i].name);
            printf("Phone: %s\n", addressBook->contacts[i].phone);
            printf("Email: %s\n", addressBook->contacts[i].email);
        }
    }

    if(count == 0)
    {
        printf("No matching contacts found.\n");
        return;
    }

    printf("Enter match number to edit: ");
    scanf("%d", &selected);

    if(selected < 1 || selected > count)
    {
        printf("Invalid selection.\n");
        return;
    }

    position = matches[selected - 1];

    printf("Enter new name: ");
    scanf(" %49[^\n]", addressBook->contacts[position].name);

    printf("Enter new phone number: ");
    scanf("%19s", addressBook->contacts[position].phone);

    printf("Enter new email: ");
    scanf("%49s", addressBook->contacts[position].email);

    printf("Contact updated successfully.\n");
}

void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
    int choice, count = 0, selected, position;
    int matches[MAX_CONTACTS];
    char str[50];

    if(addressBook->contactCount == 0)
    {
        printf("No contacts available to delete.\n");
        return;
    }

    printf("Search by:\n");
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    if(choice < 1 || choice > 3)
    {
        printf("Invalid choice.\n");
        return;
    }

    printf("Enter search string: ");
    scanf(" %49[^\n]", str);

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        int found = 0;

        if(choice == 1 && strstr(addressBook->contacts[i].name, str) != NULL)
            found = 1;
        else if(choice == 2 && strstr(addressBook->contacts[i].phone, str) != NULL)
            found = 1;
        else if(choice == 3 && strstr(addressBook->contacts[i].email, str) != NULL)
            found = 1;

        if(found == 1)
        {
            matches[count] = i;
            count++;

            printf("\nMatch %d\n", count);
            printf("S.No: %d\n", addressBook->contacts[i].sno);
            printf("Name: %s\n", addressBook->contacts[i].name);
            printf("Phone: %s\n", addressBook->contacts[i].phone);
            printf("Email: %s\n", addressBook->contacts[i].email);
        }
    }

    if(count == 0)
    {
        printf("No matching contacts found.\n");
        return;
    }

    printf("Enter match number to delete: ");
    scanf("%d", &selected);

    if(selected < 1 || selected > count)
    {
        printf("Invalid selection.\n");
        return;
    }

    position = matches[selected - 1];

    for(int j = position; j < addressBook->contactCount - 1; j++)
    {
        addressBook->contacts[j] = addressBook->contacts[j + 1];
    }

    addressBook->contactCount--;

    for(int j = 0; j < addressBook->contactCount; j++)
    {
        addressBook->contacts[j].sno = j + 1;
    }

    printf("Contact deleted successfully.\n");
}
