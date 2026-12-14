// what is mean by AddressBook project -->> it is a Application developed by c and with command line interfaces.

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
    //loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
 //   saveContactsToFile(addressBook); Save contacts to file
    
}


void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
    // read name, phone, email id
    addressBook->contacts[addressBook->contactCount].sno = addressBook->contactCount + 1;
    printf("S.No: %d\n", addressBook->contacts[addressBook->contactCount].sno);

    printf("Name : ");
    scanf(" %[^\n]",  addressBook->contacts[addressBook->contactCount].name);
    int temp;
    do
    {
        temp = 1;
        printf("Phone no. : ");
        scanf(" %[^\n]", addressBook->contacts[addressBook->contactCount].phone);

        if(strlen(addressBook->contacts[addressBook->contactCount].phone) != 10)
        {
            temp = 0;
            printf("Invalid phone number. Please enter a 10-digit phone number.\n");
        }
        else if(addressBook->contacts[addressBook->contactCount].phone[0] < '6' || addressBook->contacts[addressBook->contactCount].phone[0] > '9')
        // why from 6 to 9 -->> bcz we use no.for our cumertial use
        {
            temp = 0;
            printf("Invalid phone number, Please enter a valid phone number.\n");
        }
        else
        {
            for(int i = 0; i < addressBook->contactCount; i++)
            {
                if(strcmp(addressBook->contacts[i].phone, addressBook->contacts[addressBook->contactCount].phone) == 0)
                {
                    temp = 0;
                    printf("Phone number already exists. Please enter a unique phone number.\n");
                    break;
                }
            }
        }

    } while(temp == 0);

    do
    {
        temp = 1;

        printf("Email : ");
        scanf(" %[^\n]", addressBook->contacts[addressBook->contactCount].email);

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
    int i, choice, found = 0;
    char str[50];

    printf("1. Name : \n");
    printf("2. Phone no. : \n");
    printf("3. Email : \n");

    printf("Enter the choice: ");
    scanf("%d", &choice);

    printf("Enter search string: ");
    scanf(" %[^\n]", str);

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
    
}

void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
   
}
