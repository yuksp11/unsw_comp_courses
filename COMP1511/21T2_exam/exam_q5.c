// exam_q5.c
//
// This program was written by z5324137
// on 18 Aug 2021


#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024 

int main(int argc, char *argv[]) {
  
    
    

    char string[MAX_LINE_SIZE];

    while (scanf("%s", string) != EOF) {
        
        int len_of_input_string = strlen(string);
        
        int arg = 1;
        // comparing each word in argv
        while (arg < argc) {
            int len_of_argv = strlen(argv[arg]);
            int argv_char = 0;
            int j = (len_of_input_string - len_of_argv);
            int reject = 0;
            if (j < 0) {   
                reject = 1;    
            }
        
            // comparing each character in argv
            while (argv[arg][argv_char] != '\0' && j <= len_of_input_string 
                  && reject == 0) {

                if (string[j] != argv[arg][argv_char]) {
                    break;
                }
                argv_char++;
                j++;
            }
            arg++;
            
            if (j == len_of_input_string) {
                printf("%s\n", string);
            }
        
        }
        

    }


    return 0;
}
