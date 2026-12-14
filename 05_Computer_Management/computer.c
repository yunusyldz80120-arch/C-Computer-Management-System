#include "computer.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

static int active_computers = 0;
static int total_created = 0;
static const int MAX_COMPUTERS = 100;


static int validate_cpu(float frequency, int cores);
static int validate_ram(int capacity, int speed);
static int generate_id(void);

computer_t *create_computer(const char *name,const char *model,
                            float frequency,int cores,int capacity,int speed)
{
    if(active_computers >= MAX_COMPUTERS){

        printf("Grand Overshoot!");
        return NULL;
    }
    
    computer_t *cmp0 = malloc(sizeof(*cmp0));
    
    if(cmp0 == NULL){

        printf("NULL!\n");
        return NULL;
    }

    snprintf(cmp0->name, sizeof(cmp0->name), "%s", name);
    cmp0->id = generate_id();

    snprintf(cmp0->cpu.model, sizeof(cmp0->cpu.model), "%s", model);
    cmp0->cpu.frequency = frequency;
    cmp0->cpu.cores = cores;

    cmp0->ram.capacity = capacity;
    cmp0->ram.speed = speed;

    if(!validate_ram(capacity,speed) || !validate_cpu(frequency,cores)){

        return NULL;
    }

    active_computers++;
    total_created++;

    return cmp0;


}
void destroy_computer(computer_t *cmp0){

    if(cmp0 == NULL){

        return;
    }
    free(cmp0);
    active_computers--;

}
static int generate_id(void){

    static int ID = 1000;
    ID++;
    return ID;
}
static int validate_cpu(float frequency, int cores){

    return frequency > 0 && cores > 0;
}
static int validate_ram(int capacity,int speed){

    return capacity > 0 && speed > 0;
}
void info(const computer_t *cmp0){ //We use the const keyword to make the info function logically sound (and prevent acclast_idental modifications)
                                  //This way, we also inform the compiler that the function will only perform read operations.

    if(cmp0 == NULL){

        return;
    }

    const processor_t *cpu = &cmp0->cpu;
    const memory_t *ram = &cmp0->ram;

    printf("Computer Information\n");
    printf("------------------------------------------------\n");
    printf("Computer name is      : %s\n",cmp0->name);
    printf("Computer id is        : %d\n",cmp0->id);
    printf("------------------------------------------------\n");

    printf("Computer model CPU    : %s\n",cpu->model);
    printf("Computer CPU frequency: %f\n",cpu->frequency);
    printf("Computer CPU cores    : %d\n",cpu->cores);

    printf("------------------------------------------------\n");
    printf("Computer Ram capacity : %d GB\n",ram->capacity);
    printf("Computer Ram speed    : %d\n",ram->speed);

}
void show_statistics(void){

    printf("Active Computers         : %d\n",active_computers);
    printf("Total Created Computers  : %d\n",total_created);

}
int update_ram(computer_t *cmp0,int capacity0,int speed0){

    if(cmp0 == NULL){return 0;}

    if(!validate_ram(capacity0,speed0)){

        printf("Wrong veriable!");
        return 0;
    }
    cmp0->ram.capacity = capacity0;
    cmp0->ram.speed = speed0;

    return 1;
}
int update_cpu(computer_t *cmp0,float frequency0,int cores0){

    if(cmp0 == NULL){return 0;}

    if(!validate_cpu(frequency0,cores0)){

        printf("Wrong veriable!");
        return 0;
    }
    cmp0->cpu.frequency = frequency0;
    cmp0->cpu.cores = cores0;

    return 1;
}