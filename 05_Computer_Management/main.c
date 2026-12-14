#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "computer.h"

int main(void){

    computer_t *cmp0 = create_computer("Excalibur","intel",1.4f,8,32,1200);
    if(cmp0 == NULL){

        return 1;
    }

    info(cmp0);
    
    computer_t *cmp1 = create_computer("Asus","amd",1.4f,8,32,1200);
    if(cmp1 == NULL){
        
        return 1;
    }
    
    info(cmp1);
    printf("------------------------------------------------\n");
    show_statistics();
    

    return 0;
}