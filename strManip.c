#include <string.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include "strManip.h"

//String Trim
// be able to trim a string
void trim(char *str){
    int i =0, j = 0;
    //removes spaces and scans through string
    while(str[i] && isspace((unsigned char)str[i])){
        // moves i ahead
        i++;
    }
    
    while (str[i]){
        str[j++] = str[i++];
    }
    //end of string identifier
    str[j] = '\0';
    //returns j backward
    j--;
    //gets rid of spaces at the end
    while(j >= 0 && isspace((unsigned char)str[i])){
        str[j] = '\0';
        j--;
    }

}

// String Cut
char *strCut(char *str, int start, int end){
    // OR statements to do safety check to make sure it can work
    if(str == NULL || start < 0 || end < start || 
        (size_t)start >= strlen(str) || (size_t)end >= strlen(str)){
            return NULL;
        }

// adjusts with one for end of string char
int length = end - start + 1;

char *subStr = (char*) malloc (length + 1);
        if(subStr == NULL){
            printf("malloc failed str_cut \n");
            return NULL;
        }
// Make a copy of string seg and store in new buffer
int i;
    for(i = 0; (start + i) <= end && str[start + i] != '\0'; i++){
        subStr[i] = str[start + i];
    }
    //end at end of line char
    subStr[i] = '\0';
    return subStr;
} 

