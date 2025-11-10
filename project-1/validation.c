#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"

int getValidName( char *name);
int validphone( char *phone);
int validmail( char *email);

int getValidName(char *name)
{
    
        int len = strlen(name);
         int valid=0;
        // if (name[0] >= 'A' && name[0] <= 'Z') {

        for (int i = 0; i < len; i++) {
            if( name[i] == ' '|| name[i]=='.') 
            {
                continue;
            }
            if (isalpha(name[i]))
            {
                valid = 1;
            }
            else{
                valid=0;
                break;
            }
        // }
    }
        if (valid)
        {
            return 1;
        }
        return 0 ;
        
          
}

// 

int validphone(char *phone )
{
        int  j=0;
        int size = strlen(phone);
        int valid = 0;

        for (int i = 0; i < size; i++) {
            if (isdigit(phone[i]) && (size==10)) {
                valid = 1;
            }
            else if(isalpha(phone[i])) {
                valid = 0;
                break;
            }
        }

        if (valid)
        {
         return 1;
        }
    return 0;       
}


// 
int validmail( char *email)
{
    int len = strlen(email);
    int at_count = 0;
    int dt_count = 0;
    int valid = 0;

    if(email[0] == '@' || email[0] == '.' && email[len-1] == '@' || email[len-1] == '.') 
    {
        return 0;
    }
    for (int i = 0; i < len; i++) 
    {
        if (email[i] == '@' )
            at_count++;
        if (email[i] == '.' )
            dt_count++;
        else if (islower(email[i]) || isdigit(email[i]) || email[i] == '_')
            valid = 1;
        else if (isupper(email[i])) {
            return 0;
            break;
        }
    }

    if (at_count==1 && valid == 1 && dt_count>=1)
    {
        return 1;
    }
    return 0;
}