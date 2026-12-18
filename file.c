#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) {
    FILE *fptr = fopen("contact.csv","w");
    if(fptr == NULL)
    {
        return;
    }
    for(int i=0; i<addressBook->contactCount; i++)
    {
        fprintf(fptr, "%s, %s, %s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    fclose(fptr);
}

void loadContactsFromFile(AddressBook *addressBook) {
    FILE *fptr = fopen("contact.csv", "r");

    addressBook->contactCount = 0;
    if(fptr==NULL)
    {
        return;
    }

     for(int i = 0; i < MAX_CONTACTS; i++)
    {
        if(fscanf(fptr, " %49[^,], %19[^,], %49[^\n]",
                  addressBook->contacts[i].name,
                  addressBook->contacts[i].phone,
                  addressBook->contacts[i].email) != 3)
        {
            break;
        }
    addressBook->contacts[i].sno = i + 1;
    addressBook->contactCount++;
    }
    fclose(fptr);
}
