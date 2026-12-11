#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct{

    char model[50];
    int frequency;
    int cores;

}precessor_t;

typedef struct{

    int capacity; //Gb
    int speed;

}memory_t;

typedef struct{

    char name[50];
    precessor_t cpu;
    memory_t ram;


}computer_t;

void info(computer_t *cmp0){

    if(cmp0 == NULL){

        return;
    }

    printf("Computer Information\n");
    printf("------------------------------------------------\n");


    printf("Computer name is      : %s\n",cmp0->name);
    printf("------------------------------------------------\n");

    printf("Computer model CPU    : %s\n",cmp0->cpu.model);
    printf("Computer CPU frequency: %d\n",cmp0->cpu.frequency);
    printf("Computer CPU cores    : %d\n",cmp0->cpu.cores);

    printf("------------------------------------------------\n");
    printf("Computer Ram capacity : %d Gb\n",cmp0->ram.capacity);
    printf("Computer Ram speed    : %d\n",cmp0->ram.speed);

}

int main(){


    //-------------------------------------------
    computer_t *cmp1 = malloc(sizeof(*cmp1));

    if(cmp1 == NULL){

        printf("Memory allocation failed!\n");
        return 1;
    }

    //------------------------------------------

    strcpy(cmp1->name,"Excalibur");
    strcpy(cmp1->cpu.model,"intel");
    cmp1->cpu.frequency = 1;
    cmp1->cpu.cores = 8;

    cmp1->ram.capacity = 16;
    cmp1->ram.speed = 3200;



    info(cmp1);
    

    free(cmp1);


    return 0;
}
