#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct{

    char model[50];
    float frequency;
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

void info(const computer_t *cmp0){ //We use the const keyword to make the info function logically sound (and prevent accidental modifications)
                                  //This way, we also inform the compiler that the function will only perform read operations.

    if(cmp0 == NULL){

        return;
    }

    const precessor_t *cpu = &cmp0->cpu;
    const memory_t *ram = &cmp0->ram;

    printf("Computer Information\n");
    printf("------------------------------------------------\n");


    printf("Computer name is      : %s\n",cmp0->name);
    printf("------------------------------------------------\n");

    printf("Computer model CPU    : %s\n",cpu->model);
    printf("Computer CPU frequency: %f\n",cpu->frequency);
    printf("Computer CPU cores    : %d\n",cpu->cores);

    printf("------------------------------------------------\n");
    printf("Computer Ram capacity : %d Gb\n",ram->capacity);
    printf("Computer Ram speed    : %d\n",ram->speed);

}
int update_cpu(computer_t *cmp0,float frequency0,int cores0){

    if(cmp0 == NULL){

         return 0;
    }


    precessor_t *cpu = &cmp0->cpu;

    cpu->frequency = frequency0;
    cpu->cores = cores0;

    return 1;
}


int  update_ram(computer_t *cmp0,int capacity0, int speed0){

    if(cmp0 == NULL){

         return 0;
    }

    memory_t *ram = &cmp0->ram;

    ram->capacity = capacity0;
    ram->speed = speed0;

    return 1;

}

int main(void){

    //-------------------------------------------
    computer_t *cmp1 = malloc(sizeof(*cmp1));

    if(cmp1 == NULL){

        printf("Memory allocation failed!\n");
        return 1;
    }


    strcpy(cmp1->name,"Excalibur");
    strcpy(cmp1->cpu.model,"intel");
    cmp1->cpu.frequency = 1.2;
    cmp1->cpu.cores = 8;

    cmp1->ram.capacity = 16;
    cmp1->ram.speed = 3200;


    update_cpu(cmp1,1.3,16);
    update_ram(cmp1,32,6400);

    //info(cmp1);
    

    free(cmp1);


    return 0;
}
