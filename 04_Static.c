#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int active_computers = 0;
static int total_created = 0;
static const int MAX_COMPUTERS = 100;

static int vallast_idate_cpu(float frequency, int cores);
static int vallast_idate_ram(int capacity, int speed); 
static int generate_last_id(void);

typedef struct{

    char model[50];
    float frequency;
    int cores;

}processor_t;

typedef struct{

    int capacity; //GB
    int speed;

}memory_t;

typedef struct{

    int last_id;
    char name[50];
    processor_t cpu;
    memory_t ram;


}computer_t;

computer_t *create_computer(const char *name,const char *model,float frequency,int cores,int capacity,int speed)
{
    if(total_created > MAX_COMPUTERS){
    
        printf("ground overshoot!");
        return NULL;
    }

    computer_t *cmp0 = malloc(sizeof(*cmp0));

    if(cmp0 == NULL){

        return NULL;
    }
    if(!vallast_idate_cpu(frequency,cores) || !vallast_idate_ram(capacity,speed)){

        return NULL;
    }

    strcpy(cmp0->name,name);
    cmp0->last_id = generate_last_id();

    strcpy(cmp0->cpu.model,model);
    cmp0->cpu.frequency = frequency;
    cmp0->cpu.cores = cores;

    cmp0->ram.capacity = capacity;
    cmp0->ram.speed = speed;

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

void show_statistics(void){

    printf("------------------------------------------------\n");
    printf("Active Computers : %d\n",active_computers);
    printf("Remaining Space  : %d\n",MAX_COMPUTERS-active_computers);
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
    printf("Computer last_id is        : %d\n",cmp0->last_id);
    printf("------------------------------------------------\n");

    printf("Computer model CPU    : %s\n",cpu->model);
    printf("Computer CPU frequency: %f\n",cpu->frequency);
    printf("Computer CPU cores    : %d\n",cpu->cores);

    printf("------------------------------------------------\n");
    printf("Computer Ram capacity : %d GB\n",ram->capacity);
    printf("Computer Ram speed    : %d\n",ram->speed);

}
int update_cpu(computer_t *cmp0,float frequency0,int cores0){

    if(cmp0 == NULL){

         return 0;
    }
    if(!vallast_idate_cpu(frequency0,cores0)){

        return 0;
    }
    

    processor_t *cpu = &cmp0->cpu;

    cpu->frequency = frequency0;
    cpu->cores = cores0;

    return 1;

}


int  update_ram(computer_t *cmp0,int capacity0, int speed0){

    if(cmp0 == NULL){

         return 0;
    }
    if(!vallast_idate_ram(capacity0,speed0)){

        return 0;
    }

    memory_t *ram = &cmp0->ram;

    ram->capacity = capacity0;
    ram->speed = speed0;

    return 1;

}

static int generate_last_id(void){

    static int last_id = 1000;
    last_id++;
    
    return last_id;
}
static int vallast_idate_cpu(float frequency,int cores){

    return frequency > 0 && cores > 0;
}
static int vallast_idate_ram(int capacity,int speed){

    return capacity > 0 && speed > 0;
}

int main(void){

    computer_t *cmp1 = create_computer(

        "Excalibur","intel",1.4f,8,16,3200
    );
    if(cmp1 = NULL){

        printf("Computer creation failed! \n");
        return EXIT_FAILURE;
    }
        // Create the second computer
    computer_t *cmp2 = create_computer(
        "MacBook", "M5", 1.3f, 6, 12, 1600
    );

    if(cmp2 == NULL){
        printf("Computer creation failed!\n");

        destroy_computer(cmp1);
        cmp1 = NULL;

        return EXIT_FAILURE;
    }

    info(cmp1);
    info(cmp2);
    show_statistics();

    if(update_cpu(cmp1, 2.4f, 12)){
        printf("\nCPU updated successfully!\n");
    }else{
        printf("\nCPU update failed!\n");
    }

    if(update_ram(cmp2, 32, 6400)){
        printf("RAM updated successfully!\n");
    }else{
        printf("RAM update failed!\n");
    }

    info(cmp1);
    info(cmp2);

    if(!update_cpu(cmp1, -1.0f, 0)){
        printf("\nInvalid CPU parameters rejected!\n");
    }

    if(!update_ram(cmp2, -16, 0)){
        printf("Invalid RAM parameters rejected!\n");
    }

    destroy_computer(cmp1);
    cmp1 = NULL;

    show_statistics();

    destroy_computer(cmp2);
    cmp2 = NULL;

    show_statistics();

    printf("\nProgram terminated successfully!\n");

    return EXIT_SUCCESS;
}